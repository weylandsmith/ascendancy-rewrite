// SPDX-License-Identifier: GPL-3.0-or-later
// tSYS2-ROTATE (D43 item 5): the system-view rotate/zoom HOLD law, measured
// from the BatModeWnd message handlers (work/r331_disasm.txt, docs/re/
// _wip_tSYS2ROTATE.md):
//   press 50/51/54/55 handler 0x1b3ab -> state dword wnd+0x4f2f bit machine
//     (bit0 rot-active, bit1 rot-dir, bit2 zoom-active, bit3 zoom-dir):
//     same-direction press while active STOPS (clears active), opposite
//     FLIPS (clears dir / sets dir), idle press STARTS (sets active+dir);
//   pump msg 58 handler 0x1b513 applies ONE step per fire-loop pass ONLY
//     while the bits are set (spin +-2, zoom +-10 -> factor 1+-0.1, fn
//     0x1ca00/0x1ce68);
//   release msg 59 handler 0x1b578 CLEARS the axis pair unconditionally
//     (state &= ~mask), armed by the press tail 0x1b4e6 via the deferred
//     queue 0x5669c — HOLD, not latch (help.txt batspin: right button is the
//     continuous mode). The port's old cosmos dialLatch toggle is the WRONG
//     WINDOW's law (shared msg ids, different state machine).
#include "ui/sysview.h"

#include <fstream>
#include <sstream>
#include <string>

#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;

using au::kSysHoldRotActive;
using au::kSysHoldRotMask;
using au::kSysHoldRotRight;
using au::kSysHoldZoomActive;
using au::kSysHoldZoomIn;
using au::kSysHoldZoomMask;

// P1: the press transition table, verbatim 0x1b3c7..0x1b4e1. Every press
// starts from a state DIFFERENT from what its branch writes (mutation rule
// 5: no store-masking).
TEST(sysview_hold_press_table_tsys2rotate) {
    // msg 50 BATROTLEFT (0x1b3c7): act&R -> clear R (flip); act&!R -> STOP;
    // !act -> act & !R.
    CHECK(au::sysHoldPress(kSysHoldRotActive | kSysHoldRotRight, 50) ==
          kSysHoldRotActive);
    CHECK(au::sysHoldPress(kSysHoldRotActive, 50) == 0);
    CHECK(au::sysHoldPress(0, 50) == kSysHoldRotActive);
    // msg 51 BATROTRIGHT (0x1b417): act&R -> STOP (0x1b42c and dh,0xfe —
    // clears ACTIVE only, the dir bit persists; pump gates on active so no
    // motion); act&!R -> set R; !act -> act|R.
    CHECK(au::sysHoldPress(kSysHoldRotActive | kSysHoldRotRight, 51) ==
          kSysHoldRotRight);
    CHECK(au::sysHoldPress(kSysHoldRotActive, 51) ==
          (kSysHoldRotActive | kSysHoldRotRight));
    CHECK(au::sysHoldPress(0, 51) == (kSysHoldRotActive | kSysHoldRotRight));
    // msg 54 BATZOOMIN (0x1b464): mirror of 50 on bits 2/3.
    CHECK(au::sysHoldPress(kSysHoldZoomActive | kSysHoldZoomIn, 54) ==
          kSysHoldZoomActive);
    CHECK(au::sysHoldPress(kSysHoldZoomActive, 54) == 0);
    CHECK(au::sysHoldPress(0, 54) == kSysHoldZoomActive);
    // msg 55 BATZOOMOUT (0x1b4a7): mirror of 51 on bits 2/3 — act&dir STOP
    // (0x1b4bc and cl,0xfb clears ACTIVE only, dir bit persists).
    CHECK(au::sysHoldPress(kSysHoldZoomActive | kSysHoldZoomIn, 55) ==
          kSysHoldZoomIn);
    CHECK(au::sysHoldPress(kSysHoldZoomActive, 55) ==
          (kSysHoldZoomActive | kSysHoldZoomIn));
    CHECK(au::sysHoldPress(0, 55) ==
          (kSysHoldZoomActive | kSysHoldZoomIn));
    // Cross-axis independence: pressing zoom while rotating leaves the
    // rotate pair untouched (the four branches touch disjoint bit pairs).
    CHECK(au::sysHoldPress(kSysHoldRotActive, 54) ==
          (kSysHoldRotActive | kSysHoldZoomActive));
    CHECK(au::sysHoldPress(kSysHoldZoomActive, 50) ==
          (kSysHoldZoomActive | kSysHoldRotActive));
    // Unknown msgs are inert (dispatch 0x1b82b routes 52/53 to the default).
    CHECK(au::sysHoldPress(kSysHoldRotActive, 52) == kSysHoldRotActive);
    CHECK(au::sysHoldPress(kSysHoldRotActive, 0) == kSysHoldRotActive);
    // THE HOLD LAW ITSELF: an idle press followed by a release leaves the
    // state ZERO (motion cannot outlive the button — the user defect).
    CHECK(au::sysHoldRelease(au::sysHoldPress(0, 50), kSysHoldRotMask) == 0);
    CHECK(au::sysHoldRelease(au::sysHoldPress(0, 55), kSysHoldZoomMask) == 0);
}

