// SPDX-License-Identifier: GPL-3.0-or-later
// tP10-SHIPORDER — A SHIP IN THE SYSTEM FIELD IS SELECTABLE, and the select
// predicate is the vendor's (docs/re/_wip_tP10SHIPORDER.md F1..F6).
//
// THE CHAIN (cited, static; the live witness is a named residue F5.1 —
// REFUTED-ROUTES t306/t322: no captured session ever delivered a message to
// BatModeWnd, so no click battery can witness this road):
//   TRIGGER   BatModeWnd msg-4 (left click) handler 0x1b070, bounds-gated to
//             the client rect [win+8..0x10]/[win+0xc..0x14] (windows.txt ln
//             1178 rect 7,7-465,472), dispatched from 0x1aef8; with a
//             selected clip it calls the dispatcher 0x1b91c (0x1b0b5/0x1b0cc).
//   PREDICATE 0x1b9f6..0x1ba39: the clicked clip's KIND byte == 2 (SHIP) ->
//             mode must be 0 (0x1b9fb) -> record = [clip+1] -> owner
//             [rec+0x54]>>16 == BYTE ds:0x7458e (MY ship) -> MOVES [rec+0x88]
//             > 0 -> [win+0xb7] := 2 SELECTED. A click resolving to NO clip
//             deselects (0x1b93d -> 0x1ca38).
//   RESOLVER  a later click resolving to the destination clip publishes it
//             (0x1baa7 mov [0x43508],eax; 0x1bab3 clears the selection) and
//             queues COMMAND 0x11 (0x1baa2/0x1bab9 -> 0x56ad4); the executor
//             burns it at 0x3ca60/0x3ca6a as order-kind 2 + order-target =
//             the published destination -- the port's issueShipOrder
//             (campaign.cpp, S11 one-hop-per-turn issuer).
//   HIGHLIGHT 0x1d662 `or byte[clip+0x33],1` fires for ANY clip whose record
//             == ds:0x43504, and the SHIP clips (kind 2, stamped 0x1d6e6,
//             gated by `0x1d6bb cmp byte[ebp+0x58],4`) live in the SAME clip
//             array as the planet clips (kind 1, 0x1d4c9) -- so the selected
//             ship carries the same marker the tSYS2-A witnesses measured for
//             a planet (sysSelBox, 25x24 white hollow rect, under the body).
//
// WHAT THE PORT CLAIMS, and only this (F5 honest limits):
//  - sysShipSelectable = kind-4 analog + owner. The vendor's third gate
//    MOVES>0 ([ship+0x88]) has NO port field, so it is OMITTED, not faked.
//  - sysShipHit = nearest ship sprite point within kSysHoverFallbackRadius.
//    The vendor's clip hit-slot GEOMETRY is uncited (t296 S6), so this is a
//    labelled approximation, NOT a measured rect.
// Mutation anchors: dropping the owner gate fails P1; dropping the
// orbitStar/orderTarget kind gates fails P2; dropping the radius bound (hit
// anywhere) fails P3; taking the FARTHEST instead of the nearest fails P4;
// gating the HIT test on the owner (instead of only the select predicate)
// fails P5 — the vendor's clip builder 0x1d6bb has NO owner gate.
#include "ui/sysview.h"

#include "game/campaign.h"
#include "harness.h"

#include <cstdio>
#include <string>
#include <vector>

namespace {
namespace au = ascend::ui;
namespace ag = ascend::game;

ag::ShipInTransit mk(int owner, int orbitStar, int order) {
    ag::ShipInTransit s;
    s.owner = owner;
    s.orbitStar = orbitStar;
    s.orderTarget = order;
    return s;
}

au::SysShipObj objAt(int fleetIndex, int x, int y) {
    au::SysShipObj o;
    o.fleetIndex = fleetIndex;
    o.pos = au::Pt{x, y};
    return o;
}
}  // namespace

// P1 — THE OWNER GATE (0x1ba13..0x1ba26: [rec+0x54]>>16 vs BYTE ds:0x7458e).
// A foreign ship is NOT selectable; the local race's is.
TEST(shipselect_owner_gate_tp10shiporder) {
    CHECK(au::sysShipSelectable(mk(/*owner*/ ag::kPlayer, -1, -1), ag::kPlayer));
    CHECK(!au::sysShipSelectable(mk(/*owner*/ 1, -1, -1), ag::kPlayer));
    CHECK(!au::sysShipSelectable(mk(/*owner*/ 6, -1, -1), ag::kPlayer));
    // The gate is the OWNER, not the index: race 0 is selectable for race 0.
    CHECK(au::sysShipSelectable(mk(0, -1, -1), 0));
}

