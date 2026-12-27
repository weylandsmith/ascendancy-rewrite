// SPDX-License-Identifier: GPL-3.0-or-later
// tP10-REPEAT-PORT PINS (docs/re/_wip_tP10PANECTRLS.md F4/F13b/F15/F16/F17).
// THE VENDOR CHAIN these pins hold (every address measured from the SAVE's
// runtime code bytes, instruments scripts/tP10PANECTRL_span.py):
//   TRIGGER   BatControlWnd msg 809 (0x329) arm 0x15a8f (dispatch tree
//             0x156ec -> 0x16275 -> 0x15a8f; windows.txt BatControlWnd
//             child "Repeat" msg 809 — the user-witnessed label).
//   PREDICATES 0x15aa2 memo non-null ([win+0xbf]); 0x15ab0 the stored ship
//             is STILL kind 4 ([ship+0x58]==4); 0x15ac6 [ship+0x59] ==
//             [DS 0x43504] = the CURRENT-SYSTEM star record (ships.md
//             S297-A witness "Icarus") — NOT the actor (the F4 paraphrase
//             corrected in F15 item 5). NO owner gate exists on the arm.
//   COMMIT    0x15acf..0x15b0c posts msg 0x326 to itself with the stored
//             triple ([win+0xab]:=3 kind, [win+0xb0]:=0, ebx=[win+0xc0]>>24
//             action, ecx=[win+0xc4] target); the 0x326 arm 0x1632f FIRST
//             clears the order byte ([ship+0x5d]:=0 at 0x1636a) then
//             dispatches on the stored action (0x1638f..0x163df):
//             5 -> 0x16397 point order (+0x5d=7 + the triple read back from
//             the stored target pointer); 4 -> 0x15d59 lane march (+0x5d=1,
//             +0x5e = the lane end AWAY from the viewed star, 0x15d6f..
//             0x15d8c); 2 -> 0x15d36 engage (+0x5d=3 — routed through the
//             MOVEMENT bookkeeping 0x49f54, NOT the weapon dispatcher: the
//             armed byte [ship+0x62] is 0 on this path, 0x16385; the kick
//             0x49f28 gate routes armed==0 to 0x49f54, so a planet-action
//             replay MOVES toward the planet and never re-fires);
//             3 -> falls through both tests with +0x5d left 0 = STOP.
//   MEMO      written ONLY by the 0x326 commit tail 0x15e08/0x15e0e/0x15e1b
//             (full register-scoped census F15.1), gated 0x15dfb test
//             [ship+0x84],8; wiped at the ctor 0x157fd, the 0x322-handler
//             HEAD 0x15bb2 (every target-mode click AND hover), and the
//             OtherItems arm 0x162ce. The Repeat arm itself never clears it
//             — repeated presses replay (help.txt batrep verbatim: "If you
//             have just ordered a ship to move to a location, pressing this
//             button will cause it to continue its movement").
// The UI legs (button arm, memo refill at the point-order commit, the
// 0x322-head wipe on target-mode hover) are ui.cpp wiring of the cited
// arms; the semantic content is Campaign::repeatLastOrder, pinned here.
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

// Chain Home(0) - Mid(1) - Far(2) - Yard(3); star 3 enemy-owned so a
// replay toward it is still lane-reachable (laneHops ignores ownership for
// passability except blocked lanes).
ag::Campaign fixture() {
    const Tables& t = tables();
    ag::Galaxy g;
    const char* nm[4] = {"Home", "Mid", "Far", "Yard"};
    for (int i = 0; i < 4; ++i) {
        ag::Star st;
        ag::Planet pl;
        pl.index = 0;
        pl.name = std::string(nm[i]) + " I";
        pl.fx = 10.0 * i;  // deterministic field triple for the action-2 pin
        pl.fz = -10.0 * i;
        st.id = i;
        st.x = 100 * i;
        st.y = 0;
        st.name = nm[i];
        st.planets.push_back(pl);
        g.stars.push_back(st);
    }
    for (int i = 0; i + 1 < 4; ++i) g.lanes.push_back({i, i + 1});
    ag::CampaignConfig cfg;
    cfg.seed = 4244;
    cfg.aiCount = 2;
    cfg.freeForAll = false;
    std::string err;
    ag::Campaign c(cfg, g, &t.tree, t.items, t.gizmos, {t.ai[0], t.ai[1]}, {}, &err);
    if (!err.empty()) std::abort();
    c.setStarOwnerForTest(0, ag::kPlayer);
    c.setStarOwnerForTest(1, -1);
    c.setStarOwnerForTest(2, -1);
    c.setStarOwnerForTest(3, 1);
    return c;
}

