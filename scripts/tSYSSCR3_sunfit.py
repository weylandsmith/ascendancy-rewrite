#!/usr/bin/env python3
"""tSYSSCR-3 S2b: fit the measured 14x14 header sun disc (t338 capture
x482..495 y15..28, palette-indexed) against every suns.shp record scaled by
the scales the binary's scaled blitter FUN_0005d5a1 actually uses (0x4000=0.25,
0x5555=0.3333, 0x8000=0.5, 0x10000=1.0) plus a fine 0.05..1.0 scan.
Sampling model = the blitter's NEAREST-NEIGHBOUR fixed-point step (skip
transparent). Score = exact palette-index match over non-transparent px."""
import struct, numpy as np
from PIL import Image

DATA = 'extracted/ascend01/data'
pal = open(f'{DATA}/game.pal', 'rb').read()
def rgb(i):
    r, g, b = pal[3*i], pal[3*i+1], pal[3*i+2]
    return (r << 2) | (r >> 4), (g << 2) | (g >> 4), (b << 2) | (b >> 4)
rgb2idx = {rgb(i): i for i in range(256)}

def decode(d, sp, W, H, end):
    px = np.zeros((H, W), np.int16) - 1  # -1 transparent
    pos = sp
    for row in range(H):
        col = 0
        while pos < end:
            c = d[pos]; pos += 1
            if c == 0: break
            if c == 1: col += 1; pos += 1
            elif c % 2:
                n = c >> 1
                run = np.frombuffer(d, np.uint8, n, pos)
                px[row, col:col+n] = run[:max(0, W-col)]
                col += n; pos += n
            else:
                n = c >> 1; v = d[pos]; pos += 1
                px[row, col:col+n] = v
    return px

def load_lib(lib):
    d = open(f'{DATA}/{lib}', 'rb').read()
    assert d[:4] == b'1.10'
    count, tsz = struct.unpack('<II', d[4:12])
    starts = [0x10 + tsz]
    for j in range(1, count):
        starts.append(struct.unpack('<I', d[0x10+(j-1)*8:0x14+(j-1)*8])[0])
    starts.append(len(d))
    recs = []
    for k in range(count):
        s, e = starts[k], starts[k+1]
        sp = s + 8 if k == 0 else s + 0x18
        L, T, R, B = struct.unpack('<4i', d[sp-0x10:sp])
        W, H = R-L+1, B-T+1
        if W < 1 or H < 1:
            continue
        recs.append((k, decode(d, sp, W, H, e)))
    return recs

im = Image.open("work/r1/dbg-t338-20261107-224027/10_state16_screen.png").convert("RGB")
px = im.load()
tgt = np.zeros((14, 14), np.int16)
for y in range(14):
    for x in range(14):
        tgt[y, x] = rgb2idx.get(px[482+x, 15+y], -2)

def fit(rec, scale, cx, cy):
    """rec sampled nearest-neighbour at 1/scale steps, centred at (cx,cy) in
    target coords; returns (exact_matches, n_opaque)."""
    H, W = rec.shape
    ok = tot = 0
    for ty in range(14):
        for tx in range(14):
            if tgt[ty, tx] == -2:
                continue
            sx = int((tx - cx) / scale + W / 2)
            sy = int((ty - cy) / scale + H / 2)
            if 0 <= sx < W and 0 <= sy < H:
                v = rec[sy, sx]
                if v >= 0:
                    tot += 1
                    if v == tgt[ty, tx]:
                        ok += 1
    return ok, tot

scales = [1.0, 0.5, 1/3, 0.25] + [round(0.05 + 0.01*i, 2) for i in range(96)]
for lib in ('suns.shp',):
    for k, rec in load_lib(lib):
        best = (0, 0, None, None, None)
        for s in scales:
            for cy in range(5, 10):
                for cx in range(5, 10):
                    ok, tot = fit(rec, s, cx, cy)
                    if tot > 40 and ok > best[0]:
                        best = (ok, tot, s, cx, cy)
        if best[2] is not None:
            print(f"k{k:<3} best ok={best[0]}/{best[1]} = {100*best[0]/best[1]:.1f}% scale={best[2]} c={best[3]},{best[4]}")
