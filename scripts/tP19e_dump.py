#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19e: dump a code span from the SAVE's runtime code bytes with DS-relative
annotation.  usage: tP19e_dump.py 0x31fc0 0x32340 [sav]"""
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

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


def annot(mn, ops, p0):
    out = []
    for tok in ops.replace("[", " [").split():
        t = tok.strip("[]")
        try:
            v = int(t, 16)
        except ValueError:
            out.append(tok)
            continue
        if DS <= v < DS + 0x200000:
            out.append(f"{t}(DS+{v - DS:#x})")
        elif v >= p0 and (v - p0) >= MEMBER:
            out.append(f"{t}(DS+{v - p0 - MEMBER:#x})")
        else:
            out.append(tok)
    return f"{mn:<8} " + " ".join(out)


def main():
    args = [a for a in sys.argv[1:]]
    lo = int(args[0], 16)
    hi = int(args[1], 16)
    sav = args[2] if len(args) > 2 else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    mem, H, p0 = save_mem(sav)
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    print(f"save={os.path.basename(sav)} P0={p0:#x} span {lo:#x}..{hi:#x}")
    a = lo
    while a < hi:
        got = False
        for ins in md.disasm(bytes(code[a - CODE_LO:a - CODE_LO + 16]), a):
            got = True
            print(f"  {ins.address:#07x}  {annot(ins.mnemonic, ins.op_str, p0)}")
            a = ins.address + ins.size
        if not got:
            print(f"  {a:#07x}  (undecoded)")
            a += 1


if __name__ == "__main__":
    main()
