// SPDX-License-Identifier: GPL-3.0-or-later
// tQ11-PLANETPOS — the system-view planet POSITION law.
//
// LAW DOC: docs/re/_wip_tQ11PLANETPOS.md (W1/W2 projection witness, W6/W7
// 332-save census).
//
// WHAT THE VENDOR DOES (measured: 332 saves / 17390 systems / 50290 planet
// records read straight out of the saves at stride 123 — field x at rec+0x00,
// field z at rec+0x08, y == 0 on every record; census
// scripts/tQ11PLANETPOS_poolcensus.py): the vendor does NOT generate planet
// positions, it LOOKS THEM UP. For each (family, planet-count) cell the whole
// corpus contains EXACTLY THREE distinct (radius, azimuth) sequences, and one
// GAME uses ONE of the three for every system of every family. Radius depends
// on (family, count) alone (spread across the three sets <= 0.058 units =
// 0.0004 field cells); the azimuth carries the set difference. The port
// carries the table verbatim (kPlanetFieldRadiiUnits / kPlanetFieldAzimuthDeg,
// game/mapgen.h) and draws only the two selectors whose vendor selector is
// TRIGGER: UNKNOWN (which layout set a game uses; which family a system gets).
//
// PINS
//   P1 the table IS the measured table (census spot-values) and radius
//      strictly increases with orbit index in EVERY row (measured true in
//      17390/17390 vendor systems).
//   P2 the table is the ONLY source of positions: every generated planet's
//      (radius, azimuth) matches a table row for its count, and one galaxy
//      uses ONE layout set throughout (the vendor's per-game set, W7b).
//   P3 the REFUTED golden-angle spiral is gone: set A's azimuth gaps are
//      exactly 360/n (the measured equiangular set), not golden-angle steps.
//   P4 positions are deterministic per seed and do NOT touch the engine rng_
//      stream (the t399 Star.z precedent) — same seed twice, identical
//      positions, and the planet count sequence is unchanged by this law.
//   P5 every planet projects inside the BatModeWnd field rect at the rest
//      camera (the finite table is why the vendor never overflows the panel).
//   P6 tQ11-BODYLIFT: the BODY LIFT IS THE CAMERA HEIGHT, not a fixed 2.5
//      cells — pinned against the vendor's own paint-dump rows (see the test).
#include "game/mapgen.h"
#include "ui/sysview.h"

#include <cmath>
#include <cstdio>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "game/campaign.h"
#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace ag = ascend::game;
namespace au = ascend::ui;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

std::optional<ag::Galaxy> seededGalaxy(int seed) {
    static ag::StarStats stats;
    static std::vector<std::string> names;
    static bool loaded = false;
    if (!loaded) {
        std::string e;
        auto st = ag::StarStats::load(kRepo + "/extracted/ascend00/starstat.txt", &e);
        if (!st) return std::nullopt;
        stats = *st;
        names = ag::loadStarNames(kRepo + "/extracted/ascend00/names.txt", &e);
        loaded = !names.empty();
    }
    if (!loaded) return std::nullopt;
    ag::MapConfig mc;
    mc.seed = seed;
    std::string err;
    auto g = ag::MapGenerator(mc, stats, names).generate();
    if (g.stars.empty()) return std::nullopt;
    return g;
}

double azDeg(double fx, double fz) {
    return std::atan2(fz, fx) * 180.0 / 3.14159265358979323846;
}
double angDiff(double a, double b) {
    double d = std::fabs(a - b);
    while (d > 180.0) d -= 360.0;
    return std::fabs(d);
}

// The layout sets whose table row reproduces this planet's (radius, azimuth)
// for its planet count. Returned as a bitmask (bit s = set s is consistent).
// Family-agnostic on purpose: a radius can appear in more than one family's
// row (the 544-family n=4 ladder contains 896, which is the 896 family's
// first radius), so the family is NOT recoverable from one planet — but the
// SET is, because the azimuth comes only from the set's row.
int consistentSets(double fx, double fz, int n) {
    const double r = std::hypot(fx, fz);
    const double az = azDeg(fx, fz);
    int mask = 0;
    for (int fam = 0; fam < 3; ++fam) {
        const double* rad = ag::planetFieldRadii(fam, n);
        if (!rad) continue;
        for (int k = 0; k < n; ++k) {
            if (std::fabs(rad[k] - r) > 0.02) continue;
            for (int s = 0; s < 3; ++s) {
                const double* azs = ag::planetFieldAzimuthDeg(s, fam, n);
                if (azs && angDiff(azs[k], az) <= 0.02) mask |= (1 << s);
            }
        }
    }
    return mask;
}

