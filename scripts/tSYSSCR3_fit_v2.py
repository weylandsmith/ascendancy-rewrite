#!/usr/bin/env python3
"""tSYSSCR-3 S2b+S3 fit v2 — CORRECTED S9 row-walk (C==1 -> skip img[i++]
count, the port's golden walkRows law in rewrite/src/formats/shp.cpp:52-57;
my earlier ta1c-derived decode treated C==1 as skip-1 and drifted).

S2b: header sun disc (t338 x482..495 y15..28, 14x14) vs suns.shp[0..12] at
fine scales, exact-index + ramp-map (translation-table model) scores.
S3: list-row sphere (t338 x525..562 y166..203, 38x38) vs planets.shp[0..54]
at fine scales, same scoring."""
import struct, numpy as np
from PIL import Image

DATA = 'extracted/ascend01/data'
pal = open(f'{DATA}/game.pal', 'rb').read()

def rgb(i):
    r, g, b = pal[3*i], pal[3*i+1], pal[3*i+2]
    return (r << 2) | (r >> 4), (g << 2) | (g >> 4), (b << 2) | (b >> 4)

rgb2idx = {rgb(i): i for i in range(256)}

def walk_rows(buf, i, W, rows):
    out = np.full((rows, W), -1, np.int16)
    for r in range(rows):
        p = 0
        while True:
            if i >= len(buf):
                return out, False
            C = buf[i]; i += 1
            if C == 0:
                break
            n = C >> 1
            if C & 1:
                skip = buf[i]; i += 1
                p += skip
            else:
                v = buf[i]; i += 1
                # literal copy n bytes
                if p < W:
                    out[r, p:min(W, p+n)] = buf[i:i+min(n, max(0, W-p))]
                p += n; i += n
    return out, True

def walk_rows_FIX(buf, i, W, rows):
    """Correct grammar: odd C>1 = literal run of n=C>>1 bytes; C==1 = skip
    count byte; even C = fill n=C>>1 with next byte."""
    out = np.full((rows, W), -1, np.int16)
    for r in range(rows):
        p = 0
        while True:
            if i >= len(buf):
                return out, False
            C = buf[i]; i += 1
            if C == 0:
                break
            if C == 1:
                p += buf[i]; i += 1
                continue
            n = C >> 1
            if C & 1:  # literal
                if p < W:
                    out[r, p:min(W, p+n)] = np.frombuffer(buf[i:i+n], np.uint8)[:max(0, W-p)]
                p += n; i += n
            else:      # fill
                v = buf[i]; i += 1
                if p < W:
                    out[r, p:min(W, p+n)] = v
                p += n
    return out, True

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

im = Image.open("work/r1/dbg-t338-20261107-224027/10_state16_screen.png").convert("RGB")
arr = np.array(im, np.int16)

def target(x0, y0, w, h, bg):
    t = np.zeros((h, w), np.int16)
    m = np.zeros((h, w), bool)
    for y in range(h):
        for x in range(w):
            c = tuple(arr[y0+y, x0+x])
            i = rgb2idx.get(c, -2)
            t[y, x] = i
            m[y, x] = i != -2 and i not in bg
    return t, m

def fit(rec, W, H, tgt, msk, scale, cx, cy):
    h, w = tgt.shape
    ramp = {}
    tot = exact = 0
    for ty in range(h):
        for tx in range(w):
            if not msk[ty, tx]:
                continue
            sx = int(round((tx - cx) / scale + (W - 1) / 2))
            sy = int(round((ty - cy) / scale + (H - 1) / 2))
            if 0 <= sx < W and 0 <= sy < H:
                v = int(rec[sy, sx])
                if v >= 0:
                    tot += 1
                    t = int(tgt[ty, tx])
                    if v == t:
                        exact += 1
                    ramp.setdefault(v, {}).setdefault(t, 0)
                    ramp[v][t] += 1
    mapped = sum(max(dd.values()) for dd in ramp.values())
    return exact, mapped, tot

def sweep(lib, tgt, msk, scales, label):
    print(f"== {label}: target opaque {int(msk.sum())}")
    res = []
    for k, (rec, W, H, ok) in lib.items():
        ys, xs = np.where(rec >= 0)
        if len(xs) == 0:
            continue
        bw, bh = xs.max()-xs.min()+1, ys.max()-ys.min()+1
        best = (0, 0, 0, None, None, None)
        for s in scales:
            for cy in range(4, max(5, min(H, 12))):
                for cx in range(4, max(5, min(W, 12))):
                    e, m, t = fit(rec, W, H, tgt, msk, s, cx, cy)
                    if t > msk.sum() * 0.5 and m > best[1]:
                        best = (e, m, t, s, cx, cy)
        if best[3] is not None:
            res.append((best[1]/best[2], k, bw, bh, best))
    res.sort(reverse=True)
    for f, k, bw, bh, b in res[:8]:
        print(f"  k{k:<3} bbox {bw}x{bh} scale {b[3]} c({b[4]},{b[5]}) exact {b[0]}/{b[2]} rampmap {b[1]}/{b[2]} = {100*f:.1f}%")
    return res

suns = load_lib('suns.shp')
planets = load_lib('planets.shp')
# sanity: print a couple of decoded bboxes with the FIXED walk
for k in (12,):
    rec, W, H, ok = suns[k]
    ys, xs = np.where(rec >= 0)
    print(f"suns k{12} {W}x{H} ok={ok} bbox {xs.min()},{ys.min()}..{xs.max()},{ys.max()} n={len(xs)}")
for k in (0, 1, 6, 11):
    rec, W, H, ok = planets[k]
    ys, xs = np.where(rec >= 0)
    print(f"planets k{k} {W}x{H} ok={ok} bbox {xs.min()},{ys.min()}..{xs.max()},{ys.max()} n={len(xs)}")

BG = {200, 196, 0, 1, 65, 40}
tgtH, mskH = target(482, 15, 14, 14, BG)
sweep(suns, tgtH, mskH, [round(v, 3) for v in np.arange(0.08, 1.02, 0.01)], "S2b header sun (bg-excluded)")

tgtS, mskS = target(525, 166, 38, 38, {0, 1})
sweep(planets, tgtS, mskS, [round(v, 3) for v in np.arange(0.2, 1.05, 0.05)], "S3 list sphere")
