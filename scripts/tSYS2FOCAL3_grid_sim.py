#!/usr/bin/env python3
"""tSYS2FOCAL-3 — reproduce the DRAWN field grid from the MEASURED window record.

Seam FOCAL-3 (named by tSYS2FOCAL2 F4): the drawn grid is anchored at column
238 / row ~237.4 while the 0x53374 centre-adds give (236,239), and
_wip_tSYSSCR2 measured the grid is NOT drawn by the 0x53374 caller
FUN_000284bc -> "the grid has its own projection/origin path".

This script tests the ALTERNATIVE that F1 refutes that premise: the grid
drawer FUN_0001df1c uses the SAME projector 0x53374 with the SAME centre words
sar16[win+0x4f20]/[win+0x4f22] (=229,232 -> screen 236,239 with the line
renderer's clip origin 7,7) and the SAME focal [win+0x4e6e], and the +2 px is
the GRID LATTICE's own half-cell offset in WORLD space, not an origin add.

Lattice law (all cited from work/r331_disasm.txt, FUN_0001df1c):
  R      = [win+0x4f2a]                                    (0x1df50)
  N      = round(R*ds:0x64a=0.03125) + 2                   0x1df77..0x1df98
  x0     = 32*((round(R*0.03125)+2)>>1) + 16               0x1dfa3..0x1dfcf
           clamped to min(160*((round(R*0.00625)+2)/2)+16, x0)   0x1e019..0x1e034
  step   = ds:0x65a = -32.0                                0x1e365
  chord  = x fixed, z = +-sqrt((R/2)^2 - x^2)              0x1df5c/0x1e0da/0x1e1a4
  ladder = z fixed, x = +-sqrt((R/2)^2 - z^2)              0x1e3dd/0x1e48a
  plane y= [win+0x4f16]*ds:0x83206(0.125) + [win+0x1d22]   0x1e068/0x1e192
  MAJOR every 5 steps colour 97; MINOR colour 104 ONLY while R < ds:0x83202
  (=960.0) else NOT DRAWN AT ALL                            0x1e056/0x1e2e1..0x1e313
  world centre added = [win+0x1d1e/+0x1d22/+0x1d26]        0x1e185/0x1e192/0x1e1a4
  camera = 0x53324 affine at [win+0x4e86] (3 rows stride 0x10, row = 3 floats
           + translation)                                   0x1e0aa/0x1e247/0x1e256
  project= 0x53374: out = round(f*c/z + 0.5) + centre, ONE f for both axes
           (focal [win+0x4e6e], centre adds arg2/arg3)      0x53385..0x533d2
  + the line renderer 0x5bf71 adds the CLIP ORIGIN ([esi+4],[esi+8]) = (7,7)
                                                             0x5c006..0x5c015
Measured record values are read from a REAL save (BatModeWnd block located by
the name string at +0x20 with the 0x80 marker at +0x1d2e, tSYSVIEWBANK-1 law).
"""
import math
import struct
import sys
import zipfile

DS = 0x242000
CAP_OFF = 0x1D2E
NAME_OFF = 0x20
SIG_OFF = 0x48518

# measured ladder from docs/re/_wip_tSYSSCR2.md F3/F5 (t338 capture, 27 rows)
MEASURED_LADDER = [253, 257, 261, 266, 270, 275, 280, 285, 291, 296, 302, 308,
                   315, 321, 328, 335, 343, 350, 359, 367, 376, 385, 395, 406,
                   417, 428, 440]
# measured spine spacing (px) at those rows, F3/F5
MEASURED_SPACING = {300: 14.70, 330: 17.02, 346: 17.11, 380: 19.03, 410: 20.06,
                    435: 21.25}


