// SPDX-License-Identifier: GPL-3.0-or-later

// t631-COLONIZE-EXEC — THE HUMAN COLONIZE COMMAND (D46).
//
// WHY THIS FILE EXISTS. Commit d665f08f ported the settlement RESOLVER
// (owner store 0x41d64, pop:=2 0x41d5e, Colony-Base picker 0x41d7b) as if
// ARRIVAL were the trigger, so colonizer-carrying human ships colonized with
// no player input. The disassembly was right; the EVIDENCE ROLE was wrong
// (docs/EVIDENCE-ROLE LAW D46: a RESOLVER never licenses a TRIGGER). The
// human trigger is the Create Colony BUTTON, and its whole chain is now
// mapped with roles (docs/re/_wip_t631COLONIZE.md):
//
//   TRIGGER    button 52 "Create Colony" — builder push 0x3d44b (predicate
//              legs 0x3d426 gizmo 0x47 aboard + 0x3d437 planet owner == 0xff),
//              dispatch 0x3d828 -> parent msg 0x32 param 0xc
//   ARM        0x3b5cb sets window +0xab := 5 (item 5 Colony Base) while the
//              popup's ship cell stays in the widget
//   TRIGGER    cell click: planet-window handler 0x3aa0a msg 4 -> commit leg
//   PREDICATE  0x3affe +0xab == 5; 0x3b01a colonizer slot 0x49768(ship,0x47);
//              0x3b052 planet owner == 0xff; the item-5 placement checker
//              0x3830c legs (rule A grants via flags bit0, the item<31 XOR
//              0x384e0/0x38515 requires a SURFACE cell, rule D 0x38519 vetoes
//              ROCK, adjacency is skipped for item 5 at 0x385f6) plus the
//              activator's occupied-cell refuse
//   RESOLVER   0x3b02c CONSUME one gizmo (0x496e4 = the remove fn ported as
//              removeDesignGizmo) -> 0x3b09c planet.owner := [ship+0x56] ->
//              0x3b0a3 star visibility |= 1<<owner -> 0x3b0a6 pop := 2 ->
//              0x3b0bd activator 0x38840 mode 0, item 5, cell = +0xae = THE
//              CELL THE PLAYER CLICKED (NO RNG: the picker 0x38818 belongs to
//              the AI arrival chooser 0x41d7b only)
//   PRESENTATION 0x3b0d6 string 0x1c -> the Colony Report (help.txt:3032)
//
// PINS:
//   P0  the gizmo indices the popup/commit predicates key on: loaded
//       "Colonizer" == 0x47 and "Invasion Module" == 0x49 (abort-on-drift).
//   P1  the commit CLAIMS: owner, pop := 2, Colony Base ON THE CLICKED CELL
//       (not a drawn cell), the "colonised" Colony-Report event, and it
//       CONSUMES exactly one Colonizer.
//   P2  a SECOND command with no Colonizer left REFUSES and mutates nothing.
//   P3  no Colonizer at all -> refuse, nothing mutated.
//   P4  an ALREADY-OWNED planet refuses (0x3b052) and does not spend the
//       gizmo the ship still carries.
//   P5  cell vetoes: ROCK (rule D 0x38519) and an OCCUPIED cell (activator
//       refuse) both refuse with nothing mutated; a RING cell refuses (the
//       item<31 surface XOR).
//   P6  a TRANSIT ship (no orbit cell -> no popup) cannot commit.
//   P7  a FOREIGN owner cannot commit another empire's ship.
//   P8  the popup id set for a ship cell is the vendor's push order
//       (0x3d3e6..0x3d503) for every fact combination.
#include "game/campaign.h"
#include "ui/planetview.h"  // placementBlock: the port's 0x3830c checker
#include "ui/planetwin.h"
#include "harness.h"

#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

namespace ag = ascend::game;
namespace au = ascend::ui;
namespace fs = std::filesystem;

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif
static const fs::path kRepo = ASCENDANCY_SOURCE_DIR;

