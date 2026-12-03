#!/usr/bin/env python3
# tSYSSCR9i R1 FIT part 2 — ALIGNMENT SCAN under the BLOCK6 MODEL + residual
# attribution. Part 1 (scripts/tSYSSCR9i_blockfit.py) measured exact
# BLOCK6[src]==observed = 0.7579 at the t9H law dest (471,320) and found the
# per-src modal dst == BLOCK6[src] for 62/63 src classes. This script asks
# (a) does the block-model score peak AT the law dest (independent geometry
# confirmation, model-driven rather than consensus-driven), and (b) where do
# the residual pixels live (expected: the name-text band y315..322, the
# shipicon pip column x~605..611 (F54), and the list-interior bottom clip
# y>393 — i.e. OVERDRAW, not a wrong table).
import glob, os, struct, sys, zipfile
from collections import Counter
from PIL import Image

REPO = "/home/hrethric/projects/ascendancy"
SHOT = REPO + "/work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/79_crell_after.png"
SAVD = REPO + "/work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/save"
D_BASE, SIG = 0x242000, (639, 479, 640, 480)


def read_block(savpath, off):
    mem = zipfile.ZipFile(savpath).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    H = hs[0]
    base = struct.unpack_from("<I", mem, D_BASE + 0x48c33 + H)[0]
    return mem[base + off + H: base + off + H + 256]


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
tab6 = read_block(slots[-1], 0x600)
tab_none = bytes(range(256))          # identity = the RAW draw path (port today)
im = Image.open(SHOT).convert("RGB")
px = im.load()
W, Hh, img = decode(REPO + "/extracted/ascend01/data/smship19.shp", 3)

X0, X1, Y0, Y1 = 471, 640, 300, 400


def score(dx, dy, tab):
    tot = hit = 0
    resid = []
    for y in range(max(Y0, dy), min(Y1, dy + Hh)):
        row = img[y - dy]
        for x in range(max(X0, dx), min(X1, dx + W)):
            v = row[x - dx]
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
    return hit, tot, resid


print("=== MODEL-DRIVEN ALIGNMENT SCAN (score = BLOCK6[src]==observed) ===")
res = []
for dy in range(312, 330):
    for dx in range(461, 482):
        h, t, _ = score(dx, dy, tab6)
        if t > 200:
            res.append((h / t, dx, dy, t))
res.sort(reverse=True)
for s, dx, dy, t in res[:6]:
    print(f"  block-model {s:.4f} dest ({dx},{dy}) classifiable {t}")
h0, t0, _ = score(471, 320, tab_none)
print(f"  RAW/identity model at the law dest: {h0}/{t0} = {h0/max(t0,1):.4f}"
      "   (the port's current draw path)")

print("=== RESIDUAL ATTRIBUTION at the law dest (471,320) ===")
h, t, resid = score(471, 320, tab6)
bands = Counter()
for x, y, v, gi in resid:
    if 313 <= y <= 324:
        bands["name-text band y313..324 (F54 'Escutcheon B')"] += 1
    elif 601 <= x <= 615:
        bands["shipicon pip column x601..615 (F54)"] += 1
    elif y > 393:
        bands["list-interior clip y>393"] += 1
    else:
        bands["other"] += 1
for k, v in bands.most_common():
    print(f"  {k}: {v}")
oth = [(x, y, v, gi) for (x, y, v, gi) in resid
       if not (313 <= y <= 324 or 601 <= x <= 615 or y > 393)]
print(f"  'other' sample (x,y,src,obs): {oth[:12]}")
oc = Counter((v, gi) for _, _, v, gi in oth)
print(f"  'other' distinct (src->obs) pairs top10: {oc.most_common(10)}")
# how many 'other' residuals are one of the block's OWN outputs (i.e. could be
# an install-order/ambient-table artefact) vs foreign indices?
outs = set(tab6)
foreign = sum(1 for _, _, v, gi in oth if gi not in outs)
print(f"  'other' residual px whose observed idx is NOT any block-6 output: "
      f"{foreign}/{len(oth)}")
