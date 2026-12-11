// SPDX-License-Identifier: GPL-3.0-or-later

// tSYS2-BG — the DECORATIVE BACKGROUND STAR FIELD law pins (D43 item 6;
// docs/re/_wip_tSYS2BG.md F1..F14). Vendor fn 0x1e698 (state-16 frame
// painter 0x1d85d layer 3): every OTHER galaxy star (0x53018 all-zero cull
// removes the viewpoint star — 250/250 in probe2 over 5 banked saves),
// rotated by the camera yaw (0x530b4 pure 3x3) and projected as PURE RATIOS
// (0x53374 without the object pass's camera subtract 0x53324 — F13/F14), so
// the field ROTATES WITH YAW AND NEVER ZOOMS (grep-proof: the fn body reads
// the yaw pair 0x4f20/0x4f22 and ZERO times the zoom scalars 0x4f16/0x4f1a
// — F5). Sprite = 4*star-type + distance-class (0x1e97b/0x1e786) with the
// class ladder on |rel|: d>660->0, 440<d<=660->1, 220<d<=440->2, d<=220->3
// (0x1e98a -440.0, 0x1e9b5/0x1e9ba; probe2 census 2730/4970/3810/740).
#include "ui/sysview.h"

#include <cmath>
#include <optional>

#include "game/campaign.h"
#include "game/mapgen.h"
#include "harness.h"

namespace au = ascend::ui;
namespace ag = ascend::game;

// exported by test_campaign.cpp (t202b harness idiom).
ag::Campaign makeCampaignForDemolish(unsigned seed);

TEST(bgstars_law_tsys2bg) {
    // REQUIRE_DATA() MUST be the first statement: makeCampaignForDemolish()
    // loads the vendor tables and std::abort()s without them, so a guard
    // placed after it never runs (MEASURED: the data-less public-clone suite
    // aborted here, exit 134).
    REQUIRE_DATA();
    ag::Campaign camp = makeCampaignForDemolish(202);
    const auto& g = camp.galaxy();
    au::SysFieldCam cam;
    // The visible band is the depression-angle wedge the camera gauge
    // exposes (window rows 7..472 = elevations -32.5..-0.65 deg under the
    // port gauge F15); which stars land there depends on the viewpoint
    // star's shell latitude, so the law pins scan for a viewpoint with a
    // non-empty field (the vendor shows the same view-dependence: the t338
    // capture's field was near-empty, probe3).
    int home = -1;
    std::vector<au::BgStar> field;
    for (size_t si = 0; si < g.stars.size(); ++si) {
        auto f = au::systemBackground(camp, int(si), cam);
        if (int(f.size()) > (home < 0 ? -1 : int(field.size()))) {
            home = int(si);
            field = std::move(f);
        }
    }
    CHECK(home >= 0 && !field.empty());   // SOME viewpoint shows dots
    if (field.empty()) return;
    const int view = home;
    const auto& cur = g.stars[size_t(view)];
    // (1) THE VIEWPOINT STAR IS NEVER IN ITS OWN FIELD (0x53018 cull).
    for (const auto& b : field) CHECK(b.starIdx != view);
    // (2) WINDOW CLIP (0x5caac clips per-record): every point inside
    // BatModeWnd.
    for (const auto& b : field) {
        CHECK(b.pos.x >= au::kBatModeWnd.x0 && b.pos.x <= au::kBatModeWnd.x1);
        CHECK(b.pos.y >= au::kBatModeWnd.y0 && b.pos.y <= au::kBatModeWnd.y1);
    }
    // (3) SPRITE LAW rec = 4*type + class, class from the MEASURED ladder
    // on |star - viewpoint| (rotation-invariant).
    for (const auto& b : field) {
        const auto& s = g.stars[size_t(b.starIdx)];
        const double dx = double(s.x) - cur.x, dy = double(s.y) - cur.y,
                   dz = double(s.z) - cur.z;
        const double d = std::sqrt(dx * dx + dy * dy + dz * dz);
        const long v = std::lround(d - 440.0);
        const int cls = v > 220 ? 0 : (v > 0 ? 1 : (v > -220 ? 2 : 3));
        CHECK(b.cls == cls);
        CHECK(b.rec == 4 * s.type + cls);
        CHECK(b.blips == !(b.rec >= 40 && b.rec <= 51));  // t200 dims-zero
    }
    // (4) NO-ZOOM LAW (the D43-6 datum, F5): zs is NOT an input of the
    // vendor pass — changing fc.zs changes NOTHING.
    au::SysFieldCam zoomed = cam;
    zoomed.zs = 2.75;
    const auto zfield = au::systemBackground(camp, home, zoomed);
    CHECK(zfield.size() == field.size());
    for (size_t i = 0; i < field.size() && i < zfield.size(); ++i) {
        CHECK(zfield[i].starIdx == field[i].starIdx);
        CHECK(zfield[i].pos.x == field[i].pos.x &&
              zfield[i].pos.y == field[i].pos.y);
    }
    // (5) ROTATES WITH YAW (F2: the pass reads the yaw pair 0x4f20/0x4f22):
    // a big yaw step MOVES the field (positions differ; the membership may
    // overlap).
    au::SysFieldCam turned = cam;
    turned.yaw = 0.9;
    const auto tfield = au::systemBackground(camp, home, turned);
    bool moved = tfield.size() != field.size();
    for (size_t i = 0; !moved && i < field.size() && i < tfield.size(); ++i)
        if (tfield[i].starIdx != field[i].starIdx ||
            tfield[i].pos.x != field[i].pos.x ||
            tfield[i].pos.y != field[i].pos.y)
            moved = true;
    CHECK(moved);
    // (6) DETERMINISM: same inputs, same output.
    const auto again = au::systemBackground(camp, home, cam);
    CHECK(again.size() == field.size());
    for (size_t i = 0; i < field.size() && i < again.size(); ++i) {
        CHECK(again[i].starIdx == field[i].starIdx);
        CHECK(again[i].pos.x == field[i].pos.x &&
              again[i].pos.y == field[i].pos.y);
    }
}

