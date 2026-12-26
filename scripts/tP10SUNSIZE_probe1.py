#!/usr/bin/env python3
"""tP10-SUNSIZE probe 1 (v3): palette-exact index map + sun component shape.

The t338 PNG is RGB with 203 unique colours, all present in game.pal under the
conv law (v<<2)|(v>>4) (verified 0/203 missing this probe; tSYS2LANES2-witness5
proved the same by L1 distance 0). Map RGB -> palette index EXACTLY, then
measure the FIELD sun: the connected warm/white component containing the core,
its bbox, its row extents, and an ASCII mask.

WHY: the assigned premise quotes a "195x50" glow bbox (tSYSSCR-2 F1 orange
family). That bbox is the bbox of a scattered warm-family pixel set spanning
the sun AND two neighbouring warm planets (probe v1 row extents show px at
x130..149 and x389..407 in the same rows as the sun) — it is not a sun extent.
Before hunting a size law we need the sun's REAL extent and shape.
"""
import numpy as np
from PIL import Image
import collections

ROOT = "/home/hrethric/projects/ascendancy"
IMG = ROOT + "/work/r1/dbg-t338-20261107-224027/10_state16_screen.png"
PAL = ROOT + "/extracted/ascend01/data/game.pal"

pal = open(PAL, "rb").read()
lut = {}
rgbf = np.zeros((256, 3), dtype=np.int32)
for i in range(256):
    r, g, b = int(pal[3*i]), int(pal[3*i+1]), int(pal[3*i+2])
    c = ((r << 2) | (r >> 4), (g << 2) | (g >> 4), (b << 2) | (b >> 4))
    lut.setdefault(c, i)
    rgbf[i] = c

a = np.array(Image.open(IMG).convert("RGB")).astype(np.int32)
H, W, _ = a.shape
key = (a[:, :, 0] << 16) | (a[:, :, 1] << 8) | a[:, :, 2]
lutk = np.full(1 << 24, 255, dtype=np.int16)
for (r, g, b), i in lut.items():
    lutk[(r << 16) | (g << 8) | b] = i
idx = lutk[key].astype(np.uint8)
print("unmapped px:", int((lutk[key] < 0).sum()))
np.save("/tmp/t338_idx_exact.npy", idx)

warm = np.array([15, 16, 17, 79, 80, 81, 82, 83, 84, 85, 86, 87,
                 113, 114, 115, 116, 117, 118, 119,
                 228, 229, 230, 231, 232, 233])
mask = np.isin(idx, warm)
mask[:7, :] = False; mask[473:, :] = False; mask[:, :7] = False; mask[:, 466:] = False
ys, xs = np.nonzero(mask)
print("warm-family px in BatModeWnd n=%d bbox x%d..%d y%d..%d"
      % (len(xs), xs.min(), xs.max(), ys.min(), ys.max()))
cnt = collections.Counter(idx[mask].tolist())
print("census:", {int(k): int(cnt[k]) for k in sorted(cnt, key=lambda k: -cnt[k])})

# connected components, 8-neighbour with 2-px dilation so a dithered skirt links
d = mask.copy()
for _ in range(2):
    d2 = d.copy()
    d2[1:, :] |= d[:-1, :]; d2[:-1, :] |= d[1:, :]
    d2[:, 1:] |= d[:, :-1]; d2[:, :-1] |= d[:, 1:]
    d2[1:, 1:] |= d[:-1, :-1]; d2[1:, :-1] |= d[:-1, 1:]
    d2[:-1, 1:] |= d[1:, :-1]; d2[:-1, :-1] |= d[1:, 1:]
    d = d2
lab = np.zeros(d.shape, dtype=np.int32)
cur = 0
stack = []
for y in range(d.shape[0]):
    for x in range(d.shape[1]):
        if d[y, x] and lab[y, x] == 0:
            cur += 1
            stack.append((y, x)); lab[y, x] = cur
            while stack:
                cy, cx = stack.pop()
                for dy in (-1, 0, 1):
                    for dx in (-1, 0, 1):
                        ny, nx = cy + dy, cx + dx
                        if 0 <= ny < d.shape[0] and 0 <= nx < d.shape[1] and d[ny, nx] and lab[ny, nx] == 0:
                            lab[ny, nx] = cur
                            stack.append((ny, nx))
sizes = [(int((lab == k).sum() & 0), k) for k in range(1, cur + 1)]
sizes.sort(reverse=True)
print("components:", cur)
for n, k in sizes[:8]:
    comp = (lab == k) & mask
    yy, xx = np.nonzero(comp)
    if len(xx) == 0:
        continue
    print("comp %d warm_px=%d bbox x%d..%d y%d..%d w=%d h=%d centroid=(%.1f,%.1f)"
          % (k, len(xx), xx.min(), xx.max(), yy.min(), yy.max(),
             xx.max() - xx.min() + 1, yy.max() - yy.min() + 1, xx.mean(), yy.mean()))