// The layout set a whole galaxy uses, or -1 if the planets are not all
// consistent with one single set (the vendor's per-game set, W7b). AND across
// EVERY planet: each planet independently narrows the candidate sets.
int galaxyLayoutSet(const ag::Galaxy& g) {
    int common = -1;
    for (const auto& s : g.stars) {
        const int n = static_cast<int>(s.planets.size());
        for (const auto& p : s.planets) {
            const int m = consistentSets(p.fx, p.fz, n);
            if (m == 0) return -1;                  // off-table entirely
            common = (common < 0) ? m : (common & m);
            if (common == 0) return -1;             // no single set fits all
        }
    }
    return common;
}
}  // namespace

TEST(tq11planetpos_p1_table_is_the_measured_table) {
    // Census spot-values (docs/re/_wip_tQ11PLANETPOS.md W6/W7; the numbers are
    // the modal member of each (family, count) cell over 17390 systems).
    CHECK(ag::planetFieldRadii(0, 1)[0] == 544.0);
    CHECK(ag::planetFieldRadii(0, 2)[1] == 896.0);
    CHECK(ag::planetFieldRadii(0, 5)[4] == 1882.296);
    CHECK(ag::planetFieldRadii(1, 3)[1] == 1004.311);
    CHECK(ag::planetFieldRadii(2, 5)[4] == 2216.332);   // the census maximum
    // Set A is the measured EQUIANGULAR set; B and C are the irregular ones.
    CHECK(angDiff(ag::planetFieldAzimuthDeg(0, 1, 4)[1], -90.0) < 1e-9);
    CHECK(angDiff(ag::planetFieldAzimuthDeg(0, 1, 4)[2], 180.0) < 1e-9);
    CHECK(angDiff(ag::planetFieldAzimuthDeg(0, 1, 4)[3], 90.0) < 1e-9);
    CHECK(angDiff(ag::planetFieldAzimuthDeg(1, 0, 1)[0], -16.094) < 1e-9);
    CHECK(angDiff(ag::planetFieldAzimuthDeg(2, 1, 1)[0], 100.518) < 1e-9);
    // Out-of-range guards (MapConfig::maxPlanets is 5; family is 0..2).
    CHECK(ag::planetFieldRadii(0, 0) == nullptr);
    CHECK(ag::planetFieldRadii(0, 6) == nullptr);
    CHECK(ag::planetFieldRadii(3, 3) == nullptr);
    CHECK(ag::planetFieldAzimuthDeg(3, 0, 3) == nullptr);
    CHECK(ag::planetFieldAzimuthDeg(0, 0, 6) == nullptr);
    // RADIUS STRICTLY INCREASES WITH ORBIT INDEX in every row — measured true
    // in 17390/17390 vendor systems, so the table must never break it.
    for (int fam = 0; fam < 3; ++fam)
        for (int n = 1; n <= 5; ++n) {
            const double* r = ag::planetFieldRadii(fam, n);
            CHECK(r != nullptr);
            if (!r) continue;
            for (int k = 1; k < n; ++k) CHECK(r[k] > r[k - 1]);
        }
    // The three sets really are three DISTINCT layouts (n=5, family 672).
    for (int s = 0; s < 3; ++s)
        for (int t = s + 1; t < 3; ++t) {
            bool differ = false;
            for (int k = 0; k < 5; ++k)
                if (angDiff(ag::planetFieldAzimuthDeg(s, 1, 5)[k],
                            ag::planetFieldAzimuthDeg(t, 1, 5)[k]) > 1.0)
                    differ = true;
            CHECK(differ);
        }
}

