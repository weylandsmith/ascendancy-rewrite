#!/usr/bin/env python3
"""tABILS1: find the SEAM between the two button faces in the ready-state bar
crop, and the OK bar's extent in the charging crop.

W2b predicts for ABILITYWIN (X0=60,X1=395,Y0=100,Y1=355):
  band x 68..387 (width 319), split at x=227 -> left col 159 px, right col 160.
  As a fraction of the band: seam at (227-68)/319 = 0.4984.
The two faces are adjacent bevels, so the seam shows as a vertical luminance
dip (two bevel edges touching) inside the band interior.
"""
from PIL import Image


def lum(p):
    return (p[0] + p[1] + p[2]) / 3.0


def col_profile(path, y0, y1):
    im = Image.open(path).convert("RGB")
    W, H = im.size
    px = im.load()
    prof = []
    for x in range(W):
        prof.append(sum(lum(px[x, y]) for y in range(y0, y1)) / (y1 - y0))
    return W, prof


for path, y0, y1 in (("work/r1/bar_Chamachies-special-ability-ready.png", 45, 135),
                     ("work/r1/bar_chamachies-special-ability-charging.png", 48, 130)):
    W, prof = col_profile(path, y0, y1)
    print("\n=== %s  band rows %d..%d  width %d ===" % (path, y0, y1, W))
    # coarse profile: 40 buckets
    n = 40
    step = W // n
    buckets = []
    for i in range(n):
        seg = prof[i * step:(i + 1) * step]
        buckets.append(sum(seg) / len(seg))
    mx = max(buckets) or 1
    for i, b in enumerate(buckets):
        print("  x %4d-%4d (%5.3f) %6.1f %s" % (i * step, (i + 1) * step, i * step / W,
                                                b, "#" * int(40 * b / mx)))
    # find local minima (seam candidates) away from the edges
    inner = [(x, prof[x]) for x in range(10, W - 10)]
    inner.sort(key=lambda t: t[1])
    print("  darkest interior columns:", [(x, round(v, 1), round(x / W, 4)) for x, v in inner[:12]])
