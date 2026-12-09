#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2LANES-2 WITNESS 2: ASCII-class map of the region around each solved
lane dropline top, to decide whether the vendor draws a lanes.shp sprite there.

Prediction (docs/re/_wip_tSYS2LANES.md F17/F18): the kind-3 lane item draws its
shape at WORD[item+0x27]>>16 / WORD[item+0x25]>>16 (renderer 0x1a6d8) — the
SAME projected stub point the dropline starts from (updater 0x1c571/0x1c57c) —
with the item's per-frame scale (0x1c743..0x1c77d), and lanes.shp recs 1..3 are
centre-anchored bbox (-59,-59,58,59) so at the witnessed ~0.25 scale the sprite
is ~30x30 px centred on that point. The renderer draws the LINE first
(0x1a525..0x1a572) and the SPRITE SECOND (0x1a6d8), so the sprite must COVER
the top of the pal144 dropline: the visible streak's top row should coincide
with the sprite's lower edge, and the sprite body should be lanes.shp palette
colours, not background.

Classes: '.' near-black, 'L' lanes.shp-family palette entry, 'Y' pal144 (the
dropline colour), 'o' anything else.
"""
import os
import sys
from collections import Counter

from PIL import Image

RUN = "work/r1/dbg-t338-20261107-224027"
IMG = os.path.join(RUN, "10_state16_screen.png")
PAL = "extracted/ascend01/data/game.pal"
STREAKS = [((145, 265), (141, 170)), ((393, 278), (397, 219))]
LANE_PALS = {204, 194, 105, 195, 175, 206, 65, 64, 114, 80, 81, 113, 115, 218}
HALF = 26
YUP = 44


def load_pal():
    raw = open(PAL, "rb").read()
    out = []
    for i in range(len(raw) // 3):
        r, g, b = raw[3 * i], raw[3 * i + 1], raw[3 * i + 2]
        out.append((r << 2 | (r >> 4), g << 2 | (g >> 4), b << 2 | (b >> 4)))
    return out


def main():
    im = Image.open(IMG).convert("RGB")
    pal = load_pal()
    px = im.load()
    W, H = im.size

    def nearest(c):
        return min(range(len(pal)), key=lambda i: sum((a - b) ** 2
                                                      for a, b in zip(pal[i], c)))

    for (foot, top) in STREAKS:
        print(f"\n=== streak foot{foot} top{top}: map centred on the top ===")
        hist = Counter()
        rows = []
        for y in range(top[1] - YUP, top[1] + HALF):
            line = []
            for x in range(top[0] - HALF, top[0] + HALF):
                if not (0 <= x < W and 0 <= y < H):
                    line.append(" ")
                    continue
                c = px[x, y]
                i = nearest(c)
                hist[i] += 1
                if pal[i] == (0, 0, 0) or sum(c) < 60:
                    line.append(".")
                elif i == 144:
                    line.append("Y")
                elif i in LANE_PALS:
                    line.append("L")
                else:
                    line.append("o")
            rows.append("".join(line))
        for i, ln in enumerate(rows):
            mark = "<-" if (top[1] - HALF + i) == top[1] else "  "
            print(f"  y{top[1]-HALF+i:4d} {ln} {mark}")
        print("  top palette: " + ", ".join(f"pal{i}={n}"
                                            for i, n in hist.most_common(8)))
        lane_pts = [(top[0] - HALF + xi, top[1] - HALF + yi)
                    for yi, r in enumerate(rows) for xi, ch in enumerate(r)
                    if ch == "L"]
        if lane_pts:
            xs = [p[0] for p in lane_pts]
            ys = [p[1] for p in lane_pts]
            print(f"  L-class extent x {min(xs)}..{max(xs)} "
                  f"({max(xs)-min(xs)+1}px) y {min(ys)}..{max(ys)} "
                  f"({max(ys)-min(ys)+1}px) n={len(lane_pts)} "
                  f"centroid=({sum(xs)/len(xs):.1f},{sum(ys)/len(ys):.1f})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