namespace {

struct Tables {
    ag::StarStats stats;
    std::vector<std::string> names;
    ag::ResearchTree tree;
    std::vector<ag::PlanetItem> items;
    std::vector<ag::Gizmo> gizmos;
    std::vector<ag::DipFile> ai;
};

const Tables& tables() {
    static const Tables t = [] {
        Tables x;
        std::string err;
        auto st = ag::StarStats::load(
            (kRepo / "extracted/ascend00/starstat.txt").string(), &err);
        if (!st) std::abort();
        x.stats = *st;
        x.names = ag::loadStarNames(
            (kRepo / "extracted/ascend00/names.txt").string(), &err);
        if (x.names.empty()) std::abort();
        x.tree = ag::ResearchTree::loadFromFile(
            (kRepo / "extracted/ascend00/restree.txt").string(), err);
        x.items = ag::loadPlanItems(
            (kRepo / "extracted/ascend00/planitem.txt").string(), err);
        if (x.items.size() != 39) std::abort();
        x.gizmos = ag::loadGizmos(
            (kRepo / "extracted/ascend00/gizmos.txt").string(), err);
        if (x.gizmos.size() != 76) std::abort();
        for (int i = 0; i < 2; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path),
                          "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
            if (!df.loadFromFile(path, &err)) std::abort();
            x.ai.push_back(std::move(df));
        }
        return x;
    }();
    return t;
}

int gizmoIndex(const std::string& name) {
    const Tables& t = tables();
    for (size_t i = 0; i < t.gizmos.size(); ++i)
        if (t.gizmos[i].name == name) return int(i);
    std::abort();  // the table changed shape: the pin must break loudly
}

int itemIdFor(const std::string& name) {
    const Tables& t = tables();
    for (size_t i = 0; i < t.items.size(); ++i)
        if (t.items[i].name == name) return int(i);
    std::abort();
}

// Chain Home(0, player) - Mid(1, unowned) - Yard(2, owner 1). Star 1 is the
// colonize target; star 2 is the foreign-owned refusal target.
ag::Campaign fixture() {
    const Tables& t = tables();
    ag::Galaxy g;
    const char* nm[3] = {"Home", "Mid", "Yard"};
    for (int i = 0; i < 3; ++i) {
        ag::Star st;
        ag::Planet pl;
        pl.index = 0;
        pl.name = std::string(nm[i]) + " I";
        st.id = i;
        st.x = 100 * i;
        st.y = 0;
        st.name = nm[i];
        st.planets.push_back(pl);
        g.stars.push_back(st);
    }
    g.lanes.push_back({0, 1});
    g.lanes.push_back({1, 2});
    ag::CampaignConfig cfg;
    cfg.seed = 4243;
    cfg.aiCount = 2;
    cfg.freeForAll = false;
    std::string err;
    ag::Campaign c(cfg, g, &t.tree, t.items, t.gizmos, {t.ai[0], t.ai[1]}, {},
                   &err);
    if (!err.empty()) std::abort();
    c.setStarOwnerForTest(0, ag::kPlayer);
    c.setStarOwnerForTest(2, 1);
    c.setStarOwnerForTest(1, -1);  // the colonize target
    return c;
}

// An orbiting carrier at `star` with `n` Colonizer gizmos aboard (the design
// ring holds loaded gizmo indices; slot ordinal is irrelevant to the commit,
// which consumes the FIRST 0x47 slot like 0x49768 resolves then 0x496e4
// removes).
ag::ShipInTransit carrier(int owner, int star, int n = 1) {
    ag::ShipInTransit sh;
    sh.owner = owner;
    sh.from = star;
    sh.target = star;
    sh.orbitStar = star;  // kind-3 analog: in orbit, so it has a popup cell
    for (int i = 0; i < n; ++i) sh.designSlots[size_t(i)] = 0x47;
    sh.designFilled = n;
    return sh;
}

bool coloniseEvents(const ag::Campaign& c, int owner) {
    const std::string needle = "owner " + std::to_string(owner) + " colonised";
    for (const auto& e : c.events())
        if (e.text.find(needle) != std::string::npos) return true;
    return false;
}

// The first SURFACE cell the item-5 checker admits (non-rock) and the first
// it vetoes (rule D 0x38519 is a cellClass bit-3 test). "Free" here means
// NO ACTIVE ITEM — note a seeded HOME planet already carries its Colony Base
// (t40 home seeding), so `items` is not empty on those stars; assertions
// therefore test the specific cell, never the whole vector.
int freeSurfaceCell(const ag::Campaign& c, int star, bool rock) {
    const auto& ps = c.planetAt(star);
    for (int cell = 0; cell < ps.surfaceCells; ++cell) {
        const bool isRock = cell < int(ps.cellClasses.size()) &&
                            (ps.cellClasses[size_t(cell)] & 8);
        bool occupied = false;
        for (int oc : ps.itemCells)
            if (oc == cell) occupied = true;
        if (isRock == rock && !occupied) return cell;
    }
    return -1;
}

