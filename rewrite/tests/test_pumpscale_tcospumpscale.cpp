// tCOSPUMPSCALE-1 — ONE GLOBAL pump scale shared by the three windows
// (2026-12-18). Law docs/re/_wip_tCOSPUMPSCALE.md F1-F3:
//  * f32 ds:0x9f108 has EXACTLY 26 sites in obj0 code [0x14bb0,0x82bb0)
//    (scripts/tCOSPUMPSCALE_census.py): 6 key arms + 1 init + 6 delta readers
//    + the arms' own re-reads. Writers: init 0x3580f (1.0), and the '-'/'='
//    arms of THREE windows — reswin 0x479e1/0x47a1c, COSMOSWnd
//    0x275b0/0x275e4, BatModeWnd (system view) 0x1af85/0x1afb5 — all with the
//    IDENTICAL measured constants (scripts/tCOSPUMPSCALE_f4.py, 40/40 saves):
//    HI 10.0 / MULT_UP 1.25 / LO 0.1 / MULT_DOWN 0.8, guards BEFORE multiply,
//    default 1.0 EXACT.
//  * Readers: reswin pump 0x47cac/0x47cf4, system-view rotate 0x1ca0b +
//    zoom-factor 0x1ceae, cosmos orient 0x283f8 (the +-2 deg angle arg, both
//    axes), and — since tCOSFOV-1 ported the FOV leg — the cosmos FOV writer
//    0x28477 (the +-1 FOV step scaled inside 0x28428; docs/re/_wip_tCOSFOV1).
//  * No game-speed writer exists: the tSYS2ROTATE "game-speed scalar" label
//    is REFUTED by the census (writers are the six arms + init only).
#include "harness.h"
#include "ui/pumpscale.h"
#include "ui/researchview.h"
#include "ui/cam3d.h"
#include "ui/sysview.h"

#include <fstream>
#include <sstream>
#include <string>

namespace au = ascend::ui;

TEST(pump_scale_shared_global_tcospumpscale) {
    // ONE variable: step it via the shared step law and BOTH pumps see it.
    au::PumpScaleScope scope(au::kPumpScaleInit);
    CHECK(au::pumpScale() == 1.0);  // measured default 40/40 saves
    CHECK(au::kPumpScaleHi == 10.0);
    CHECK(au::kPumpScaleLo == 0.1);
    CHECK(au::kPumpMultUp == 1.25);
    CHECK(au::kPumpMultDown == 0.8);
    // Step once coarser: 1.0 -> 1.25 (0x47a1c/0x275e4/0x1afb5 identical law).
    au::pumpScale() = au::pumpScaleStep(au::pumpScale(), true);
    CHECK(au::pumpScale() == 1.25);
    // The research pump reads the SAME variable (0x47cac/0x47cf4 fmul).
    au::ResCam c;
    c.pressMove(false);
    c.tick();
    CHECK(c.posY == -1.25);  // 1.0 * 1.25
    // The cosmos pump reads the SAME variable (0x283f8 scales the +-2 deg
    // angle): at scale 1.25 one spin tick is 2.5 deg, not 2.0.
    au::Camera3d cam;
    cam.pressSpin(1);
    const double y0 = cam.yawLog();
    cam.tick();
    const double d125 = cam.yawLog() - y0;
    au::pumpScale() = 1.0;
    au::Camera3d cam1;
    cam1.pressSpin(1);
    const double z0 = cam1.yawLog();
    cam1.tick();
    const double d10 = cam1.yawLog() - z0;
    CHECK(d125 > d10 * 1.24 && d125 < d10 * 1.26);  // ratio 1.25
    // The system-view zoom factor consumes it too (0x1ceae fmul inside
    // fn 0x1ce68: factor = 1 + edx*0.01*scale).
    CHECK(au::sysHoldZoomFactor(au::kSysHoldZoomActive, 2.0) == 0.8);
    CHECK(au::sysHoldZoomFactor(au::kSysHoldZoomActive | au::kSysHoldZoomIn,
                                2.0) == 1.2);
}

