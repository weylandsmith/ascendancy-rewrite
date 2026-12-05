#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-FRAME F4: pin the k10 placement (numpy) + anatomy of the residual.

(1) WIDE offset sweep for k10/k11/k19 (-60..+60 both axes) so (0,0) is shown to
    be a GLOBAL optimum, not a local one. Score = exact-colour painted px.
(2) MISMATCH anatomy at the winner: where do the non-matching painted px sit
    and what is live there (dynamic header text/emblem vs chrome)?
(3) COVERAGE: of the live upper-rail chrome px (non-black, outside the button
    rects), what fraction does the record paint at the winning offset?
"""
import os
import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CAP = os.path.join(ROOT, "work/r1/dbg-t338-20261107-224027/10_state16_screen.png")
PAL = os.path.join(ROOT, "extracted/ascend01/data/game.pal")
SHP = "/tmp/tframe/shpout/raw/16battle--%d.idx"
W, H = 173, 141
X0, Y0 = 466, 0
EXCL = [(479, 55, 522, 85), (531, 55, 574, 85), (583, 55, 626, 85),
        (479, 103, 548, 133), (557, 103, 626, 133)]

img = np.array(Image.open(CAP).convert("RGB")).astype(np.int16)
raw = np.fromfile(PAL, dtype=np.uint8).reshape(256, 3).astype(np.int16)
P = (raw << 2) | (raw >> 4)
mask = np.ones(img.shape[:2], dtype=bool)
for x0, y0, x1, y1 in EXCL:
    mask[y0:y1 + 1, x0:x1 + 1] = False


def sweep(rec):
    p = np.fromfile(SHP % rec, dtype=np.uint8).reshape(H, W).astype(np.int16)
    col = P[p]                      # HxWx3 rgb of every painted px (idx0 -> P[0])
    painted = (p != 0)
    best = (-1.0, -1, -1, 0, 0)
    for dy in range(-60, 61):
        for dx in range(-60, 61):
            # overlap window on screen
            sx0, sy0 = X0 + dx, Y0 + dy
            ax0, ay0 = max(sx0, 0), max(sy0, 0)
            ax1, ay1 = min(sx0 + W, 640), min(sy0 + H, 480)
            if ax1 <= ax0 or ay1 <= ay0:
                continue
            r = p[ay0 - sy0:ay1 - sy0, ax0 - sx0:ax1 - sx0]
            if not r.any():
                continue
            sub_col = P[r]
            sub_live = img[ay0:ay1, ax0:ax1]
            sub_mask = mask[ay0:ay1, ax0:ax1]
            ok = (r != 0) & sub_mask
            if not ok.any():
                continue
            hit = int((ok[..., None] & (sub_col == sub_live)).all(axis=-1).sum())
            tot = int(ok.sum())
            if hit > best[0]:
                best = (hit, tot, hit / tot, dx, dy)
    return best, p


def main():
    print("== WIDE SWEEP -60..+60 (record origin relative to screen (466,0)) ==")
    winners = {}
    for rec in (10, 11, 19):
        (hit, tot, frac, dx, dy), p = sweep(rec)
        winners[rec] = (dx, dy)
        print("k%-2d best: dx=%+d dy=%+d exact %d/%d = %.4f -> screen origin (%d,%d)"
              % (rec, dx, dy, hit, tot, frac, X0 + dx, Y0 + dy))
    # neighbourhood of the winner for k10 to show the optimum is sharp
    (hit, tot, frac, dx, dy), p = sweep(10)
    print("\nk10 neighbourhood scores (hit counts) around (%+d,%+d):" % (dx, dy))
    for ddy in range(dy - 2, dy + 3):
        row = []
        for ddx in range(dx - 2, dx + 3):
            sx0, sy0 = X0 + ddx, Y0 + ddy
            ax0, ay0 = max(sx0, 0), max(sy0, 0)
            ax1, ay1 = min(sx0 + W, 640), min(sy0 + H, 480)
            r = p[ay0 - sy0:ay1 - sy0, ax0 - sx0:ax1 - sx0]
            ok = (r != 0) & mask[ay0:ay1, ax0:ax1]
            h = int((ok[..., None] & (P[r] == img[ay0:ay1, ax0:ax1])).all(axis=-1).sum())
            row.append("%6d" % h)
        print("  dy%+d %s" % (ddy, " ".join(row)))

    # anatomy at k10 @ winner
    sx0, sy0 = X0 + dx, Y0 + dy
    live = img[sy0:sy0 + H, sx0:sx0 + W]
    okp = (p != 0)
    match = (okp[..., None] & (P[p] == live)).all(axis=-1)
    region_mask = mask[sy0:sy0 + H, sx0:sx0 + W]
    live_chrome = int(((live != 0).all(axis=-1) & region_mask).sum())
    print("\n== k10 @ (%d,%d) anatomy ==" % (sx0, sy0))
    print("painted px %d; match %d (%.4f of painted-in-region)"
          % (int((okp & region_mask).sum()), int((match & region_mask).sum()),
             (match & region_mask).sum() / max(1, (okp & region_mask).sum())))
    print("live non-black px in the rail y%d..%d x%d..%d excl button rects: %d"
          % (sy0, sy0 + H - 1, sx0, sx0 + W - 1, live_chrome))
    unc = (~okp) & (live != 0).all(axis=-1) & region_mask
    print("live chrome px NOT painted by k10: %d" % int(unc.sum()))
    ys, xs = np.nonzero(unc)
    if len(ys):
        print("  their bbox y%d..%d x%d..%d" % (ys.min()+sy0, ys.max()+sy0,
                                                xs.min()+sx0, xs.max()+sx0))
        cols = Counter = {}
        vals = live[ys, xs]
        u, c = np.unique(vals, axis=0, return_counts=True)
        print("  top uncovered live colours: %s"
              % [(tuple(int(v) for v in a), int(n))
                 for (a, n) in sorted(zip(u, c), key=lambda t: -t[1])[:6]])
    wrong = okp & ~match & region_mask
    ys2, xs2 = np.nonzero(wrong)
    if len(ys2):
        print("painted-but-mismatched px: %d bbox y%d..%d x%d..%d"
              % (len(ys2), ys2.min()+sy0, ys2.max()+sy0, xs2.min()+sx0, xs2.max()+sx0))
        u, c = np.unique(live[ys2, xs2], axis=0, return_counts=True)
        print("  top mismatch live colours: %s"
              % [(tuple(int(v) for v in a), int(n))
                 for (a, n) in sorted(zip(u, c), key=lambda t: -t[1])[:6]])
        band = {}
        for y in (ys2 + sy0) // 10 * 10:
            band[y] = band.get(y, 0) + 1
        print("  mismatch y-bands: %s" % sorted(band.items()))


if __name__ == "__main__":
    main()
