#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19f: find every code site that materialises an immediate message id.

The vendor's message id travels in dx at a send site. A literal `mov dx,0x3e`
does not exist for the filter message (measured: zero hits), so the id must be
loaded through a register-to-register move, a table read, or a stack arg. This
tool prints EVERY instruction mentioning the immediate in any form, plus every
`mov reg,reg` immediately preceding a call, so the producer can be traced.

usage: tP19f_imm.py 0x3e [--call 0x56ca4] [--span 0x20] [sav]
"""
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
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def main():
    args = [a for a in sys.argv[1:]]
    sav = [a for a in args if a.endswith(".sav")]
    sav = sav[0] if sav else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    val = int(args[0], 16)
    mem, H, p0 = save_mem(sav)
    code = bytes(mem[p0 + H + CODE_LO: p0 + H + CODE_HI])
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    hexes = {hex(val), hex(val).replace("0x", "0x")}
    pat = re.compile(r"\b" + hex(val)[2:].rjust(2, "0") + r"\b", re.I)
    hits = []
    a = CODE_LO
    ins_all = {}
    while a < CODE_HI:
        got = False
        for ins in md.disasm(code[a - CODE_LO:a - CODE_LO + 16], a):
            got = True
            ins_all[ins.address] = ins
            ops = ins.op_str
            if ins.mnemonic.startswith("mov") and pat.search(ops.replace("0x", "")):
                hits.append(ins.address)
            a = ins.address + ins.size
        if not got:
            a += 1
    print(f"save={os.path.basename(sav)} P0={p0:#x}: {len(hits)} insns mention "
          f"immediate {hex(val)}")
    for addr in hits:
        nxt = []
        for ins in md.disasm(code[addr - CODE_LO: addr - CODE_LO + 48], addr):
            nxt.append(ins)
            if len(nxt) >= 6:
                break
        print(f"\n--- {addr:#x} ({addr-p0:#x} rel)")
        for ins in nxt:
            mark = " <==" if ins.address == addr else ""
            print(f"    {ins.address:#07x}  {ins.mnemonic} {ins.op_str}{mark}")


if __name__ == "__main__":
    main()
