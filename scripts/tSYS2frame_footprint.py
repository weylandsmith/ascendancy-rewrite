#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-FRAME F5: k10 footprint + its overlap relationship with the
16battle.tmp rec0 backdrop (does the frame record cover the divider band, and
if so does it AGREE with the backdrop?). Offline, read-only."""
import os
import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CAP = os.path.join(ROOT, "work/r1/dbg-t338-20261107-224027/10_state16_screen.png")
PAL = os.path.join(ROOT, "extracted/ascend01/data/game.pal")
img = np.array(Image.open(CAP).convert("RGB")).astype(np.int16)
raw = np.fromfile(PAL, dtype=np.uint8).reshape(256, 3).astype(np.int16)
P = (raw << 2) | (raw >> 4)
k10 = np.fromfile("/tmp/tframe/shpout/raw/16battle--10.idx",
                  dtype=np.uint8).reshape(141, 173).astype(np.int16)
tmp = np.fromfile("/tmp/tframe/tmpout2/raw/16battle--0.idx",
                  dtype=np.uint8).reshape(479, 639).astype(np.int16)

ys, xs = np.nonzero(k10)
print("k10 painted bbox (record coords): x%d..%d y%d..%d of 173x141; px %d"
      % (xs.min(), xs.max(), ys.min(), ys.max(), len(xs)))
print("  -> at screen origin (466,0): x%d..%d y%d..%d"
      % (466 + xs.min(), 466 + xs.max(), ys.min(), ys.max()))
ov = (k10 != 0) & (tmp[0:141, 466:639] != 0)
print("overlap px k10 vs tmp rec0 (region x466..638 y0..140):", int(ov.sum()))
if ov.sum():
    a = P[k10][ov]
    b = P[tmp[0:141, 466:639]][ov]
    live = img[0:141, 466:639][ov]
    print("  identical palette index: %d/%d" % (int((a == b).all(axis=-1).sum()), int(ov.sum())))
    print("  k10 colour == live: %d ; tmp colour == live: %d"
          % (int((a == live).all(axis=-1).sum()), int((b == live).all(axis=-1).sum())))
print("k10 leftmost painted screen x: %d  rightmost: %d (field is x7..465)"
      % (466 + xs.min(), 466 + xs.max()))
print("k10 painted px per row (rows 0..11, 50..58, 130..140):")
for y in list(range(0, 12)) + list(range(50, 59)) + list(range(130, 141)):
    row = np.nonzero(k10[y])[0]
    span = ("%d..%d" % (row.min(), row.max())) if len(row) else "-"
    print("  y%3d n=%3d cols %s" % (y, len(row), span))
# does k10 paint the button-interior rects? (if it does, its content there is
# the well the faces draw over)
EXCL = [(479, 55, 522, 85), (531, 55, 574, 85), (583, 55, 626, 85),
        (479, 103, 548, 133), (557, 103, 626, 133)]
for (x0, y0, x1, y1) in EXCL:
    sub = k10[y0: y1 + 1, x0 - 466: x1 - 466 + 1]
    n = int((sub != 0).sum())
    vals, cnts = np.unique(sub[sub != 0], return_counts=True)
    top = sorted(zip([int(v) for v in vals], [int(c) for c in cnts]), key=lambda t: -t[1])[:4]
    print("button rect %d,%d-%d,%d: k10 paints %d px, top idx %s" % (x0, y0, x1, y1, n, top))
