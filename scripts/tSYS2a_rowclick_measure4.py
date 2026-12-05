#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-A measure 4: anchor law of the selection box. For both witness pairs:
 - full chromatic blobs in a wide window around the white box (yellow stalk
   excluded: r>150 and g>150 and b<120), per-blob centroid + bbox
 - the white box exact rect
 - test hypotheses: box centred on blob centre? box top-left = blob centre?
 - the stalk x column under the blob/box
Also: BEFORE frames — is any box present pre-click at the same place?
"""
from collections import Counter, deque
from PIL import Image

PAIRS = [
    ("CRELL", "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png",
              "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/81_row_after.png",
              (279, 204, 303, 227)),
    ("VEGA",  "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/11_ve_after.png",
              "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/13_row_after.png",
              (231, 203, 255, 226)),
]

def yellow(p):
    r, g, b = p
    return r > 150 and g > 150 and b < 120

def chroma(p):
    mx, mn = max(p), min(p)
    return mx > 40 and (mx - mn) > 25 and not yellow(p)

def white(px, x, y):
    return px[x, y] == (255, 255, 255)

def blobs(px, x0, y0, x1, y1, pred, minn=30):
    pts = {(x, y) for y in range(y0, y1) for x in range(x0, x1) if pred(px[x, y])}
    seen = set(); out = []
    for p in pts:
        if p in seen: continue
        q = deque([p]); seen.add(p); comp = []
        while q:
            x, y = q.popleft(); comp.append((x, y))
            for d in ((1,0),(-1,0),(0,1),(0,-1)):
                n = (x+d[0], y+d[1])
                if n in pts and n not in seen:
                    seen.add(n); q.append(n)
        if len(comp) >= minn:
            xs=[c[0] for c in comp]; ys=[c[1] for c in comp]
            out.append((min(xs),min(ys),max(xs),max(ys),len(comp),
                        sum(xs)/len(comp), sum(ys)/len(comp)))
    return out

for tag, fa, fb, box in PAIRS:
    pa = Image.open(fa).convert("RGB").load()
    pb = Image.open(fb).convert("RGB").load()
    bx0, by0, bx1, by1 = box
    print(f"===== {tag}: box {(bx0,by0)}-({bx1},{by1}) =====")
    for nm, px in (("BEFORE", pa), ("AFTER", pb)):
        bs = blobs(px, bx0-60, by0-60, bx1+60, by1+60, chroma, 40)
        bs.sort(key=lambda b: -b[4])
        for b in bs[:5]:
            print(f"  {nm} blob bbox=({b[0]},{b[1]})-({b[2]},{b[3]}) n={b[4]} "
                  f"centroid=({b[5]:.1f},{b[6]:.1f}) w={b[2]-b[0]+1} h={b[3]-b[1]+1}")
        nw = sum(1 for y in range(by0-2, by1+3) for x in range(bx0-2, bx1+3)
                 if white(px, x, y))
        print(f"  {nm} white px in box+2 margin: {nw}")
    # stalk columns: yellow runs in y range below the blobs
    ys = range(by0, by1+80)
    cols = Counter()
    for y in ys:
        for x in range(bx0-30, bx1+30):
            if yellow(pb[x, y]): cols[x] += 1
    run = sorted([x for x, n in cols.items() if n > 5])
    print(f"  AFTER stalk columns (x: runlen>5): {run}")
    # what's INSIDE the box interior in AFTER ( colours)?
    cc = Counter(pb[x, y] for y in range(by0+2, by1-1) for x in range(bx0+2, bx1-1))
    print(f"  AFTER box interior colours top6: {cc.most_common(6)}")
    cc0 = Counter(pa[x, y] for y in range(by0+2, by1-1) for x in range(bx0+2, bx1-1))
    print(f"  BEFORE box interior colours top6: {cc0.most_common(6)}")
    # exact white box extent scan (longest white horizontal run near by0)
    for y in range(by0-4, by1+5):
        run = [x for x in range(bx0-8, bx1+9) if white(pb, x, y)]
        if len(run) > 12:
            print(f"    white row y={y}: x {min(run)}..{max(run)} n={len(run)}")
