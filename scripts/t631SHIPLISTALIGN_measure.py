#!/usr/bin/env python3
"""t631-SHIPLISTALIGN: measure the orbital build-list row art column and the
label column in BOTH halves of the witness screenshot.

Method (no LLM vision guessing): detect INK (non-background, non-teal-band)
pixel columns inside each row's vertical band, then find the ink runs. The
first ink run after the panel's left inner edge is the art thumbnail; the
label text run is the next ink run to its right (text is near-white).

Usage: t631SHIPLISTALIGN_measure.py [witness.png]
"""
import sys
import numpy as np
from PIL import Image

PATH = sys.argv[1] if len(sys.argv) > 1 else \
    "work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png"

a = np.array(Image.open(PATH).convert("RGB")).astype(int)
H, W, _ = a.shape
print(f"image {W}x{H}")

TEAL = (16, 69, 77)


def teal_mask(a):
    return ((abs(a[:, :, 0] - TEAL[0]) < 14) &
            (abs(a[:, :, 1] - TEAL[1]) < 16) &
            (abs(a[:, :, 2] - TEAL[2]) < 16))


def ink_mask(a):
    """Non-background pixels: anything bright enough or saturated enough to be
    art/text, excluding the navy panel fill and the teal hover band."""
    mx = a.max(axis=2)
    mn = a.min(axis=2)
    bright = mx > 110
    sat = (mx - mn) > 45
    m = bright | sat
    m &= ~teal_mask(a)
    return m


def runs(cols, gap=3):
    """Collapse a boolean column vector into [x0,x1] runs allowing `gap`."""
    idx = np.where(cols)[0]
    if len(idx) == 0:
        return []
    out = []
    s = p = idx[0]
    for x in idx[1:]:
        if x - p > gap:
            out.append((int(s), int(p)))
            s = x
        p = x
    out.append((int(s), int(p)))
    return out


def analyse(name, x_lo, x_hi, bands):
    print(f"\n=== {name}  x[{x_lo},{x_hi}] ===")
    tm = teal_mask(a)
    # locate the hover band inside this half
    sub = tm[:, x_lo:x_hi]
    rowcount = sub.sum(axis=1)
    ys = [y for y in range(H) if rowcount[y] > 0.6 * max(1, rowcount.max())
          and rowcount[y] > 60]
    band = None
    if ys:
        bx = np.where(tm[:, x_lo:x_hi][min(ys):max(ys) + 1].sum(axis=0) > 0)[0]
        band = (min(ys), max(ys), int(bx.min()) + x_lo, int(bx.max()) + x_lo)
        print(f"teal hover band rows {band[0]}..{band[1]} "
              f"x {band[2]}..{band[3]}")
    im = ink_mask(a)
    for label, y0, y1 in bands:
        strip = im[y0:y1 + 1, x_lo:x_hi].any(axis=0)
        rr = runs(strip, gap=4)
        # drop runs narrower than 4 px (specks)
        rr = [(p0, p1) for p0, p1 in rr if p1 - p0 >= 3]
        print(f"row {label:22s} y[{y0},{y1}] ink runs: " +
              " ".join(f"{p0}-{p1}({p1-p0+1})" for p0, p1 in rr[:8]))


# Row bands are found from the label text rows; start with generous windows
# derived from the 4 visible rows in each half (pitch ~72 logical).
analyse("ORIGINAL (left half)", 60, 560,
        [("row0", 160, 215), ("row1-band", 230, 285),
         ("row2", 300, 360), ("row3", 375, 440)])
analyse("REWRITE (right half)", 880, 1180,
        [("row0", 160, 215), ("row1", 230, 285),
         ("row2", 300, 360), ("row3", 375, 440)])
