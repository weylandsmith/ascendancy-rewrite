#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19f: find every u32 in the SAVE IMAGE that names a given code address.

Used to locate the dispatch table whose entry points at a message handler: the
vendor's window message switches are jump tables of absolute code addresses, so
a handler's address appears as a u32 in a table, never as an operand.

Prints each hit's member offset, DS address, P0-relative offset, and (if the hit
sits in a run of >= 3 u32s that all decode inside the code span) the surrounding
table entries with their indices -- table index == message-id offset when the
switch is `jmp cs:[eax*4+table]`.

usage: tP19f_xref.py 0x27824 [0x31d58 ...] [sav]
"""
import os
import struct
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
MEMBER = 0x82BB0


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def main():
    args = sys.argv[1:]
    sav = [a for a in args if not a.lower().startswith("0x")]
    targets = [int(a, 16) for a in args if a.lower().startswith("0x")]
    sav = sav[0] if sav else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    mem, H, p0 = save_mem(sav)
    print(f"save={os.path.basename(sav)} P0={p0:#x} memlen={len(mem):#x}")
    for t in targets:
        pat = struct.pack("<I", t)
        hits = []
        start = 0
        while True:
            i = mem.find(pat, start)
            if i < 0:
                break
            hits.append(i)
            start = i + 1
        print(f"\n=== u32 {t:#x}: {len(hits)} hits in the Memory member ===")
        for i in hits:
            dsaddr = i - H + MEMBER
            inside = CODE_LO <= i - H < CODE_HI
            kind = "IN-CODE (operand/jump)" if inside else "DATA"
            print(f"  member {i:#x}  DS+{i - H:#x}  DSaddr={dsaddr:#x}  {kind}")
            if inside:
                continue
            # walk out to find the table extent: contiguous u32s that are
            # plausible code addresses
            lo = i
            while lo - 4 >= 0 and CODE_LO <= struct.unpack_from("<I", mem, lo - 4)[0] - H < CODE_HI:
                lo -= 4
            hi = i
            while CODE_LO <= struct.unpack_from("<I", mem, hi + 4)[0] - H < CODE_HI:
                hi += 4
            n = (hi - lo) // 4 + 1
            vals = [struct.unpack_from("<I", mem, lo + 4 * k)[0] for k in range(n)]
            print(f"    run of {n} code-u32s at member {lo:#x} (DS+{lo - H:#x}); "
                  f"target at index {targets and (i - lo) // 4}")
            if n <= 40:
                for k, v in enumerate(vals):
                    mark = "  <== target" if lo + 4 * k == i else ""
                    print(f"      [{k:2d}] {v:#x}{mark}")


if __name__ == "__main__":
    main()
