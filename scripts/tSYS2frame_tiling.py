#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-FRAME F6: the divider-column TILING between the two chrome records.
F5 measured ZERO overlap between 16battle.shp k10 (at anchor 466,0) and
16battle.tmp rec0 over x466..638 y0..140. This checks the vertical tiling of
the divider columns x466..473: which record paints which rows, and whether the
two together cover the live chrome there exactly (the port currently draws a
vector frame line at x=468 through that column — the check says whether that
line conflicts with the measured chrome)."""
import os
import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CAP = os.path.join(ROOT, "work/r1/dbg-t338-20261107-224027/10_state16_screen.png")
PAL = os.path.join(ROOT, "extracted/ascend01/data/game.pal")
live = np.array(Image.open(CAP).convert("RGB")).astype(np.int16)
raw = np.fromfile(PAL, dtype=np.uint8).reshape(256, 3).astype(np.int16)
P = (raw << 2) | (raw >> 4)
k10 = np.fromfile("/tmp/tframe/shpout/raw/16battle--10.idx",
                  dtype=np.uint8).reshape(141, 173)
tmp = np.fromfile("/tmp/tframe/tmpout2/raw/16battle--0.idx",
                  dtype=np.uint8).reshape(479, 639)

print("== divider columns x466..473: who paints each row band (live vs k10 vs tmp) ==")
for y0 in range(0, 480, 20):
    y1 = min(y0 + 20, 479)
    cols = slice(466, 474)
    rows = slice(y0, y1 + 1)
    nlive = int(((live[rows, cols] != 0).all(axis=-1)).sum())
    nk = int((k10[0:141, 0:8][max(0, y0):y1 + 1] != 0).sum()) if y0 < 141 else 0
    ntmp = int((tmp[rows, cols] != 0).sum())
    # agreement where both k10 and live exist
    ag = "-"
    if y0 < 141:
        ye = min(y1 + 1, 141)
        kpart = k10[y0:ye, 0:8]
        lpart = live[y0:ye, cols]
        m = kpart != 0
        ag = "%d/%d" % (int((P[kpart][m] == lpart[m]).all(axis=-1).sum()), int(m.sum()))
    print("  y%3d..%3d  live-nonblack %4d  k10 paints %4d (match %s)  tmp paints %4d"
          % (y0, y1, nlive, nk, ag, ntmp))

print("\n== full-height coverage of columns x466..473 ==")
kp = np.zeros((479, 8), dtype=bool)
kp[0:141, :] = k10[0:141, 0:8] != 0
tp = tmp[:, 466:474] != 0
print("k10 rows painted: y%d..y%d" % (np.nonzero(kp.any(axis=1))[0].min(),
                                      np.nonzero(kp.any(axis=1))[0].max()))
print("tmp rows painted: y%d..y%d" % (np.nonzero(tp.any(axis=1))[0].min(),
                                      np.nonzero(tp.any(axis=1))[0].max()))
print("overlap rows (both):", int((kp & tp).any(axis=1).sum()))
union = kp | tp
live_nb = (live[:, 466:474] != 0).all(axis=-1)
print("live non-black rows in the divider: %d ; union-painted rows: %d ; live-but-unpainted: %d"
      % (int(live_nb.any(axis=1).sum()), int(union.any(axis=1).sum()),
         int((live_nb & ~union.any(axis=1)).sum())))
# exact-colour agreement of the union over the whole divider column band
sub_live = live[:, 466:474]
sub_paint = np.zeros_like(sub_live)
sub_paint[0:141] = P[k10[0:141, 0:8]]
sub_paint[141:] = P[tmp[141:, 466:474]]
m = (kp | tp)
print("union exact-colour agreement over the divider band: %d/%d = %.4f"
      % (int((m[..., None] & (sub_paint == sub_live)).all(axis=-1).sum()),
         int(m.sum()),
         (m[..., None] & (sub_paint == sub_live)).all(axis=-1).sum() / m.sum()))
