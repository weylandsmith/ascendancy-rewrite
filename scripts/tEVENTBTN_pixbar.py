#!/usr/bin/env python3
"""tEVENTBTN P2: measure the two EVENTWIN notice buttons in the banked vendor
witness work/r1/t298-run2-swallowed-popup/_raw_11_popup.png (event01/event15
"Construction of Industrial Megafacility is complete on Cornucob I", a help
block with TWO `button` records), against the three candidate laws.

CALIBRATION (measured by scripts/tEVENTBTN_pixlaw.py, independent of the law
under test): the DOSBox content box is img x 80..719 / y 100..579 = the 640x480
guest screen at scale 1.0, offset (80,100). The dialog's own bright frame lines
measure at guest x 80.5 and 408.5, guest y 120.5 and 369.5.

THREE HYPOTHESES:
  H1 STATIC windows.txt (what the port does today): window rect 60,100-395,355;
     buttons EVENTBUTTON0 70,320-180,345 and EVENTBUTTON1 275,320-385,345.
     Predicts a 95-px GAP between the faces at guest 180..275.
  H2 BAND LAW APPLIED TO THE windows.txt RECT: band x 68..387, y 317..347,
     two equal contiguous columns 68..227 / 227..387.
  H3 BAND LAW APPLIED TO THE RECT THE CODE ACTUALLY WRITES: fn 0x33f40 (the
     help-dialog opener the EVENTWIN notifier 0x2ab04 calls at 0x2ab4f)
     OVERWRITES the window rect at 0x33fda..0x33fef with X0 = 0x50 (80) or 0x98
     (152, by the screen-mode switch on [0x7e582]>>16), Y0 = 0x78 (120),
     X1 = X0+0x14f (+335), Y1 = Y0+0xff (+255). Measured frame 80.5/408.5/
     120.5/369.5 MATCHES THIS and refutes H1/H2's window rect. Band therefore
     x = 80+8 .. 80+327 = 88..407, y = 120+217 .. 120+247 = 337..367, two equal
     contiguous columns 88..247.5 / 247.5..407, label centres 167.75 / 327.25.
"""
import sys
import numpy as np
from PIL import Image

PATH = sys.argv[1] if len(sys.argv) > 1 else \
    "work/r1/t298-run2-swallowed-popup/_raw_11_popup.png"
CX0, CY0 = 80, 100            # measured content-box offset, scale 1.0


def runs(idx, gap=4):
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


im = Image.open(PATH).convert("RGB")
lum = np.asarray(im).astype(int).mean(axis=2)

print("=== per-row structure inside the dialog, guest y 325..375 (img %d..%d)"
      % (CY0 + 325, CY0 + 375))
print("guest_y | dark face runs (guest x)            | light runs (guest x)")
for g in range(325, 376):
    iy = CY0 + g
    lo, hi = CX0 + 75, CX0 + 415
    dk = [j - CX0 for j in range(lo, hi) if lum[iy, j] < 90]
    lt = [j - CX0 for j in range(lo, hi) if lum[iy, j] > 120]
    dkr = [(a, b) for a, b in runs(dk, 3)]
    ltr = [(a, b) for a, b in runs(lt, 3)]
    print("%7d | %-38s | %s" % (g, str(dkr)[:38], str(ltr)[:60]))

print()
print("=== the button bar: aggregate over guest y 337..367 (H3's band) ======")
for (ya, yb, tag) in [(337, 367, "H3 band y"), (320, 345, "H1 static y"),
                      (317, 347, "H2 band y")]:
    band = lum[CY0 + ya:CY0 + yb + 1, CX0 + 75:CX0 + 415]
    ink_cols = [j + 75 for j in range(band.shape[1]) if (band[:, j] > 140).any()]
    gr = runs(ink_cols, gap=10)
    print(" %s %d..%d: label ink groups (guest x, centre): %s"
          % (tag, ya, yb,
             [(a, b, round((a + b) / 2.0, 1)) for a, b in gr]))

print()
print("PREDICTIONS (guest x label centres):")
print("  H1 static rects  : 125.0 / 330.0   (faces 70..180, 275..385, 95px gap)")
print("  H2 band on 60,100: 147.5 / 307.0   (faces 68..227, 227..387, no gap)")
print("  H3 band on 80,120: 167.8 / 327.3   (faces 88..247, 247..407, no gap)")