// Count Colony Base entries sitting ON `cell` (the commit's placement
// assertion — the vector as a whole is not empty on a seeded home).
int cbAtCell(const ag::Campaign& c, int star, int cell) {
    const auto& ps = c.planetAt(star);
    const int cb = itemIdFor("Colony Base");
    int n = 0;
    for (size_t i = 0; i < ps.items.size() && i < ps.itemCells.size(); ++i)
        if (ps.items[i] == cb && ps.itemCells[i] == cell) ++n;
    return n;
}

}  // namespace

// P0 — the gizmo indices the vendor's popup/commit predicates key on.
TEST(create_colony_gizmo_indices_t631) {
    REQUIRE_DATA();
    // 0x3d426 / 0x3b01a key on 0x47; 0x3d45d keys on 0x49. Both are LOADED
    // gizmos.txt indices (gizmos.txt row 71 "Colonizer", row 73 "Invasion
    // Module"), so a row-order change breaks HERE, not silently in the game.
    CHECK(gizmoIndex("Colonizer") == 0x47);
    CHECK(gizmoIndex("Invasion Module") == 0x49);
    CHECK(ag::kCidxColonizer == 0x47);
    CHECK(ag::kCidxInvasionModule == 0x49);
    // The transport predicates agree with the ring contents.
    auto sh = carrier(ag::kPlayer, 0, 1);
    CHECK(ag::Campaign::shipCarriesColonizer(sh));
    CHECK(!ag::Campaign::shipCarriesInvasionModule(sh));
    ag::ShipInTransit inv;
    inv.designSlots[3] = uint8_t(gizmoIndex("Invasion Module"));
    inv.designFilled = 1;
    CHECK(!ag::Campaign::shipCarriesColonizer(inv));
    CHECK(ag::Campaign::shipCarriesInvasionModule(inv));
}

// P1 — the commit: claim + pop 2 + Colony Base ON THE CLICKED CELL + report,
// and exactly one Colonizer spent.
TEST(create_colony_claims_and_consumes_t631) {
    REQUIRE_DATA();
    auto c = fixture();
    auto sh = carrier(ag::kPlayer, 1, 2);  // TWO aboard: exactly one is spent
    c.setOrbitersForTest(std::vector<ag::ShipInTransit>{sh});
    const int cell = freeSurfaceCell(c, 1, /*rock=*/false);
    CHECK(cell >= 0);
    CHECK(c.starOwner(1) < 0);
    const int cb = itemIdFor("Colony Base");

    CHECK(c.createColony(ag::kPlayer, /*fleetIdx=*/-1, /*orbiterIdx=*/0, cell));
    // RESOLVER 0x3b09c: owner := the ship's owner.
    CHECK(c.starOwner(1) == ag::kPlayer);
    // RESOLVER 0x3b0a6: pop := 2 (income-law S6e).
    CHECK(int(c.planetAt(1).pop) == 2);
    // RESOLVER 0x3b0bd: Colony Base AT THE CLICKED CELL — the vendor passes
    // window +0xae (the clicked cell) to activator 0x38840 mode 0; the RNG
    // picker 0x38818 belongs to the AI arrival chooser only.
    bool cbAtCell = false;
    const auto& ps = c.planetAt(1);
    for (size_t i = 0; i < ps.items.size(); ++i)
        if (ps.items[i] == cb && ps.itemCells[i] == cell) cbAtCell = true;
    CHECK(cbAtCell);
    // PRESENTATION 0x3b0d6: the Colony Report (the port's event line).
    CHECK(coloniseEvents(c, ag::kPlayer));
    // RESOLVER 0x3b02c: ONE gizmo consumed, the second still aboard.
    CHECK(c.orbiters().size() == 1);
    CHECK(c.orbiters()[0].designFilled == 1);
    CHECK(ag::Campaign::shipCarriesColonizer(c.orbiters()[0]));
    int remaining = 0;
    for (uint8_t s : c.orbiters()[0].designSlots)
        if (int(s) == 0x47) ++remaining;
    CHECK(remaining == 1);
}