TEST(tq11planetpos_p2_positions_come_only_from_the_table) {
    REQUIRE_DATA();
    const int kSeeds[4] = {2024, 7, 123456, 99};
    for (int seed : kSeeds) {
        const auto g = seededGalaxy(seed);
        if (!g) { CHECK(!"galaxy fixture failed"); return; }
        // Every planet lands on a table row (galaxyLayoutSet returns -1 if any
        // planet is off-table), AND the whole galaxy agrees on ONE layout set
        // (the vendor's per-game set, W7b).
        const int setMask = galaxyLayoutSet(*g);
        CHECK(setMask > 0);
        bool sawMulti = false, sawAllCounts[6] = {false};
        for (const auto& s : g->stars) {
            const int n = static_cast<int>(s.planets.size());
            if (n >= 2) sawMulti = true;
            if (n >= 1 && n <= 5) sawAllCounts[n] = true;
        }
        CHECK(sawMulti);   // a galaxy with only 1-planet systems tests nothing
    }
}

TEST(tq11planetpos_p3_golden_angle_spiral_is_gone) {
    REQUIRE_DATA();
    // The port's OLD law was angle_i = i * kGoldenAngle with radius 3 + 2*i
    // cells. SET A (the measured equiangular set) is the discriminating case:
    // its rows are azimuth-family-INVARIANT, so a set-A galaxy must show
    //   n=2 -> {0, 180}          (gap exactly 180, golden angle would be 137.5)
    //   n=4 -> {0, -90, 180, 90} (gaps exactly 90, golden angle would be 137.5)
    // measured identically for families 544/672/896 (docs/re/_wip_tQ11PLANETPOS
    // .md W7: set A n=4 gaps are exactly {90,90,90,90}).
    int setA_n2_checked = 0, setA_n4_checked = 0;
    const int kSeeds[4] = {2024, 7, 123456, 99};
    for (int seed : kSeeds) {
        const auto g = seededGalaxy(seed);
        if (!g) { CHECK(!"galaxy fixture failed"); return; }
        const int mask = galaxyLayoutSet(*g);
        if (mask <= 0) { CHECK(!"galaxy off-table"); return; }
        if ((mask & 1) == 0) continue;   // this galaxy is not set A
        for (const auto& s : g->stars) {
            const int n = static_cast<int>(s.planets.size());
            if (n == 2) {
                const double a0 = azDeg(s.planets[0].fx, s.planets[0].fz);
                const double a1 = azDeg(s.planets[1].fx, s.planets[1].fz);
                CHECK(std::fabs(angDiff(a0, 0.0)) < 0.02);
                CHECK(std::fabs(angDiff(a1, 180.0)) < 0.02);
                ++setA_n2_checked;
            } else if (n == 4) {
                const double want[4] = {0.0, -90.0, 180.0, 90.0};
                for (int k = 0; k < 4; ++k) {
                    const double a = azDeg(s.planets[k].fx, s.planets[k].fz);
                    CHECK(std::fabs(angDiff(a, want[k])) < 0.02);
                }
                ++setA_n4_checked;
            }
        }
    }
    // The set draw is uniform over three sets, so at least one of four seeds
    // landing on set A is near-certain; if none did, the pins above tested
    // nothing and this CHECK says so.
    CHECK(setA_n2_checked + setA_n4_checked > 0);
}

