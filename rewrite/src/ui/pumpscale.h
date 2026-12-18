// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// tCOSPUMPSCALE-1 — THE ONE GLOBAL PUMP-DELTA SCALE (vendor f32 ds:0x9f108).
//
// WHY THIS HEADER EXISTS: the vendor keeps the pump speed scale in ONE global,
// so pressing '-' in the research window also slows the SYSTEM-VIEW and COSMOS
// pumps. The port previously modelled it as a research-window-only member
// (ResCam::pumpScale, tRESWINKEY-1) because only that side had been measured.
// Measured this iteration (docs/re/_wip_tCOSPUMPSCALE.md F1/F2): THREE windows
// arm the same global with the same constants, and SIX delta sites consume it.
//
// WRITERS (scripts/tCOSPUMPSCALE_census.py — exhaustive disp32==0x9f108 sweep of
// obj0 code [0x14bb0,0x82bb0): 26 sites, 6 arms + 1 init, nothing else):
//   0x3580f init: stores 0x3f800000 = 1.0
//   0x1af85 / 0x1afb5   BatModeWnd (SYSTEM VIEW, state 16)  '-' / '='
//   0x275b0 / 0x275e4   CosmosWnd  (GALAXY MAP, state 1)    '-' / '='
//   0x479e1 / 0x47a1c   Research window (state 20)          '-' / '='
//   TRIGGER for all six: the window's msg-3 (keydown) scancode tree, AT set-1
//   0x0c '-' and 0x0d '=' (system view 0x1b889 `cmp dx,3 / jbe 0x1afe1` ->
//   0x1afe1 tree; cosmos 0x27e15 `cmp dx,3 / jbe 0x27614`; reswin tree 0x47aa1).
//   PREDICATE + RESOLVER per arm, verbatim shape:
//     '-' : fld v; fcomp LO;  jbe skip;  fstp v*0.8
//     '=' : fld v; fcomp HI;  jae skip;  fstp v*1.25
//   MEASURED 40/40 saves (scripts/tCOSPUMPSCALE_f4.py) — the three constant
//   sets are IDENTICAL, so one step function serves all three windows:
//     HI 10.0   MULT_UP 1.25   LO 0.1   MULT_DOWN 0.8   scale 1.0 EXACT
//   (ds 0x432/0x436/0x43e/0x446 batmode, 0xf29/0xf2d/0xf35/0xf3d cosmos,
//    0x24f0/0x24f4/0x24fc/0x2504 reswin). Guards are evaluated BEFORE the
//   multiply, so the last press may CROSS the bound: reachable range from 1.0
//   is [0.8^11, 1.25^11] = [0.0859, 11.640625].
//
// READERS (the six deltas the scale multiplies — nothing else consumes it):
//   0x47cac reswin pump rot +-3.0 deg    0x47cf4 reswin scroll +-1.0 unit
//   0x1ca0b system-view rotate fild edx(+-2) -> yaw add 0x206a0
//   0x1ceae system-view zoom: edx(+-10) * 0.01 * scale -> zoom factor
//   0x283f8 cosmos orient writer: the +-2.0 deg angle arg
//   0x28477 cosmos FOV writer: [win+0x57a] += int(+-1) * scale
// NOT A GAME-SPEED SCALAR: the tSYS2ROTATE F3 label was wrong — the only
// writers are the six key arms and the init (census above), so it is a
// player-set PUMP-SPEED scale. See docs/re/_wip_tCOSPUMPSCALE.md F1.
//
// RESIDUE (named, deliberately NOT ported): the cosmos ZOOM leg. The vendor
// scales an ADDITIVE FOV step (0x28428: [win+0x57a] += +-1*scale, bounds
// f32 ds:0xfb0=20.0 / ds:0xfb4=60.0 measured); the port models that leg as a
// MULTIPLICATIVE focal step (Camera3d::zoom, focal *= kZoomStep — a documented
// divergence in cam3d.h). Scaling a multiplicative step is not the vendor law,
// and compounding two modelled steps would make a cited claim unverifiable, so
// the cosmos zoom leg stays unscaled until the FOV law itself is ported.

#include <utility>

namespace ascend::ui {

// The measured constants (scripts/tCOSPUMPSCALE_f4.py, 40/40 saves unanimous).
inline constexpr double kPumpScaleHi  = 10.0;  // '=' guard (skip when v >= HI)
inline constexpr double kPumpScaleLo  = 0.1;   // '-' guard (skip when v <= LO)
inline constexpr double kPumpMultUp   = 1.25;  // '=' multiplier
inline constexpr double kPumpMultDown = 0.8;   // '-' multiplier
inline constexpr double kPumpScaleInit = 1.0;  // 0x3580f stores 0x3f800000

// THE ONE GLOBAL (vendor f32 ds:0x9f108). Function-local static + inline gives
// exactly one instance across TUs, which is the vendor's shape: every window
// reads and writes the same variable, so a press in any of the three windows
// changes the pump speed of all three.
inline double& pumpScale() {
    static double v = kPumpScaleInit;
    return v;
}

// One press of '-' (coarser=false) or '=' (coarser=true). Guards run BEFORE
// the multiply, verbatim: `fld v; fcomp LO; jbe skip` / `fcomp HI; jae skip`.
// A press at or beyond the bound is a NO-OP (not a clamp to the bound).
inline double pumpScaleStep(double v, bool coarser) {
    if (coarser) return (v < kPumpScaleHi) ? v * kPumpMultUp : v;
    return (v > kPumpScaleLo) ? v * kPumpMultDown : v;
}

// RAII scope helper for pins that must not leak a non-default scale into other
// tests in the same run_tests process (the global is process-wide by design).
struct PumpScaleScope {
    double saved;
    explicit PumpScaleScope(double v) : saved(pumpScale()) { pumpScale() = v; }
    ~PumpScaleScope() { pumpScale() = saved; }
    PumpScaleScope(const PumpScaleScope&) = delete;
    PumpScaleScope& operator=(const PumpScaleScope&) = delete;
};

}  // namespace ascend::ui
