// SPDX-License-Identifier: GPL-3.0-or-later

// t631-SYSZOOM — the system-view zoom LAW (docs/re/_wip_tSYSZOOM.md F1..F7).
// The vendor's zoom is an ADDITIVE DEPTH term, not a screen-space scale:
// czm = sin*Yw + cos*Zw + zoom with the plane height itself y = 0.125*zoom
// (0x1c780/0x1e068 ds:0x83206), so zoom CANCELS in cym/czm for anything whose
// world height scales with the zoom. Consequences, all derived from the
// BatModeWnd record constants (f 726.2952271 [win+0x4e6e], sin/cos
// 1/sqrt10 / 3/sqrt10 [win+0x4f06/0x4f0a], t 0.0000665 [win+0x4e8e],
// principal point (236,239)) and pinned here:
//   * the PLANE CENTRE ROW 321.86 and the SUN ROW 239.0 are ZOOM-INVARIANT
//     across the whole clamped band (user note System-2: "zoom-in focal
//     point = THE SUN" — derived, not tuned);
//   * the world SPREADS about the sun as zoom increases, and the grid ring
//     (R = 2*zoom*tan(17.5 deg), 0x1cda0 with R/zoom = 0.630598 measured
//     20/20 saves — scripts/tSYSZOOM_zoomwords.py) is a FIXED-ANGLE ring:
//     rim rows 249.24/453.13 at every zoom, matching the t338 blue extents
//     249..253 / 452..453;
//   * the sun's stalk to the plane stays INSIDE BatModeWnd at every clamped
//     zoom — the defect the clamp alone could not fix (_wip_tSYSARTFLICKER
//     F6: the retired fit gauge put the sun at row 2142 at zs 6.59).
// The retired law (y = H + zs*B/(DC+Y), H = -4.50) is what made deep zoom
// empty the field; these pins fail if it comes back.
#include "harness.h"
#include "ui/sysview.h"

#include <cmath>

namespace au = ascend::ui;

TEST(syszoom_plane_row_is_zoom_invariant_t631syszoom) {
    // Plane-centre row 321.86 and grid-line j=0 row 321 (the t338 ladder's
    // middle row) are ZOOM-INVARIANT (zoom cancels: cym = cos*0.125*zoom + t,
    // czm = (sin*0.125 + 1)*zoom). The retired gauge ran the plane row to
    // 3158 at zs 9.709 — the System-1 empty-field defect.
    for (const double zs : {au::kSysZoomZsMin, 1.0, 1.25, 2.0, 4.0, 6.59,
                            au::kSysZoomZsMax}) {
        au::SysFieldCam fc;
        fc.zs = zs;
        // The INVARIANT is the plane centre (Zw = 0): cym/czm = cos*0.125*
        // zoom/(1 + sin*0.125*zoom/zoom)... zoom cancels exactly. A GRID LINE
        // at fixed world offset (lattice anchor +16) is NOT invariant — it
        // drifts 321.2 -> 316.5 across the clamped band because its world
        // position is fixed while the camera distance changes (vendor
        // behaviour: the ring radius R = zoom*tan17.5 shrinks in world units,
        // N = round(R/32)+2 lines, so lines near the axis track the axis row).
        const au::Pt centre = au::fieldProject(fc, 0.0, 0.0, 0.0);
        CHECK(std::abs(centre.y - 322) <= 1);
        const au::Pt sun =
            au::fieldProject(fc, 0.0, 0.0, au::sysSunHeightCells(zs));
        CHECK(sun.x == 236);                       // the measured stalk column
        CHECK(std::abs(sun.y - 239) <= 1);         // principal row, every zoom
        // THE SYSTEM-1 FIX: the sun stays inside BatModeWnd across the whole
        // clamped band (the retired law put it at row 2142 at zs 6.59).
        CHECK(sun.y >= au::kBatModeWnd.y0 && sun.y <= au::kBatModeWnd.y1);
        // ... and the plane foot too (plane centre 321.86, t338 stalk foot
        // 322), so the sun's 69-px pal144 stalk never leaves the window.
        const au::Pt foot = au::fieldProject(fc, 0.0, 0.0, 0.0);
        CHECK(std::abs(foot.y - 322) <= 1);
        CHECK(foot.y >= au::kBatModeWnd.y0 && foot.y <= au::kBatModeWnd.y1);
    }
}

