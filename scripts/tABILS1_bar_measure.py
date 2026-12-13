#!/usr/bin/env python3
"""tABILS1: measure the button-bar crops directly (no scale assumption).

W2b predicts, for ABILITYWIN (X0=60 Y0=100 X1=395 Y1=355, w=335 h=255):
  bar band  x = 68..387  (window inset 8 left / 8 right: 395-8=387)
            y = 317..347 (30 px tall)
  ready  -> TWO equal columns: 68..227 and 227..387
  charging-> ONE child visible; the survivor keeps ITS column (the layout pass
            skips it if +0x35 != -1, so the geometry does NOT re-flow)
Tests are RATIOS so the capture scale cancels:
  band_w / win_w        predicted 319/335 = 0.9522
  split / band_left     predicted (227-68)/319 = 0.4984
"""
from PIL import Image


def lum(p):
    return (p[0] + p[1] + p[2]) / 3.0


def runs_on(px, y, W, thr, minlen):
    out, run = [], None
    for x in range(W):
        on = lum(px[x, y]) > thr
        if on and run is None:
            run = x
        elif not on and run is not None:
            if x - run >= minlen:
                out.append((run, x - 1))
            run = None
    if run is not None and W - run >= minlen:
        out.append((run, W - 1))
    return out


def profile(path):
    im = Image.open(path).convert("RGB")
    W, H = im.size
    px = im.load()
    print("\n=== %s  %dx%d ===" % (path, W, H))
    rows = []
    for y in range(H):
        rows.append((sum(lum(px[x, y]) for x in range(W)) / W, y))
    top = sorted(y for _, y in sorted(rows, reverse=True)[:6])
    print("  brightest rows: %s" % top)
    for y in top:
        r = runs_on(px, y, W, 90, 8)
        print("    y=%4d  runs(px)=%s" % (y, r))
    # widest single run across all rows = the bar/frame horizontal extent
    best = []
    for y in range(H):
        for a, b in runs_on(px, y, W, 90, 8):
            best.append((b - a, y, a, b))
    best.sort(reverse=True)
    print("  widest runs overall:")
    for L, y, a, b in best[:8]:
        print("    len=%4d y=%4d x=%4d..%4d" % (L, y, a, b))
    if len(best) >= 2:
        L1, y1, a1, b1 = best[0]
        L2, y2, a2, b2 = best[1]
        print("  ratio of 2nd widest to widest: %.4f" % (L2 / L1))


for p in ("work/r1/bar_Chamachies-special-ability-ready.png",
          "work/r1/bar_chamachies-special-ability-charging.png"):
    profile(p)
