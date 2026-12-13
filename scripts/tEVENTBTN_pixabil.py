#!/usr/bin/env python3
"""tEVENTBTN P4: does the ABILITY dialog's own witness agree with the RUNTIME
rect 80,120-415,375 (what fn 0x33f40 writes at 0x33fda..0x33fef, and 0x33f40 is
also ABILITYWIN's opener — 0x37b5e) rather than the windows.txt row
60,100-395,355?

tABILS1 calibrated its witnesses by FITTING the dialog's own frame lines to
X0=60/X1=395 (docs/re/_wip_tABILS1.md W10). Because 0x33f40 keeps the WIDTH
(X1 = X0+0x14f = 335 in BOTH hypotheses), that fit is blind to the offset: it
returns sx=1.4313 either way and only shifts ox (34.6 for X0=60, 6.0 for
X0=80). This script re-derives BOTH calibrations and scores the two hypotheses
on the two things the fit does NOT constrain:

  (a) the BUTTON LABEL centres (tABILS1 measured ink groups at img 245.0 and
      477.0 on the READY witness);
  (b) the help-text anchors: `pos 10 50` (title) and `pos 10 125` (body) are
      WINDOW-RELATIVE, so the title's top is Y0+50 and its left is X0+10 —
      70,150 under the table rect vs 90,170 under the runtime rect.

WITNESS: scratchpad/Chamachies-special-ability-ready.png (936x685, the vendor's
ability dialog with both bars visible — tABILS1 W10).
"""
import numpy as np
from PIL import Image

im = Image.open("scratchpad/Chamachies-special-ability-ready.png").convert("RGB")
A = np.asarray(im).astype(int)
lum = A.mean(axis=2)
H, W = lum.shape
light = lum > 120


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


# 1. the dialog frame (the same fit tABILS1 used) -> sx and the two candidate ox
colh, coltop = np.zeros(W, int), np.zeros(W, int)
for j in range(W):
    r = 0
    best = (0, 0)
    for i in range(H):
        r = r + 1 if light[i, j] else 0
        if r > best[0]:
            best = (r, i - r + 1)
    colh[j], coltop[j] = best
cand = [j for j in range(W) if colh[j] > 200]
cr = runs(cand, gap=4)
print("tall bright columns (img x, height, top):",
      [(a, b, colh[(a + b) // 2], coltop[(a + b) // 2]) for a, b in cr])
# tABILS1's measured frame cols: 120.5 / 600.0
fL, fR = 120.5, 600.0
SX = (fR - fL) / 335.0
ox60 = fL - 60.0 * SX
ox80 = fL - 80.0 * SX
print("frame cols %.1f/%.1f -> sx=%.4f ; ox(X0=60)=%.2f  ox(X0=80)=%.2f"
      % (fL, fR, SX, ox60, ox80))
# y fit: tABILS1 located the band rows per-image; derive oy from the frame top
roww = np.zeros(H, int)
for i in range(H):
    r = 0
    best = 0
    for j in range(int(fL), int(fR) + 1):
        r = r + 1 if light[i, j] else 0
        best = max(best, r)
    roww[i] = best
wide = [i for i in range(H) if roww[i] > (fR - fL) * 0.9]
wr = runs(wide, gap=4)
print("full-width frame rows (img y):", wr)

# 2. the button label ink groups (tABILS1 measured img 206..284 and 455..499)
print("\nlabel ink in the button band, both calibrations:")
for (ya, yb) in wr[-2:]:
    pass
band_ya, band_yb = wr[-1]
for iy in range(int(fL), H):
    pass
# use the band tABILS1 measured (img rows around the bars); find dark bar rows
dark = lum < 90
bar = [i for i in range(H) if dark[i, int(fL):int(fR)].mean() > 0.8]
br = runs(bar, gap=3)
print("dark bar row runs (img y):", br)
if br:
    ya, yb = max(br, key=lambda r: r[1] - r[0])
    ink = [j for j in range(int(fL), int(fR)) if (lum[ya:yb + 1, j] > 140).any()]
    for a, b in runs(ink, gap=8):
        c = (a + b) / 2.0
        print("   ink img %d..%d centre %.1f -> guest(X0=60) %.1f | guest(X0=80) %.1f"
              % (a, b, c, (c - ox60) / SX - 0.5, (c - ox80) / SX - 0.5))
    print("   band rows img %d..%d -> guest y: X0=60 %.1f..%.1f | X0=80 %.1f..%.1f"
          % (ya, yb, (ya - (wr[0][0] - 100 * SX)) / SX, 0, 0))
print("\nPREDICTIONS (guest x label centres, 2 armed children):")
print("  table rect  X0=60 : band 68..387   centres 147.5 / 307.0")
print("  runtime rect X0=80: band 88..407   centres 167.75 / 327.25")
