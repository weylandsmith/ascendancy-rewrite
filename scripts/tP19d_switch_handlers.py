#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19d step 6b: resolve the cs:[eax*4+0x1f1524] jump table of the msg switch
that calls 0x32000 (the shapeframe producer), then disasm each handler.

Address-space note (POINTER LAW, docs/re/r1-savestate.md OQ-011): code payload
offset f lives at member B+f ; DS offset X lives at member B+0x82bb0+X. The
operand 0x1f1524 carries a cs: override, so it is a CODE-segment operand, not a
DS one — this script probes every plausible base and keeps the interpretation
whose 9 entries all land inside the code span 0x14bb0..0x82bb0.
"""
import glob
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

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
    TB = 0x1F1524
    cands = {
        "code-payload-offset (member B+X)": p0 + H + TB,
        "DS-offset (member B+0x82bb0+X)": p0 + H + 0x82BB0 + TB,
        "raw-member (B+X-0x82bb0)": p0 + H + TB - 0x82BB0,
    }
    good = None
    for name, m in cands.items():
        vals = [struct.unpack_from("<I", mem, m + 4 * i)[0] for i in range(9)]
        ok = all(CODE_LO <= v < CODE_HI for v in vals)
        print(f"{name}: member {m:#x} -> {[hex(v) for v in vals]}  "
              f"{'ALL IN CODE SPAN' if ok else ''}")
        if ok:
            good = vals
    if not good:
        print("no interpretation lands in the code span; aborting")
        return 1
    for i, h in enumerate(good):
        print(f"\n=== switch case {i} (msg id {i+1}) handler {h:#x}")
        n = 0
        for ins in md.disasm(code[h - CODE_LO: h - CODE_LO + 0x160], h):
            s = f"{ins.address:#07x}  {ins.mnemonic} {ins.op_str}"
            mark = ""
            if "+ 0xd8" in ins.op_str:
                mark += "  <== RACE MASK [obj+0xd8]"
            if "+ 0xab]" in ins.op_str:
                mark += "  <== CONTROL ARRAY [obj+0xab]"
            if "+ 0xc]" in ins.op_str:
                mark += "  <== +0xc"
            print("   " + s + mark)
            n += 1
            if ins.mnemonic == "ret" and n > 5:
                break
    return 0


if __name__ == "__main__":
    sys.exit(main())
