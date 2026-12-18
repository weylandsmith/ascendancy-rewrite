// t631-SYSARTFLICKER (user note System-1: "It showed the planet art at the
// beginning of the game, but somewhere along the line it stopped drawing it.
// Then later, it started drawing it again."). docs/re/_wip_tSYSARTFLICKER.md.
//
// WHAT WAS REPRODUCED (F1, scripts/tSYSARTFLICKER_repro.sh): holding the
// system-view ZOOM-IN button drives the port's zoom scalar zs with NO bound,
// and because the port's field law scales every row's offset from H = -4.50
// (a row ABOVE the window top), the whole body pass (sun, stalks, planet
// sprites) projects below BatModeWnd y1 = 472 and the field clip rect discards
// it: pal144 stalk pixels 135 -> 0, sun core 100 -> 0, and Recenter restores
// both to exactly 135/100. The art was never lost; it was projected away.
//
// WHAT THIS PIN FIXES (F2): the vendor CLAMPS its zoom scalar on every pump
// (handler 0x1ce68 tail 0x1ced2..0x1cefc) and the port had NO clamp at all.
// The clamp pair is MEASURED, not fitted: BatModeWnd [win+0x4e6e] = 726.295227
// (lower) and [win+0x4f1a] = 7300.080566 (upper), live [win+0x4f16] =
// 7051.628906, IDENTICAL in 20/20 readable saves
// (scripts/tSYSARTFLICKER_zoomclamp.py). The port's zs is the magnification
// INVERSE, so the band maps inverted: zs in [record/upper, record/lower].
#include "harness.h"

#include "ui/sysview.h"

#include <cmath>
#include <fstream>
#include <limits>
#include <sstream>
#include <string>

namespace au = ascend::ui;

// P1: the measured clamp pair itself, as the port maps it. Written out as
// numbers (not just "the constant equals itself") so a silent edit of a bound
// fails here rather than at the pump.
TEST(syszoom_clamp_bounds_tsysartflicker) {
    CHECK(std::fabs(au::kSysZoomDistanceMin - 726.295227) < 1e-6);
    CHECK(std::fabs(au::kSysZoomDistanceMax - 7300.080566) < 1e-6);
    CHECK(std::fabs(au::kSysZoomDistanceRecord - 7051.628906) < 1e-6);
    // The saved camera sits INSIDE the vendor band and 96.6% of the way toward
    // the zoom-OUT bound: the original barely lets you zoom out past the view
    // it opens with (the user's System-2 ask), and 10.05x in.
    CHECK(au::kSysZoomDistanceMin < au::kSysZoomDistanceRecord);
    CHECK(au::kSysZoomDistanceRecord < au::kSysZoomDistanceMax);
    const double ratio =
        au::kSysZoomDistanceMax / au::kSysZoomDistanceMin;
    CHECK(std::fabs(ratio - 10.051120) < 1e-5);
    CHECK(std::fabs(au::kSysZoomDistanceRecord / au::kSysZoomDistanceMin -
                    9.7090393) < 1e-6);
    CHECK(std::fabs(au::kSysZoomDistanceRecord / au::kSysZoomDistanceMax -
                    0.9659659) < 1e-6);
    // zs bounds: LOWER bound = max zoom OUT, UPPER = max zoom IN.
    CHECK(std::fabs(au::kSysZoomZsMin - 0.9659659) < 1e-6);
    CHECK(std::fabs(au::kSysZoomZsMax - 9.7090393) < 1e-6);
    // The port's default camera (zs = 1.0, the record camera) must sit INSIDE
    // the band: clamping the default is a no-op, or the opening view would
    // shift and every tSYSSCR-2/FOCAL-4 pixel pin downstream would move.
    CHECK(au::kSysZoomZsMin < 1.0);
    CHECK(1.0 < au::kSysZoomZsMax);
    CHECK(au::sysZoomClampZs(1.0) == 1.0);
}

// P2: the clamp is a clamp, not a quantiser — inside the band it is the
// identity, outside it saturates, and it never returns a non-positive zs (the
// field law divides by it: fieldChord -> fieldDepthY, sysFieldSpriteScale).
TEST(syszoom_clamp_behaviour_tsysartflicker) {
    CHECK(au::sysZoomClampZs(au::kSysZoomZsMin) == au::kSysZoomZsMin);
    CHECK(au::sysZoomClampZs(au::kSysZoomZsMax) == au::kSysZoomZsMax);
    CHECK(au::sysZoomClampZs(2.5) == 2.5);
    CHECK(au::sysZoomClampZs(au::kSysZoomZsMax * 1e6) == au::kSysZoomZsMax);
    CHECK(au::sysZoomClampZs(au::kSysZoomZsMin * 1e-6) == au::kSysZoomZsMin);
    CHECK(au::sysZoomClampZs(0.0) == au::kSysZoomZsMin);
    CHECK(au::sysZoomClampZs(-3.0) == au::kSysZoomZsMin);
    CHECK(au::sysZoomClampZs(std::numeric_limits<double>::infinity()) ==
          au::kSysZoomZsMax);
    CHECK(au::sysZoomClampZs(au::kSysZoomZsMax) > 0.0);
}

