// SPDX-License-Identifier: GPL-3.0-or-later

// t631-SHIPORDER PIN (user defect General-4: "Planets are colonized only by
// visiting an empty planet with a ship that is equipped with a colonizer
// module" — scratchpad/t631-build-notes.txt). t631-FREEPLANET (commit
// dfadf67f) removed the illegal sim-side auto-launch for the human player
// (vendor FUN_00040178 0x401ae/0x401b0 forces the LOCAL PLAYER's idle ships
// to HOLD; the auto chooser 0x402c4 is AI/autoplay-only, autoplay flag
// ds:0x10ba4 == 0 in 317/317 banked saves). That left the port with NO path
// that moves a human ship. This file pins the order path that closes it:
//
//   VENDOR LAWS implemented (all cited in docs/re/_wip_t631SHIPORDER.md;
//   no new vendor measurement this iteration — the click ROAD is
//   unreachable-by-capture territory, ships.md S49/S51/S53, so the port's
//   select-then-click affordance is a labelled port choice and the law pins
//   below test the SEMANTICS, not the widget):
//     * one lane hop per turn toward the focus, re-issued every mover pass
//       (issuer FUN_00041260 case-1 0x41adf..0x41b60 gradient hop; T4
//       round-robin "one sub-turn per day until the ship arrives",
//       docs/re/ships.md S16/S17);
//     * NO range reject on the issue path (S11 SCALE STATUS: drive Level
//       never appears in an issue/completion distance compare);
//     * an orbiting ship leaves orbit FIRST (0x22127 kind 3->4 + item-23
//       cell free — the already-ported shipLeaveOrbit);
//     * the CLAIM at an unowned arrival is NOT the march endpoint
//       (t631-COLONIZE-EXEC / D46): the 0x41cf9 transport trio is the
//       AI/aggregate chooser's settlement RESOLVER; the human claim is the
//       Create Colony button commit leg 0x3aff0 (Campaign::createColony);
//     * arrival LANDS the ship (FUN_00039810 kind-3 store, ring slot item-23
//       binding: the first empty ring slot takes byte1 := 0x17).
//
// PINS:
//   P1 colonizer transport marches and LANDS at an unowned star and claims
//      NOTHING (t631-COLONIZE-EXEC / D46: arrival is not the human trigger;
//      the claim is the Create Colony commit leg 0x3aff0), binding a ring
//      slot on landing (FUN_00039810 byte1 := 0x17).
//   P2 the SAME ship WITHOUT the colonizer arrives, lands, claims NOTHING.
//   P3 multi-hop order advances EXACTLY one lane per turn, arrives, claims
//      nothing.
//   P4 refusals: own star, unreachable star, foreign owner, stale row.
//   P5 an orbiter ordered away leaves orbit (kind 3 -> 4) and frees its
//      build cell (shipLeaveOrbit law 0x49de0 cell-keyed free).
//   P6 the AGGREGATE AI launch leg is untouched by the march/claim split
//      (the AI's claim stays: the launch IS the chooser 0x4105c's product).
//   P0..P8 for the Create Colony COMMIT itself live in
//   tests/test_create_colony_t631.cpp.
#include "game/campaign.h"
#include "harness.h"

#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

namespace ag = ascend::game;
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
        auto st = ag::StarStats::load((kRepo / "extracted/ascend00/starstat.txt").string(), &err);
        if (!st) std::abort();
        x.stats = *st;
        x.names = ag::loadStarNames((kRepo / "extracted/ascend00/names.txt").string(), &err);
        if (x.names.empty()) std::abort();
        x.tree = ag::ResearchTree::loadFromFile((kRepo / "extracted/ascend00/restree.txt").string(), err);
        x.items = ag::loadPlanItems((kRepo / "extracted/ascend00/planitem.txt").string(), err);
        if (x.items.size() != 39) std::abort();
        x.gizmos = ag::loadGizmos((kRepo / "extracted/ascend00/gizmos.txt").string(), err);
        if (x.gizmos.size() != 76) std::abort();
        for (int i = 0; i < 2; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
            if (!df.loadFromFile(path, &err)) std::abort();
            x.ai.push_back(std::move(df));
        }
        return x;
    }();
    return t;
}

