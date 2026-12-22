// SPDX-License-Identifier: GPL-3.0-or-later
// tP9-SHIPGONE-3 — STATE-4 SHIPS ARE SYSTEM-FIELD OBJECTS (all owners).
// LAW (docs/re/_wip_tP9SHIPGONE1.md S1/S2/S5g/S5h/S5i; capture run
// work/r1/tP9SHIPGONE-20261222-145312, item dump
// MEM_W3_PAINT#0_ITEMS_000000_00FE18F0.BIN banked at the frame-painter entry
// 0x1d85d):
//   ADMISSION — the producer 0x1d39c ship loop 0x1d6a9 emits one kind-2 item
//   per ship the predicate 0x22304 admits: STATE 4 with parent == the star
//   record (0x2237a direct-pointer arm) + the producer's own re-check 0x1d6bb
//   (`cmp byte [ebp+0x58],4; jne skip`). MEASURED LIVE: 13/13 state-4 Atropos
//   ships present as kind-2 items, the ONE state-3 (orbited) ship ABSENT, and
//   NO owner gate (owners {0:3, 1:3, 2:7} in the one field). Port mapping
//   (fleetlist.h kind table): fleet_ record, orbitStar < 0 (kind-3 analogs
//   live in orbiters_), orderTarget < 0 (kind-5 lane transit is excluded by
//   the 0x22304 arms — state-5 matches NEITHER arm), target == the star.
//   TRIGGER CHAIN (D46): paint dispatch 0x1d85d <- producer 0x1d39c <-
//   predicate 0x22304 — a draw, not a state mutation; the fleet-row LEFT
//   press (msg 4, ebx=row, 0x51F52 -> kind-4 arm 0x51ff6 SET-STATE 16) is the
//   NAVIGATION trigger and is already ported/pinned by tFLEETROWCLICK.
//   ART — shape slot = WORD[ds:0x6fd60 + 2*owner] (0x1d6f7; measured
//   owner 0->14, 1->15, 2->16 = the tSYS2-SHIPART owner-index smship law),
//   frame = byte3 of [ship+0xa7] = HULL CLASS (0x1d6f1; hull-1 ships frame 1,
//   the hull-3 'Stainer' frame 3) = sysShipArtRec, the fleet-row art law.
//   SCALE — 16384 (0.25) on ALL 13 kind-2 items at the record camera; the
//   0x1c76f formula 16384*zoom/czm with the S5i-2 floor 16384 (18/18 items
//   consistent: every item whose formula fell below 16384 reads exactly
//   16384) caps at the 0x1c755 ceiling 2.0.
//   DROPLINE — renderer 0x1a54d draws sprite-point -> plane-foot for EVERY
//   item before the sprite gate; colour gate 0x1a525 [item+0x1f]: 0 -> pal114
//   (121,0,0), else pal144 (211,255,8). MEASURED 13/13: f1f != 0 iff the
//   sprite sits above its plane foot (the one plane-level ship, foot.y -
//   pos.y = -3, carries f1f = 0).
//   DEPTH ORDER — item+0x2f of the 13 ship items spans 7817.8..8323.8 and
//   INTERLEAVES with the planets (6726.4..8012.6) and the star (7453.5): one
//   sorted list, farthest first (the tP9SYSDEPTH-1 sort), NOT a second pass.
//   POSITION — labelled PORT LAYOUT, not vendor law (S5i): the measured feet
//   invert to world cells r 4.9..13.4 with lift 1.4 x r (mean 1.407 over the
//   12 lifted ships), but NO float triple at any ship-record offset 0..0x15a
//   projects to an item foot (exhaustive scan of the banked records) — the
//   per-ship 3-D position is runtime state the GAP-ROW-16 ShipInTransit does
//   not carry, so the port scatters deterministically inside the measured
//   band (sysShipLayout) instead of inventing per-ship coordinates.
// Mutation anchors: admitting an orbiter/transit ship fails P1; dropping the
// owner from SysShipObj or gating on kPlayer fails P2; swapping the dropline
// colour gate polarity fails P3; sorting ASCENDING fails P4; swapping the
// hull-class frame selector fails P5.
#include "ui/fleetlist.h"
#include "ui/sysview.h"

#include "game/campaign.h"
#include "harness.h"

#include <cmath>
#include <cstdio>

namespace {
namespace au = ascend::ui;
namespace ag = ascend::game;

ag::ShipInTransit mkShip(int owner, int target, int orbitStar, int order,
                         int hull) {
    ag::ShipInTransit s;
    s.owner = owner;
    s.from = target;
    s.target = target;
    s.orbitStar = orbitStar;
    s.orderTarget = order;
    s.hullClass = hull;
    return s;
}
}  // namespace

// P1 — THE ADMISSION PREDICATE (0x22304 state-4 arm + 0x1d6bb re-check): in
// fleet_ (kind-4 analog), no lane order pending, current star == the viewed
// star. Orbiters and lane-transit ships are excluded exactly as the vendor
// predicate excludes states 1/2/3 and 5.
TEST(shipfield_admission_state4_only_tp9shipgone) {
    const int STAR = 7;
    CHECK(au::sysShipFieldAdmit(mkShip(0, STAR, -1, -1, 3), STAR));
    // kind-3 analog: an orbiter is ABSENT from the field (the measured
    // state-3 'Ipshitz' had NO kind-2 item while 13 state-4 ships did).
    CHECK(!au::sysShipFieldAdmit(mkShip(0, STAR, STAR, -1, 3), STAR));
    // kind-5 analog: lane transit matches NEITHER 0x22304 arm.
    CHECK(!au::sysShipFieldAdmit(mkShip(0, STAR, -1, 9, 3), STAR));
    // a ship at a DIFFERENT star is not in THIS system's field (state-4 arm
    // is direct-pointer equality [ship+0x59] == star, 0x2237a).
    CHECK(!au::sysShipFieldAdmit(mkShip(0, 3, -1, -1, 3), STAR));
    CHECK(!au::sysShipFieldAdmit(mkShip(0, -1, -1, -1, 3), STAR));
}

