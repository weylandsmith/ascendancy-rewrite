#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-LANES-4 WITNESS 7 — the disc's TRUE EXTENT, then a remap-robust
template match of lanes.shp against it.

Two things witness5/witness6 got wrong about WHERE to look, both visible in the
ASCII dump this script prints first:
  * witness5's disc window x126..153 y144..172 was built from a
    LUMINANCE-thresholded background class ("count>=20 and pal-sum < 90"), which
    throws away the sprite's own dark shading, so its bbox is not the sprite's
    extent. Here the only background is palette index 0.
  * probe5's solved "streak top" (141,170) is NOT the top of the visible
    dropline: the pal-144 column starts near y=155, and the blob sits ABOVE
    that. So neither streak end is the blit anchor, and an anchor search pinned
    to the two solved ends (witness6) cannot find the placement.

Metrics, chosen to survive the measured remap/dither problem:
  A OWNED-INDEX COVERAGE: of the positions the sprite paints, the fraction
    landing on a screen pixel whose index the record actually contains (pal0
    counts as a dither hole, not a mismatch). Scale/position dependent but
    remap-robust: a blit cannot manufacture an index the record lacks.
  B SILHOUETTE IoU vs the non-background mask. NOTE: all four lanes records are
    the same ~118x118 disc, so B locates SCALE and ANCHOR only; the RECORD is
    discriminated by witness6 TEST 1's index-set coverage plus the live
    lane+0x23&3 selector, not by silhouette.
