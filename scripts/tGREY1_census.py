#!/usr/bin/env python3
"""tGREY-1 GREY-PIXEL CENSUS (D37 item 3 witness grader).

Law docs/re/_wip_tGREY1.md: the vendor paints NO per-cell opaque fill — the
planet picture shows through every tile cell (0/72 flat conv(150) patches on
the 433 composite RIGHT half). The port's deleted pass 1 filled every cell
with conv(pal 150) = (16,69,77): pre-fix this census reads ~the whole grid
box; post-fix it must read ~0.

usage: tGREY1_census.py IMG x0 y0 x1 y1 [--max-flat 0.05]
Prints flat-conv150 fraction + class-pen px count inside the box.
Exit 0 iff flat_frac <= max_flat AND pen px > 0 (overlay still paints).
"""
import sys
import numpy as np
from PIL import Image

PAL = open("extracted/ascend01/data/game.pal", "rb").read()
def conv(i):
    r, g, b = PAL[3*i], PAL[3*i+1], PAL[3*i+2]
    return np.array([(r << 2) | (r >> 4), (g << 2) | (g >> 4), (b << 2) | (b >> 4)], dtype=np.int16)

def main():
    img = sys.argv[1]
    x0, y0, x1, y1 = map(int, sys.argv[2:6])
    max_flat = 0.05
    if "--max-flat" in sys.argv:
        max_flat = float(sys.argv[sys.argv.index("--max-flat") + 1])
    a = np.asarray(Image.open(img).convert("RGB"), dtype=np.int16)
    box = a[y0:y1 + 1, x0:x1 + 1]
    flat = (np.abs(box - conv(150)).max(axis=2) <= 4)
    flat_frac = flat.mean()
    pen = np.zeros(box.shape[:2], dtype=bool)
    for idx in (12, 117, 146, 255):
        pen |= (np.abs(box - conv(idx)).max(axis=2) <= 6)
    print(f"box=({x0},{y0})-({x1},{y1}) area={box.shape[0]*box.shape[1]}")
    print(f"flat conv150 px={int(flat.sum())} frac={flat_frac:.4f} (max {max_flat})")
    print(f"class-pen px={int(pen.sum())}")
    ok = flat_frac <= max_flat and pen.sum() > 0
    print("VERDICT", "PASS" if ok else "FAIL")
    sys.exit(0 if ok else 1)

if __name__ == "__main__":
    main()
