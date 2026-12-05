#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-A: measure what the vendor row-CLICK does to the state-16 right
panel, from the banked t9G CRELL witness pair (79_crell_after = view entry
before any row click; 81_row_after = after clicks (543,250)+(543,292)x2, all
inside row 1 = Crell II). Offline, zero capture.

Reports:
  1. row-band diff census (which bands of the BatListWnd changed)
  2. the right-panel TOP region (466..640, 5..142) before/after: colour
     census per band + non-black bbox, to localise the detail panel
  3. the FIELD selection marker: pixels that are near-white in AFTER and not
     in BEFORE inside BatModeWnd (7..465, 7..472) -> bbox + shape
  4. is the after list area pure black?
"""
from PIL import Image

D = "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/"
A = Image.open(D + "79_crell_after.png").convert("RGB")
B = Image.open(D + "81_row_after.png").convert("RGB")
pa, pb = A.load(), B.load()
W, H = A.size


def bbox_nonblack(px, x0, y0, x1, y1, thr=8):
    mnx, mny, mxx, mxy = 10**9, 10**9, -1, -1
    n = 0
    for y in range(y0, y1):
        for x in range(x0, x1):
            r, g, b = px[x, y]
            if max(r, g, b) > thr:
                n += 1
                mnx = min(mnx, x); mxx = max(mxx, x)
                mny = min(mny, y); mxy = max(mxy, y)
    return (mnx, mny, mxx, mxy, n)


print("== 1. BatListWnd row-band diff (x 474..639) ==")
bands = [(142, 226), (226, 310), (310, 394)]
for (y0, y1) in bands:
    n = sum(1 for y in range(y0, y1) for x in range(474, 640) if pa[x, y] != pb[x, y])
    na = sum(1 for y in range(y0, y1) for x in range(474, 640)
             if max(pa[x, y]) > 8)
    nb = sum(1 for y in range(y0, y1) for x in range(474, 640)
             if max(pb[x, y]) > 8)
    print(f"  band y{y0}..{y1}: diff={n} nonblack_before={na} nonblack_after={nb}")

print("== 2. right-panel top region (466..640, 5..142) ==")
for nm, px in (("before", pa), ("after", pb)):
    for (y0, y1, tag) in ((5, 45, "header 5..45"), (50, 100, "btnrow1 50..100"),
                          (100, 140, "btnrow2 100..140")):
        bb = bbox_nonblack(px, 466, y0, 640, y1)
        print(f"  {nm} {tag}: bbox={bb[:4]} n={bb[4]}")

print("== 2b. after: colour census of the top region rows 50..140 ==")
from collections import Counter
c = Counter()
for y in range(48, 140):
    for x in range(466, 640):
        c[pb[x, y]] += 1
for col, n in c.most_common(8):
    print(f"    {col} x{n}")

print("== 3. field selection marker (white-ish, in BatModeWnd 7..465/7..472) ==")
for nm, px in (("before", pa), ("after", pb)):
    mnx, mny, mxx, mxy = 10**9, 10**9, -1, -1
    n = 0
    for y in range(7, 473):
        for x in range(7, 466):
            r, g, b = px[x, y]
            if r > 200 and g > 200 and b > 200:
                n += 1
                mnx = min(mnx, x); mxx = max(mxx, x)
                mny = min(mny, y); mxy = max(mxy, y)
    print(f"  {nm}: near-white px={n} bbox={(mnx, mny, mxx, mxy)}")

print("  diff-only white in AFTER (new white px):")
mnx, mny, mxx, mxy = 10**9, 10**9, -1, -1
n = 0
pts = []
for y in range(7, 473):
    for x in range(7, 466):
        ra, ga, ba = pa[x, y]
        rb, gb, bb = pb[x, y]
        if rb > 200 and gb > 200 and bb > 200 and not (ra > 200 and ga > 200 and ba > 200):
            n += 1
            mnx = min(mnx, x); mxx = max(mxx, x)
            mny = min(mny, y); mxy = max(mxy, y)
            pts.append((x, y))
print(f"    n={n} bbox={(mnx, mny, mxx, mxy)}")
if 0 < n <= 400:
    # print the shape as a coarse ascii map
    if mxx >= mnx and mxy >= mny:
        rows = {}
        for (x, y) in pts:
            rows.setdefault(y, []).append(x)
        for y in sorted(rows):
            print(f"    y{y}: {min(rows[y])}..{max(rows[y])} n={len(rows[y])}")

print("== 4. after list interior pure black? ==")
nb = Counter()
for y in range(143, 393):
    for x in range(475, 632):
        nb[pb[x, y]] += 1
print("   top colours:", nb.most_common(5))
