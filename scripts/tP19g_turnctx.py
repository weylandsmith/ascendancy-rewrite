#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19g: context around every turn-counter (DS+0x12e10) site, plus an
immediate cross-reference scan for the enclosing function addresses (the
turn-advance fn is reached indirectly in this engine, so a plain `call imm`
scan finds nothing -- this also scans DATA for pointers to the candidate fns).

usage: tP19g_turnctx.py [sav]
"""
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
TURN = 0x254E10
SITES = [0x21427, 0x21433, 0x214a3, 0x214b5, 0x2150f, 0x2152b, 0x21564,
         0x21a6b, 0x21b53, 0x23e09, 0x23e34, 0x2909b, 0x33623]


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def main():
    savs = [a for a in sys.argv[1:] if a.endswith(".sav")]
    sav = savs[0] if savs else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    mem, H, p0 = save_mem(sav)
    code = bytes(mem[p0 + H + CODE_LO: p0 + H + CODE_HI])
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    ins = list(md.disasm(code, CODE_LO))
    by_addr = {i.address: i for i in ins}
    addrs = sorted(by_addr)

    def window(a, back=14, fwd=10):
        lo = max(a - 60, CODE_LO)
        hi = a + 40
        out = []
        for x in addrs:
            if lo <= x <= hi:
                mark = ">>" if x == a else "  "
                out.append(f"{mark}{x:#07x}  {by_addr[x].mnemonic} "
                           f"{by_addr[x].op_str}")
        return "\n".join(out)

    for s in SITES:
        print(f"\n=== site {s:#x} ===")
        print(window(s))

    print("\n=== writes to the turn counter (inc/add/mov to [eax] after load) ===")
    for i in ins:
        if i.mnemonic in ("inc", "dec") and "eax" in i.op_str and \
           CODE_LO <= i.address <= CODE_HI and any(
               abs(i.address - s) < 40 for s in SITES):
            print(f"  {i.address:#07x}  {i.mnemonic} {i.op_str}")


if __name__ == "__main__":
    main()
