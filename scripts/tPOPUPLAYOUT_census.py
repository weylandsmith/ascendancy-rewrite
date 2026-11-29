#!/usr/bin/env python3
# tPOPUPLAYOUT-1 pixel census (D37 item 4 witness).
# Measures a popup screenshot region: text ink rows/bands, per-band ink
# centre vs the box centre, and overflow past the box edges.
# Usage: tPOPUPLAYOUT_census.py PNG X0 Y0 X1 Y1 [--button-band YTOP]
# Exit 0 = centred (|offset|<=6 per band), no overflow, >=1 band; the
# caller decides the band-count expectation (square popup = 2+, EVENTWIN
# completion line = 1+).
import sys
from PIL import Image

def main():
    png = sys.argv[1]
    x0, y0, x1, y1 = map(int, sys.argv[2:6])
    bandtop = None
    if '--button-band' in sys.argv:
        bandtop = int(sys.argv[sys.argv.index('--button-band') + 1])
    im = Image.open(png).convert('RGB')
    cx = (x0 + x1) / 2.0
    rows = []
    for y in range(y0, y1 + 1):
        if bandtop is not None and y >= bandtop:
            break
        xs = [x for x in range(x0, x1 + 1)
              if sum(im.getpixel((x, y))) > 250]
        rows.append((y, xs))
    bands = []
    cur = []
    for y, xs in rows:
        if len(xs) >= 2:
            cur.append((y, xs))
        else:
            if len(cur) >= 3:
                bands.append(cur)
            cur = []
    if len(cur) >= 3:
        bands.append(cur)
    ok = True
    print(f"box {x0},{y0}..{x1},{y1} centre_x {cx:.1f} bands {len(bands)}")
    for b in bands:
        ys = [y for y, _ in b]
        xs = [x for _, row in b for x in row]
        c = (min(xs) + max(xs)) / 2.0
        off = c - cx
        overflow = min(xs) <= x0 or max(xs) >= x1
        status = "OK" if abs(off) <= 6 and not overflow else "BAD"
        if status != "OK":
            ok = False
        print(f"  band y {min(ys)}..{max(ys)} ink x {min(xs)}..{max(xs)} "
              f"centre {c:.1f} offset {off:+.1f} overflow={overflow} {status}")
    if not bands:
        print("BAD: no text bands found")
        ok = False
    print("CENSUS", "PASS" if ok else "FAIL")
    sys.exit(0 if ok else 1)

main()
