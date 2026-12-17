#!/usr/bin/env python3
"""t631-SHIPBUILD2-R3: census every text band in the ORIGINAL half of the
user's ship-design comparison screenshot. Premise under test: the notes claim
a bottom button row (LOAD SCHEME / SAVE SCHEME / BUILD DISH / CLEAR GRID /
DONE) is visible in the bottom band. Measure where text actually is."""
from PIL import Image
from collections import Counter

im = Image.open('/home/hrethric/projects/ascendancy/work/r1/evidence/'
                't631-shipbuilder-screen-rewrite-vs-original.png').convert('RGB')
orig = im.crop((821, 0, 1643, 617))
s = 822 / 640.0
px = orig.load()

def is_text(p):
    r, g, b = p
    return (max(p) - min(p)) <= 26 and 70 < (0.299*r + 0.587*g + 0.114*b) < 210

prof = Counter()
for gy in range(480):
    n = 0
    for gx in range(640):
        if is_text(px[min(int(gx*s), 821), min(int(gy*s), 616)]):
            n += 1
    prof[gy] = n

bands = []
cur = None
for gy in range(480):
    if prof[gy] >= 6 and cur is None:
        cur = gy
    if prof[gy] < 6 and cur is not None:
        bands.append((cur, gy-1, sum(prof[y] for y in range(cur, gy))))
        cur = None
print("TEXT BANDS (guest y0, y1, total px):")
for b in bands:
    print('  ', b)
