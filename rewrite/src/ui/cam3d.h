// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
// t399 — 3D cosmos camera (D11 ruling: "a 3d field of colored points that
// can be rotated and zoomed by the controls near the lower right").
// t416 — DIAL LAW UPGRADE (D15 ruling: "the upper left rotation control
// should rotate the galaxy about the Z axis, but it here seems to rotate it
// around the Y axis"). The t399 yaw/pitch-Euler port was NOT the vendor
// mechanism. Full working log docs/re/_wip_t416.md F1-F2; pins
// tests/test_axis_t416.cpp.
//
// VENDOR LAW (cited; base-0 restored image work/ascend_restored.bin):
//  * COSMOSWnd class handler 0x26b34 (t302 LIVE-witnessed NAME='COSMOSWnd').
//    Dial msgs 50..55 (0x32..0x37, windows.txt SENDMESSAGE per child) do NOT
//    step the camera: they latch an (active, direction) BIT PAIR on
//    wnd+0xc0 (bits 0/1 ROTLEFT/ROTRIGHT, 2/3 ROTUP/ROTDOWN, 4/5
//    ZOOMIN/ZOOMOUT) — press inactive -> active(dir), press same dial ->
//    STOP, press opposite dial -> FLIP dir (chain 0x27d6f..0x279eb).
//  * The periodic pump (msg 0x3b, 0x27a18; t302 measured ~1/s unattended)
//    applies motion per latched pair: spin pair delta = bit1 ? -2 : +2
//    (0x27a28/0x27a32), tilt pair delta = bit3 ? +2 : -2 (0x27a60/0x27a6a),
//    zoom edx = bit5 ? +1 : -1 -> FUN_00028428. Deltas are DEGREES:
//    FUN_000531dc/0x5324c multiply the arg by deg2rad f32@0x88b88
//    (0.017453292).
//  * FUN_000283e4(wnd, edx, delta): edx == -1 -> FUN_00053584 else
//    FUN_00053554, both on the camera basis at wnd+0x14e (vectors +0x14e,
//    +0x15a "up", +0x166 "fwd"; right = cross(up,fwd) recomputed by
//    FUN_00053804 after EVERY rotation). FUN_0005324c mixes (x,z) =
//    RIGHT-HAND ROTATION ABOUT WORLD Y (x' = x*c + z*s, z' = z*c - x*s);
//    FUN_000531dc mixes (y,z) = ABOUT WORLD X (y' = y*c - z*s,
//    z' = z*c + y*s). So the spin pair yaws (up stays world-vertical at
//    rest), the tilt pair pitches; NO clamp anywhere in the rotation path.
//  * Recenter FUN_00026a9c (CENTERHOLO msg 56): zoom accumulator
//    [wnd+0x57a] = 35.0 (0x420c0000), position (0,0,-1500.0) (0xc4bb8000),
//    basis IDENTITY right(1,0,0)/up(0,1,0)/fwd(0,0,1) — immediates verified.
//  * Zoom FUN_00028428 (tCOSFOV-1, docs/re/_wip_tCOSFOV1.md — this replaces
//    the old "multiplicative focal step" model AND its bogus [1,100000]
//    clamp): the zoomed quantity is an ADDITIVE FOV ACCUMULATOR [wnd+0x57a]
//    in DEGREES, init 35.0 (0x420c0000 at window init 0x2716c). Per pump
//    pass the guard runs FIRST (0x28432..0x2845d): refuse iff
//    (fov < 20.0 (ds:0xfb0) && edx < 0) || (fov > 60.0 (ds:0xfb4) && edx > 0)
//    — a step toward the interior always runs; a refusing pass CLEARS latch
//    bit 4 (0x2845f `and [wnd+0xc0],0xef`), the bound-stop releasing the
//    ZOOM latch itself. Accepted pass: fov += edx * pumpScale (0x28477 fmul
//    [0x9f108]) — guard BEFORE the step, so the boundary value itself still
//    steps (fov 20.0 -> 19.0 at scale 1) and the accumulator OVERSHOOTS to
//    20-scale / 60+scale, never clamped; the latch only stops NEXT pass.
//    edx mapping (windows.txt msg 54/55 + handler 0x27963/0x279ac + pump
//    0x27a85): ZOOMIN(54) sets bit4/clears bit5 -> edx = -1 -> fov shrinks;
//    ZOOMOUT(55) sets both -> edx = +1 -> fov grows. FOCAL IS DERIVED, NEVER
//    STORED: focal = halfWidth / tan(fov_deg * 0.0174532924 * 0.5) — camera
//    init 0x203b8/0x203e4 verbatim (f32@ds:0x5900 deg2rad, f32@ds:0x833a4
//    0.5, fptan 0x77567; _wip_tCOSFOV1 F1). halfWidth is the window
//    half-width WORD ([wnd+0x576] via `sar eax,0x10` of [wnd+0x574], F6):
//    COSMOSWnd windows.txt X0 7/X1 465 -> 229, so the vendor default focal
//    is 229/tan(17.5deg) = 726.2952271 f32 — the SAME constant the system
//    view already ships (_wip_tSYS2FOCAL4 lineage). The old [1.0, 100000.0]
//    "clamp" in the t416 note was a misread: those pushes (0x2848f/0x28494)
//    are the camera NEAR/FAR planes (1.0 / 1e5) passed to 0x203b8, not a
//    focal bound. There is NO focal clamp in the vendor.
//  * Resize/init corollary (F5): 4 of the 9 callers of 0x203b8 store 35.0
//    into [wnd+0x57a] immediately before calling it — resizing or
//    initialising the window RESETS the zoom accumulator to 35.0; only the
//    zoom leg 0x284a5 preserves it. Ported as reset() (CENTERHOLO 0x26a9c
//    stores the same 35.0 at 0x26a9f).
//  * Projection unchanged (t399): FUN_00053374 pinhole
//    sx = round(v.x * zoom / v.z + K) + originX on the CAMERA-SPACE vector.
// PORT LAW (documented defaults where the vendor value was runtime-only):
//   STANDOFF: the vendor's camera stands 1500.0 behind the field centre
//   (0x26a9c recenter immediate 0xc4bb8000). With the MEASURED focal 726.2952
//   that is self-consistent for the vendor's SPHERICAL field (OQ-012: uniform
//   on a sphere r=440) — worst-case projection f*R/sqrt(d^2-R^2) = 222.85 px,
//   inside the 229 px half-width. The port's field model is the documented
//   2D approximation (mapgen.md §OQ-025: xy ring radius r with an
//   INDEPENDENT z-marginal over [-r,r] — a CYLINDER, fatter than the
//   sphere), whose worst case is f*R/(d-R); at d=1500 that clips
//   (317.9 px > 229). NAMED SEAM, RESOLVED tCOSFOV-1 by raising the port
//   standoff to the smallest value that keeps the t399 D11 bounds pin
//   ("every star on window at default zoom") true for the cylindrical field:
//   d >= R*(1 + focal/halfWidth) = 440*(1 + 726.2952/229) = 1835.50 ->
//   kStandoff 1836 (worst-case projection 228.92 <= 229). The vendor's 1500
//   is NOT portable onto the port's field model; the FOV/focal law IS.
//   pump cadence kFireLoopMs=34 (the framework fire-loop period, derived
//   tPF-7b — the earlier "vendor ~1/s measured t302" citation was
//   POLL-LIMITED and is refuted, tNG-S S28);
//   zoom is ADDITIVE-FOV exactly like the vendor (tCOSFOV-1 above — the
//   "stays multiplicative" divergence named by tCOSPUMPSCALE F4 is CLOSED).
//   Right-drag continuous manipulation (help.txt 1spin ln220) is NOT
//   modeled; the latch above is the click law.
//
// Pure math (no SDL) so it is unit-testable: tests/test_cam3d_t399.cpp,
// tests/test_axis_t416.cpp.

