#!/usr/bin/env python3
"""t631-RSART W1: measure the vendor research INFO PANE from the t252 capture.

work/screens/t252/research_open.png is an 800x600 SCREENSHOT whose 640x480 game
viewport is letterboxed — the chrome columns at screen x 80..86 and 713..719
(bright runs at y=250) fix the viewport offset at (80,60): game x = sx-80,
game y = sy-60. Verified against the pane divider: screen 557..564 -> game
477..484, exactly the tPF-11 measured texture band x477..484.

Measures, in GAME coords, the pane (x 484..632):
  - the ring-disc bbox (orange ring pixels) -> the ring anchor
  - the tech-art bbox (the picture INSIDE the ring)
  - the text bands (green text rows) -> header / name / days / Allows / item
  - the item-art bbox below 'Allows' (the planitem sprite)
"""
import sys
from collections import Counter
from PIL import Image

SRC = sys.argv[1] if len(sys.argv) > 1 else "work/screens/t252/research_open.png"
OFFX, OFFY = 80, 60
im = Image.open(SRC).convert("RGB")
W, H = im.size
px = im.load()
if (W, H) != (800, 600):
    sys.exit(f"unexpected capture size {W}x{H}: the (80,60) viewport offset is calibrated for 800x600")

def game(x, y):
    return x - OFFX, y - OFFY

# sanity: viewport edges
col = [sum(px[x, 250]) for x in range(W)]
edges = [x for x in range(W) if col[x] > 150]
print("bright screen-x runs at y=250:", edges[:4], "...", edges[-4:])

PANEL = range(484+OFFX, 633+OFFX)
def isring(p):
    r, g, b = p
    return r > 110 and r - g > 45 and r - b > 40
def isgrn(p):
    r, g, b = p
    return g > 100 and g - r > 30 and g - b > 10
def isnonbg(p):
    return sum(p) > 60

ring = [(x, y) for y in range(40, 478) for x in PANEL if isring(px[x, y])]
if ring:
    xs = [p[0] for p in ring]; ys = [p[1] for p in ring]
    gx0, gx1 = min(xs)-OFFX, max(xs)-OFFX
    gy0, gy1 = min(ys)-OFFY, max(ys)-OFFY
    print(f"RING orange pixels: screen x {min(xs)}..{max(xs)} y {min(ys)}..{max(ys)}"
          f"  -> GAME x {gx0}..{gx1} (w {gx1-gx0+1}) y {gy0}..{gy1} (h {gy1-gy0+1})"
          f"  centre game ({(gx0+gx1)/2:.1f},{(gy0+gy1)/2:.1f})")

# green content bands inside the pane
rows = []
for y in range(40, 478):
    xs = [x for x in PANEL if isgrn(px[x, y])]
    if len(xs) > 2:
        rows.append((y, min(xs), max(xs), len(xs)))
groups = []; cur = []; prev = None
for r in rows:
    if prev is not None and r[0] - prev > 3:
        groups.append(cur); cur = []
    cur.append(r); prev = r[0]
if cur: groups.append(cur)
print("green TEXT bands (game coords):")
for g in groups:
    y0, y1 = g[0][0], g[-1][0]
    x0 = min(r[1] for r in g) - OFFX; x1 = max(r[2] for r in g) - OFFX
    print(f"  y {y0}..{y1} (h {y1-y0+1})  x {x0}..{x1} (w {x1-x0+1})")

# non-green, non-bg content (the item art / tech art colour mass)
mass = [(x, y) for y in range(40, 478) for x in PANEL
        if isnonbg(px[x, y]) and not isgrn(px[x, y]) and not isring(px[x, y])]
groups = []; cur = []; prev = None
for y in range(40, 478):
    xs = [x for x, yy in mass if yy == y]
    if len(xs) > 2:
        if prev is not None and y - prev > 3 and cur:
            groups.append(cur); cur = []
        cur.append((y, min(xs), max(xs))); prev = y
if cur: groups.append(cur)
print("non-text content bands (game coords):")
for g in groups:
    y0, y1 = g[0][0], g[-1][0]
    x0 = min(r[1] for r in g) - OFFX; x1 = max(r[2] for r in g) - OFFX
    print(f"  y {y0}..{y1} (h {y1-y0+1})  x {x0}..{x1} (w {x1-x0+1})")
