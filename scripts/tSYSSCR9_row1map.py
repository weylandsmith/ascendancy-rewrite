#!/usr/bin/env python3
"""tSYSSCR-9: map the t338 row-1 OVERLAY blob (screen coords) so the BPLM arm
pixel can be chosen OUTSIDE the sphere rect {525,250,562,287}. Grey = r==g==b
(row fill 0x96-grey family + black backdrop); green = the name-text band."""
import sys
from PIL import Image
import numpy as np

path = sys.argv[1] if len(sys.argv) > 1 else \
    "work/r1/dbg-t338-20261107-224027/10_state16_screen.png"
im = np.array(Image.open(path).convert("RGB"), dtype=np.int32)
X0, Y0, W, H = 480, 220, 130, 100
sub = im[Y0:Y0 + H, X0:X0 + W]
grey = (sub[:, :, 0] == sub[:, :, 1]) & (sub[:, :, 1] == sub[:, :, 2])
green = (sub[:, :, 1] > 120) & (sub[:, :, 0] < 90) & (sub[:, :, 2] < 120)
mask = ~grey & ~green
ys, xs = np.nonzero(mask)
print("coloured blob bbox: x %d..%d y %d..%d n=%d" %
      (xs.min() + X0, xs.max() + X0, ys.min() + Y0, ys.max() + Y0, len(xs)))
ys2, xs2 = np.nonzero(green)
if len(xs2):
    print("name-green bbox: x %d..%d y %d..%d n=%d" %
          (xs2.min() + X0, xs2.max() + X0, ys2.min() + Y0, ys2.max() + Y0, len(xs2)))
print("sphere rect row1 = x525..562 y250..287 (t8 law)")
print("map (# coloured, G green, . grey) x from %d step 2, y step 2:" % X0)
for y in range(0, H, 2):
    line = ""
    for x in range(0, W, 2):
        m = mask[y:y + 2, x:x + 2]
        g = green[y:y + 2, x:x + 2]
        line += "#" if m.any() else ("g" if g.any() else ".")
    print("%3d %s" % (Y0 + y, line))
# colour census of the blob
cols, counts = np.unique(sub[mask].reshape(-1, 3), axis=0, return_counts=True)
order = np.argsort(-counts)
print("blob colour census (top 12):")
for i in order[:12]:
    print("  rgb", tuple(int(v) for v in cols[i]), "n", int(counts[i]))
