#!/usr/bin/env python3
"""t631-SHIPLISTALIGN measure v2: locate each half's PLANLIST panel frame,
then per-row art-left / art-right / label-left in IMAGE px and GUEST px.

Frame law (docs/re/_wip_t631POPUPFRAME.md W8b, measured on this witness):
LIGHT line (116,102,88) ON the rect edge, DARK shadow (67,58,49) one px
OUTSIDE. So the panel rect's left edge = leftmost column carrying the LIGHT
tan line, and the interior starts at edge+1.

Usage: t631SHIPLISTALIGN_measure2.py [witness.png]
"""
import sys
import numpy as np
from PIL import Image

PATH = sys.argv[1] if len(sys.argv) > 1 else \
    "work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png"
a = np.array(Image.open(PATH).convert("RGB")).astype(int)
H, W, _ = a.shape
SCALE = 1.284375  # image px per guest px (left half; docs/_wip_t631POPUPFRAME W8b)


def near(c, ref, tol):
    return ((abs(c[:, :, 0] - ref[0]) <= tol) &
            (abs(c[:, :, 1] - ref[1]) <= tol) &
            (abs(c[:, :, 2] - ref[2]) <= tol))


TEAL = near(a, (16, 69, 77), 14)
LIGHT = near(a, (116, 102, 88), 26)
DARK = near(a, (67, 58, 49), 22)
NAVY = (a[:, :, 0] < 40) & (a[:, :, 1] < 60) & (a[:, :, 2] < 80)

print(f"image {W}x{H}; teal px total {TEAL.sum()}")
# Where are the teal bands?
for name, x0, x1 in (("LEFT half", 0, W // 2), ("RIGHT half", W // 2, W)):
    sub = TEAL[:, x0:x1]
    ys = np.where(sub.sum(axis=1) > 40)[0]
    if len(ys):
        seg = sub[ys.min():ys.max() + 1].sum(axis=0)
        xs = np.where(seg > (ys.max() - ys.min()) * 0.5)[0]
        print(f"{name}: teal rows {ys.min()}..{ys.max()} "
              f"cols {xs.min()+x0}..{xs.max()+x0} "
              f"guest x {(xs.min()+x0)/SCALE:.1f}..{(xs.max()+x0)/SCALE:.1f}")
    else:
        print(f"{name}: no teal band")

# Panel frame: find long horizontal LIGHT runs in each half (the frame's top
# and bottom edges) restricted to y in [100, 560].
for name, x0, x1 in (("LEFT", 0, W // 2), ("RIGHT", W // 2, W)):
    print(f"\n--- {name} frame candidates (long horizontal LIGHT runs) ---")
    for y in range(100, 560):
        row = LIGHT[y, x0:x1]
        idx = np.where(row)[0]
        if len(idx) < 60:
            continue
        # longest contiguous run
        best = (0, 0)
        s = p = idx[0]
        for x in idx[1:]:
            if x - p > 3:
                if p - s > best[1] - best[0]:
                    best = (s, p)
                s = x
            p = x
        if p - s > best[1] - best[0]:
            best = (s, p)
        if best[1] - best[0] > 150:
            print(f"  y={y} x={best[0]+x0}..{best[1]+x0} len={best[1]-best[0]+1}"
                  f" guest {(best[0]+x0)/SCALE:.1f}..{(best[1]+x0)/SCALE:.1f}")
