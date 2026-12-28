#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19d step 3: every code site that touches the race-table colour byte.

tP19d_frame_producer.py searched op_str for "0x12e1" and found ZERO refs — the
vendor addresses the race table through the DS-GLOBAL absolute form
`[ebp+0x254e18]` (DS 0x242000 + 0x12e18), as 0x29980 shows. So search the
runtime code span for 0x254e16/0x254e17/0x254e18/0x254e19 immediates and dump
the enclosing function of each hit with the shape-blit call sites annotated.
"""
import glob
import os
import re
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        raise RuntimeError("BDA shift not unique")
    return mem, hs[0]


def main():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"), key=os.path.getmtime)
    mem, H = save_mem(fs[-1])
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]
    print(f"save={os.path.basename(fs[-1])} H={H:#x} P0={p0:#x} code={len(code)}")
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    pat = re.compile(r"0x254e1[0-9a-f]|0x254e[2-9a-f][0-9a-f]|0x12e1[0-9a-f]")
    hits = []
    for ins in md.disasm(code, CODE_LO):
        s = ins.mnemonic + " " + ins.op_str
        if pat.search(s):
            hits.append((ins.address, s))
    print(f"\nrefs to race-table DS globals (0x254e1x-0x254e9x): {len(hits)}")
    for a, s in hits:
        print(f"   {a:#07x}  {s}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
