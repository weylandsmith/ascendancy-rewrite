#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19E-CORNERCURSOR: who calls the cursor-shape setter 0x5a1e4, and with what
ecx?  The setter's suppressor leg (0x5a1e8 `mov edi,[esi+0x24da4] / test edi,edi
/ je proceed` then `cmp ecx,-1 / jne RET`) means the caller's ecx decides
whether a nonzero suppressor silences that call site.  So the census question
"is the suppressor corner-specific or a global cursor-suspend?" is answered by
the ecx argument at every call site, not by more reading of the setter.

Notation law tNOTATION-1: decode from the SAVE's runtime code bytes (BDA H +
window-class vtable-anchor P0), never from work/ascend_restored.bin.

usage: tP19EC_callers.py [callee_hex] [back_bytes]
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
    callee = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x5A1E4
    back = int(sys.argv[2]) if len(sys.argv) > 2 else 48
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime)
    mem = zipfile.ZipFile(fs[-1]).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]
    print(f"save={os.path.basename(fs[-1])} H={H:#x} P0={p0:#x} "
          f"self-test DS+0x1ca1={mem[DS+0x1ca1+H:DS+0x1ca1+H+9]!r}")

    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True

    def annot(ins):
        out = []
        for tok in ins.op_str.replace("[", " [").split():
            t = tok.strip("[]")
            try:
                v = int(t, 16)
            except ValueError:
                out.append(tok)
                continue
            if DS <= v < DS + 0x200000:
                out.append(f"{t}(DS+{v-DS:#x})")
            else:
                out.append(tok)
        return f"{ins.mnemonic:<8} " + " ".join(out)

    rel = callee - 5
    callers = []
    for i in range(len(code) - 5):
        if code[i] == 0xE8 and struct.unpack_from("<i", code, i + 1)[0] + i + CODE_LO + 5 == callee:
            callers.append(CODE_LO + i)
    print(f"callee {callee:#x}: {len(callers)} E8 caller(s)\n")
    for c in callers:
        st = c - back
        print(f"--- caller {c:#07x} (rt {p0+c:#x}); context from {st:#07x}")
        for ins in md.disasm(code[st:c + 5], p0 + st):
            off = ins.address - p0
            mark = "  <== CALL" if off == c else ""
            print(f"  {off:#07x}  {annot(ins)}{mark}")
            if ins.address - p0 >= c:
                break


main()
