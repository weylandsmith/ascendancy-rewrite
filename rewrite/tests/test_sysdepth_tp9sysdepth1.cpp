// SPDX-License-Identifier: GPL-3.0-or-later
// tP9SYSDEPTH-1 pin (docs/re/_wip_tP9SYSWITE1.md W11): the vendor SORTS the
// system-field display list by depth before painting it. Frame pre-pass
// 0x1d7dc clears lists (0x1a338 at 0x1d7f1/0x1d7f8/0x1d803), runs the
// producer 0x1bfa4 (0x1d815), then SORTS list OBJ (win+0x1d36) at 0x1d81c
// and list B (win+0x253a) at 0x1d823 through generic sort 0x76ec6
// (elem size 4, median-of-3 quicksort; its partition 0x76fd9 sorts ASCENDING
// under ITS comparator, 0x770fd). Comparator 0x1a364 reads float [item+0x2f]:
// A>B -> -1 (0x1a386), A<B -> +1 (0x1a38f) = DESCENDING by depth. The
// renderer 0x1a4f8 then walks FORWARD (ebx++ 0x1a850, bound [win+0x800]
// 0x1a868) => FARTHEST PAINTED FIRST (painter's algorithm), and the hover
// hit-test 0x1a3b8 walks BACKWARD (0x1a3da dec edi) => nearest wins.
// item+0x2f = the perspective divisor: 0x530b4 out[2] (the slot 0x53374
// divides by, fld1;fdiv [eax+0x8] at 0x53389), stored at 0x1c33f/0x1c587
// after the >0 cull at 0x1c2da. LARGER = FARTHER.
// Port law pinned here: systemOrbits returns dots sorted DESCENDING by
// depth = fieldDepth (the czm term of fieldProject), painter walks forward.
#include "ui/sysview.h"

#include <cstdio>
#include <optional>
#include <string>
#include <vector>

#include "game/campaign.h"
#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
namespace ag = ascend::game;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

// Campaign fixture (same shape as test_sysview_t410 — loads the vendor
// tables; nullopt without data, every caller REQUIRE_DATA()s).
std::optional<ag::Campaign> seededCampaign() {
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
        if (!st) return std::nullopt;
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
            if (!df.loadFromFile(path, &e)) return std::nullopt;
            ai.push_back(std::move(df));
        }
        loaded = !items.empty();
    }
    if (!loaded) return std::nullopt;
    ag::CampaignConfig cfg;
    cfg.seed = 2024;
    cfg.aiCount = 6;
    cfg.freeForAll = true;
    ag::MapConfig mc;
    mc.seed = 2024;
    std::string err;
    ag::Galaxy g = ag::MapGenerator(mc, stats, names).generate();
    if (g.stars.empty()) return std::nullopt;
    auto camp = std::make_optional<ag::Campaign>(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty()) return std::nullopt;
    return camp;
}
}  // namespace

// fieldDepth IS the czm term of fieldProject: the divisor the pinhole 0x53374
// divides by (0x530b4 out[2]). Checked against a hand-computed czm from the
// affine constants (sysview.h t631-SYSZOOM block).
TEST(sysdepth_fielddepth_is_the_pinhole_divisor_tp9sysdepth1) {
    au::SysFieldCam fc;  // defaults: zs 1.0, yaw 0
    const double zoom = au::sysZoomScalar(fc.zs);
    // z = the BODY lift, which tQ11-BODYLIFT measured to be the CAMERA HEIGHT
    // (sysSunHeightCells), not the retired kBodyLiftCells=2.5 constant.
    const double zb = au::sysSunHeightCells(fc.zs);
    for (double X : {-7.0, 0.0, 3.5, 12.0}) {
        for (double Y : {-9.0, 0.0, 5.25}) {
            const double Yw = au::kFieldPlaneRatio * zoom -
                              zb * au::kFieldWorldPerCell;
            const double Zw = Y * au::kFieldWorldPerCell;
            const double want =
                au::kFieldSinTilt * Yw + au::kFieldCosTilt * Zw + zoom;
            const double got = au::fieldDepth(fc, X, Y, zb);
            CHECK(got == want);
        }
    }
    // LARGER = FARTHER: moving away from the camera along +Y (the depth axis
    // of the affine, kFieldCosTilt-weighted) strictly increases the key.
    CHECK(au::fieldDepth(fc, 0.0, 9.0, 0.0) > au::fieldDepth(fc, 0.0, 3.0, 0.0));
}

// systemOrbits returns the bodies SORTED DESCENDING by that key (vendor
// 0x1a39c sort law: comparator 0x1a364 negates, partition ascends => the
// stored vector is descending; renderer 0x1a4f8 walks forward => far-first).
TEST(sysdepth_orbits_sorted_descending_tp9sysdepth1) {
    REQUIRE_DATA();
    const auto camp = seededCampaign();
    if (!camp) { CHECK(!"campaign fixture failed"); return; }
    au::SysFieldCam cam;
    cam.yaw = 0.7;  // a yaw where orbit radii 3..12 give distinct depths
    int owned = -1;
    for (const auto& s : camp->galaxy().stars)
        if (camp->starOwner(s.id) == ag::kPlayer) { owned = s.id; break; }
    CHECK(owned >= 0);
    if (owned < 0) return;
    const auto dots = au::systemOrbits(*camp, owned, cam);
    CHECK(dots.size() >= 2);  // need >=2 bodies to test an ORDER
    for (size_t i = 1; i < dots.size(); ++i)
        CHECK(dots[i - 1].depth >= dots[i].depth);
    // Determinism of the sorted order (std::stable_sort on equal keys).
    const auto again = au::systemOrbits(*camp, owned, cam);
    CHECK(again.size() == dots.size());
    for (size_t i = 0; i < again.size() && i < dots.size(); ++i)
        CHECK(again[i].planetIndex == dots[i].planetIndex);
}
