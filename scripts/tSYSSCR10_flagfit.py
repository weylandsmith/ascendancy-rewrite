#!/usr/bin/env python3
"""tSYSSCR-10 — FIT the header owner-emblem law vs the Crell witness.

LAW (docs/re/_wip_tSYSSCR10.md F1-F4): header emblem = raceflag.shp record
T17[race] from lib slot [0x6fd84], TRANSLATED blit 0x5cf96 through the
4-entry ramp: c = 0x13 + 4*T18[race]; TABLE[0x13-c+a] = c-a for a=0..3;
race 0 (T18=0, t9M census 622/622 default scenario): c=19=0x13 ->
TABLE[0..3] = 19,18,17,16, identity elsewhere.
Dest = rect-block origin + X,Y(3,3) + record bbox L,T (0x5d02b adds bbox
x0/y0 to the dest), rect-block = window rect copy; header window rect
surface {474,7,..} (mapchrome kTurnCount), surface->screen +(2,7) (t7b F12).
Record law = the PORT's shp.md S16/S17 parser (bbox-diff dims, stream
rec+0x18, bbox quad rec-8) — 21 records 15x25.
"""
import struct, sys
import numpy as np
from collections import Counter
from PIL import Image

SHP = "extracted/ascend01/data/raceflag.shp"
WIT = sys.argv[1] if len(sys.argv) > 1 else \
    "work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/79_crell_after.png"

d = open(SHP, "rb").read()
n = struct.unpack_from("<I", d, 4)[0]
tsz = struct.unpack_from("<I", d, 8)[0]
starts = [0x10 + tsz]
for k in range(n - 1):
    starts.append(struct.unpack_from("<Q", d, 0x10 + 8 * k)[0])

def decode(k):
    """PORT LAW (shp.cpp parse): k0 stream rec+8 bbox rec-8; k>=1 stream
    rec+0x18 bbox rec+8. dims = bbox diff. Walk = shp.md S9."""
    rec = starts[k]
    s_off = rec + 8 if k == 0 else rec + 0x18
    b_off = s_off - 0x10
    L, T, R, B = struct.unpack_from("<iiii", d, b_off)
    W, H = R - L + 1, B - T + 1
    out = np.full((H, W), -1, np.int32)
    i = s_off
    ok = True
    for r in range(H):
        p = 0
        while True:
            if i >= len(d):
                ok = False
                break
            C = d[i]; i += 1
            if C == 0:
                break
            if C == 1:
                p += d[i]; i += 1
                continue
            cnt = C >> 1
            if C & 1:
                for _ in range(cnt):
                    if 0 <= p < W:
                        out[r, p] = d[i]
                    p += 1; i += 1
            else:
                v = d[i]; i += 1
                for _ in range(cnt):
                    if 0 <= p < W:
                        out[r, p] = v
                    p += 1
        if not ok:
            break
    return out, L, T, ok

palraw = open("extracted/ascend01/data/game.pal", "rb").read()[:768]
pal = [tuple(int((v << 2) | (v >> 4)) for v in palraw[3 * i:3 * i + 3])
       for i in range(256)]

im = Image.open(WIT).convert("RGB")
a = np.array(im, dtype=np.int32)

rec, L, T, ok = decode(19)
print(f"rec19 {rec.shape[1]}x{rec.shape[0]} L={L} T={T} walk_ok={ok}")
print("src index hist:", dict(sorted(Counter(rec[rec >= 0].tolist()).items())))

lut = np.arange(256)
lut[0:4] = [19, 18, 17, 16]
tr = lut[rec]

tgtcols = {pal[i]: i for i in (16, 17, 18, 19)}
band = a[0:45, 460:640]
mask = np.zeros(band.shape[:2], bool)
for c in tgtcols:
    mask |= np.all(band == np.array(c), axis=2)
ys, xs = np.nonzero(mask)
print(f"witness ramp px n={len(xs)} bbox x {xs.min()+460}..{xs.max()+460} y {ys.min()}..{ys.max()}")

# Fit over the RIGHT part of the header (glyph; text excluded by x>=560)
best = []
for dy in range(0, 40):
    for dx in range(560, 640 - rec.shape[1]):
        ok_px = tot = 0
        for r in range(rec.shape[0]):
            for c in range(rec.shape[1]):
                v = tr[r, c]
                if v < 0 or int(v) not in (16, 17, 18, 19):
                    continue
                X, Y = c + dx, r + dy
                if not (0 <= Y < 480 and X < 640):
                    continue
                tot += 1
                if tuple(a[Y, X]) == pal[int(v)]:
                    ok_px += 1
        if tot:
            best.append((ok_px / tot, ok_px, tot, dx, dy))
best.sort(reverse=True)
print("top fits:", [(f"{s:.3f}", ok, tot, dx, dy) for s, ok, tot, dx, dy in best[:6]])
law_dx, law_dy = 474 + 3 + L, 7 + 3 + T
print(f"law dest (surface) = {law_dx},{law_dy}  (screen +2,+7 = {law_dx+2},{law_dy+7})")
for s, ok, tot, dx, dy in best[:6]:
    if abs(dx - law_dx) <= 3 and abs(dy - law_dy) <= 3:
        print(f"LAW-DEST FIT x{dx} y{dy}: {ok}/{tot} = {s:.3f}")

# ASCII of the glyph for eyeball
print("rec19 (A=0 B=1 C=2 D=3 .=transp):")
for r in range(rec.shape[0]):
    print("".join("." if v < 0 else ("ABCD"[v] if v < 4 else str(v % 10)) for v in rec[r]))
