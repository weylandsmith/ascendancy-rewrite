#!/usr/bin/env python3
"""tSYSSCR-12 S6 badge pixel census.

Args: <shot-dir> <cx> <cy>   (badge centre from 'ui research badgepos').
Box = centre +-30 (the tPF10 ring-box law: the disk fill + ring extent;
the measured open->reopen change bbox at badgepos (64,240) was
34..93 x 210..269 = centre +-30, the ring frame rides the disk edge).
Frame means MEASURED on the port decode plane (research.md S13):
  k1 dim blue-grey (63,99,145)   k3 warm red-brown (171,104,99)
Family tests (tolerance-tolerant against the measured means):
  warm: R >= G+40 and R >= B+40 and R >= 120   (k3 family)
  blue: B >= R+40 and B >= 120                  (k1 family)
Checks:
  A  badge_open  box: warm >= 100 px (the k3 ring + warm disk fill of the
     badge row; measured open box 487 warm in-field, box-local >=100)
  B  WARM->BLUE TRANSITION >= 100 px (warm in open AND blue in reopen) and
     warm_reopen <= warm_open - 100: the msg-2 hide-edge clear fired; the
     k3 ring band + warm disk fill flipped to the k1 dim-blue family. The
     28 residual warm px in the reopen box are STATIC disk art (warm at
     open too — measured identical set), not the badge.
  C  badge_reopen box: blue >= open blue (k1 dim ring replaced it — the
     measured reopen box is the dim-blue family (69,109,162)/(81,125,174))
"""
import sys
from PIL import Image

def fam_warm(p):
    r, g, b = p
    return r >= g + 40 and r >= b + 40 and r >= 120

def fam_blue(p):
    r, g, b = p
    return b >= r + 40 and b >= 120

def main():
    d, cx, cy = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
    x0, x1 = max(16, cx - 30), min(475, cx + 30)
    y0, y1 = max(47, cy - 30), min(455, cy + 30)
    a = Image.open(f"{d}/badge_open.png").convert("RGB").load()
    b = Image.open(f"{d}/badge_reopen.png").convert("RGB").load()
    wa = sum(1 for x in range(x0, x1 + 1) for y in range(y0, y1 + 1) if fam_warm(a[x, y]))
    wb = sum(1 for x in range(x0, x1 + 1) for y in range(y0, y1 + 1) if fam_warm(b[x, y]))
    ba = sum(1 for x in range(x0, x1 + 1) for y in range(y0, y1 + 1) if fam_blue(a[x, y]))
    bb = sum(1 for x in range(x0, x1 + 1) for y in range(y0, y1 + 1) if fam_blue(b[x, y]))
    trans = sum(1 for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)
                if fam_warm(a[x, y]) and fam_blue(b[x, y]))
    print(f"box=({x0},{y0})-({x1},{y1}) warm open={wa} reopen={wb}  blue open={ba} reopen={bb}  warm->blue={trans}")
    ok = True
    def chk(cond, msg):
        nonlocal ok
        print(("  OK  " if cond else "  FAIL") + " " + msg)
        ok = ok and cond
    chk(wa >= 100, f"A badge row shows k3 warm-family ring on open ({wa} >= 100)")
    chk(trans >= 100, f"B hide-edge clear flips warm->blue ({trans} px >= 100)")
    chk(wb <= wa - 100, f"B2 warm count collapses after the clear ({wb} <= {wa}-100)")
    chk(bb >= ba,  f"C the cleared row draws the k1 dim-blue ring ({bb} >= {ba})")
    sys.exit(0 if ok else 1)

main()