// P2 — a second command with the last Colonizer spent REFUSES and mutates
// nothing (predicate 0x3b01a; the vendor's refusals are silent).
TEST(create_colony_needs_a_colonizer_t631) {
    REQUIRE_DATA();
    // Predicate 0x3b01a alone (the planet is unowned, so 0x3b052 passes): a
    // carrier with an EMPTY design ring cannot colonize. The refusal is
    // SILENT and mutates nothing — the gizmo consume 0x3b02c runs only after
    // the predicates pass.
    auto c = fixture();
    auto sh2 = carrier(ag::kPlayer, 1, 0);  // colonizer aboard: NONE
    c.setOrbitersForTest(std::vector<ag::ShipInTransit>{sh2});
    const int cell2 = freeSurfaceCell(c, 1, false);
    CHECK(cell2 >= 0);
    CHECK(!c.createColony(ag::kPlayer, -1, 0, cell2));  // 0x3b01a refuse
    CHECK(c.starOwner(1) < 0);                          // nothing mutated
    CHECK(!coloniseEvents(c, ag::kPlayer));
    CHECK(cbAtCell(c, 1, cell2) == 0);
    // And after ONE successful commit the module is spent, so a second
    // commit by the same ship is refused by the very same predicate.
    auto c2 = fixture();
    auto sh = carrier(ag::kPlayer, 1, 1);
    c2.setOrbitersForTest(std::vector<ag::ShipInTransit>{sh});
    const int cell = freeSurfaceCell(c2, 1, false);
    CHECK(c2.createColony(ag::kPlayer, -1, 0, cell));
    CHECK(c2.orbiters()[0].designFilled == 0);
    // Hand the star back to UNOWNED so 0x3b052 passes and the ONLY thing
    // that can refuse again is the spent-colonizer predicate.
    c2.setStarOwnerForTest(1, -1);
    CHECK(!c2.createColony(ag::kPlayer, -1, 0, cell));
    CHECK(c2.starOwner(1) < 0);
}

// P3 — predicate 0x3b052: an OWNED planet refuses, and because the port
// refuses BEFORE the consume the gizmo survives. The vendor's own guard at
// 0x3b052 reports error string 0x1ea2 and falls through WITHOUT returning,
// but its button predicate 0x3d444 already hid the button when the planet was
// owned — so the reachable behaviour is identical and the port never spends
// a module on a planet the button would not have offered.
TEST(create_colony_owned_planet_refuses_t631) {
    REQUIRE_DATA();
    auto c = fixture();
    c.setStarOwnerForTest(1, 2);  // someone else already owns it
    auto sh = carrier(ag::kPlayer, 1, 1);
    c.setOrbitersForTest(std::vector<ag::ShipInTransit>{sh});
    const int cell = freeSurfaceCell(c, 1, false);
    CHECK(cell >= 0);
    CHECK(!c.createColony(ag::kPlayer, -1, 0, cell));
    CHECK(c.starOwner(1) == 2);                       // not taken
    CHECK(c.orbiters()[0].designFilled == 1);         // gizmo NOT spent
    CHECK(!coloniseEvents(c, ag::kPlayer));
    CHECK(cbAtCell(c, 1, cell) == 0);                 // no Colony Base placed
}

// P5 — the item-5 placement legs: ROCK vetoes (rule D 0x38519, Colony Base's
// FLAG byte is 0 so the item-38 exemption does not apply), an occupied cell
// vetoes (activator 0x38840 mode 0 will not overwrite a slot), and a RING
// cell vetoes (the item<31 surface XOR 0x384e0/0x38515).
TEST(create_colony_cell_vetoes_t631) {
    REQUIRE_DATA();
    auto c = fixture();
    const int rock = freeSurfaceCell(c, 1, /*rock=*/true);
    const int freeCell = freeSurfaceCell(c, 1, /*rock=*/false);
    auto sh = carrier(ag::kPlayer, 1, 1);
    c.setOrbitersForTest(std::vector<ag::ShipInTransit>{sh});
    if (rock >= 0) {
        CHECK(!c.createColony(ag::kPlayer, -1, 0, rock));  // 0x38519
        CHECK(c.starOwner(1) < 0);
        CHECK(c.orbiters()[0].designFilled == 1);
    }
    // A ring cell is not a surface cell: the item-5 XOR vetoes it.
    const int ring = c.planetAt(1).surfaceCells;
    CHECK(!c.createColony(ag::kPlayer, -1, 0, ring));
    CHECK(c.starOwner(1) < 0);
    // An OCCUPIED cell refuses (the activator will not overwrite). Occupy it
    // with the Colony Base itself via one successful commit, then refuse a
    // second commit onto the same cell.
    CHECK(c.createColony(ag::kPlayer, -1, 0, freeCell));
    CHECK(c.starOwner(1) == ag::kPlayer);
    // Hand the star back to UNOWNED so predicate 0x3b052 passes and the ONLY
    // thing that can refuse the second commit is the occupied-cell leg.
    c.setStarOwnerForTest(1, -1);
    auto sh2 = carrier(ag::kPlayer, 1, 1);
    std::vector<ag::ShipInTransit> two{c.orbiters()[0], sh2};
    c.setOrbitersForTest(two);
    CHECK(!c.createColony(ag::kPlayer, -1, 1, freeCell));  // occupied
    CHECK(c.orbiters()[1].designFilled == 1);              // NOT spent
    CHECK(c.starOwner(1) < 0);
}

