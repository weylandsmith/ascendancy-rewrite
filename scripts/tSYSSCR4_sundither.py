#!/usr/bin/env python3
"""tSYSSCR-4 S2b: PAIR-DITHER re-score of the header sun disc vs suns.shp.

WHY: the measured header disc (docs/re/_wip_tSYSSCR4.md F2) is a radial ramp
drawn in ADJACENT-INDEX PAIRS (82/232, 83/233, 84/230/231, 85/87/228, core 15).
A source sprite that is itself dithered between adjacent ramp levels scores
~50% under tSYSSCR-3's SINGLE-INDEX majority model (its reported best was
exactly 49.7% for suns k10) — so that census did NOT refute a sprite; it only
refuted a NON-dithered single-map sprite. This script tests the model the
measurement implies: one source index may map to a SET of <=2 measured values
(the dither pair), fit per source index, scored honestly with a complexity
penalty (distinct source indices used).

Model: nearest-neighbour resample of record bbox -> 15x15 disc box; keep only
measured non-bg pixels; map src idx -> multiset of measured idx;
score1 = frac matching the modal value, score2 = frac matching top-2 values,
penalised by the number of distinct source indices (a map that uses 40 source
indices can fit anything, so report n_src too).
"""
import struct, sys, os
import numpy as np
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tSYSSCR3_fit_v2 import walk_rows_FIX  # golden row-walk (shp.cpp:52-57)

DATA = 'extracted/ascend01/data'
pal = open(f'{DATA}/game.pal', 'rb').read()

def rgb(i):
    r, g, b = pal[3*i], pal[3*i+1], pal[3*i+2]
    return (r << 2) | (r >> 4), (g << 2) | (g >> 4), (b << 2) | (b >> 4)

rgb2idx = {rgb(i): i for i in range(256)}

# measured disc box (tSYSSCR4 F1): opaque bbox x482..496 y15..28
X0, Y0, X1, Y1 = 482, 15, 496, 28
BG = {200, 196, 0, 1}

def load_lib(lib):
    d = open(f'{DATA}/{lib}', 'rb').read()
    count, tsz = struct.unpack('<II', d[4:12])
    starts = [0x10 + tsz]
    for j in range(1, count):
        starts.append(struct.unpack('<I', d[0x10+(j-1)*8:0x14+(j-1)*8])[0])
    starts.append(len(d))
    out = {}
    for k in range(count):
        s = starts[k]
        sp = s + 8 if k == 0 else s + 0x18
        L, T, R, B = struct.unpack('<4i', d[sp-0x10:sp])
        W, H = R-L+1, B-T+1
        if not (1 <= W <= 200 and 1 <= H <= 200):
            continue
        idx, ok = walk_rows_FIX(d, sp, W, H)
        out[k] = (idx, W, H, ok)
    return out

def main():
    im = Image.open("work/r1/dbg-t338-20261107-224027/10_state16_screen.png").convert("RGB")
    px = im.load()
    tgt = np.full((Y1-Y0+1, X1-X0+1), -1, np.int16)
    for y in range(Y0, Y1+1):
        for x in range(X0, X1+1):
            i = rgb2idx.get(px[x, y])
            if i is not None and i not in BG:
                tgt[y-Y0, x-X0] = i
    tmask = tgt >= 0
    n = int(tmask.sum())
    print("target opaque px:", n, "box", X1-X0+1, "x", Y1-Y0+1)

    best = []
    for lib in ('suns.shp',):
        for k, (idx, W, H, ok) in sorted(load_lib(lib).items()):
            sm = idx >= 0
            if not sm.any():
                continue
            ys, xs = np.nonzero(sm)
            sw, sh = xs.max()-xs.min()+1, ys.max()-ys.min()+1
            for s in [round(0.10+0.01*i, 2) for i in range(91)]:
                w = max(1, round(sw*s)); h = max(1, round(sh*s))
                if abs(w-(X1-X0+1)) > 2 or abs(h-(Y1-Y0+1)) > 2:
                    continue
                # nearest-neighbour resample of the record bbox into the box
                src = np.full(tgt.shape, -1, np.int16)
                x0 = xs.min(); y0 = ys.min()
                for yy in range(tgt.shape[0]):
                    for xx in range(tgt.shape[1]):
                        sx = x0 + min(sw-1, int((xx+0.5)*sw/w))
                        sy = y0 + min(sh-1, int((yy+0.5)*sh/h))
                        src[yy, xx] = idx[sy, sx]
                m = tmask & (src >= 0)
                if m.sum() < n*0.8:
                    continue
                sv = src[m]; tv = tgt[m]
                uniq, inv = np.unique(sv, return_inverse=True)
                counts = np.bincount(inv, minlength=len(uniq))
                top1 = 0; top2 = 0
                for u in range(len(uniq)):
                    vals, c = np.unique(tv[inv == u], return_counts=True)
                    order = np.argsort(-c)
                    top1 += c[order[0]]
                    top2 += c[order[:2]].sum()
                best.append((top2/m.sum(), top1/m.sum(), len(uniq), m.sum(),
                             lib, k, s, round(sw*s, 2), round(sh*s, 2)))
    best.sort(reverse=True)
    print("  top-2-pair score | top-1 | n_src_idx | npix | lib rec scale")
    for b in best[:25]:
        print("  %.3f  top1 %.3f  nsrc %3d  n %4d  %s k%d s=%.2f (%dx%d)" %
              (b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7], b[8]))
    if not best:
        print("  no candidate produced >=80% opaque coverage of the target box")

if __name__ == "__main__":
    main()
