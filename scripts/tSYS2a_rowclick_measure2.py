#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-A measure 2: the vendor row-click selection law, measured offline
from TWO banked witness pairs (no new capture):
  A) t9G CRELL  79_crell_after -> 81_row_after (clicks (543,250) row1 then
     (543,292)x2; row1 = Crell II per the banked fn_entry edx=0x2701d4)
  B) t9E VEGA   11_ve_after -> 13_row_after (click (543,268) row1 + pulses;
     row1 = Vega II per fn_entry ebx=0x80000001)
Measures per pair:
  1. hollow-rect detector over the FIELD (BatModeWnd 7..465/7..472): new
     near-white pixels in AFTER, grouped into connected boxes; report bbox,
     fill ratio (hollow => ~perimeter/area), colour.
  2. list interior (475..632, 143..393) content bbox per 84-px band +
     the scrollbar column content.
  3. right-panel TOP (466..640, 5..142) per-row non-black counts before vs
     after (where did the header/buttons go).
"""
import sys
from collections import Counter, deque
from PIL import Image

PAIRS = [
    ("CRELL", "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png",
              "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/81_row_after.png"),
    ("VEGA",  "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/11_ve_after.png",
              "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/13_row_after.png"),
]


def white(px, x, y, thr=200):
    r, g, b = px[x, y]
    return r > thr and g > thr and b > thr


def boxes_of_new_white(pa, pb, x0, y0, x1, y1):
    pts = set()
    for y in range(y0, y1):
        for x in range(x0, x1):
            if white(pb, x, y) and not white(pa, x, y):
                pts.add((x, y))
    seen = set()
    out = []
    for p in pts:
        if p in seen:
            continue
        q = deque([p]); seen.add(p); comp = []
        while q:
            x, y = q.popleft(); comp.append((x, y))
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                n = (x + dx, y + dy)
                if n in pts and n not in seen:
                    seen.add(n); q.append(n)
        out.append(comp)
    return out


for tag, fa, fb in PAIRS:
    A = Image.open(fa).convert("RGB"); B = Image.open(fb).convert("RGB")
    pa, pb = A.load(), B.load()
    print(f"===== {tag}: {fa.split('/')[-1]} -> {fb.split('/')[-1]} =====")
    comps = boxes_of_new_white(pa, pb, 7, 7, 466, 473)
    comps.sort(key=len, reverse=True)
    for comp in comps[:6]:
        xs = [p[0] for p in comp]; ys = [p[1] for p in comp]
        w = max(xs) - min(xs) + 1; h = max(ys) - min(ys) + 1
        fill = len(comp) / (w * h)
        col = Counter(pb[p] for p in comp).most_common(2)
        print(f"  new-white comp n={len(comp)} bbox=({min(xs)},{min(ys)})-"
              f"({max(xs)},{max(ys)}) w={w} h={h} fill={fill:.2f} col={col}")
    print("  -- list bands (interior 475..632) --")
    for i, y0 in enumerate((143, 227, 311)):
        y1 = y0 + 84
        for nm, px in (("before", pa), ("after", pb)):
            pts = [(x, y) for y in range(y0, y1) for x in range(475, 632)
                   if max(px[x, y]) > 8]
            if pts:
                xs = [p[0] for p in pts]; ys = [p[1] for p in pts]
                print(f"    row{i} {nm}: n={len(pts)} bbox=({min(xs)},{min(ys)})"
                      f"-({max(xs)},{max(ys)})")
            else:
                print(f"    row{i} {nm}: EMPTY")
        # scrollbar column
        for nm, px in (("before", pa), ("after", pb)):
            pts = [(x, y) for y in range(y0, y1) for x in range(620, 632)
                   if max(px[x, y]) > 8]
            if pts:
                ys = [p[1] for p in pts]
                print(f"      row{i} {nm} scrollbar col620-631: n={len(pts)} "
                      f"y {min(ys)}..{max(ys)}")
    print("  -- right-panel top rows 5..142 non-black counts --")
    for y in range(5, 142, 4):
        na = sum(1 for x in range(466, 640) if max(pa[x, y]) > 8)
        nb = sum(1 for x in range(466, 640) if max(pb[x, y]) > 8)
        print(f"    y{y:3d}: before {na:4d}  after {nb:4d}")
