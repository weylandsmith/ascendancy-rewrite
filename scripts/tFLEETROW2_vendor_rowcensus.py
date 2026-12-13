#!/usr/bin/env python3
"""tFLEETROW-2-ROW2 VENDOR-SIDE ROW GEOMETRY CENSUS (offline, no rig).

The banked user screenshots of the ORIGINAL game (scratchpad/tFLEETROW-*.png,
936x685, header "Chamachies (25 Ships, 12 more allowed)" = species 19) show
FOUR fleet rows, so the vendor's own multi-row geometry can be measured
without the capture rig. This is the VENDOR-side counterpart of the port-side
row-1 measurement (docs/re/_wip_tFLEETROW2.md F10).

CALIBRATION, DERIVED NOT ASSUMED (a first attempt used the horizontal scale
for y and got pitch 101.2 -- a calibration artifact, not a law):
  X: 936/640 = 1.4625 EXACT (work/r1/fleetrow_verdict.py verified it against
     the FLEETWND frame inner edge: shot x 10.2 -> guest 7).
  Y: the grab is a DOSBox-X window INCLUDING the 17 px menu bar, so the game
     area is 685-17 = 668 px for 480 guest rows -> sy = 1.3917. INDEPENDENTLY
     CORROBORATED: kFleetWnd.y1 = 472 predicts the bottom frame at image y
     17 + 472*1.3917 = 674.6; the detected bright bottom frame line is
     676..681 (centre 678.5) -- 4 px of frame thickness, no scale error.
  THE PITCH IS THEN MEASURED FROM THE IMAGE, NOT ASSUMED: band-top deltas in
  IMAGE px divided by sy.

WHAT THIS CAN AND CANNOT WITNESS (stated honestly):
  WITNESSES  the vendor's row pitch, and that every row draws the SAME art at
             the SAME offset inside its row (the premise of the port's
             per-row +106 translation).
  WITNESSES  the x-clip at guest 8 on every row for a class whose art
             overhangs x=8 (the user's F2 flush-cut witness, quantified).
  CANNOT witness the per-row Y-CLIP on these shots: all four rows here are
             hull classes whose art top sits BELOW its band top (class 1 at
             rowTop+19 = 71 > 47; species 19 class 3 at 55 > 47), so there is
             nothing for the band top to cut. The y-shift bite needs a species
             whose class-3 top < 47 (3/9/16/18/20) AND a vendor row >= 1.
"""
import sys

import numpy as np
from PIL import Image

SX = 936 / 640.0            # 1.4625, verified against the FLEETWND frame edge
MENU_BAR = 17               # DOSBox menu bar in the grab
SY = (685 - MENU_BAR) / 480.0   # 1.3917
CLIP_X0, CLIP_Y0, CLIP_Y1 = 8, 47, 152
PITCH = 106                 # kFleetRowPitch (t253), the thing being tested
ROWS_TOP = 52               # kFleetRowsTop
CLS = {                        # species 19 composed boxes (clipbite census)
    1: dict(x=(27, 122), ytop_off=19),   # fleetlist.h class-1 witness
    3: dict(x=(-4, 140), ytop_off=3),    # smship19 rec3 composed -4..140, 55..119
}


def hull_mask(im, x_max_img):
    R, G, B = im[:, :, 0], im[:, :, 1], im[:, :, 2]
    m = (R > 55) & (R >= G) & (G >= B) & ((R - B) > 12) & (G < 200)
    m[:, x_max_img:] = False
    return m


def bands(mask, min_h=8, min_w=3):
    rs = mask.sum(axis=1)
    out, y = [], 0
    while y < mask.shape[0]:
        if rs[y] > min_w:
            y0 = y
            while y < mask.shape[0] and rs[y] > min_w:
                y += 1
            if y - y0 > min_h:
                out.append((y0, y - 1))
        else:
            y += 1
    return out


def analyse(path):
    im = np.asarray(Image.open(path).convert("RGB")).astype(int)
    # the art column ends before the NAME column (guest x 159 -> image 232);
    # cut at 240 image px so gizmo icons further right cannot join a band.
    m = hull_mask(im, 240)
    bs = bands(m)
    print(f"\n{path}  (image {im.shape[1]}x{im.shape[0]}, sx={SX:.4f} sy={SY:.4f})")
    if len(bs) < 2:
        print("  fewer than 2 art bands — nothing to measure")
        return
    tops_img = [b[0] for b in bs]
    deltas = [tops_img[i + 1] - tops_img[i] for i in range(len(tops_img) - 1)]
    pitch_img = sum(deltas) / len(deltas)
    print(f"  art band tops (image y): {tops_img}  deltas {deltas}")
    print(f"  MEASURED VENDOR ROW PITCH: {pitch_img:.1f} image px / {SY:.4f} "
          f"= {pitch_img / SY:.1f} guest px  vs kFleetRowPitch {PITCH}")
    for i, (y0, y1) in enumerate(bs):
        xs = np.nonzero(m[y0:y1 + 1].any(axis=0))[0]
        gx0, gx1 = xs.min() / SX, xs.max() / SX
        gy0, gy1 = (y0 - MENU_BAR) / SY, (y1 - MENU_BAR) / SY
        band0 = CLIP_Y0 + PITCH * i
        band1 = CLIP_Y1 + PITCH * i
        d_top = gy0 - band0
        d_bot = gy1 - band1
        xcut = "CLIPPED at 8" if abs(gx0 - CLIP_X0) <= 1.5 else f"left {gx0:.1f} (no x clip)"
        print(f"    row {i}: guest y {gy0:.1f}..{gy1:.1f} x {gx0:.1f}..{gx1:.1f}"
              f" | band [{band0},{band1}] top offset {d_top:+.1f}"
              f" bottom offset {d_bot:+.1f} | {xcut}")
    print("  reading: identical per-row top offsets across rows means the "
          "vendor repeats the row geometry per row at the measured pitch; a "
          "top offset of 0.0 (within a pixel) would be the band top CUTTING "
          "the art, a positive offset means the art simply starts below it.")


if __name__ == "__main__":
    for p in sys.argv[1:] or ["scratchpad/tFLEETROW-Shot-A.png"]:
        analyse(p)
