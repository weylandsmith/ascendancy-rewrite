// SPDX-License-Identifier: GPL-3.0-or-later

// t410 SYSTEM VIEW + SCREEN STACK — see sysview.h for the citations. Pure
// data + math (no SDL), compiled into run_tests (statuslist.cpp precedent).
// Working notes: docs/re/_wip_t410.md.
#include "ui/sysview.h"

#include <cmath>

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
    {"TOGGRID",      {557, 403, 587, 433}, 74,  0},
    {"BATROTLEFT",   {479, 403, 493, 433}, 50,  1},
    {"BATROTRIGHT",  {494, 403, 509, 433}, 51,  2},
    {"BATZOOMIN",    {518, 403, 548, 418}, 54,  3},
    {"BATZOOMOUT",   {518, 419, 548, 433}, 55,  4},
    {"RECENTER",     {596, 442, 626, 472}, 71,  5},
    {"TOGELEV",      {596, 403, 626, 433}, 76,  6},
    {"ABANDON",      {479, 442, 548, 472}, 84,  8},
    {"My^Items",     {479, 103, 548, 133}, 804, 7},
    {"Other^Items",  {557, 103, 626, 133}, 805, 9},
    {"Repeat",       {531, 55, 574, 85},   809, 17},
    {"Pass",         {479, 55, 522, 85},   807, 16},
    {"Auto",         {583, 55, 626, 85},   808, 18},
    {"W",            {479, 103, 509, 133}, 810, 12},
    {"S",            {518, 103, 548, 133}, 811, 13},
    {"Z",            {557, 103, 587, 133}, 813, 15},
    {"I",            {596, 103, 626, 133}, 812, 14},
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
// Pinhole over the plane: y = H + zs*B/(DC + Y) (27-row ladder fit rms
// 0.72 px on the t338 capture), x = cx + zs*(y-H)*s0*X (spine law, 6-row fit
// resid +-0.5 px), disc chord w = s0*(y-H)*sqrt(R^2-Y^2) (5-chord rms 3.1 px).
double fieldRowY(const SysFieldCam& fc, double Y) {
    return fc.H + fc.zs * fc.B / (fc.DC + Y);
}
double fieldDepthY(const SysFieldCam& fc, double y) {
    if (y <= fc.H) return 1e30;
    return fc.zs * fc.B / (y - fc.H) - fc.DC;
}
double fieldChord(const SysFieldCam& fc, double y) {
    // At zoom zs: y-H = zs*B/(DC+Y) and x-cx = zs*B*s0*X/den = (y-H)*s0*X,
    // so the chord law keeps its zs-free form with the zs-aware depth.
    const double Y = fieldDepthY(fc, y);
    if (std::fabs(Y) >= fc.R) return 0.0;
    return fc.s0 * (y - fc.H) * std::sqrt(fc.R * fc.R - Y * Y);
}
Pt fieldProject(const SysFieldCam& fc, double X, double Y, double z) {
    // 30-deg gauge constants (F8; sin th = 0.5 EXACTLY, h = cos th / s0,
    // C = h tan th). den(0) == DC + Y exactly, so the plane law is unchanged.
    constexpr double kCosTh = 0.8660254037844387;   // cos 30
    constexpr double kTanTh = 0.5773502691896257;   // tan 30
    const double h = kCosTh / fc.s0;                // 18.705 cells
    const double C = h * kTanTh;                    // 10.800 cells
    const double den = (fc.DC + Y) - C + (h - z) * kTanTh;
    if (den <= 1e-9) return Pt{fc.cx, int(fc.H)};
    const double y = fc.H + fc.zs * fc.B * (h - z) / (h * den);
    const double x = fc.cx + fc.zs * fc.B * fc.s0 * X / den;
    return Pt{int(std::lround(x)), int(std::lround(y))};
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
        // PORT LAYOUT LAW (header): golden-angle spiral in PLANE CELLS,
        // radius 3 + 2*i capped inside the rim (measured planet radii 3.3..
        // 13.9 cells, _wip_tSYSSCR2 F8; the port's small N never reaches the
        // cap). Yaw spins the LAYOUT (screen spin of a plane about its
        // centre is equivalent for yaw; seam S7 covers pitch).
        const double a = orbitAngle(pl.index) + fc.yaw;
        const double r = std::min(3.0 + 2.0 * pl.index, 12.0);
        d.base = fieldProject(fc, r * std::cos(a), r * std::sin(a), 0.0);
        d.pos = fieldProject(fc, r * std::cos(a), r * std::sin(a),
                             kBodyLiftCells);
        out.push_back(std::move(d));
    }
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
        out.push_back(d);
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
    for (const auto& sh : camp.fleet())
        if (sh.owner == ascend::game::kPlayer && sh.from == star)
            out.push_back(SysRow{true, sh.owner, -1, sh.birthTurn,
                                 sh.hullClass});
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

}  // namespace ascend::ui
