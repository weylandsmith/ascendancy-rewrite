#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-A measure 5: the HEADER detail-mode law. For both witness pairs,
characterise the header region (466..640, 5..142) BEFORE vs AFTER the row
click: (a) sun-disc blob bbox+centre BEFORE in the 474..632/7..37 rect;
(b) big body-art blob bbox AFTER; (c) green text bbox rows (the name/class
lines); (d) stalk-precise anchor under the marker (yellow run per row).
"""
from collections import Counter
from PIL import Image

PAIRS = [
    ("CRELL", "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png",
              "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/81_row_after.png"),
    ("VEGA",  "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/11_ve_after.png",
              "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/13_row_after.png"),
]

def chroma(p):
    mx, mn = max(p), min(p)
    return mx > 40 and (mx - mn) > 25

def yellow(p):
    r, g, b = p
    return r > 150 and g > 150 and b < 120

def green(p):
    r, g, b = p
    return abs(r - 0) < 70 and abs(g - 170) < 60 and abs(b - 81) < 70

def bbox(px, x0, y0, x1, y1, pred):
    mnx, mny, mxx, mxy = 10**9, 10**9, -1, -1
    n = 0
    for y in range(y0, y1):
        for x in range(x0, x1):
            if pred(px[x, y]):
                n += 1
                mnx = min(mnx, x); mxx = max(mxx, x)
                mny = min(mny, y); mxy = max(mxy, y)
    return (mnx, mny, mxx, mxy, n)

for tag, fa, fb in PAIRS:
    pa = Image.open(fa).convert("RGB").load()
    pb = Image.open(fb).convert("RGB").load()
    print(f"===== {tag} header region =====")
    print("  sun disc BEFORE (474..632,5..45):", bbox(pa, 474, 5, 632, 45, chroma))
    print("  sun disc AFTER  (474..632,5..45):", bbox(pb, 474, 5, 632, 45, chroma))
    print("  big art BEFORE (466..640,45..140):", bbox(pa, 466, 45, 640, 140, chroma))
    print("  big art AFTER  (466..640,45..140):", bbox(pb, 466, 45, 640, 140, chroma))
    # green text bands per row-line
    for nm, px in (("BEFORE", pa), ("AFTER", pb)):
        rows = []
        for y in range(5, 45):
            n = sum(1 for x in range(466, 640) if green(px[x, y]))
            if n > 2:
                rows.append(y)
        print(f"  {nm} green text rows (5..45): {rows}")
    # emblem positions (green emblem ~ (0,170,81) block) left column
    for nm, px in (("BEFORE", pa), ("AFTER", pb)):
        eb = bbox(px, 466, 5, 500, 45, green)
        print(f"  {nm} emblem-ish green bbox (466..500,5..45): {eb}")
    # stalk precise under marker: yellow run rows
    print("  stalk yellow runs (y, xrange) BELOW marker:")
    for y in range(225, 260):
        xs = [x for x in range(200, 340) if yellow(pb[x, y])]
        if xs:
            print(f"    y={y}: {min(xs)}..{max(xs)} n={len(xs)}")
