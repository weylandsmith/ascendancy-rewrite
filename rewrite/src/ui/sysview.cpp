// SPDX-License-Identifier: GPL-3.0-or-later

// t410 SYSTEM VIEW + SCREEN STACK — see sysview.h for the citations. Pure
// data + math (no SDL), compiled into run_tests (statuslist.cpp precedent).
// Working notes: docs/re/_wip_t410.md.
#include "ui/sysview.h"

#include <algorithm>
#include <cmath>
#include <string>

namespace ascend::ui {

void ScreenStack::push(int screen) {
    // Truncate if `screen` is already on the stack: reopening a screen from
    // a rail or a row never stacks a duplicate above a deeper screen
    // (the t299 escape-ladder gap — "after closing the system view, the
    // ladder exits early" — is a stack with lost levels; this law keeps the
    // unwind depth equal to the navigation depth).
    for (size_t i = 0; i < s_.size(); ++i) {
        if (s_[i] == screen) {
            s_.resize(i + 1);
            return;
        }
    }
    s_.push_back(screen);
}

bool ScreenStack::escape() {
    if (s_.size() <= 1) return false;  // bottom: the caller's standing quit
    s_.pop_back();
    return true;
}

const SysCtlControl kSysCtl[kSysCtlCount] = {
    // name, rect (verbatim), SENDMESSAGE, SHAPEFRAME — windows.txt state-16
    // records in FILE ORDER (_wip_t410 F1 census; F3 dims parity).
    {"TOGGRID",      {557, 403, 587, 433}, 74,  0, SysCtlParent::kBatMode},
    {"BATROTLEFT",   {479, 403, 493, 433}, 50,  1, SysCtlParent::kBatMode},
    {"BATROTRIGHT",  {494, 403, 509, 433}, 51,  2, SysCtlParent::kBatMode},
    {"BATZOOMIN",    {518, 403, 548, 418}, 54,  3, SysCtlParent::kBatMode},
    {"BATZOOMOUT",   {518, 419, 548, 433}, 55,  4, SysCtlParent::kBatMode},
    {"RECENTER",     {596, 442, 626, 472}, 71,  5, SysCtlParent::kBatMode},
    {"TOGELEV",      {596, 403, 626, 433}, 76,  6, SysCtlParent::kBatMode},
    {"ABANDON",      {479, 442, 548, 472}, 84,  8, SysCtlParent::kBatMode},
    {"My^Items",     {479, 103, 548, 133}, 804, 7, SysCtlParent::kBatControl},
    {"Other^Items",  {557, 103, 626, 133}, 805, 9, SysCtlParent::kBatControl},
    {"Repeat",       {531, 55, 574, 85},   809, 17, SysCtlParent::kBatControl},
    {"Pass",         {479, 55, 522, 85},   807, 16, SysCtlParent::kBatControl},
    {"Auto",         {583, 55, 626, 85},   808, 18, SysCtlParent::kBatControl},
    {"W",            {479, 103, 509, 133}, 810, 12, SysCtlParent::kBatControl},
    {"S",            {518, 103, 548, 133}, 811, 13, SysCtlParent::kBatControl},
    {"Z",            {557, 103, 587, 133}, 813, 15, SysCtlParent::kBatControl},
    {"I",            {596, 103, 626, 133}, 812, 14, SysCtlParent::kBatControl},
};

SysCtl sysCtlFor(Pt p) {
    // LAST MATCH WINS (the t264 file-order/last-hit scan): W/S/Z/I are
    // later records than My^Items and win inside its span — the vendor
    // table's own resolution of the overlap.
    SysCtl hit = SysCtl::None;
    for (int i = 0; i < kSysCtlCount; ++i)
        if (inRect(kSysCtl[i].rect, p))
            hit = static_cast<SysCtl>(i);
    return hit;
}

int sysCtlShapeRecord(SysCtl c) {
    if (c == SysCtl::None) return -1;
    // tSYSSCR-1 [measured, _wip_tSYSSCR1 F9/F13]: the t410 dims-parity
    // REFUSAL of MyItems FR7 / Abandon FR8 is REFUTED — both faces fit the
    // live capture 1.00 at the record's OWN bbox offset (k7 left=3,top=1
    // content 63x28 in rect 70x31; k8 left=2,top=1 66x29 in 70x31; the
    // shp.cpp bbox-quad placement law, F13). IDENTITY law (t394) holds for
    // ALL 17 controls; the caller blits at rect + record left/top.
    return kSysCtl[static_cast<int>(c)].shapeFrame;
}

const char* sysStarClass(int typeIdx) {
    // static.txt slots 178..190 (ln 502-515 VERBATIM, file order == runtime
    // slot order — the statuslist.h census law) == the 13 starstat
    // TYPE_0..TYPE_12 rows. Capture self-verifies: Icarus (type 12) header
    // reads "Red Dwarf" (t338, _wip_tSYSSCR1 F12/F15).
    static const char* const kClassNames[13] = {
        "Blue Giant",         "Pink-Red Giant", "Red Giant",
        "Orange Giant",       "Blue Medium",    "White Medium",
        "Yellow Medium",      "Light Yellow Medium", "Orange Medium",
        "Pink-Red Medium",    "Blue Dwarf",     "White Dwarf",
        "Red Dwarf"};
    return (typeIdx >= 0 && typeIdx < 13) ? kClassNames[typeIdx] : nullptr;
}

double orbitAngle(int i) {
    double a = std::fmod(i * kGoldenAngle, 6.283185307179586);
    if (a < 0) a += 6.283185307179586;
    return a;
}

double orbitRadius(int i) {
    if (i < 0) i = 0;
    return kOrbitBase + kOrbitPitch * i;
}

// ---- tSYSSCR-2 measured field camera (docs/re/_wip_tSYSSCR2.md F5/F8) ------
// SUPERSEDED t631-SYSZOOM (docs/re/_wip_tSYSZOOM.md F1..F6): the fit gauge
// (y = H + zs*B/(DC+Y)) reproduced the 27-row ladder at zs=1 only; its zs term
// translated the whole field off-screen under zoom (docs/re/
// _wip_tSYSARTFLICKER.md F6). These functions now run the vendor affine
// (constants + verification in the sysview.h block above).
double fieldRowY(const SysFieldCam& fc, double Y) {
    // GRID-row law: Y is depth in GRID cells, and the lattice sits +16 world
    // units (0.1 cell) off the camera axis on both axes — the seed 2256 =
    // 16 + 160*14 (0x1dfa3..0x1e034), the same half cell FOCAL-3 F4 measured
    // as the column-238 spine. With P = 0.125*zoom the plane height
    // (0x1c780/0x1e068): czm = sin*P + cos*Zw + zoom,
    // cym = cos*P - sin*Zw + t (0x53324 affine rows, sysview.h block).
    const double zoom = sysZoomScalar(fc.zs);
    const double P = kFieldPlaneRatio * zoom;
    const double Zw = Y * kFieldWorldPerCell + kFieldLatticeAnchor;
    const double czm = kFieldSinTilt * P + kFieldCosTilt * Zw + zoom;
    if (czm <= 0.0) return 1e30;
    return kFieldPcY +
           kFieldFocal * (kFieldCosTilt * P - kFieldSinTilt * Zw +
                          kFieldAffineT) / czm;
}
double fieldDepthY(const SysFieldCam& fc, double y) {
    // Exact inverse of fieldRowY (same lattice anchor): u = y - 239 =>
    // Zw = (f*(c*P + t) - u*(s*P + zoom)) / (u*c + f*s).
    const double zoom = sysZoomScalar(fc.zs);
    const double P = kFieldPlaneRatio * zoom;
    const double u = y - kFieldPcY;
    if (u <= 0.0) return 1e30;  // at/above the plane's vanishing row: no depth
    const double Zw = (kFieldFocal * (kFieldCosTilt * P + kFieldAffineT) -
                       u * (kFieldSinTilt * P + zoom)) /
                      (u * kFieldCosTilt + kFieldFocal * kFieldSinTilt);
    return (Zw - kFieldLatticeAnchor) / kFieldWorldPerCell;
}
double fieldCellPx(const SysFieldCam& fc, double y) {
    // One world cell of X spans f*W/czm px at the row's AXIS depth (the ring
    // and the fan are centred on the camera axis; the +16 lattice anchor is a
    // grid-line offset, not a ring offset).
    const double zoom = sysZoomScalar(fc.zs);
    const double P = kFieldPlaneRatio * zoom;
    const double u = y - kFieldPcY;
    if (u <= 0.0) return 0.0;
    const double Zw = (kFieldFocal * (kFieldCosTilt * P + kFieldAffineT) -
                       u * (kFieldSinTilt * P + zoom)) /
                      (u * kFieldCosTilt + kFieldFocal * kFieldSinTilt);
    const double czm = kFieldSinTilt * P + kFieldCosTilt * Zw + zoom;
    return czm > 0.0 ? kFieldFocal * kFieldWorldPerCell / czm : 0.0;
}
double fieldDepthX(const SysFieldCam& fc, double x, double Y) {
    const double zoom = sysZoomScalar(fc.zs);
    const double czm = kFieldSinTilt * kFieldPlaneRatio * zoom +
                       kFieldCosTilt * (Y * kFieldWorldPerCell) + zoom;
    if (czm <= 0.0) return 0.0;
    return (x - kFieldPcX) * czm / (kFieldFocal * kFieldWorldPerCell);
}
double fieldChord(const SysFieldCam& fc, double y) {
    // RING law (sysview.h header): radius a = zoom*tan(17.5 deg) world units
    // (R = 2*zoom*tan(17.5) at 0x1cda0, R/zoom 0.630598 measured 20/20 saves),
    // centred on the camera AXIS (the lattice anchor offsets grid LINES, not
    // the ring): rim rows 249.24/453.13 vs measured 249..253/452..453.
    const double zoom = sysZoomScalar(fc.zs);
    const double a = kFieldRingTanHalf * zoom;
    const double P = kFieldPlaneRatio * zoom;
    const double u = y - kFieldPcY;
    if (u <= 0.0) return 0.0;
    const double Zw = (kFieldFocal * (kFieldCosTilt * P + kFieldAffineT) -
                       u * (kFieldSinTilt * P + zoom)) /
                      (u * kFieldCosTilt + kFieldFocal * kFieldSinTilt);
    if (std::fabs(Zw) >= a) return 0.0;
    const double czm = kFieldSinTilt * P + kFieldCosTilt * Zw + zoom;
    if (czm <= 0.0) return 0.0;
    return kFieldFocal * std::sqrt(a * a - Zw * Zw) / czm;
}
Pt fieldProject(const SysFieldCam& fc, double X, double Y, double z) {
    // Vendor affine 0x53324 + pinhole 0x53374 with the plane-height law
    // y = 0.125*zoom (constants + the 27/27 ladder verification: sysview.h
    // t631-SYSZOOM block). Integer floor(+0.5) is the vendor's own rounding
    // (0x53374 tail); it is what makes the ladder come out EXACT.
    const double czm = fieldDepth(fc, X, Y, z);
    if (czm <= 0.0) return Pt{fc.cx, int(kFieldHorizonRow)};
    const double Yw = kFieldPlaneRatio * sysZoomScalar(fc.zs) -
                      z * kFieldWorldPerCell;
    const double Zw = Y * kFieldWorldPerCell;
    const double cym = kFieldCosTilt * Yw - kFieldSinTilt * Zw + kFieldAffineT;
    return Pt{int(std::floor(kFieldFocal * (X * kFieldWorldPerCell) / czm + 0.5)) + int(kFieldPcX),
              int(std::floor(kFieldFocal * cym / czm + 0.5)) + int(kFieldPcY)};
}

// tP9SYSDEPTH-1: the czm term extracted (see sysview.h). This IS the vendor's
// display-list depth key item+0x2f: 0x530b4 out[2] = the third transform
// output, the same slot 0x53374 divides by (fld1; fdiv [eax+0x8]), stored to
// [item+0x2f] at 0x1c33f/0x1c587 after the >0 cull at 0x1c2da.
double fieldDepth(const SysFieldCam& fc, double X, double Y, double z) {
    const double Yw = kFieldPlaneRatio * sysZoomScalar(fc.zs) -
                      z * kFieldWorldPerCell;
    const double Zw = Y * kFieldWorldPerCell;
    return kFieldSinTilt * Yw + kFieldCosTilt * Zw + sysZoomScalar(fc.zs);
}

// tSYS2FOCAL-4 (docs/re/_wip_tSYS2FOCAL4.md F1..F5): the vendor grid lattice
// FUN_0001df1c, transcribed — header law above. Constants verbatim from the
// BatModeWnd record + ds pool, both read out of banked saves under the
// pointer law (60/60 saves identical; ds values re-verified with the obj1
// segment shift, docs/re/_wip_tSYS2FOCAL4.md F4).
std::vector<FieldGridLine> fieldGridLines(const SysFieldCam& fc) {
    std::vector<FieldGridLine> out;
    // Record camera constants (docs/re/_wip_tSYS2FOCAL3.md F4/F5,
    // _wip_tSYS2FOCAL4.md F1): the affine rows, focal, principal point and
    // plane lift are the MEASURED record values, not the fit gauge.
    constexpr double kZoom0 = 7051.6289;        // [win+0x4f16]
    constexpr double kR0 = 4446.7402;           // [win+0x4f2a] (ratio 60/60)
    constexpr double kFocal = 726.2952271;      // [win+0x4e6e]
    constexpr double kSinTh = 0.31622776601683794;  // [win+0x4f06] 1/sqrt10
    constexpr double kCosTh = 0.9486832980505138;   // [win+0x4f0a] 3/sqrt10
    constexpr double kAffineT = 0.0000665;      // row-2 translation [win+0x4e8e]
    constexpr double kPcX = 236.0;              // rect left 7 + word 229
    constexpr double kPcY = 239.0;              // rect top 7 + word 232
    constexpr double kPlaneLift = 0.125;        // ds:0x83206
    constexpr double kMinorGate = 960.0;        // ds:0x83202
    // The port's zs is the screen-scale (magnification) INVERSE of the vendor
    // zoom scalar (ui.cpp pump zs *= 1/factor, tSYS2SYS2ROTATE law), so the
    // record zoom scales DOWN as zs grows. Seam FOCAL-4a in the header.
    const double zoom = fc.zs > 0.0 ? kZoom0 / fc.zs : kZoom0;
    const double R = fc.zs > 0.0 ? kR0 / fc.zs : kR0;
    // Lattice law (FUN_0001df1c 0x1df50..0x1e034 + loop 0x1e084..0x1e375,
    // full slot trace in docs/re/_wip_tSYS2FOCAL4.md F4):
    //   N     = round(R*0.03125) + 2                       (ds:0x64a, 0x1df77)
    //   seed  = 32*((round(R*0.03125)+2)>>1) + 16          [esp+0xa0]
    //           (0x1dfaf/0x1dfb6 shl5/0x1dfc5 lea+0x10/0x1dfcf; fild'd into
    //           the loop variable at 0x1e084/0x1e37b — BOTH families)
    //   cap   = 160*((round(R*0.00625)+2)>>1) + 16, minus 160 while cap>seed
    //           [esp+0xc8] (0x1dfff..0x1e034); the loop-head equality test
    //           fild(cap) vs loopvar (0x1e0b7/0x1e3c3) latches the MAJOR
    //           ANCHOR slot [esp+0xcc]/[esp+0xd0] = the loop index k where
    //           seed-32k == cap (0x1e0ca/0x1e3d6; pre-set -1 at 0x1e041/48).
    //   MAJOR test (0x1e2e5..0x1e2f7 idiv 5 on k-ecx): the MEASURED phase is
    //   k % 5 == 0 counting from the seed — 27/27 t338 ladder rows EXACT
    //   (docs/re/_wip_tSYS2FOCAL4.md F5). The static idiv-operand slot
    //   ([esp+0xdc] at the 0x1e2c6 reload point) resolves ambiguously under
    //   stack-depth tracing (a literal entry-slot-0xc0 reading = the (R/2)^2
    //   float bits, phase 3, is REFUTED by the ladder), so the port encodes
    //   the equality-latch anchor the loop head maintains (0x1e0b7 fild cap /
    //   0x1e0ca latch k when loopvar == cap; pre-set -1 at 0x1e041/0x1e048):
    //   anchor = the k where seed-32k == cap; majors (k-anchor) % 5 == 0.
    //   At the record R seed == cap == 2256 -> anchor 0 -> the measured phase.
    //   step -32.0 (ds:0x65a @0x1e365); k = 0..N-1 (0x1e373).
    const int n = int(std::lround(R * 0.03125)) + 2;               // ds:0x64a
    const int seed = ((int(std::lround(R * 0.03125)) + 2) >> 1) * 32 + 16;
    int cap = ((int(std::lround(R * 0.00625)) + 2) >> 1) * 160 + 16;
    if (cap > seed) cap -= 160;                    // 0x1e02a/0x1e02e
    const int dlt = seed - cap;
    const int anchor = (dlt >= 0 && dlt % 32 == 0 && dlt / 32 < n)
                           ? dlt / 32 : -1;        // 0x1e0ca latch (-1 preset)
    const double half = R * 0.5;                   // 0x1df50/0x1df63
    const double planeY = zoom * kPlaneLift;       // 0x1e068 (origin triple 0)
    const bool minors = R < kMinorGate;            // 0x1e056 (ebx=-1 else)
    // 0x53324 affine + 0x53374 pinhole, integer floor(+0.5) then the centre
    // add (FOCAL-3 F2: one origin path, principal point (236,239)).
    auto proj = [&](double x, double z) -> Pt {
        const double czm = kSinTh * planeY + kCosTh * z + zoom;
        if (czm <= 0.0) return Pt{0x7fffffff, 0x7fffffff};
        const double cym = kCosTh * planeY - kSinTh * z + kAffineT;
        return Pt{int(std::floor(kFocal * x / czm + 0.5)) + int(kPcX),
                  int(std::floor(kFocal * cym / czm + 0.5)) + int(kPcY)};
    };
    for (int k = 0; k < n; ++k) {
        const bool major = anchor >= 0 && ((k - anchor) % 5) == 0;
        if (!major && !minors) continue;           // 0x1e313 skip
        const int colour = major ? 97 : 104;       // 0x1e00b / 0x1dfe9
        const double v = double(seed - 32 * k);    // ds:0x65a step, seed loop
        const double d2 = half * half - v * v;
        if (d2 <= 0.0) continue;                   // 0x1e0f4 sqrt guard
        const double w = std::sqrt(d2);
        // Family 1: fixed x = v, chord ends z = +-w (0x1e0b7..0x1e375).
        out.push_back({proj(v, w), proj(v, -w), colour});
        // Family 2: fixed z = v, chord ends x = +-w (0x1e3c3..0x1e689).
        out.push_back({proj(w, v), proj(-w, v), colour});
    }
    return out;
}

std::vector<OrbitDot> systemOrbits(const ascend::game::Campaign& camp,
                                   int star, const SysFieldCam& fc) {
    std::vector<OrbitDot> out;
    const auto& g = camp.galaxy();
    if (star < 0 || star >= int(g.stars.size())) return out;
    const auto& s = g.stars[size_t(star)];
    const int owner = camp.starOwner(s.id);
    out.reserve(s.planets.size());
    for (const auto& pl : s.planets) {
        OrbitDot d;
        d.planetIndex = pl.index;
        // Colonisation model: ONE PlanetState per star (t406); the colonised
        // world is planet index 0, the rest are bare bodies (mapgen.md §3).
        d.colonised = owner >= 0 && pl.index == 0;
        d.radius = d.colonised ? 7 : 4;
        d.owner = owner;
        // tQ11-PLANETPOS (docs/re/_wip_tQ11PLANETPOS.md W1/W2/W5 — replaces
        // the golden-angle spiral, which is REFUTED as vendor law): the
        // vendor's planet record carries its FIELD POSITION (rec+0x00 x,
        // rec+0x08 z, y == 0 on all 145 census planets) and the painter
        // projects THAT triple through the field camera at CAMERA HEIGHT
        // (0x1c404 forces the item's world y to the camera plane, tSYSZOOM
        // F5). VERIFIED 3/3 against the tP9SHIPGONE W3/W4 paint dump at the
        // captured camera (zs = record/7453.4917): predicted screen ==
        // observed + (7,7) (the line renderer's rect-origin add, FOCAL-3
        // F2/F3) and depth EXACT (8012.57 / 6726.38 / 7398.75) for Atropos
        // I/II/III. The port's stand-in for the record triple is
        // Planet::fx/fz (mapgen synthesis over the measured W4 distribution;
        // the vendor's generator is TRIGGER: UNKNOWN — named seam, not a
        // vendor-law claim). YAW: the vendor rotates the MATRIX (win+0x4e46,
        // yaw 0 in the captured basis — W2), the port has no matrix, so the
        // layout is spun by fc.yaw exactly as systemLaneDrops does.
        // Camera-height lift: Yw = 0 <=> z = 0.125*zoom/160 =
        // sysSunHeightCells(fc.zs) — the SAME height law as the sun, not the
        // old kBodyLiftCells constant (no vendor support; the stalk hangs
        // from the body at camera height down to the plane point, tSYSSCR-1
        // F13 + W5).
        const double ca = std::cos(fc.yaw), sa = std::sin(fc.yaw);
        const double X = (pl.fx * ca - pl.fz * sa) / kFieldWorldPerCell;
        const double Y = (pl.fx * sa + pl.fz * ca) / kFieldWorldPerCell;
        const double h = sysSunHeightCells(fc.zs);
        d.base = fieldProject(fc, X, Y, 0.0);   // stalk foot on the plane
        d.pos = fieldProject(fc, X, Y, h);      // the item point, camera height
        // tP9SYSDEPTH-1: vendor item+0x2f = the perspective divisor AT THE
        // BODY'S PROJECTED POSITION (0x530b4 out[2] -> 0x53374's divisor ->
        // store 0x1c33f). The body projects at camera height (tSYSZOOM F5:
        // 0x1c404 forces bit-0x10 items' y to the camera plane), so the key
        // is fieldDepth at the LIFTED position — same (X,Y,z) the dot's
        // screen pos came from. WITNESS: this is exactly the quantity that
        // reproduced the three W3 depth words EXACTLY (8012.57/6726.38/
        // 7398.75) with the record triple at z = camera height.
        d.depth = fieldDepth(fc, X, Y, h);
        out.push_back(std::move(d));
    }
    // tP9SYSDEPTH-1 (docs/re/_wip_tP9SYSWITE1.md W11): THE VENDOR DEPTH-SORTS
    // THE SYSTEM-FIELD DISPLAY LIST. Frame pre-pass 0x1d7dc: clears lists
    // (0x1a338 x3 at 0x1d7f1/8, 0x1d803), runs the producer 0x1bfa4, then
    // SORTS list OBJ (win+0x1d36) at 0x1a39c and list B (win+0x253a) at
    // 0x1d823 via generic sort 0x76ec6 (elem 4, median-of-3 quicksort,
    // partition ASCENDING UNDER ITS COMPARATOR 0x770fd). Comparator 0x1a364
    // reads float [item+0x2f]: A>B -> -1 (0x1a386), A<B -> +1 (0x1a38f) =
    // DESCENDING by depth. Renderer 0x1a4f8 walks FORWARD (0x1a850/0x1a868)
    // => FARTHEST PAINTED FIRST = painter's algorithm; the hover hit-test
    // 0x1a3b8 walks BACKWARD (0x1a3da) => nearest wins. The port's painter
    // iterates this vector forward and sysHoverHit iterates it backward, so
    // sorting descending here reproduces BOTH vendor behaviours with the
    // same vector. stable_sort (not the vendor's unstable quicksort) is a
    // named modelling choice: float-depth ties are measure-zero and
    // stability keeps the pins deterministic.
    std::stable_sort(out.begin(), out.end(),
                     [](const OrbitDot& a, const OrbitDot& b) {
                         return a.depth > b.depth;
                     });
    return out;
}

int hitOrbitDot(const std::vector<OrbitDot>& dots, Pt p, int radius) {
    int best = -1;
    long bestD2 = long(radius) * radius;
    for (const auto& d : dots) {
        long dx = d.pos.x - p.x, dy = d.pos.y - p.y;
        long d2 = dx * dx + dy * dy;
        if (d2 <= bestD2) { bestD2 = d2; best = d.planetIndex; }
    }
    return best;
}

// tSYS2-LANES-P (D43 item 4; docs/re/_wip_tSYS2LANES.md F14/F15/F16): one
// dropline per visible lane of `star`. Vendor law (updater 0x1bfa4 kind-3
// arm 0x1c607 + 0x1c7b4 + colour test 0x1c9a7, renderer 0x1a4f8 0x1a525):
// line = stub point -> (stub.x, PLANE, stub.z), pal144 iff stub above the
// plane. Stub = lane DIRECTION at fixed radius (probe4: cached triple =
// unit(B-A)*(25/22|B-A|+2000) EXACT 58/58 — direction exact, radius is the
// G2-seam scale; port radius kLaneStubCells from the probe5 solved streak
// stubs 12.58/13.55 cells). Slot law 0x1d659: direction points from the
// CURRENT star to the far endpoint. Yaw spins the layout (same law as
// systemOrbits). Axis map strategic z -> field height = [UNVERIFIED] G2
// seam, stated explicitly here, never hidden.
std::vector<LaneDrop> systemLaneDrops(const ascend::game::Campaign& camp,
                                      int star, const SysFieldCam& fc) {
    std::vector<LaneDrop> out;
    const auto& g = camp.galaxy();
    if (star < 0 || star >= int(g.stars.size())) return out;
    const auto& cur = g.stars[size_t(star)];
    for (size_t li = 0; li < g.lanes.size(); ++li) {
        const auto& ln = g.lanes[li];
        if (ln.a != star && ln.b != star) continue;
        // Visibility: lane rec+0x20 & viewer mask (F3 56.sav 49/58 witness)
        // = the port's cited lane-visibility law.
        if (!camp.laneVisibleTo(int(li), ascend::game::kPlayer)) continue;
        const int other = ln.a == star ? ln.b : ln.a;
        if (other < 0 || other >= int(g.stars.size())) continue;
        const auto& far = g.stars[size_t(other)];
        double dx = double(far.x) - cur.x, dy = double(far.y) - cur.y,
               dz = double(far.z) - cur.z;
        const double n = std::sqrt(dx * dx + dy * dy + dz * dz);
        if (n < 1e-9) continue;   // degenerate lane: vendor draws nothing
        dx /= n; dy /= n; dz /= n;
        // Yaw spins the LAYOUT (systemOrbits law): rotate the horizontal
        // direction; height component unchanged.
        const double ca = std::cos(fc.yaw), sa = std::sin(fc.yaw);
        const double X = (dx * ca - dy * sa) * kLaneStubCells;
        const double Y = (dx * sa + dy * ca) * kLaneStubCells;
        const double z = dz * kLaneStubCells;
        LaneDrop d;
        d.top = fieldProject(fc, X, Y, z);
        d.foot = fieldProject(fc, X, Y, 0.0);   // 0x1c7b4: y := PLANE
        d.abovePlane = z >= 0.0;                // 0x1c9a7 stub.y - plane >= 0
        d.lane = int(li);
        d.farStar = other;                      // hover text ' to <far star>'
        d.connector = ln.connector;             // tSYS2LANES-7 flag (lane+0x23 bit0)
        out.push_back(std::move(d));
    }
    return out;
}

// tP9-SHIPGONE-3 (docs/re/_wip_tP9SHIPGONE1.md S1/S2/S5g/S5h/S5i): the
// system-field SHIP OBJECTS. Vendor: producer 0x1d39c ship loop 0x1d6a9
// emits one kind-2 item per ship the predicate 0x22304 admits (state 4 with
// parent == the star record; orbited 1/2/3 and lane-transit 5 are ABSENT —
// 13/13 state-4 ships present, the one state-3 orbited ship ABSENT, run
// tP9SHIPGONE-20261222-145312), shape slot = the OWNER's ship library
// (0x1d6f7 WORD[0x6fd60+2*owner], the tSYS2-SHIPART owner-index law), frame =
// hull class byte3 (0x1d6f1), dropline sprite->plane foot with the 0x1a525
// colour gate (measured 13/13: lifted ships pal144, the plane-level ship
// pal114), depth key item+0x2f INTERLEAVED with the planets (one sorted list,
// tP9SYSDEPTH-1). POSITION (tQ11-SHIPARM-PORT, docs/re/_wip_tQ11SHIPARMPORT):
// the ship's OWN record triple posX/posY/posZ (the vendor +0x9e/+0xa2/+0xa6
// — authoritative, _wip_tQ11SHIPARM W1b), projected through the SAME field
// affine as the planets with the triple's y consumed as Yw DIRECTLY: the
// affine's third argument is z-HEIGHT above the plane, and Yw =
// 0.125*zoom - z*160, so the z-arg is (0.125*zoom - posY)/160. The W0 fit
// (_wip_tQ11SHIPARMPORT) reproduces the 3 witness ships' screen px to <=1 px
// and the item+0x2f depth EXACTLY (0.00 delta on 3/3) at the capture camera
// zs = kSysZoomDistanceRecord/7453.4917. The golden-angle scatter it replaces
// (sysShipLayout, band 4.9..13.4, lift 1.4*r) is REFUTED as a law (lift/r is
// NOT constant across the 13 witnesses: 1.262..1.777). Yaw: like
// systemOrbits/systemLaneDrops, the port spins the LAYOUT by fc.yaw (the
// vendor rotates the matrix, win+0x4e46, yaw 0 in the captured basis).
std::vector<SysShipObj> systemShipObjects(const ascend::game::Campaign& camp,
                                          int star, const SysFieldCam& fc) {
    std::vector<SysShipObj> out;
    if (star < 0) return out;
    const auto& fleet = camp.fleet();
    // The record y is Yw (world units at the CURRENT camera zoom scale
    // 160/zoom); fieldProject's z-arg is the HEIGHT ABOVE THE PLANE in cells,
    // and its own Yw term is kFieldPlaneRatio*sysZoomScalar(zs) - z*160, so
    // z = (0.125*zoom - posY)/160 feeds posY through as Yw unchanged. The
    // witness fit pins this exact consumption (depth delta 0.00 on 3/3).
    const double zoom = sysZoomScalar(fc.zs);
    for (size_t i = 0; i < fleet.size(); ++i) {
        const auto& sh = fleet[i];
        if (!sysShipFieldAdmit(sh, star)) continue;  // 0x22304 + 0x1d6bb
        // The record triple is star-local FIELD frame (W3: the affine applies
        // no camera-target subtract to the kind-2 arm and the viewed star
        // projects at the pinhole centre, tQ11PLANETPOS W1/W5). Yaw rotates
        // the horizontal components (x,z) exactly as systemOrbits rotates the
        // planet layout; the y component is the height axis, unchanged.
        const double ca = std::cos(fc.yaw), sa = std::sin(fc.yaw);
        const double X = (double(sh.posX) * ca - double(sh.posZ) * sa) /
                         kFieldWorldPerCell;
        const double Y = (double(sh.posX) * sa + double(sh.posZ) * ca) /
                         kFieldWorldPerCell;
        const double hAbovePlane =
            (kFieldPlaneRatio * zoom - double(sh.posY)) / kFieldWorldPerCell;
        SysShipObj o;
        o.fleetIndex = int(i);
        o.owner = sh.owner;
        o.hullClass = sh.hullClass;
        o.artRec = sysShipArtRec(sh.hullClass);  // 0x1d6f1 frame byte law
        o.pos = fieldProject(fc, X, Y, hAbovePlane);  // the sprite point
        o.foot = fieldProject(fc, X, Y, 0.0);         // 0x1c7b4 plane foot
        o.depth = fieldDepth(fc, X, Y, hAbovePlane);  // item+0x2f analog
        o.abovePlane = o.foot.y > o.pos.y;            // the [item+0x1f] gate
        out.push_back(o);
    }
    // The vendor sorts the ONE display list DESCENDING by depth (0x1a39c
    // comparator 0x1a364, tP9SYSDEPTH-1); the painter walks forward =
    // farthest first. Same stable_sort choice as systemOrbits.
    std::stable_sort(out.begin(), out.end(),
                     [](const SysShipObj& a, const SysShipObj& b) {
                         return a.depth > b.depth;
                     });
    return out;
}

// tP10-SHIPORDER (docs/re/_wip_tP10SHIPORDER.md F2/F3/F5.2): the port's
// stand-in for the vendor's clip hit test. The vendor resolves a click to a
// CLIP (clip rebuild 0x1d39c stamps kind 2 per kind-4 ship at 0x1d6e6 with
// the record at [clip+1]; the click road 0x1b070 -> 0x1b91c -> 0x1b9f6 tests
// the kind), and the clip's pixel geometry is the uncited residue (t296 S6).
// The port hits the NEAREST ship sprite point within kSysHoverFallbackRadius,
// the same fallback radius the measured hover law already uses
// (kSysHoverFallbackRadius, tSYS2-HOVER), with hitOrbitDot's tie-break.
int sysShipHit(const std::vector<SysShipObj>& objs, Pt p, int radius) {
    int best = -1;
    long bestD2 = long(radius) * radius;
    for (size_t i = 0; i < objs.size(); i++) {
        const long dx = objs[i].pos.x - p.x, dy = objs[i].pos.y - p.y;
        const long d2 = dx * dx + dy * dy;
        if (d2 <= bestD2) { bestD2 = d2; best = int(i); }
    }
    return best;
}

// tSYS2-HOVER-PORT (D44 item 4; docs/re/_wip_tSYS2HOVER.md F1..F9). The
// vendor hit-tests the PAINTED display list BACKWARD (fn 0x1a3b8, 0x1a3da
// `dec edi; sub esi,4` — last-drawn/topmost wins), RECT arm inclusive
// (0x1a44c..0x1a4e3: scale*bbox + projected point). The system-field builder
// 0x1d39c emits kinds 0 sun / 1 planet / 3 lane / 2 ship / 4 decor — ALL
// RECT-arm (the kind-5 circle arm 0x1a433 belongs to the OTHER two hover
// lists, F7), so the port maps "topmost wins" onto its own paint order:
// the ui.cpp field painter draws lanes, then the sun, then the planets
// (ui.cpp 4704/4719/4750 at landing time), so reverse-paint priority is
// PLANETS (last-drawn first) > SUN > LANES.
SysHover sysHoverHit(const std::vector<OrbitDot>& dots,
                     const std::vector<SysHoverArt>& arts, double artScale,
                     Pt sun, const std::vector<LaneDrop>& lanes, Pt p,
                     const SysHoverArt& laneArt, double laneScale,
                     const SysHoverArt& sunArt, double sunScale) {
    SysHover none;  // kind None: the vendor no-hover case draws NO text
                    // (0x1d984 `jmp 0x1d9e8` skips the staging tail).
    // PLANETS, last-painted first (0x1a3da backward iteration).
    for (size_t i = dots.size(); i-- > 0;) {
        const auto& d = dots[i];
        const SysHoverArt a = i < arts.size() ? arts[i] : SysHoverArt{};
        if (a.w > 0 && a.h > 0 && artScale > 0.0) {
            // The DRAWN sprite bbox (blitShapeScaleF's own dst law:
            // pos + round(scale*left/top), size round(scale*W/H)); the
            // vendor RECT arm is INCLUSIVE both ends (0x1a44c..0x1a4e3
            // skips only ja/jb strict-outs).
            const int x0 = d.pos.x + int(std::lround(artScale * a.left));
            const int y0 = d.pos.y + int(std::lround(artScale * a.top));
            const int x1 = x0 + int(std::lround(artScale * a.w)) - 1;
            const int y1 = y0 + int(std::lround(artScale * a.h)) - 1;
            if (p.x >= x0 && p.x <= x1 && p.y >= y0 && p.y <= y1)
                return SysHover{SysHoverKind::Planet, d.planetIndex,
                                d.colonised, -1};
            continue;
        }
        // NO SPRITE fallback (artRec < 0 / lib empty — the vendor's 0xffff
        // no-art slot skips the blit 0x1a5a3; the port keeps the disc). The
        // radius-9 circle is DECLARED, not cited: sqrt(0x50)=8.94 is the
        // kind-5 arm of the OTHER two hover lists (F7), not this list's law.
        const long dx = long(d.pos.x) - p.x, dy = long(d.pos.y) - p.y;
        if (dx * dx + dy * dy <=
            long(kSysHoverFallbackRadius) * kSysHoverFallbackRadius)
            return SysHover{SysHoverKind::Planet, d.planetIndex, d.colonised,
                            -1};
    }
    // SUN: the DRAWN sun shape (drawn shape = hit shape law; the vendor sun
    // item is RECT-arm like every system-field kind, F7). tP10-SUNSIZE: the
    // sun now draws as the suns.shp sprite (docs/re/_wip_tP10SUNSIZE.md F6),
    // so when sunArt is supplied the hit rect is scale*bbox about the
    // projected sun point, inclusive — the same RECT arm as the planets
    // (0x1a44c..0x1a4e3). Without sunArt (no suns.shp) the fallback is the
    // port's drawn glow disc (radius 9, the measured 18x19 disc).
    if (sunArt.w > 0 && sunArt.h > 0) {
        const double ss = sunScale > 0.0 ? sunScale : artScale;
        const int x0 = sun.x + int(std::lround(ss * sunArt.left));
        const int y0 = sun.y + int(std::lround(ss * sunArt.top));
        const int x1 = x0 + int(std::lround(ss * sunArt.w)) - 1;
        const int y1 = y0 + int(std::lround(ss * sunArt.h)) - 1;
        if (p.x >= x0 && p.x <= x1 && p.y >= y0 && p.y <= y1)
            return SysHover{SysHoverKind::Sun, -1, false, -1};
    } else if (std::abs(p.x - sun.x) <= 9 && std::abs(p.y - sun.y) <= 9)
        return SysHover{SysHoverKind::Sun, -1, false, -1};
    // LANES. TWO regimes, and the vendor's is the SPRITE RECT:
    //  (a) laneArt supplied (lanes.shp loaded) -> the vendor RECT arm
    //      0x1a44c..0x1a4e3: hit rect = scale*bbox + the item's projected
    //      point, INCLUSIVE on all four inequalities, and the projected point
    //      of a kind-3 lane item IS its stub point (item+0x25/+0x27, F14/F20)
    //      = LaneDrop::top. With the measured rec-0 bbox (L-59 T-59 W118
    //      H118, F22) at the measured scale 0.2457 that is a 29x29 box
    //      CENTRED on the marker the player can see (F24: the sprite is drawn
    //      centred on the stub, its bottom row abutting the dropline's first
    //      pixel). The DROPLINE ITSELF is not a hit target: the renderer's
    //      kind-3 arm (0x1a6d8) pushes ONLY the sprite into the display list
    //      the hit test walks (0x1bdb4 -> 0x1a3b8), and the line is drawn by
    //      the updater 0x1c7b4, which adds no list entry — so D44 item 5's
    //      "nothing at the end of the lines to click on" is fixed by DRAWING
    //      the marker, and the click area comes from the same rect law.
    //  (b) no lanes.shp (data-less harness) -> the DECLARED +-4 px band on the
    //      segment (SEAM H1), kept so the lane stays reachable without art.
    for (size_t i = lanes.size(); i-- > 0;) {
        const LaneDrop& l = lanes[i];
        if (laneArt.w > 0 && laneArt.h > 0 && laneScale > 0.0) {
            const int x0 = l.top.x + int(std::lround(laneScale * laneArt.left));
            const int y0 = l.top.y + int(std::lround(laneScale * laneArt.top));
            const int x1 = x0 + int(std::lround(laneScale * laneArt.w)) - 1;
            const int y1 = y0 + int(std::lround(laneScale * laneArt.h)) - 1;
            if (p.x >= x0 && p.x <= x1 && p.y >= y0 && p.y <= y1)
                return SysHover{SysHoverKind::Lane, l.lane, false, l.farStar};
            continue;
        }
        const double vx = double(l.foot.x) - l.top.x,
                     vy = double(l.foot.y) - l.top.y;
        const double wx = double(p.x) - l.top.x, wy = double(p.y) - l.top.y;
        const double len2 = vx * vx + vy * vy;
        double t = len2 > 0.0 ? (wx * vx + wy * vy) / len2 : 0.0;
        if (t < 0.0) t = 0.0;
        if (t > 1.0) t = 1.0;
        const double px = wx - t * vx, py = wy - t * vy;
        if (px * px + py * py <=
            double(kSysLaneHoverHalfWidth) * kSysLaneHoverHalfWidth)
            return SysHover{SysHoverKind::Lane, l.lane, false, l.farStar};
    }
    return none;
}

// tSYS2-HOVER-PORT TEXT LAW (fn 0x1d7dc kind table 0x1d840; strings are
// static.txt ids 3/4/5/8/9/10 verbatim — extracted/ascend00/static.txt
// :22/25/28/37/40/43; getter law aicode.md S2h). Ink: default 0xf3 white
// (0x1de3b before the kind jmp); ONLY the owned-planet arm overrides to
// 0x13+4*T18[owner] (0x1dbf5..0x1dc13) — T18 run-random (t9M), port keeps
// the census-stable race-0 value 0x13 (the sysHeaderNameInk law).
SysHoverText sysHoverText(const ascend::game::Campaign& camp, int star,
                          const SysHover& hit, const std::string& ownerName) {
    SysHoverText t;
    const auto& g = camp.galaxy();
    if (star < 0 || star >= int(g.stars.size())) return t;  // no text
    const auto& s = g.stars[size_t(star)];
    switch (hit.kind) {
        case SysHoverKind::Sun:
            // getter(3) 'Sun %s' with the STAR name [obj+1]->name+0x1c
            // (0x1d989 arm); ink stays the 0xf3 default (F8: sprintf
            // preserves EDX, 0x76c7a/0x76ca5 push/pop).
            t.line1 = "Sun " + s.name;
            t.inkPal = 0xf3;
            return t;
        case SysHoverKind::Planet: {
            // getter(4) 'Planet %s' with the PLANET record name (+0x24).
            if (hit.index < 0 || hit.index >= int(s.planets.size()))
                return t;  // no record -> no text (never invent one)
            t.line1 = "Planet " + s.planets[size_t(hit.index)].name;
            if (hit.owned) {
                // Owner byte != 0xff -> append getter(5) '\nOwned by %s'
                // (0x1db76 cmp/je tail: UNOWNED DRAWS NO SECOND LINE — the
                // 'Planet Highbeam II' witness) and take the team ink
                // 0x13+4*T18[owner] (census race-0 = 0x13, t9M).
                t.line2 = "Owned by " +
                          (ownerName.empty() ? std::string("Player")
                                             : ownerName);
                t.inkPal = 0x13;
            } else {
                t.inkPal = 0xf3;
            }
            return t;
        }
        case SysHoverKind::Lane: {
            // getter(8) 'Star Lane' (0x1dd09), OVERWRITTEN by getter(9)
            // 'Red Link' when lane+0x23 bit0 is set (0x1dd33 test / 0x1dd45
            // overwrite; docs/re/_wip_tSYS2HOVER.md F4 full law). The flag
            // now HAS a port model field (tSYS2LANES-7: Lane::connector, the
            // connector-provenance bit closed at measurement
            // _wip_tSYS2LANES6 F3/F4) — seam H4 CLOSED: the flag is not
            // ship-in-lane activity (REFUTED, tSYS2LANES-5 census) but the
            // permanent inter-cluster-connector mark, and the port sets it
            // at map build.
            t.line1 = (hit.index >= 0 &&
                       hit.index < int(g.lanes.size()) &&
                       g.lanes[size_t(hit.index)].connector)
                          ? "Red Link"
                          : "Star Lane";
            // The ' to <star>' appendage (getter(10) ' to ' + endpoint
            // name, 0x1dda0/0x1ddd5) draws ONLY when the CHOSEN endpoint
            // star is visible to the viewer: gate 0x1dd9a tests
            // BYTE[endpoint+0x17] & (1<<viewer); +0x17 is the starSelVis_
            // twin (OQ-026 mask map) -> starSelectableBy. The gate skips
            // ONLY the appendage — the name still draws (F6).
            if (hit.farStar >= 0 &&
                hit.farStar < int(g.stars.size()) &&
                camp.starSelectableBy(hit.farStar, ascend::game::kPlayer))
                t.line1 += " to " + g.stars[size_t(hit.farStar)].name;
            t.inkPal = 0xf3;
            return t;
        }
        case SysHoverKind::None:
            break;
    }
    return t;  // no hover -> empty text (the vendor skips the staging)
}

// tSYS2-BG (D43 item 6; docs/re/_wip_tSYS2BG.md F1..F14). The vendor
// background star-field pass fn 0x1e698, ported per the measured law:
// every OTHER galaxy star, rotated (star - current) by the camera yaw,
// projected as PURE RATIOS (the camera-position subtract 0x53324 that the
// object pass inserts is ABSENT here — F13), classed by camera-space range
// (rotation-invariant |rel|: thresholds 220/440/660 strategic units, F4),
// sprite = 4*type + class (F4/F7 = the cos_star.shp 13x4 dot grid), culled
// at rotated-depth <= 0 (0x1e900) and outside BatModeWnd (0x5caac clip).
// fc.zs (zoom) is DELIBERATELY UNUSED: the pass body reads the yaw pair
// 0x4f20/0x4f22 and NEVER the zoom scalars 0x4f16/0x4f1a (F5, grep-proof).
std::vector<BgStar> systemBackground(const ascend::game::Campaign& camp,
                                     int star, const SysFieldCam& fc) {
    std::vector<BgStar> out;
    const auto& g = camp.galaxy();
    if (star < 0 || star >= int(g.stars.size())) return out;
    const auto& cur = g.stars[size_t(star)];
    // The port gauge's trig constants (fieldProject's 30-deg gauge, F8/S7;
    // seam BG-3: the vendor axis map for the star triple is the open G2
    // seam — the port uses its established x,y = plane, z = height map).
    // F15 (caught by test bgstars_law_tsys2bg): LITERAL-PINHOLE FORM with
    // the vendor's SINGLE focal operand (F2: both passes call 0x53374 with
    // the ONE scale arg [win+0x4e6e], no writer — seam BG-2). Port gauge:
    // the SAME 30-deg tilt as fieldProject (camera tilted 30 deg below
    // horizontal, up = (0, sin30, cos30)); f = B*s0 = 766.7 px (the fitted
    // spine focal, seam BG-2); principal row Hc = H + f*tan30 = 438.2 ANCHORS
    // THE HORIZON (plane-parallel direction, elevation 0) AT THE OBJECT
    // GAUGE'S HORIZON ROW H = -4.5 (tSYSSCR-2 fan-law zero crossing): row =
    // Hc - f*tan(e+30) gives row -4.5 at e=0. SCREEN Y IS DOWN-POSITIVE and
    // the vertical numerator is +(r.up) with up = (0, sin t, cos t), so the
    // row is Hc MINUS f*(r.up)/(r.view): stars at elevation e in
    // (-32.5, +29.3) deg land inside BatModeWnd (rows 7..472); in-plane
    // stars sit AT the horizon row (off-window top — a camera at plane
    // height sees every in-plane direction at its horizon). F14's sign was
    // inverted (its field came out empty in the fixture test); its
    // two-focal form contradicted the vendor's one-operand law.
    // THE MEASURED PROJECTION TRIPLE (tSYS2FOCAL-1 F1/F7/F8, supersedes the
    // fitted F16 gauge f = B*s0 = 766.7 / tilt 30 deg / Hc 438.2):
    //   FOCAL  [win+0x4e6e] = 726.2952271, measured in 639/786 saves and
    //     present in all 7 TSV blobs of ascend02.cob, where it is BIT-EXACTLY
    //     float32(229 / tan(35.0deg/2)) — 229 = half the BatModeWnd width
    //     (rect 7,7..465,472) and 35.0 = the float immediately before it in
    //     the record. The vendor's focal is a VIEWPORT FOV constant, not a
    //     fitted gauge; the port's B*s0 is f/cos(tilt) (766.7293 *
    //     cos(atan(1/3)) = 727.38, 0.15% off the measured 726.2952), which is
    //     why the plane-projected fit could not tell them apart.
    //   PRINCIPAL POINT = the rect centre: 0x53374 adds sar16([win+0x4f20]) =
    //     229 and sar16([win+0x4f22]) = 232 to the rounded ratios, both passes
    //     (bg 0x1e936/0x1e92b, object 0x1e275/0x1e26b), so screen = rect origin
    //     + (229, 232) = (236, 239).
    //   TILT atan(1/3) = 18.434949 deg, NOT 30. The window block's own camera
    //     direction [win+0x4f02/06/0a] = (0, 0.3162277, 0.9486833), |v| =
    //     1.0000000, atan2 = 18.434948 deg, and the same (3,1)/sqrt(10) pair
    //     ships in the COB camera record at the same relative offsets
    //     (rotation pair 0.948683/-0.316228 at [win+0x4e56..0x4e6a]).
    // CROSS-CHECK (independent of all three): with this triple the horizon row
    //     is 239 - f*tan(atan(1/3)) = -3.10, against the horizon the t338
    //     capture FIT produced from grid pixels on its own, H = -4.50
    //     (_wip_tSYSSCR2.md F9, 27/27 ladder rows exact) — 1.4 px. The old
    //     triple agreed only by construction (Hc was DEFINED as H + f*tan30).
    // Seam BG-3 (the vendor's axis map for the star triple) is unchanged: the
    // port still uses x,y = plane, z = height (the systemLaneDrops convention).
    constexpr double kSinTh = 0.31622776601683794;  // 1/sqrt(10), [win+0x4f06]
    constexpr double kCosTh = 0.9486832980505138;   // 3/sqrt(10), [win+0x4f0a]
    constexpr double kFocal = 726.2952271;          // [win+0x4e6e]
    const double centreCol = double(kBatModeWnd.x0) + 229.0;  // [win+0x4f20]
    const double centreRow = double(kBatModeWnd.y0) + 232.0;  // [win+0x4f22]
    const double focal = kFocal;
    const double ca = std::cos(fc.yaw), sa = std::sin(fc.yaw);
    for (size_t si = 0; si < g.stars.size(); ++si) {
        if (int(si) == star) continue;  // 0x53018 all-zero cull: the current
                                        // star (the sun) is never in its own
                                        // background field (250/250 probe2).
                                        // MUTATION NOTE: removing this cull
                                        // is EQUIVALENT in the port (the
                                        // zero vector fails the depth>0 gate
                                        // anyway) — the pin below therefore
                                        // guards the DEPTH gate too.
        const auto& s = g.stars[si];
        const double dx = double(s.x) - cur.x, dy = double(s.y) - cur.y,
                   dz = double(s.z) - cur.z;
        // RANGE CLASS (0x1e959..0x1e9c8): d = |rel| (rotation-invariant),
        // v = round(d - 440): v>220 -> 0, 0<v<=220 -> 1, -220<v<=0 -> 2,
        // v<=-220 -> 3 (F4 ladder; probe2: all four classes live).
        const double d = std::sqrt(dx * dx + dy * dy + dz * dz);
        const long v = std::lround(d - 440.0);
        const int cls = v > 220 ? 0 : (v > 0 ? 1 : (v > -220 ? 2 : 3));
        // CAMERA ROTATION (0x530b4, pure 3x3 no translation): yaw about the
        // vertical, same convention as systemOrbits/systemLaneDrops.
        const double Xp = dx * ca - dy * sa;
        const double Yp = dx * sa + dy * ca;
        // Pinhole WITHOUT camera standoff (F13/F15): both screen axes are
        // PURE RATIOS, so the strategic-unit scale cancels and ZOOM CANNOT
        // ENTER (D43-6). Camera at the current star tilted 30 deg below
        // horizontal: depth = r.view (view = (0, cos t, -sin t)), vertical
        // numerator r.up (up = (0, sin t, cos t)); row = Hc - f*up/depth
        // (screen y DOWN-positive, F15 — F14's sign was inverted).
        const double depth = Yp * kCosTh - dz * kSinTh;
        if (depth <= 1e-9) continue;    // 0x1e900: draw only if z > 0
        const double up = Yp * kSinTh + dz * kCosTh;
        const double px = centreCol + focal * Xp / depth;
        const double py = centreRow - focal * up / depth;
        const int ix = int(std::lround(px)), iy = int(std::lround(py));
        // Window clip (0x5caac clips per-record to the window rect).
        if (ix < kBatModeWnd.x0 || ix > kBatModeWnd.x1 ||
            iy < kBatModeWnd.y0 || iy > kBatModeWnd.y1)
            continue;
        BgStar b;
        b.pos = Pt{ix, iy};
        b.starIdx = int(si);
        b.type = s.type;
        b.cls = cls;
        b.rec = 4 * s.type + cls;       // 0x1e97b + 0x1e786 (t200 law)
        b.blips = !(b.rec >= 40 && b.rec <= 51);  // dims-zero records
        out.push_back(b);               // (types 10..12) blit NOTHING
    }
    return out;
}

// tSYS2-BG2 (D44 item 7; docs/re/_wip_tSYS2BG2.md F1..F14) THE BACKGROUND
// GALAXY/NEBULA RING. Header law in sysview.h (the vendor kind-4 item
// producer 0x1d730, the world-origin projection 0x1c299, the append-to-list-A
// layer order 0x1d893, the scale-1.0 write 0x1c349, and the measured table
// shape law: n=9, radius EXACTLY 1000 in the plane pair, integer-degree
// azimuth, integer height, DESCENDING azimuth order, record index == row).
// The port draws its OWN ring from the scenario seed (seam BG2-A: the vendor's
// per-scenario RNG law is unpinnable from two observed tables); the SHAPE law,
// radius, elevation band, axis map, rotation behaviour, layer order and record
// choice are the measured vendor law.
std::array<NebulaRingRow, 9> nebulaRingTable(unsigned seed) {
    // FUN_0007824f verbatim: s = s*0x41C64E6D + 0x3039; out = (s>>16)&0x7fff.
    uint32_t s = seed;
    auto vrand = [&s]() {
        s = s * 0x41C64E6Du + 0x3039u;
        return int((s >> 16) & 0x7fffu);
    };
    const int q1 = 360 / kBgNebulaCount;        // 0x2277d: 360/n = 40
    const int step = (3 * q1) / 4;              // 0x22794 sar 2: jitter modulus
    const int offset = step / 2;                // 0x227a2 sar 1
    std::array<NebulaRingRow, 9> out{};
    for (int i = 0; i < kBgNebulaCount; ++i) {
        const int az = q1 * i + (vrand() % step) - offset;   // 0x227e1/227e9/227eb
        out[size_t(i)].azDeg = ((az % 360) + 360) % 360;
        out[size_t(i)].height = vrand() % kBgNebulaHeightSpan;  // 0x22816/0x2281a
    }
    return out;
}

std::vector<SysNebula> systemNebulae(unsigned seed, const SysFieldCam& fc) {
    std::vector<SysNebula> out;
    // The ring: kBgNebulaCount integer azimuths drawn WITHOUT replacement from
    // 0..359 (the measured tables are distinct-degree sets: A
    // 355,331,268,242,193,148,122,95,27 / B 349,335,286,252,212,164,133,90,50),
    // each with an integer height in the OBSERVED band [0, 597] (tSYS2-BG2 F3
    // saw 52..588 from two tables; the 40-table census of
    // docs/re/_wip_tSYSVIEWBANK1.md F8 measures 0..597 across 360 vendor
    // records), then
    // sorted DESCENDING by azimuth (F3: both observed tables are strictly
    // descending, 1/9! each -- the sort is the law). LCG form = the project's
    // standing FUN_0007824f form (s = s*0x41C64E6D + 0x3039; out =
    // (s>>16)&0x7fff, the same form speciesRosterDraw cites); the salt is an
    // isolated-stream salt per the kRosterStreamSalt/homeLcg_ precedent and is
    // itself a named non-port (seam BG2-A).
    // tNEBRNG-1 REPLACES the reject-and-sort ring with the vendor generator
    // (0x22728, transcribed in docs/re/_wip_tNEBRNG1.md F1 and replay-verified
    // against all 40 banked tables in F2: 720/720 azimuth+height checks exact).
    // The vendor does NOT draw distinct azimuths and sort them: it walks
    // i = 0..n-1 with a fixed stride of 360/n and jitters each by rand()%STEP:
    //     az_i = 360/n * i + (rand() % STEP) - STEP/2      (STEP = 3*floor(360/n)/4)
    //     h_i  = rand() % 600
    // so the ring is quasi-regular (stride 40 deg +- 15 deg jitter, measured
    // gaps 14..68 deg over 320 gaps) and the ROW ORDER IS THE GENERATION ORDER
    // -- which is why the census saw the azimuths monotonic (its atan2(z,x)
    // convention runs opposite to the generator's, so "descending" there is
    // "ascending by i" here). No sort.
    //
    // The port's `a` below is the NEGATION of the generator's azimuth (the
    // vendor stores slot+1 = 1000*cos(az), slot+9 = -1000*sin(az); the port's
    // axis map F13 feeds x = slot0, y = slot2, hence x = R cos(-az),
    // y = R sin(-az)). Negating here keeps the projector below untouched.
    //
    // SEED: the vendor seeds the LCG from the DOS CLOCK (0x213fc/0x59aa9 call
    // srand(0x7821c()) = MSVC time()) or restores it from a saved value
    // (0x21490, 0x54f0d), then advances it through every other rand() caller
    // before the map builder reaches 0x22728 -- so the vendor's ring is NOT a
    // function of the scenario id. The port has no clock-seeded global stream,
    // so it seeds the LCG from the scenario seed directly. That is a named
    // non-port (seam BG2-A narrows to the SEED ONLY: the law is measured).
    const auto ring = nebulaRingTable(seed);
    int azs[kBgNebulaCount];
    int hs[kBgNebulaCount];
    for (int i = 0; i < kBgNebulaCount; ++i) {
        // The vendor stores slot0 = R*cos(az), slot2 = -R*sin(az) (0x5324c
        // rotate-about-y of (1000,300,0)); the port's axis map F13 feeds the
        // projector x = slot0, y = slot2, so its angle is -az.
        azs[i] = (360 - ring[i].azDeg) % 360;
        hs[i] = ring[i].height;
    }
    // THE GAUGE: identical to systemBackground's F16 form (the vendor feeds
    // BOTH the star pass 0x1e698 and the kind-4 pass 0x1c2c9/0x1c30d to the
    // SAME pinhole 0x53374 with the SAME single focal operand [win+0x4e6e] --
    // F2 -- so there is exactly ONE gauge, already pinned by
    // bgstars_law_tsys2bg). AXIS MAP F13: the ring triple is
    // (plane_a, HEIGHT, plane_b) in vendor slot order (+1,+5,+9); the port's
    // projector takes (x, y = plane, z = height), so the port feeds
    // x = slot0, y = slot2, z = -slot1 (slot1 POSITIVE = DEPRESSED below the
    // plane level: that reading puts all 9 measured records inside the pinned
    // visible elevation band -32.5..-0.65 deg; the opposite reading puts all
    // 9 off-window forever, contradicted by the vendor capture -- F13).
    // NO current-star subtract (0x1c299 feeds the triple RAW, unlike the
    // object path 0x1c43d): the ring is world-anchored.
    // GAUGE UPDATED tSYS2FOCAL-1: the measured triple replaces the fitted F16
    // one (focal 726.2952271 = float32(229/tan(17.5deg)) from the vendor
    // record; principal point = rect origin + (229,232) = (236,239) per the
    // 0x53374 centre-adds; tilt atan(1/3) = 18.4349 deg from the window's own
    // camera vector [win+0x4f02/06/0a]). See systemBackground above for the
    // full citations.
    constexpr double kSinTh = 0.31622776601683794;  // 1/sqrt(10), [win+0x4f06]
    constexpr double kCosTh = 0.9486832980505138;   // 3/sqrt(10), [win+0x4f0a]
    constexpr double kFocal = 726.2952271;          // [win+0x4e6e]
    constexpr double kDeg = 3.14159265358979313 / 180.0;
    const double focal = kFocal;
    const double centreCol = double(kBatModeWnd.x0) + 229.0;  // [win+0x4f20]
    const double centreRow = double(kBatModeWnd.y0) + 232.0;  // [win+0x4f22]
    const double ca = std::cos(fc.yaw), sa = std::sin(fc.yaw);
    for (int i = 0; i < kBgNebulaCount; ++i) {
        const double a = double(azs[i]) * kDeg;
        const double x = kBgNebulaRadius * std::cos(a);   // vendor slot 0
        const double y = kBgNebulaRadius * std::sin(a);   // vendor slot 2
        const double z = -double(hs[i]);                  // vendor slot 1, neg
        const double Xp = x * ca - y * sa;
        const double Yp = x * sa + y * ca;
        const double depth = Yp * kCosTh - z * kSinTh;
        if (depth <= 1e-9) continue;    // 0x1c2da: draw only if rotated z > 0
        const double up = Yp * kSinTh + z * kCosTh;
        const double px = centreCol + focal * Xp / depth;
        const double py = centreRow - focal * up / depth;
        const int ix = int(std::lround(px)), iy = int(std::lround(py));
        // The vendor CLIPS per-record to the window (0x5caac); it does NOT
        // cull off-window positions (the item is appended to list A
        // regardless -- 0x1c350), so a partly-visible nebula draws partly.
        // The port clips via the SDL clip rect at the draw site; here keep
        // anything whose ANCHOR is within one record box of the window
        // (a generous +-96 px: the largest nebulae.shp record is 64x73, and
        // the anchor is the record's CENTRE -- hotspot (-29,-35) of a
        // 72x63 box, library metadata slot N).
        if (ix < kBatModeWnd.x0 - 96 || ix > kBatModeWnd.x1 + 96 ||
            iy < kBatModeWnd.y0 - 96 || iy > kBatModeWnd.y1 + 96)
            continue;
        SysNebula nb;
        nb.pos = Pt{ix, iy};
        nb.rec = i;                 // F3: record byte 0 == the row index
        nb.tableIdx = i;
        nb.depth = depth;
        out.push_back(nb);
    }
    return out;
}

// tSYS2-A (D43 item 2): row band hit inside BatListWnd — see sysview.h for
// the witness citations (band i = [142+84i, 142+84(i+1)); witness clicks
// (543,250)/(543,268) both land in band 1 = the row-1 record in both the
// CRELL and VEGA debugger runs).
int sysRowHit(Pt p) {
    if (p.x < kBatListWnd.x0 + 1 || p.x > kBatListWnd.x1) return -1;
    if (p.y < kBatListWnd.y0 || p.y >= kBatListWnd.y1) return -1;
    return (p.y - kBatListWnd.y0) / kSysRowPitch;
}

// tSYSSCR-7c (docs/re/_wip_tSYSSCR7.md F15/F17): the canvas-anchor point in
// SCREEN coords. Surface rect origin (474,7) + scale*canvas-anchor(75,75) =
// (489,22) surface (the b2-measured core pixel of the Vega rec11 disc lands
// there: content top-left (480,13) + round(0.2*37), round(0.2*10)), plus the
// F12 surface->screen offset (+2,+7).
Pt sysSunDiscAnchor() {
    const int ax = kSysSunRectX0 + int(kSysSunScale * kSysSunCanvasAnchor + 0.5);
    const int ay = kSysSunRectY0 + int(kSysSunScale * kSysSunCanvasAnchor + 0.5);
    return Pt{ax + kSysSunScreenDx, ay + kSysSunScreenDy};
}

// tSYSSCR-9 (F46 LOOP A/B population law, live-confirmed 2/2 at the CRELL
// entry t9G: ship-mode setter idx0 THEN planet rows; the vendor list is
// [own ships..., own-race planets...]). Port data path = the t256c GAP-ROW-16
// seam: a fleet entry with from==star && owner==kPlayer is the port's only
// representation of "own ship at this star" (ShipInTransit is the entire
// ship state; the vendor's kind-4 at-station records have no richer port
// analogue — named seam, never stubbed with invented per-ship state).
std::vector<SysRow> systemRowList(const ascend::game::Campaign& camp,
                                  int star) {
    std::vector<SysRow> out;
    const auto& g = camp.galaxy();
    if (star < 0 || star >= int(g.stars.size())) return out;
    // LOOP A (0x167cb): own ships at the star, insert order first. tSHIP-ORBIT
    // (D43, docs/re/_wip_tSHIPORBIT.md W1.4): the vendor clip builder 0x1d6bb
    // admits ONLY kind-4 (in-system) ships (`cmp BYTE [ship+0x58],0x4; jne
    // skip`, entry kind := 2 @0x1d6e6) — an ORBITING (kind-3) ship is
    // structurally ABSENT from the system object list. The port enforces the
    // filter BY CONSTRUCTION: fleet_ holds only kind-4/5 analogs (in-system
    // or in-transit); orbiting records live in Campaign::orbiters() and are
    // never iterated here. A ship that LEAVES orbit (shipLeaveOrbit, the
    // 0x22127 kind 3->4 + parent-repoint law) enters fleet_ and appears.
    for (size_t fi = 0; fi < camp.fleet().size(); ++fi) {
        const auto& sh = camp.fleet()[fi];
        if (sh.owner == ascend::game::kPlayer && sh.from == star)
            out.push_back(SysRow{true, sh.owner, -1, sh.birthTurn,
                                 sh.hullClass, int(fi)});
    }
    // LOOP B (0x1683f): the star's own-race planets in planet order. The
    // port models ONE colonised world per star (t406), owned iff
    // starOwner(star) == player. tSYSSCR-16: the record is the star's
    // COLONISED orbit (drawn home orbit 0x239af on the home star, else 0).
    if (camp.starOwner(star) == ascend::game::kPlayer) {
        const int oi = camp.colonisedOrbit(star);
        const auto& pls = g.stars[size_t(star)].planets;
        if (oi >= 0 && oi < int(pls.size()))
            out.push_back(SysRow{false, 0, oi});
    }
    return out;
}

// tP10-OTHERITEMS (docs/re/_wip_tP10OTHERITEMS.md F3/F4/F9) — the mode-4 arm
// 0x16c17 of the ONE list painter fn 0x16754 (jump-table slot 4 at code
// 0x1d5b94+4*4; the mode byte [win+0xb9] is set by the Other^Items button
// arm 0x158f3). Verbatim diff vs mode 1 (F4): LOOP A keeps ships whose
// owner != actor (`je next` at 0x16c70 vs mode 1's `jne next`), LOOP B keeps
// planets whose owner byte != actor (0x16cbc). The LOOP-B SOURCE is the
// star's FULL planet array [[core]+0x46+4i] count [core+0x5a] — measured
// (F9, save 59.sav) to hold EVERY orbit incl. UNCOLONISED ones (owner byte
// 0xFF): Highbeam [FF,FF,FF,2,FF] yields 5 mode-4 rows, Stavern [FF] yields
// 1. Insert calls, row order (ships then planets) and the row-mode word
// encoding are mode-IDENTICAL (F4), so sysRowIsShip's sign law is unchanged.
// PORT MODEL (named seam, F9 agreement table 17/18): the port models ONE
// colonised orbit per star (t406), so the port's per-planet owner is
// starOwner(star) at colonisedOrbit(star) and -1 (vendor 0xFF) elsewhere;
// multi-colony foreign stars collapse to the single-colony model.
std::vector<SysRow> systemRowListOther(const ascend::game::Campaign& camp,
                                       int star, int viewer) {
    std::vector<SysRow> out;
    const auto& g = camp.galaxy();
    if (star < 0 || star >= int(g.stars.size())) return out;
    // LOOP A (0x16c36): 0x22304 same-system scan minus owner==actor. The
    // port's kind-4 analog is fleet_ (systemRowList's t256c seam applies
    // unchanged); the mode-4 arm has NO owner>=7 name leg (F4: mode 1's
    // 0x167e2 leg is absent here).
    for (size_t fi = 0; fi < camp.fleet().size(); ++fi) {
        const auto& sh = camp.fleet()[fi];
        if (sh.owner != viewer && sh.from == star)
            out.push_back(SysRow{true, sh.owner, -1, sh.birthTurn,
                                 sh.hullClass, int(fi)});
    }
    // LOOP B (0x16ca0): every orbit of the viewed star except the viewer's.
    const int so = camp.starOwner(star);
    const int colony = (so >= 0) ? camp.colonisedOrbit(star) : -1;
    const auto& pls = g.stars[size_t(star)].planets;
    for (int i = 0; i < int(pls.size()); ++i) {
        const int owner = (i == colony) ? so : -1;  // -1 = vendor 0xFF
        if (owner == viewer) continue;              // 0x16cbc je next
        SysRow r;
        r.ship = false;
        r.planetIndex = i;
        r.planetOwner = owner;
        out.push_back(r);
    }
    return out;
}

}  // namespace ascend::ui