// P6 — a ship in TRANSIT has no orbit cell, so the vendor never builds its
// ship-cell popup (the branch is entered through the cell byte 0x17) and the
// commit has no subject: refuse.
TEST(create_colony_needs_an_orbiting_ship_t631) {
    REQUIRE_DATA();
    auto c = fixture();
    ag::ShipInTransit sh = carrier(ag::kPlayer, 0, 1);
    sh.orbitStar = -1;  // kind-4 analog: in system / transit
    c.setFleetForTest(std::vector<ag::ShipInTransit>{sh});
    const int cell = freeSurfaceCell(c, 1, false);
    CHECK(cell >= 0);
    CHECK(!c.createColony(ag::kPlayer, /*fleetIdx=*/0, -1, cell));
    CHECK(c.starOwner(1) < 0);
    // A stale row key refuses too.
    CHECK(!c.createColony(ag::kPlayer, -1, 7, cell));
    CHECK(!c.createColony(ag::kPlayer, 3, -1, cell));
}

// P7 — the popup belongs to the ship's owner: a foreign owner cannot spend
// another empire's Colonizer.
TEST(create_colony_foreign_owner_refuses_t631) {
    REQUIRE_DATA();
    auto c = fixture();
    auto sh = carrier(/*owner=*/1, 1, 1);
    c.setOrbitersForTest(std::vector<ag::ShipInTransit>{sh});
    const int cell = freeSurfaceCell(c, 1, false);
    CHECK(!c.createColony(ag::kPlayer, -1, 0, cell));  // not our ship
    CHECK(c.starOwner(1) < 0);
    CHECK(c.orbiters()[0].designFilled == 1);
    // The owner itself succeeds.
    CHECK(c.createColony(1, -1, 0, cell));
    CHECK(c.starOwner(1) == 1);
    CHECK(c.orbiters()[0].designFilled == 0);
}