#include "game/mapgen.h"
#include "ui/layout.h"

namespace ascend::ui {

struct Vec3d {
    double x = 0.0, y = 0.0, z = 1.0;
};

struct Camera3d {
    // t416 vendor basis (FUN_00026a9c rest values verbatim): the dials
    // rotate up/fwd about WORLD axes; right = cross(up, fwd) is derived.
    Vec3d up{0.0, 1.0, 0.0};
    Vec3d fwd{0.0, 0.0, 1.0};
    // ZOOM ACCUMULATOR (vendor [wnd+0x57a], DEGREES) — tCOSFOV-1: the zoomed
    // quantity is an additive FOV, NOT a multiplicative focal. Default 35.0
    // (0x2716c stores 0x420c0000 at window init; recenter 0x26a9f stores the
    // same 35.0). Focal is DERIVED from it, never stored — camera-init law
    // 0x203b8/0x203e4 verbatim (docs/re/_wip_tCOSFOV1.md F1):
    //     focal = halfWidth / tan(fov_deg * 0.0174532924 * 0.5)
    // halfWidth is the window half-width WORD the vendor passes to 0x203b8
    // ([win+0x576] = width/2, F6): COSMOSWnd windows.txt X0 7 / X1 465 -> 229.
    // At 35 deg that is focal 726.2952271 — the SAME constant the system view
    // ships (_wip_tSYS2FOCAL4). The old fit-law focal 680 is retired: at the
    // measured default the shell-440 extent projects to 187.5 px < 229, so
    // the t399 bounds pin still holds (docs/re/_wip_tCOSFOV1.md F8).
    double fovDeg = 35.0;
    int mapSize = 1024;    // MapConfig.mapSize (Star x/y grid)
    Rect bounds = kCosmosWnd;

