#!/usr/bin/env python3
"""t631-SHIPLISTALIGN v13 — row ART HEIGHTS (settles the thumbnail scale).

The vendor's structure-row thumbs measure 67.2 guest px wide while
planitem.shp records are 34 px wide (measured) -> implies a 2x thumb scale.
The Ship row's thumb measures 26.6 wide. Its height discriminates between
  smship rec0 (W41 H30) at 0.5 -> 15 px tall
  smship rec0 at 1.0           -> 30 px tall
  smship rec2 (W78 H29) at 0.5 -> 14.5 px tall
  smship rec3 (W78 H40) at 0.5 -> 20 px tall
Scale 1.0 of a 78-wide plane is excluded by the measured 26.6 width.

Reports, per vendor row, the ink vertical extent (guest px) and the ink
bbox (both axes) for the ART run only (the leftmost run in the row).
"""
import numpy as np
from PIL import Image

P = "work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png"
a = np.array(Image.open(P).convert("RGB")).astype(int)
S = 1.28
PX0 = 155
NAMES = ["row0 Shipyard", "row1 Ship", "row2 Orbital Shield",
         "row3 Orbital Missile Base"]
SLOTS = [(156, 247), (248, 339), (340, 431), (432, 523)]
# art column window: left of the label column (labels start >= 56 guest)
ART_X1 = PX0 + int(50 * S)

for name, (y0, y1) in zip(NAMES, SLOTS):
    blk = a[y0:y1 + 1, 0:ART_X1]
    mx, mn = blk.max(axis=2), blk.min(axis=2)
    teal = ((abs(blk[:, :, 0] - 16) < 16) & (abs(blk[:, :, 1] - 69) < 18) &
            (abs(blk[:, :, 2] - 77) < 18))
    ink = ((mx > 105) | ((mx - mn) > 40)) & ~teal
    ink[:, :PX0 - 0] &= True          # keep outside pixels for the ship row
    ys, xs = np.where(ink)
    if len(xs) == 0:
        print(f"{name}: no ink")
        continue
    # drop the far-left chrome (x < PX0-30 img = -23 guest): that is the
    # planet artwork outside the panel, not the row thumb.
    keep = xs >= PX0 - int(6 * S)
    xs2, ys2 = xs[keep], ys[keep]
    if len(xs2) == 0:
        print(f"{name}: no in-panel ink")
        continue
    print(f"{name}: ink bbox guest x {(xs2.min()-PX0)/S:7.1f}..{(xs2.max()-PX0)/S:6.1f} "
          f"(w {((xs2.max()-xs2.min())+1)/S:5.1f})  "
          f"y {(ys2.min())/S:6.1f}..{ys2.max()/S:6.1f} (h {((ys2.max()-ys2.min())+1)/S:5.1f})")