// P8 — the SHIP-CELL POPUP ID SET (builder 0x3d3e6..0x3d503, push order).
// Vendor order: 52 (colonizer && unowned), 57 (invasion && owned-by-other),
// 55 unconditional, 56 (own active Orbital Docks), then the shared tail 53
// (item != 5) + 51. Automate never appears on a ship cell (checker rule F
// 0x385a0 vetoes item 35 there, so the caller's buildable(35) is false).
TEST(create_colony_popup_id_set_t631) {
    // tPUSH7 DATA GUARD (tPUSH6 P2 class, 8th occurrence): the tail of this
    // test builds a Campaign via fixture()/itemIdFor(), which reach tables()
    // and std::abort() on a clone without extracted/ (test_create_colony_t631
    // .cpp:86/95/98). The pure popup-id checks above would run data-less, but
    // the guard is the FIRST statement per the tPUSH6 fix shape so the whole
    // test SKIPs rather than aborting the suite (census:
    // scripts/tPUSH5_find_dataless_aborters.py, 1058 tests individually).
    REQUIRE_DATA();
    auto noBuild = [](int) { return false; };
    // Colonizer aboard an UNOWNED planet, no docks: 52, 55, 53, 51.
    au::ShipPopupFacts f;
    f.carriesColonizer = true;
    f.planetUnowned = true;
    auto ids = au::popupButtonIds(0x17, noBuild, f);
    CHECK(ids.size() == 4);
    CHECK(ids[0] == au::kPbCreateColony);
    CHECK(ids[1] == au::kPbLeaveOrbit);
    CHECK(ids[2] == au::kPbAbandon);
    CHECK(ids[3] == au::kPbCancel);
    // Colonizer aboard an OWNED planet: no 52 (0x3d437 owner == 0xff fails).
    f.planetUnowned = false;
    auto ids2 = au::popupButtonIds(0x17, noBuild, f);
    CHECK(ids2.size() == 3);
    CHECK(ids2[0] == au::kPbLeaveOrbit);
    // Invasion module aboard a FOREIGN planet: 57 appears, 52 does not.
    au::ShipPopupFacts g;
    g.carriesInvasion = true;
    g.ownedByOther = true;
    auto ids3 = au::popupButtonIds(0x17, noBuild, g);
    CHECK(ids3.size() == 4);
    CHECK(ids3[0] == au::kPbInvade);
    CHECK(ids3[1] == au::kPbLeaveOrbit);
    CHECK(ids3[2] == au::kPbAbandon);
    CHECK(ids3[3] == au::kPbCancel);
    // Invasion module on an UNOWNED planet: 0x3d488 requires owner != 0xff,
    // so no Invade button (you cannot invade an unowned world).
    au::ShipPopupFacts h;
    h.carriesInvasion = true;
    h.planetUnowned = true;
    auto ids4 = au::popupButtonIds(0x17, noBuild, h);
    CHECK(ids4.size() == 3);
    CHECK(ids4[0] == au::kPbLeaveOrbit);
    // Own active Orbital Docks adds 56 after 55 (0x3d4a5..0x3d4e9).
    au::ShipPopupFacts k;
    k.carriesColonizer = true;
    k.planetUnowned = true;
    k.activeOwnDocks = true;
    auto ids5 = au::popupButtonIds(0x17, noBuild, k);
    CHECK(ids5.size() == 5);
    CHECK(ids5[1] == au::kPbLeaveOrbit);
    CHECK(ids5[2] == au::kPbRefit);
    CHECK(ids5[3] == au::kPbAbandon);
    CHECK(ids5[4] == au::kPbCancel);
    // Automate: the pure law function passes the caller's checker verdict
    // through unchanged (its contract — it never re-implements 0x3830c), so
    // the rule-F veto lives in the CALLER's checker. Assert that where it
    // lives: placementBlock (the port's 0x3830c) vetoes item 35 on a cell
    // whose item is Ship (0x385a0 je -> 0x385b5 xor edi,edi), so the real
    // popup call site can never push 58 for a ship cell.
    auto c = fixture();
    const int shipItem = itemIdFor("Ship");
    const int ringCell = c.planetAt(1).surfaceCells;
    auto sh = carrier(ag::kPlayer, 1, 1);
    sh.orbitCell = ringCell;  // the ring cell the ship's record hangs on
    c.setOrbitersForTest(std::vector<ag::ShipInTransit>{sh});
    c.addItemAtCellForTest(1, shipItem, ringCell);  // cell byte1 == 0x17
    CHECK(ascend::ui::placementBlock(c, 1, 35, ringCell) ==
          ascend::ui::PlacementBlock::NotAutomatable);  // 0x385a0
    const int shipCellItem = c.cellItemOccupied(1, ringCell);
    CHECK(shipCellItem == shipItem);  // 0x17: the ship-cell branch is entered
    auto ids6 = au::popupButtonIds(
        shipCellItem,
        [&](int item) {
            // The ui.cpp call site's checker: free-pop + REQUIRES + placement.
            return ascend::ui::placementBlock(c, 1, item, ringCell) ==
                   ascend::ui::PlacementBlock::None;
        },
        k);
    for (int id : ids6) CHECK(id != au::kPbAutomate);
    CHECK(ids6[0] == au::kPbCreateColony);  // facts still drive 52
    // The SURFACE-cell paths are unchanged by the new default argument (the
    // pre-t631 2-arg call sites keep their exact answers).
    auto surfIds = au::popupButtonIds(7, [](int item) { return item == 35; });
    CHECK(surfIds.size() == 3);
    CHECK(surfIds[0] == au::kPbAbandon);
    CHECK(surfIds[1] == au::kPbAutomate);
    CHECK(surfIds[2] == au::kPbCancel);
    // Every ship-branch id now has a label AND a dispatch site, so the
    // input-surface audit's DEAD AFFORDANCES count drops to zero.
    CHECK(std::string(au::popupButtonLabel(au::kPbCreateColony)) ==
          "Create Colony");
    CHECK(std::string(au::popupButtonLabel(au::kPbLeaveOrbit)) == "Leave Orbit");
    CHECK(std::string(au::popupButtonLabel(au::kPbRefit)) == "Refit");
    CHECK(std::string(au::popupButtonLabel(au::kPbInvade)) == "Invade");
}

