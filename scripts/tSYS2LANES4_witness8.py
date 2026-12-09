#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-LANES-4 WITNESS 8 — THE DECISIVE TEST: lanes.shp rec0 at the disc's
TRUE position, fine scale sweep around the F11-derived 0.25.

Why this test and not witness6's:
  * witness6 searched anchors around probe5's solved "streak top" (141,170).
    witness7 measured the actual blob: a SOLID 30x30 disc at x125..154
    y125..154, with the pal144 dropline starting at y=155 directly below it.
    probe5's point is 15 px inside the line, so witness6's anchor box
    (y 150..190) clipped the disc's top half and its best score was 3.9%.
  * witness6 swept scale in steps of 0.010 from 0.10 but only around the wrong
    anchor, so it never tested the F11 law's value AT THE RIGHT PLACE.
  * P1 (witness6): the visible lanes all carry lane+0x23 & 3 == 0, so the drawn
    record is REC0 — the record F19's loader silently dropped. rec0 covers all
    27 disc indices except pal144, which is the dropline colour.

Size prediction BEFORE fitting (so the fit is a test, not a fit): rec0's bbox
is 118x118 centred on its anchor (L-59 T-59 R58 B58). The measured disc is 30
px. 118 * 0.25 = 29.5 -> 30 px at the F11 scale law (scale16 = 16384*zoom/z =
0.25 when z == zoom, which tSYS2PLANETART F11(c) established is where the
captured states sit and which the planet witness independently confirmed at
24/95 = 0.253). So the prediction is: rec0 at scale 0.25 centred at (139.5,
139.5) reproduces the disc.

Metric: EXACT palette-index agreement over the sprite's painted pixels (a blit
copies indices verbatim). Because downscaling samples the source, the scaler's
rounding is unknown, so the sweep includes sub-pixel anchor offsets; a NEAREST
sample is the only scaler assumed and it is stated, not hidden.
"""
import os
import sys
from collections import Counter

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tSYS2LANES4_witness6 import load_recs, LIB, PAL, IMG

DISC_X0, DISC_Y0, DISC_X1, DISC_Y1 = 125, 125, 154, 154   # witness7 measured
DROPLINE_TOP = (141, 155)                                  # witness7 measured


def main():
    scr = np.array(Image.open(IMG).convert("RGB"), dtype=np.int16)
    raw = open(PAL, "rb").read()[:768]
    pal = np.array([(r << 2 | (r >> 4), g << 2 | (g >> 4), b << 2 | (g >> 4))
                    for r, g, b in zip(raw[0::3], raw[1::3], raw[2::3])],
                   dtype=np.int16)
    flat = scr.reshape(-1, 3)
    dist = np.abs(flat[:, None, :] - pal[None, :, :]).sum(axis=2)
    sidx = dist.argmin(axis=1).reshape(scr.shape[:2]).astype(np.int16)
    Himg, Wimg = sidx.shape

    recs = {r["k"]: r for r in load_recs(LIB)}
    disc = sidx[DISC_Y0:DISC_Y1 + 1, DISC_X0:DISC_X1 + 1]
    print(f"disc window x{DISC_X0}..{DISC_X1} y{DISC_Y0}..{DISC_Y1} = "
          f"{disc.shape[1]}x{disc.shape[0]}")
    nb = int((disc != 0).sum())
    print(f"  non-background px {nb}/{disc.size} = {100.0*nb/disc.size:.1f}%  "
          f"indices {Counter(disc.reshape(-1).tolist()).most_common(8)}")

    print("\n== prediction check: rec0 (bbox 118x118, centre-anchored) at the "
          "F11 scale 0.25 == 30 px ==")
    r0 = recs[0]
    print(f"  rec0 content {r0['W']}x{r0['H']} bbox L{r0['L']} T{r0['T']} "
          f"R{r0['L']+r0['W']-1} B{r0['T']+r0['H']-1}  -> at scale 0.25: "
          f"{r0['W']*0.25:.2f} x {r0['H']*0.25:.2f} px "
          f"(rounded {round(r0['W']*0.25)} x {round(r0['H']*0.25)})")

    print("\n== EXACT-index fit: each record x scale 0.18..0.34 x sub-pixel "
          "anchor offset, nearest sampling ==")
    rows = []
    for k in sorted(recs):
        r = recs[k]
        arr = r["arr"]
        H, W, L, T = r["H"], r["W"], r["L"], r["T"]
        best = None
        for s16 in range(176, 345, 2):          # scale = s16/1000
            sc = s16 / 1000.0
            dh, dw = int(round(H * sc)), int(round(W * sc))
            if dh < 4 or dw < 4:
                continue
            # nearest sample of the record at this scale, with a sub-pixel
            # phase so the scaler's rounding convention is not assumed
            for ph_y in (0.0, 0.25, 0.5, 0.75):
                for ph_x in (0.0, 0.25, 0.5, 0.75):
                    ys = np.clip(((np.arange(dh) + ph_y) / sc).astype(int), 0, H - 1)
                    xs = np.clip(((np.arange(dw) + ph_x) / sc).astype(int), 0, W - 1)
                    sm = arr[np.ix_(ys, xs)]
                    m = sm >= 0
                    ntp = int(m.sum())
                    if ntp < 40:
                        continue
                    # The blit places the bbox top-left at anchor+(L,T)*sc, so
                    # for a target bbox top-left (rx,ry) the anchor is
                    # (rx-L*sc, ry-T*sc). We search the PLACEMENT directly:
                    # bbox top-left = disc top-left jittered +-6 px (the anchor
                    # is then derived, and reported, for the port).
                    for dy in range(-6, 7):
                        for dx in range(-6, 7):
                            ry = DISC_Y0 + dy
                            rx = DISC_X0 + dx
                            if ry < 0 or rx < 0 or ry + dh > Himg or rx + dw > Wimg:
                                continue
                            win = sidx[ry:ry + dh, rx:rx + dw]
                            hit = int((win[m] == sm[m]).sum())
                            ratio = hit / float(ntp)
                            if best is None or ratio > best[0]:
                                anch = (rx - L * sc, ry - T * sc)
                                best = (ratio, sc, ph_y, ph_x, rx, ry, dw, dh,
                                        ntp, hit, anch)
        rows.append((best, k))
    rows.sort(key=lambda t: -(t[0][0] if t[0] else -1))
    for (best, k) in rows:
        if best is None:
            print(f"  rec{k}: no candidate")
            continue
        ratio, sc, phy, phx, rx, ry, dw, dh, ntp, hit, anch = best
        print(f"  rec{k}: EXACT index agreement {ratio*100:5.1f}% "
              f"({hit}/{ntp} painted px) at scale {sc:.3f} phase "
              f"({phx},{phy}) bbox-topleft ({rx},{ry}) {dw}x{dh} "
              f"-> anchor ({anch[0]:.1f},{anch[1]:.1f})")
    best, k = rows[0]
    print(f"\nBEST OVERALL: rec{k} at {best[0]*100:.1f}% exact-index agreement")
    print("Interpretation guide: a vendor blit copies palette indices verbatim,")
    print("so the true (record, scale, anchor) scores ~100% on its own painted")
    print("pixels. 40-60% would mean a scaler that averages (a remap/dither");
    print("path); <10% means this record is not what painted the disc.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
