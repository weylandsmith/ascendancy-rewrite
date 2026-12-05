#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-FRAME F8 — THE RIGHT-EDGE REGRESSION CHECK.

k10 decoded by the CURRENT library is 174x142, so blitted at (466,0) it covers
screen x466..639 — INCLUDING the outer frame band x633..639 that the
16battle.tmp rec0 backdrop also paints for the full height. This checks the
right-edge columns for a REGRESSION (does k10 overwrite the .tmp frame band
with a different colour?) and the full-region union agreement x466..639.
"""
import os
import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CAP = os.path.join(ROOT, "work/r1/dbg-t338-20261107-224027/10_state16_screen.png")
PAL = os.path.join(ROOT, "extracted/ascend01/data/game.pal")
live = np.array(Image.open(CAP).convert("RGB")).astype(np.int16)
raw = np.fromfile(PAL, dtype=np.uint8).reshape(256, 3).astype(np.int16)
P = (raw << 2) | (raw >> 4)
k10 = np.fromfile("/tmp/tframe/cur/r10.idx", dtype=np.uint8).reshape(142, 174)
tmp = np.fromfile("/tmp/tframe/tmpout2/raw/16battle--0.idx", dtype=np.uint8).reshape(479, 639)

print("k10 dims 174x142 at anchor (466,0) -> screen x466..639 y0..141")
print("== right-edge columns: k10 vs the .tmp backdrop vs live ==")
for x in (630, 631, 632, 633, 634, 638, 639):
    kp = k10[:, x - 466] if 0 <= x - 466 < 174 else np.zeros(142, dtype=np.uint8)
    tp = tmp[0:142, x] if x < 639 else np.zeros(142, dtype=np.uint8)
    lv = live[0:142, x]
    both = int(((kp != 0) & (tp != 0)).sum())
    k_only = int((kp != 0).sum())
    t_only = int((tp != 0).sum())
    k_hit = int((((kp != 0)[..., None]) & (P[kp] == lv)).all(axis=-1).sum())
    t_hit = int((((tp != 0)[..., None]) & (P[tp] == lv)).all(axis=-1).sum())
    print("  x=%3d  k10 paints %3d (matches live %3d) | tmp paints %3d (matches %3d) | both %d"
          % (x, k_only, k_hit, t_only, t_hit, both))

# FULL-REGION union agreement x466..639 y0..140, with k10 ON TOP of the .tmp
W, Hh = 174, 142
sub = live[0:Hh, 466:640]
paint = P[tmp[0:Hh, 466:640]].copy()
mp = tmp[0:Hh, 466:640] != 0
kp = k10 != 0
paint[kp] = P[k10[kp]]
hit = int((paint == sub).all(axis=-1).sum())
print("\nUNION (.tmp under, k10 over) over x466..639 y0..140: exact %d/%d = %.4f"
      % (hit, W * Hh, hit / (W * Hh)))
tmp_only = P[tmp[0:Hh, 466:640]]
hit_t = int(((tmp[0:Hh, 466:640] != 0)[..., None] & (tmp_only == sub)).all(axis=-1).sum())
tot_t = int((tmp[0:Hh, 466:640] != 0).sum())
print("the .tmp ALONE over the same region: exact %d/%d = %.4f" % (hit_t, tot_t, hit_t / tot_t))
# does k10 ever DISAGREE where it overwrites the .tmp?
over = kp & (tmp[0:Hh, 466:640] != 0)
dis = int((over[..., None] & (P[k10] != sub)).all(axis=-1).sum())
print("px where k10 overwrites the .tmp: %d ; of those k10 disagrees with live: %d"
      % (int(over.sum()), dis))