// A kind-4 in-system field ship at `star` (orbitStar<0, orderTarget<0 —
// the vendor [ship+0x58]==4 analog, sysview.h sysShipFieldAdmit).
ag::ShipInTransit fieldShip(int owner, int star, int birth = 7) {
    ag::ShipInTransit sh;
    sh.owner = owner;
    sh.from = star;
    sh.target = star;
    sh.orbitStar = -1;
    sh.birthTurn = birth;
    sh.posX = 100.0f;
    sh.posY = 0.0f;
    sh.posZ = 0.0f;
    return sh;
}

ag::Campaign::RepeatMemo memoFor(const ag::Campaign& c, int ship, int action) {
    ag::Campaign::RepeatMemo m;
    m.ship = ship;
    m.stamp = c.fleet()[size_t(ship)].birthTurn;
    m.action = action;
    return m;
}

}  // namespace

// P1 THE POINT REPLAY (0x16397 leg): the stored triple re-arms the point
// order; the replay is IDEMPOTENT (the 0x15e08 self-refill re-stores the
// same values, so a second press replays again — the arm never clears the
// memo).
TEST(repeat_point_replays_the_stored_triple_tP10rep) {
    REQUIRE_DATA();
    auto c = fixture();
    c.setFleetForTest({fieldShip(ag::kPlayer, 0)});
    auto m = memoFor(c, 0, 5);
    m.px = 1234.f; m.py = -56.f; m.pz = 78.f;
    CHECK(c.repeatLastOrder(ag::kPlayer, m, 0) == 0);
    const auto* s = c.fleetRowAt(0, -1);
    CHECK(s && s->pointOrder);
    CHECK(s && s->orderX == 1234.f && s->orderY == -56.f && s->orderZ == 78.f);
    // Second press replays again (memo stands; the arm 0x15a8f never
    // clears it — only the ctor/0x322-head/OtherItems wipes do).
    CHECK(c.repeatLastOrder(ag::kPlayer, m, 0) == 0);
    CHECK(c.fleetRowAt(0, -1)->pointOrder);
    // Mutation anchor: dropping the 0x16397 triple restore (pointOrder
    // only cleared at 0x1636a) fails here.
}

