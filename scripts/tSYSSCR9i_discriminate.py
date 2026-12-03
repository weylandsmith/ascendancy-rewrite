#!/usr/bin/env python3
# tSYSSCR9i R1 part 3 — SELECTOR DISCRIMINATION + residual structure.
# (a) Score EVERY [ds:0x48c33] block the 0x14dbb..0x14ecc selector can pick
#     (+0x1600 / +0x300 / +0x600 / +0x800) plus identity (the port's current
#     RAW path) against the witness at the law dest. If +0x600 wins by a wide
#     margin, the SELECTOR law (rec33: [rec+0x88]=1>0 -> 0x14e06;
#     [rec+0x8c]*4==[rec+0x98] -> 0x14e62; T17[race0]=19 -> neither 0 nor 0xd
#     -> 0x14ecc = +0x600) is confirmed by PIXEL EVIDENCE, not just by bytes.
# (b) Per-row/per-column residual profile for block 6: localised bands =
#     overdraw (name text / shipicon pips / list clip); uniform spread = the
#     table is wrong.
import glob, os, struct, sys, zipfile
from collections import Counter
from PIL import Image

REPO = "/home/hrethric/projects/ascendancy"
SHOT = REPO + "/work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/79_crell_after.png"
SAVD = REPO + "/work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/save"
D_BASE, SIG = 0x242000, (639, 479, 640, 480)


def blocks(savpath):
    mem = zipfile.ZipFile(savpath).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    H = hs[0]
    base = struct.unpack_from("<I", mem, D_BASE + 0x48c33 + H)[0]
    return {o: mem[base + o + H: base + o + H + 256]
            for o in (0x0, 0x300, 0x600, 0x800, 0x1500, 0x1600)}, base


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
blk, base = blocks(slots[-1])
im = Image.open(SHOT).convert("RGB")
px = im.load()
W, Hh, img = decode(REPO + "/extracted/ascend01/data/smship19.shp", 3)
DX, DY = 471, 320

print(f"base [ds:0x48c33] = {hex(base)}  save={os.path.basename(slots[-1])}")
print("=== (a) SELECTOR DISCRIMINATION at law dest (471,320), smship19 rec3 ===")
models = {"IDENTITY (port today / raw 0x5caac path)": bytes(range(256))}
for off, name in ((0x1600, "+0x1600 ([rec+0x88]<=0 branch)"),
                  (0x300, "+0x300 (T17==0 branch)"),
                  (0x600, "+0x600 (T17==19 -> THE rec33 branch)"),
                  (0x800, "+0x800 (else branch)"),
                  (0x1500, "+0x1500 (table 21, tile-select: control)")):
    models[name] = blk[off]
for name, tab in models.items():
    tot = hit = 0
    for y in range(DY, min(480, DY + Hh)):
        row = img[y - DY]
        for x in range(DX, min(640, DX + W)):
            v = row[x - DX]
            if v == 255:
                continue
            gi = rgb2idx.get(px[x, y])
            if gi is None:
                continue
            tot += 1
            hit += (gi == tab[v])
    print(f"  {name:42s} {hit:5d}/{tot} = {hit/max(tot,1):.4f}")

tab = blk[0x600]
print("=== (b) BLOCK6 residual structure (per-row hit rate) ===")
for y in range(DY, min(480, DY + Hh)):
    row = img[y - DY]
    tot = hit = 0
    for x in range(DX, min(640, DX + W)):
        v = row[x - DX]
        if v == 255:
            continue
        gi = rgb2idx.get(px[x, y])
        if gi is None:
            continue
        tot += 1
        hit += (gi == tab[v])
    if tot:
        bar = "#" * int(hit / tot * 40)
        print(f"  y={y} row{y-DY:2d} {hit:4d}/{tot:4d} {hit/tot:5.2f} {bar}")