// CHAIN Home(0, player) - Mid(1, unowned) - Far(2, unowned) - Yard(3, owner 1)
// - HomeB(4, owner 2).  Star 5 sits OFF the chain (no lane) for the
// unreachable-order refusal.
ag::Campaign fixture() {
    const Tables& t = tables();
    ag::Galaxy g;
    const char* nm[6] = {"Home", "Mid", "Far", "Yard", "HomeB", "Isolated"};
    for (int i = 0; i < 6; ++i) {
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
    for (int i = 0; i + 1 < 4; ++i) g.lanes.push_back({i, i + 1});
    g.lanes.push_back({3, 4});  // star 5 gets NO lane (unreachable)
    ag::CampaignConfig cfg;
    cfg.seed = 4243;
    cfg.aiCount = 2;
    cfg.freeForAll = false;
    std::string err;
    ag::Campaign c(cfg, g, &t.tree, t.items, t.gizmos, {t.ai[0], t.ai[1]}, {}, &err);
    if (!err.empty()) std::abort();
    c.setStarOwnerForTest(0, ag::kPlayer);
    c.setStarOwnerForTest(3, 1);
    c.setStarOwnerForTest(4, 2);
    // HOME SEEDING (pickHomeStars) already assigned owners at construction
    // (this seed picks 3/1/4), so the march targets are FORCED unowned here
    // — same idiom the t631-FREEPLANET fixture uses for its free planets.
    c.setStarOwnerForTest(1, -1);
    c.setStarOwnerForTest(2, -1);
    return c;
}

int itemIdFor(const std::string& name) {
    const Tables& t = tables();
    for (size_t i = 0; i < t.items.size(); ++i)
        if (t.items[i].name == name) return static_cast<int>(i);
    std::abort();
}

// gizmos.txt row 71 "Colonizer" == cidx 0x47 (shipsim.h kCidxColonizer, the
// 0x49b9b recalc leg). Pinned here so a gizmos.txt row-order change breaks
// this test, not the game silently.
int colonizerCidx() {
    const Tables& t = tables();
    for (size_t i = 0; i < t.gizmos.size(); ++i)
        if (t.gizmos[i].name == "Colonizer") return int(i);
    std::abort();
}

bool coloniseEvents(const ag::Campaign& c, int owner) {
    const std::string needle = "owner " + std::to_string(owner) + " colonised";
    int n = 0;
    for (const auto& e : c.events())
        if (e.text.find(needle) != std::string::npos) ++n;
    return n > 0;
}

ag::ShipInTransit makeOrbiter(int owner, int star) {
    ag::ShipInTransit sh;
    sh.owner = owner;
    sh.from = star;
    sh.target = star;
    sh.orbitStar = star;  // kind-3 analog
    return sh;
}

}  // namespace

