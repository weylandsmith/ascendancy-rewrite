#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-FRAME D43-1 measurement: what draws the FRAME around the upper-right
button cluster (Pass/Repeat/Auto y55..85, My^Items/Other^Items y103..133) in
the VENDOR capture, and why the port omits it.

Inputs (all banked, offline, zero capture):
  work/r1/dbg-t338-20261107-224027/10_state16_screen.png  (live, state word
      measured 16 by the r337 oracle -- _wip_t338 S3)
  extracted/ascend01/data/16battle.tmp rec0 (the state-16 chrome backdrop,
      _wip_tSYSSCR1 F3/F4/F5) and 16battle.shp recs 0..19 (the SHAPEFRAME
      faces, F9/F13 identity law) -- decoded as palette-index planes by
      tools/shp_pngdump into /tmp/tframe/raw{,tmp}.
  extracted/ascend01/data/game.pal (6-bit; live == (v<<2)|(v>>4), F5/F9).

Method: per-button-rect pixel attribution. Every pixel of the rect (+1px ring)
in the live capture is attributed to exactly one source:
  FACE   == the SHAPEFRAME record's colour at the corresponding record pixel
           (blit at rect + record left/top bbox per the F13 placement law)
  BACK   == the .tmp backdrop paints that screen px (nonzero index)
  BLACK  == (0,0,0)
  OTHER  == unexplained -> the frame candidate.
Prints the OTHER pixel geometry so the frame's shape/colour is measurable.
"""
import os
import struct
import sys
from collections import Counter

from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CAP = os.path.join(ROOT, "work/r1/dbg-t338-20261107-224027/10_state16_screen.png")
PAL = os.path.join(ROOT, "extracted/ascend01/data/game.pal")
RAW_SHP = "/tmp/tframe/shpout/raw/16battle--%d.idx"
RAW_TMP = "/tmp/tframe/tmpout2/raw/16battle--0.idx"
# record dims from tools/shp_pngdump stdout (verified this run)
DIMS = {0: (30, 30), 1: (14, 30), 2: (15, 30), 3: (30, 15), 4: (30, 14),
        5: (30, 30), 6: (30, 30), 7: (65, 28), 8: (67, 29), 9: (69, 30),
        10: (173, 141), 11: (173, 141), 12: (30, 30), 13: (30, 30),
        14: (30, 30), 15: (30, 30), 16: (43, 30), 17: (43, 30), 18: (43, 30),
        19: (173, 141)}
# bbox left/top of the content inside the record plane, measured tSYSSCR-1 F13
# (k7 (3,1), k8 (2,1)); every other face fit at (0,0).
BBOX = {7: (3, 1), 8: (2, 1)}
# windows.txt state-16 rects + SHAPEFRAME (verbatim, scripts/tSYS2a_windows16.py)
BTNS = [("Pass", 479, 55, 522, 85, 16), ("Repeat", 531, 55, 574, 85, 17),
        ("Auto", 583, 55, 626, 85, 18),
        ("MyItems", 479, 103, 548, 133, 7), ("OtherItems", 557, 103, 626, 133, 9),
        ("W", 479, 103, 509, 133, 12), ("S", 518, 103, 548, 133, 13),
        ("Z", 557, 103, 587, 133, 15), ("I", 596, 103, 626, 133, 14),
        # the LOWER console (the cluster the user did NOT complain about) --
        # control group: does its frame come from the .tmp backdrop?
        ("BATROTLEFT", 479, 403, 493, 433, 1), ("BATROTRIGHT", 494, 403, 509, 433, 2),
        ("BATZOOMIN", 518, 403, 548, 418, 3), ("BATZOOMOUT", 518, 419, 548, 433, 4),
        ("TOGGRID", 557, 403, 587, 433, 0), ("TOGELEV", 596, 403, 626, 433, 6),
        ("ABANDON", 479, 442, 548, 472, 8), ("RECENTER", 596, 442, 626, 472, 5)]


def pal():
    raw = open(PAL, "rb").read()
    out = []
    for i in range(256):
        r, g, b = raw[3 * i], raw[3 * i + 1], raw[3 * i + 2]
        out.append(((r << 2) | (r >> 4), (g << 2) | (g >> 4), (b << 2) | (b >> 4)))
    return out


def plane(path, w, h):
    d = open(path, "rb").read()
    if len(d) < w * h:
        return None
    return [list(d[y * w:(y + 1) * w]) for y in range(h)]


def main():
    P = pal()
    img = Image.open(CAP).convert("RGB")
    px = img.load()
    tmp = plane(RAW_TMP, 639, 479)
    if tmp is None:
        sys.exit("missing .tmp plane: " + RAW_TMP)
    recs = {}
    for k, (w, h) in DIMS.items():
        p = plane(RAW_SHP % k, w, h)
        if p:
            recs[k] = p
    print("planes: tmp %s  shp recs %s" % (len(tmp) and "639x479", sorted(recs)))

    print("\n== PER-RECT PIXEL ATTRIBUTION (live capture vs FACE record vs .tmp backdrop) ==")
    print("rect            face  BACK  BLACK  OTHER | OTHER bbox | top OTHER colours")
    for name, x0, y0, x1, y1, fr in BTNS:
        w, h = DIMS[fr]
        bl, bt = BBOX.get(fr, (0, 0))
        face = recs.get(fr)
        n_face = n_back = n_black = n_other = 0
        other_cols = Counter()
        ox = [9999, -1, 9999, -1]
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                live = px[x, y]
                idx = tmp[y][x] if tmp[y][x] else None
                attributed = False
                if face is not None:
                    rx, ry = x - (x0 + bl), y - (y0 + bt)
                    if 0 <= rx < w and 0 <= ry < h:
                        c = face[ry][rx]
                        if c and P[c] == live:
                            n_face += 1
                            attributed = True
                if not attributed and idx:
                    if P[idx] == live:
                        n_back += 1
                        attributed = True
                if not attributed and live == (0, 0, 0):
                    n_black += 1
                    attributed = True
                if not attributed:
                    n_other += 1
                    other_cols[live] += 1
                    ox[0] = min(ox[0], x); ox[1] = max(ox[1], x)
                    ox[2] = min(ox[2], y); ox[3] = max(ox[3], y)
        top = ", ".join("%s x%d" % (c, n) for c, n in other_cols.most_common(3))
        bb = "%d,%d-%d,%d" % tuple(ox) if n_other else "-"
        print("%-14s %5d %5d %6d %6d | %-16s | %s" %
              (name, n_face, n_back, n_black, n_other, bb, top))

    print("\n== BACKDROP PAINT MAP over the rail (x474..632) by y-band ==")
    for (ya, yb, label) in [(0, 50, "header y0..50"), (51, 54, "gap 51..54"),
                            (55, 85, "button row 1 (Pass/Repeat/Auto)"),
                            (86, 102, "gap 86..102"),
                            (103, 133, "button row 2 (MyItems/OtherItems)"),
                            (134, 141, "gap 134..141"),
                            (142, 394, "BatListWnd interior"),
                            (395, 402, "gap 395..402"),
                            (403, 433, "console row 1"), (434, 441, "gap 434..441"),
                            (442, 472, "console row 2"), (473, 479, "frame band")]:
        painted = 0
        tot = 0
        for y in range(ya, min(yb, 478) + 1):
            for x in range(474, 633):
                tot += 1
                if tmp[y][x]:
                    painted += 1
        print("  %-34s backdrop painted %5d / %5d" % (label, painted, tot))


if __name__ == "__main__":
    main()
