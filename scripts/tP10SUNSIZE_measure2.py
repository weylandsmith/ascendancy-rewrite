#!/usr/bin/env python3
"""tP10-SUNSIZE witness measure 2: is the port's drawn field sun the SPRITE
(many palette colours, sparse dither) or the 3-colour fallback circles? And
does its drawn extent match suns.shp rec [star type] at scale 0.25?

Run: tP10SUNSIZE_measure2.py <shot.png> <star type index>
"""
import sys, struct, os
import numpy as np
from PIL import Image

ROOT = "/home/hrethric/projects/ascendancy"
path = sys.argv[1] if len(sys.argv) > 1 else "/tmp/tP10sunsz/sysview.png"
star_type = int(sys.argv[2]) if len(sys.argv) > 2 else -1
a = np.array(Image.open(path).convert("RGB"))
sub = a[220:256, 215:258]
cols, counts = np.unique(sub.reshape(-1, 3), axis=0, return_counts=True)
print("distinct colours in the sun neighbourhood (215..257, 220..255):", len(cols))
order = np.argsort(-counts)
for k in order[:14]:
    print("   rgb%-18s %5d px" % (str(tuple(int(v) for v in cols[k])), counts[k]))
# warm mask
ai = a.astype(np.int32)
r, g, b = ai[..., 0], ai[..., 1], ai[..., 2]
warm = (r > 120) & (r > b + 25) & (g < r + 40) & ~((r > 240) & (g > 240) & (b > 240))
ys, xs = np.nonzero(warm[220:256, 215:258])
if len(xs):
    print("warm bbox in shot: x%d..%d y%d..%d  w=%d h=%d n=%d"
          % (xs.min()+215, xs.max()+215, ys.min()+220, ys.max()+220,
             xs.max()-xs.min()+1, ys.max()-ys.min()+1, len(xs)))

if star_type >= 0:
    d = open(ROOT + "/extracted/ascend01/data/suns.shp", "rb").read()
    count, tsz = struct.unpack("<II", d[4:12])
    starts = [0x10 + tsz]
    for j in range(1, count):
        starts.append(struct.unpack("<I", d[0x10 + (j-1)*8:0x14 + (j-1)*8])[0])
    starts.append(len(d))
    k = star_type
    s = starts[k]
    s_off = s + 8 if k == 0 else s + 0x18
    b_off = s_off - 0x10
    L, T, R, B = struct.unpack("<4i", d[b_off:b_off+16])
    W, H = R - L + 1, B - T + 1
    print("suns.shp rec %d content %dx%d bbox(L,T=%d,%d) -> drawn at scale 0.25 = %.1fx%.1f"
          % (k, W, H, L, T, W*0.25, H*0.25))
    print("vendor MEASURE for rec 12 (Icarus, the t338 star): 18x19 warm bbox;")
    print("rec 12 content 76x77 -> 19.0x19.25 at 0.25 (F6 agreement to 1 px).")
