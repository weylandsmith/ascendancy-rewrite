#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-DETAIL F1 — THE FRAME-RECORD MODE LAW MEASUREMENT.

fn 0x16420 (right-panel painter) reads mode byte [win+0xb9]: mode 2 -> frame
record 11 (0x164d1), mode 3 -> 19 (0x164e9), else 10 (0x1646f); the rect is
dwords {466,0,...,639,141} (0x16437..0x16466) and the blit is 0x5caac
UNSCALED at that rect (tSYS2FRAME proved k10 fits (466,0) in the DEFAULT-mode
t338 capture). The two row-click AFTER witnesses are mode-2 frames (the
0x16741 mode-2 arm ran). PREDICTION: k11 fits (466,0) in both after-frames
with a sharp +-1px optimum, and k10 does NOT fit them; k10 fits the BEFORE
frames (mode 0/default).

Method = tSYS2frame_fit: exact-colour fit of the record plane (game.pal
bit-replicated, index 0 transparent) over the rail ROI, EXCLUDING the five
button-well interiors (face content overlays chrome) and the header name band
y10..35 (text/emblem content). Planes decoded by the CURRENT library
(tframe_dump -> 174x142 bbox-diff dims).
"""
import os
import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAL = os.path.join(ROOT, "extracted/ascend01/data/game.pal")
CUR = "/tmp/tSYS2D/cur/r%d.idx"
W, H = 174, 142
EXCL = [(479, 55, 522, 85), (531, 55, 574, 85), (583, 55, 626, 85),
        (479, 103, 548, 133), (557, 103, 626, 133),
        (474, 10, 640, 35)]  # header name/emblem band (mode-dependent text)
FRAMES = [
    ("CRELL-before", "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png"),
    ("CRELL-after",  "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/81_row_after.png"),
    ("VEGA-before",  "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/11_ve_after.png"),
    ("VEGA-after",   "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/13_row_after.png"),
]

raw = np.fromfile(PAL, dtype=np.uint8).reshape(256, 3).astype(np.int16)
P = (raw << 2) | (raw >> 4)
planes = {}
for rec in (10, 11, 19):
    planes[rec] = np.fromfile(CUR % rec, dtype=np.uint8)[: W * H].reshape(H, W)

for name, rel in FRAMES:
    img = np.array(Image.open(os.path.join(ROOT, rel)).convert("RGB")).astype(np.int16)
    excl = set()
    for x0, y0, x1, y1 in EXCL:
        for y in range(y0, min(y1, 141) + 1):
            for x in range(x0, min(x1, 639) + 1):
                excl.add((x, y))
    print("== %s" % name)
    for rec in (10, 11, 19):
        p = planes[rec]
        best = (-1, None)
        for dy in (-1, 0, 1):
            for dx in (-1, 0, 1):
                tot = 0; hit = 0
                for ry in range(H):
                    sy = dy + ry
                    if sy < 0 or sy > 141: continue
                    for rx in range(W):
                        sx = 466 + dx + rx
                        if sx < 466 or sx > 639: continue
                        idx = int(p[ry, rx])
                        if idx == 0 or (sx, sy) in excl: continue
                        tot += 1
                        if np.array_equal(img[sy, sx], P[idx]): hit += 1
                frac = hit / tot if tot else 0.0
                if frac > best[0]: best = (frac, (dx, dy), tot, hit)
                if dx == 0 and dy == 0:
                    z = (frac, tot, hit)
        print("  k%-2d best %s at dx,dy=%s painted=%d exact=%d  (0,0: %.4f)" %
              (rec, "%.4f" % best[0], best[1], best[2], best[3], z[0]))
