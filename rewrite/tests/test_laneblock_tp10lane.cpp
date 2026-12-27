// SPDX-License-Identifier: GPL-3.0-or-later
// tP10-LANEBLOCK-PORT — the [lane+0x23] bit-1 BLOCKED-LANE MARKER spend legs
// (docs/re/_wip_tP10LANEBLOCKPORT.md F1..F6).
// THE VENDOR CHAIN this pins (all addresses from the WIP doc, runtime code
// bytes of the live save via scripts/tT377POL_decode.py):
//   TRIGGER   the mode-1 LANE clip -> msg 0x322 action 4 -> handler 0x4ca50
//             (tP10-SHIPCMD-L6 chain, ported as Campaign::requestAttackLane).
//   PREDICATE 0x4cb99 accept-AND (afford AND range AND TARGETLANE) and the
//             edx==1 spend gate 0x4cbcb (tP10-SHIPL6-FIRE F12/F13: the spend
//             call IS the order commit, no per-turn re-fire).
//   EFFECT    the commit tail:
//             0x4cbe9 cmp byte [design+0x32],0 / 0x4cbf3 cmp dword
//             [design+0x52],1 -> 0x4cbfd `and byte [lane+0x23],0xfd`:
//               a cat-0 WEAPON whose Level > 1 CLEARS the marker (the +0x52
//               accumulator == the file Level column on every cat-0 row,
//               probe F1: 10/10 cat-0 rows agree on +0x3e AND +0x52, and
//               every non-cat-0 row reads +0x52 == 0 — the CLEAR leg is
//               gated on cat==0 first, so SimDesign::level is the field);
//             0x4cd79 `cmp cl,0x20; je 0x4cc0e` -> `or byte [lane+0x23],2`:
//               cidx 0x20 (gizmos.txt row 32 "Lane Blocker", tuple
//               (5,3,40,0) value-unique, 76/76 live/file index identity F4)
//               SETS the marker;
//             0x4cc1f (cidx 0x3e, row 62 "Lane Endoscope"): the parent-or —
//               picks the lane END the ship is NOT at (the same rule as the
//               0x4cad1 aim choice) and ORs 1<<[ship+0x56] (the owner) into
//               that STAR record's +0x17 (the port analog starSelVis_).
//   CONSUMER  0x49a21 `test byte [lane+0x23],2; jne -> DENIED` (arrival
//             admission FUN_000499f8; sim-side port ShipSim::starArrivalComplete
//             pinned by test_shipsim_t363). Campaign-side the port marches
//             one hop per turn, so laneHopFrom denies the hop (the deny
//             lands at the hop boundary — labelled granularity seam).
//   NAMED UNPORTED (F6): the issuer leg 0x41b42 responds to a blocked chosen
//   hop by ARMING the ship against that lane instead of moving; no player
//   trigger is mapped for it (D46) so the port does not invent one. The
//   magnetron leg 0x4ccfe and the destabilizer walk 0x4cc40 are likewise
//   named, unported.
#include "game/campaign.h"
#include "game/camsave.h"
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

// Four stars in a line with three lanes: 0-1-2-3. Star x = 100*i.
ag::Campaign fixture() {
    const Tables& t = tables();
    ag::Galaxy g;
    for (int i = 0; i < 4; ++i) {
        ag::Star st;
        ag::Planet pl;
        pl.index = 0;
        pl.name = "I";
        st.id = i;
        st.x = 100 * i;
        st.y = 0;
        st.name = "L" + std::to_string(i);
        st.planets.push_back(pl);
        g.stars.push_back(st);
    }
    for (int i = 0; i + 1 < 4; ++i) g.lanes.push_back({i, i + 1});
    ag::CampaignConfig cfg;
    cfg.seed = 4246;
    cfg.aiCount = 2;
    cfg.freeForAll = false;
    std::string err;
    ag::Campaign c(cfg, g, &t.tree, t.items, t.gizmos, {t.ai[0], t.ai[1]}, {}, &err);
    if (!err.empty()) std::abort();
    c.setStarOwnerForTest(0, ag::kPlayer);
    return c;
}

// A kind-4 in-system field ship at star `star`, posX on the star's x.
ag::ShipInTransit fieldShip(int owner, int star, float x = 0.f) {
    ag::ShipInTransit sh;
    sh.owner = owner;
    sh.from = star;
    sh.target = star;
    sh.orbitStar = -1;
    sh.posX = x;
    return sh;
}

