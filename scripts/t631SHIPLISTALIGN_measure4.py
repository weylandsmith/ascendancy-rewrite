#!/usr/bin/env python3
"""t631-SHIPLISTALIGN measure v4: per-row art/label geometry in BOTH halves of
the witness, NORMALISED to each panel's own left edge and width so the two
scales are comparable.

Vendor panel rect (measured v2, this witness): LIGHT frame line img x155..667,
y154..537 -> guest 120,120..520,420 (windows.txt PLANLIST rect). Width 400
logical px -> vendor scale factor img/guest = (667-155)/400 = 1.28.

For the rewrite half the panel rect is found the same way (its frame is drawn
with the same tan (116,102,88) per ui.cpp t631-POPUPFRAME).
"""
import sys
import numpy as np
from PIL import Image

PATH = "work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png"
a = np.array(Image.open(PATH).convert("RGB")).astype(int)
H, W, _ = a.shape
mx, mn = a.max(axis=2), a.min(axis=2)
TEAL = ((abs(a[:, :, 0] - 16) < 16) & (abs(a[:, :, 1] - 69) < 18) &
        (abs(a[:, :, 2] - 77) < 18))
INK = ((mx > 105) | ((mx - mn) > 40)) & ~TEAL
WHITE = (mx > 185) & ((mx - mn) < 70)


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


def find_panel(x0, x1, tol):
    """Long horizontal tan frame runs -> (yleft, yright, xleft, xright)."""
    tan = ((abs(a[:, :, 0] - 116) <= tol) & (abs(a[:, :, 1] - 102) <= tol) &
           (abs(a[:, :, 2] - 88) <= tol))
    hbest = []
    for y in range(100, 580):
        r = runs(tan[y, x0:x1], 4)
        for p0, p1 in r:
            if p1 - p0 > 250:
                hbest.append((y, p0 + x0, p1 + x0))
    vbest = []
    for x in range(x0, x1):
        r = runs(tan[100:580, x], 4)
        for p0, p1 in r:
            if p1 - p0 > 200:
                vbest.append((x, p0 + 100, p1 + 100))
    return hbest, vbest


for name, x0, x1 in (("ORIGINAL", 0, 822), ("REWRITE", 822, W)):
    h, v = find_panel(x0, x1, 26)
    print(f"\n### {name} tan frame horizontals: {h[:4]}")
    print(f"### {name} tan frame verticals:   {v[:6]}")

print("\n--- per-row ink runs (image px), both halves ---")
bands = [(158, 247), (248, 339), (340, 432), (433, 524)]
for name, x0, x1 in (("ORIG", 160, 660), ("REW", 900, 1400)):
    print(f"\n== {name} x[{x0},{x1}]")
    for i, (y0, y1) in enumerate(bands):
        strip = INK[y0:y1 + 1, x0:x1]
        r = [(p0 + x0, p1 + x0) for p0, p1 in runs(strip.any(axis=0), 8)
             if p1 - p0 >= 5]
        parts = []
        for p0, p1 in r:
            segc = INK[y0:y1 + 1, p0:p1 + 1]
            wf = WHITE[y0:y1 + 1, p0:p1 + 1].sum() / max(1, segc.sum())
            parts.append(f"{p0}-{p1}(w{p1-p0+1},{'TEXT' if wf > .5 else 'ART'},wf{wf:.2f})")
        print(f" band{i} y[{y0},{y1}]: " + "  ".join(parts[:6]))
