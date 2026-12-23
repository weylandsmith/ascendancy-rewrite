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

#include <algorithm>
#include <cmath>
#include <vector>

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
    // t631-SYSZOOM RE-PIN: spine spacing now comes from the vendor affine
    // (docs/re/_wip_tSYSZOOM.md F6) — px per world cell at a row = f*W/czm:
    // 14.82/17.07/21.43 vs the t338 F5 measurements 14.70/17.11/21.25
    // (+-0.2 px, as tight as the retired fit's +-0.05 on its own fit rows).
    CHECK(std::fabs(au::fieldCellPx(fc, 300.0) - 14.70) < 1.0);
    CHECK(std::fabs(au::fieldCellPx(fc, 346.0) - 17.11) < 1.0);
    CHECK(std::fabs(au::fieldCellPx(fc, 435.0) - 21.25) < 1.0);
    // FIELD CHORD = the GRID RING (seam ZOOM-1 in docs/re/_wip_tSYSZOOM.md):
    // radius R/2 = zoom*tan(17.5 deg) world units, 0x1cda0 R = 2*zoom*tan17.5
    // with R/zoom = 0.630598 measured 20/20 saves. Its rim rows 249.24/453.13
    // match the t338 MEASURED BLUE EXTENTS 249..253 / 452..453, and its waist
    // half-width f*tan17.5 = 229.0 px brackets the measured disc-ART chord 221
    // (the painted disc silhouette sits 1-13 px inside the grid ring — the
    // old pins 132/221/146 measured the ART ellipse, not the ring).
    CHECK(std::fabs(au::fieldChord(fc, 268.0) - 133.0) < 3.0);
    CHECK(std::fabs(au::fieldChord(fc, 346.0) - 229.7) < 3.0);
    CHECK(std::fabs(au::fieldChord(fc, 425.0) - 158.7) < 3.0);
    // The ring band: rows above the far rim / below the near rim are empty.
    CHECK(au::fieldChord(fc, 200.0) == 0.0);
    CHECK(au::fieldChord(fc, 470.0) == 0.0);
    CHECK(au::fieldChord(fc, 346.0) > 0.0);
    // Rim rows measured (t338 blue extents 249..253 / 452..453): the chord
    // vanishes just outside 249.24 / 453.13.
    CHECK(au::fieldChord(fc, 250.0) > 0.0);
    CHECK(au::fieldChord(fc, 249.0) == 0.0);
    CHECK(au::fieldChord(fc, 453.0) > 0.0);
    CHECK(au::fieldChord(fc, 454.0) == 0.0);
}

TEST(sysfield_sun_and_dots_tSYSSCR2) {
    au::SysFieldCam fc;
    // SUN (t338 F8 + t631-SYSZOOM F5): the sun STANDS AT THE WORLD ORIGIN, so
    // its screen point is the principal point (236, 239) — the measured sun
    // STALK column is x236 exactly (t338 F1/F8 x236 y248..322) and the plane
    // centre row is 321.86 (measured stalk foot 322). The white core CENTROID
    // measured 237.4 is the 12-px sprite's centroid 1.6 px above the anchor
    // point (seam named in docs/re/_wip_tSYSZOOM.md F5), hence +-2.
    const au::Pt sun = au::fieldProject(
        fc, 0.0, 0.0, au::sysSunHeightCells(fc.zs));
    CHECK(sun.x == 236);   // kFieldPcX, the measured stalk column
    CHECK(std::abs(sun.y - 239) <= 2);
    // The plane centre itself projects to row ~322 (the sun stalk foot).
    const au::Pt c0 = au::fieldProject(fc, 0.0, 0.0, 0.0);
    CHECK(c0.x == 236);
    CHECK(std::abs(c0.y - 322) <= 2);
}

