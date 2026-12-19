// SPDX-License-Identifier: GPL-3.0-or-later

// tCOSFOV-1 — the cosmos zoom leg is the vendor's ADDITIVE FOV ACCUMULATOR
// (2026-12-18). Law docs/re/_wip_tCOSFOV1.md:
//  * F1 (0x203b8/0x203e4 VERBATIM): focal = halfWidth / tan(fov_deg *
//    deg2rad(f32 ds:0x5900 = 0.01745329238474369) * 0.5(f32 ds:0x833a4));
//    fov is in DEGREES; halfWidth is the window half-width WORD ([win+0x576],
//    COSMOSWnd windows.txt X0 7 / X1 465 -> 229). COSMOSWnd default fov 35.0
//    (0x420c0000 stored at window init 0x2716c) -> focal 726.2952271, the
//    same constant the system view ships (_wip_tSYS2FOCAL4).
//  * F3 (0x28428 VERBATIM): per pump pass the DIRECTIONAL guard runs FIRST
//    (refuse iff fov < 20.0 (ds:0xfb0) && dir<0, or fov > 60.0 (ds:0xfb4) &&
//    dir>0); a refusing pass CLEARS the zoom latch bit (0x2845f); an accepted
//    pass does fov += edx * pumpScale (0x28477 fmul [0x9f108]) with NO clamp
//    — the boundary value itself still steps, so scale > 1 OVERSHOOTS to
//    20-scale / 60+scale and the latch only stops on the NEXT pass.
//  * F7 sign mapping: ZOOMIN (msg 54) -> vendor edx = -1 -> fov SHRINKS.
//  * F2: the old "[1,100000] focal clamp" note was a near/far-plane misread;
//    there is NO focal clamp anywhere in the vendor zoom path.
#include "harness.h"
#include "ui/cam3d.h"
#include "ui/pumpscale.h"

#include <cmath>

namespace au = ascend::ui;

TEST(cosfov1_focal_is_derived_from_fov_tcosfov1) {
    // 0x203e4 verbatim: focal = hw/tan(fov*deg2rad*0.5), hw = (465-7)/2 = 229.
    au::Camera3d cam;
    CHECK(cam.fovDeg == 35.0);  // 0x420c0000 at 0x2716c
    // f32 chain value: 229/tan(17.5deg) = 726.2952271 (float32).
    CHECK(std::fabs(cam.focal() - 726.2952271) < 1e-3);
    // The FOV endpoints of the guard band (ds:0xfb0/0xfb4 measured 20.0/60.0):
    cam.fovDeg = 60.0;
    CHECK(std::fabs(cam.focal() - 229.0 / std::tan(30.0 * M_PI / 180.0)) < 1e-6);
    cam.fovDeg = 20.0;
    CHECK(std::fabs(cam.focal() - 229.0 / std::tan(10.0 * M_PI / 180.0)) < 1e-6);
    // MONOTONIC: fov shrinks -> focal grows (zoom IN magnifies).
    au::Camera3d a, b;
    a.fovDeg = 34.0; b.fovDeg = 35.0;
    CHECK(a.focal() > b.focal());
}

TEST(cosfov1_zoom_leg_is_additive_fov_with_guard_release_tcosfov1) {
    au::PumpScaleScope scope(1.0);
    au::Camera3d cam;
    // ZOOMIN (port dir +1 == vendor edx -1, F7) steps fov DOWN by
    // kFovStep * pumpScale (0x28477 scales the +-1 int).
    cam.pressZoom(+1);
    cam.tick();
    CHECK(cam.fovDeg == 34.0 && cam.latchZoom == +1);
    cam.pressZoom(-1);  // flip to ZOOMOUT (vendor sets bit5 -> edx +1)
    cam.tick();
    CHECK(cam.fovDeg == 35.0 && cam.latchZoom == -1);
    // LOWER GUARD (0x28432/0x28441/0x28443): refuse iff fov < 20 && zooming
    // in. At fov == 20.0 EXACTLY the step still RUNS (jae taken); the NEXT
    // pass refuses and RELEASES the latch (0x2845f clears bit 4).
    cam.fovDeg = 21.0;
    cam.pressZoom(+1);
    cam.tick();  // 21 -> 20 (guard passes at 21)
    CHECK(cam.fovDeg == 20.0 && cam.latchZoom == +1);
    cam.tick();  // guard at 20.0: `fov < 20` false -> step RUNS -> 19
    CHECK(cam.fovDeg == 19.0 && cam.latchZoom == +1);
    cam.tick();  // now fov 19 < 20 && zooming in -> REFUSE + release latch
    CHECK(cam.fovDeg == 19.0 && cam.latchZoom == 0 && !cam.moving());
    // An opposite step from OUTSIDE the band still runs (0x28458 cmp/jle:
    // above 60 a non-positive step steps; symmetric below 20):
    cam.pressZoom(-1);
    cam.tick();
    CHECK(cam.fovDeg == 20.0 && cam.latchZoom == -1);
    cam.pressZoom(-1);  // same-dir press STOPS (dial latch law)
    CHECK(cam.latchZoom == 0);
    // UPPER GUARD (0x28447/0x28456/0x28458): at fov == 60.0 exactly a
    // ZOOMOUT step still runs (jbe taken at ==), landing at 61; the next
    // ZOOMOUT pass refuses + releases; a ZOOMIN from 61 unwinds.
    cam.fovDeg = 59.0;
    cam.pressZoom(-1);
    cam.tick();  // 59 -> 60
    CHECK(cam.fovDeg == 60.0 && cam.latchZoom == -1);
    cam.tick();  // guard at 60.0: `fov > 60` false -> step RUNS -> 61
    CHECK(cam.fovDeg == 61.0 && cam.latchZoom == -1);
    cam.tick();  // 61 > 60 && zooming out -> REFUSE + release
    CHECK(cam.fovDeg == 61.0 && cam.latchZoom == 0);
    cam.pressZoom(+1);
    cam.tick();  // unwinding direction always steps
    CHECK(cam.fovDeg == 60.0 && cam.latchZoom == +1);
    cam.pressZoom(+1);  // same-dir press STOPS (dial latch law, msg 54 leg)
    CHECK(cam.latchZoom == 0 && !cam.moving());
}

