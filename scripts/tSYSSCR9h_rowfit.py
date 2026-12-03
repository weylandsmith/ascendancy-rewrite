#!/usr/bin/env python3
# tSYSSCR9h witness analysis (D38 item 7 / OQ-SYSSCR S3b port): fit the
# smship19 rec3 ship-row art (the CRELL rec33 art: [rec+0xa7]>>24 == 3,
# T17[race0] == 19 -> lib smship19.shp) against the t9G-a1 witness grab
# work/r1/dbg-tSYSSCR9gA-a1-*/79_crell_after.png at the LAW dest
# (471, 166+84*i - 14) (sysRowCenterOff(145)=-54, off(65)=-14).
# THE PAIR-MAPPING TEST (tSYSSCR-4 lesson: a single-value ramp-map model caps
# a TRANSLATED sprite near 50%): the vendor own-row path blits through the
# team-colour block [0x48c33]+block (RUNTIME heap, tPF3: zero in every save),
# so closure here = (a) geometry alignment scan dx/dy, (b) the per-src-index
# mapping is a near-permutation of palette indices (each src index maps to
# ONE dst index over the sprite body). PASS = best dx/dy at the law dest and
# >=90% of classifiable opaque px consistent with ONE dst index per src index.
import struct, sys
from collections import Counter, defaultdict
from PIL import Image

REPO = "/home/hrethric/projects/ascendancy"
SHOT = sys.argv[1] if len(sys.argv) > 1 else \
    REPO + "/work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/79_crell_after.png"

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

im = Image.open(SHOT).convert("RGB")
px = im.load()
W, Hh, img = decode(REPO + "/extracted/ascend01/data/smship19.shp", 3)
print(f"smship19 rec3 content {W}x{Hh}")

# The witness row carrying the ship art: t9G-a1 79_crell_after.png shows the
# ship in the THIRD painted row band (rows measured y227..310 = row1 band
# 226..310 per F26; the F50/F52 note: ship row idx0 was PAINTED but the
# list SCROLLED/repainted rows Crell I / Crell II / Escutcheon B -- the
# ship row visible in 79_crell_after is the one whose art spans y320..390).
# Scan the whole list interior per-row-band instead of trusting one band.
X0, X1, Y0, Y1 = 475, 631, 143, 393
best = []
for dy in range(Y0, Y1 - Hh + 1):
    for dx in range(X0 - 70, X1 - 20):
        cnt = Counter()
        tot = 0
        for y in range(max(Y0, dy), min(Y1, dy + Hh), 2):
            row = img[y - dy]
            for x in range(max(X0, dx), min(X1, dx + W), 2):
                v = row[x - dx]
                if v == 255: continue
                gi = rgb2idx.get(px[x, y])
                if gi is None: continue
                tot += 1
                cnt[(v, gi)] += 1
        if tot < 200: continue
        # per-src consensus: for each src idx, the modal dst idx
        m = defaultdict(Counter)
        for (v, g), n in cnt.items(): m[v][g] += n
        agree = sum(c.most_common(1)[0][1] for c in m.values())
        best.append((agree / tot, dx, dy, tot, len(m)))
best.sort(reverse=True)
for b in best[:6]:
    print("consensus %.3f dest (%d,%d) classifiable %d srcidx %d" % b)

# refine best with the full-res pass and dump the mapping table
if best:
    _, bdx, bdy, _, _ = best[0]
    m = defaultdict(Counter)
    tot = 0
    for y in range(max(Y0, bdy), min(Y1, bdy + Hh)):
        row = img[y - bdy]
        for x in range(max(X0, bdx), min(X1, bdx + W)):
            v = row[x - bdx]
            if v == 255: continue
            gi = rgb2idx.get(px[x, y])
            tot += 1
            m[v][gi] += 1
    agree = 0
    rows = []
    for v in sorted(m):
        n = sum(m[v].values())
        (g, c), = m[v].most_common(1)
        agree += c
        rows.append((v, n, g, c))
    print("REFINED dest (%d,%d) opaque-in-clip %d consensus %d (%.3f)" %
          (bdx, bdy, tot, agree, agree / tot))
    for v, n, g, c in rows:
        print("  src %3d n=%5d -> dst %s (%.2f)" %
              (v, n, str(g) if g is not None else "unmapped", c / n))
