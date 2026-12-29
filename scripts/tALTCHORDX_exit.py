#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tALTCHORD-X step 2: what happens AFTER the pump fn 0x20fd4 returns.

The pump's exit block 0x2180c calls runtime 0x23750a (= payload 0x780ba),
which does two INDIRECT calls through a function-pointer table and then jumps
to runtime 0x237a03. This script dumps that table and the callees, plus the
other writers of the loop guard [0x24860c] that Alt-X clears.

Run under /home/hrethric/tools/revenv/bin/python. EXIT 0 always.
"""
import glob
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS_RT = 0x242000

fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"), key=os.path.getmtime)
MEM = zipfile.ZipFile(fs[-1]).read("Memory")
H = [h for h in range(0, 0x2000)
     if struct.unpack_from("<H", MEM, h + 0x413)[0] == 0x280
     and struct.unpack_from("<H", MEM, h + 0x44A)[0] == 80][0]
P0 = struct.unpack_from("<I", MEM, DS_RT + 0x5AF0 + H)[0] - 0x2B3CC
CODE = MEM[P0 + H + CODE_LO: P0 + H + CODE_HI]
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True
print(f"save={os.path.basename(fs[-1])} H={H:#x} P0={P0:#x}")


def ds(off, n):
    return MEM[DS_RT + off + H: DS_RT + off + H + n]


def dis(start, n, label):
    print(f"\n--- {label}  payload {start:#x} (runtime {P0 + start:#x}) ---")
    c = 0
    for ins in md.disasm(CODE[start - CODE_LO:], P0 + start):
        print(f"  {ins.address - P0:06x}  {ins.mnemonic:8s} {ins.op_str}")
        if (c := c + 1) >= n:
            break


# The indirect-call table the exit block dispatches through. The disassembler
# printed the operand as RUNTIME 0x24b724, i.e. DS offset 0x9724.
print("\n== function-pointer table at DS+0x9710..0x9740 (runtime 0x24b710..) ==")
b = ds(0x9710, 0x40)
for i in range(0, 0x40, 4):
    v = struct.unpack_from("<I", b, i)[0]
    tag = f"-> CODE payload {v - P0:#x}" if (P0 + CODE_LO) <= v < (P0 + CODE_HI) else ""
    print(f"  DS+{0x9710 + i:#06x} = {v:#010x} {tag}")

dis(0x780ba, 10, "runtime 0x23750a: called right AFTER the pump returns")
dis(0x780d2, 8, "runtime 0x237522: tail-jump target 0x237a03 -> payload")
dis(0x7a5b3, 16, "runtime 0x237a03 target")
dis(0x55e90, 20, "the OTHER writer of loop guard [0x24860c]")
dis(0x2a820, 12, "third reader of [0x24860c]")
sys.exit(0)