    // focal = halfWidth/tan(fov/2) — 0x203e4 verbatim (f32@ds:0x5900
    // deg2rad, f32@ds:0x833a4 0.5, fptan 0x77567); half-width =
    // (bounds.x1-bounds.x0)/2 = 229 for kCosmosWnd (_wip_tCOSFOV1 F6).
    double focal() const;

    // t416 dial latches (vendor wnd+0xc0 bit pairs): 0 = off, +/-1 = the
    // spin/tilt delta sign the pump applies (ROTLEFT +2, ROTRIGHT -2,
    // ROTUP -2, ROTDOWN +2 — pump 0x27a28/0x27a32/0x27a60/0x27a6a).
    int latchSpin = 0;   // msg 50/51 pair -> rotation about WORLD Y
    int latchTilt = 0;   // msg 52/53 pair -> rotation about WORLD X
    int latchZoom = 0;   // msg 54/55 pair -> zoom

    // PORT standoff (NOT the vendor's 1500 — see the PORT LAW header: the
    // vendor's 1500 is consistent with its SPHERICAL field, the port's
    // documented field model is a cylinder whose worst-case projection
    // f*R/(d-R) must stay inside the 229 px half-width). tCOSFOV-1 re-derives
    // it now that the focal is MEASURED (726.2952): d >= R*(1+f/229) =
    // 1835.50 -> 1836 (worst case 228.92 px <= 229).
    static constexpr double kStandoff = 1836.0;
    // tCOSFOV-1 ZOOM BOUNDS (MEASURED, ds:0xfb0/0xfb4 read through the fixup
    // table — file 0x83b60 = 0x41a00000, 0x83b64 = 0x42700000): the FOV
    // accumulator's directional guard pair in 0x28428. NOT clamps — a step
    // refuses only when it pushes FURTHER out (fov < 20 && dir < 0, or
    // fov > 60 && dir > 0), and the guard runs BEFORE the step, so with
    // pump scale >= 1 the reachable extremes overshoot to 20-scale / 60+scale
    // (docs/re/_wip_tCOSFOV1.md F3). kFovStep is the +-1 integer the pump
    // feeds (0x27a95/0x27a9c mov edx,1/-1) before the 0x28477 scale multiply.
    static constexpr double kFovLo = 20.0, kFovHi = 60.0;
    static constexpr double kFovStep = 1.0;
    static constexpr double kFovDefault = 35.0;   // 0x420c0000 stores
    static constexpr double kRotStepDeg = 2.0;   // pump delta [verified]
    static constexpr double kDeg2Rad = 0.017453292519943295;
    // tPF-7b FIRE-LOOP CADENCE (supersedes the t425 "t302 ~1/s" upgrade —
    // that figure was POLL-LIMITED, refuted tNG-S S28 / REFUTED-ROUTES
    // "tNG-S S28": the ~1/s measured our census poll loop, never the pump).
    // DERIVED (docs/re/_wip_tPF7b.md P2, same chain as ResCam::kPumpMs
    // tPF-7 P6): both windows self-register their pump msg on an INTERVAL-0
    // slot (cosmos 0x3b poster 0x26c66 -> 0x56374; reswin 0x3a 0x47713) and
    // the framework fire-loop 0x56608 fires interval-0 slots EVERY pass, so
    // the rate IS the fire-loop period. 58.5+-1 deg/s MEASURED live at the
    // pump leg (tNG-S S30-X5, dbg-tngh-20261123-130254) / 2.0 deg verbatim
    // tick (S27-X2 0x27a32) = 29.25 passes/s => 34.19 ms. Cross-check: the
    // independent S28-X3 fire-count 28-33/s band (30.3-35.7 ms) contains 34;
    // circuit 360/2*0.034 s = 6.12 s, inside the tngs_s28 pin band 5.4-6.3.
    // (The initial registration delay ebp=0x168 S28-X0 is unit-unknown and
    // irrelevant to the steady state: `add [slot+0x12], 0` never advances.)
    static constexpr int kFireLoopMs = 34;       // 1000/29.25, derived tPF-7b

