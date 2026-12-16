#!/usr/bin/env python3
"""t631-SHIPLISTALIGN v6 — the decisive apples-to-apples measurement.

Both halves of the witness show the same PLANLIST panel (vendor rect
120,120..520,420 = 400x300 guest px per windows.txt). The two halves are
scaled differently, so everything here is NORMALISED to the panel's own
width/height: a normalised unit == 1/400 of the panel width == 1 guest px.

For each row slot we report, in guest px relative to the panel's LEFT edge:
  art-left / art-right / art-width   (non-white ink, excluding the panel fill)
  label-left                         (near-white text ink)
Then the same numbers for the rewrite half. If the vendor's rows share an art
column and the rewrite's don't (or the label columns differ), that is the
defect, measured.
"""
import sys
import numpy as np
from PIL import Image

P = "work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png"
a = np.array(Image.open(P).convert("RGB")).astype(int)
H, W, _ = a.shape

# The panel fill is a flat dark navy. Find, in each half, the largest
# axis-aligned rectangle of that fill by scanning for its frame.
def fill_rect(x0, x1):
    """Largest run of near-uniform dark pixels -> (left,right,top,bottom)."""
    dark = (a[:, :, 0] < 45) & (a[:, :, 1] < 55) & (a[:, :, 2] < 75)
    best = None
    for y in range(120, 560):
        idx = np.where(dark[y, x0:x1])[0]
        if len(idx) < 100:
            continue
        s = p = idx[0]
        for x in idx[1:]:
            if x - p > 2:
                if p - s > (best[2] - best[0] if best else 0):
                    best = (s + x0, p + x0, y, y)
                s = x
            p = x
        if p - s > (best[2] - best[0] if best else 0):
            best = (s + x0, p + x0, y, y)
    if best is None:
        return None
    l, r, ytop, _ = best
    # extend vertically at the band centre
    cx = (l + r) // 2
    col = dark[:, cx]
    ys = [y for y in range(ytop, H) if col[y]]
    ys2 = [y for y in range(ytop, 0, -1) if col[y]]
    return l, r, min(ys2), max(ys)


for name, x0, x1 in (("VENDOR", 0, 822), ("REWRITE", 822, W)):
    fr = fill_rect(x0, x1)
    if fr is None:
        print(f"{name}: fill rect NOT FOUND")
        continue
    l, r, t, b = fr
    print(f"\n### {name} panel fill rect img x{l}..{r} y{t}..{b} "
          f"({r-l+1}x{b-t+1} px)")
    sx = (r - l + 1) / 400.0
    sy = (b - t + 1) / 300.0
    print(f"    scale: {sx:.5f} img px per guest px (x), {sy:.5f} (y)")
    # rows: 4 slots over 300 guest px minus the scrollbar; find row pitch from
    # the ink bands inside the panel.
    inner = a[t + 2:b - 2, l + 3:r - 20]
    mx, mn = inner.max(axis=2), inner.min(axis=2)
    ink = (mx > 105) | ((mx - mn) > 40)
    white = (mx > 185) & ((mx - mn) < 70)
    teal = ((abs(inner[:, :, 0] - 16) < 16) & (abs(inner[:, :, 1] - 69) < 18)
            & (abs(inner[:, :, 2] - 77) < 18))
    rowink = ink.sum(axis=1)
    # split into 4 equal slots over the inked vertical extent
    ys = np.where(rowink > 2)[0]
    if len(ys) == 0:
        print("    no ink")
        continue
    top, bot = int(ys.min()), int(ys.max())
    print(f"    inked rows img {top}..{bot} -> guest y {top/sx:.1f}..{bot/sx:.1f}"
          f"  pitch {(bot-top+1)/4/sy:.1f} guest")
    for i in range(4):
        y0 = int(top + i * (bot - top + 1) / 4)
        y1 = int(top + (i + 1) * (bot - top + 1) / 4) - 1
        ci = ink[y0:y1 + 1]
        cw = white[y0:y1 + 1]
        cols_ink = np.where(ci.any(axis=0))[0]
        if len(cols_ink) == 0:
            print(f"    row{i}: no ink")
            continue
        # runs
        runs, s, p = [], cols_ink[0], cols_ink[0]
        for x in cols_ink[1:]:
            if x - p > 8:
                runs.append((s, p))
                s = x
            p = x
        runs.append((s, p))
        parts = []
        for p0, p1 in runs:
            if p1 - p0 < 4:
                continue
            tot = ci[:, p0:p1 + 1].sum()
            wf = cw[:, p0:p1 + 1].sum() / max(1, tot)
            kind = "LABEL" if wf > 0.5 else "ART"
            parts.append(f"{kind} img{p0}-{p1} guest_x[{p0/sx:6.1f},{p1/sx:6.1f}]"
                         f" w{(p1-p0+1)/sx:5.1f}")
        print(f"    row{i}: " + " | ".join(parts))
