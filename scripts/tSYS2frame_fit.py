#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-FRAME F3: does 16battle.shp k10/k11/k19 (173x141, consumed by NO
state-16 SHAPEFRAME — _wip_tSYSSCR1 F6b) supply the UPPER-RAIL CHROME the
16battle.tmp backdrop leaves unpainted (x466..638 x y0..140 — the exact 173x141
region)?

Method: exact-colour fit (the tSYSSCR-1 F9 method). For each candidate record
and each offset in a +-8 px window, count the record's painted px (index != 0)
whose bit-replicated game.pal colour EQUALS the live capture px at the mapped
screen px, EXCLUDING the live button-rect interiors (the face content overlays
the chrome there, so those px cannot attribute). Report best offset + fit.
Also runs the .tmp rec0 over the same region as a control.
"""
import os
import sys
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CAP = os.path.join(ROOT, "work/r1/dbg-t338-20261107-224027/10_state16_screen.png")
PAL = os.path.join(ROOT, "extracted/ascend01/data/game.pal")
SHP = "/tmp/tframe/shpout/raw/16battle--%d.idx"
TMP = "/tmp/tframe/tmpout2/raw/16battle--0.idx"
W, H = 173, 141
# live button rects (windows.txt verbatim) whose INTERIOR is face content —
# excluded from the chrome fit.
EXCL = [(479, 55, 522, 85), (531, 55, 574, 85), (583, 55, 626, 85),
        (479, 103, 548, 133), (557, 103, 626, 133)]
# the region of interest on screen (the candidate's nominal placement)
ROI = (466, 0, 638, 140)


def pal():
    raw = open(PAL, "rb").read()
    return [((raw[3*i] << 2) | (raw[3*i] >> 4), (raw[3*i+1] << 2) | (raw[3*i+1] >> 4),
             (raw[3*i+2] << 2) | (raw[3*i+2] >> 4)) for i in range(256)]


def plane(path, w, h):
    d = open(path, "rb").read()
    assert len(d) >= w * h, (path, len(d))
    return [list(d[y*w:(y+1)*w]) for y in range(h)]


def main():
    P = pal()
    img = Image.open(CAP).convert("RGB")
    px = img.load()
    excl = set()
    for x0, y0, x1, y1 in EXCL:
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                excl.add((x, y))
    roi_px = [(x, y) for y in range(ROI[1], ROI[3] + 1)
              for x in range(ROI[0], ROI[2] + 1) if (x, y) not in excl]
    print("ROI %s excl button-interiors: %d candidate px" % (str(ROI), len(roi_px)))

    for rec in (10, 11, 19):
        p = plane(SHP % rec, W, H)
        npaint = sum(1 for y in range(H) for x in range(W) if p[y][x])
        best = (-1, None)
        for dy in range(-8, 9):
            for dx in range(-8, 9):
                hit = tot = 0
                for (sx, sy) in roi_px:
                    rx, ry = sx - (ROI[0] + dx), sy - (ROI[1] + dy)
                    if 0 <= rx < W and 0 <= ry < H:
                        c = p[ry][rx]
                        if c:
                            tot += 1
                            if P[c] == px[sx, sy]:
                                hit += 1
                if tot and hit > best[0]:
                    best = (hit, (dx, dy, tot))
        hit, (dx, dy, tot) = best
        print("k%-3d painted %5d px | best offset (%+d,%+d) exact %5d/%5d = %.3f"
              % (rec, npaint, dx, dy, hit, tot, hit / tot))

    # control: the .tmp backdrop over the same ROI (it paints 0 there per F2)
    t = plane(TMP, 639, 479)
    hit = tot = 0
    for (sx, sy) in roi_px:
        c = t[sy][sx]
        if c:
            tot += 1
            if P[c] == px[sx, sy]:
                hit += 1
    print("tmp rec0 control: painted %d exact %d (%.3f)" %
          (tot, hit, (hit / tot) if tot else 0.0))

    # what colour IS the rail chrome, and does k10/k11/k19 hold it?
    from collections import Counter
    c = Counter()
    for (sx, sy) in roi_px:
        c[px[sx, sy]] += 1
    print("\nlive upper-rail chrome colours (excl button interiors), top 10:")
    for col, n in c.most_common(10):
        idx = [i for i in range(256) if P[i] == col]
        print("  %s x%-6d pal%s" % (col, n, idx))
    for rec in (10, 11, 19):
        p = plane(SHP % rec, W, H)
        cc = Counter()
        for y in range(H):
            for x in range(W):
                if p[y][x]:
                    cc[P[p[y][x]]] += 1
        print("k%d palette top 8: %s" % (rec, cc.most_common(8)))


if __name__ == "__main__":
    main()