// THE F4 IDENTITY PIN: the port's gizmo index IS the vendor cidx because the
// live design table index == the gizmos.txt row index on 76/76 rows, and the
// four rows this test fires carry the measured tuples.
void checkRows(const ag::Campaign& c) {
    struct Want { int idx; const char* name; int cat; int power; int range; int level; };
    const Want want[] = {
        {0, "Mass Barrage Gun", 0, 1, 25, 1},
        {1, "Fourier Missiles", 0, 1, 40, 2},
        {32, "Lane Blocker", 5, 3, 40, 0},
        {60, "Lane Magnetron", 5, 10, 50, 0},
        {62, "Lane Endoscope", 5, 10, 50, 0},
    };
    for (const Want& w : want) {
        const ag::Gizmo* gz = c.gizmoAt(w.idx);
        CHECK(gz != nullptr);
        if (!gz) continue;
        CHECK(gz->name == std::string(w.name));
        CHECK(int(gz->cat) == w.cat);
        CHECK(gz->power == w.power);
        CHECK(gz->range == w.range);
        CHECK(gz->level == w.level);
        CHECK((gz->flags & 2) != 0);   // every one carries TARGETLANE (0x2)
    }
}

// Lane 0 joins stars 0 (x=0) and 1 (x=100): d=100, mouth length k =
// 25/22*100 + 2000 = 2113.636... The shooter parks at x = k - 100 (100 units
// from the A-end mouth — inside every budget used below, and the EQUAL-PASS
// boundary itself is pinned in test_attackreq_tp10l6, not here).
constexpr double kMouthLane0 = 25.0 / 22.0 * 100.0 + 2000.0;
constexpr float kShooterX = float(kMouthLane0 - 100.0);

}  // namespace

TEST(laneblock_row_identity_tp10lane) {
    REQUIRE_DATA();
    auto c = fixture();
    checkRows(c);
}

TEST(laneblock_set_and_deny_tp10lane) {
    REQUIRE_DATA();
    auto c = fixture();
    const int kBlocker = 32, kClearer = 1, kLevelOne = 0, kMagneto = 60;
    // Open lane: the hop 0->1 is offered for a 0->3 order.
    CHECK(c.laneHopFrom(0, 3, ag::kPlayer) == 1);
    CHECK(!c.laneMarkerClosed(0));
    auto sh = fieldShip(ag::kPlayer, 0, kShooterX);
    c.setFleetForTest({sh});
    // SET: fire the Lane Blocker at lane 0 (0x4cd7c `cmp cl,0x20; je 0x4cc0e`).
    CHECK(c.requestAttackLane(ag::kPlayer, 0, kBlocker, 0));
    CHECK(c.laneMarkerClosed(0));
    // THE DENY PATH'S FIRST LIVE WITNESS: 0x49a21's deny shape, at hop
    // granularity — the order stands, the hop is not offered.
    CHECK(c.laneHopFrom(0, 3, ag::kPlayer) == -1);
    // The march holds position with the order standing (campaign.cpp march:
    // `next < 0` -> continue).
    c.setFleetForTest({fieldShip(ag::kPlayer, 0, kShooterX)});
    CHECK(c.issueShipOrder(ag::kPlayer, 0, -1, 3) >= 0);
    c.advance();
    CHECK(c.fleet()[0].target == 0);          // held at star 0
    CHECK(c.fleet()[0].orderTarget == 3);     // order stands
    // A cat-5 NON-blocker (the magnetron, cidx 0x3c — its leg 0x4ccfe is
    // named-unported) and a LEVEL-1 weapon change NOTHING (0x4cd79 falls
    // through for cidx != 0x20; 0x4cbf7 jles past the CLEAR for level <= 1).
    c.setFleetForTest({fieldShip(ag::kPlayer, 0, kShooterX)});
    CHECK(c.requestAttackLane(ag::kPlayer, 0, kMagneto, 0));
    CHECK(c.laneMarkerClosed(0));
    c.setFleetForTest({fieldShip(ag::kPlayer, 0, kShooterX)});
    CHECK(c.requestAttackLane(ag::kPlayer, 0, kLevelOne, 0));
    CHECK(c.laneMarkerClosed(0));
    // CLEAR: a cat-0 weapon with Level > 1 (Fourier Missiles level 2,
    // TARGETLANE bit set — the measured 8-row census, F4).
    c.setFleetForTest({fieldShip(ag::kPlayer, 0, kShooterX)});
    CHECK(c.requestAttackLane(ag::kPlayer, 0, kClearer, 0));
    CHECK(!c.laneMarkerClosed(0));
    CHECK(c.laneHopFrom(0, 3, ag::kPlayer) == 1);
    // A REFUSED request never touches the marker (flag gate 0x4cba7).
    int noLane = -1;
    for (int i = 0; i < 76; ++i) {
        const ag::Gizmo* gz = c.gizmoAt(i);
        if (gz && (gz->flags & 2) == 0) { noLane = i; break; }
    }
    CHECK(noLane >= 0);
    c.setFleetForTest({fieldShip(ag::kPlayer, 0, kShooterX)});
    CHECK(!c.requestAttackLane(ag::kPlayer, 0, noLane, 0));
    CHECK(!c.laneMarkerClosed(0));
}

