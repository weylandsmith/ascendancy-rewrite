// SPDX-License-Identifier: GPL-3.0-or-later

// tSYSSCR-2 — the MEASURED state-16 field camera (docs/re/_wip_tSYSSCR2.md
// F5/F8/F9). The vendor system-display field is a SQUARE GRID of unit cells
// on a plane drawn through a tilted pinhole: constant-depth rows land at
// y = H + B/(DC + Y) (the 27 measured rows 253..440 of the t338 capture fit
// EXACT), constant-X spines are straight with spacing s0*(y-H) (horizon
// row H off-screen above the window), and the disc silhouette is the circle
// |plane r| <= R projected. THE FIT (scripts/tSYSSCR2_fidelity.py):
// H=-4.50 B=15831.7 DC=48.60 R=13.98 s0=0.04843 — grid-pixel F1 0.812 vs
// the capture; the port render scores FIELD 95.1% exact vs the t338 capture
// (baseline 88.1%, scripts/tSYSSCR2_score.py). Pinned here so the law and
// the sun/bodies riding it cannot regress.
#include "harness.h"
#include "ui/sysview.h"

#include <cmath>

namespace au = ascend::ui;

TEST(sysfield_ladder_tSYSSCR2) {
    // The 27 measured constant-depth rows (t338 capture, column-verified
    // flat +-1 px over 240 px — docs/re/_wip_tSYSSCR2.md F5) reproduced
    // EXACT by the law at the rest camera.
    static const int kRows[27] = {253, 257, 261, 266, 270, 275, 280, 285,
                                  291, 296, 302, 308, 315, 321, 328, 335,
                                  343, 350, 359, 367, 376, 385, 395, 406,
                                  417, 428, 440};
    au::SysFieldCam fc;
    for (int j = -13; j <= 13; ++j) {
        const int y = static_cast<int>(
            std::lround(au::fieldRowY(fc, static_cast<double>(j))));
        // j = -13 is the NEAR edge (bottom row 440); rows run bottom-up in j.
        CHECK(y == kRows[13 - j]);
    }
    // Depth round-trip.
    for (int j = -13; j <= 13; ++j) {
        const double y = au::fieldRowY(fc, static_cast<double>(j));
        CHECK(std::fabs(au::fieldDepthY(fc, y) - j) < 0.01);
    }
}

TEST(sysfield_fan_chord_tSYSSCR2) {
    au::SysFieldCam fc;
    // Spine spacing along a row = s0*(y-H) (F5 six-row fit +-0.8 px):
    // measured y300 14.70, y346 17.11, y435 21.25 px.
    CHECK(std::fabs(fc.s0 * (300.0 - fc.H) - 14.70) < 1.0);
    CHECK(std::fabs(fc.s0 * (346.0 - fc.H) - 17.11) < 1.0);
    CHECK(std::fabs(fc.s0 * (435.0 - fc.H) - 21.25) < 1.0);
    // Disc chord half-widths (F1): y268 132, y346 221, y425 146 (+-12 px).
    CHECK(std::fabs(au::fieldChord(fc, 268.0) - 132.0) < 12.0);
    CHECK(std::fabs(au::fieldChord(fc, 346.0) - 221.0) < 12.0);
    CHECK(std::fabs(au::fieldChord(fc, 425.0) - 146.0) < 12.0);
    // The disc band: rows above the far rim / below the near rim are empty.
    CHECK(au::fieldChord(fc, 200.0) == 0.0);
    CHECK(au::fieldChord(fc, 470.0) == 0.0);
    CHECK(au::fieldChord(fc, 346.0) > 0.0);
}

TEST(sysfield_sun_and_dots_tSYSSCR2) {
    au::SysFieldCam fc;
    // SUN (F8): floats above the disc CENTRE — the t338 stalk bottom
    // (236,322) projects to plane (0,0) and the white core centroid is
    // (234.0, 237.4). kSunLiftCells reproduces the core ROW.
    const au::Pt sun = au::fieldProject(fc, 0.0, 0.0, au::kSunLiftCells);
    CHECK(std::abs(sun.x - 238) <= 1);
    CHECK(std::abs(sun.y - 237) <= 2);
    // The plane centre itself projects to row ~322 (the sun stalk foot).
    const au::Pt c0 = au::fieldProject(fc, 0.0, 0.0, 0.0);
    CHECK(std::abs(c0.x - 238) <= 1);
    CHECK(std::abs(c0.y - 322) <= 2);
}

TEST(sysfield_orbit_dots_tSYSSCR2) {
    au::SysFieldCam fc;
    // PORT layout law (sysview.h): planet i rides r = 3 + 2*i cells at the
    // golden angle; planet 0 (the colonised world, t406) sits at r=3, angle
    // 0 -> screen (287,284) at the rest camera (the tSYSSCR1 witness click
    // point), sphere lift kBodyLiftCells above its plane foot.
    const double r0 = 3.0;
    const au::Pt base = au::fieldProject(fc, r0, 0.0, 0.0);
    const au::Pt pos = au::fieldProject(fc, r0, 0.0, au::kBodyLiftCells);
    CHECK(std::abs(pos.x - 287) <= 1);
    CHECK(std::abs(pos.y - 284) <= 1);
    CHECK(base.y > pos.y);  // stalk hangs down to the plane
    CHECK(inRect(au::kBatModeWnd, pos) && inRect(au::kBatModeWnd, base));
    // Zoom about the PRINCIPAL POINT (cx,H): zs=1.25 scales (y-H) exactly.
    au::SysFieldCam z = fc;
    z.zs = 1.25;
    const au::Pt a = au::fieldProject(fc, 2.0, 3.0, 0.0);
    const au::Pt b = au::fieldProject(z, 2.0, 3.0, 0.0);
    CHECK(std::abs(double(b.y - z.H) / (a.y - fc.H) - 1.25) < 0.02);
    // x is integer-rounded, so allow the rounding band on the x ratio.
    CHECK(std::abs(double(b.x - z.cx) - 1.25 * (a.x - fc.cx)) <= 1.0);
}
