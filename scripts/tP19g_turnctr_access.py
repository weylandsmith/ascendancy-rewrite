#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19g: classify every reference to the day counter DS+0x12e10 in the save's
runtime code span as READ or WRITE using capstone operand access bits.

Coordinate law (tNOTATION-1, verified against scripts/tP19e_dump.py):
  code bytes live at mem[p0 + H + CODE_LO : p0 + H + CODE_HI] with
  CODE_LO 0x14BB0, CODE_HI 0x82BB0, DS 0x242000, and disassembly addresses ARE
  the code offsets used everywhere else in docs/re (i.e. ins.address == the
  0x21427-style address the notes cite).  p0 = [DS+0x5af0] - 0x2b3cc.

usage: tP19g_turnctr_access.py [sav]
"""
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_MEM

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
DISP = DS + 0x12E10          # the day counter (t249b: "day == turn")
AC_WRITE = 2


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def main():
    sav = sys.argv[1] if len(sys.argv) > 1 else (
        f"{ROOT}/work/r1/playcap/save/51.sav")
    mem, H, p0 = save_mem(sav)
    code = bytes(mem[p0 + H + CODE_LO:p0 + H + CODE_HI])
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    writes, reads = [], []
    i = 0
    while i < len(code) - 15:
        decoded = False
        for ins in md.disasm(code[i:i + 15], CODE_LO + i):
            decoded = True
            for op in ins.operands:
                if (op.type == X86_OP_MEM and op.mem.disp == DISP
                        and op.mem.base == 0 and op.mem.index == 0):
                    rec = (f"{ins.address:#x}", ins.mnemonic, ins.op_str)
                    (writes if op.access & AC_WRITE else reads).append(rec)
            i = ins.address + ins.size - CODE_LO
            break
        if not decoded:
            i += 1
    print(f"save={sav.rsplit('/', 1)[-1]} P0={p0:#x} DISP={DISP:#x} "
          f"(DS+0x12e10)")
    print(f"total refs {len(writes) + len(reads)}  writes {len(writes)}  "
          f"reads {len(reads)}")
    for a, m, o in writes:
        print(f"  WRITE {a}  {m} {o}")
    print("reads by function-ish cluster:")
    seen = {}
    for a, m, o in reads:
        seen.setdefault(a[:5], 0)
        seen[a[:5]] += 1
    print("  " + " ".join(f"{k}*{v}" if v > 1 else k for k, v in seen.items()))


if __name__ == "__main__":
    main()
