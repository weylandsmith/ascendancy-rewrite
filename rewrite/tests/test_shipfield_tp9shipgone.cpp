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
//   POSITION — tQ11-SHIPARM-PORT (docs/re/_wip_tQ11SHIPARMPORT.md): the
//   ship's OWN record triple posX/posY/posZ (vendor +0x9e/+0xa2/+0xa6 —
//   authoritative: 36 writers with ZERO inside the paint region while the
//   paint region READS it 7x; 13/13 banked kind-2 triples are exact
//   multiples of 32 = the S68 quantizer stamp; the yaw-32 capture's
//   post-paint save is byte-identical to the never-painted live save
//   26/26 slots). Projected through the pinned field affine with the
//   triple's y consumed as Yw directly. The earlier labelled scatter
//   (sysShipLayout, band 4.9..13.4, lift 1.4*r) is RETIRED — the witness
//   lift/r ratio is not constant (1.262..1.777 over the 13).
// Mutation anchors: admitting an orbiter/transit ship fails P1; dropping the
// owner from SysShipObj or gating on kPlayer fails P2; swapping the dropline
// colour gate polarity fails P3; sorting ASCENDING fails P4; swapping the
// hull-class frame selector fails P5; feeding the triple's y as the height
// (instead of Yw) or negating it fails the witness pin P6; seeding the
// jitter two-sided fails P7.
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
// tQ11-SHIPARM-PORT: the geometry is now the record TRIPLE, so the gate is
// exercised on the 13 banked witness triples (the same words P6 pins) plus
// the plane-level witness (the one ship with y above the plane's camera
// height — its h < 0 foot sits BELOW the sprite only when h > 0; at h <= 0
// the sprite sits at/below the foot and reads pal114, matching the witness
// f1f = 0 ship).
TEST(shipfield_dropline_gate_tp9shipgone) {
    REQUIRE_DATA();
    // Geometry-only check of the gate predicate the painter uses, on the 13
    // banked witness triples (_wip_tQ11SHIPARM W1b) through the capture
    // camera (zs = record/7453.4917, the BODYLIFT W2 fit camera).
    au::SysFieldCam fc;
    fc.zs = au::kSysZoomDistanceRecord / 7453.49169921875;
    static const float kTrip[13][3] = {
        {1152, -1536, 1280}, {1280, -1760, 1504}, {224, -128, 768},
        {256, -640, 864},    {-320, 64, 480},     {-960, 960, 64},
        {192, -416, 736},    {1280, -1760, 1344}, {352, -672, 800},
        {128, -352, 768},    {448, -800, 992},    {896, -1312, 1248},
        {1280, -1760, 1344}};
    int lifted = 0, atPlane = 0;
    for (auto& t : kTrip) {
        const double h =
            (au::kFieldPlaneRatio * au::sysZoomScalar(fc.zs) - t[1]) /
            au::kFieldWorldPerCell;
        const au::Pt pos = au::fieldProject(fc, t[0] / au::kFieldWorldPerCell,
                                            t[2] / au::kFieldWorldPerCell, h);
        const au::Pt foot = au::fieldProject(
            fc, t[0] / au::kFieldWorldPerCell, t[2] / au::kFieldWorldPerCell,
            0.0);
        const bool above = foot.y > pos.y;
        above ? ++lifted : ++atPlane;
        // The witness census: 12 lifted (f1f != 0) + 1 plane-level (f1f = 0).
        // The plane-level ship is (-960,960,64): its y=960 EXCEEDS the camera
        // plane height 0.125*zoom (881.45 at the record camera, 931.69 at the
        // capture camera), so its height h < 0 and the sprite sits BELOW its
        // plane foot — foot.y > pos.y is false, the pal114 side, matching the
        // measured f1f = 0 on exactly this ship (BODYLIFT W2: the one
        // ship at/below plane level).
        if (t[1] == 960.f) CHECK(!above);
        else CHECK(above);
    }
    CHECK(lifted == 12);
    CHECK(atPlane == 1);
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
    // Spread them along x (field units, 32-aligned like the vendor's) so the
    // DESCENDING sort has distinct depths to order (tQ11-SHIPARM-PORT: depth
    // now comes from the record triple, not a scatter).
    for (int i = 0; i < 6; ++i) f[size_t(i)].posX = float(320 + 320 * i);
    camp.setFleetForTest(f);
    au::SysFieldCam cam;
    cam.yaw = 0.7;  // a yaw spreading the x spread across depth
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

// P6 — tQ11-SHIPARM-PORT WITNESS PIN (docs/re/_wip_tQ11SHIPARMPORT.md W0/W1,
// witness work/r1/tP9SHIPGONE-20261222-145312 save 44.sav, item dump
// MEM_W3_PAINT#0_ITEMS_000000_00FE18F0.BIN): the 13 banked kind-2 record
// triples, projected through systemShipObjects at the CAPTURE camera
// (zs = kSysZoomDistanceRecord/7453.4917 — the capture's [win+0x4f1a]), must
// reproduce the banked paint rows to <=1 px and the item+0x2f depths EXACTLY
// (the BODYLIFT W2 fit: 3 ships pinned (331,67)/8182.08, (341,45)/8323.75,
// (140,315)/7817.79; obs = pred + (7,7) rect-origin add, FOCAL-3). This is
// the pin that FAILS if the triple's y is consumed as a height instead of as
// Yw (the height reading moves the depth by 2*160*Yw*sin — hundreds of units,
// not 0.00), if y is negated, or if the scatter law returns.
TEST(shipfield_triple_witness_pin_tq11shiparmport) {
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
    // The 13 banked triples (_wip_tQ11SHIPARM W1b): x,y,z world units.
    static const float kTrip[13][3] = {
        {1152, -1536, 1280}, {1280, -1760, 1504}, {224, -128, 768},
        {256, -640, 864},    {-320, 64, 480},     {-960, 960, 64},
        {192, -416, 736},    {1280, -1760, 1344}, {352, -672, 800},
        {128, -352, 768},    {448, -800, 992},    {896, -1312, 1248},
        {1280, -1760, 1344}};
    std::vector<ag::ShipInTransit> f;
    for (auto& t : kTrip) {
        ag::ShipInTransit s = mkShip(0, star, -1, -1, 1);
        s.posX = t[0]; s.posY = t[1]; s.posZ = t[2];
        f.push_back(s);
    }
    camp.setFleetForTest(f);
    au::SysFieldCam cam;
    cam.zs = au::kSysZoomDistanceRecord / 7453.49169921875;  // the capture cam
    const auto objs = au::systemShipObjects(camp, star, cam);
    CHECK(objs.size() == 13);
    // The three BANKED paint witnesses (BODYLIFT W2): predicted screen =
    // observed + (7,7) (the line renderer's rect-origin add, FOCAL-3 F2/F3 —
    // fieldProject returns WINDOW coords, the banked obs are RECT coords),
    // depth EXACT. {triple index, obs x, obs y, obs depth}
    static const double kObs[3][5] = {
        {0, 331, 68, 8182.08},   // (1152,-1536,1280) rec 0x27c1f7
        {1, 341, 46, 8323.75},   // (1280,-1760,1504) rec 0x27c359
        {5, 141, 315, 7817.79},  // (-960,960,64)     rec 0x27cd07
    };
    for (const auto& w : kObs) {
        const int idx = int(w[0]);
        // Find this triple's object (the sort reorders; match by fleetIndex).
        const au::SysShipObj* o = nullptr;
        for (const auto& c : objs) {
            if (c.fleetIndex == idx) { o = &c; break; }
        }
        CHECK(o != nullptr);
        if (!o) return;
        // fieldProject returns WINDOW coords (kFieldPcX/Y include the rect
        // origin 7,7); the banked obs are RECT coords, so obs + 7.
        CHECK(std::abs(o->pos.x - (int(w[1]) + 7)) <= 1);
        CHECK(std::abs(o->pos.y - (int(w[2]) + 7)) <= 1);
        CHECK(std::abs(o->depth - w[3]) < 0.01);
    }
    // Mutation guards pinned by the fit itself: feeding y as the HEIGHT
    // argument (instead of Yw) or negating y both blow the depth past 0.01.
    {
        const double zoom = au::sysZoomScalar(cam.zs);
        const double y = -1536.0, x = 1152.0, z = 1280.0;
        const double hWrong = y / au::kFieldWorldPerCell;  // y as height
        const double dWrong =
            au::fieldDepth(cam, x / au::kFieldWorldPerCell,
                           z / au::kFieldWorldPerCell, hWrong);
        CHECK(std::abs(dWrong - 8182.08) > 100.0);  // mutated -> far off
        const double hNeg =
            (au::kFieldPlaneRatio * zoom + y) / au::kFieldWorldPerCell;
        const double dNeg =
            au::fieldDepth(cam, x / au::kFieldWorldPerCell,
                           z / au::kFieldWorldPerCell, hNeg);
        CHECK(std::abs(dNeg - 8182.08) > 100.0);  // negated y -> far off
    }
}

// P7 — tQ11-SHIPARM-PORT ARRIVAL SEED LAW (0x21f77..0x2202f, the state 5->4
// placement tail; decode _wip_tQ11SHIPARMPORT W2): x,z = snap(LCG%200) in
// {0,32,...,192} (the idiv remainder is NON-NEGATIVE — 0x21ff7 sar fills 0
// for the (state>>16)&0x7fff draw), y = snap(-200.0) = -192 EXACTLY (the
// [0x242aee] = -200.0 constant, ties-away-from-zero S68 quantizer). The
// stream is the port's own (salt named non-port), so the PIN is the BAND and
// the y constant, not specific draws.
TEST(shipfield_arrival_seed_band_tq11shiparmport) {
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
    for (int i = 0; i < 200; ++i) {
        ag::ShipInTransit s;
        camp.seedShipFieldPos(s);
        CHECK(s.posY == -192.0f);  // q(-200) EXACT; a two-sided jitter or a
                                   // missing constant fails here
        CHECK(s.posX >= 0.0f && s.posX <= 192.0f);
        CHECK(s.posZ >= 0.0f && s.posZ <= 192.0f);
        CHECK(std::fmod(s.posX, 32.0f) == 0.0f);  // S68 quantizer stamp
        CHECK(std::fmod(s.posZ, 32.0f) == 0.0f);
    }
}

// P8 — tP10-SHIPORDER-F ARRIVAL SEED AT THE LANE MOUTH
// (docs/re/_wip_tP10SHIPORDERF.md F2b/F3/F4). The vendor's placement tail
// 0x21f58 seeds the state-4 triple at the lane record's EXIT-END stub vector
// [lane+0x08]/[lane+0x14] PLUS the 0x21fdd/-200.0 height offset and the two
// %200 jitters. Measured law (bank-t261-t1255, 20/20 endpoints): the stub
// vector is unit(srcStar - dstStar) * (25/22*|d| + 2000) FIELD UNITS
// (160/cell — same units the lane drawer's kLaneStubCells=13 stub uses),
// parallel to the strategic star delta within 0.5 units; the endpoint chosen
// is the ARRIVAL star's end because the tail itself stores the chosen
// endpoint pointer as the state-4 parent handle (0x2203a `mov [esi+0x59],edi`)
// and the state-4 parent IS the star the ship is in (predicate 0x2237a).
// So: mouth direction = unit(src - dst) from the destination, length
// 25/22*|d|+2000; jitter adds %200 to X and Z only (0x21feb, 0x2200c), and
// -200.0 to the HEIGHT axis (0x21fdd [0x242aee], exact).
TEST(shipfield_arrival_seed_lane_mouth_tp10shiporderf) {
    REQUIRE_DATA();
    ag::CampaignConfig cfg;
    cfg.seed = 2024;
    cfg.aiCount = 6;
    cfg.freeForAll = true;
    static ag::StarStats stats;
    static std::vector<std::string> names;
    static ag::ResearchTree tree;
    static std::vector<ag::PlanetItem> items;
    static ag::Gizmo gizmos2[1];
    static std::vector<ag::Gizmo> giz;
    static std::vector<ag::DipFile> ai;
    static bool loaded = false;
    (void)gizmos2;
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
        giz = ag::loadGizmos(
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
    ag::Campaign camp(cfg, g, &tree, items, giz, ai, &err);
    if (!err.empty()) { CHECK(!"campaign fixture failed"); return; }

    int checked = 0;
    for (const auto& ln : g.lanes) {
        if (checked >= 30) break;  // a lane census, not the whole galaxy
        ++checked;
        const auto& a = g.stars[size_t(ln.a)];
        const auto& b = g.stars[size_t(ln.b)];
        // Mouth vector in field units: unit(a-b) * (25/22|d| + 2000);
        // port star (x,y) = field plane, star z = field HEIGHT axis.
        const double dx = double(a.x) - b.x, dy = double(a.y) - b.y,
                     dz = double(a.z) - b.z;
        const double d = std::sqrt(dx * dx + dy * dy + dz * dz);
        if (d < 1e-9) continue;
        const double s = (25.0 / 22.0 * d + 2000.0) / d;
        for (int i = 0; i < 25; ++i) {
            ag::ShipInTransit sh;
            camp.seedShipFieldPos(sh, ln.a, ln.b);  // arriving FROM a AT b
            // The seed sits on the stub circle about the destination mouth,
            // within the jitter: per axis |err| <= 199 (the %200 draws) + 16
            // (the S68 snap), so <= sqrt(2)*215 ~= 305 (the %200 draws).
            const double ex = sh.posX - dx * s, ey = sh.posZ - dy * s;
            CHECK(std::sqrt(ex * ex + ey * ey) <= 305.0);
            CHECK(std::abs(ex) <= 215.0 + 1.0);
            CHECK(std::abs(ey) <= 215.0 + 1.0);
            // Direction: the seed must be on the FAR side of the mouth from
            // the destination (dot with the mouth direction > 0) — a star-
            // origin seed (the pre-F placeholder) fails this on long lanes.
            CHECK(dx * sh.posX + dy * sh.posZ > 0.0);
            // Height: vendor y = star z axis; -200 exact, no jitter leg
            // (0x21fdd once on the height axis; idiv legs hit X/Z only).
            CHECK(sh.posY == std::round((dz * s - 200.0) / 32.0) * 32.0f);
            CHECK(std::fmod(sh.posX, 32.0f) == 0.0f);  // S68 quantizer stamp
            CHECK(std::fmod(sh.posZ, 32.0f) == 0.0f);
        }
    }
    CHECK(checked >= 10);
    // Degenerate branch: no lane (src == dst or -1) keeps the old band law.
    for (int i = 0; i < 25; ++i) {
        ag::ShipInTransit sh;
        camp.seedShipFieldPos(sh);
        CHECK(sh.posY == -192.0f);
        CHECK(sh.posX >= 0.0f && sh.posX <= 192.0f);
        CHECK(sh.posZ >= 0.0f && sh.posZ <= 192.0f);
    }
}
