#!/usr/bin/env python3
"""tSYSSCR-3 S3: fit the MEASURED state-16 list-row sphere (t338 row 0,
bbox x525..562 y166..203 = 38x38, scripts/tSYSSCR3_measure3.py follow-up)
against all 55 planets.shp records at fine scales, nearest-neighbour sampling
(the vendor FUN_0005d5a1 law), exact palette-index score; plus a RAMP-REMAPPED
score (per-source-index majority target index = translation-table model,
tSELGREY ds:0x8308 law) so a tonally translated record still scores.
Usage: tSYSSCR3_spherefit.py"""
import struct, numpy as np
from PIL import Image

DATA = 'extracted/ascend01/data'
pal = open(f'{DATA}/game.pal', 'rb').read()
PAL = np.array([[(pal[3*i] << 2) | (pal[3*i] >> 4),
                 (pal[3*i+1] << 2) | (pal[3*i+1] >> 4),
                 (pal[3*i+2] << 2) | (pal[3*i+2] >> 4)] for i in range(256)], np.int16)

def decode(d, sp, W, H, end):
    px = np.zeros((H, W), np.int16) - 1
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
    count, tsz = struct.unpack('<II', d[4:12])
    starts = [0x10 + tsz]
    for j in range(1, count):
        starts.append(struct.unpack('<I', d[0x10+(j-1)*8:0x14+(j-1)*8])[0])
    starts.append(len(d))
    out = []
    for k in range(count):
        s, e = starts[k], starts[k+1]
        sp = s + 8 if k == 0 else s + 0x18
        L, T, R, B = struct.unpack('<4i', d[sp-0x10:sp])
        W, H = R-L+1, B-T+1
        if W < 1 or H < 1 or W > 200 or H > 200:
            continue
        out.append((k, decode(d, sp, W, H, e)))
    return out

im = Image.open("work/r1/dbg-t338-20261107-224027/10_state16_screen.png").convert("RGB")
arr = np.array(im, np.int16)
# target: 38x38 at x525..562 y166..203; map each px to nearest palette index
tgt_rgb = arr[166:204, 525:563]
d2 = ((PAL[None, None, :, :] - tgt_rgb[:, :, None, :])**2).sum(-1)
tgt_idx = d2.argmin(-1).astype(np.int16)
tmin = d2.min(-1)
opaque = tmin < 900  # exclude near-black background px from scoring
print("target opaque px:", int(opaque.sum()))

def score(rec, scale, cx, cy):
    H, W = rec.shape
    ok = tot = 0
    ramp = {}
    for ty in range(38):
        for tx in range(38):
            if not opaque[ty, tx]:
                continue
            sx = int(round((tx - cx) / scale + (W - 1) / 2))
            sy = int(round((ty - cy) / scale + (H - 1) / 2))
            if 0 <= sx < W and 0 <= sy < H:
                v = rec[sy, sx]
                if v >= 0:
                    tot += 1
                    t = int(tgt_idx[ty, tx])
                    if v == t:
                        ok += 1
                    ramp.setdefault(int(v), {}).setdefault(t, 0)
                    ramp[int(v)][t] += 1
    ramp_ok = sum(max(d.values()) for d in ramp.values())
    return ok, ramp_ok, tot

results = []
for lib in ('planets.shp',):
    for k, rec in load_lib(lib):
        H, W = rec.shape
        ys, xs = np.where(rec >= 0)
        if len(xs) == 0:
            continue
        bw, bh = xs.max()-xs.min()+1, ys.max()-ys.min()+1
        best = (0, 0, 0, None)
        for s in [round(v, 3) for v in np.arange(0.15, 1.05, 0.05)]:
            for cy in (18, 19):
                for cx in (18, 19):
                    ok, rk, tot = score(rec, s, cx, cy)
                    if tot > 700 and rk > best[2]:
                        best = (ok, rk, tot, s)
        if best[3] is not None:
            results.append((best[2] and best[1]/best[2], k, bw, bh, best))
            print(f"k{k:<3} bbox {bw}x{bh} best scale {best[3]} exact {best[0]}/{best[2]} rampmap {best[1]}/{best[2]} = {100*best[1]/best[2]:.1f}%")
results.sort(reverse=True)
print("TOP:", [(f"{r[0]:.3f}", f"k{r[1]}", r[4]) for r in results[:5]])
