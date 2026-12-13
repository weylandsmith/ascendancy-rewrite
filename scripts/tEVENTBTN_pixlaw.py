#!/usr/bin/env python3
"""tEVENTBTN P1: pixel test of the button-band law against the banked vendor
EVENTWIN witness work/r1/t298-run2-swallowed-popup/_raw_11_popup.png
("Construction of Industrial Megafacility is complete on Cornucob I" — an
eventNN notice, i.e. an EVENTWIN TYPE 23 dialog with TWO `button` records).

CALIBRATION IS INDEPENDENT OF EVERYTHING UNDER TEST: the DOSBox content box is
measured as img x 80..719 / y 100..579 = the 640x480 guest screen at SCALE 1.0
with offset (80,100), so guest = img - offset with no fit to any dialog.

THREE HYPOTHESES FOR THE TWO NOTICE BUTTONS (guest px):
  H1 STATIC windows.txt RECTS (what the port does today): faces
     EVENTBUTTON0 70,320-180,345 and EVENTBUTTON1 275,320-385,345 -> label
     centres 125.0 / 330.0, faces 110 px wide with a 95-px GAP at 180..275.
  H2 BAND LAW ON THE windows.txt WINDOW RECT 60,100-395,355: band x 68..387,
     y 317..347, two EQUAL CONTIGUOUS columns 68..227 / 227..387, centres
     147.5 / 307.0.
  H3 BAND LAW ON THE RECT THE CODE ACTUALLY SETS: fn 0x33f40 (the help-block
     dialog opener the EVENTWIN notifier 0x2ab04 calls at 0x2ab4f) OVERWRITES
     the window rect at 0x33fda..0x33fef with X0 = 0x50 or 0x98 (80/152 by
     screen mode), Y0 = 0x78 (120), X1 = X0+0x14f (335 wide), Y1 = Y0+0xff
     (375). With X0=80: band x 88..407, y 337..367, columns 88..247.5..407,
     centres 167.75 / 327.25.
THE DISCRIMINATOR IS THE GAP: H1 predicts a 95-px gap between the faces; H2/H3
predict CONTIGUOUS faces meeting at the band mid-point. 95 px is far beyond any
measurement noise.
"""
import sys
import numpy as np
from PIL import Image

PATH = sys.argv[1] if len(sys.argv) > 1 else \
    "work/r1/t298-run2-swallowed-popup/_raw_11_popup.png"
im = Image.open(PATH).convert("RGB")
A = np.asarray(im).astype(int)
lum = A.mean(axis=2)
H, W = lum.shape

nz = lum > 16
rows = [i for i in range(H) if nz[i].sum() > 50]
cols = [j for j in range(W) if nz[:, j].sum() > 50]
CX0, CX1, CY0, CY1 = cols[0], cols[-1], rows[0], rows[-1]
SX = (CX1 - CX0 + 1) / 640.0
SY = (CY1 - CY0 + 1) / 480.0


def px(g):
    return CX0 + (g + 0.5) * SX


def gxf(i):
    return (i - CX0) / SX - 0.5


def gyf(i):
    return (i - CY0) / SY - 0.5


def runs(idx, gap=6):
    out = []
    if not idx:
        return out
    s = p = idx[0]
    for v in idx[1:]:
        if v - p > gap:
            out.append((s, p))
            s = v
        p = v
    out.append((s, p))
    return out


print("content box img x %d..%d y %d..%d -> scale %.4f/%.4f (guest 640x480)"
      % (CX0, CX1, CY0, CY1, SX, SY))

# ---- 1. the dialog's outer frame: long bright verticals / horizontals ------
light = lum > 120
colh, coltop, colbot = np.zeros(W, int), np.zeros(H, int), np.zeros(H, int)
coltop = np.zeros(W, int)
colbot = np.zeros(W, int)
for j in range(W):
    r = 0
    best = (0, 0, 0)
    for i in range(H):
        r = r + 1 if light[i, j] else 0
        if r > best[0]:
            best = (r, i - r + 1, i)
    colh[j], coltop[j], colbot[j] = best
cand = [j for j in range(int(px(40)), int(px(460))) if colh[j] > 120]
cr = runs(cand, gap=4)
print("bright vertical runs >120px inside guest x 40..460:")
for a, b in cr:
    m = (a + b) // 2
    print("   img %d..%d = guest %.1f..%.1f  height %d  y %d..%d (guest y %.0f..%.0f)"
          % (a, b, gxf(a), gxf(b), colh[m], coltop[m], colbot[m],
             gyf(coltop[m]), gyf(colbot[m])))

roww, rowl, rowr = np.zeros(H, int), np.zeros(H, int), np.zeros(H, int)
for i in range(H):
    r = 0
    best = (0, 0, 0)
    for j in range(int(px(40)), int(px(460))):
        r = r + 1 if light[i, j] else 0
        if r > best[0]:
            best = (r, j - r + 1, j)
    roww[i], rowl[i], rowr[i] = best
cand_r = [i for i in range(H) if roww[i] > 200]
rr = runs(cand_r, gap=4)
print("bright horizontal runs >200px wide:")
for a, b in rr:
    m = (a + b) // 2
    print("   img y %d..%d = guest y %.1f..%.1f  width %d  x img %d..%d (guest %.0f..%.0f)"
          % (a, b, gyf(a), gyf(b), roww[m], rowl[m], rowr[m],
             gxf(rowl[m]), gxf(rowr[m])))

# ---- 2. the dark button bar inside the dialog -----------------------------
dark = lum < 90
ix0, ix1 = int(px(60)), int(px(420))
band = [iy for iy in range(H)
        if lum[iy, ix0:ix1].size and (dark[iy, ix0:ix1].mean() > 0.9)]
br = runs(band, gap=2)
print("\ndark bar row runs (guest y, width in px):")
for a, b in br:
    print("   img y %d..%d -> guest y %.1f..%.1f (%d px tall)"
          % (a, b, gyf(a), gyf(b), b - a + 1))

# ---- 3. inside the bar: face extents and label ink ------------------------
if br:
    ya, yb = max(br, key=lambda r: r[1] - r[0])
    midy = (ya + yb) // 2
    prof = [j for j in range(ix0, ix1) if lum[midy, j] > 120]
    print("\nlight (non-face) runs across the bar at guest y %.1f: %s"
          % (gyf(midy), [(round(gxf(a), 1), round(gxf(b), 1)) for a, b in runs(prof, 3)]))
    ink = [j for j in range(ix0, ix1) if (lum[ya:yb + 1, j] > 140).any()]
    groups = runs(ink, gap=8)
    print("label ink groups in the bar:")
    for a, b in groups:
        print("   guest %6.1f .. %6.1f  CENTRE %6.1f" % (gxf(a), gxf(b), gxf((a + b) / 2.0)))
    # the faces themselves: contiguous dark runs inside the bar row
    dk = [j for j in range(ix0, ix1) if dark[midy, j]]
    print("dark face runs across the bar at guest y %.1f: %s"
          % (gyf(midy), [(round(gxf(a), 1), round(gxf(b), 1)) for a, b in runs(dk, 3)]))

print("\nPREDICTIONS (guest x):")
print("  H1 static windows.txt rects : faces 70..180 / 275..385 (95px GAP),"
      " centres 125.0 / 330.0")
print("  H2 band on rect 60,100-395,355: band 68..387 y 317..347, faces"
      " 68..227 / 227..387, centres 147.5 / 307.0")
print("  H3 band on rect 80,120-415,375: band 88..407 y 337..367, faces"
      " 88..247.5 / 247.5..407, centres 167.8 / 327.3")
