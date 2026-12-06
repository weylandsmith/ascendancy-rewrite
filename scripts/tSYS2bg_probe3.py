#!/usr/bin/env python3
"""tSYS2-BG probe 3 (D43 item 6): DOES THE t338 LIVE CAPTURE SHOW THE
BACKGROUND STAR DOTS THE LAW PREDICTS?

LAW (docs/re/_wip_tSYS2BG.md F1-F7): fn 0x1e698 blits, for every OTHER star
of the galaxy (T=50, star block 0x13bc5+96k, triple at +8), a cos_star.shp
sprite index 4*WORD[block+0] + class, at the pinhole-projected camera-relative
position, BEFORE the object lists. Sprites are 4x4 (types 0..3), 2x2 (types
4..9) or the 27-byte/zero-dim header-variant records (types 10..12). Class
from the distance bands 220/440/660. Camera-space z<=0 culled.

MEASURE IN THE CAPTURE (work/r1/dbg-t338-20261107-224027/10_state16_screen.png,
its save = 56.sav, camera H=-4.50 B=15831.7 DC=48.60 s0=0.04843 cx=238 per
_wip_tSYSSCR2 F9):
  (1) SMALL ISOLATED BLOBS inside BatModeWnd (7,7..465,472) away from the
      disc/grid/lanes: count, size histogram (2x2 vs 4x4), colour histogram.
      A "dot" = a connected component of 1..16 px whose bounding box <= 4x4
      and whose colour is NOT one of the grid/lanes/stalk palette families.
  (2) their radial spread vs the disc rim (R=13.98 cells -> rows 248..453):
      the law's scale says strategic units land INSIDE the disc band, so the
      dots must sit in/around the disc, NOT fill the window.
  (3) colour families: cos_star 4x4/2x2 records are 1-2 colour dots; list the
      distinct colours of the found blobs (bit-replicated palette law
      (v<<2)|(v>>4)).
"""
import os, sys
from collections import Counter
import numpy as np
from PIL import Image

RUN = "work/r1/dbg-t338-20261107-224027"
IMG = os.path.join(RUN, "10_state16_screen.png")
H, B, DC, S0, CX = -4.50, 15831.7, 48.60, 0.04843, 238.0
X0, Y0, X1, Y1 = 7, 7, 465, 472      # BatModeWnd rect (windows.txt:1181..1184)

im = Image.open(IMG).convert("RGB")
a = np.asarray(im).astype(np.int16)
print(f"image {a.shape[1]}x{a.shape[0]}")
sub = a[Y0:Y1 + 1, X0:X1 + 1]

# Background/near-black mask: everything that is NOT the teal grid family and
# not the pal144 lane yellow. Grid/bevel families are (85,125,125)/(77,113,117)/
# (125,182,182); lane yellow pal144 (211,255,8); pal114 (121,0,0).
def near(c, tol=12):
    return (np.abs(sub - np.array(c)).max(axis=2) <= tol)
grid = near((85, 125, 125)) | near((77, 113, 117)) | near((125, 182, 182)) | \
       near((211, 255, 8)) | near((121, 0, 0)) | near((0, 0, 0), 6)
cand = ~grid
print(f"non-grid candidate px in BatModeWnd: {int(cand.sum())} / {cand.size}")

# connected components of candidates, 8-neighbourhood, keep bbox<=4x4 and <=16px
lab = np.zeros(cand.shape, np.int32)
nl = 0
comps = []
ys, xs = np.nonzero(cand)
idx = {(int(y), int(x)) for y, x in zip(ys, xs)}
seen = set()
for y, x in zip(ys, xs):
    if (y, x) in seen:
        continue
    nl += 1
    stack = [(y, x)]
    seen.add((y, x))
    pts = []
    while stack:
        cy, cx = stack.pop()
        pts.append((cy, cx))
        for dy in (-1, 0, 1):
            for dx in (-1, 0, 1):
                q = (cy + dy, cx + dx)
                if q in idx and q not in seen:
                    seen.add(q)
                    stack.append(q)
    if len(pts) <= 16:
        yy = [p[0] for p in pts]
        xx = [p[1] for p in pts]
        h = max(yy) - min(yy) + 1
        w = max(xx) - min(xx) + 1
        if h <= 4 and w <= 4:
            cols = Counter(tuple(int(v) for v in sub[p]) for p in pts)
            comps.append((min(xx) + X0, min(yy) + Y0, w, h, len(pts),
                          cols.most_common(1)[0][0]))
print(f"small isolated blobs (<=4x4, <=16px): {len(comps)}")
print("size histogram:", Counter((c[2], c[3]) for c in comps))
print("colour histogram (top 12):")
for c, n in Counter(c[5] for c in comps).most_common(12):
    print(f"   {c} x{n}")
# radial spread in plane cells through the F9 camera (row -> depth)
def depth(y):
    return B / (y - H) - DC if y > H else None
rows = [c[1] for c in comps]
if rows:
    print(f"blob row range {min(rows)}..{max(rows)}  col range "
          f"{min(c[0] for c in comps)}..{max(c[0] for c in comps)}")
    print(f"disc rim rows 248..453 (R=13.98 cells); inside-rim blobs: "
          f"{sum(1 for r in rows if 248 <= r <= 453)} / {len(rows)}")
    ds = [depth(r) for r in rows if depth(r) is not None]
    if ds:
        print(f"plane-depth spread of blobs: {min(ds):.1f}..{max(ds):.1f} cells")