// P2 THE 0x1636a CLEAR RUNS ON EVERY REPLAY FIRST: a standing POINT order
// is cleared even when the replayed action re-arms something else — and on
// a STOP (action 3) the clear is the ONLY effect. (A standing LANE order
// makes the ship the kind-5 in-transit analog — 0x15ab0's kind gate and
// 0x15ac6's parent-star gate BOTH reject that case, pinned negative here:
// a kind-5 ship's +0x59 is the lane record, never the viewed star.)
TEST(repeat_clears_then_applies_action_tP10rep) {
    REQUIRE_DATA();
    auto c = fixture();
    c.setFleetForTest({fieldShip(ag::kPlayer, 0)});
    // A standing POINT order (kind-4 analog stands: pointOrder never sets
    // orderTarget, campaign.h; the vendor's kind-7 march keeps +0x58==4,
    // kind gate 0x41c78 comment in campaign.cpp).
    CHECK(c.issueShipPointOrder(ag::kPlayer, 0, 500.f, 0.f, 0.f) == 0);
    CHECK(c.fleetRowAt(0, -1)->pointOrder);
    auto m = memoFor(c, 0, 3);  // STOP leg (falls through 0x1638f/0x15d59)
    CHECK(c.repeatLastOrder(ag::kPlayer, m, 0) == 0);
    const auto* s = c.fleetRowAt(0, -1);
    CHECK(s && s->orderTarget == -1);   // the 0x1636a clear
    CHECK(s && !s->pointOrder);         // action 3 stores nothing
    // THE KIND-GATE NEGATIVE: a ship with a standing LANE order is the
    // kind-5 in-transit analog — the 0x15ab0 kind gate rejects it and the
    // 0x15ac6 star gate can never hold (its +0x59 is the lane record).
    auto c2 = fixture();
    c2.setFleetForTest({fieldShip(ag::kPlayer, 0)});
    CHECK(c2.issueShipOrder(ag::kPlayer, 0, -1, 2) == 0);
    auto m2 = memoFor(c2, 0, 3);
    CHECK(c2.repeatLastOrder(ag::kPlayer, m2, 0) == -1);
    CHECK(c2.fleetRowAt(0, -1)->orderTarget == 2);  // NO mutation on reject
}

// P3 THE LANE LEG (0x15d59 + the far-star law 0x15d6f..0x15d8c): [ship+0x5e]
// := the lane end AWAY from the viewed star ([lane+0]==current ? [lane+4] :
// [lane+0]). Lane {1,2} viewed from star 1 -> order target 2.
TEST(repeat_lane_orders_far_end_from_viewed_star_tP10rep) {
    REQUIRE_DATA();
    auto c = fixture();
    c.setFleetForTest({fieldShip(ag::kPlayer, 1)});
    auto m = memoFor(c, 0, 4);
    m.lane = 1;  // lane {1,2} (g.lanes order: {0,1},{1,2},{2,3})
    CHECK(c.repeatLastOrder(ag::kPlayer, m, 1) == 0);
    CHECK(c.fleetRowAt(0, -1)->orderTarget == 2);
    // Viewed from the OTHER end (star 2), the same memo orders toward 1.
    auto c2 = fixture();
    c2.setFleetForTest({fieldShip(ag::kPlayer, 2)});
    auto m2 = memoFor(c2, 0, 4);
    m2.lane = 1;
    CHECK(c2.repeatLastOrder(ag::kPlayer, m2, 2) == 0);
    CHECK(c2.fleetRowAt(0, -1)->orderTarget == 1);
    // Mutation anchor: swapping the far-star rule (always [lane+0]) fails
    // the second half.
}

// P4 THE ENGAGE-REPLAY LEG (0x15d36 action 2): the replay routes through
// the MOVEMENT bookkeeping (0x49f28 armed==0 -> 0x49f54; the dh==1 leg
// 0x49fb4 reads the TARGET's field triple) — a planet-action replay MOVES
// the ship to the planet's field position and NEVER touches the attack
// block (no weapon re-fire).
TEST(repeat_planet_action_moves_never_refires_tP10rep) {
    REQUIRE_DATA();
    auto c = fixture();
    auto sh = fieldShip(ag::kPlayer, 1);
    sh.attackGizmo = 0;  // a standing request block from the earlier commit
    sh.attackTarget = 0;
    sh.attackSub = 1;
    c.setFleetForTest({sh});
    auto m = memoFor(c, 0, 2);
    m.star = 1; m.planet = 0;  // Mid I: fx=10, fz=-10 (fixture)
    CHECK(c.repeatLastOrder(ag::kPlayer, m, 1) == 0);
    const auto* s = c.fleetRowAt(0, -1);
    CHECK(s && s->pointOrder);
    CHECK(s && s->orderX == 10.f && s->orderY == 0.f && s->orderZ == -10.f);
    // THE WEAPON NEVER RE-FIRES: the request block is untouched (the
    // replay's kick runs 0x49f54, not the 0x4a360 dispatcher — armed byte
    // 0 on the 0x326 path, 0x16385).
    CHECK(s && s->attackGizmo == 0 && s->attackTarget == 0 &&
          s->attackSub == 1);
}

