import struct
import numpy as np
from PIL import Image

SHP = "extracted/ascend01/data/raceflag.shp"
d = open(SHP, "rb").read()
n = struct.unpack_from("<I", d, 4)[0]
tsz = struct.unpack_from("<I", d, 8)[0]
starts = [0x10 + tsz]
for k in range(n - 1):
    starts.append(struct.unpack_from("<Q", d, 0x10 + 8 * k)[0])

def decode(k):
    rec = starts[k]
    s_off = rec + 8 if k == 0 else rec + 0x18
    b_off = s_off - 0x10
    L, T, R, B = struct.unpack_from("<iiii", d, b_off)
    W, H = R - L + 1, B - T + 1
    out = np.full((H, W), -1, np.int32)
    i = s_off
    for r in range(H):
        p = 0
        while i < len(d):
            C = d[i]; i += 1
            if C == 0: break
            if C == 1:
                p += d[i]; i += 1; continue
            cnt = C >> 1
            if C & 1:
                for _ in range(cnt):
                    if 0 <= p < W: out[r, p] = d[i]
                    p += 1; i += 1
            else:
                v = d[i]; i += 1
                for _ in range(cnt):
                    if 0 <= p < W: out[r, p] = v
                    p += 1; i += 1
    return out, L, T, W, H

palraw = open("extracted/ascend01/data/game.pal", "rb").read()[:768]
pal = np.array([[int((v << 2) | (v >> 4)) for v in palraw[3 * i:3 * i + 3]]
                for i in range(256)], dtype=int)

a = np.asarray(Image.open("work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/81_row_after.png").convert("RGB")).astype(int)

print("== fit ALL raceflag records, x 468..500, y 4..22, exact pal ==")
best = []
for k in range(n):
    plane, L, T, W, H = decode(k)
    vis = plane >= 0
    if vis.sum() == 0: continue
    rgb = pal[np.maximum(plane, 0)]
    for y0 in range(4, 23):
        for x0 in range(468, 501):
            reg = a[y0:y0 + H, x0:x0 + W]
            m = (reg[vis] == rgb[vis]).mean()
            best.append((round(float(m), 4), k, x0, y0, W, H, int(vis.sum())))
best.sort(reverse=True)
for b in best[:8]: print("  ", b)

# exact pal19 text pixels in AFTER header band (0,170,81)
p19 = pal[19]
print("pal19 =", tuple(p19))
g = (np.abs(a[:, :, 0] - p19[0]) < 12) & (np.abs(a[:, :, 1] - p19[1]) < 12) & (np.abs(a[:, :, 2] - p19[2]) < 12)
band = g[0:50, 466:640]
ys, xs = np.nonzero(band)
print("AFTER exact-pal19 px:", int(band.sum()))
# cluster into components by x-gap
cols = sorted(set(xs.tolist()))
cl = []
for x in cols:
    if cl and x - cl[-1][-1] <= 4: cl[-1].append(x)
    else: cl.append([x])
for c in cl:
    sub = band[:, c[0]:c[-1] + 1]
    ys2, _ = np.nonzero(sub)
    print("  text/box cluster x", 466 + c[0], "..", 466 + c[-1], "y", ys2.min(), "..", ys2.max(), "n", int(sub.sum()))