// P2 — THE KIND GATE (0x1d6bb: a clip exists ONLY for kind 4, so orbiting
// (kind-3 analog: orbitStar >= 0) and lane-transit (kind-5 analog:
// orderTarget >= 0) records can never be hit, hence never selected. Same
// predicate as sysShipFieldAdmit minus the star test (a ship that is not in
// this system is not in this system's clip array either).
TEST(shipselect_kind_gate_tp10shiporder) {
    CHECK(au::sysShipSelectable(mk(ag::kPlayer, -1, -1), ag::kPlayer));  // kind 4
    CHECK(!au::sysShipSelectable(mk(ag::kPlayer, /*orbitStar*/ 3, -1),
                                 ag::kPlayer));  // kind 3: no clip
    CHECK(!au::sysShipSelectable(mk(ag::kPlayer, -1, /*order*/ 5),
                                 ag::kPlayer));  // kind 5: no clip
    CHECK(!au::sysShipSelectable(mk(1, 3, -1), ag::kPlayer));  // both gates
}

// P3 — THE HIT RADIUS: a click with no ship within the fallback radius hits
// NOTHING (the vendor's no-clip arm 0x1b93d deselects rather than selecting).
TEST(shipselect_hit_radius_tp10shiporder) {
    std::vector<au::SysShipObj> objs = {objAt(0, 100, 100)};
    CHECK(au::sysShipHit(objs, au::Pt{100, 100}) == 0);
    CHECK(au::sysShipHit(objs, au::Pt{100 + au::kSysHoverFallbackRadius,
                                      100}) == 0);  // inclusive bound
    CHECK(au::sysShipHit(objs, au::Pt{100 + au::kSysHoverFallbackRadius + 1,
                                      100}) == -1);
    CHECK(au::sysShipHit(objs, au::Pt{300, 300}) == -1);
    std::vector<au::SysShipObj> none;
    CHECK(au::sysShipHit(none, au::Pt{10, 10}) == -1);
}

// P4 — NEAREST WINS (labelled approximation: the vendor's clip hit-slot
// geometry is uncited, t296 S6; the tie-break law mirrors hitOrbitDot).
TEST(shipselect_nearest_tp10shiporder) {
    // sysShipHit returns the INDEX INTO `objs` (the painted list the click
    // resolved against); SysShipObj::fleetIndex is carried for the caller.
    std::vector<au::SysShipObj> objs = {objAt(7, 100, 100), objAt(3, 104, 100),
                                        objAt(9, 130, 100)};
    CHECK(au::sysShipHit(objs, au::Pt{105, 100}) == 1);  // objAt(3) nearest
    CHECK(objs[size_t(au::sysShipHit(objs, au::Pt{105, 100}))].fleetIndex == 3);
    CHECK(au::sysShipHit(objs, au::Pt{99, 100}) == 0);
    CHECK(au::sysShipHit(objs, au::Pt{130, 100}) == 2);
    // (109,100) is inside the radius of BOTH obj 0 (dist 9 = the bound) and
    // obj 1 (dist 5) — the NEAREST wins, which is the mutation anchor.
    CHECK(au::sysShipHit(objs, au::Pt{109, 100}) == 1);
}

