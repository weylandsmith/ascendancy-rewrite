#!/usr/bin/env python3
# tSYSSCR9i part 5 — ATTRIBUTING THE 24% RESIDUAL. ds:0x8308 is a GLOBAL
# STICKY active-map buffer (0x5cf77 memcpy, no save/restore — tSELGREY F11),
# so a repaint of any region between the ship blit and the grab can re-paint
# through ANOTHER block of the same [0x48c33]+i*0x100 family. Test: for every
# residual pixel, which family block b (or IDENTITY) satisfies tab_b[src] ==
# observed? One dominant b => that block repainted the region (overdraw), NOT
# a wrong table. Also tests tab[tab[src]] (double translation).
import glob, os, struct, zipfile
from collections import Counter
from PIL import Image

REPO = "/home/hrethric/projects/ascendancy"
SHOT = REPO + "/work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/79_crell_after.png"
SAVD = REPO + "/work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/save"
D_BASE = 0x242000


def fam(savpath):
    mem = zipfile.ZipFile(savpath).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    H = hs[0]
    base = struct.unpack_from("<I", mem, D_BASE + 0x48c33 + H)[0]
    return {i: mem[base + i * 0x100 + H: base + i * 0x100 + H + 256]
            for i in range(24)}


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
F = fam(slots[-1])
tab6 = F[6]
dbl = bytes(tab6[v] for v in tab6)
im = Image.open(SHOT).convert("RGB")
px = im.load()
W, Hh, img = decode(REPO + "/extracted/ascend01/data/smship19.shp", 3)
DX, DY = 471, 320

tot = hit6 = 0
attrib = Counter()
band_attrib = Counter()
unexplained = []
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
        if gi == tab6[v]:
            hit6 += 1
            continue
        who = [i for i, t in F.items() if t[v] == gi]
        if dbl[v] == gi:
            who.append("DOUBLE6")
        if not who:
            unexplained.append((x, y, v, gi))
        for w in who:
            attrib[w] += 1
            if 336 <= y <= 345:
                band_attrib[w] += 1
print(f"classifiable {tot}; block6 exact {hit6} ({hit6/tot:.4f}); "
      f"residual {tot-hit6}")
print("residual attributable to family block (idx -> px):",
      sorted(attrib.items(), key=lambda kv: -kv[1])[:10])
print("band y336..345 attribution:",
      sorted(band_attrib.items(), key=lambda kv: -kv[1])[:8])
print(f"UNEXPLAINED by ANY family block: {len(unexplained)} px "
      f"({len(unexplained)/tot:.3f} of classifiable)")
print("unexplained sample:", unexplained[:15])
byrow = Counter(y for _, y, _, _ in unexplained)
print("unexplained per-row top:", byrow.most_common(12))