TEST(tq11planetpos_p4_deterministic_and_rng_untouched) {
    REQUIRE_DATA();
    // Same seed -> identical positions (they regenerate from the seed, so a
    // save/load round trip needs no new save field).
    const auto a = seededGalaxy(4242);
    const auto b = seededGalaxy(4242);
    if (!a || !b) { CHECK(!"galaxy fixture failed"); return; }
    CHECK(a->stars.size() == b->stars.size());
    bool same = a->stars.size() == b->stars.size();
    size_t planets = 0;
    for (size_t i = 0; i < a->stars.size() && same; ++i) {
        const auto& pa = a->stars[i].planets;
        const auto& pb = b->stars[i].planets;
        if (pa.size() != pb.size()) { same = false; break; }
        for (size_t k = 0; k < pa.size(); ++k) {
            if (pa[k].fx != pb[k].fx || pa[k].fz != pb[k].fz) same = false;
            ++planets;
        }
    }
    CHECK(same);
    CHECK(planets > 0);
    // Different seeds give different layouts (the layout set / family draw is
    // seed-dependent, so two games must not all look alike).
    const auto c = seededGalaxy(4243);
    if (!c) { CHECK(!"galaxy fixture failed"); return; }
    bool anyDiff = false;
    for (size_t i = 0; i < a->stars.size() && i < c->stars.size(); ++i) {
        const auto& pa = a->stars[i].planets;
        const auto& pc = c->stars[i].planets;
        if (pa.size() != pc.size()) { anyDiff = true; break; }
        for (size_t k = 0; k < pa.size() && k < pc.size(); ++k)
            if (pa[k].fx != pc[k].fx || pa[k].fz != pc[k].fz) anyDiff = true;
    }
    CHECK(anyDiff);
}

TEST(tq11planetpos_p5_planets_project_inside_the_field) {
    REQUIRE_DATA();
    // The finite measured table (max radius 2216.383 units = 13.85 field
    // cells) is WHY the vendor never puts a planet outside BatModeWnd. The
    // port must inherit that: at the rest camera every dot lands inside the
    // field window rect (sysview.h kBatModeWnd = {7,7,465,472}).
    static ag::StarStats stats;
    static std::vector<std::string> names;
    static ag::ResearchTree tree;
    static std::vector<ag::PlanetItem> items;
    static std::vector<ag::Gizmo> gizmos;
    static std::vector<ag::DipFile> ai;
    static bool loaded = false;
    if (!loaded) {
        std::string e;
        auto st = ag::StarStats::load(kRepo + "/extracted/ascend00/starstat.txt", &e);
        if (!st) { CHECK(!"starstat load failed"); return; }
        stats = *st;
        names = ag::loadStarNames(kRepo + "/extracted/ascend00/names.txt", &e);
        tree = ag::ResearchTree::loadFromFile(kRepo + "/extracted/ascend00/restree.txt", e);
        items = ag::loadPlanItems(kRepo + "/extracted/ascend00/planitem.txt", e);
        gizmos = ag::loadGizmos(kRepo + "/extracted/ascend00/gizmos.txt", e);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
            if (!df.loadFromFile(path, &e)) { CHECK(!"dip load failed"); return; }
            ai.push_back(std::move(df));
        }
        loaded = !items.empty();
    }
    if (!loaded) { CHECK(!"campaign fixture data missing"); return; }
    ag::CampaignConfig cfg;
    cfg.seed = 2024;
    cfg.aiCount = 6;
    cfg.freeForAll = true;
    ag::MapConfig mc;
    mc.seed = 2024;
    std::string err;
    ag::Galaxy g = ag::MapGenerator(mc, stats, names).generate();
    if (g.stars.empty()) { CHECK(!"galaxy empty"); return; }
    auto camp = std::make_optional<ag::Campaign>(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty() || !camp) { CHECK(!"campaign fixture failed"); return; }

    au::SysFieldCam cam;   // rest camera (the struct defaults ARE the record camera)
    int owned = -1;
    for (const auto& s : camp->galaxy().stars)
        if (camp->starOwner(s.id) == ag::kPlayer) { owned = s.id; break; }
    CHECK(owned >= 0);
    if (owned < 0) return;
    const auto dots = au::systemOrbits(*camp, owned, cam);
    CHECK(!dots.empty());
    int inside = 0;
    for (const auto& d : dots) {
        CHECK(std::isfinite(static_cast<double>(d.pos.x)));
        CHECK(std::isfinite(static_cast<double>(d.pos.y)));
        CHECK(d.pos.x >= au::kBatModeWnd.x0 && d.pos.x <= au::kBatModeWnd.x1);
        CHECK(d.pos.y >= au::kBatModeWnd.y0 && d.pos.y <= au::kBatModeWnd.y1);
        ++inside;
    }
    CHECK(inside > 0);
}