TEST(shiporder_arrival_never_claims_t631) {
    REQUIRE_DATA();
    // t631-COLONIZE-EXEC (D46) REVERSES THIS TEST'S ORIGINAL ASSERTION.
    // The original pinned the arrival CLAIM, which was a ROLE ERROR: the
    // 0x41cf9/0x41d5e/0x41d64/0x41d7b trio is the AI/aggregate chooser's
    // SETTLEMENT RESOLVER (chooser 0x4105c is fed the carrier at 0x40228 —
    // the LAUNCH implies the colonizer), while the human trigger is the
    // Create Colony BUTTON commit leg 0x3aff0. EVIDENCE-ROLE LAW D46: a
    // RESOLVER never licenses an automatic TRIGGER. The human arrival below
    // therefore LANDS and claims NOTHING; the claim is Campaign::createColony
    // (pinned in test_create_colony_t631).
    auto c = fixture();
    auto sh = makeOrbiter(ag::kPlayer, 0);
    sh.designSlots[0] = uint8_t(colonizerCidx());
    sh.designFilled = 1;
    c.setOrbitersForTest(std::vector<ag::ShipInTransit>{sh});
    CHECK(c.fleet().empty());

    const int idx = c.issueShipOrder(ag::kPlayer, -1, 0, /*target*/ 1);
    CHECK(idx >= 0);
    CHECK(c.orbiters().empty());           // kind 3 -> 4 (leave-orbit law)
    CHECK(c.starOwner(1) != ag::kPlayer);  // no instant claim

    c.advance();
    // ONE hop lands on the focus the same boundary — and that is ALL it does.
    CHECK(c.starOwner(1) != ag::kPlayer);   // NO CLAIM (D46)
    CHECK(!coloniseEvents(c, ag::kPlayer)); // no Colony Report either
    CHECK(c.fleet().empty());               // landed ships live in orbiters_
    // The landing law FUN_00039810 still runs: kind-3 store + the RING-SLOT
    // BINDING (the first EMPTY ring slot takes byte1 := 0x17, so the planet
    // view resolves the ship through the cell like a built one).
    bool landed = false, bound = false;
    for (const auto& s : c.orbiters()) {
        if (s.owner != ag::kPlayer || s.orbitStar != 1) continue;
        landed = true;
        const auto& pl = c.planetAt(1);
        for (size_t i = 0; i < pl.items.size(); ++i)
            if (pl.items[i] == itemIdFor("Ship") &&
                pl.itemCells[i] == s.orbitCell)
                bound = true;
    }
    CHECK(landed);
    CHECK(bound);  // 0x39810 ring-slot binding, orbitCell != -1
}

TEST(shiporder_no_colonizer_arrives_but_never_claims_t631) {
    REQUIRE_DATA();
    auto c = fixture();
    // The SAME ship with an EMPTY design ring: the user's General-4 negative.
    // The vendor's landing gate FUN_00039810 requires the capture check
    // FUN_00039a00 for a NON-transport, and an unowned planet admits no
    // capture — so the ship arrives, lands, and claims NOTHING.
    auto sh = makeOrbiter(ag::kPlayer, 0);
    c.setOrbitersForTest(std::vector<ag::ShipInTransit>{sh});
    CHECK(c.issueShipOrder(ag::kPlayer, -1, 0, 1) >= 0);
    c.advance();
    CHECK(c.starOwner(1) != ag::kPlayer);   // NO claim without the module
    CHECK(!coloniseEvents(c, ag::kPlayer));
    bool landed = false;
    for (const auto& s : c.orbiters())
        if (s.owner == ag::kPlayer && s.orbitStar == 1) landed = true;
    CHECK(landed);  // arrival still LANDS (FUN_00039810 kind-3 store)
}

TEST(shiporder_marches_one_lane_per_turn_t631) {
    REQUIRE_DATA();
    auto c = fixture();
    // Home(0) -> Far(2) is TWO lanes. The vendor mover walks one lane per
    // pass (S16 T4 "one sub-turn per day until the ship arrives"), so the
    // ship must be mid-lane at turn+1 and arrive no earlier than turn+2.
    auto sh = makeOrbiter(ag::kPlayer, 0);
    sh.designSlots[0] = uint8_t(colonizerCidx());
    sh.designFilled = 1;
    c.setOrbitersForTest(std::vector<ag::ShipInTransit>{sh});
    CHECK(c.issueShipOrder(ag::kPlayer, -1, 0, /*target*/ 2) >= 0);

    c.advance();  // hop 1: 0 -> 1
    CHECK(!c.fleet().empty());
    CHECK(c.fleet()[0].target == 1);          // mid-lane at the FIRST hop
    CHECK(c.fleet()[0].orderTarget == 2);     // focus persists (re-issue law)
    CHECK(c.starOwner(2) != ag::kPlayer);     // not arrived yet

    c.advance();  // hop 2: 1 -> 2, arrival in the same pass
    // t631-COLONIZE-EXEC (D46): arrival LANDS; it does NOT claim. The claim
    // is the Create Colony commit leg 0x3aff0, not the march endpoint.
    CHECK(c.starOwner(2) != ag::kPlayer);
    CHECK(c.fleet().empty());
    bool landed = false;
    for (const auto& s : c.orbiters())
        if (s.owner == ag::kPlayer && s.orbitStar == 2) landed = true;
    CHECK(landed);
}