TEST(sysfield_orbit_dots_tSYSSCR2) {
    au::SysFieldCam fc;
    // A probe point 3 cells out on the plane, projected through the vendor
    // affine. t631-SYSZOOM pinned this at (284,285) using the THEN-body lift
    // kBodyLiftCells=2.5; tQ11-BODYLIFT measured that lift REFUTED for planets
    // (docs/re/_wip_tQ11BODYLIFT.md W1: the three kind-1 items in the banked
    // tP9SHIPGONE W3 paint dump draw within 1 px of the CAMERA-HEIGHT
    // projection of their own record triples, and 41..49 px off the 2.5-cell
    // lift), so the lift is sysSunHeightCells and this probe re-pins to
    // (285,239) — the camera-height row, which at Y=0 is the principal row 239
    // at every zoom (the same cancellation that pins the sun). The x shift
    // 284->285 is the czm change from the smaller lift; the GRID spine stays
    // x238 (lattice anchor +16 world units, FOCAL-3 F4) and ITEMS carry no
    // anchor (principal column 236 = the measured sun stalk column, t338).
    const double r0 = 3.0;
    const au::Pt base = au::fieldProject(fc, r0, 0.0, 0.0);
    const au::Pt pos = au::fieldProject(fc, r0, 0.0, au::sysSunHeightCells(fc.zs));
    CHECK(std::abs(pos.x - 285) <= 1);
    CHECK(std::abs(pos.y - 239) <= 1);
    CHECK(base.y > pos.y);  // stalk hangs down to the plane
    CHECK(inRect(au::kBatModeWnd, pos) && inRect(au::kBatModeWnd, base));
    // t631-SYSZOOM ZOOM LAW (replaces the retired "scale (y-H) by zs" pin —
    // that was the fit gauge's zoom term, the very law shown WRONG this
    // iteration: it drove rows off-screen under zoom, docs/re/
    // _wip_tSYSARTFLICKER.md F6). The vendor law: zoom is an ADDITIVE DEPTH
    // term with the plane height 0.125*zoom, so the PLANE CENTRE ROW AND THE
    // SUN ROW ARE ZOOM-INVARIANT (docs/re/_wip_tSYSZOOM.md F2/F5), while
    // world-fixed points SPREAD away from the sun column as zs grows.
    const au::Pt sun1 =
        au::fieldProject(fc, 0.0, 0.0, au::sysSunHeightCells(fc.zs));
    au::SysFieldCam z = fc;
    z.zs = 1.25;
    const au::Pt sun2 =
        au::fieldProject(z, 0.0, 0.0, au::sysSunHeightCells(z.zs));
    CHECK(std::abs(sun2.y - sun1.y) <= 1);   // sun row fixed at every zoom
    CHECK(std::abs(sun2.x - sun1.x) <= 1);
    const au::Pt c1 = au::fieldProject(fc, 0.0, 0.0, 0.0);
    const au::Pt c2 = au::fieldProject(z, 0.0, 0.0, 0.0);
    CHECK(std::abs(c2.y - c1.y) <= 1);       // plane row fixed (321.86 law)
    const au::Pt a = au::fieldProject(fc, 2.0, 3.0, 0.0);
    const au::Pt b = au::fieldProject(z, 2.0, 3.0, 0.0);
    // A world-fixed point SPREADS from the sun column (236) as zs grows:
    CHECK(std::abs(b.x - 236) > std::abs(a.x - 236));
    // ... and toward the vanishing row (kFieldHorizonRow = -3.10, ABOVE the
    // window top) as zs grows — the direction the fit gauge ran unboundedly;
    // the clamp (sysZoomClampZs) bounds the run inside the band now.
    CHECK(b.y < a.y);
    // Spread ratio: x-offset = f*Xw/czm, so the spread scales as ca/cb.
    const double za = au::kSysZoomDistanceRecord;
    const double zb = au::kSysZoomDistanceRecord / 1.25;
    const double ca = au::kFieldSinTilt * (au::kFieldPlaneRatio * za) +
                      au::kFieldCosTilt * (3.0 * 160.0) + za;
    const double cb = au::kFieldSinTilt * (au::kFieldPlaneRatio * zb) +
                      au::kFieldCosTilt * (3.0 * 160.0) + zb;
    const double want = double(b.x - 236) / (a.x - 236);
    CHECK(std::fabs(want - ca / cb) < 0.06);  // integer-rounding band
}

