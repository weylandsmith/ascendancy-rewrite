#!/usr/bin/env python3
"""tP15-HOTFACE-MAP sweep: is there ANY capture frame holding a STRATEGIC-MAP
toggle (TOGLANES/TOGEMPIRE/TOGSHIPS/TOGCOLONIES) under the pointer?

Why purple, not teal (F12 swept teal and got two false positives on the
galaxy-size chooser): the three map toggles that are ON by default
(windows.txt BUTTONSTATE: TOGLANES ln347=1, TOGSHIPS ln382=1, TOGCOLONIES
ln400=1, TOGEMPIRE ln365=0) render their well idx 242 as idx 80 maroon
(89,24,56) when cold-ON (t425c, 900/900 px exact), and the TYPE-25 hot arm
0x31a30's `[win+0xab] == -1` leg renders it as idx 202 (77,60,85) PURPLE. So a
hovered ON toggle is PURPLE, not teal; a hovered OFF toggle would be teal.
Sweeping for both colours in the four map rects is the direct witness hunt.

A hit is only a witness if the frame is actually the strategic map: the map
toggle rects (479..626 x 403..433, windows.txt ln342-400) sit at the SAME
screen coordinates as the system view's BatModeWnd row (BATROTLEFT..TOGELEV,
ln1211-1313), so a system-view frame also lights up. Discriminator used here:
the map screen's turn-count panel (windows.txt TURNCOUNT ln521, rect
474,7-632,43) is a black box with LED-green digits, and the map's RACECONTROLS
strip occupies 474,442-632,472; the system view paints its own rail/disc there.
This script therefore reports the hit plus a coarse screen-classification and
leaves the verdict to a vision read of the frame (F12's lesson: a colour hit in
the right rect on the WRONG screen is not a witness).

Usage: python3 scripts/tP15HOTMAP_sweep.py [root]   (default work/r1)
"""
import os
import sys
from collections import Counter
from PIL import Image

ROOT = sys.argv[1] if len(sys.argv) > 1 else "work/r1"

PURPLE = (77, 60, 85)   # game.pal idx 202 -- TYPE-25 ON + hover
TEAL = (16, 69, 77)     # game.pal idx 150 -- cold/OFF + hover
MAROON = (89, 24, 56)   # game.pal idx 80  -- ON, cold

# windows.txt ln342-400 (map) -- identical coords to the system-view BatMode
# row ln1211-1313, hence the screen-classification requirement.
RECTS = {
    "TOGLANES":   (479, 403, 509, 433),
    "TOGEMPIRE":  (518, 403, 548, 433),
    "TOGSHIPS":   (557, 403, 587, 433),
    "TOGCOLONIES": (596, 403, 626, 433),
}
# TURNCOUNT panel interior (windows.txt ln521 rect 474,7-632,43): the map
# screen's LED digits are green on black; the system view's rail header is not.
TURNPANEL = (476, 9, 630, 41)


def counts(path, rect):
    im = Image.open(path).convert("RGB")
    if im.size != (640, 480):
        return None, None
    x0, y0, x1, y1 = rect
    c = Counter()
    for y in range(y0, y1 + 1, 1):
        for x in range(x0, x1 + 1):
            c[im.getpixel((x, y))] += 1
    turn = Counter()
    tx0, ty0, tx1, ty1 = TURNPANEL
    for y in range(ty0, ty1 + 1, 2):
        for x in range(tx0, tx1 + 1, 2):
            turn[im.getpixel((x, y))] += 1
    green = sum(v for (r, g, b), v in turn.items() if g > 120 and r < 100 and b < 120)
    black = turn[(0, 0, 0)]
    return c, (green, black)


def main():
    hits = []
    n = 0
    for dirpath, _dirs, files in os.walk(ROOT):
        for fn in files:
            if not fn.lower().endswith(".png"):
                continue
            p = os.path.join(dirpath, fn)
            try:
                with Image.open(p) as im:
                    if im.size != (640, 480):
                        continue
            except Exception:
                continue
            n += 1
            rows = {}
            turn = None
            for k, r in RECTS.items():
                c, turn = counts(p, r)
                if c is None:
                    break
                rows[k] = (c[PURPLE], c[TEAL], c[MAROON])
            else:
                hot = {k: v for k, v in rows.items()
                       if v[0] > 150 or v[1] > 150}
                if hot:
                    hits.append((p, hot, rows, turn))
    print(f"scanned {n} 640x480 PNGs under {ROOT}")
    print(f"{'file':70s} {'turnpanel g/b':>14s}  hot rects (purple,teal,maroon)")
    for p, hot, rows, turn in hits[:60]:
        t = f"{turn[0]}/{turn[1]}" if turn else "?"
        hs = " ".join(f"{k}={rows[k]}" for k in RECTS)
        print(f"{p[-70:]:70s} {t:>14s}  {hs}")
    print(f"\nTOTAL HITS {len(hits)} (a hit is only a WITNESS if the frame is"
          f" the strategic map -- vision-read the listed frames before citing)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