// P5 THE PREDICATES (0x15aa2/0x15ab0/0x15ac6). Reject = NOTHING mutates
// (the vendor arm returns at 0x1589b BEFORE the 0x1636a clear).
TEST(repeat_predicates_reject_without_mutating_tP10rep) {
    REQUIRE_DATA();
    auto c = fixture();
    c.setFleetForTest({fieldShip(ag::kPlayer, 0)});
    // (a) memo empty (0x15aa2): nothing mutates.
    ag::Campaign::RepeatMemo empty;
    CHECK(c.repeatLastOrder(ag::kPlayer, empty, 0) == -1);
    // (b) ship not kind 4 (0x15ab0): an orbiting ship (orbitStar>=0).
    auto orbits = fieldShip(ag::kPlayer, 0);
    orbits.orbitStar = 0;
    c.setFleetForTest({orbits});
    auto mb = memoFor(c, 0, 5);
    mb.px = 1.f;
    CHECK(c.repeatLastOrder(ag::kPlayer, mb, 0) == -1);
    CHECK(!c.fleetRowAt(0, -1)->pointOrder);  // NO mutation on reject
    // (c) wrong system (0x15ac6 [ship+0x59] != [DS 0x43504]): ship at
    // star 0, viewing star 1. NO OWNER GATE EXISTS: the same call with a
    // FOREIGN-owned ship in the VIEWED system PASSES (the vendor arm has
    // no owner test; the memo is only ever written by local commits —
    // mutation anchor: adding an owner gate fails this line).
    auto alien = fieldShip(1, 1);
    c.setFleetForTest({alien});
    auto mc = memoFor(c, 0, 5);
    mc.px = 42.f;
    CHECK(c.repeatLastOrder(1, mc, 1) == 0);
    CHECK(c.fleetRowAt(0, -1)->pointOrder);
    auto alien2 = fieldShip(1, 1);
    c.setFleetForTest({alien2});
    auto md = memoFor(c, 0, 5);
    CHECK(c.repeatLastOrder(ag::kPlayer, md, 0) == -1);  // viewed star != 1
    // (d) stale index (the vendor's pointer-identity analog): a DIFFERENT
    // ship now occupies the slot (fleet_ compacts on erase — labelled
    // divergence, stricter than the vendor's dangling pointer).
    auto fresh = fieldShip(ag::kPlayer, 0, /*birth=*/99);
    c.setFleetForTest({fresh});
    auto stale = memoFor(c, 0, 5);
    stale.stamp = 7;  // the OLD ship's birth token
    CHECK(c.repeatLastOrder(ag::kPlayer, stale, 0) == -1);
}

// P6 THE MARCH LEG IS THE REPLAY'S TEETH: a replayed point order marches
// through the ORDINARY turn pass (the vendor re-posts the march queue
// entry 0x41c56; the port's shipOrderMarchPhase steps the point order —
// the replay needs no special march code).
TEST(repeat_point_order_marches_on_next_turn_tP10rep) {
    REQUIRE_DATA();
    auto c = fixture();
    auto sh = fieldShip(ag::kPlayer, 0);
    c.setFleetForTest({sh});
    auto m = memoFor(c, 0, 5);
    m.px = sh.posX + 100.f;  // well under one kPointMarchStep (2600)
    m.py = 0.f;
    m.pz = sh.posZ;
    CHECK(c.repeatLastOrder(ag::kPlayer, m, 0) == 0);
    c.advance();
    const auto* s = c.fleetRowAt(0, -1);
    // Within one step of the point: the march SNAPS and clears (the
    // arrival law test_pointorder_tp10l4 pins).
    CHECK(s != nullptr);
    if (s) {
        CHECK(!s->pointOrder);
        CHECK(s->posX == sh.posX + 100.f);
    }
}