// tSYS2FOCAL-4 — the vendor lattice law itself (docs/re/_wip_tSYS2FOCAL4.md
// F1..F5). fieldGridLines transcribes FUN_0001df1c: N = round(R*0.03125)+2
// lines per family at step -32 from the 0x1dfa3..0x1e034 seed/cap, majors
// every 5th from the equality-latch anchor, minors gated on R < 960
// (ds:0x83202), projected through the BatModeWnd record's own affine +
// pinhole (focal 726.2952271, centre (236,239), tilt sin/cos 1/sqrt10 /
// 3/sqrt10, plane y = zoom*0.125).
TEST(sysfield_lattice_rows_tsys2focal4) {
    // The 27 MAJOR family-1 chords (fixed x, ends z = +-sqrt((R/2)^2-x^2))
    // land on the t338 measured ladder rows EXACTLY (253..440, the same
    // 27 rows the fit gauge reproduces; mean delta +0.000 px).
    static const int kRows[27] = {253, 257, 261, 266, 270, 275, 280, 285,
                                  291, 296, 302, 308, 315, 321, 328, 335,
                                  343, 350, 359, 367, 376, 385, 395, 406,
                                  417, 428, 440};
    au::SysFieldCam fc;  // rest camera zs = 1
    const auto lines = au::fieldGridLines(fc);
    // Family 1 majors: horizontal chords (equal projected y at both ends).
    std::vector<int> rows;
    for (const auto& g : lines)
        if (g.colour == 97 && g.a.y == g.b.y) rows.push_back(g.a.y);
    std::sort(rows.begin(), rows.end());
    rows.erase(std::unique(rows.begin(), rows.end()), rows.end());
    CHECK(int(rows.size()) == 27);
    for (size_t i = 0; i < rows.size() && i < 27; ++i)
        CHECK(rows[i] == kRows[i]);
}

TEST(sysfield_lattice_gate_and_zoom_tsys2focal4) {
    au::SysFieldCam fc;
    // At the record R = 4446.7402 the minor gate ds:0x83202 (960.0) is shut:
    // ONLY majors draw — 27 per family (k=0 and k=N-1 chords fail the
    // sqrt guard |v| < R/2), 54 chords total.
    size_t majors = 0, minors = 0;
    for (const auto& g : au::fieldGridLines(fc))
        (g.colour == 97 ? majors : minors)++;
    CHECK(majors == 54);
    CHECK(minors == 0);
    // Zoomed past the gate (R = 4446.7402/zs < 960 iff zs > 4.632) minors
    // appear alongside the majors.
    au::SysFieldCam z = fc;
    z.zs = 6.0;
    size_t m2 = 0, n2 = 0;
    for (const auto& g : au::fieldGridLines(z))
        (g.colour == 97 ? m2 : n2)++;
    CHECK(m2 > 0);
    CHECK(n2 > 0);
    // ZOOM COUPLING (measured R/zoom == 0.630598 — CAVEAT: every banked save
    // holds the SAME zoom 7051.6289, so proportionality is a ONE-POINT
    // measurement; seam FOCAL-4a in sysview.h flags the vendor R-recompute
    // writer as unmeasured). Under that assumption the disc SILHOUETTE (R/
    // zoom in projected units) is zoom-invariant while the line count
    // N ~ R shrinks: zs=2 keeps the same screen footprint at half the lines.
    au::SysFieldCam z2 = fc;
    z2.zs = 2.0;
    const auto la = au::fieldGridLines(fc);   // zs=1, majors only
    const auto lb = au::fieldGridLines(z2);   // zs=2, majors only
    CHECK(lb.size() * 2 >= la.size());        // ~half the lines
    auto width = [](const std::vector<au::FieldGridLine>& g) {
        int lo = 0x7fffffff, hi = -0x7fffffff;
        for (const auto& e : g) {
            lo = std::min({lo, e.a.x, e.b.x});
            hi = std::max({hi, e.a.x, e.b.x});
        }
        return hi - lo;
    };
    const int wa = width(la), wb = width(lb);
    CHECK(std::abs(wa - wb) <= 2);            // silhouette invariant in px
}