def load_sav(path):
    with zipfile.ZipFile(path) as z:
        for n in z.namelist():
            if n == "Memory":
                return z.read(n)
            if n.lower().endswith(".dat"):
                return z.read(n)
    return None


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, DS + SIG_OFF + h) ==
                (639, 479, 640, 480) and
                mem[DS + 0x48528 + h:DS + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def window_block(mem):
    want = b"BatModeWnd"
    i = mem.find(want)
    while i >= 0:
        cand = i - NAME_OFF
        if struct.unpack_from("<I", mem, cand + CAP_OFF)[0] == 0x80:
            return cand
        i = mem.find(want, i + 1)
    return None


def read_record(mem, base):
    f = lambda o: struct.unpack_from("<f", mem, base + o)[0]
    w = lambda o: struct.unpack_from("<H", mem, base + o)[0]
    # window rect: left u16@+0x8, top u16@+0xc, right u16@+0x10, bottom u16@+0x14
    # (0x5bf71 adds [esi+4]/[esi+8] of the rect struct it is handed, which the
    #  grid drawer passes as win+4 -> rect left/top; 0x5c006..0x5c015)
    return {
        "rect": (w(8), w(0xc), w(0x10), w(0x14)),
        "cx_word": w(0x4F22),          # the word sar16[win+0x4f20] extracts
        "cy_word": w(0x4F24),          # the word sar16[win+0x4f22] extracts
        "focal": f(0x4E6E),
        "m": [f(0x4E86 + 4 * r * 4 + 4 * c) for r in range(3) for c in range(4)],
        "zoom": f(0x4F16),
        "R": f(0x4F2A),
        "origin": (f(0x1D1E), f(0x1D22), f(0x1D26)),
    }


def lattice(rec):
    """The vendor's own lattice arithmetic, transcribed from 0x1df77..0x1e034."""
    R = rec["R"]
    n = int(round(R * 0.03125)) + 2                      # [esp+0xc4]
    start = 32 * ((int(round(R * 0.03125)) + 2) >> 1) + 16
    cap = ((int(round(R * 0.00625)) + 2) // 2) * 160 + 16
    start = min(start, cap)
    xs = [start - 32.0 * k for k in range(n)]
    majors = [k for k in range(n) if k % 5 == 0]
    return start, n, xs, majors


def project(rec, p, cx, cy):
    m = rec["m"]
    cxm = m[0] * p[0] + m[1] * p[1] + m[2] * p[2] + m[3]
    cym = m[4] * p[0] + m[5] * p[1] + m[6] * p[2] + m[7]
    czm = m[8] * p[0] + m[9] * p[1] + m[10] * p[2] + m[11]
    # 0x53374: round(f*c/z + 0.5) then a 16-BIT add of the centre, then the
    # line renderer adds the clip origin (rect left/top).
    sx = int(math.floor(rec["focal"] * cxm / czm + 0.5)) + cx
    sy = int(math.floor(rec["focal"] * cym / czm + 0.5)) + cy
    return sx, sy, czm


def main(paths):
    path = paths[0] if paths else "work/r1/playcap/save/41.sav"
    mem = load_sav(path)
    if mem is None:
        print("no Memory member in", path)
        return 2
    h = find_H(mem)
    base = window_block(mem)
    if h is None or base is None:
        print("harness error: no H / no BatModeWnd block")
        return 2
    rec = read_record(mem, base)
    rect_l, rect_t = rec["rect"][0], rec["rect"][1]
    cx = rec["cx_word"] + rect_l
    cy = rec["cy_word"] + rect_t
    print("== record read from %s (window member base 0x%x, H=0x%x)"
          % (path, base, h))
    print("   rect %s -> clip origin (%d,%d)" % (rec["rect"], rect_l, rect_t))
    print("   centre words: sar16[+0x4f20]=%d  sar16[+0x4f22]=%d  -> SCREEN (%d,%d)"
          % (rec["cx_word"], rec["cy_word"], cx, cy))
    print("   focal [+0x4e6e] = %.7f" % rec["focal"])
    m = rec["m"]
    print("   affine [+0x4e86] rows: (%.7f %.7f %.7f | %.7f) (%.7f %.7f %.7f |"
          " %.7f) (%.7f %.7f %.7f | %.7f)" % tuple(m))
    tilt = math.degrees(math.atan2(-m[6], m[5]))
    print("   tilt from the record matrix = %.4f deg (atan(1/3) = %.4f)"
          % (tilt, math.degrees(math.atan(1 / 3))))
    print("   zoom [+0x4f16] = %.4f   R [+0x4f2a] = %.4f   world origin %s"
          % (rec["zoom"], rec["R"], tuple(round(v, 4) for v in rec["origin"])))

    start, n, xs, majors = lattice(rec)
    major_xs = [start - 32.0 * k for k in majors]
    print("\n== LATTICE LAW (FUN_0001df1c transcribed)")
    print("   N=%d  start x=%g  step=-32  -> x in [%g, %g], CENTRE %+g world"
          % (n, start, xs[-1], xs[0], (xs[0] + xs[-1]) / 2.0))
    print("   cell=32 world units; MAJORS every 5 => %g world units apart" % 160)
    print("   R=%.4f >= 960.0 (ds:0x83202) => MINOR lines NOT DRAWN at all"
          % rec["R"])
    print("   => the lattice centre is HALF A CELL (16 world units) off the")
    print("      camera axis, which is NOT a principal-point offset.")

    plane_y = rec["zoom"] * 0.125 + rec["origin"][1]
    half = rec["R"] / 2.0
    print("   plane y = zoom*0.125 + [win+0x1d22] = %.4f ; disc half-radius"
          " %.4f" % (plane_y, half))

    # ---- LADDER (constant-z lines): predict rows, compare to the capture ----
    rows = []
    for k in majors:
        z = start - 32.0 * k
        if abs(z) > half:
            continue
        _, y, _ = project(rec, (rec["origin"][0], plane_y, z), cx, cy)
        rows.append((z, y))
    rows.sort(key=lambda t: t[1])
    print("\n== LADDER ROWS (constant-z MAJOR lines) vs the t338 CAPTURE")
    print("   z        predicted y   measured y   delta")
    unused = list(MEASURED_LADDER)
    deltas = []
    for z, y in rows:
        got = None
        if unused:
            j = min(range(len(unused)), key=lambda j: abs(unused[j] - y))
            if abs(unused[j] - y) <= 2.5:
                got = unused.pop(j)
                deltas.append(y - got)
        print("   %8.0f  %10.2f   %s   %s" % (
            z, y, ("%10d" % got) if got is not None else "         -",
            ("%+6.2f" % (y - got)) if got is not None else "     -"))
    print("   matched %d/%d measured rows within 2.5 px; mean delta %+.3f px"
          % (len(deltas), len(MEASURED_LADDER),
             sum(deltas) / len(deltas) if deltas else float("nan")))
    print("   UNMATCHED measured rows: %s" % (unused or "none"))

    # ---- SPACING law: major-line spacing in px at the measured rows ----
    print("\n== SPINE/LADDER SPACING (160 world units) vs the capture")
    print("   row    measured px   predicted px   delta")
    sd = []
    for row, meas in sorted(MEASURED_SPACING.items()):
        # invert y -> z, then spacing = f*160/depth at that z
        best = min(rows, key=lambda t: abs(t[1] - row))
        z = best[0]
        _, _, cz = project(rec, (0.0, plane_y, z), cx, cy)
        pred_px = rec["focal"] * 160.0 / cz
        sd.append(pred_px - meas)
        print("   %4d    %8.2f    %10.2f    %+6.2f" % (row, meas, pred_px,
                                                       pred_px - meas))
    print("   mean |delta| %.3f px" % (sum(abs(v) for v in sd) / len(sd)))

    # ---- THE +2 px: lattice centre vs principal column ----
    print("\n== THE FOCAL-3 RESIDUAL, EXPLAINED")
    for z in (2256, 1000, 0, -1000, -2000):
        a = project(rec, (rec["origin"][0], plane_y, z), cx, cy)
        b = project(rec, (rec["origin"][0] + 16.0, plane_y, z), cx, cy)
        print("   z=%6.0f: axis x=0 -> screen %d ; lattice centre x=+16 -> %d"
              "   (delta %+d px)" % (z, a[0], b[0], b[0] - a[0]))
    print("   FOCAL-2 measured the drawn grid's column anchor at 238 and the")
    print("   centre-adds give %d: the %+d px IS THE HALF-CELL LATTICE OFFSET"
          % (cx, 238 - cx))

    # ---- SPINE CROSSINGS at the measured capture rows ----
    # A constant-world-x spine is a straight screen line; scan z for the row
    # crossing and compare the crossing SET against the capture.
    print("\n== SPINE CROSSINGS at the capture's rows (measured extents in")
    print("   docs/re/_wip_tSYSSCR2.md F3: y300 x46..430 (29), y435 x111..366 (13))")
    # MAJORS ONLY: with R >= ds:0x83202 (960.0) the minor colour path sets
    # ebx=-1 and the draw is SKIPPED (0x1e04f/0x1e056/0x1e302/0x1e313), so only
    # every 5th line of EACH family is drawn.
    for row, meas in ((300, (46, 430, 29)), (435, (111, 366, 13))):
        hits = []
        for x in major_xs:
            if abs(x) > half:
                continue                      # sqrt((R/2)^2-x^2) <= 0 -> skipped
            hit = None
            prev = None
            for zi in range(-2223, 2224, 1):
                z = float(zi)
                d2 = half * half - x * x
                if d2 <= 0:
                    break
                zz = min(z, math.sqrt(d2))
                sx, sy, cz = project(rec, (x, plane_y, zz), cx, cy)
                if cz <= 0 or abs(zz) > half:
                    prev = None
                    continue
                if prev is not None and (prev[1] - row) * (sy - row) <= 0:
                    hit = sx
                prev = (sx, sy)
            if hit is not None and 7 <= hit <= 465:
                hits.append(hit)
        hits = sorted(set(hits))
        if hits:
            print("   row %d: predicted x %d..%d (%d crossings, spacing %.2f)"
                  " | measured %d..%d (%d, spacing %.2f)"
                  % (row, hits[0], hits[-1], len(hits),
                     (hits[-1] - hits[0]) / max(1, len(hits) - 1),
                     meas[0], meas[1], meas[2],
                     (meas[1] - meas[0]) / max(1, meas[2] - 1)))
        else:
            print("   row %d: NO crossings predicted (harness issue)" % row)

    # ---- DISC SILHOUETTE (the chord ends) vs the capture ----
    print("\n== DISC SILHOUETTE (chord ends x=+-sqrt(half^2-z^2)) vs the capture")
    print("   measured: top row 253; widest chord x17..459 at y~346 (a=221);")
    print("   dense near run y=440 x125..348, disc bottom ~446")
    best = None
    for k in range(n):
        z = start - 32.0 * k
        hx = math.sqrt(max(0.0, half * half - z * z))
        for x in (-hx, hx):
            sx, sy, cz = project(rec, (x, plane_y, z), cx, cy)
            if cz <= 0:
                continue
            if best is None or sx < best[0]:
                best = (sx, sy, z, x)
        if k % 10 == 0:
            sx1, sy1, _ = project(rec, (-hx, plane_y, z), cx, cy)
            sx2, sy2, _ = project(rec, (hx, plane_y, z), cx, cy)
            print("   z=%7.0f chord ends -> (%d,%d) (%d,%d)" % (z, sx1, sy1,
                                                                sx2, sy2))
    lo_x = min(project(rec, (-math.sqrt(max(0.0, half * half - z * z)), plane_y,
                             z), cx, cy)[0]
               for z in [start - 32.0 * k for k in range(n)]
               if abs(z) <= half)
    hi_x = max(project(rec, (math.sqrt(max(0.0, half * half - z * z)), plane_y,
                             z), cx, cy)[0]
               for z in [start - 32.0 * k for k in range(n)]
               if abs(z) <= half)
    top_y = min(project(rec, (0.0, plane_y, start - 32.0 * k), cx, cy)[1]
                for k in range(n) if abs(start - 32.0 * k) <= half)
    print("   predicted widest chord x %d..%d (a=%d px, centre %d)"
          % (lo_x, hi_x, (hi_x - lo_x) // 2, (lo_x + hi_x) // 2))
    print("   predicted far edge row %d (measured 253)" % top_y)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
