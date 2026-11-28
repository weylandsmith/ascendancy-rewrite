#!/usr/bin/env python3
"""tPL-V1g DECISIVE PROBE — does the vendor draw full-boundary tile lines on
EMPTY (pip-only, non-adjacent) tiles?

Witness: scratchpad/planet-screen-iter-433-v-original.png (user-provided
side-by-side; RIGHT half = vendor original on a SPARSE planet, unlike t254
which is fully built so every structure sprite's base plate draws diamond
edges AT the tile boundary and the capture cannot separate plate art from a
vector line pass).

Method: cluster class-pen pixels (white/red/green/blue families) in the right
half; pip cells form compact ~16x9 clusters at lattice pitch 43.5 x 21.5
(= 34/17 half-extents at 1.28x scale, per the tPL-V1 lattice law). For each
pip centre, probe the FULL (34,17)*S and INSET (32,16)*S diamond paths for
pen-mask hits (+-1 px tolerance).

RESULT (2026-11-28, this session): the 8 pip-only cells score 0/196 on BOTH
paths; the only nonzero cells (1305,360 / 1305,403) are ADJACENT to the
structure cluster (their inset hits are real overlay lines; full-path hits
there come from neighbouring sprite plates crossing the probe). => the vendor
draws NO per-tile full-boundary vector outline; the port's pass 2 was an
invention. Corroborated statically: paint fn 0x3bb19..0x3c335 has exactly
three 0x5bf71 sites (inset 0x3bd1d, tiny 0x3be13, HOVER-only 0x3bec4).

usage: tplv1g_refcap_probe.py [IMG]  (default the refcap)
"""
import sys
import numpy as np
from PIL import Image

img = sys.argv[1] if len(sys.argv) > 1 else \
    "scratchpad/planet-screen-iter-433-v-original.png"
a = np.asarray(Image.open(img).convert("RGB"), dtype=np.int16)
R, G, B = a[..., 0], a[..., 1], a[..., 2]
mask = (((R > 150) & (G > 150) & (B > 150)) |
        ((B > 120) & (B - R > 60) & (B - G > 60)) |
        ((R > 120) & (R - G > 60) & (R - B > 60)) |
        ((G > 120) & (G - R > 60) & (G - B > 60)))
mask[:, :830] = False  # right half only = vendor original

# Pip centres: compact class-pen clusters (16x9 bounding box) — enumerated by
# the cluster pass in this session; kept explicit so the probe is reviewable.
pips = [(1217, 360), (1218, 403), (1305, 360), (1305, 403), (1305, 447),
        (1392, 447), (1218, 447), (1261, 469), (1435, 468), (1305, 534),
        (1348, 512), (1435, 512)]
S = 1.28  # lattice pitch 43.5/34


def path_hit(cx, cy, hl, ht):
    n = hit = 0
    V = [(0, -ht), (-hl, 0), (0, ht), (hl, 0)]
    for e in range(4):
        ax, ay = V[e]
        bx, by = V[(e + 1) % 4]
        for s in range(49):
            x = int(round(cx + ax + (bx - ax) * s / 48))
            y = int(round(cy + ay + (by - ay) * s / 48))
            n += 1
            if mask[max(0, y - 1):y + 2, max(0, x - 1):x + 2].any():
                hit += 1
    return hit, n


tf = ti = 0
for (cx, cy) in pips:
    fh, fn = path_hit(cx, cy, 34 * S, 17 * S)
    ih, inn = path_hit(cx, cy, 32 * S, 16 * S)
    tf += fh
    ti += ih
    print(f"({cx},{cy}) full {fh:3d}/{fn} inset {ih:3d}/{inn}")
print("TOTAL full", tf, "inset", ti)
