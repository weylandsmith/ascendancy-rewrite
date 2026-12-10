#!/usr/bin/env python3
"""tSYS2-DETAIL-2 F3 WITNESS FIT: the detail-row item art law (fn 0x15428:
lib WORD[0x6fd80] = planitem.shp slot 30 record = BYTE[entry+1] = THE PLANITEM
ITEM ID ITSELF, centred in the row rect by 0x2fed0). The VEGA after-frame
(work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/13_row_after.png) shows exactly ONE
detail row = item 28 'Orbital Missile Base' (slot 78 word 0x101, parent doc
F7); art ink measured x518..586 y158..210 (68x52). PREDICTION: planitem.shp
record 28 (69x54 plane) fits with high exact-colour ratio; every other record
must NOT (record-identity discriminator)."""
import glob
import os
import re
import subprocess
import sys

import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAL = os.path.join(ROOT, "extracted/ascend01/data/game.pal")
DUMP = "/tmp/tSYS2D/tframe_dump"
OUT = "/tmp/tSYS2D/planitem"
os.makedirs(OUT, exist_ok=True)

raw = np.fromfile(PAL, dtype=np.uint8).reshape(256, 3).astype(np.int16)
P = (raw << 2) | (raw >> 4)
img = np.array(Image.open(os.path.join(
    ROOT, "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/13_row_after.png")
).convert("RGB")).astype(np.int16)

# measured art-ink bbox (parent doc F11) with a small margin
X0, Y0, X1, Y1 = 505, 145, 600, 220

NREC = 39
results = []
for rec in range(NREC):
    pth = f"{OUT}/r{rec}.idx"
    out = subprocess.run([DUMP, os.path.join(ROOT, "extracted/ascend01/data/planitem.shp"),
                          str(rec), pth], capture_output=True, text=True).stdout
    m = re.search(r"w=(\d+) h=(\d+)", out)
    if not m:
        continue
    w, h = int(m.group(1)), int(m.group(2))
    p = np.fromfile(pth, dtype=np.uint8)[: w * h].reshape(h, w)
    painted = p != 0
    n = int(painted.sum())
    if n < 50:
        continue
    best = (-1.0, 0, 0)
    for sy in range(Y0, Y1 - h + 1):
        for sx in range(X0, X1 - w + 1):
            sub = img[sy:sy + h, sx:sx + w]
            hit = int((np.all(sub == P[p], axis=-1) & painted).sum()) / n
            if hit > best[0]:
                best = (hit, sx, sy)
    results.append((rec, best[0], best[1], best[2], n))

results.sort(key=lambda r: -r[1])
print("rec exact-colour  at(x,y)  painted")
for rec, hit, sx, sy, n in results:
    print(f"{rec:3d}  {hit:.4f}  ({sx},{sy})  {n}")
