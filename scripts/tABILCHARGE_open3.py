#!/usr/bin/env python3
"""t631-ABILCHARGE probe 3: the shared panel loader 0x33f40 and dismiss 0x33ff8.
Question: does the loader SEND a message to the parent window after building
children (an init/ready msg 1), which would run the collapse leg at OPEN time?
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def disasm(start, end, label):
    print(f"\n===== {label}: {hex(start)}..{hex(end)} =====")
    for ins in md.disasm(data[start:end], start):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

disasm(0x33f40, 0x34148, "panel loader 0x33f40")
