#!/usr/bin/env python3
# tSYSSCR9i part 6 — RESIDUAL MECHANISM HYPOTHESES, tested offline.
# H1 PRODUCIBLE-RATE: the residual may be pixels the block CANNOT produce
#   (background/text overdraw). Rate = (px whose observed idx is in the block's
#   output set) vs (hit rate) — a chance baseline for a random pick.
# H2 RAMP-SHIFT: residual observed == block6[src] +/- k for small k
#   (an adjacent shade-ladder block, i.e. the family ladder idx2..20).
# H3 SECOND TABLE: the 0x5cf96 blit has TWO lookup tables — run-length fill
#   uses [eax+0x8308] (0x5d1c1) but the LITERAL run path uses [eax+0x8aeb8]
#   (0x5d1fa..0x5d223). If the literal-run table is a DIFFERENT global, the
#   residual could be the literal path. Find what 0x8aeb8 is (ds-relative) and
#   test it. NOTE 0x8aeb8 - 0x8308 = 0xbb0.
import glob, os, struct, zipfile
from collections import Counter
from PIL import Image

REPO = "/home/hrethric/projects/ascendancy"
SHOT = REPO + "/work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/79_crell_after.png"
SAVD = REPO + "/work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/save"
D_BASE = 0x242000


def mem_of(savpath):
    return zipfile.ZipFile(savpath).read("Memory")


def H_of(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]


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
mem = mem_of(slots[-1])
H = H_of(mem)
base = struct.unpack_from("<I", mem, D_BASE + 0x48c33 + H)[0]
tab6 = mem[base + 0x600 + H: base + 0x600 + H + 256]
outs = set(tab6)
im = Image.open(SHOT).convert("RGB")
px = im.load()
W, Hh, img = decode(REPO + "/extracted/ascend01/data/smship19.shp", 3)
DX, DY = 471, 320

tot = hit = 0
resid = []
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
            hit += 1
        else:
            resid.append((x, y, v, gi))
print(f"classifiable {tot} hit {hit} ({hit/tot:.4f}) resid {len(resid)}")

# H1
in_out_resid = sum(1 for _, _, v, gi in resid if gi in outs)
print(f"H1 residual px whose observed idx IS in block6's output set: "
      f"{in_out_resid}/{len(resid)} = {in_out_resid/len(resid):.3f}")
# chance baseline: pick a random output index, chance it equals observed
obs_dist = Counter(gi for _, _, _, gi in resid)
chance = sum(n * (n if gi in outs else 0) for gi, n in obs_dist.items()) / len(resid)
print(f"    observed-idx distribution entropy baseline: top single observed "
      f"idx covers {obs_dist.most_common(1)[0][1]/len(resid):.3f} of residual")

# H2 ramp shift
for k in range(-4, 5):
    if k == 0:
        continue
    n = sum(1 for _, _, v, gi in resid if gi == (tab6[v] + k) & 0xFF)
    print(f"H2 observed == block6[src]{k:+d}: {n}/{len(resid)} = "
          f"{n/len(resid):.3f}")

# H3 the literal-run table at ds:0x8aeb8
print("H3 ds:0x8aeb8 (0x8308+0xbb0):")
for name, ds_off in (("active_map+0xbb0", 0x8aeb8), ("active_map", 0x8308)):
    lin = D_BASE + ds_off
    blob = mem[lin + H: lin + H + 256]
    print(f"  {name} @ds {hex(ds_off)}: head {blob[:16].hex()} "
          f"distinct={len(set(blob))}")
# is the live ds:0x8308 buffer equal to block6 (i.e. the ship install was the
# last install before the autosave)?
print(f"  ds:0x8308 == block6? {blob == tab6}  (active_map vs +0x600 block)")
am = mem[D_BASE + 0x8308 + H: D_BASE + 0x8308 + H + 256]
for i in range(24):
    b = mem[base + i * 0x100 + H: base + i * 0x100 + H + 256]
    if b == am:
        print(f"  ACTIVE ds:0x8308 EQUALS family block idx {i}")
