#!/usr/bin/env python3
"""tSHIPYARD-6b W2: disassemble the context before each `call [ebx+0x10]` site
(the candidate paint dispatch slot — class table 0x88ac4 slot +0x10 holds
0x4e6f8, the SHIPDESIGN repaint)."""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
DATA = open("/home/hrethric/projects/ascendancy/work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
SITES = [0x2a3bd, 0x30ff9, 0x317a5, 0x317fd, 0x3abf2, 0x3d7d2, 0x477d5, 0x4e33c]
for p in SITES:
    print(f"=== context before {hex(p)} ===")
    start = p - 0x60
    for ins in md.disasm(DATA[start:p + 4], start):
        print(f"{ins.address:05x}  {ins.bytes.hex():<10} {ins.mnemonic} {ins.op_str}")
