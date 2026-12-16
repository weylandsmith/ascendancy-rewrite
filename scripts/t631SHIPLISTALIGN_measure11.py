#!/usr/bin/env python3
"""t631-SHIPLISTALIGN v11 — UNCLIPPED row-extent measurement.

The vendor Ship row's sprite visibly pokes past the panel's LEFT frame, so a
panel-clipped window truncates it. This measures each row's ink extent over a
window that extends 140 guest px LEFT of the panel edge, so the true sprite
left edge is visible.

Vendor frame: img x155..667 y154..537 == guest 120,120..520,420 (windows.txt
PLANLIST rect) -> 1.2800 img px per guest px; guest x = img_x/1.28 - ... we
report guest px relative to the panel LEFT edge (img x155 == 0).
Row slots: teal hover band measured img rows 248..339 => pitch 92 img px;
slots at img y 156/248/340/432 (each 92 tall).
"""
import numpy as np
from PIL import Image

P = "work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png"
a = np.array(Image.open(P).convert("RGB")).astype(int)
S = 1.28
PX0 = 155          # panel left frame (img)
X0 = max(0, PX0 - int(140 * S))   # up to 140 guest px left of the panel edge
NAMES = ["row0 Shipyard", "row1 Ship (teal band)", "row2 Orbital Shield",
         "row3 Orbital Missile Base"]
SLOTS = [(156, 247), (248, 339), (340, 431), (432, 523)]

print(f"window img x{X0}..{PX0+520} ; guest x reported relative to panel left (img {PX0})")
for name, (y0, y1) in zip(NAMES, SLOTS):
    blk = a[y0:y1 + 1, X0:PX0 + 520]
    mx, mn = blk.max(axis=2), blk.min(axis=2)
    # the panel INTERIOR fill (dark navy) and the starfield outside are both
    # dark; ink = bright or saturated. The teal hover band counts as ink only
    # where it is brighter than the band itself, so exclude the band colour.
    teal = ((abs(blk[:, :, 0] - 16) < 16) & (abs(blk[:, :, 1] - 69) < 18) &
            (abs(blk[:, :, 2] - 77) < 18))
    ink = ((mx > 105) | ((mx - mn) > 40)) & ~teal
    white = (mx > 185) & ((mx - mn) < 70)
    cols = np.where(ink.any(axis=0))[0]
    runs, s, p = [], cols[0], cols[0]
    for x in cols[1:]:
        if x - p > 8:
            runs.append((s, p))
            s = x
        p = x
    runs.append((s, p))
    out = []
    for u, v in runs:
        if v - u < 4:
            continue
        wf = white[:, u:v + 1].sum() / max(1, ink[:, u:v + 1].sum())
        g0, g1 = (u - (PX0 - X0)) / S, (v - (PX0 - X0)) / S
        out.append(("LABEL" if wf > 0.5 else "art", g0, g1, g1 - g0))
    print(f"\n{name}")
    for kind, g0, g1, w in out[:6]:
        print(f"   {kind:5s} guest x {g0:7.1f} .. {g1:7.1f}   width {w:6.1f}")
