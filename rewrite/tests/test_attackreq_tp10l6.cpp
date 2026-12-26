// SPDX-License-Identifier: GPL-3.0-or-later
// tP10-SHIPCMD-L6 WEAPON-REQUEST PIN (docs/re/_wip_tP10SHIPL6.md F1..F11).
// THE VENDOR CHAIN this pins (every address cited in the WIP doc):
//   TRIGGER   rail system-row click 0x16076 stores the selected system +
//             msg 0x51 relay 0x16147 -> map TARGET MODE 1 (arm 0x1b7dd);
//             the map click runs the mode-1 arm 0x1b953 (kind2 SHIP ->
//             action 3) and posts msg 0x322 (0x1b9a3).
//   PREDICATE consumer 0x15baa gates on a rail-selected ship; the kick
//             0x49f28 -> 0x4a360 -> sub-action 0 validator 0x4b8e4:
//             BOTH records kind-4 (0x4b982), SAME STAR (0x4b997), self
//             excluded + GZ_TARGETSHIP flag (0x4bae2/0x4bae6), range
//             design[+0x3a]==0 unlimited else dist <= range<<5 (0x4b9a3/
//             0x4baae). The UI validator is Campaign::requestAttack.
//   EFFECT    accept writes the request block (0x15c63) and, on the 0x326
//             commit, 0x1636a CLEARS the movement-order state (F11: firing
//             CANCELS a pending march) while 0x15e23 SKIPS the state-3
//             move write (F7 CORRECTION: attacking never moves the ship);
//             0x15e7e/0x15e9b drop the pane to the object list and clear
//             the selected-system store, keeping the selected object.
// NAMED SEAMS the pins deliberately do NOT test (unbodies): planet 0x4c794
// and lane 0x4ca50 validators; the charge word 0x4a37f and power word
// (+0x36/+0x88) gates (OQ-019 fields); the 0x16de8 charge-spending caller.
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

ag::Campaign fixture() {
    const Tables& t = tables();
    ag::Galaxy g;
    const char* nm[4] = {"Home", "Mid", "Far", "Yard"};
    for (int i = 0; i < 4; ++i) {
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
    ag::CampaignConfig cfg;
    cfg.seed = 4246;
    cfg.aiCount = 2;
    cfg.freeForAll = false;
    std::string err;
    ag::Campaign c(cfg, g, &t.tree, t.items, t.gizmos, {t.ai[0], t.ai[1]}, {}, &err);
    if (!err.empty()) std::abort();
    c.setStarOwnerForTest(0, ag::kPlayer);
    c.setStarOwnerForTest(3, 1);
    return c;
}

// A kind-4 in-system field ship (orbitStar < 0, no order) at `star`.
ag::ShipInTransit fieldShip(int owner, int star, float x = 100.0f) {
    ag::ShipInTransit sh;
    sh.owner = owner;
    sh.from = star;
    sh.target = star;
    sh.orbitStar = -1;
    sh.posX = x;
    return sh;
}

// A WEAPON gizmo index (cat 0, TARGETSHIP flag set — gizmos.txt rows 0..9
// all carry flag bitpos 0, gizmos.md §1) and a NON-weapon index.
int weaponGizmo(const ag::Campaign& c) {
    for (int i = 0; i < 76; ++i) {
        const auto* gz = c.gizmoAt(i);
        if (gz && gz->cat == ag::GizmoCat::Weapon && (gz->flags & 1)) return i;
    }
    return -1;
}
int nonWeaponGizmo(const ag::Campaign& c) {
    for (int i = 0; i < 76; ++i) {
        const auto* gz = c.gizmoAt(i);
        if (gz && (gz->flags & 1) == 0) return i;
    }
    return -1;
}

}  // namespace

// P1 THE ACCEPT PATH: two kind-4 ships in the SAME star, weapon gizmo,
// in range -> requestAttack accepts, writes the request block (the 0x15c63
// analog), and CLEARS the pending movement order (F11 0x1636a).
TEST(attackreq_accept_writes_block_and_clears_order_tp10l6) {
    REQUIRE_DATA();
    auto c = fixture();
    const int g = weaponGizmo(c);
    CHECK(g >= 0);
    auto a = fieldShip(ag::kPlayer, 0, 0.0f);
    auto t = fieldShip(1, 0, 64.0f);
    // The vendor's 0x1636a zeroes the ORDER BYTE wholesale on an accepted
    // commit; the port's intra-system march analog is pointOrder (a
    // point-order ship is still kind-4 — the vendor's state-7 marcher walks
    // in free space; a LANE order is the kind-5 analog and is refused by the
    // 0x4b982 gate, pinned in the refusals test below).
    a.pointOrder = true;
    c.setFleetForTest({a, t});
    CHECK(c.requestAttack(ag::kPlayer, 0, g, 1));
    const auto& s = c.fleet()[0];
    CHECK(s.attackGizmo == g);   // [ship+0x63] analog
    CHECK(s.attackTarget == 1);  // [ship+0x66] analog
    CHECK(s.attackSub == 0);     // sub-action 0 = SHIP target
    // F11: the commit clears the movement-order state; F7: it never MOVES
    // the ship (posX untouched).
    CHECK(s.orderTarget == -1);
    CHECK(!s.pointOrder);
    CHECK(s.posX == 0.0f);
}