// P3: THE REPRODUCED DEFECT, PINNED AS A LAW. The pump steps zs by
// 1/sysHoldZoomFactor (0.9 zoom-in / 1.1 zoom-out per pass, fn 0x1ce68). Iterate
// the pump WITH the clamp and the scalar can never leave the band, so the body
// pass can never be projected arbitrarily far off; iterate WITHOUT it and it
// runs away (that runaway is what the user saw). The counts are the measured
// repro: 18 zoom-in pump steps reached zs ~ 6.9 unclamped.
TEST(syszoom_pump_cannot_escape_the_band_tsysartflicker) {
    double zs = 1.0;
    for (int i = 0; i < 200; ++i)                       // 200 zoom-IN pumps
        zs = au::sysZoomClampZs(zs * 1.0 / au::sysHoldZoomFactor(
                                      au::kSysHoldZoomActive));
    CHECK(zs == au::kSysZoomZsMax);
    for (int i = 0; i < 400; ++i)                       // 400 zoom-OUT pumps
        zs = au::sysZoomClampZs(zs * 1.0 / au::sysHoldZoomFactor(
                                      au::kSysHoldZoomActive |
                                      au::kSysHoldZoomIn));
    CHECK(zs == au::kSysZoomZsMin);
    // Unclamped for contrast (the pre-fix behaviour). MEASURED, and it
    // falsifies one of this test's first-draft claims: 18 unclamped zoom-in
    // pumps reach zs = 0.9^-18 = 6.59, which is INSIDE the measured band
    // [0.966, 9.709] — so the clamp alone does NOT explain the art loss the
    // repro saw at zs ~8.4 (docs/re/_wip_tSYSARTFLICKER.md F5). What the clamp
    // does stop is the unbounded runaway: 60 unclamped pumps reach
    // 0.9^-60 = 580, sixty times past the vendor's ceiling.
    double free_zs = 1.0;
    for (int i = 0; i < 18; ++i)
        free_zs *= 1.0 / au::sysHoldZoomFactor(au::kSysHoldZoomActive);
    CHECK(free_zs > 6.0 && free_zs < au::kSysZoomZsMax);
    double runaway = 1.0;
    for (int i = 0; i < 60; ++i)
        runaway *= 1.0 / au::sysHoldZoomFactor(au::kSysHoldZoomActive);
    CHECK(runaway > au::kSysZoomZsMax * 10.0);
    // And the vendor's own 0.9/1.1 asymmetry is preserved (press+press drifts
    // by 0.99x — the tSYS2-ROTATE law, NOT a bug to fix): clamping must not
    // quietly symmetrise it, which is why the clamp is applied AFTER the step
    // rather than the step being replaced.
    double drift = 1.0;
    for (int i = 0; i < 100; ++i) {
        drift = au::sysZoomClampZs(drift * 1.0 /
                                   au::sysHoldZoomFactor(au::kSysHoldZoomActive));
        drift = au::sysZoomClampZs(
            drift * 1.0 /
            au::sysHoldZoomFactor(au::kSysHoldZoomActive | au::kSysHoldZoomIn));
    }
    CHECK(drift <= au::kSysZoomZsMax && drift >= au::kSysZoomZsMin);
}

// P4 (wiring, grep-style per the sysview_rowclick_wiring_tsys2a precedent): the
// pump applies the clamp, and the unclamped `zs *= 1/factor` form is GONE. The
// guards must be LIVE (no `false`/`!`/comment neutralisers).
TEST(syszoom_clamp_wiring_tsysartflicker) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/rewrite/src/ui/ui.cpp");
    std::stringstream ss;
    ss << f.rdbuf();
    const std::string src = ss.str();
    // tCOSPUMPSCALE-1: the pump now passes the ONE global pump scale
    // (ui/pumpscale.h, vendor ds:0x9f108) as the speed argument — the needle
    // widened accordingly; the clamp law under test is unchanged.
    const size_t pump = src.find("sysHoldZoomFactor(sysHold, sysPumpScale)");
    CHECK(pump != std::string::npos);
    if (pump == std::string::npos) return;
    // Strip comment text from the pump body before matching, so the citation
    // comments cannot satisfy the guard. Window 2000 -> 3400 (tCOSPUMPSCALE-1
    // citation blocks sit between the call and the clamp; the guard strips
    // comments so widening is safe).
    const std::string tail = src.substr(pump, 3400);
    const size_t end = tail.find("ui sysview pump yaw");
    std::string code;
    std::istringstream ls(tail.substr(0, end == std::string::npos ? 3400 : end));
    for (std::string line; std::getline(ls, line);) {
        const size_t c = line.find("//");
        code += c == std::string::npos ? line : line.substr(0, c);
    }
    CHECK(code.find("sysZoomClampZs") != std::string::npos);
    CHECK(code.find("systemCam.zs *= 1.0 / sysZoomF") == std::string::npos);
    // The clamp must wrap the STEP, not replace it (the 0.9/1.1 vendor factor
    // stays the step, per tSYS2-ROTATE).
    CHECK(code.find("sysZoomF") != std::string::npos);
    // Recenter must keep resetting to the record camera (zs = 1.0) and must NOT
    // be clamped away from it: SysFieldCam's default is inside the band (P1).
    CHECK(src.find("systemCam = SysFieldCam()") != std::string::npos);
    CHECK(au::SysFieldCam().zs == 1.0);
    CHECK(au::sysZoomClampZs(au::SysFieldCam().zs) == au::SysFieldCam().zs);
}