TEST(laneblock_parent_or_endoscope_tp10lane) {
    REQUIRE_DATA();
    auto c = fixture();
    const int kEndoscope = 62;
    // The ship stands at the A end (star 0 is lane 0's a-end): the parent-or
    // 0x4cc21 picks the end the ship is NOT at -> star 1's +0x17 gets
    // 1<<owner. Unrelated star 3 stays untouched.
    CHECK(!c.starSelectableBy(1, ag::kPlayer));
    CHECK(!c.starSelectableBy(3, ag::kPlayer));
    auto sh = fieldShip(ag::kPlayer, 0, kShooterX);
    c.setFleetForTest({sh});
    CHECK(c.requestAttackLane(ag::kPlayer, 0, kEndoscope, 0));
    CHECK(c.starSelectableBy(1, ag::kPlayer));
    CHECK(!c.starSelectableBy(3, ag::kPlayer));
    // The endoscope is NOT a blocker: 0x4cd79's cidx test is 0x20 only.
    CHECK(!c.laneMarkerClosed(0));
    // FROM THE FAR END the pick flips (the same 0x4cad1 end-select the aim
    // leg uses): a ship at star 1 aims/or's star 0.
    auto sh2 = fieldShip(ag::kPlayer, 1, 100.f - float(kMouthLane0));
    c.setFleetForTest({sh2});
    CHECK(c.requestAttackLane(ag::kPlayer, 0, kEndoscope, 0));
    CHECK(c.starSelectableBy(0, ag::kPlayer));
}

TEST(laneblock_survives_save_tp10lane) {
    REQUIRE_DATA();
    const Tables& t = tables();
    auto c = fixture();
    auto sh = fieldShip(ag::kPlayer, 0, kShooterX);
    c.setFleetForTest({sh});
    CHECK(c.requestAttackLane(ag::kPlayer, 0, 32, 0));
    CHECK(c.laneMarkerClosed(0));
    const std::vector<uint8_t> bytes = ag::serializeCampaign(c);
    CHECK(!bytes.empty());
    ag::CampaignSaveTables tabs;
    tabs.tree = &t.tree;
    tabs.items = &t.items;
    tabs.gizmos = &t.gizmos;
    ag::DipFile d0, d1;
    std::string err;
    char path[256];
    std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race00.dip", ASCENDANCY_SOURCE_DIR);
    if (!d0.loadFromFile(path, &err)) std::abort();
    std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race01.dip", ASCENDANCY_SOURCE_DIR);
    if (!d1.loadFromFile(path, &err)) std::abort();
    tabs.aiDip = {d0, d1};
    auto c2 = ag::deserializeCampaign(bytes, tabs, &err);
    CHECK(c2 != nullptr);
    if (c2) {
        CHECK(c2->laneMarkerClosed(0));       // the marker survived
        CHECK(!c2->laneMarkerClosed(1));      // only lane 0 was blocked
        CHECK(c2->laneHopFrom(0, 3, ag::kPlayer) == -1);
    }
    // OLD-FILE TOLERANCE (no kSaveVersion bump — the F2 lesson): the marker
    // rides a TAIL after the bridge blob, so a file without it must still
    // load with every lane open. Truncating exactly the appended charVec
    // (u32 count + one byte per lane) reproduces a pre-port tail.
    std::vector<uint8_t> old = bytes;
    const size_t tail = 4 + 3;   // count word + 3 lanes
    CHECK(old.size() > tail);
    old.resize(old.size() - tail);
    std::string err2;
    auto c3 = ag::deserializeCampaign(old, tabs, &err2);
    CHECK(c3 != nullptr);
    if (c3) {
        CHECK(!c3->laneMarkerClosed(0));
        CHECK(!c3->laneMarkerClosed(1));
        CHECK(c3->laneHopFrom(0, 3, ag::kPlayer) == 1);
    }
}