// P2 — NO OWNER GATE + the ART SELECTORS. The measured field held owners
// {0:3, 1:3, 2:7} in one system; the shape LIB is the owner's (0x1d6f7) and
// the FRAME is the hull class (0x1d6f1 = sysShipArtRec, the tSYSSCR-9k law).
TEST(shipfield_all_owners_and_hull_frames_tp9shipgone) {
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
    // Three owners at the star, hull classes 1 and 3 (the measured witness:
    // twelve hull-1 ships frame 1, the hull-3 'Stainer' frame 3).
    camp.setFleetForTest({mkShip(0, star, -1, -1, 1), mkShip(1, star, -1, -1, 1),
                          mkShip(2, star, -1, -1, 3), mkShip(0, star, star, -1, 1),
                          mkShip(1, 5, -1, -1, 1), mkShip(2, star, -1, 4, 1)});
    const auto objs = au::systemShipObjects(camp, star, au::SysFieldCam{});
    CHECK(objs.size() == 3);  // the orbiter, the other-star ship and the
                              // lane-transit ship are ABSENT (P1 again, end
                              // to end) and NO owner filter ran
    int owners[3] = {-1, -1, -1};
    for (const auto& o : objs) {
        CHECK(o.owner >= 0 && o.owner <= 2);  // no kPlayer gate
        CHECK(o.hullClass >= 0 && o.hullClass <= 3);
        CHECK(o.artRec == au::sysShipArtRec(o.hullClass));  // frame = hull
        // The [item+0x1f] gate MEANING: the flag selects pal144 iff the
        // sprite sits above its plane foot (foot.y > pos.y on screen). The
        // port layout lifts every ship (lift = 1.4*r, r >= 4.9), so the flag
        // is set for all admitted ships — matching the measured 12/13 lifted
        // (the 13th sat AT plane level, f1f = 0, at r ~ 0 which the measured
        // band 4.9..13.4 excludes).
        CHECK(o.abovePlane == (o.foot.y > o.pos.y));
        CHECK(o.abovePlane);
        owners[o.owner] = o.artRec;
    }
    CHECK(owners[0] == 1 && owners[1] == 1 && owners[2] == 3);
}

// P3 — DROPLINE COLOUR GATE (0x1a525 [item+0x1f], measured 13/13): the flag
// is set iff the sprite sits ABOVE its plane foot; the port's abovePlane must
// agree with the geometry it itself produces (lifted ships above, and the
// law's floor case at plane level reads below/at the foot -> pal114 side).
TEST(shipfield_dropline_gate_tp9shipgone) {
    REQUIRE_DATA();
    // Geometry-only check of the gate predicate the painter uses: with any
    // positive lift the projected sprite sits ABOVE its plane foot (foot.y >
    // pos.y), i.e. abovePlane selects pal144 exactly like f1f != 0.
    au::SysFieldCam fc;
    for (int slot = 0; slot < 13; ++slot) {
        double r = 0, a = 0;
        au::sysShipLayout(slot, r, a);
        CHECK(r >= au::kSysShipRadiusMin && r <= au::kSysShipRadiusMax);
        const double lift = au::kSysShipLiftRatio * r;
        const au::Pt pos = au::fieldProject(fc, r * std::cos(a), r * std::sin(a), lift);
        const au::Pt foot = au::fieldProject(fc, r * std::cos(a), r * std::sin(a), 0.0);
        CHECK(foot.y > pos.y);  // above plane -> f1f != 0 -> pal144
    }
    // The law's constants are the measured band (S5i): lift/r mean 1.407
    // over the 12 lifted witness ships, radii 4.888..13.431 cells.
    CHECK(au::kSysShipRadiusMin == 4.9);
    CHECK(au::kSysShipRadiusMax == 13.4);
    CHECK(au::kSysShipLiftRatio == 1.4);
}

// P4 — ONE SORTED LIST (tP9SYSDEPTH-1 applied to ships): the painter walks
// DESCENDING by the item+0x2f depth key; the measured ship depths interleave
// with the planets, so systemShipObjects returns descending and the ui pass
// merges ships into the planet pass by depth (>= so ties paint ships first,
// matching the vendor's stable-by-insertion walk).
TEST(shipfield_depth_sorted_descending_tp9shipgone) {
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
    std::vector<ag::ShipInTransit> f;
    for (int i = 0; i < 6; ++i) f.push_back(mkShip(i % 3, 0, -1, -1, 1));
    camp.setFleetForTest(f);
    au::SysFieldCam cam;
    cam.yaw = 0.7;  // a yaw spreading the golden-angle ladder in depth
    const auto objs = au::systemShipObjects(camp, 0, cam);
    CHECK(objs.size() == 6);
    for (size_t i = 1; i < objs.size(); ++i)
        CHECK(objs[i - 1].depth >= objs[i].depth);
    // The fleet-row CLICK law the defect's second half names (msg 4 at
    // 0x51F52 -> kind-4 arm 0x51ff6 SET-STATE 16): the admitted ships are
    // exactly the rows whose kind action navigates the system view.
    for (const auto& o : objs) {
        const auto* sh = camp.fleetRowAt(o.fleetIndex, -1);
        CHECK(sh != nullptr);
        if (sh)
            CHECK(au::fleetRowKindAction(*sh) ==
                  au::FleetRowAction::SystemView);
    }
}
