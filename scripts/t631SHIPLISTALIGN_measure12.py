#!/usr/bin/env python3
"""t631-SHIPLISTALIGN v12 — DECISIVE probe: separate the ship sprite's own
ink from the planet artwork that lies OUTSIDE the panel's left frame (v11's
8-px gap merge fused them into one run starting at guest x -0.8).

Reports, per vendor row, ink runs with a 2-px merge gap, in guest px relative
to the panel's left frame (img x155), split into OUTSIDE (x<0) and INSIDE.
Also reports each row's ink extent restricted to x>=0 so the sprite's true
left edge is visible without the outside bleed.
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

print("vendor rows; guest px rel. panel-left (img 155); gap merge 2 px")
for name, (y0, y1) in zip(NAMES, SLOTS):
    blk = a[y0:y1 + 1, 0:675]
    mx, mn = blk.max(axis=2), blk.min(axis=2)
    teal = ((abs(blk[:, :, 0] - 16) < 16) & (abs(blk[:, :, 1] - 69) < 18) &
            (abs(blk[:, :, 2] - 77) < 18))
    ink = ((mx > 105) | ((mx - mn) > 40)) & ~teal
    white = (mx > 185) & ((mx - mn) < 70)
    cols = np.where(ink.any(axis=0))[0]
    runs, s, p = [], cols[0], cols[0]
    for x in cols[1:]:
        if x - p > 2:
            runs.append((s, p))
            s = x
        p = x
    runs.append((s, p))
    print(f"\n{name}")
    for u, v in runs:
        if v - u < 3:
            continue
        gx0, gx1 = (u - PX0) / S, (v - PX0) / S
        wf = white[:, u:v + 1].sum() / max(1, ink[:, u:v + 1].sum())
        tag = "OUTSIDE" if gx1 < 0 else ("LABEL" if wf > 0.5 else "art")
        print(f"   {tag:7s} g{gx0:8.1f} .. {gx1:7.1f}  w{gx1-gx0:6.1f}  wf{wf:.2f}")
