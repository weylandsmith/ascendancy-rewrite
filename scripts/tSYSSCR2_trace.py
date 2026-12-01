#!/usr/bin/env python3
"""tSYSSCR-2 F6b: TRACE individual grid curves to settle square-vs-polar.
For seed ladder rows at x=238, trace the curve left and right: at each x step
find the nearest grid-blue y within +-6. Print curve shapes."""
import numpy as np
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

def trace(y0, x0, direction, max_steps=1000):
    pts = []
    y = float(y0); x = x0
    for _ in range(max_steps):
        x += direction
        if x < 9 or x > 463: break
        best = None
        for dy in range(-6, 7):
            yy = int(round(y)) + dy
            if 7 <= yy < 473 and mask[yy, x]:
                if best is None or abs(dy) < abs(best - y):
                    best = yy
        if best is None:
            # gap jump: try skipping 3 px
            found = False
            for gap in range(2, 5):
                x2 = x + direction*gap
                if x2 < 9 or x2 > 463: break
                for dy in range(-6, 7):
                    yy = int(round(y)) + dy
                    if 7 <= yy < 473 and mask[yy, x2]:
                        if best is None or abs(yy - y) < abs(best - y):
                            best = yy; x = x2; found = True
                if found: break
            if not found:
                break
        else:
            # avoid sticking on vertical spine: require not a vertical run
            col = mask[max(7,int(round(y))-6):int(round(y))+7, x]
            y = best
        pts.append((x, y))
    return pts

for y0 in [253, 270, 291, 315, 343, 359, 385, 417, 440]:
    left = trace(y0, 238, -1)
    right = trace(y0, 238, +1)
    L = left[::max(1, len(left)//8)] if left else []
    R = right[::max(1, len(right)//8)] if right else []
    print(f"seed y={y0} x238: left n={len(left)} pts={[(x,int(y)) for x,y in L]}")
    print(f"{'':16s} right n={len(right)} pts={[(x,int(y)) for x,y in R]}")