// P2: release handler 0x1b578 state &= ~mask UNCONDITIONALLY, mask 3 rotate
// / 0xc zoom (the axis value the press arm 0x1b4e6 queued with msg 0x3b:
// eax=3 on the rotate msgs, eax=0xc on the zoom msgs, 0x1b40f/0x1b49f).
TEST(sysview_hold_release_tsys2rotate) {
    CHECK(au::sysHoldRelease(0xF, kSysHoldRotMask) == 0xC);
    CHECK(au::sysHoldRelease(0xF, kSysHoldZoomMask) == 0x3);
    CHECK(au::sysHoldRelease(0x0, kSysHoldRotMask) == 0);
    CHECK(kSysHoldRotMask == 0x3 && kSysHoldZoomMask == 0xc);
    // Release of the OTHER axis must not stop this axis (the mask, not a
    // blanket clear, is what the vendor applies).
    CHECK(au::sysHoldRelease(kSysHoldRotActive | kSysHoldZoomActive,
                             kSysHoldZoomMask) == kSysHoldRotActive);
}

// P3: pump step decoders (0x1b513 spin edx, 0x1b536 zoom edx; fn 0x1ca00
// fild+fmul ds:0x9f108 speed init 1.0; fn 0x1ce68 clamp +-50 (ds:0x4e0/
// 0x4e4) x 0.01 (ds:0x4e8) x speed -> factor on the DISTANCE scalar).
TEST(sysview_hold_pump_tsys2rotate) {
    // Spin: zero iff NOT active (the hold law — no active bit, no motion);
    // magnitude 2/pass; the port sign mapping (left = +yaw) is seam G2, the
    // two directions are equal-and-opposite.
    CHECK(au::sysHoldSpinDir(0) == 0);
    CHECK(au::sysHoldSpinDir(kSysHoldZoomActive | kSysHoldZoomIn) == 0);
    const int dl = au::sysHoldSpinDir(kSysHoldRotActive);            // left
    const int dr = au::sysHoldSpinDir(kSysHoldRotActive | kSysHoldRotRight);
    CHECK(dl == -dr);
    CHECK(dl != 0);
    // Zoom factor: 1.0 iff NOT active; ZOOMIN (dir bit CLEAR -> edx=-10,
    // distance factor 0.9) and ZOOMOUT (dir bit set -> edx=+10, factor 1.1)
    // (fn 0x1ce68: factor = 1 + edx*0.01*speed, speed init 1.0 at 0x3580f
    // ds:0x9f108; the port applies 1/factor to its screen-scale zs, so
    // ZOOMIN grows the screen scale). The two factors are 1-+0.1 — NOT
    // reciprocals of each other (the vendor steps the DISTANCE scalar, so
    // a press+press round trip drifts by 0.99x; that drift is the vendor
    // law, not a bug to "fix").
    CHECK(au::sysHoldZoomFactor(0) == 1.0);
    CHECK(au::sysHoldSpinDir(kSysHoldZoomIn) == 0);  // dir bit without active
    CHECK(au::sysHoldZoomFactor(kSysHoldZoomActive) == 0.9);
    CHECK(au::sysHoldZoomFactor(kSysHoldZoomActive | kSysHoldZoomIn) == 1.1);
    // Speed scalar scales the delta, not the pass count (ds:0x9f108 msg
    // 12/13 handlers scale x0.8/x1.25 — game speed):
    CHECK(au::sysHoldZoomFactor(kSysHoldZoomActive, 0.5) == 0.95);
    CHECK(au::sysHoldZoomFactor(kSysHoldZoomActive | kSysHoldZoomIn, 0.5) ==
          1.05);
}