    // Vendor press law (pure): inactive -> start(dir); same dir -> stop;
    // opposite dir -> flip.
    static int dialLatch(int cur, int dir);
    void pressSpin(int dir) { latchSpin = dialLatch(latchSpin, dir); }
    void pressTilt(int dir) { latchTilt = dialLatch(latchTilt, dir); }
    void pressZoom(int dir) { latchZoom = dialLatch(latchZoom, dir); }

    // One pump tick of the vendor msg-0x3b handler (0x27a18): apply one
    // delta per latched pair. No motion bits -> no-op.
    void tick();
    bool moving() const { return latchSpin != 0 || latchTilt != 0 || latchZoom != 0; }

    void zoom(int dir);    // tCOSFOV-1 vendor leg 0x28428 verbatim: guard
                           // (fov<20 && dir<0)||(fov>60 && dir>0) -> refuse +
                           // RELEASE latchZoom (0x2845f clears latch bit 4);
                           // else fovDeg += dir*kFovStep*pumpScale(), guard
                           // BEFORE the step so the boundary value still
                           // steps once (reach 20-scale / 60+scale, never
                           // clamped). NO focal clamp exists (the old
                           // [1,100000] note was the near/far plane misread).
    void reset();          // CENTERHOLO (0x26a9c): identity basis, latches 0,
                           // FOV accumulator = 35.0 (0x26a9f stores 0x420c0000).

    // Derived right vector = cross(up, fwd) (FUN_00053804 law). up/fwd stay
    // orthonormal under the tick rotations (each is an isometry applied to
    // both), so the cross product is already unit length.
    Vec3d right() const;

    // Basis rotations (exposed for pins): right-handed about the WORLD axis
    // by `deg` degrees, applied to up and fwd, exactly like the vendor
    // FUN_0005324c / FUN_000531dc component mixes.
    void rotateBasisY(double deg);
    void rotateBasisX(double deg);

