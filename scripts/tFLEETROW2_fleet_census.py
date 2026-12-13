#!/usr/bin/env python3
"""tFLEETROW-2-WITNESS pixel census: does the PORT clip the fleet row's ship
art at the row band, the way the vendor does?

Method — DIFFERENTIAL, so no colour classifier and no scale guess is needed:
the two shots are the SAME port build at the SAME screen with the SAME seed,
differing ONLY in whether the fleet window holds a row. Every pixel that
changed between them is a pixel the ROW drew (art, name text, location text,
selection ink). The clip law then reads off directly:

  clip band row 0 = x [8,603], y [47,152] INCLUSIVE
    (banked dest struct MEM_ARTSSHIPS#1_002E8974.BIN [pixptr,8,47,603,152,625]
     + FUN_0005caac's prologue clamping [1]/[2] as x0/y0 and [3]/[4] as x1/y1,
     the row walk stopping AT clipY1 — docs/re/_wip_tFLEETROW2.md F1/F3a;
     fleetlist.h kFleetArtClipX0/X1/Y0/Y1).
  PASS: zero changed pixels at x < 8, at least one AT x == 8 (the flush cut the
  user witnessed on the vendor's Large/Enormous rows at guest x 8.2, F2), and
  none above y 47 or below y 152 in the art column band.

Scale: these are PORT shots at the native 640x480 guest resolution, so shot px
== guest px exactly (unlike the vendor screenshots, which are 936 px wide and
needed the 1.4625 calibration in work/r1/fleetrow_verdict.py).

Usage:
  tFLEETROW2_fleet_census.py <empty.png> <row.png> [--class-guest-left N]
    --class-guest-left: the composed left edge of this hull class in the
    player's smship lib (negative = it overhangs the band; from
    scripts/tFLEETROW2_clipbite.py). When given, the census additionally
    proves the clip BIT: the art's left edge must sit at 8, not at N.
Exit 0 PASS / 1 FAIL / 2 harness error.
"""
import os.path as op
import sys

import numpy as np
from PIL import Image

CLIP_X0, CLIP_Y0, CLIP_X1, CLIP_Y1 = 8, 47, 603, 152   # fleetlist.h
ROW_PITCH = 106


def load(p):
    im = Image.open(p).convert("RGB")
    if im.size != (640, 480):
        print(f"FAIL harness: {p} is {im.size}, expected (640, 480) "
              f"(the port renders at the native guest size)")
        sys.exit(2)
    return np.asarray(im).astype(np.int16)


