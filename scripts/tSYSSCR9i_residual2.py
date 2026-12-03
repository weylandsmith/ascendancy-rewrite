#!/usr/bin/env python3
# tSYSSCR9i part 4 — WHERE is the block-6 residual? per-x profile of the
# y336..345 dead band + observed-index census there, and the same census for
# the whole residual set, to separate OVERDRAW (a second painter) from a
# WRONG TABLE (residual spread uniformly over the sprite).
import glob, os, struct, zipfile
from collections import Counter
from PIL import Image

REPO = "/home/hrethric/projects/ascendancy"
SHOT = REPO + "/work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/79_crell_after.png"
SAVD = REPO + "/work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/save"
D_BASE = 0x242000


def block6(savpath):
    mem = zipfile.ZipFile(savpath).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    H = hs[0]
    base = struct.unpack_from("<I", mem, D_BASE + 0x48c33 + H)[0]
    return mem[base + 0x600 + H: base + 0x600 + H + 256]


def decode(p, k):
    d = open(p, "rb").read()
    magic, count, tsz = struct.unpack_from("<III", d, 0)
    st = [0x10 + tsz] + [struct.unpack_from("<Q", d, 0x10 + 8 * q)[0]
                         for q in range(count - 1)]
    soff = st[k] + (8 if k == 0 else 0x18)
    L, T, R, B = struct.unpack_from("<iiii", d, st[k] + 8)
    W, Hh = R - L + 1, B - T + 1
    img = [[255] * W for _ in range(Hh)]
    i = soff
    for row in range(Hh):
        x = 0
        while True:
            c = d[i]; i += 1
            if c == 0: break
            if c == 1: x += d[i] + 1; i += 1; continue
            if c & 1:
                n = c >> 1
                for _ in range(n):
                    if x < W: img[row][x] = d[i]
                    x += 1; i += 1
            else:
                n = c >> 1; v = d[i]; i += 1
                for _ in range(n):
                    if x < W: img[row][x] = v
                    x += 1
    return W, Hh, img


palraw = open(REPO + "/extracted/ascend01/data/game.pal", "rb").read()
pal = [tuple((v << 2) | (v >> 4) for v in palraw[3 * i:3 * i + 3])
       for i in range(256)]
rgb2idx = {}
for i, c in enumerate(pal):
    rgb2idx.setdefault(c, i)
slots = sorted(glob.glob(os.path.join(SAVD, "*.sav")), key=os.path.getmtime)
tab = block6(slots[-1])
im = Image.open(SHOT).convert("RGB")
px = im.load()
W, Hh, img = decode(REPO + "/extracted/ascend01/data/smship19.shp", 3)
DX, DY = 471, 320
palraw_full = palraw

resid = []
tot = hit = 0
for y in range(DY, DY + Hh):
    row = img[y - DY]
    for x in range(DX, DX + W):
        v = row[x - DX]
        if v == 255:
            continue
        gi = rgb2idx.get(px[x, y])
        if gi is None:
            continue
        tot += 1
        if gi == tab[v]:
            hit += 1
        else:
            resid.append((x, y, v, gi))
print(f"total classifiable {tot} hit {hit} ({hit/tot:.4f}) resid {len(resid)}")

band = [r for r in resid if 336 <= r[1] <= 345]
out = [r for r in resid if not (336 <= r[1] <= 345)]
print(f"band y336..345 residual px: {len(band)}  outside: {len(out)}")
xs = sorted({r[0] for r in band})
print(f"band residual x extent {xs[0]}..{xs[-1]} distinct x {len(xs)}")
print("band observed-idx census:", Counter(r[3] for r in band).most_common(8))
print("band src-idx census:", Counter(r[2] for r in band).most_common(8))
print("band block6[src] census:", Counter(tab[r[2]] for r in band).most_common(8))
print("outside observed-idx census:", Counter(r[3] for r in out).most_common(8))

# is the band a FLAT observed colour (a fill/line painter) ?
c = Counter(r[3] for r in band)
print(f"band distinct observed idx = {len(c)}; top share "
      f"{c.most_common(1)[0][1]/len(band):.2f}")

# per-x hit profile outside the band, to find the pip column
perx = Counter()
perx_t = Counter()
for y in range(DY, DY + Hh):
    row = img[y - DY]
    for x in range(DX, DX + W):
        v = row[x - DX]
        if v == 255:
            continue
        gi = rgb2idx.get(px[x, y])
        if gi is None:
            continue
        perx_t[x] += 1
        perx[x] += (gi == tab[v])
bad = [x for x in perx_t if perx[x] / perx_t[x] < 0.5]
print("x columns with hit<0.5:", bad)
