#!/usr/bin/env python3
"""t631-R3 step 8: locate the rewrite half's light strip precisely (which rows,
which x range, which colours) so R3b names the drawing call, and confirm the
strip's y-range against the removed vector rect 7,114..476,472."""
from PIL import Image
from collections import Counter

im = Image.open('/home/hrethric/projects/ascendancy/work/r1/evidence/'
                't631-shipbuilder-screen-rewrite-vs-original.png').convert('RGB')
s = 822 / 640.0
L = im.crop((0, 0, 821, 617))
px = L.load()
rows = {}
for gy in range(455, 479):
    c = Counter()
    xs = []
    for gx in range(0, 640):
        p = px[min(int(gx*s), 820), min(int(gy*s), 616)]
        if sum(p) > 200:
            c[p] += 1
            xs.append(gx)
    rows[gy] = (sum(c.values()), (xs[0] if xs else None, xs[-1] if xs else None),
                c.most_common(3))
for gy in sorted(rows):
    print(gy, rows[gy])
