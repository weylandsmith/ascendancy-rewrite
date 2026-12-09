#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-LANES-4 P1: decode lanes.shp rec0 under the PORT'S OWN header law and
read the LIVE lane+0x23 selector from the t338 save.

Why: F18 measured rec0 as "walk completes at 5013 of 10276 = the known k0
partial-walk class" and F19 therefore tested ONLY recs 1..3. But the producer's
record selector is lane+0x23 & 3 (F20 sec 4), so rec0 is a LIVE record.
rewrite/src/formats/shp.cpp:161-183 (the shipped decoder, tA1 bbox-diff law)
says for k==0 the RLE stream starts at rec+0x08 and the bbox quad is at
stream-0x10 == rec-0x08, i.e. the FINAL DIRECTORY SLOT doubles as rec0's
metadata (tsz = 8*(count+1) leaves that slot spare). My first attempt tried
bbox at rec+0x8/0x10/0x18 and stream at rec+0 — the wrong convention — and got
a partial walk; this script applies the shipped law.
"""
import os
import struct
import sys
from collections import Counter

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

PATH = "extracted/ascend01/data/lanes.shp"
RUN = "work/r1/dbg-t338-20261107-224027"


def walk(d, p, e, H, W):
    rows, ok = [], True
    for _ in range(H):
        row = []
        while True:
            if p >= e:
                return rows, p, False
            c = d[p]
            p += 1
            if c == 0:
                break
            if c == 1:
                ln = d[p]; p += 1
                row.extend([-1] * ln)
                continue
            if c & 1:
                ln = c >> 1
                row.extend(d[p:p + ln]); p += ln
                continue
            row.extend([d[p]] * (c >> 1))
            p += 1
        rows.append(row)
    return rows, p, ok


def main():
    d = open(PATH, "rb").read()
    n, tsz = struct.unpack_from("<II", d, 4)
    starts = [0x10 + tsz]
    for k in range(1, n):
        starts.append(struct.unpack_from("<Q", d, 0x10 + 8 * (k - 1))[0])
    starts.append(len(d))
    print(f"lanes.shp: count {n} tsz {tsz} dir slots {tsz//8} (count+1 = {n+1})")
    print(f"  final dir slot {0x10+8*n:#x}..{0x10+8*n+8:#x} = "
          f"{d[0x10+8*n:0x10+8*n+8].hex()}  (rec0 bbox quad per shp.cpp:170)")
    recs = {}
    for k in range(n):
        s, e = starts[k], starts[k + 1]
        s_off = s + 8 if k == 0 else s + 0x18
        b_off = s_off - 0x10
        L, T, R, Bm = struct.unpack_from("<iiii", d, b_off)
        W, H = R - L + 1, Bm - T + 1
        rows, p, ok = walk(d, s_off, e, H, W)
        lens = sorted({len(r) for r in rows})
        span = e - s
        arr = np.full((len(rows), max(len(r) for r in rows) if rows else 0),
                      -1, np.int16)
        for y, r in enumerate(rows):
            arr[y, :len(r)] = r
        recs[k] = (L, T, R, Bm, W, H, arr, ok, p - s, span)
        print(f"\n=== rec{k}: bbox@{b_off:#x} L{T} R{R} B{Bm} -> content {W}x{H}; "
              f"walk used {p-s}/{span} {'EXACT-SPAN' if ok and p-s==span else 'PARTIAL'}"
              f" rowlens {lens[:5]}")
        idx = sorted(set(arr[arr >= 0].tolist()))
        cnt = Counter(arr[arr >= 0].tolist())
        print(f"    {len(idx)} distinct indices, {int((arr>=0).sum())} opaque px")
        print(f"    indices: {idx}")
        print(f"    top: {cnt.most_common(12)}")
        # ASCII silhouette (downsample to <=58 cols)
        step = max(1, W // 58)
        chars = "".join("#" if arr[y, x] >= 0 else "."
                        for y in range(0, min(H, 60), step)
                        for x in range(0, W, step))
        lines = [chars[i:i + len(range(0, W, step))]
                 for i in range(0, len(chars), len(range(0, W, step)))]
        print("    silhouette:")
        for ln in lines[:30]:
            print("      " + ln)
    return recs


if __name__ == "__main__":
    main()
