#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-A measure 3: QUANTIFY the row-click selection law from the two
witness pairs (CRELL t9G gB, VEGA t9E a1). Questions:
 Q1 the field marker: exact rect, border thickness, colour, and its position
    RELATIVE TO THE SPHERE it surrounds (sphere bbox = non-white non-black
    pixels inside/around the box).
 Q2 the header change: the selected-object NAME text bbox + colour; the big
    ART bbox + colour census (fit candidates: planets.shp records unscaled).
 Q3 the button rows: which of the 6 console rects got painted over / cleared.
 Q4 the list area after: content bbox + first text row bbox/colour.
Read-only; no capture.
"""
from collections import Counter
from PIL import Image

PAIRS = [
    ("CRELL", "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png",
              "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/81_row_after.png",
              (279, 204, 303, 227)),
    ("VEGA",  "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/11_ve_after.png",
              "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/13_row_after.png",
              (231, 203, 255, 226)),
]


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


def green(p):
    r, g, b = p
    return g > 110 and r < 90 and b < 130


for tag, fa, fb, box in PAIRS:
    pa = Image.open(fa).convert("RGB").load()
    pb = Image.open(fb).convert("RGB").load()
    print(f"===== {tag} =====")
    # Q1 marker geometry: border scan
    x0, y0, x1, y1 = box
    top = [x for x in range(x0 - 2, x1 + 3) if pb[x, y0] == (255, 255, 255)]
    bot = [x for x in range(x0 - 2, x1 + 3) if pb[x, y1] == (255, 255, 255)]
    lft = [y for y in range(y0 - 2, y1 + 3) if pb[x0, y] == (255, 255, 255)]
    rgt = [y for y in range(y0 - 2, y1 + 3) if pb[x1, y] == (255, 255, 255)]
    print(f"  marker top row y={y0} x {min(top)}..{max(top)} ({len(top)}px)")
    print(f"  marker bot row y={y1} x {min(bot)}..{max(bot)} ({len(bot)}px)")
    print(f"  marker left col x={x0} y {min(lft)}..{max(lft)} ({len(lft)}px)")
    print(f"  marker right col x={x1} y {min(rgt)}..{max(rgt)} ({len(rgt)}px)")
    # border thickness: check x0+1 column white count
    for dx in (0, 1, 2):
        nw = sum(1 for y in range(y0, y1 + 1) if pb[x0 + dx, y] == (255, 255, 255))
        print(f"    col x={x0+dx} white px={nw}")
    # sphere inside/around the marker: coloured (non-grey, non-black, non-white)
    def chroma(p):
        r, g, b = p
        mx, mn = max(p), min(p)
        return mx > 40 and (mx - mn) > 25
    sb = bbox(pb, x0 - 20, y0 - 20, x1 + 21, y1 + 21, chroma)
    print(f"  chromatic blob around marker: bbox={sb[:4]} n={sb[4]}")
    if sb[4]:
        cx = (sb[0] + sb[2]) / 2.0
        cy = (sb[1] + sb[3]) / 2.0
        print(f"    blob centre=({cx:.1f},{cy:.1f}) w={sb[2]-sb[0]+1} h={sb[3]-sb[1]+1}")
        print(f"    marker centre=({(x0+x1)/2:.1f},{(y0+y1)/2:.1f}) "
              f"w={x1-x0+1} h={y1-y0+1}")
    # was there chroma there BEFORE (the sphere existed pre-click)?
    sb0 = bbox(pa, x0 - 20, y0 - 20, x1 + 21, y1 + 21, chroma)
    print(f"  BEFORE chromatic blob same window: bbox={sb0[:4]} n={sb0[4]}")
    # stalk under the marker?
    stalk = [y for y in range(y1, y1 + 120) if pb[x0 + 12, y][1] > 150 and pb[x0 + 12, y][0] > 150]
    print(f"  yellow stalk px below marker at x={x0+12}: {len(stalk)} y={stalk[:3]}..{stalk[-3:] if stalk else []}")

    # Q2 header: green name text bbox in 466..640, 5..45 + art bbox 5..140
    hb = bbox(pb, 466, 5, 640, 45, green)
    hb0 = bbox(pa, 466, 5, 640, 45, green)
    print(f"  header green text AFTER bbox={hb[:4]} n={hb[4]}  BEFORE={hb0[:4]} n={hb0[4]}")
    ab = bbox(pb, 466, 5, 640, 140, chroma)
    ab0 = bbox(pa, 466, 5, 640, 140, chroma)
    print(f"  header chroma art AFTER bbox={ab[:4]} n={ab[4]}  BEFORE={ab0[:4]} n={ab0[4]}")
    cc = Counter(pb[x, y] for y in range(5, 140) for x in range(466, 640)
                 if chroma(pb[x, y]))
    print(f"  after art colours top5: {cc.most_common(5)}")

    # Q3 console rects: content count before/after per windows.txt rect
    RECTS = {"Pass": (479, 55, 522, 85), "Repeat": (531, 55, 574, 85),
             "Auto": (583, 55, 626, 85), "MyItems": (479, 103, 548, 133),
             "OtherItems": (557, 103, 626, 133),
             "ABANDON": (479, 442, 548, 472), "RECENTER": (596, 442, 626, 472),
             "TOGGRID": (557, 403, 587, 433)}
    for nm, (rx0, ry0, rx1, ry1) in RECTS.items():
        na = sum(1 for y in range(ry0, ry1) for x in range(rx0, rx1)
                 if max(pa[x, y]) > 8)
        nb = sum(1 for y in range(ry0, ry1) for x in range(rx0, rx1)
                 if max(pb[x, y]) > 8)
        nd = sum(1 for y in range(ry0, ry1) for x in range(rx0, rx1)
                 if pa[x, y] != pb[x, y])
        print(f"  rect {nm:11s} {rx0},{ry0}-{rx1},{ry1}: nonblack {na:5d} -> {nb:5d} diff={nd}")

    # Q4 list area after: content bbox + first green text row
    lb = bbox(pb, 475, 143, 632, 394, lambda p: max(p) > 8)
    lb0 = bbox(pa, 475, 143, 632, 394, lambda p: max(p) > 8)
    print(f"  list content AFTER bbox={lb[:4]} n={lb[4]}  BEFORE={lb0[:4]} n={lb0[4]}")
    gt = bbox(pb, 475, 143, 632, 394, green)
    gt0 = bbox(pa, 475, 143, 632, 394, green)
    print(f"  list green text AFTER bbox={gt[:4]} n={gt[4]}  BEFORE={gt0[:4]} n={gt0[4]}")
