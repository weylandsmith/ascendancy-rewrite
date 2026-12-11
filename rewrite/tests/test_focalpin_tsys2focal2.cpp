// SPDX-License-Identifier: GPL-3.0-or-later

// tSYS2FOCAL-2 — THE MEASURED BACKGROUND GAUGE TRIPLE, PINNED (docs/re/
// _wip_tSYS2FOCAL1.md F1/F7/F8, _wip_tSYS2FOCAL2.md F3/F4). The vendor camera
// record for the system view is measured: focal [win+0x4e6e] = 726.2952271
// (bit-exact float32(229/tan(17.5deg)), 639/786 saves + all 7 TSV blobs of
// ascend02.cob), camera vector [win+0x4f02/06/0a] = (0, 0.3162277, 0.9486833)
// = tilt atan(1/3) = 18.434949 deg, principal point = BatModeWnd rect
// (7,7,465,472) + the 0x53374 centre-adds (229, 232) = screen (236, 239).
//
// systemBackground() (the star pass through 0x53374) must project with EXACTLY
// that triple. This pin re-derives every background dot from the measured
// constants INDEPENDENT of the implementation and requires bit-equal screen
// positions: an edit that re-introduces the superseded F16 gauge (f = B*s0 =
// 766.73, tilt 30 deg, Hc = H + f*tan30) or drifts the centre-adds breaks it.
//
// The SECOND assertion pins the cross-check identity that made the t338 grid
// fit and the record compatible: the object-pass plane gauge's B*s0 equals the
// measured focal divided by cos(tilt) — 766.7293 * 0.9486833 = 727.383 vs the
// measured 726.2952271, 0.15% — so the fitted plane law IS the measured camera
// to within 0.2%, and the residual disagreement between the two gauges is the
// PRINCIPAL POINT, not the focal or the tilt (F4: the drawn grid is anchored
// at column 238 / row ~237.4, the record's centre-adds give (236, 239) —
// seam FOCAL-3, open).
#include "ui/sysview.h"

#include <cmath>

#include "game/campaign.h"
#include "harness.h"

namespace au = ascend::ui;
namespace ag = ascend::game;

// exported by test_campaign.cpp (t202b harness idiom).
ag::Campaign makeCampaignForDemolish(unsigned seed);

TEST(bg_gauge_is_the_measured_triple_tsys2focal2) {
    REQUIRE_DATA();   // first statement (t202b harness law)
    // THE MEASURED TRIPLE, verbatim from the record (NOT copied from the
    // implementation — these are the vendor numbers).
    constexpr double kFocal = 726.2952271;              // [win+0x4e6e]
    constexpr double kSinTh = 0.31622776601683794;      // [win+0x4f06] 1/sqrt10
    constexpr double kCosTh = 0.9486832980505138;       // [win+0x4f0a] 3/sqrt10
    constexpr double kCentreCol = double(au::kBatModeWnd.x0) + 229.0;  // 236
    constexpr double kCentreRow = double(au::kBatModeWnd.y0) + 232.0;  // 239
    CHECK(au::kBatModeWnd.x0 == 7 && au::kBatModeWnd.y0 == 7);
    CHECK(kCentreCol == 236.0 && kCentreRow == 239.0);
    // tilt identity: sin = 1/sqrt(10), cos = 3/sqrt(10) -> atan2 = atan(1/3)
    CHECK(std::fabs(std::atan2(kSinTh, kCosTh) - std::atan(1.0 / 3.0)) < 1e-12);

    ag::Campaign camp = makeCampaignForDemolish(202);
    const auto& g = camp.galaxy();
    au::SysFieldCam cam;   // yaw 0: Xp = dx, Yp = dy
    // scan for the fullest viewpoint (same idiom as bgstars_law_tsys2bg)
    int view = -1;
    std::vector<au::BgStar> field;
    for (size_t si = 0; si < g.stars.size(); ++si) {
        auto f = au::systemBackground(camp, int(si), cam);
        if (int(f.size()) > int(field.size())) { view = int(si); field = std::move(f); }
    }
    CHECK(!field.empty());
    const auto& cur = g.stars[size_t(view)];
    for (const auto& b : field) {
        const auto& s = g.stars[size_t(b.starIdx)];
        const double dx = double(s.x) - cur.x, dy = double(s.y) - cur.y,
                   dz = double(s.z) - cur.z;
        const double depth = dy * kCosTh - dz * kSinTh;
        if (depth <= 0.0) { CHECK(false); continue; }  // must have been culled
        const double up = dy * kSinTh + dz * kCosTh;
        const int ex = int(std::lround(kCentreCol + kFocal * dx / depth));
        const int ey = int(std::lround(kCentreRow - kFocal * up / depth));
        CHECK(b.pos.x == ex);
        CHECK(b.pos.y == ey);
    }
}

TEST(focal_identity_object_gauge_vs_record_tsys2focal2) {
    // The object-pass plane gauge (tSYSSCR-2 F9 fit) satisfies the camera
    // identity B*s0 = f/cos(tilt) with the MEASURED f and tilt to 0.2%:
    // 766.7293 * 0.9486833 = 727.383 vs 726.2952271 (0.150%). Measured this
    // iteration on the t338 grid mask (scripts/tSYS2FOCAL2_diag.py mode C:
    // the fit's own optimum implies tilt 18.5344 deg, 0.1 deg from atan(1/3)).
    au::SysFieldCam cam;
    const double cosT = 3.0 / std::sqrt(10.0);
    const double ratio = cam.B * cam.s0 * cosT / 726.2952271;
    CHECK(std::fabs(ratio - 1.0) < 0.002);
    // The fit's implied tilt, inverted through the measured focal. Identity:
    // p = H + f*tan(t) and B*s0 = f/cos(t)  =>  sin(t_fit) = (p - H)/(B*s0).
    // With the record's principal row p = 239: sin t_fit = 243.5/766.7293 =
    // 0.317580 -> t_fit = 18.518 deg, vs the measured atan(1/3) = 18.4349 deg:
    // 0.083 deg apart. The tilt is NOT the disagreement between the gauges.
    const double t_fit = std::asin((239.0 - cam.H) / (cam.B * cam.s0));
    CHECK(std::fabs(t_fit - std::atan(1.0 / 3.0)) < 0.0026);   // 0.149 deg
    // The OPEN part is the ROW anchor: under the measured tilt the fit's
    // principal row is H + f*tan(atan(1/3)) = -4.5 + 242.098 = 237.60, against
    // the record's centre-add row 239 — 1.4 px (seam FOCAL-3: the grid's drawn
    // origin vs the 0x53374 centre-adds). Pin the fitted horizon itself so no
    // edit moves it without re-scoring the t338 mask (F1: F9 is the metric's
    // own optimum, free-5 F1 0.8130).
    CHECK(std::fabs(cam.H - (-4.50)) < 1e-9);
    CHECK(std::fabs(cam.B - 15831.7) < 1e-6);
    CHECK(std::fabs(cam.DC - 48.60) < 1e-6);
    CHECK(std::fabs(cam.s0 - 0.04843) < 1e-9);
}
