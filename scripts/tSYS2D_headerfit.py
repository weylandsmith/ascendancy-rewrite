#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-DETAIL F6 — HEADER BODY-ART MEASUREMENT.

Law under test (fn 0x16420 mode-3 arm -> fn 0x14bc0 planet arm, banked disasm):
  lib = WORD ds:0x6fd7e (planets.shp slot), rec = 5*terrain + size
  (WORD[rec+0x16] + WORD[rec+0x14] + 5*WORD[rec+0x16]), UNSCALED blit 0x5caac
  CENTRED in the header rect via 0x2fed0 (cx=((R-L)-W)/2, cy=((B-T)-H)/2).
Method: exhaustive sweep — every planets.shp record (0..54) x offset grid over
the header region of the two row-click AFTER witnesses; report any fit with
exact-colour ratio > 0.9 among painted px that are NOT already the k19 frame
colour (the frame is painted first; body px that coincide with frame px are
indistinguishable, so also report the raw ratio and the diff-px count).
"""
import os
import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAL = os.path.join(ROOT, "extracted/ascend01/data/game.pal")
CUR = "/tmp/tSYS2D/planets/r%d.idx"
DIMS = {0: (24, 24), 1: (38, 38), 2: (52, 52), 3: (71, 71), 4: (95, 96), 5: (24, 24), 6: (38, 38), 7: (52, 52), 8: (70, 70), 9: (95, 95), 10: (24, 24), 11: (38, 38), 12: (52, 54), 13: (72, 72), 14: (96, 96), 15: (24, 24), 16: (38, 38), 17: (52, 52), 18: (71, 71), 19: (95, 96), 20: (25, 24), 21: (38, 38), 22: (52, 52), 23: (71, 70), 24: (95, 95), 25: (24, 24), 26: (38, 38), 27: (53, 52), 28: (71, 70), 29: (95, 94), 30: (24, 24), 31: (38, 38), 32: (52, 52), 33: (70, 70), 34: (95, 95), 35: (24, 24), 36: (38, 38), 37: (52, 52), 38: (71, 70), 39: (95, 95), 40: (24, 24), 41: (38, 38), 42: (52, 52), 43: (71, 70), 44: (96, 96), 45: (24, 24), 46: (38, 38), 47: (52, 52), 48: (70, 70), 49: (95, 94), 50: (25, 24), 51: (39, 38), 52: (52, 52), 53: (71, 70), 54: (95, 95)}
FRAMES = [
    ("CRELL-after", "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/81_row_after.png"),
    ("VEGA-after",  "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/13_row_after.png"),
]
raw = np.fromfile(PAL, dtype=np.uint8).reshape(256, 3).astype(np.int16)
P = (raw << 2) | (raw >> 4)
frame = np.fromfile("/tmp/tSYS2D/cur/r19.idx", dtype=np.uint8).reshape(142, 174)

import sys
spec = sys.argv[1] if len(sys.argv) > 1 else "all"
recs = range(55) if spec == "all" else [int(x) for x in spec.split(",")]

for name, rel in FRAMES:
    img = np.array(Image.open(os.path.join(ROOT, rel)).convert("RGB")).astype(np.int16)
    results = []
    for rec in recs:
        pth = CUR % rec
        if not os.path.exists(pth):
            continue
        w, h = DIMS[rec]
        p = np.fromfile(pth, dtype=np.uint8)[: w * h].reshape(h, w)
        painted = p != 0
        if painted.sum() < 50:
            continue
        best = None
        for sy0 in range(0, 142 - h + 1, 1):
            for sx0 in range(466, 640 - w + 1, 1):
                sub = img[sy0:sy0 + h, sx0:sx0 + w]
                tot = int(painted.sum())
                eq = (sub == P[p])[painted]
                hit = int(eq.sum())
                # frame is blitted AFTER the body (fn 0x16420: body 0x164ee,
                # frame 0x164f3): visible body px = record px where the frame
                # plane is transparent (idx 0).
                fr = frame[sy0:sy0 + h, sx0 - 466:sx0 + w - 466]
                diffmask = painted & (fr == 0)
                ndiff = int(diffmask.sum())
                if ndiff:
                    dh = int((sub == P[p])[diffmask].sum())
                else:
                    dh = hit
                r = dh / ndiff if ndiff else 0.0
                if best is None or (dh, r) > (best[1], best[3]):
                    best = (sx0, sy0, dh, r, ndiff, tot)
        if best and best[3] > 0.9 and best[4] > 200:
            results.append((rec, best))
    print("== %s" % name)
    for rec, (sx0, sy0, dh, r, ndiff, tot) in results:
        w, h = DIMS[rec]
        print("  rec %2d (%dx%d) at (%d,%d): visible-px exact %d/%d = %.4f (painted %d)" %
              (rec, w, h, sx0, sy0, dh, ndiff, r, tot))
    if not results:
        print("  no record >0.9 on visible-vs-frame px")
