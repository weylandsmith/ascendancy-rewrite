#!/usr/bin/env python3
"""tSYSSCR-2 F1: measure the vendor state-16 left-field geometry on the t338
capture (work/r1/dbg-t338-20261107-224027/10_state16_screen.png).

Measures (all px, image coords y-down):
 1. grid-line pixel census (pal97/98/99 blue ramp family) -> per-row and
    per-column extents => horizon y, plane extent.
 2. vertical stalks (pal144 yellow family 211,255,8): columns, y-extents.
 3. sun glow disc bbox (orange family).
 4. planet sphere blobs (blue/green/red families): centroid + bbox.
Outputs JSON on stdout for fitting.
"""
import json, sys
from collections import defaultdict
from PIL import Image

IMG = "work/r1/dbg-t338-20261107-224027/10_state16_screen.png"
FIELD = (7, 7, 466, 473)  # x0,y0,x1,y1 exclusive of rail

im = Image.open(IMG).convert("RGB")
W, H = im.size
px = im.load()

def in_field(x, y):
    return FIELD[0] <= x < FIELD[2] and FIELD[1] <= y < FIELD[3]

# colour family tests
def is_blue_grid(r, g, b):
    # pal97 (20,93,142), pal98 (36,138,190), pal99 (52,182,235) + scaled ramp
    return b > 90 and b > r + 40 and g > r + 20 and g < 220 and r < 120

def is_yellow(r, g, b):
    # pal144 (211,255,8) family
    return r > 150 and g > 150 and b < 120 and abs(r - g) < 90

def is_orange(r, g, b):
    # sun glow: orange/red-ish bright
    return r > 120 and g > 40 and g < 200 and b < 110 and r > g + 30

blue_rows = defaultdict(int)     # y -> count of grid px
blue_cols = defaultdict(int)     # x -> count
blue_px = []
yellow_cols = defaultdict(list)  # x -> [ys]
orange_px = []

for y in range(FIELD[1], FIELD[3]):
    for x in range(FIELD[0], FIELD[2]):
        r, g, b = px[x, y]
        if is_blue_grid(r, g, b):
            blue_rows[y] += 1
            blue_cols[x] += 1
            blue_px.append((x, y))
        elif is_yellow(r, g, b):
            yellow_cols[x].append(y)
        elif is_orange(r, g, b):
            orange_px.append((x, y))

out = {}
ys = sorted(blue_rows)
out["blue_y_range"] = (ys[0], ys[-1]) if ys else None
out["blue_total"] = sum(blue_rows.values())
# horizon = topmost y with >= 20 blue px (single-px noise guard)
horiz = [y for y in ys if blue_rows[y] >= 20]
out["grid_top_y20"] = horiz[0] if horiz else None
out["grid_bottom_y20"] = horiz[-1] if horiz else None
# per-row x extent for a sample of rows (top, quarters, bottom)
sample_ys = [horiz[0], horiz[0]+5, horiz[0]+15, horiz[0]+40,
             (horiz[0]+horiz[-1])//2, horiz[-1]-40, horiz[-1]-15, horiz[-1]]
row_ext = {}
for y in sample_ys:
    xs = [x for (x, yy) in blue_px if yy == y]
    if xs:
        row_ext[y] = (min(xs), max(xs), len(xs))
out["row_extent"] = row_ext
# per-column y extent sample
xsr = sorted(blue_cols)
out["blue_x_range"] = (xsr[0], xsr[-1])
col_ext = {}
step = max(1, len(xsr)//24)
for x in xsr[::step]:
    yy = [y for (xx, y) in blue_px if xx == x]
    col_ext[x] = (min(yy), max(yy), len(yy))
out["col_extent"] = col_ext

# stalks: cluster columns with >=6 yellow px
stalk_cols = {x: ys2 for x, ys2 in yellow_cols.items() if len(ys2) >= 6}
# cluster contiguous columns
cols = sorted(stalk_cols)
clusters = []
cur = []
for x in cols:
    if cur and x - cur[-1] > 2:
        clusters.append(cur); cur = [x]
    else:
        cur.append(x)
if cur: clusters.append(cur)
stalks = []
for c in clusters:
    allys = [y for x in c for y in stalk_cols[x]]
    stalks.append({"xs": [c[0], c[-1]], "ytop": min(allys), "ybot": max(allys),
                   "np": len(allys)})
out["stalks"] = stalks

# orange bbox
if orange_px:
    xs = [p[0] for p in orange_px]; yy = [p[1] for p in orange_px]
    out["orange_bbox"] = (min(xs), min(yy), max(xs), max(yy), len(orange_px))

print(json.dumps(out, indent=1))
