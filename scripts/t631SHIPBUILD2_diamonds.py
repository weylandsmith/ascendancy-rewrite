#!/usr/bin/env python3
"""t631-SHIPBUILD2-A: measure the hull-grid cell OUTLINES the vendor paints
on the ship-design screen, from the user's own screenshot
(scratchpad/t631-shipbuilder-screen-rewrite-vs-original.png, right half =
the original game).

Calibration is measured, not assumed: the SHIPDESSCREEN manifest rect
(windows.txt rec 49: X0 7 Y0 114 X1 476 Y1 472) is drawn as the bright cyan
rectangle in the screenshot; its measured pixel bbox fixes the affine
image->guest map for the whole right half.

Outputs: for every cyan connected component in the design-panel interior
(image px), the guest-coordinate bbox and centre, so the diamond geometry can
be compared against the port's cell-centre law
    X = 0x193 + 36*(L+c-row),  Y = 0xa6 + 18*(L+c+row)   (tSHIPYARD-3 F6/F7)
and against kHullGridMask silhouettes.
"""
import sys
from collections import deque
import numpy as np
from PIL import Image

PNG = "/home/hrethric/projects/ascendancy/scratchpad/t631-shipbuilder-screen-rewrite-vs-original.png"

# The right half is the original. Find its content bbox from the bright frame
# family (99,208,223) and the manifest-rect rectangle.
a = np.array(Image.open(PNG).convert("RGB")).astype(int)
H, W, _ = a.shape
R = a[:, W // 2:, :]
RH, RW, _ = R.shape
cyan = (np.abs(R[:, :, 0] - 99) < 70) & (np.abs(R[:, :, 1] - 208) < 55) & \
       (np.abs(R[:, :, 2] - 223) < 55)

# Long straight frame lines (guest 639 right edge, guest 107 top of the
# status strip) fix scale; we solve sx, sy, ox, oy from the four straight
# lines found by projection.
colsum = cyan.sum(axis=0)
rowsum = cyan.sum(axis=1)
vlines = [x for x in range(RW) if colsum[x] > 0.6 * RH]
hlines = [y for y in range(RH) if rowsum[y] > 0.6 * RW]
print("straight vertical lines (right-half px):", vlines)
print("straight horizontal lines (right-half px):", hlines)

# Group adjacent lines
def group(vals):
    out = []
    cur = [vals[0]]
    for v in vals[1:]:
        if v - cur[-1] <= 2:
            cur.append(v)
        else:
            out.append(sum(cur) / len(cur))
            cur = [v]
    out.append(sum(cur) / len(cur))
    return out

vg = group(vlines) if vlines else []
hg = group(hlines) if hlines else []
print("grouped v:", vg, "grouped h:", hg)

# Connected components of cyan inside the design panel interior.
mask = np.zeros_like(cyan)
# interior: everything right of the left screen edge and left of the rail;
# the frame lines themselves are removed below by min-size + shape filter.
mask[:, :] = cyan
lab = np.zeros(mask.shape, dtype=np.int32)
comps = []
ys, xs = np.nonzero(mask)
sel = set(zip(ys.tolist(), xs.tolist()))
for y, x in sel:
    if lab[y, x]:
        continue
    q = deque([(y, x)])
    lab[y, x] = 1
    pts = []
    while q:
        cy, cx = q.popleft()
        pts.append((cy, cx))
        for dy in (-1, 0, 1):
            for dx in (-1, 0, 1):
                ny, nx = cy + dy, cx + dx
                if 0 <= ny < RH and 0 <= nx < RW and lab[ny, nx] == 0 and (ny, nx) in sel:
                    lab[ny, nx] = 1
                    q.append((ny, nx))
    comps.append(pts)

# Keep components that are NOT long straight frame lines: w < 120 px and h < 120 px
comps = [c for c in comps if len(c) >= 12
         and (max(p[1] for p in c) - min(p[1] for p in c)) < 120
         and (max(p[0] for p in c) - min(p[0] for p in c)) < 120]
comps.sort(key=lambda c: (min(p[0] for p in c), min(p[1] for p in c)))
print(f"candidate components: {len(comps)}")
for c in comps:
    yy = [p[0] for p in c]
    xx = [p[1] for p in c]
    print(f"n={len(c):4d} px  img(right-half) x {min(xx)}..{max(xx)} y {min(yy)}..{max(yy)}")
