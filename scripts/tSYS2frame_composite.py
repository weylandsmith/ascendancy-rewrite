#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-FRAME F7 — THE PORT-COMPOSITE CHECK (does the port's NEW paint path
reproduce the vendor's upper-right rail?).

Canvas = the rail region x466..638 y0..140 of the vendor capture
(work/r1/dbg-t338-20261107-224027/10_state16_screen.png, state word measured
16 by the r337 oracle). Composites exactly what ui.cpp paints:
  BEFORE = the port before this change: the 16battle.tmp rec0 backdrop (which
           paints ZERO px in y0..141 — F2 band census) + the button faces.
  AFTER  = + 16battle.shp k10 at (466,0) (the new rail-chrome blit).
Faces at their windows.txt rects + record bbox offsets (the tSYSSCR-1 F9/F13
face law): Pass k16 (479,55), Repeat k17 (531,55), Auto k18 (583,55), the
wide-row composite k9 at (479,103) then k7 at (479,103)+bbox(3,1), k9 at
(557,103). Palette = game.pal bit-replicated (v<<2)|(v>>4) (F5/F9); index 0 =
transparent (blitShape's skip-dst rule). Planes decoded by the CURRENT library
(tools/tframe_dump.cpp) so dims are the tA1 bbox-diff dims the port uses (k10
= 174x142, NOT the stale tools/shp_pngdump 173x141).
"""
import os
import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CAP = os.path.join(ROOT, "work/r1/dbg-t338-20261107-224027/10_state16_screen.png")
PAL = os.path.join(ROOT, "extracted/ascend01/data/game.pal")
CUR = "/tmp/tframe/cur/r%d.idx"
DIMS = {7: (63, 28), 9: (70, 31), 10: (174, 142), 16: (44, 31), 17: (44, 31),
        18: (44, 31)}
BBOX = {7: (3, 1)}
live = np.array(Image.open(CAP).convert("RGB")).astype(np.int16)
raw = np.fromfile(PAL, dtype=np.uint8).reshape(256, 3).astype(np.int16)
P = (raw << 2) | (raw >> 4)

X0, Y0, X1, Y1 = 466, 0, 638, 140
H, W = Y1 - Y0 + 1, X1 - X0 + 1
sub = live[Y0:Y1 + 1, X0:X1 + 1]


def paint(canvas, rec, x, y):
    """Blit record `rec` at screen anchor (x,y) into the region canvas."""
    w, h = DIMS[rec]
    p = np.fromfile(CUR % rec, dtype=np.uint8)[: w * h].reshape(h, w)
    bl, bt = BBOX.get(rec, (0, 0))
    for ry in range(h):
        sy = y + bt + ry - Y0
        if sy < 0 or sy >= H:
            continue
        for rx in range(w):
            sx = x + bl + rx - X0
            if sx < 0 or sx >= W:
                continue
            idx = int(p[ry, rx])
            if idx:
                canvas[sy, sx] = P[idx]


before = np.zeros((H, W, 3), dtype=np.int16)
after = np.zeros((H, W, 3), dtype=np.int16)
paint(after, 10, 466, 0)  # THE NEW CHROME BLIT
for rec, (x, y) in [(16, (479, 55)), (17, (531, 55)), (18, (583, 55)),
                    (9, (479, 103)), (7, (479, 103)), (9, (557, 103))]:
    paint(after, rec, x, y)
    paint(before, rec, x, y)

dyn = np.zeros((H, W), dtype=bool)
dyn[10:34, 482 - X0:630 - X0] = True  # the dynamic header band (name/class/sun/emblem)
paintable = (after != 0).all(axis=-1)


def score(canvas, mask):
    tot = int(mask.sum())
    hit = int((canvas[mask] == sub[mask]).all(axis=-1).sum())
    return hit, tot, (hit / tot if tot else 0.0)


whole = np.ones((H, W), dtype=bool)
print("rail x466..638 y0..140 vs the vendor capture (exact colour):")
for label, c, m in [("BEFORE faces only (no chrome)", before, whole),
                    ("AFTER  k10 chrome + faces", after, whole),
                    ("BEFORE faces only, header band excl", before, whole & ~dyn),
                    ("AFTER  k10 chrome + faces, header band excl", after, whole & ~dyn)]:
    h, t, f = score(c, m)
    print("  %-44s exact %5d/%5d = %.4f" % (label, h, t, f))
bad = paintable & ~dyn & ~(after == sub).all(axis=-1)
ys, xs = np.nonzero(bad)
print("\nAFTER disagreements outside the dynamic header band: %d px" % len(ys))
if len(ys):
    print("  bbox y%d..%d x%d..%d" % (ys.min() + Y0, ys.max() + Y0,
                                      xs.min() + X0, xs.max() + X0))
    u, c = np.unique(sub[ys, xs], axis=0, return_counts=True)
    print("  live colours there: %s" % [(tuple(int(v) for v in a), int(n))
                                        for a, n in sorted(zip(u, c), key=lambda t: -t[1])[:6]])
gap = (~paintable) & ~dyn & (sub != 0).all(axis=-1)
print("live non-black px the composite leaves unpainted (excl header band): %d" % int(gap.sum()))
ys2, xs2 = np.nonzero(gap)
if len(ys2):
    print("  bbox y%d..%d x%d..%d" % (ys2.min() + Y0, ys2.max() + Y0,
                                      xs2.min() + X0, xs2.max() + X0))
    u, c = np.unique(sub[ys2, xs2], axis=0, return_counts=True)
    print("  live colours there: %s" % [(tuple(int(v) for v in a), int(n))
                                        for a, n in sorted(zip(u, c), key=lambda t: -t[1])[:6]])
