import struct
import numpy as np
from PIL import Image

palraw = open("extracted/ascend01/data/game.pal", "rb").read()[:768]
pal = np.array([[int((v << 2) | (v >> 4)) for v in palraw[3 * i:3 * i + 3]]
                for i in range(256)], dtype=int)

# (a) does the k19 FRAME plane itself paint the emblem box zone (screen
# x476..490 y11..35 -> plane x10..24 y11..35, plane origin (466,0))?
k19 = np.frombuffer(open("/tmp/tSYS2D/cur/r19.idx", "rb").read(), dtype=np.uint8)
k19 = k19[:142 * 174].reshape(142, 174)
zone = k19[11:36, 10:25]
print("k19 plane box-zone painted px:", int((zone > 0).sum()), "of", zone.size)
vals = sorted(set(zone[zone > 0].tolist()))
print("  idx values:", vals[:12], "colors:", [tuple(pal[v].tolist()) for v in vals[:6]])

# (b) rec20 fit on the VEGA witness too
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
    L, T, R, B = struct.unpack_from("<iiii", d, s_off - 0x10)
    W, H = R - L + 1, B - T + 1
    out = np.full((H, W), -1, np.int32); i = s_off
    for r in range(H):
        p = 0
        while i < len(d):
            C = d[i]; i += 1
            if C == 0: break
            if C == 1: p += d[i]; i += 1; continue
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
    return out
plane = decode(20)
vis = plane >= 0
rgb = pal[np.maximum(plane, 0)]
for tag, p in (("CRELL", "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/81_row_after.png"),
               ("VEGA", "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/13_row_after.png")):
    a = np.asarray(Image.open(p).convert("RGB")).astype(int)
    reg = a[11:11 + plane.shape[0], 476:476 + plane.shape[1]]
    m = (reg[vis] == rgb[vis]).mean()
    print(tag, "rec20 at (476,11):", round(float(m), 4), "painted", int(vis.sum()))

# (c) name-text anchor: exact pal19 px excluding the emblem box columns
p19 = pal[19]
for tag, p in (("CRELL", "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/81_row_after.png"),
               ("VEGA", "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/13_row_after.png")):
    a = np.asarray(Image.open(p).convert("RGB")).astype(int)
    g = (np.abs(a[:, :, 0] - p19[0]) < 12) & (np.abs(a[:, :, 1] - p19[1]) < 12) & (np.abs(a[:, :, 2] - p19[2]) < 12)
    band = g[0:50, 493:610]
    ys, xs = np.nonzero(band)
    print(tag, "name text x", 493 + xs.min(), "..", 493 + xs.max(), "y", ys.min(), "..", ys.max(), "n", int(band.sum()))
