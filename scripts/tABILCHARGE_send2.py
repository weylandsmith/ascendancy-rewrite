#!/usr/bin/env python3
"""t631-ABILCHARGE probe 9: the two senders of msg id 1 (0x3b6d3, 0x3b7ed) and
the full child-click loop at 0x26fb0..0x27020 (what msg id does a pressed child
send to its PARENT?).
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def disasm(start, end, label):
    print(f"\n===== {label}: {hex(start)}..{hex(end)} =====")
    for ins in md.disasm(data[start:end], start):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

disasm(0x3b660, 0x3b720, "sender of msg 1 #1 (0x3b6d3)")
disasm(0x3b7a0, 0x3b810, "sender of msg 1 #2 (0x3b7ed)")
disasm(0x26fa0, 0x27020, "child click loop")