def composed_box(root, species, rec=3):
    """The composed art box for one hull class in one vendor smship lib, from
    the record's signed bbox quad + the origin law x = 73 + L, y = 97 + T
    (tFLEETROW-1 / t434b: 0x41+8 and 0x32+47, work/combat_decomp/5caac.c:58-64;
    the row-0 y anchor is kFleetRowsTop 52 + kFleetArtAnchorDy 45 = 97). Same
    parse as scripts/tFLEETROW2_clipbite.py."""
    import struct
    p = op.join(root, "extracted", "ascend01", "data",
                f"smship{species:02d}.shp")
    img = open(p, "rb").read()
    count = struct.unpack_from("<I", img, 4)[0]
    tsz = struct.unpack_from("<I", img, 8)[0]
    te = 0x10 + tsz
    starts = [te] + [struct.unpack_from("<Q", img, 0x10 + 8 * k)[0]
                     for k in range(count - 1)]
    r = starts[rec]
    s_off = r + 8 if rec == 0 else r + 0x18
    L, T, R, B = struct.unpack_from("<iiii", img, s_off - 0x10)
    return 73 + L, 97 + T, 73 + R, 97 + B


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        sys.exit(2)
    a = load(sys.argv[1])
    b = load(sys.argv[2])
    want_left = None
    want_top = None
    # tFLEETROW-2-ROW2: measure row N (band y [47+106N, 152+106N], composed
    # box shifted +106N). The row-1 differential is the 1-row shot vs the
    # 2-row shot, so every changed pixel is what ROW 1 drew.
    ROW = 0
    if "--row" in sys.argv:
        ROW = int(sys.argv[sys.argv.index("--row") + 1])
    # --ink-top N: the DECODED first-ink row of the record (relative to the
    # composed box top); when the declared bbox carries transparent padding
    # the ink top, not the declared top, is what the clip can bite.
    ink_top_pad = 0
    if "--ink-top-pad" in sys.argv:
        ink_top_pad = int(sys.argv[sys.argv.index("--ink-top-pad") + 1])
    if "--species" in sys.argv:
        sp = int(sys.argv[sys.argv.index("--species") + 1])
        root = op.dirname(op.dirname(op.abspath(__file__)))
        box = composed_box(root, sp)
        want_left, want_top = box[0], box[1] + ROW * ROW_PITCH
        print(f"species {sp} class-3 composed box row {ROW} "
              f"(vendor lib + origin law): x {box[0]}..{box[2]}  "
              f"y {box[1] + ROW * ROW_PITCH}..{box[3] + ROW * ROW_PITCH}")
    elif "--class-guest-left" in sys.argv:
        want_left = int(sys.argv[sys.argv.index("--class-guest-left") + 1])
    BAND_Y0, BAND_Y1 = CLIP_Y0 + ROW * ROW_PITCH, CLIP_Y1 + ROW * ROW_PITCH

    diff = np.abs(b - a).sum(axis=2)
    changed = diff > 24           # >24 total-channel delta = a real repaint
    n = int(changed.sum())
    print(f"changed pixels between the two shots: {n}")
    if n < 200:
        print("FAIL harness: the two shots are near-identical — the row did "
              "not paint (check the witness got a real fleet row)")
        sys.exit(2)
    ys, xs = np.nonzero(changed)
    print(f"changed bbox: x {xs.min()}..{xs.max()}  y {ys.min()}..{ys.max()}")

    # The ART column band: left of the name column (x159, ui.cpp) and inside
    # the row-0 band. Text can never reach x < 159 EXCEPT the empty-list line
    # "No ships in transit ..." which the port draws at interior.x0+8 = 15,
    # y = interior.y0+8 = 54 (ui.cpp, the `win.empty()` branch) — and that
    # line DISAPPEARS when a row appears, so its pixels show up in the diff
    # and would forge a left edge of 15/16 (MEASURED: species 18, whose class-3
    # art composes at x=18, reported left=16 before this exclusion). Exclude
    # that text rect from the art census; the art's own left columns survive
    # because they span the full art height (y 55..119 for class 3), not just
    # the text line.
    TXT_X0, TXT_X1, TXT_Y0, TXT_Y1 = 15, 400, 52 + ROW * ROW_PITCH, 67 + ROW * ROW_PITCH
    band = ((ys >= BAND_Y0 - 6) & (ys <= BAND_Y1 + 6) & (xs < 159))
    if ROW == 0:
        # the empty-list line artifact applies to the row-0 differential only
        # (row 1's two shots BOTH hold >=1 row, so that line is in neither).
        band &= ~((xs >= TXT_X0) & (xs <= TXT_X1)
                  & (ys >= TXT_Y0) & (ys <= TXT_Y1))
    bx, by = xs[band], ys[band]
    if bx.size == 0:
        print(f"FAIL: no changed art pixel in the row-{ROW} band at x<159 — the "
              f"row painted no art (wrong hull class? art lib refused?)")
        sys.exit(1)
    left, top = int(bx.min()), int(by.min())
    right, bottom = int(bx.max()), int(by.max())
    print(f"row-0 ART ink: left {left}  top {top}  right {right}  bottom {bottom}")

    fails = []
    # (a) THE CLIP: nothing left of the band's x0.
    bleed = int((bx < CLIP_X0).sum())
    if bleed:
        cols = sorted(set(int(v) for v in bx[bx < CLIP_X0]))[:12]
        fails.append(f"ART BLEEDS LEFT OF THE BAND: {bleed} changed pixels at "
                     f"x < {CLIP_X0} (columns {cols}) — the clip is not applied")
    else:
        print(f"PASS no art pixel left of x={CLIP_X0} (the vendor's frame "
              f"inner edge; user witness F2 measured the same at 8.2)")
    # (b) NON-VACUITY + THE FLUSH CUT: when the clip bites, ink must actually
    # sit ON the edge (this is the user's vendor observation at guest x 8.2).
    # Only asserted for a class whose art overhangs — a non-overhang class has
    # no business painting at x=8 and its absence there is the CORRECT result.
    at_edge = int((bx == CLIP_X0).sum())
    if want_left is not None and want_left >= CLIP_X0:
        print(f"note: class composes at x={want_left} (right of the clip edge "
              f"{CLIP_X0}), so this run cannot witness the x-cut; {at_edge} "
              f"pixel(s) at x={CLIP_X0}")
    elif at_edge == 0:
        fails.append(f"no changed pixel AT x={CLIP_X0}: the clip edge is not "
                     f"where the ink stops, so this shot does not witness the "
                     f"flush cut (left={left})")
    else:
        print(f"PASS {at_edge} art pixel(s) sit exactly ON x={CLIP_X0} — the "
              f"flush vertical cut the vendor shows on Large/Enormous rows")
    # (c) the top/bottom edges of the band (row-shifted: BAND_Y0/Y1 = the
    # tFLEETROW-2 per-row clip 47+106N .. 152+106N).
    above = int((by < BAND_Y0).sum())
    below = int((by > BAND_Y1).sum())
    if above:
        rows = sorted(set(int(v) for v in by[by < BAND_Y0]))[:12]
        fails.append(f"art above the band top: {above} px at y {rows} "
                     f"(band top y0={BAND_Y0})")
    else:
        print(f"PASS no art pixel above the band top y={BAND_Y0}")
    if below:
        rows = sorted(set(int(v) for v in by[by > BAND_Y1]))[:12]
        fails.append(f"art below the band bottom: {below} px at y {rows} "
                     f"(band bottom y1={BAND_Y1})")
    else:
        print(f"PASS no art pixel below the band bottom y={BAND_Y1}")
    # (d) THE EDGE LAW, both directions, when the species is known. Two DIFFERENT
    # claims, because the clip only bites for some libs (20/21 class-3 libs
    # overhang x=8; smship18 does NOT — composed x 18..128, tFLEETROW2_clipbite):
    #   composed < clip  -> the flush-cut claim: ink must start EXACTLY at the
    #     clip edge (this is the user's vendor observation, guest x 8.2).
    #   composed >= clip -> the no-over-clip claim: ink must NOT start right of
    #     the composed edge (beyond the record's transparent bbox padding,
    #     measured as <=2 px here) — an origin shift or over-clip would fail.
    def edge_check(name, got, composed, edge):
        if composed < edge:
            if got == edge:
                print(f"PASS {name} edge {got} == clip edge {edge} although the "
                      f"art composes at {composed}: TRIMMED flush, "
                      f"{edge - composed} px cut")
            else:
                fails.append(f"{name} edge {got} != clip edge {edge} although "
                             f"the art composes at {composed} "
                             f"({'bleed' if got < edge else 'over-clip'})")
        else:
            if got < edge:
                fails.append(f"{name} edge {got} < clip edge {edge} — bleed")
            elif got > composed + 2:
                fails.append(f"{name} edge {got} is {got - composed} px right of "
                             f"the composed edge {composed} (clip does NOT bite "
                             f"here, so this is an origin shift / over-clip, not "
                             f"a trim)")
            else:
                print(f"PASS {name} edge {got} at the composed edge {composed} "
                      f"(clip edge {edge} does not bite; no over-clip)")

    if want_left is not None:
        edge_check("left", left, want_left, CLIP_X0)
    if want_top is not None:
        edge_check("top", top, want_top + ink_top_pad, BAND_Y0)
    for f in fails:
        print("FAIL " + f)
    sys.exit(1 if fails else 0)


main()
