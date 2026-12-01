#!/usr/bin/env python3
"""tSYSSCR-3 S2b/S3 ALL-LIBRARY FIT: no suns.shp/planets.shp record at any
0x5d5a1 scale reaches >52% ramp-map on the header disc or >30% on the list
sphere. Census EVERY .shp record with a plausible bbox and fit both targets
(exact + ramp-map) at scales {1.0,0.5,0.3333,0.25} + fine 0.10..1.00."""
import struct, glob, os, numpy as np
from PIL import Image

DATA = 'extracted/ascend01/data'
pal = open(f'{DATA}/game.pal', 'rb').read()

def rgb(i):
    r, g, b = pal[3*i], pal[3*i+1], pal[3*i+2]
    return (r << 2) | (r >> 4), (g << 2) | (g >> 4), (b << 2) | (b >> 4)

rgb2idx = {rgb(i): i for i in range(256)}

def walk(buf, i, W, rows):
    out = np.full((rows, W), -1, np.int16)
    for r in range(rows):
        p = 0
        while True:
            if i >= len(buf):
                return out
            C = buf[i]; i += 1
            if C == 0:
                break
            if C == 1:
                p += buf[i]; i += 1
                continue
            n = C >> 1
            if C & 1:
                if p < W:
                    out[r, p:min(W, p+n)] = np.frombuffer(buf[i:i+n], np.uint8)[:max(0, W-p)]
                p += n; i += n
            else:
                v = buf[i]; i += 1
                if p < W:
                    out[r, p:min(W, p+n)] = v
                p += n
    return out

def load_lib(path):
    d = open(path, 'rb').read()
    if d[:4] != b'1.10':
        return {}
    count, tsz = struct.unpack('<II', d[4:12])
    if count > 400:
        return {}
    starts = [0x10 + tsz]
    for j in range(1, count):
        starts.append(struct.unpack('<I', d[0x10+(j-1)*8:0x14+(j-1)*8])[0])
    starts.append(len(d))
    out = {}
    for k in range(count):
        s = starts[k]
        sp = s + 8 if k == 0 else s + 0x18
        try:
            L, T, R, B = struct.unpack('<4i', d[sp-0x10:sp])
        except struct.error:
            continue
        W, H = R-L+1, B-T+1
        if not (8 <= W <= 150 and 8 <= H <= 150):
            continue
        out[k] = walk(d, sp, W, H)
    return out

im = Image.open("work/r1/dbg-t338-20261107-224027/10_state16_screen.png").convert("RGB")
arr = np.array(im, np.int16)

def target(x0, y0, w, h, bg):
    t = np.zeros((h, w), np.int16)
    m = np.zeros((h, w), bool)
    for y in range(h):
        for x in range(w):
            i = rgb2idx.get(tuple(arr[y0+y, x0+x]), -2)
            t[y, x] = i
            m[y, x] = i != -2 and i not in bg
    return t, m

tgtH, mskH = target(482, 15, 14, 14, {200, 196, 0, 1, 65, 40})
tgtS, mskS = target(525, 166, 38, 38, {0, 1})

def fit(rec, tgt, msk, scale, cx, cy):
    h, w = tgt.shape
    H, W = rec.shape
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
    return exact, sum(max(dd.values()) for dd in ramp.values()), tot

SCALES = [1.0, 0.5, 1/3, 0.25] + [round(v, 2) for v in np.arange(0.10, 1.01, 0.02)]
resH, resS = [], []
for path in sorted(glob.glob(f'{DATA}/*.shp')):
    lib = os.path.basename(path)
    recs = load_lib(path)
    for k, rec in recs.items():
        ys, xs = np.where(rec >= 0)
        if len(xs) < 40:
            continue
        bw, bh = xs.max()-xs.min()+1, ys.max()-ys.min()+1
        sub = rec[ys.min():ys.max()+1, xs.min():xs.max()+1]
        # header target 14x14: candidate bbox 10..60
        if 10 <= bw <= 60 and 10 <= bh <= 60:
            best = (0, 0, 0, None)
            for s in SCALES:
                sw, sh = max(1, round(bw*s)), max(1, round(bh*s))
                if abs(sw-14) > 3 or abs(sh-14) > 3:
                    continue
                for cy in (6, 7):
                    for cx in (6, 7):
                        e, m, t = fit(sub, tgtH, mskH, s, cx, cy)
                        if t > 110 and m > best[1]:
                            best = (e, m, t, s)
            if best[3] is not None:
                resH.append((best[1]/best[2], lib, k, bw, bh, best))
        # sphere target 38x38: candidate bbox 30..100
        if 30 <= bw <= 100 and 30 <= bh <= 100:
            best = (0, 0, 0, None)
            for s in [1.0, 0.75, 2/3, 0.6, 0.5, 0.4]:
                sw, sh = max(1, round(bw*s)), max(1, round(bh*s))
                if abs(sw-38) > 3 or abs(sh-38) > 3:
                    continue
                for cy in (18, 19):
                    for cx in (18, 19):
                        e, m, t = fit(sub, tgtS, mskS, s, cx, cy)
                        if t > 700 and m > best[1]:
                            best = (e, m, t, s)
            if best[3] is not None:
                resS.append((best[1]/best[2], lib, k, bw, bh, best))

resH.sort(reverse=True)
resS.sort(reverse=True)
print("== S2b header-disc top 10 (all libs, bbox 10..60):")
for f, lib, k, bw, bh, b in resH[:10]:
    print(f"  {lib} k{k} bbox {bw}x{bh} scale {b[3]:.3f} exact {b[0]}/{b[2]} rampmap {b[1]}/{b[2]} = {100*f:.1f}%")
print("== S3 list-sphere top 10 (all libs, bbox 30..80):")
for f, lib, k, bw, bh, b in resS[:10]:
    print(f"  {lib} k{k} bbox {bw}x{bh} scale {b[3]:.3f} exact {b[0]}/{b[2]} rampmap {b[1]}/{b[2]} = {100*f:.1f}%")