// P2 THE REFUSALS (each a cited 0x4b8e4 predicate): different star
// (0x4b997), self (0x4bae2), non-kind-4 attacker/target (0x4b982), foreign
// attacker, no such gizmo, non-TARGETSHIP gizmo (0x4bae6). A refusal writes
// NOTHING (the port tests before storing; the UI keeps the crosshair armed,
// 0x1b9ab).
TEST(attackreq_refusals_tp10l6) {
    REQUIRE_DATA();
    auto c = fixture();
    const int g = weaponGizmo(c);
    const int nong = nonWeaponGizmo(c);
    CHECK(g >= 0 && nong >= 0);
    auto a = fieldShip(ag::kPlayer, 0, 0.0f);
    auto far = fieldShip(1, 2, 0.0f);       // different star
    auto foe = fieldShip(1, 0, 64.0f);      // same star, enemy
    auto orb = fieldShip(1, 0, 64.0f);
    orb.orbitStar = 0;                      // kind-3 analog
    c.setFleetForTest({a, far, foe, orb});
    CHECK(!c.requestAttack(ag::kPlayer, 0, g, 1));  // 0x4b997 not same star
    CHECK(!c.requestAttack(ag::kPlayer, 0, g, 0));  // 0x4bae2 self
    // The OWNER gate lives in the UI select arm (0x1b9f6 "MY ship"), NOT in
    // the validator (the AI kicks 0x415c5.. run the same validator for their
    // own ships): the port's requestAttack(owner,..) refuses when the CALLER
    // does not own the attacker. Player asking for an enemy ship:
    CHECK(!c.requestAttack(ag::kPlayer, 2, g, 0));  // player owns ship 2? no
    CHECK(c.requestAttack(1, 2, g, 0));             // owner 1 does: the
                                                    // validator has no owner
                                                    // test of its own
    CHECK(!c.requestAttack(ag::kPlayer, 0, g, 3));  // 0x4b982 target kind-3
    CHECK(!c.requestAttack(ag::kPlayer, 99, g, 2)); // no such row
    CHECK(!c.requestAttack(ag::kPlayer, 0, nong, 2));  // 0x4bae6 no flag
    CHECK(!c.requestAttack(ag::kPlayer, 0, 999, 2));   // no such gizmo
    CHECK(c.fleet()[0].attackGizmo == -1);  // refusals wrote nothing
    // An attacker with a lane order is NOT kind-4 (0x4b982):
    auto marching = a;
    marching.orderTarget = 1;
    c.setFleetForTest({marching, foe});
    CHECK(!c.requestAttack(ag::kPlayer, 0, g, 1));
}

// P3 THE RANGE LEG (0x4b9a3/0x4baae, the gunEngageFlag C9 reading): a
// range-0 weapon is UNLIMITED; a finite weapon refuses beyond range<<5 and
// admits at/inside it. Range values come from the shipped gizmos.txt.
TEST(attackreq_range_leg_tp10l6) {
    REQUIRE_DATA();
    auto c = fixture();
    int gZero = -1, gFin = -1, rng = 0;
    for (int i = 0; i < 76; ++i) {
        const auto* gz = c.gizmoAt(i);
        if (!gz || gz->cat != ag::GizmoCat::Weapon || !(gz->flags & 1))
            continue;
        if (gz->range == 0 && gZero < 0) gZero = i;
        if (gz->range > 0 && gFin < 0) { gFin = i; rng = gz->range; }
    }
    // gizmos.txt row 7 is `0 0 35 ...` (Range 0 -> unlimited leg); at least
    // one finite-range weapon exists (rows 0..9 all have Range >= 25 except
    // row 7). If a fresh table ever lacked either, skip that leg honestly.
    auto a = fieldShip(ag::kPlayer, 0, 0.0f);
    auto tNear = fieldShip(1, 0, 8.0f);
    auto tFar = fieldShip(1, 0, float(rng) * 64.0f);
    c.setFleetForTest({a, tNear, tFar});
    if (gZero >= 0) {
        CHECK(c.requestAttack(ag::kPlayer, 0, gZero, 1));  // unlimited
        auto a2 = a; c.setFleetForTest({a2, tFar});
        CHECK(c.requestAttack(ag::kPlayer, 0, gZero, 2));
    }
    if (gFin >= 0) {
        CHECK(c.requestAttack(ag::kPlayer, 0, gFin, 1));   // 8 <= rng*32
        auto a3 = a; c.setFleetForTest({a3, tFar});
        CHECK(!c.requestAttack(ag::kPlayer, 0, gFin, 2));  // 64*rng > rng*32
    }
}
