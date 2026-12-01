#!/usr/bin/env python3
"""tSYSSCR-2 F3: robust disc-silhouette fit on the t338 field.
Only accept boundary points >12 px inside the field border (kills the
x=7/x=465 bevel contamination from F2). Fit an axis-aligned ellipse to the
boundary cloud by algebraic LS, then report the implied camera flattening.
Also: per-column TOP boundary (upper silhouette) and BOTTOM boundary to
check top/bottom symmetry about the fitted centre."""
import numpy as np
from PIL import Image

IMG = "work/r1/dbg-t338-20261107-224027/10_state16_screen.png"
im = Image.open(IMG).convert("RGB"); px = im.load()

def is_blue(r, g, b):
    return b > 90 and b > r + 40 and g > r + 20 and g < 220 and r < 120

mask = np.zeros((480, 640), bool)
for y in range(7, 473):
    for x in range(19, 454):   # 12 px border guard
        if is_blue(*px[x, y]):
            mask[y, x] = True

# keep the largest connected structure by row-span sanity: drop isolated planet
# blue: require the pixel's column or row to have >=6 blue px (grid lines are
# long; spheres are blobs <= ~28 px wide but their rows have few px... blobs
# survive that; instead drop pixels whose 3x3 neighbourhood has no OTHER blue
# in a LINE (grid px have horizontal or vertical neighbours).
def line_neighbour(x, y):
    return (mask[y, x-2] or mask[y, x+2] or mask[y-2, x] or mask[y+2, x])
mask2 = mask.copy()
ys, xs = np.where(mask)
for y, x in zip(ys, xs):
    if not line_neighbour(x, y):
        mask2[y, x] = False

pts = []
for y in range(7, 473):
    xs2 = np.where(mask2[y])[0]
    if len(xs2) > 2:
        pts.append((xs2[0], y)); pts.append((xs2[-1], y))
for x in range(19, 454):
    ys2 = np.where(mask2[:, x])[0]
    if len(ys2) > 2:
        pts.append((x, ys2[0])); pts.append((x, ys2[-1]))
P = np.array(pts, float)
X, Y = P[:, 0], P[:, 1]

# general conic fit
M = np.c_[X*X, X*Y, Y*Y, X, Y, np.ones(len(X))]
_, s, Vt = np.linalg.svd(M, full_matrices=True)
A, B, C, D, E, F = Vt[-1]
den = B*B - 4*A*C
cx = (2*C*D - B*E)/den; cy = (2*A*E - B*D)/den
val = A*cx*cx + B*cx*cy + C*cy*cy - F
cu, cvt = np.linalg.eig([[A, B/2], [B/2, C]])
a = np.sqrt(abs(val/cu[0])); b = np.sqrt(abs(val/cu[1]))
ang = np.degrees(np.arctan2(cvt[1, 0], cvt[0, 0]))
if a < b: a, b, ang = b, a, ang + 90
print(f"conic(center=({cx:.1f},{cy:.1f}) a={a:.1f} b={b:.1f} rot={ang:.2f} npts={len(P)}")

# residual check: distance of boundary pts from fitted ellipse
th = np.arctan2(Y - cy, X - cx)
rr = np.hypot((X-cx)/a, (Y-cy)/b)
rrr = np.sqrt((X-cx)**2 + (Y-cy)**2)
print(f"radius ratio r/a: p05={np.percentile(rrr,5):.3f} p50={np.percentile(rrr,50):.3f} p95={np.percentile(rrr,95):.3f}")

# vertical profile: top and bottom silhouette per column (clean columns only)
prof = {}
for x in range(20, 453, 4):
    ys2 = np.where(mask2[:, x])[0]
    if len(ys2) > 4:
        prof[x] = (int(ys2[0]), int(ys2[-1]))
import json
print(json.dumps(prof))
