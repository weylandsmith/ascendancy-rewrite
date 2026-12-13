#!/usr/bin/env python3
"""tEVENTBTN P3: where does the notice BODY TEXT sit in the vendor witness, and
does it match the RUNTIME rect 80,120-415,375 (what fn 0x33f40 writes at
0x33fda..0x33fef) rather than the windows.txt row 60,100-395,355?

Witness work/r1/t298-run2-swallowed-popup/_raw_11_popup.png, scale 1.0
(content box img x 80..719 / y 100..579 = guest 640x480, offset (80,100)).

PREDICTIONS for the body text top (the port's cited law: help `pos 10 120` is
WINDOW-RELATIVE, and the draw box is win.x0+0xf .. win.x1-0xf per 0x5592b):
  windows.txt rect 60,100-395,355 -> text box x 75..380, text top y = 100+120 = 220
  runtime rect     80,120-415,375 -> text box x 95..400, text top y = 120+120 = 240
"""
import numpy as np
from PIL import Image

im = Image.open("work/r1/t298-run2-swallowed-popup/_raw_11_popup.png").convert("RGB")
lum = np.asarray(im).astype(int).mean(axis=2)
CX0, CY0 = 80, 100


def runs(idx, gap=4):
    out = []
    if not idx:
        return out
    s = p = idx[0]
    for v in idx[1:]:
        if v - p > gap:
            out.append((s, p))
            s = v
        p = v
    out.append((s, p))
    return out


# the message panel inside the dialog: rows between the top frame (guest y
# 120.5) and the button bar (guest y ~334) that carry light text ink on the
# dark panel, measured inside guest x 88..407.
rows = []
for g in range(130, 334):
    iy = CY0 + g
    ink = [j - CX0 for j in range(CX0 + 88, CX0 + 408) if lum[iy, j] > 140]
    if len(ink) >= 3:
        rows.append((g, min(ink), max(ink), len(ink)))
rr = [g for g, *_ in rows]
print("body-text rows (guest y) with light ink in x 88..407:")
grp = runs(rr, gap=3)
for a, b in grp:
    sub = [r for r in rows if a <= r[0] <= b]
    print("   guest y %d..%d  x extent %d..%d" % (a, b, min(r[1] for r in sub),
                                                  max(r[2] for r in sub)))
if grp:
    print("FIRST body text row: guest y %d   (windows.txt rect predicts 220;"
          " runtime rect 0x33fda predicts 240)" % grp[0][0])
    first = [r for r in rows if grp[0][0] <= r[0] <= grp[0][1]]
    print("first line x extent: %d..%d  (draw box x0 = win.x0+0xf: 75 vs 95)"
          % (min(r[1] for r in first), max(r[2] for r in first)))
