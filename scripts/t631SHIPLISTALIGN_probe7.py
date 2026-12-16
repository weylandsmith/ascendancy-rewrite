#!/usr/bin/env python3
"""Find the rewrite half's PLANLIST panel frame: scan row y=300 for the
dark navy fill (8,12,20 @235 alpha over the starfield) and the tan edge
(116,102,88) / shadow (67,58,49) columns."""
import numpy as np
from PIL import Image

P = "work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png"
a = np.array(Image.open(P).convert("RGB")).astype(int)
H, W, _ = a.shape

for y in (200, 300, 450):
    print(f"--- y={y}: runs of navy-ish fill (r<30,g<40,b<60) in x>=822 ---")
    navy = (a[y, :, 0] < 30) & (a[y, :, 1] < 42) & (a[y, :, 2] < 64)
    idx = np.where(navy)[0]
    idx = idx[idx >= 822]
    if len(idx) == 0:
        print("  none")
        continue
    s = p = idx[0]
    for x in idx[1:]:
        if x - p > 3:
            if p - s > 40:
                print(f"  x {s}..{p} len {p-s+1}")
            s = x
        p = x
    if p - s > 40:
        print(f"  x {s}..{p} len {p-s+1}")

# column scan at the panel mid-x to find top/bottom frame
print("--- vertical frame scan ---")
for x in (900, 1000, 1100):
    navy = (a[:, x, 0] < 30) & (a[:, x, 1] < 42) & (a[:, x, 2] < 64)
    idx = np.where(navy)[0]
    if len(idx):
        print(f"  x={x}: navy rows {idx.min()}..{idx.max()}")
