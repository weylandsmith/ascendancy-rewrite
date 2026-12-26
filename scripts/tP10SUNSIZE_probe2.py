#!/usr/bin/env python3
"""tP10-SUNSIZE probe 2 (v2): ASCII mask + radial profile of the FIELD SUN,
using the palette-EXACT index map (probe1 v3).

Prints:
  (a) the sun component's ASCII mask (warm family + white core) so the SHAPE is
      visible,
  (b) per-row run extents of the component,
  (c) the radial profile (max radius per ring) to test 'round disc' vs anything
      else,
  (d) the same measure for the neighbouring warm planet (component 6) so the
      sun's size can be compared against a body of KNOWN art (planets.shp
      record drawn at the field scale) — the ratio sun/planet is the scale-law
      evidence.
"""
import numpy as np
from PIL import Image
import collections

ROOT = "/home/hrethric/projects/ascendancy"
idx = np.load("/tmp/t338_idx_exact.npy")
pal = open(ROOT + "/extracted/ascend01/data/game.pal", "rb").read()
rgbf = np.array([[(pal[3*i] << 2) | (pal[3*i] >> 4),
                  (pal[3*i+1] << 2) | (pal[3*i+1] >> 4),
                  (pal[3*i+2] << 2) | (pal[3*i+2] >> 4)] for i in range(256)], dtype=np.int32)

warm = set([15, 16, 17, 79, 80, 81, 82, 83, 84, 85, 86, 87,
            113, 114, 115, 116, 117, 118, 119, 228, 229, 230, 231, 232, 233])

def show(y0, y1, x0, x1, title):
    print("\n== %s  y%d..%d x%d..%d" % (title, y0, y1, x0, x1))
    print("     " + "".join(str((x // 10) % 10) for x in range(x0, x1)))
    for y in range(y0, y1):
        row = []
        for x in range(x0, x1):
            i = int(idx[y, x])
            if i in warm:
                row.append("#" if i in (15, 16, 17, 79, 80, 81) else "+")
            elif i == 11:      # the (186,186,186) field/grid colour
                row.append(".")
            elif rgbf[i][0] > 100 and rgbf[i][2] < 90:
                row.append(":")
            else:
                row.append(" ")
        print("%4d %s" % (y, "".join(row)))

show(222, 256, 215, 258, "SUN component (warm family) + neighbourhood")
show(208, 240, 160, 195, "neighbouring warm body (component 6, x167..185 y215..232)")

# component 8 = the sun (probe1 v3): bbox x227..244 y229..247
mask = np.zeros(idx.shape, dtype=bool)
for i in warm:
    mask |= (idx == i)
sub = np.zeros(idx.shape, dtype=bool)
sub[229:248, 227:245] = mask[229:248, 227:245]
ys, xs = np.nonzero(sub)
print("\nsun warm component: n=%d bbox x%d..%d y%d..%d  w=%d h=%d"
      % (len(xs), xs.min(), xs.max(), ys.min(), ys.max(),
         xs.max()-xs.min()+1, ys.max()-ys.min()+1))
print("row extents (y: n xmin..xmax):")
for y in range(ys.min(), ys.max()+1):
    r = np.nonzero(sub[y])[0]
    if len(r):
        print("  %d: n=%2d %d..%d" % (y, len(r), r.min(), r.max()))
# white core
core = np.zeros(idx.shape, dtype=bool)
for i in (15, 16, 17, 79, 80, 81, 87):
    core |= (idx == i)
subc = np.zeros(idx.shape, dtype=bool); subc[225:252, 220:252] = core[225:252, 220:252]
cy, cx = np.nonzero(subc)
print("core (idx 15/16/17/79/80/81/87) n=%d bbox x%d..%d y%d..%d centroid=(%.1f,%.1f)"
      % (len(cx), cx.min(), cx.max(), cy.min(), cy.max(), cx.mean(), cy.mean()))
cnt = collections.Counter(idx[sub].tolist())
print("sun warm index census:", {int(k): int(cnt[k]) for k in sorted(cnt, key=lambda k: -cnt[k])})