// P4 (wiring, grep-style per the sysview_rowclick_wiring_tsys2a precedent +
// the tSYS2-FRAME live-guard rule): ui.cpp wires the press to sysHoldPress
// keyed on the CONTROL'S OWN sendMessage (windows.txt ids 50/51/54/55), the
// release leg to sysHoldRelease, the pump to the two decoders — and the old
// cosmos dialLatch is GONE from the system-view state (the latch was the
// defect). Guards must be LIVE (no `false`/`!`/`//` neutralisers).
TEST(sysview_hold_wiring_tsys2rotate) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/rewrite/src/ui/ui.cpp");
    std::stringstream ss;
    ss << f.rdbuf();
    const std::string src = ss.str();
    // (a) the press handler calls sysHoldPress with the control's message id.
    const size_t press = src.find("sysHold = sysHoldPress(sysHold,");
    CHECK(press != std::string::npos);
    if (press != std::string::npos) {
        // The four shared case labels sit ABOVE the call inside the hold
        // branch (fall-through into one body), so the window straddles it.
        const std::string w = src.substr(press > 1400 ? press - 1400 : 0, 1600);
        CHECK(w.find("sendMessage") != std::string::npos);
        const size_t rotL = w.find("SysCtl::RotateLeft");
        const size_t zoomO = w.find("SysCtl::ZoomOut");
        CHECK(rotL != std::string::npos && zoomO != std::string::npos &&
              rotL < zoomO);
    }
    // (b) release leg: MOUSEBUTTONUP + sysHoldBtn -> sysHoldRelease, LIVE.
    const size_t rel = src.find("sysHoldRelease(sysHold, sysHoldBtn)");
    CHECK(rel != std::string::npos);
    if (rel != std::string::npos) {
        const std::string w = src.substr(rel > 900 ? rel - 900 : 0, 1000);
        CHECK(w.find("SDL_MOUSEBUTTONUP") != std::string::npos);
        CHECK(w.find("sysHoldBtn") != std::string::npos);
    }
    // (c) the pump applies BOTH decoders and the OLD latch names are gone.
    CHECK(src.find("sysHoldSpinDir(sysHold)") != std::string::npos);
    CHECK(src.find("sysHoldZoomFactor(sysHold, sysPumpScale)") != std::string::npos);
    CHECK(src.find("sysLatchSpin") == std::string::npos);
    CHECK(src.find("sysLatchZoom") == std::string::npos);
    // (d) the system-view pump must NOT use the cosmos kZoomStep (the 1.25
    // cosmos constant belongs to Camera3d only; the system pump divides the
    // measured factor). Find the pump block and check inside it.
    const size_t pump = src.find("sysHoldZoomFactor(sysHold, sysPumpScale)");
    CHECK(pump != std::string::npos);
    if (pump != std::string::npos) {
        // Window widened 1600 -> 2400 (t631-SYSARTFLICKER): the window ends at
        // the pump's printf below, so comment length inside the pump must not
        // decide whether the pin can see it. Semantics unchanged. Widened
        // again 2400 -> 3400 by tCOSPUMPSCALE-1 (the sysPumpScale citation
        // block sits between the call and the pump loop).
        const std::string w = src.substr(pump, 3400);
        const size_t end = w.find("ui sysview pump yaw");
        CHECK(end != std::string::npos);
        const std::string body = w.substr(0, end == std::string::npos ? 1600 : end);
        // strip comment lines before checking for kZoomStep (comments cite it)
        std::string code;
        std::istringstream ls(body);
        for (std::string line; std::getline(ls, line);) {
            const size_t c = line.find("//");
            code += c == std::string::npos ? line : line.substr(0, c);
        }
        CHECK(code.find("kZoomStep") == std::string::npos);
        CHECK(code.find("1.0 / sysZoomF") != std::string::npos);
    }
}
}  // namespace
