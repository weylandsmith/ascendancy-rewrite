#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-BG2 F3: dump the vendor's NEBULA PLACEMENT TABLE from live saves.

Static law (work/r331_disasm.txt, system-view item producer FUN_0001d39c):
    1d716 mov dx, WORD ds:0x43502          ; record count
    1d740 mov edx, 0x4348d                 ; table base
    1d737 imul eax, eax, 0xd               ; stride 13
    1d745 mov BYTE [esi], 4                ; item KIND 4 = nebula
    1d74a mov ebx, 3                       ; class 3 = batfx.txt line 3
                                           ;   = data\\nebulae.shp
    1d754 movsx ecx, BYTE [edx]            ; record byte 0 = shape index
Record layout: BYTE shape-index + 3 floats (x, y, z) world units.

Pointer law (OQ-011 CLOSED): ds-relative D -> member offset 0x242000 + D + H;
H from the 639/479/640/480 + 'DATA' signature.

Usage: tSYS2BG2_nebtable.py [dir-or-sav ...]   (default: the live playcap bank)
"""
import glob
import math
import os
import struct
import sys
import zipfile
from collections import Counter

D_BASE = 0x242000
SIG_DIMS = (639, 479, 640, 480)
TABLE_DS = 0x4348d
COUNT_DS = 0x43502
STRIDE = 13


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, D_BASE + 0x48518 + h) == SIG_DIMS
                and mem[D_BASE + 0x48528 + h:D_BASE + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def read_table(path):
    try:
        mem = zipfile.ZipFile(path).read("Memory")
    except Exception:
        return None
    H = find_H(mem)
    if H is None:
        return None
    b = D_BASE + H
    n = struct.unpack_from("<H", mem, b + COUNT_DS)[0]
    if n == 0 or n > 64:
        return (H, n, [])
    recs = []
    for i in range(n):
        r = mem[b + TABLE_DS + i * STRIDE: b + TABLE_DS + i * STRIDE + STRIDE]
        if len(r) < STRIDE:
            break
        x, y, z = struct.unpack("<3f", r[1:13])
        recs.append((r[0], x, y, z))
    return H, n, recs


def main(paths):
    savs = []
    for p in paths:
        if os.path.isdir(p):
            savs += sorted(glob.glob(os.path.join(p, "*.sav")))
            savs += sorted(glob.glob(os.path.join(p, "save", "*.sav")))
        else:
            savs.append(p)
    if not savs:
        print("harness-error: no saves")
        return 2
    sigs = Counter()
    shown = 0
    ok = 0
    for p in savs:
        r = read_table(p)
        if r is None:
            print(f"  SKIP {os.path.basename(p)} (no H signature)")
            continue
        ok += 1
        H, n, recs = r
        key = (n, tuple((s, round(x, 3), round(y, 3), round(z, 3))
                        for s, x, y, z in recs))
        sigs[key] += 1
        if shown < 2:
            shown += 1
            print(f"\n{p}  H=0x{H:x}  count(WORD ds:0x{COUNT_DS:x}) = {n}")
            print("  rec shape        x         y         z      r(x,z)")
            for i, (s, x, y, z) in enumerate(recs):
                print(f"  {i:>3} {s:>5} {x:10.3f} {y:9.3f} {z:10.3f} "
                      f"{math.hypot(x, z):9.3f}")
    print(f"\nsaves decoded: {ok}/{len(savs)}")
    print(f"DISTINCT nebula tables across those saves: {len(sigs)}")
    for (n, _), c in sigs.most_common():
        print(f"  count={n} in {c} save(s)")
    if len(sigs) == 1:
        print("=> STATIC scenario data, NOT per-game mapgen output.")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:] or
                  ["/home/hrethric/projects/ascendancy/work/r1/playcap/save"]))
