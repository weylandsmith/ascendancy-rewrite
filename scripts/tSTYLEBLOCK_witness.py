#!/usr/bin/env python3
"""tSTYLEBLOCK pixel witness — the design readout line's box and alignment.

Static law (docs/re/_wip_tSTYLEBLOCK.md F7): the readout's draw struct written
at 0x4eb0c..0x4eb1c is the literal rect {handle 0x484f8, 7, 7, 0x130=304,
0x66=102} and FUN_0002fb38 draws the text into it with flags ebx=3 (bit0 =
CENTRE: x = x0 + (boxW - textW)/2 per 0x2fc6b..0x2fc8d).

This measures the ink of the readout line on a vendor design-screen capture and
tests the centre law: left_edge == x0 + (boxW - inkW)/2.
Usage: tSTYLEBLOCK_witness.py PNG [x0 y0 x1 y1]
"""
import sys
from PIL import Image


def main():
    path = sys.argv[1]
    box = [7, 7, 304, 102]
    if len(sys.argv) > 5:
        box = [int(v) for v in sys.argv[2:6]]
    x0, y0, x1, y1 = box
    im = Image.open(path).convert('RGB')
    W, H = im.size
    px = im.load()
    print(f'image {W}x{H}  box=({x0},{y0})-({x1},{y1})  boxW={x1-x0}')

    rows = []
    for y in range(y0, y1 + 1):
        xs = [x for x in range(x0, x1 + 1) if sum(px[x, y]) > 190]
        if xs:
            rows.append((y, min(xs), max(xs)))
    if not rows:
        print('no ink in box')
        return 1
    bands, cur = [], [rows[0]]
    for r in rows[1:]:
        if r[0] - cur[-1][0] <= 3:
            cur.append(r)
        else:
            bands.append(cur)
            cur = [r]
    bands.append(cur)
    for b in bands:
        ys = [r[0] for r in b]
        lo = min(r[1] for r in b)
        hi = max(r[2] for r in b)
        inkW = hi - lo + 1
        pred = x0 + (x1 - x0 - inkW) / 2
        print(f'band rows {ys[0]}..{ys[-1]} (h={ys[-1]-ys[0]+1})  '
              f'x {lo}..{hi} inkW={inkW}  centre={(lo+hi)/2:.1f}')
        print(f'   CENTRE LAW predicts left={pred:.1f}  measured={lo}  '
              f'delta={lo-pred:+.1f}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
