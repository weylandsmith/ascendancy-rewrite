#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19d step 9: who WRITES the race-visible mask [win+0xd8], and is it bounded
by the race count?

Measured facts this iteration:
  * 0x32000 writes control[i].shapeframe = 20 + 5*race_row(i)[+2] for
    i < word[state+0xd88] (the race-count word) — slots >= count keep whatever
    the windows.txt template gave them (20+5i, a COLOURED family).
  * tP18 F4 measured live slots 5/6/7 rendering the +4 GREY member (idx0 black
    + idx6 grey, chromatic-free) while slots 1-4 render coloured families.
  * t425 read the window INIT at 0x2718c..0x271b4 as byte[esi+0xd8] = 0xff.
Those three cannot all be true unless something masks d8 to the live race
count (for this save count=4 -> 0x0f). This script enumerates EVERY write to a
+0xd8 byte operand in the code span, plus every read, and prints the enclosing
function start, so the masking site can be named (or the honest negative
recorded).
"""
import glob
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_MEM, X86_OP_IMM

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000


def main():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"), key=os.path.getmtime)
    mem = zipfile.ZipFile(fs[-1]).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    ins_list = list(md.disasm(code, CODE_LO))
    # index: address -> position, for backward function-start scan
    addrs = [i.address for i in ins_list]
    idx_of = {a: i for i, a in enumerate(addrs)}

    def fn_start(pos, back=400):
        k = pos
        while k > 0 and k > pos - back:
            ins = ins_list[k]
            if ins.mnemonic == "push" and ins.op_str in ("ebx", "esi", "edi") :
                # a function prologue typically pushes several regs; step back
                # while consecutive pushes
                j = k
                while j > 0 and ins_list[j - 1].mnemonic.startswith("push"):
                    j -= 1
                return ins_list[j].address
            k -= 1
        return addrs[max(0, pos - back)]

    writes, reads = [], []
    for pos, ins in enumerate(ins_list):
        has_d8 = False
        for op in ins.operands:
            if op.type == X86_OP_MEM and op.mem.disp == 0xd8:
                has_d8 = True
        if not has_d8:
            continue
        is_write = ins.mnemonic.startswith(("mov", "or", "and", "not", "xor")) \
            and ins.operands and ins.operands[0].type == X86_OP_MEM
        rec = (ins.address, f"{ins.address:#07x}  {ins.mnemonic} {ins.op_str}",
               fn_start(pos))
        (writes if is_write else reads).append(rec)
    print(f"writes to [reg+0xd8]: {len(writes)}")
    for a, s, f in writes:
        print(f"  W fn@{f:#07x}  {s}")
    print(f"\nreads/other [reg+0xd8]: {len(reads)}")
    for a, s, f in reads:
        print(f"  R fn@{f:#07x}  {s}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