    // Log helpers (the "ui cam yaw ..." witness line keeps its old shape):
    // derived Euler readings of fwd, radians.
    double yawLog() const;    // atan2(fwd.x, fwd.z)
    double pitchLog() const;  // atan2(fwd.y, std::fabs(fwd.z))
};

// Camera-space depth along the view axis: kStandoff + dot(fwd, d). Always
// >= kStandoff - 440 > 0 for legal fields (|d| <= shell radius); NO
// z-culling needed in the port — the vendor z-window gate stays vacuous at
// this standoff, which is stated, not hidden.
double viewDepth(const Camera3d& cam, const ascend::game::Star& s);

// t419 GENERIC field-point projection (the research tree reuses the t416
// basis API on its own field plane; same vendor pinhole FUN_00053374 law as
// projectStar but with raw field coordinates and an explicit standoff instead
// of Star grid units). Field axes match projectStar: x right, y up, depth
// grows with +fwd; screen origin = cam.bounds centre, y grows downward.
// scale = focal / z2 (the perspective factor; 1.0 exactly at rest when the
// caller sets focal == standoff — the t419 research rest-equality law).
struct Projected {
    double x = 0.0, y = 0.0;  // screen px offset from the bounds centre
    double scale = 1.0;       // focal / z2
    double z2 = 0.0;          // camera-space depth (painter sort key)
};
double pointDepth(const Camera3d& cam, double x, double y, double z,
                  double standoff);
Projected projectPoint(const Camera3d& cam, double x, double y, double z,
                       double standoff);

// Perspective project a star to screen px inside cam.bounds (documented
// centre = bounds centre; y grows downward like SDL). Camera-space coords
// are dot(right, d) / dot(up, d) / dot(fwd, d) + standoff — at the rest
// basis this is EXACTLY the t399 formula (screen x = field x, y flipped,
// depth = field z + standoff), so the t399 rest-pinhole pins survive.
Pt projectStar(const Camera3d& cam, const ascend::game::Star& s);

// Vendor 4-band ladder on the TRANSFORMED z (planets-ui.md §6 thresholds
// ±0xdc == ±220): v >= 220 -> 0 (far), 1..219 -> 1, -220..0 -> 2, below -> 3
// (near). Pass viewDepth(cam, s) - kStandoff (t416: the ladder follows the
// VIEW axis under rotation, matching node+0xd = transformed z in
// FUN_000284bc).
int depthClass(double fieldZ);

// tSYS2LANES-7 LANE DEPTH BAND (docs/re/_wip_tSYS2LANES7.md F1; vendor
// 0x29bd5..0x29c2f ladder, ecx pre-set 7 at 0x29bca so d <= -220 -> 7):
// d > 220 -> 0 ; (147,220] -> 1 ; (73,147] -> 2 ; (0,73] -> 3 ;
// (-73,0] -> 4 ; (-147,-73] -> 5 ; (-220,-147] -> 6 ; <= -220 -> 7.
// ARGUMENT: the vendor's d = (depthA + depthB) * ds:0xfd4 + ds:0x105e with
// MEASURED constants ds:0xfd4 = 0.5f (0x3f000000) and ds:0x105e = -1500.0f
// (0xc4bb8000), banked saves 50-54.sav (bank-playcap save dir) — the -1500
// bias recentres camera-space depth on the field centre. The port's field-
// centred analogue is the MIDPOINT of the endpoints' view-axis depth:
// d = ((vdA - kStandoff) + (vdB - kStandoff)) / 2 (t416 view-axis law;
// the port standoff is 1760, the vendor bias 1500 — the LADDER SHAPE is the
// law, the standoff offset is the port's own camera).
int laneDepthBand(double midFieldZ);

// tSYS2LANES-7 LANE COLOUR INDEX (vendor 0x29c2f..0x29c92, mode
// [obj+0x58a] == 0 — the window-init default 0x26e03; the key-toggle mode -1
// race/neutral ramps have no port analogue): non-connector idx = 0x68 + c
// (blue depth ramp, game.pal 0x68..0x6f = (0,5,20)..(37,53,63)); the LAST
// override 0x29c81 `test BYTE [lane+0x23],0x1` wins -> idx = 0x70 + (c>>1),
// the RED ramp game.pal 0x70..0x73 = (18,0,0)/(24,0,0)/(30,0,0)/(35,0,0)
// (extracted/ascend01/data/game.pal, measured tSYS2LANES-7 F2; the t338
// capture's red-ramp px are pal 112 = 0x70, _wip_tSYS2LANES.md F4).
inline int laneRampIndex(bool connector, int band) {
    return connector ? 0x70 + (band >> 1) : 0x68 + band;
}

// Pip radius by depth class (documented port default; the vendor cos_star
// pips are dims-zero/unreadable until OQ-005, so sizes come from the port,
// monotone non-decreasing with nearness).
int pipRadius(int cls, bool owned);

// t411 DEPTH DIM: 256ths brightness multiplier per depth class, monotone
// non-decreasing with nearness (law measured on the vendor original: pips
// dim with distance; ramp values documented port defaults).
int pipDim256(int cls);

// Neutral-star tint by star type (13 rows). PORT PALETTE [documented]: the
// vendor pip art is unreadable (OQ-005); hues follow the user-supplied
// original's red/yellow/blue/white point families (external vision read,
// scratchpad/galaxymap-original.png) and deliberately avoid pure green so
// neutrals never read as the green day-counter chrome.
RGB neutralTint(int starType);

// Digit-face law (t399, scripts/t399_digit_faces.py): digit d renders from
// 1starmap frame kDigitFirstFrame + d (IDENTITY; mechanical discriminator:
// k56 is uniquely the narrow face, width 18 vs >= 24 for all others).
inline constexpr int kDigitFirstFrame = 55;

// Nearest star within `radius` px of p using the CURRENT camera projection.
int hitStarCam(const Camera3d& cam, const ascend::game::Galaxy& g, Pt p,
               int radius = 6);

}  // namespace ascend::ui