"""
import os
import sys
from collections import Counter

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tSYS2LANES4_witness6 import load_recs, LIB, PAL, IMG

# generous window around the streak-top region (probe5's solve was (141,170))
WX0, WY0, WX1, WY1 = 100, 110, 185, 185


def screen_indices():
    scr = np.array(Image.open(IMG).convert("RGB"), dtype=np.int16)
    raw = open(PAL, "rb").read()[:768]
    pal = np.array([(r << 2 | (r >> 4), g << 2 | (g >> 4), b << 2 | (g >> 4))
                    for r, g, b in zip(raw[0::3], raw[1::3], raw[2::3])],
                   dtype=np.int16)
    flat = scr.reshape(-1, 3)
    dist = np.abs(flat[:, None, :] - pal[None, :, :]).sum(axis=2)
    sidx = dist.argmin(axis=1).reshape(scr.shape[:2]).astype(np.int16)
    assert int(sidx.min()) >= 0 and int(sidx.max()) <= 255
    return sidx, pal


def main():
    sidx, pal = screen_indices()
    Himg, Wimg = sidx.shape
    win = sidx[WY0:WY1 + 1, WX0:WX1 + 1]
    lum = pal.sum(axis=1)
    print(f"window x{WX0}..{WX1} y{WY0}..{WY1}; '.' = pal0 only, "
          f"'#' = pal144 (dropline), digit = luminance rank")
    for y in range(win.shape[0]):
        row = ""
        for x in range(win.shape[1]):
            v = int(win[y, x])
            if v == 0:
                row += "."
            elif v == 144:
                row += "#"
            else:
                row += str(min(8, int(1 + 8 * (lum[v] - lum[1]) /
                                          max(1, int(lum.max()) - int(lum[1])))))
        print(f"  {WY0+y:3d} " + row)

    # the dropline: columns where pal144 runs vertically
    col144 = (sidx == 144).sum(axis=0)
    cols = [x for x in range(WX0, WX1 + 1) if col144[x] >= 8]
    print(f"\npal144 vertical-run columns in window: {cols}")
    for x in cols:
        ys = np.nonzero(sidx[:, x] == 144)[0]
        runs, cur = [], [ys[0]]
        for a, b in zip(ys, ys[1:]):
            if b == cur[-1] + 1:
                cur.append(b)
            else:
                runs.append((cur[0], cur[-1])); cur = [b]
        runs.append((cur[0], cur[-1]))
        print(f"  x={x}: pal144 runs (y0,y1) {[r for r in runs if r[1]-r[0] > 2]}")

    # blob extent: non-pal0, non-pal144 pixels above the dropline top
    nb = (sidx != 0) & (sidx != 144)
    sub = nb[WY0:WY1 + 1, WX0:WX1 + 1]
    rows = np.nonzero(sub.any(axis=1))[0]
    colsB = np.nonzero(sub.any(axis=0))[0]
    print(f"\nblob (non-bg, non-dropline) extent in window: "
          f"x {WX0+colsB[0]}..{WX0+colsB[-1]} y {WY0+rows[0]}..{WY0+rows[-1]} "
          f"= {colsB[-1]-colsB[0]+1} x {rows[-1]-rows[0]+1} px")
    print(f"  pixel count {int(sub.sum())}")

    # ---- template match over record x scale x anchor -----------------------
    recs = load_recs(LIB)
    nonbg = (sidx != 0)
    print("\n== metric A (owned-index coverage; pal0 = dither hole) and "
          "metric B (silhouette IoU), anchor free over a wide box ==")
    scales = [s / 1000.0 for s in range(100, 601, 5)]
    cx0, cx1 = WX0 + colsB[0] - 10, WX0 + colsB[-1] + 10
    cy0, cy1 = WY0 + rows[0] - 10, WY0 + rows[-1] + 10
    print(f"   anchor search box x {cx0}..{cx1} y {cy0}..{cy1} "
          f"(blob extent +-10 px)")
    for r in recs:
        arr = r["arr"]
        H, W = arr.shape
        okmask = np.zeros(256, dtype=bool)
        for v in set(arr[arr >= 0].tolist()):
            okmask[int(v)] = True
        bestA = bestB = None
        for sc in scales:
            dh, dw = int(round(H * sc)), int(round(W * sc))
            if dh < 6 or dw < 6 or dh >= Himg or dw >= Wimg:
                continue
            ys = np.minimum((np.arange(dh) + 0.5) / sc, H - 1).astype(int)
            xs = np.minimum((np.arange(dw) + 0.5) / sc, W - 1).astype(int)
            sm = arr[np.ix_(ys, xs)]
            m = sm >= 0
            ntp = int(m.sum())
            if ntp < 40:
                continue
            dT, dL = int(round(r["T"] * sc)), int(round(r["L"] * sc))
            ny, nx = cy1 - cy0 + 1, cx1 - cx0 + 1
            ry0s, rx0s = cy0 + dT, cx0 + dL
            if ry0s < 0 or rx0s < 0 or ry0s + ny - 1 + dh > Himg or \
                    rx0s + nx - 1 + dw > Wimg:
                continue
            st = sidx.strides
            winv = np.lib.stride_tricks.as_strided(
                sidx[ry0s, rx0s], shape=(ny, nx, dh, dw),
                strides=(st[0], st[1], st[0], st[1]))
            sel = sm[m]
            selwin = winv[..., m]
            # metric A: a blit cannot manufacture an index its record lacks, so
            # every painted position must show either pal0 (a dither hole) or an
            # index the record contains somewhere.
            good = ((selwin == 0) | okmask[selwin]).sum(axis=2)
            fracA = good / float(ntp)
            stb = nonbg.strides
            nbv = np.lib.stride_tricks.as_strided(
                nonbg[ry0s, rx0s], shape=(ny, nx, dh, dw),
                strides=(stb[0], stb[1], stb[0], stb[1]))
            inter = (nbv & m).sum(axis=2)
            union = (nbv | m).sum(axis=2)
            iou = inter / np.maximum(union, 1)
            ia = int(np.argmax(fracA)); ib = int(np.argmax(iou))
            ay, ax = divmod(ia, nx); by, bx = divmod(ib, nx)
            a = (float(fracA[ay, ax]), sc, cx0 + ax, cy0 + ay, dw, dh, ntp)
            b = (float(iou[by, bx]), sc, cx0 + bx, cy0 + by, dw, dh, ntp)
            if bestA is None or a[0] > bestA[0]:
                bestA = a
            if bestB is None or b[0] > bestB[0]:
                bestB = b
        if bestA:
            a = bestA
            print(f"  rec{r['k']} A: {a[0]*100:5.1f}% owned-index coverage at "
                  f"scale {a[1]:.3f} anchor ({a[2]},{a[3]}) {a[4]}x{a[5]} "
                  f"{a[6]} painted")
        if bestB:
            b = bestB
            print(f"        B: {b[0]*100:5.1f}% silhouette IoU at scale "
                  f"{b[1]:.3f} anchor ({b[2]},{b[3]}) {b[4]}x{b[5]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