TEST(shiporder_refusals_t631) {
    REQUIRE_DATA();
    auto c = fixture();
    auto sh = makeOrbiter(ag::kPlayer, 0);
    c.setOrbitersForTest(std::vector<ag::ShipInTransit>{sh});
    // Own star: nothing to order (target == current star).
    CHECK(c.issueShipOrder(ag::kPlayer, -1, 0, 0) == -1);
    // Star 5 has NO lane from anywhere: no gradient path -> refuse (the
    // vendor's failed gradient scan asserts FUN_0002a428; the port refuses).
    CHECK(c.issueShipOrder(ag::kPlayer, -1, 0, 5) == -1);
    // Out-of-range target.
    CHECK(c.issueShipOrder(ag::kPlayer, -1, 0, 99) == -1);
    // FOREIGN OWNER: only the owner issues (the HOLD law makes the human the
    // only order-giving owner anyway, but the API must not let a caller move
    // another empire's ship).
    CHECK(c.issueShipOrder(1, -1, 0, 1) == -1);
    // Stale row keys.
    CHECK(c.issueShipOrder(ag::kPlayer, -1, 7, 1) == -1);
    CHECK(c.issueShipOrder(ag::kPlayer, 3, -1, 1) == -1);
    // Nothing moved.
    CHECK(c.orbiters().size() == 1);
    CHECK(c.fleet().empty());
    CHECK(c.starOwner(1) != ag::kPlayer);
}

TEST(shiporder_order_makes_an_orbiter_leave_orbit_t631) {
    REQUIRE_DATA();
    auto c = fixture();
    // The leave-orbit law (0x22127 kind 3->4 + the CELL-KEYED item-23 free
    // 0x49de0, already ported in shipLeaveOrbit): an orbiter bound by a build
    // cell releases THAT cell (not a stranger's) when its order sends it out.
    const int shipItem = itemIdFor("Ship");
    auto sh = makeOrbiter(ag::kPlayer, 0);
    sh.orbitCell = 30;  // an orbital ring cell (surfaceCells + ring index)
    c.setOrbitersForTest(std::vector<ag::ShipInTransit>{sh});
    c.addItemAtCellForTest(0, shipItem, 30);
    CHECK(c.issueShipOrder(ag::kPlayer, -1, 0, 1) >= 0);
    CHECK(c.orbiters().empty());   // kind 3 -> 4: out of the orbit vector
    CHECK(c.fleet().size() == 1);  // and in the transit vector
    CHECK(c.fleet()[0].owner == ag::kPlayer);
    CHECK(c.fleet()[0].from == 0);
    // The build cell the ship vacated is free again (shipLeaveOrbit's
    // cell-keyed free): no item-23 entry holds cell 30 any more.
    bool cellFree = true;
    const auto& pl = c.planetAt(0);
    for (size_t i = 0; i < pl.items.size(); ++i)
        if (pl.items[i] == shipItem && pl.itemCells[i] == 30) cellFree = false;
    CHECK(cellFree);
}

TEST(shiporder_aggregate_ai_launch_untouched_t631) {
    REQUIRE_DATA();
    // The march/claim split must not touch the AI's aggregate launch model
    // (the t631-FREEPLANET P2 pin restated on the NEW code path): an AI with
    // tech + yard + industry still colonises an unowned neighbour with no
    // order path involved, and no ordered ship exists in that run.
    auto c = fixture();
    c.setAllTechs(1, true);
    c.addItemForTest(3, itemIdFor("Shipyard"));
    c.setIndustryForTest(1, 1000.0);
    bool colonised = false;
    for (int t = 0; t < 20 && !colonised; ++t) {
        c.advance();
        colonised = (c.starOwner(2) == 1) || (c.starOwner(1) == 1);
        for (const auto& s : c.fleet())
            CHECK(s.orderTarget < 0);  // aggregate launches carry no order
    }
    CHECK(colonised);
}
