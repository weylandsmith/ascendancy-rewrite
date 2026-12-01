#!/usr/bin/env python3
"""tSTARCLICK: context around the [star+0x17] WRITE sites (who grants the
select-visibility bit besides the scenario-init grant loop)."""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
import sys
sites = [int(x, 16) for x in sys.argv[1:]]
for s in sites:
    lo = max(0x10000, s - 56)
    print(f"--- context {hex(s)}")
    for ins in md.disasm(data[lo:s + 4], lo):
        print(f"  {ins.address:#07x}  {ins.mnemonic}\t{ins.op_str}")
