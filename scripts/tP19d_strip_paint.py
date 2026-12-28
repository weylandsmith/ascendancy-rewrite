#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19d step 10: the STRIP PAINT leg — who READS control[i].+0xc (the
shapeframe word 0x32000 writes) and what does it add (+2 visible / +4 filtered)?

Search the COSMOSWnd repaint region (0x284bc is the repaint callee per
docs/re/_wip_t425.md F2's msg map; the race mask [reg+0xd8] is read at 0x282dd,
0x2838b, 0x28ac4, 0x29976) for: a stride-0xe walk, a read of [reg+0xc], and a
+2/+4 add gated on the mask bit. Prints any instruction sequence containing a
`0xe` immediate multiply or an add of 2/4 next to a mask test.
"""
import glob
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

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
    lo, hi = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x284bc, \
        int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x29260
    hits = []
    for ins in md.disasm(code[lo - CODE_LO: hi - CODE_LO], lo):
        interesting = False
        for op in ins.operands:
            if op.type == X86_OP_IMM and op.imm in (2, 4, 0xe, 14, 7):
                interesting = True
            if op.type == X86_OP_MEM and op.mem.disp in (0xc, 0xe, 0xab, 0xd8, 0xd9):
                interesting = True
        if interesting:
            hits.append((ins.address, f"{ins.mnemonic} {ins.op_str}"))
    print(f"range {lo:#x}..{hi:#x}: {len(hits)} interesting insns")
    addrs = [a for a, _ in hits]
    for a, s in hits:
        print(f"  {a:#07x}  {s}")
    # print context windows around clusters (<=8 bytes apart)
    print("\n--- clusters (insns within 12 bytes of each other) ---")
    i = 0
    while i < len(addrs):
        j = i
        while j + 1 < len(addrs) and addrs[j + 1] - addrs[j] <= 12:
            j += 1
        if j > i:
            print(f"\n  cluster {addrs[i]:#07x}..{addrs[j]:#07x}")
            for ins in md.disasm(code[addrs[i] - CODE_LO: addrs[j] - CODE_LO + 16],
                                 addrs[i]):
                print(f"    {ins.address:#07x}  {ins.mnemonic} {ins.op_str}")
            i = j + 1
        else:
            i += 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
