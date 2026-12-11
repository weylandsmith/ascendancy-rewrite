#!/usr/bin/env python3
"""tSYS2FOCAL-4 — score the PORT's live system-view render against the t338
vendor grid mask, on the SAME metric as scripts/tSYSSCR2_fidelity.py (blue
mask rows 240..459, cols 9..463; F1 = 2*inter/(drawn+vendor)).

Baseline references on this metric:
  0.8121  the F9 fit gauge (scripts/tSYSSCR2_fidelity.py constrained fit)
  0.7522  FOCAL-2's record-pinned mode A
  0.8374  the RECORD-CAMERA lattice render (scripts/tSYS2FOCAL3_score.py)

Usage: python3 scripts/tSYS2FOCAL4_score.py [port_shot.png]
(default /tmp/tsysscr1_shots/sysview.png — the tSYSSCR1 witness shot of the
port's system view, produced by `bash scripts/tSYSSCR1_witness.sh`).
"""
import sys
import numpy as np
from PIL import Image

vend = Image.open("work/r1/dbg-t338-20261107-224027/10_state16_screen.png").convert("RGB")
vp = vend.load()

def is_blue(r, g, b):
    return b > 90 and b > r + 40 and g > r + 20 and r < 160

def band(img):
    p = img.load()
    m = np.zeros((480, 640), bool)
    for y in range(240, 460):
        for x in range(9, 464):
            if is_blue(*p[x, y]):
                m[y, x] = True
    return m[240:460, 9:464]

def ladder(p):
    """Rows carrying a LONG horizontal blue run (the constant-z chord rows);
    returns the run-count per row so the caller can compare against the
    27 measured ladder rows. The vertical constant-x spine makes column-238
    sampling useless here (it paints every row) — run length is the
    discriminator."""
    pp = p.load()
    rows = []
    for y in range(240, 460):
        run = 0
        best = 0
        for x in range(9, 464):
            if is_blue(*pp[x, y]):
                run += 1
                best = max(best, run)
            else:
                run = 0
        if best > 40:
            rows.append(y)
    # collapse adjacent rows (AA-free 1-px rows; neighbours only at rims)
    out = []
    for y in rows:
        if out and y - out[-1][-1] <= 1:
            out[-1].append(y)
        else:
            out.append([y])
    return [int(round(sum(r) / len(r))) for r in out]

MEAS = [253, 257, 261, 266, 270, 275, 280, 285, 291, 296, 302, 308, 315, 321,
        328, 335, 343, 350, 359, 367, 376, 385, 395, 406, 417, 428, 440]

def main():
    shot = sys.argv[1] if len(sys.argv) > 1 else "/tmp/tsysscr1_shots/sysview.png"
    port = Image.open(shot).convert("RGB")
    B = band(vend)
    P = band(port)
    inter = int((P & B).sum())
    f1 = 2 * inter / (P.sum() + B.sum()) if (P.sum() + B.sum()) else 0.0
    print("port shot :", shot)
    print("vendor px %d  port px %d  intersect %d  F1 = %.4f" % (B.sum(), P.sum(), inter, f1))
    print("reference : F9 fit 0.8121 | record-lattice render 0.8374")
    lad = ladder(port)
    print("port ladder rows at x=238 (+-1):", lad)
    print("measured                      :", MEAS)
    if len(lad) == len(MEAS):
        d = [a - b for a, b in zip(lad, MEAS)]
        print("delta:", d, "max |delta| =", max(abs(v) for v in d))
    return 0 if f1 >= 0.80 else 1

if __name__ == "__main__":
    sys.exit(main())