TEST(pump_scale_guards_before_multiply_tcospumpscale) {
    // Verbatim arm shape (all three windows): fld v; fcomp LO; jbe skip;
    // v*=0.8 — AT the bound the press is a NO-OP, not a clamp-to-bound.
    CHECK(au::pumpScaleStep(0.1, false) == 0.1);
    CHECK(au::pumpScaleStep(10.0, true) == 10.0);
    CHECK(au::pumpScaleStep(0.05, false) == 0.05);
    CHECK(au::pumpScaleStep(20.0, true) == 20.0);
    // Reachable extremes from 1.0 (guard-before-multiply lets the last press
    // cross the bound): 0.8^11 ~= 0.08589934592000005, 1.25^11 =
    // 11.641532182693481 (repeated double multiply; tRESWINKEY's pin band).
    double v = 1.0;
    for (int i = 0; i < 40; ++i) v = au::pumpScaleStep(v, false);
    CHECK(v > 0.0858 && v < 0.0860);
    v = 1.0;
    for (int i = 0; i < 40; ++i) v = au::pumpScaleStep(v, true);
    CHECK(v > 11.64 && v < 11.65);
}

TEST(pump_scale_wiring_tcospumpscale) {
    // Source law (comments stripped, statement anchors only):
    //  (a) the ui.cpp key arm steps the GLOBAL on MINUS/EQUALS for the map
    //      AND system-view screens (vendor arms 0x1af85/0x1afb5 BatModeWnd,
    //      0x275b0/0x275e4 COSMOSWnd);
    //  (b) the reswin arm steps the SAME global (0x479e1/0x47a1c);
    //  (c) the system-view pump passes the global as the zoom-factor speed
    //      (0x1ceae) and multiplies the spin delta by it (0x1ca0b);
    //  (d) Camera3d::tick multiplies the spin/tilt deltas by it (0x283f8).
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/rewrite/src/ui/ui.cpp");
    std::stringstream ss;
    ss << f.rdbuf();
    std::string src;
    for (std::string line; std::getline(ss, line);) {
        const size_t c = line.find("//");
        src += c == std::string::npos ? line : line.substr(0, c);
        src += "\n";
    }
    CHECK(src.find("screen == kScreenMap || screen == kScreenSystemView") !=
          std::string::npos);
    CHECK(src.find("pumpScale() = pumpScaleStep(pumpScale(), coarser)") !=
          std::string::npos);
    // Exactly ONE stepping site shape in ui.cpp (both arms share the call).
    size_t n = 0, at = 0;
    while ((at = src.find("pumpScaleStep(pumpScale(), coarser)", at)) !=
           std::string::npos) { ++n; ++at; }
    CHECK(n == 2);  // reswin arm + the map/system-view arm
    CHECK(src.find("sysHoldZoomFactor(sysHold, sysPumpScale)") !=
          std::string::npos);
    CHECK(src.find("sysPumpScale *") != std::string::npos);
    std::ifstream g(std::string(ASCENDANCY_SOURCE_DIR) + "/rewrite/src/ui/cam3d.cpp");
    std::stringstream gs;
    gs << g.rdbuf();
    std::string csrc;
    for (std::string line; std::getline(gs, line);) {
        const size_t c = line.find("//");
        csrc += c == std::string::npos ? line : line.substr(0, c);
        csrc += "\n";
    }
    CHECK(csrc.find("const double scale = pumpScale();") != std::string::npos);
    CHECK(csrc.find("latchSpin * kRotStepDeg * scale") != std::string::npos);
    CHECK(csrc.find("latchTilt * kRotStepDeg * scale") != std::string::npos);
    // tCOSFOV-1: the cosmos zoom leg NOW carries the scale — the port models
    // the vendor's additive FOV leg 0x28428 verbatim, where 0x28477 scales
    // the +-1 step (docs/re/_wip_tCOSFOV1.md F3). The step inside
    // Camera3d::zoom must multiply pumpScale().
    CHECK(csrc.find("zoom(latchZoom)") != std::string::npos);
    CHECK(csrc.find("kFovStep * pumpScale()") != std::string::npos);
}
