#!/usr/bin/env python3
"""t631-SHIPLISTALIGN measure v3: ORIGINAL panel interior row geometry.

Measured anchors (v2, this witness, scale 1.284375 img px per guest px):
  PLANLIST frame LIGHT line: y=154 top, y=537 bottom, x=155 left, x=667 right
  -> guest 120,120 .. 520,420 == windows.txt PLANLIST rect (matches
     docs/re/_wip_t631POPUPFRAME.md W8b).
  Teal hover band: img rows 248..339, cols 157..615 -> guest y 193..264,
  guest x 122..479.

This script reports, per row band, the ink runs (art thumb, then label text)
in BOTH image px and guest px, plus the gap from the panel's left edge.
"""
import sys
import numpy as np
from PIL import Image

PATH = "work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png"
a = np.array(Image.open(PATH).convert("RGB")).astype(int)
H, W, _ = a.shape
S = 1.284375
PANEL_L_IMG, PANEL_R_IMG = 155, 667
TEAL = ((abs(a[:, :, 0] - 16) < 16) & (abs(a[:, :, 1] - 69) < 18) &
        (abs(a[:, :, 2] - 77) < 18))


def runs(cols, gap):
    idx = np.where(cols)[0]
    if len(idx) == 0:
        return []
    out, s, p = [], idx[0], idx[0]
    for x in idx[1:]:
        if x - p > gap:
            out.append((int(s), int(p)))
            s = x
        p = x
    out.append((int(s), int(p)))
    return out


mx = a.max(axis=2)
mn = a.min(axis=2)
INK = ((mx > 105) | ((mx - mn) > 40)) & ~TEAL
WHITE = (mx > 190) & ((mx - mn) < 60)   # near-white label text

# Row bands from the teal band: band rows 248..339 => pitch 92 img px.
# Panel interior top = 155. rows: 155..247, 248..339, 340..432, 433..525
bands = [("row0 Shipyard", 158, 247), ("row1 Ship (teal)", 248, 339),
         ("row2 Orbital Shield", 340, 432), ("row3 Orbital Missile Base", 433, 524)]
print("ORIGINAL panel: interior left img x155 (guest 120.0), right img x667 (guest 519.3)")
for name, y0, y1 in bands:
    strip = INK[y0:y1 + 1, PANEL_L_IMG + 2:PANEL_R_IMG - 40]
    r = runs(strip.any(axis=0), gap=6)
    r = [(p0 + PANEL_L_IMG + 2, p1 + PANEL_L_IMG + 2) for p0, p1 in r
         if p1 - p0 >= 4]
    print(f"\n{name}")
    for p0, p1 in r:
        g0, g1 = p0 / S, p1 / S
        # classify: art if it contains saturated colour, label if near-white
        seg = WHITE[y0:y1 + 1, p0:p1 + 1]
        segc = INK[y0:y1 + 1, p0:p1 + 1]
        wfrac = seg.sum() / max(1, segc.sum())
        kind = "TEXT" if wfrac > 0.55 else "ART "
        print(f"   img x{p0:4d}..{p1:4d} w{p1-p0+1:3d}  "
              f"guest x{g0:6.1f}..{g1:6.1f} w{(p1-p0+1)/S:5.1f}  "
              f"offset-from-panel-left guest {g0-120.0:6.1f}  {kind}"
              f" whitefrac {wfrac:.2f}")
