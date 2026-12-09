#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2LANES-2 WITNESS: does the vendor system view draw a lanes.shp sprite
at the TOP END of each lane dropline?

Prediction from docs/re/_wip_tSYS2LANES.md F17/F18:
  * the kind-3 lane item's sprite arm 0x1a6d8 blits lanes.shp frame
    (lane+0x23 & 3) AT the item's projected point WORD[item+0x25/+0x27],
    which the updater writes from the projected CACHED STUB (0x1c571/0x1c57c)
    = the TOP END of the dropline (the dropline runs stub -> plane foot);
  * the sprite scale is the same per-item dword the planet sprites use
    (0x1c743..0x1c77d -> item+0xf, pushed twice at 0x1a6dc/0x1a6dd), and the
    tSYS2PLANETART F5/F12 witness value for that scale in the captured states
    is ~0.25;
  * lanes.shp recs 1..3 are centre-anchored bbox (-59,-59,58,59) = 118x119
    content -> at scale 0.25 a ~30x30 px DISC centred on the stub.

The t338 witness (probe5) solved two droplines: left (145,265)->(141,170)
and right (393,278)->(397,219), both pal144. So a lanes.shp disc should sit
centred near (141,170) and (397,219), radius ~15 px, in the lanes.shp palette
families (rec0 blue pal204/194/105; bit-set frames add pal218 = (255,0,0)).

This script MEASURES the neighbourhood of each streak top: palette census, the
extent of non-background pixels, and whether that extent is disc-shaped and
~30 px wide. Prints a verdict, not a guess.
"""
import os
import sys
from collections import Counter

try:
    from PIL import Image
except ImportError:
    sys.exit("PIL missing")

RUN = "work/r1/dbg-t338-20261107-224027"
IMG = os.path.join(RUN, "10_state16_screen.png")
PAL = "extracted/ascend01/data/game.pal"

# probe5's solved streaks (docs/re/_wip_tSYS2LANES.md F15): foot -> top.
STREAKS = [((145, 265), (141, 170)), ((393, 278), (397, 219))]
# lanes.shp palette classes measured by tSYS2LANES2_lanesshp.py
LANE_PALS = {204: (20, 52, 117), 194: (16, 28, 89), 105: (24, 48, 109),
             195: (40, 28, 65), 175: (85, 89, 121), 206: (56, 77, 109),
             65: (97, 36, 24), 64: (81, 16, 0), 114: (121, 0, 0),
             80: (89, 24, 56), 81: (134, 32, 65), 113: (97, 0, 0),
             115: (142, 0, 0), 218: (255, 0, 0)}
PAL144 = (211, 255, 8)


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
    print(f"image {im.size}; palette entries {len(pal)}")

    def nearest(c):
        return min(range(len(pal)), key=lambda i: sum((a - b) ** 2
                                                      for a, b in zip(pal[i], c)))

    for (foot, top) in STREAKS:
        print(f"\n=== streak foot{foot} -> top{top} ===")
        # Confirm the streak itself (pal144 run).
        n144 = 0
        for y in range(foot[1], top[1] + 1, 3):
            c = px[top[0] + (foot[0] - top[0]) * (foot[1] - y) // max(1, (foot[1] - top[1])), y]
            if abs(c[0] - PAL144[0]) < 24 and abs(c[1] - PAL144[1]) < 24 and abs(c[2] - PAL144[2]) < 24:
                n144 += 1
        print(f"  pal144 samples along the streak column: {n144}")
        # Census a 44x44 box centred on the TOP end (the predicted disc is
        # ~30 px at scale 0.25; 44 gives margin).
        R = 22
        hist = Counter()
        pts = []
        for y in range(top[1] - R, top[1] + R):
            for x in range(top[0] - R, top[0] + R):
                if not (0 <= x < im.size[0] and 0 <= y < im.size[1]):
                    continue
                c = px[x, y]
                i = nearest(c)
                hist[i] += 1
                if i in LANE_PALS:
                    pts.append((x, y, i))
        top10 = hist.most_common(10)
        print("  top palette in the 44x44 box around the streak TOP: "
              + ", ".join(f"pal{i}={n}" for i, n in top10))
        lane_px = len(pts)
        print(f"  lanes.shp-family pixels in the box: {lane_px}")
        if lane_px > 20:
            xs = [p[0] for p in pts]
            ys = [p[1] for p in pts]
            print(f"  extent x {min(xs)}..{max(xs)} ({max(xs)-min(xs)+1} px), "
                  f"y {min(ys)}..{max(ys)} ({max(ys)-min(ys)+1} px), "
                  f"centroid ({sum(xs)/lane_px:.1f},{sum(ys)/lane_px:.1f}) "
                  f"vs predicted centre {top}")
            fill = lane_px / ((max(xs) - min(xs) + 1) * (max(ys) - min(ys) + 1))
            print(f"  bbox fill ratio {fill:.2f} (a disc ~0.785, a square 1.0)")
            red = sum(1 for p in pts if p[2] == 218)
            blue = sum(1 for p in pts if p[2] in (204, 194, 105, 195, 175, 206))
            brown = sum(1 for p in pts if p[2] in (65, 64, 114, 80, 81, 113, 115))
            print(f"  class split: pure-red pal218={red} blue-family={blue} "
                  f"brown/red-family={brown}  (frame classifier: red>0 => "
                  f"lane+0x23 bit1 set)")
        else:
            print("  VERDICT: NO lanes.shp-family disc at the streak top -> "
                  "the sprite is NOT drawn there in this capture (record the "
                  "honest negative).")
    return 0


if __name__ == "__main__":
    sys.exit(main())