TEST(cosfov1_pump_scale_couples_and_overshoots_tcosfov1) {
    // 0x28477 fmul [0x9f108]: the step is int(edx) * scale, and the guard is
    // BEFORE the step, so scale 2.0 OVERSHOOTS the bound by one step and the
    // latch stops only on the next pass (F3 — never clamped).
    au::PumpScaleScope scope(2.0);
    au::Camera3d cam;
    cam.pressZoom(+1);
    for (int i = 0; i < 8; ++i) cam.tick();  // 35 -> 33 ... -> 19
    CHECK(cam.fovDeg == 19.0);               // 35 - 8*2
    cam.tick();                              // 19 < 20 -> refuse + release
    CHECK(cam.fovDeg == 19.0 && cam.latchZoom == 0);
    // The overshoot value 19.0 (< the 20.0 bound) is RETAINED — no clamp.
    // And scale 0.1 (the pump-scale LO extreme, tCOSPUMPSCALE F3) steps by
    // 0.1 per pass: guard is on the accumulator, never on the step size.
    au::pumpScale() = 0.1;
    au::Camera3d c2;
    c2.fovDeg = 20.05;
    c2.pressZoom(+1);
    c2.tick();  // 20.05 >= 20 -> step 0.1 -> 19.95
    CHECK(std::fabs(c2.fovDeg - 19.95) < 1e-9 && c2.latchZoom == +1);
    c2.tick();  // 19.95 < 20 -> refuse + release
    CHECK(std::fabs(c2.fovDeg - 19.95) < 1e-9 && c2.latchZoom == 0);
}

TEST(cosfov1_reset_returns_fov_accumulator_tcosfov1) {
    // CENTERHOLO (msg 56 -> 0x26a9c) stores 35.0 into [wnd+0x57a] at 0x26a9f;
    // the four window init/resize paths (0x26da2/0x26e87/0x270d3/0x2716c)
    // store the same 35.0 before re-initialising the camera (F5). The port's
    // reset() is the single analogue: fov back to 35, latches clear.
    au::Camera3d cam;
    cam.fovDeg = 61.0;
    cam.pressZoom(-1);
    cam.reset();
    CHECK(cam.fovDeg == 35.0 && cam.latchZoom == 0 && !cam.moving());
    CHECK(std::fabs(cam.focal() - 726.2952271) < 1e-3);
}

TEST(cosfov1_no_focal_clamp_exists_tcosfov1) {
    // F2: the "[1.0, 100000.0] clamp" in the old t416 note was the near/far
    // plane pair (0x2848f/0x28494 push 1e5/1.0 as 0x203b8 args 2/3). The
    // port must have NO focal clamp: pump to the extreme FOV end and confirm
    // the focal keeps the pure 1/tan law (focal(61) > focal(60), no snap).
    au::PumpScaleScope scope(1.0);
    au::Camera3d cam;
    cam.fovDeg = 61.0;  // reachable: the guard allows stepping TO 61 (F3)
    const double f61 = cam.focal();
    cam.fovDeg = 60.0;
    const double f60 = cam.focal();
    CHECK(f61 < f60);  // pure monotone law, no clamp plateau
    CHECK(std::fabs(f61 - 229.0 / std::tan(30.5 * M_PI / 180.0)) < 1e-6);
}
