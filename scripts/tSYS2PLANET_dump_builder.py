#!/usr/bin/env python3
"""tSYS2-PLANET-ART: full linear disassembly of the system-view FIELD item
builder fn 0x1bfa4..0x1c9fe, written to a file for grep (the item stride is
0x35 so ESP-relative references like [ESP+0x10f] alias item fields)."""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
import sys

data = open("work/ascend_restored.bin", "rb").read()
LO, HI = 0x1bfa4, 0x1c9fe
md = Cs(CS_ARCH_X86, CS_MODE_32)
out = open(sys.argv[1] if len(sys.argv) > 1 else "/tmp/builder_full.txt", "w")
n = 0
for ins in md.disasm(data[LO:HI], LO):
    out.write(f"{ins.address:05x}  {ins.mnemonic} {ins.op_str}\n")
    n += 1
out.close()
print("insns", n)