TEST(syszoom_grid_ring_is_fixed_angle_t631syszoom) {
    // R = 2*zoom*tan(17.5 deg) (0x1cda0; measured R/zoom = 0.630598 in 20/20
    // saves) is a fixed ANGLE, so the ring's rim rows and waist half-width
    // are zoom-invariant; only the LINE COUNT changes (the lattice step is
    // world-fixed at 32/line). t338 measured rim rows 249..253 / 452..453.
    for (const double zs : {au::kSysZoomZsMin, 1.0, 2.0, au::kSysZoomZsMax}) {
        au::SysFieldCam fc;
        fc.zs = zs;
        CHECK(au::fieldChord(fc, 250.0) > 0.0);
        CHECK(au::fieldChord(fc, 249.0) == 0.0);
        CHECK(au::fieldChord(fc, 453.0) > 0.0);
        CHECK(au::fieldChord(fc, 454.0) == 0.0);
        CHECK(std::fabs(au::fieldChord(fc, 346.0) - 229.7) < 3.0);
    }
}

TEST(syszoom_world_spreads_about_the_sun_t631syszoom) {
    // Zoom-in magnifies by spreading the WORLD about the sun column and
    // running rows toward the vanishing row (239 - f*tan(atan(1/3)) = -3.10,
    // above the window top — the direction the retired gauge ran UNBOUNDED;
    // sysZoomClampZs now bounds the run inside the measured band).
    // The probe is a PLANE point 3 cells out from the disc centre (X=3, Y=3,
    // z = 0 = on the grid plane), a genuinely world-fixed point. It used to
    // ride kBodyLiftCells=2.5, which tQ11-BODYLIFT measured REFUTED for bodies
    // (docs/re/_wip_tQ11BODYLIFT.md W1: the vendor's own painted planet rows
    // match the camera-height projection to <=1 px and miss the 2.5-cell lift
    // by 41..49 px). Y MUST be nonzero here: a point at Y=0 sits at the
    // camera/plane row, which is zoom-INVARIANT (the F2 law the test above
    // pins), so it could never run toward the vanishing row.
    au::SysFieldCam rest;
    const au::Pt a = au::fieldProject(rest, 3.0, 3.0, 0.0);
    int prevDx = 0;
    for (const double zs : {1.25, 2.0, 4.0, au::kSysZoomZsMax}) {
        au::SysFieldCam fc;
        fc.zs = zs;
        const au::Pt b = au::fieldProject(fc, 3.0, 3.0, 0.0);
        const int dx = std::abs(b.x - 236);
        CHECK(dx > std::abs(a.x - 236));   // spreads outward
        CHECK(dx > prevDx);                // monotonically with zs
        CHECK(b.y < a.y);                  // toward the vanishing row
        prevDx = dx;
    }
    // The clamp's own bounds keep the SUN on screen at the extremes (the
    // System-1 witness): pinned in the first test; here pin the DEPTH term
    // stays positive so nothing divides past the camera.
    au::SysFieldCam fc;
    fc.zs = au::kSysZoomZsMax;
    const au::Pt deep = au::fieldProject(fc, 13.0, 13.0, 0.0);
    CHECK(deep.y < 100000);  // finite: czm stayed positive at the clamp limit
}

TEST(syszoom_sprite_scale_ceiling_t631syszoom) {
    // The sprite numerator is the window's OPENING zoom [win+0x4f1a]
    // (7300.080566, measured 20/20 saves — NOT the live 7051.628906, so the
    // unit scale 0.2490 vs the port's 0.25 is a 0.4% residue, seam ZOOM-2),
    // and the ceiling 131072/65536 = 2.0 (0x1c755) binds at zs >= 8.033
    // INSIDE the clamp band, so the clamp alone would not bound sprites.
    CHECK(au::sysFieldSpriteScale(1.0) == 0.25);
    CHECK(au::sysFieldSpriteScale(7.9) < 2.0);
    CHECK(au::sysFieldSpriteScale(8.0) == 2.0);   // 0.25*8 = exactly the cap
    CHECK(au::sysFieldSpriteScale(au::kSysZoomZsMax) == 2.0);
}
