#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19E-SHIFTSHAPE: measure mouse.shp records k0..k11 with the SHIPPED decoder
semantics (rewrite/src/formats/shp.h: dims/extent from the SIGNED bbox quad,
W = R-L+1, H = B-T+1; k==0 stream at rec+0x08 with its quad at rec-0x08 == the
final directory slot; k>=1 stream at rec+0x18, quad at rec+0x08), and print the
k0/k1 planes so the shift-held shape can be described and the port's expected
cursor size/hotspot/written-pixel count computed for the XFIXES witness.

usage: tP19ES_k0k1.py [path/mouse.shp] [k ...]
"""
import struct
import sys

PATH = sys.argv[1] if len(sys.argv) > 1 else \
    "/home/hrethric/projects/ascendancy/extracted/ascend01/data/mouse.shp"
KS = [int(a) for a in sys.argv[2:]] or list(range(12))

img = open(PATH, "rb").read()
assert img[:4] == b"1.10", img[:4]
count = struct.unpack_from("<I", img, 4)[0]
tsz = struct.unpack_from("<I", img, 8)[0]
starts = [struct.unpack_from("<Q", img, 0x10 + 8 * i)[0] for i in range(count - 1)]
starts = [0x10 + tsz] + starts + [len(img)]


def decode(k):
    """Row walk per shp.h S9; extent from the signed bbox (the shipped law)."""
    rec = starts[k]
    s_off = rec + 8 if k == 0 else rec + 0x18
    b_off = s_off - 0x10
    L, T, R, B = struct.unpack_from("<iiii", img, b_off)
    W, H = R - L + 1, B - T + 1
    p, rows = s_off, []
    for _ in range(H):
        row, x = [None] * W, 0
        while True:
            if p >= len(img):
                return L, T, W, H, rows, False
            c = img[p]; p += 1
            if c == 0:
                break
            if c == 1:
                x += img[p]; p += 1; continue
            n = c >> 1
            if c & 1:
                for _i in range(n):
                    if x < W:
                        row[x] = img[p]
                    x += 1; p += 1
            else:
                v = img[p]; p += 1
                for _i in range(n):
                    if x < W:
                        row[x] = v
                    x += 1
        rows.append(row)
    return L, T, W, H, rows, True


recs = {}
for k in KS:
    L, T, W, H, rows, ok = decode(k)
    written = sum(1 for r in rows for v in r if v is not None)
    pal = sorted({v for r in rows for v in r if v is not None})
    recs[k] = (L, T, W, H, rows, pal, written)
    print(f"k{k:<2} bbox=({L},{T})-({L+W-1},{T+H-1}) WxH={W}x{H} "
          f"hotspot=(-L,-T)=({-L},{-T}) written={written} ok={ok} palette={pal}")

L0, T0, W0, H0, r0, p0, w0 = recs[0]
L1, T1, W1, H1, r1, p1, w1 = recs[1]
print(f"\nk0/k1 top-left equal: {(L0,T0)==(L1,T1)}  hotspot k1=(-L,-T)=({-L1},{-T1})")
n = min(H0, H1)
same = [y for y in range(n) if r0[y] == r1[y]]
diff = [y for y in range(n) if r0[y] != r1[y]]
extra = sum(1 for y in range(n, H1) for v in r1[y] if v is not None)
print(f"rows 0..{n-1}: identical {len(same)} rows {same[:20]} / differing {diff[:20]}")
print(f"k1 extra rows {H1-n} holding {extra} written px; written k0={w0} k1={w1} "
      f"delta={w1-w0}")
print(f"k0 palette subset of k1 palette: {set(p0) <= set(p1)}; "
      f"k1-only colours {sorted(set(p1)-set(p0))}")
# where do the two planes differ, in the shared bbox frame?
dl = sorted({x for y in range(n) for x in range(min(W0, W1))
             if r0[y][x] != r1[y][x]})
print(f"differing columns inside the shared W={min(W0,W1)}: {dl}")
glyph = ".o+X#%@&$*!=~^"
for k in (0, 1):
    L, T, W, H, rows, pal, w = recs[k]
    print(f"\n--- k{k} plane ({W}x{H}, hotspot ({-L},{-T})) ---")
    for y, row in enumerate(rows):
        mark = "  <- hotspot row" if y == -L else ""
        print(f"  {y:>2} " + "".join("." if v is None else
               glyph[pal.index(v) % (len(glyph) - 1) + 1] for v in row) + mark)
