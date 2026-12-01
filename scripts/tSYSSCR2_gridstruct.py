#!/usr/bin/env python3
"""tSYSSCR-2 F4: grid STRUCTURE measurements for the camera fit.
1) ring crossings along the vertical line x=cx (both directions from disc mid)
2) spoke crossings along horizontal rows y=const: spacing vs y -> horizon by
   extrapolation of spacing -> 0
3) sun-core position (brightest orange cluster)
Disc centre column/row from F1: cx ~ 238, mid y ~ 346.
"""
import numpy as np, json
from PIL import Image

IMG = "work/r1/dbg-t338-20261107-224027/10_state16_screen.png"
im = Image.open(IMG).convert("RGB"); px = im.load()

def is_blue(r, g, b):
    return b > 90 and b > r + 40 and g > r + 20 and g < 220 and r < 120

mask = np.zeros((480, 640), bool)
for y in range(7, 473):
    for x in range(9, 464):
        if is_blue(*px[x, y]):
            mask[y, x] = True

def crossings_col(x, y0, y1):
    out = []
    prev = False
    for y in range(y0, y1):
        hit = mask[y, max(0, x-1):x+2].any()
        if hit and not prev: out.append(y)
        prev = hit
    return out

def crossings_row(y, x0, x1):
    out = []
    prev = False
    for x in range(x0, x1):
        hit = mask[max(0, y-1):y+2, x].any()
        if hit and not prev: out.append(x)
        prev = hit
    return out

CX = 238
print("col x=238 crossings y=245..346 (FAR half):", crossings_col(CX, 245, 346))
print("col x=238 crossings y=346..460 (NEAR half):", crossings_col(CX, 346, 460))
print("row y=346 crossings x=10..462:", crossings_row(346, 10, 462))

# spoke spacing vs row: rows well below the far edge; count crossings and
# median gap in the CENTRAL x-band (avoid the crowded silhouette edges)
print("\nrow, n_crossings_centerband, median_gap")
for y in [260, 270, 280, 290, 300, 310, 320, 330, 340, 346, 360, 380, 400, 420, 436]:
    xs = crossings_row(y, 60, 420)
    if len(xs) >= 3:
        gaps = np.diff(xs)
        print(y, len(xs), float(np.median(gaps)))

# sun core: brightest orange-ish px centroid within glow bbox
best = []
for y in range(190, 260):
    for x in range(150, 355):
        r, g, b = px[x, y]
        if r > 200 and g > 120 and b < 140:  # bright core
            best.append((x, y))
if best:
    xs = [p[0] for p in best]; ys = [p[1] for p in best]
    print(f"\nsun core (r>200,g>120): n={len(best)} cx={np.mean(xs):.1f} cy={np.mean(ys):.1f} bbox x{min(xs)}..{max(xs)} y{min(ys)}..{max(ys)}")
# whitish core
best = [(x, y) for y in range(190, 260) for x in range(150, 355)
        if min(px[x, y]) > 170]
if best:
    xs = [p[0] for p in best]; ys = [p[1] for p in best]
    print(f"sun white core (min ch>170): n={len(best)} cx={np.mean(xs):.1f} cy={np.mean(ys):.1f} bbox x{min(xs)}..{max(xs)} y{min(ys)}..{max(ys)}")