// P5 — THE HIT SET IS THE ADMITTED SET: systemShipObjects (the clip-list
// analog, 0x1d6bb gate) holds only in-system kind-4 ships of ANY owner, so a
// foreign ship can be HIT but never SELECTED — the two gates are independent,
// exactly as the vendor's clip builder (no owner gate, 0x1d6bb) and select
// predicate (owner gate, 0x1ba24) are independent.
TEST(shipselect_hit_set_is_admitted_set_tp10shiporder) {
    REQUIRE_DATA();
    ag::CampaignConfig cfg;
    cfg.seed = 2024;
    cfg.aiCount = 6;
    cfg.freeForAll = true;
    static ag::StarStats stats;
    static std::vector<std::string> names;
    static ag::ResearchTree tree;
    static std::vector<ag::PlanetItem> items;
    static std::vector<ag::Gizmo> gizmos;
    static std::vector<ag::DipFile> ai;
    static bool loaded = false;
    if (!loaded) {
        std::string e;
        auto st = ag::StarStats::load(
            std::string(ASCENDANCY_SOURCE_DIR) + "/extracted/ascend00/starstat.txt", &e);
        if (!st) { CHECK(!"starstat load failed"); return; }
        stats = *st;
        names = ag::loadStarNames(
            std::string(ASCENDANCY_SOURCE_DIR) + "/extracted/ascend00/names.txt", &e);
        tree = ag::ResearchTree::loadFromFile(
            std::string(ASCENDANCY_SOURCE_DIR) + "/extracted/ascend00/restree.txt", e);
        items = ag::loadPlanItems(
            std::string(ASCENDANCY_SOURCE_DIR) + "/extracted/ascend00/planitem.txt", e);
        gizmos = ag::loadGizmos(
            std::string(ASCENDANCY_SOURCE_DIR) + "/extracted/ascend00/gizmos.txt", e);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path),
                          "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
            if (!df.loadFromFile(path, &e)) { CHECK(!"dip load failed"); return; }
            ai.push_back(std::move(df));
        }
        loaded = true;
    }
    ag::MapConfig mc;
    mc.seed = 2024;
    ag::Galaxy g = ag::MapGenerator(mc, stats, names).generate();
    std::string err;
    ag::Campaign camp(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty()) { CHECK(!"campaign fixture failed"); return; }
    const int star = 0;
    // Distinct field triples (the vendor's position field is 32-unit
    // quantized, tQ11-SHIPARM W1b) so the hit test resolves each ship to its
    // own screen point instead of colliding at the star origin.
    auto mkAt = [&](int owner, int target, int orbitStar, int order,
                    float x = 0.f, float z = 0.f) {
        auto s = mk(owner, orbitStar, order);
        s.from = target;
        s.target = target;
        s.posX = x;
        s.posZ = z;
        return s;
    };
    camp.setFleetForTest({mkAt(ag::kPlayer, star, -1, -1, 0.f, 0.f),      // admitted + selectable
                          mkAt(1, star, -1, -1, 320.f, 320.f),            // admitted, NOT selectable
                          mkAt(ag::kPlayer, star, star, -1),             // orbiter: no clip
                          mkAt(ag::kPlayer, star, -1, 5),                // lane transit: no clip
                          mkAt(ag::kPlayer, 7, -1, -1)});                // other system: no clip
    const auto objs = au::systemShipObjects(camp, star, au::SysFieldCam{});
    CHECK(objs.size() == 2);  // the orbiter, the transit ship and the
                              // other-system ship are ABSENT (0x1d6bb), and
                              // NO owner filter ran (a foreign ship IS here)
    int mineN = 0, theirsN = 0;
    for (const auto& o : objs) {
        const auto* s = camp.fleetRowAt(o.fleetIndex, -1);
        if (!s) { CHECK(!"fleet index out of range"); continue; }
        CHECK(s->orbitStar < 0);
        CHECK(s->orderTarget < 0);
        CHECK(s->target == star);
        if (s->owner == ag::kPlayer) mineN++;
        if (s->owner == 1) theirsN++;
        // The two gates are independent: hit-set membership says nothing
        // about selectability, and the ONLY thing that gates selection here
        // is the owner (the kind gate already passed by admission).
        CHECK(au::sysShipSelectable(*s, ag::kPlayer) == (s->owner == ag::kPlayer));
    }
    CHECK(mineN == 1);
    CHECK(theirsN == 1);
    // The hit test sees BOTH admitted ships (no owner gate at the clip layer,
    // 0x1d6bb), and the SELECT predicate is what refuses the foreign one
    // (0x1ba24's `jne` on the owner compare). Positions differ per ship here
    // (the fixture seeds distinct triples) so each click hits exactly one.
    for (const auto& o : objs) {
        const int hit = au::sysShipHit(objs, o.pos);
        CHECK(hit >= 0);
        if (hit < 0) continue;
        const auto* s = camp.fleetRowAt(objs[size_t(hit)].fleetIndex, -1);
        CHECK(s != nullptr);
        if (s) CHECK(au::sysShipSelectable(*s, ag::kPlayer) ==
                     (s->owner == ag::kPlayer));
    }
}
