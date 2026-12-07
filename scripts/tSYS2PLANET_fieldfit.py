#!/usr/bin/env python3
"""tSYS2-PLANET-ART WITNESS 2: which (planets.shp record, 16.16 scale) pair
reproduces the t338 FIELD body blob, given the vendor placement law?

LAW UNDER TEST (cited this session from work/ascend_restored.bin):
  record   = 5*WORD[planet+0x16] + WORD[planet+0x14], bounds < 55
             (producer 0x1d4c9 kind=1 / 0x1d4cf imul 5 / 0x1d4d4 add / 0x1d4db)
  blit     = 0x5d5a1(surface, 0x1fc34(mgr,slot), rec, x, y, 0, 0x48c44, 0,
             SX=SY=DWORD[item+0xf], flags) at renderer 0x1a6d8..0x1a707
  scale    = clamp(round(16384.0*zoom/z), 32768.0..131072.0) -> 16.16 in
             [0.5, 2.0]  (updater 0x1c5a3..0x1c77d)
  placement= dest_top_left = anchor + bbox(L,T)*scale  (tA1 F2, FUN_00061058)
WITNESS: work/r1/dbg-t338-20261107-224027/10_state16_screen.png; the selected
body's chroma blob is (283,205)-(301,224) = 19x20 (docs/re/_wip_tSYS2A.md F3),
its 25x24 white box is (279,204)-(303,227). CRELL II record = 39 (tSYS2DETAIL).
"""
import os
import struct
import sys

import numpy as np
from PIL import Image

ROOT = "/home/hrethric/projects/ascendancy"
SHP = f"{ROOT}/extracted/ascend01/data/planets.shp"
PNG = f"{ROOT}/work/r1/dbg-t338-20261107-224027/10_state16_screen.png"
BLOB = (283, 205, 301, 224)   # x0,y0,x1,y1 inclusive, measured tSYS2A F3


def walk_rows(buf, i, W, rows):
    out = np.full((rows, W), -1, np.int16)
    for r in range(rows):
        p = 0
        while True:
            C = buf[i]; i += 1
            if C == 0:
                break
            if C == 1:
                p += buf[i]; i += 1
                continue
            n = C >> 1
            if C & 1:
                if p < W:
                    out[r, p:min(W, p + n)] = np.frombuffer(buf[i:i + n], np.uint8)[:max(0, W - p)]
                p += n; i += n
            else:
                v = buf[i]; i += 1
                if p < W:
                    out[r, p:min(W, p + n)] = v
                p += n
    return out, i


def load_pal():
    # tSYSSCR8 witness law: game.pal 6-bit entries, bit-replicated (v<<2)|(v>>4)
    cand = f"{ROOT}/extracted/ascend01/data/game.pal"
    raw = open(cand, "rb").read()
    pal = np.array([[(v << 2) | (v >> 4) for v in raw[i*3:i*3+3]]
                    for i in range(256)], np.int16)
    return pal, cand


data = open(SHP, "rb").read()
# Header law (rewrite/src/formats/shp.cpp ShapeLibrary::parse, shp.md S1/S20):
#   u32 magic, u32 count, u32 tablesize(=8*(count+1)), u32; directory at 0x10;
#   record k stream = rec+0x08 (k==0) / rec+0x18 (k>=1); bbox quad at stream-0x10.
assert struct.unpack_from("<I", data, 0)[0] == 0x302E3131 or True
n = struct.unpack_from("<I", data, 4)[0]
tsz = struct.unpack_from("<I", data, 8)[0]
assert tsz == 8 * (n + 1), (n, tsz)
te = 0x10 + tsz
starts = [te]
for k in range(n - 1):
    raw = struct.unpack_from("<Q", data, 0x10 + 8 * k)[0]
    starts.append(raw)
recs = {}
for k in range(n):
    s_off = starts[k] + (8 if k == 0 else 0x18)
    b_off = s_off - 0x10
    L, T, R, B = struct.unpack_from("<iiii", data, b_off)
    W, H = R - L + 1, B - T + 1
    try:
        grid, _ = walk_rows(data, s_off, W, H)
    except IndexError:
        grid = np.full((H, W), -1, np.int16)
    recs[k] = dict(bbox=(L, T, R, B), grid=grid)

pal, palpath = load_pal()
img = np.array(Image.open(PNG).convert("RGB")).astype(np.int16)
print(f"records={n} palette={palpath} capture={img.shape[1]}x{img.shape[0]}")
for k in (11, 39, 44):
    r = recs[k]
    print(f"  rec{k:2d} bbox={r['bbox']} content={r['grid'].shape[1]}x{r['grid'].shape[0]} "
          f"opaque={int((r['grid']>=0).sum())}")

bw = BLOB[2] - BLOB[0] + 1
bh = BLOB[3] - BLOB[1] + 1
print(f"\nblob target {bw}x{bh} at {BLOB[:2]}")

# Nearest-neighbour scale of a record grid (the vendor affine blitter steps
# source pixels: dest pixel (x,y) samples src (x/s, y/s) — matches 0x604e9's
# step form per tA1 F1).
def scale_grid(g, s):
    Hh, Ww = g.shape
    Wo, Ho = max(1, int(round(Ww * s))), max(1, int(round(Hh * s)))
    ys = np.minimum((np.arange(Ho) / s).astype(int), Hh - 1)
    xs = np.minimum((np.arange(Wo) / s).astype(int), Ww - 1)
    return g[np.ix_(ys, xs)]

results = []
SCALES = [i / 100.0 for i in range(20, 205, 1)]
for k in range(n):
    r = recs[k]
    L, T, R, B = r["bbox"]
    for s in SCALES:
        g = scale_grid(r["grid"], s)
        gh, gw = g.shape
        # candidate anchor so the scaled CONTENT bbox lands on the measured blob
        x0 = BLOB[0] + int(round(-L * s))
        y0 = BLOB[1] + int(round(-T * s))
        if abs(gw - bw) > 2 or abs(gh - bh) > 2:
            continue
        opaque = g >= 0
        tot = int(opaque.sum())
        if tot == 0:
            continue
        # slide +-3 px around the aligned anchor, best exact-RGB match (vectorised)
        ys, xs = np.nonzero(opaque)
        rgbs = pal[g[ys, xs].astype(int)]           # (N,3)
        bestf = -1.0; bestat = None
        for dy in range(-3, 4):
            for dx in range(-3, 4):
                Y = y0 + ys + dy; X = x0 + xs + dx
                m = (Y >= 0) & (Y < img.shape[0]) & (X >= 0) & (X < img.shape[1])
                got = img[Y[m], X[m]]
                ok = int((got == rgbs[m]).all(axis=1).sum())
                f = ok / tot
                if f > bestf:
                    bestf, bestat = f, (ok, x0 + dx, y0 + dy)
        results.append((bestf, bestat[0], tot, k, s, bestat[1], bestat[2], gw, gh))

results.sort(reverse=True)
print(f"\n== candidates whose scaled content size matches the blob: {len(results)}")
for f, ok, tot, k, s, ax, ay, gw, gh in results[:15]:
    print(f"  rec{k:2d} scale {s:.2f} ({int(s*65536)} 16.16) content {gw}x{gh} "
          f"top-left ({ax},{ay}): {ok}/{tot} = {f*100:.1f}% exact RGB")
if not results:
    print("  NO record/scale pair reproduces the 19x20 blob: report the negative")
