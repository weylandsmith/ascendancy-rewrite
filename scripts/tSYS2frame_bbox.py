#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-FRAME F5b: the 16battle.shp record-header bbox quad (L,T,R,B) for the
records the state-16 rail uses. The port's blit anchor law is
dst = anchor + (left, top) (rewrite/src/formats/shp.cpp:176-179, tA1 bbox-diff
dims law from FUN_00061058), so the k10 rail-frame needs its (L,T) to know
what anchor to call it with.

Header layout VERBATIM from shp.cpp:130-179: count=rd32(4), tsz=rd32(8),
te=0x10+tsz, starts[0]=te, starts[k]=rd64(0x10+8*(k-1)); for record k:
s_off = k==0 ? rec+8 : rec+0x18 ; b_off = s_off-0x10 ; quad = (L,T,R,B) signed
at b_off..b_off+16 ; dims = (R-L+1, B-T+1)."""
import struct

path = "extracted/ascend01/data/16battle.shp"
img = open(path, "rb").read()
magic = struct.unpack_from("<I", img, 0)[0]
count = struct.unpack_from("<I", img, 4)[0]
tsz = struct.unpack_from("<I", img, 8)[0]
te = 0x10 + tsz
starts = [te]
for k in range(count - 1):
    lo = struct.unpack_from("<I", img, 0x10 + 8 * k)[0]
    hi = struct.unpack_from("<I", img, 0x10 + 8 * k + 4)[0]
    raw = lo | (hi << 32)
    starts.append(raw & 0xFFFFFFFF)
print("magic 0x%08x count %d tsz %d te 0x%x" % (magic, count, tsz, te))


def uint32(v):
    return v & 0xFFFFFFFF


def s32(u):
    return u - (1 << 32) if u >= (1 << 31) else u


rows = []
for k in range(count):
    rec = starts[k]
    s_off = rec + 8 if k == 0 else rec + 0x18
    b_off = s_off - 0x10
    L, T, R, B = struct.unpack_from("<iiii", img, b_off)
    rows.append((k, L, T, R, B, R - L + 1, B - T + 1))

INTEREST = {0: "backdrop-face? (state-16 k0 = the .tmp's shp sibling)",
            7: "MyItems FR7", 8: "ABANDON FR8", 9: "OtherItems FR9",
            10: "*** THE UPPER-RAIL CHROME FRAME (fits (466,0) 0.9728) ***",
            11: "unconsumed 173x141 (fit 0.74, loses)",
            19: "unconsumed 173x141 (fit 0.49, loses)",
            16: "Pass FR16", 17: "Repeat FR17", 18: "Auto FR18"}
print("rec   L      T      R      B     dims      note")
for (k, L, T, R, B, w, h) in rows:
    if k in INTEREST or w == 173:
        print("%3d %5d %6d %6d %6d  %4dx%-4d %s" % (k, L, T, R, B, w, h, INTEREST.get(k, "")))
print("\nall 173x141 records:", [k for (k, L, T, R, B, w, h) in rows if (w, h) == (173, 141)])
