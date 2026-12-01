#!/usr/bin/env python3
"""tSYSSCR-2 F5: is the field grid a SQUARE GRID in perspective or a POLAR
web? Method: per-row and per-column crossing runs of grid-blue; a square grid
gives TWO line families visible in every row/col (alternating), a polar web
gives nonuniform angular structure. Also trace individual line segments."""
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

def runs_row(y, x0=9, x1=464):
    out = []
    s = None
    for x in range(x0, x1):
        if mask[y, x] and s is None: s = x
        elif not mask[y, x] and s is not None:
            out.append((s, x-1)); s = None
    if s is not None: out.append((s, x1-1))
    return out

def runs_col(x, y0=7, y1=473):
    out = []
    s = None
    for y in range(y0, y1):
        if mask[y, x] and s is None: s = y
        elif not mask[y, x] and s is not None:
            out.append((s, y-1)); s = None
    if s is not None: out.append((s, y1-1))
    return out

print("== column runs (x: list of y-runs) ==")
for x in [120, 160, 200, 238, 280, 320, 360]:
    rr = runs_col(x)
    print(f"x={x:3d} n={len(rr)} runs={rr}")

print("\n== row runs (y: list of x-runs) ==")
for y in [270, 300, 330, 346, 380, 410, 435]:
    rr = runs_row(y)
    print(f"y={y:3d} n={len(rr)} runs={rr}")