// P9 (t631-SHIPINPROG c) — A QUEUED SHIP CELL IS NOT A SHIP CELL. The
// vendor's popup branch reads TWO words of the slot: BYTE1 (the occupancy
// byte the ORDER writes at 0x38b1b) at 0x3d3c5, then WORD[cell+0x2] bit0 (the
// ACTIVE bit, set only at completion 0x3917a) at 0x3d3e7/0x3d3f5 — and
// `je 0x3d506` sends a NOT-ACTIVE cell to the shared tail. So a ship build
// that is still UNDER CONSTRUCTION is offered neither Leave Orbit (0x3d49a)
// nor Refit (0x3d4a5): only the tail's 53 Abandon (byte1 != 5) and 51 Cancel
// (0x3d591). The port keyed the branch on the occupancy view alone
// (cellItemOccupied = ACTIVE UNION the pending pair), so a mid-build ship
// offered two buttons whose legs resolve the cell's ship record — which the
// port does not create until completion — and both silently refused. The
// player's only working button there is Abandon, whose leg DOES cancel the
// queue (abandonCell 0x38a05 inactive leg / 0x38a13 +0x52 key).
TEST(queued_ship_cell_offers_only_abandon_and_cancel_t631shipinprog) {
    REQUIRE_DATA();
    auto c = fixture();
    const int star = 0;                       // player-owned
    const int ship = itemIdFor("Ship");
    const int ring = c.planetAt(star).surfaceCells;   // an orbital slot
    c.setPopForTest(star, c.popCapAt(star));  // free pop for the Ship UPOP
    // ORDER a ship into the ring cell. The occupancy view sees the item
    // (0x38b1b byte1 write == the port's cellItemOccupied); the ACTIVE view
    // (cellItemAt == the port's items/itemCells set, word2 bit0) does not.
    // If this CHECK fails the pin below is vacuous — it must PASS for the
    // assertions after it to mean anything.
    CHECK(c.orderProject(star, ship, ring));
    CHECK(c.pendingItemFor(star) == ship);
    CHECK(c.pendingCellFor(star) == ring);
    CHECK(c.cellItemOccupied(star, ring) == ship);   // byte1 view: Ship
    CHECK(c.cellItemAt(star, ring) < 0);             // bit0 view: NOT active
    // The ui call site passes (occupancy byte, checker, facts, ACTIVE bit).
    const bool active = c.cellItemAt(star, ring) >= 0;
    au::ShipPopupFacts facts;   // no ship record exists mid-build, so no facts
    auto ids = au::popupButtonIds(
        ship, [&](int item) { return item == 35 && active; }, facts, active);
    CHECK(ids.size() == 2);
    CHECK(ids[0] == au::kPbAbandon);   // 0x3d506 (byte1 0x17 != 5)
    CHECK(ids[1] == au::kPbCancel);    // 0x3d591
    for (int id : ids) {
        CHECK(id != au::kPbLeaveOrbit);  // 0x3d49a: branch not entered
        CHECK(id != au::kPbRefit);       // 0x3d4a5: branch not entered
        CHECK(id != au::kPbAutomate);    // rule F 0x385a0 vetoes 35 on 0x17
    }
    // And the button that IS offered works: Abandon cancels the queue.
    CHECK(c.abandonCell(star, ring));
    CHECK(c.pendingItemFor(star) == -1);
    CHECK(c.pendingCellFor(star) == -1);
    // CONTROL: the same cell with the ship COMPLETED (ACTIVE) takes the ship
    // branch and offers Leave Orbit again.
    c.addItemAtCellForTest(star, ship, ring);
    const bool active2 = c.cellItemAt(star, ring) >= 0;
    CHECK(active2);
    auto ids2 = au::popupButtonIds(ship, [](int) { return false; },
                                   au::ShipPopupFacts{}, active2);
    CHECK(ids2.size() == 3);
    CHECK(ids2[0] == au::kPbLeaveOrbit);
    CHECK(ids2[1] == au::kPbAbandon);
    CHECK(ids2[2] == au::kPbCancel);
}