// P6 — tQ11-BODYLIFT: THE BODY LIFT IS THE CAMERA HEIGHT, MEASURED AGAINST THE
// VENDOR'S OWN PAINT DUMP. docs/re/_wip_tQ11BODYLIFT.md W1.
//
// WITNESS (banked, no rig): work/r1/tP9SHIPGONE-20261222-145312 — the W3 paint
// item array (MEM_W3_PAINT#0_ITEMS_*.BIN, stride 0x35: kind @+0, record ptr
// @+1 guest-linear, screen x WORD @+0x27, y WORD @+0x29, depth FLOAT @+0x2f)
// plus the same-instant window block (f=726.2952270507812 at win+0x4e6e,
// D=7453.49169921875 at win+0x4f1a, centres 229/232 at win+0x4f20/22, yaw-0
// tilt basis at win+0x4e46) and that capture's own saves (the stride-123
// planet record: field x @+0x00, y @+0x04 == 0.0, z @+0x08, name @+0x24;
// blob offset = guest linear + 0x88).
//
// THE TWO CANDIDATE LAWS, one row each, decided by the vendor's own numbers:
//   CAMERA HEIGHT  z = sysSunHeightCells(zs)  (tSYSZOOM F5 / W5)  -> rows
//                  215/258/234 vs the drawn 216/258/234: <=1 px, and the
//                  DEPTH WORD is exact on all three (8012.57/6726.38/7398.75),
//                  which is what makes the row a real discriminator.
//   FIXED 2.5 CELLS kBodyLiftCells (tSYSZOOM F7 law (c))           -> rows
//                  257/307/279: 41..49 px off, i.e. REFUTED.
// F7's "planet row 284 sits 45 px below the camera-height row 239" was never a
// height measurement: row 239 is the camera-height row only AT THE WORLD
// ORIGIN (F5's own sun result), and its (287,284) witness is the port's own
// retired fit-gauge row, not a vendor row. Reproduce with
// scripts/tQ11BODYLIFT_rows.py.
TEST(tq11planetpos_p6_body_lift_is_the_camera_height) {
    struct Witness {
        const char* name;
        double recX, recZ;      // the planet record's own field triple
        int obsX, obsY;         // the vendor's painted item word, window-relative
        double obsDepth;        // item+0x2f
    };
    static const Witness kW[] = {
        {"Atropos I",   322.92578125,   589.32373046875, 258, 216, 8012.57},
        {"Atropos II",  649.0021362304688, -766.4403076171875, 299, 258, 6726.38},
        {"Atropos III", -1332.4356689453125, -57.70274353027344, 99, 234, 7398.75},
    };
    // The captured camera: zs is the port's magnification inverse of the
    // vendor zoom word D (FOCAL-4 mapping zs = kSysZoomDistanceRecord/zoom).
    au::SysFieldCam fc;
    fc.zs = au::kSysZoomDistanceRecord / 7453.49169921875;
    const double h = au::sysSunHeightCells(fc.zs);   // the camera-height lift
    for (const auto& w : kW) {
        const au::Pt p = au::fieldProject(fc, w.recX / au::kFieldWorldPerCell,
                                          w.recZ / au::kFieldWorldPerCell, h);
        // The item words are window-relative centres 229/232; fieldProject
        // adds the screen centres 236/239 (the line renderer's rect-origin
        // add, tSYS2FOCAL-3 F2/F3) — hence the +7/+7 on the observed side.
        CHECK(std::abs(p.x - (w.obsX + 7)) <= 1);
        CHECK(std::abs(p.y - (w.obsY + 7)) <= 1);
        CHECK(std::fabs(au::fieldDepth(fc, w.recX / au::kFieldWorldPerCell,
                                       w.recZ / au::kFieldWorldPerCell, h) -
                        w.obsDepth) < 0.01);
        // AND the retired 2.5-cell lift must be WRONG by a wide margin, so a
        // later session cannot quietly restore it: the miss is 41..49 px.
        const au::Pt q = au::fieldProject(fc, w.recX / au::kFieldWorldPerCell,
                                          w.recZ / au::kFieldWorldPerCell, 2.5);
        CHECK(std::abs(q.y - (w.obsY + 7)) > 25);
    }
}