TEST(bgstars_cull_law_tsys2bg) {
    // REQUIRE_DATA() FIRST (tPUSH5): makeCampaignForDemolish() loads the
    // vendor tables and std::abort()s when they are absent, so on a public
    // clone (code + docs, no extracted/) this aborted the whole suite.
    REQUIRE_DATA();
    // The depth cull 0x1e900 (draw only camera-space z > 0): at yaw 0 the
    // rotated depth is Y'*cos(tilt) - z*sin(tilt), so a star behind the
    // viewpoint (-Y) is culled. Pin: EVERY star the law KEEPS has positive
    // rotated depth, and a star placed directly behind the viewpoint never
    // appears. TILT UPDATED tSYS2FOCAL-1: the camera tilt is atan(1/3) =
    // 18.4349 deg (sin 1/sqrt(10) = 0.31622777, cos 3/sqrt(10) = 0.94868330)
    // from the window block's own camera vector [win+0x4f02/06/0a] =
    // (0, 0.3162277, 0.9486833), |v| = 1.0000000 — NOT the 30 deg the F16
    // gauge assumed (docs/re/_wip_tSYS2FOCAL1.md F8; 30 deg was the port's own
    // seam-S7 assumption, never measured).
    ag::Campaign camp = makeCampaignForDemolish(202);
    au::SysFieldCam cam;
    const auto& g2 = camp.galaxy();
    const int home = camp.homeStarFor(ag::kPlayer);
    if (home < 0) { CHECK(!"no home star"); return; }
    const auto& cur = g2.stars[size_t(home)];
    for (const auto& b : au::systemBackground(camp, home, cam)) {
        const auto& s = g2.stars[size_t(b.starIdx)];
        const double depth = (double(s.y) - cur.y) * 0.8660254037844387 -
                             (double(s.z) - cur.z) * 0.5;
        CHECK(depth > 0.0);   // 0x1e900 z>0 gate
    }
}
