#!/usr/bin/env python3
"""t631-ABILCHARGE probe 2: full ABILITYWIN msg handler + the panel opener's
tail (does 0x33f40 send an INIT message to the parent window?) + the third
readiness-predicate caller 0x3eb3c.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def disasm(start, end, label):
    print(f"\n===== {label}: {hex(start)}..{hex(end)} =====")
    for ins in md.disasm(data[start:end], start):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

disasm(0x37b6c, 0x37cf8, "ABILITYWIN msg handler (full)")
disasm(0x3eb00, 0x3ebc0, "third 0x43b50 caller context")
