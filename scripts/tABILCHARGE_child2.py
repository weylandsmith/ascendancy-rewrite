#!/usr/bin/env python3
"""t631-ABILCHARGE probe 14: the CHILD (button) msg handler and the msg id that
makes a child forward its SENDMESSAGE (child+0x47) to its PARENT (child+0x43).

Sites: 0x2f326 and 0x2f4f9 both do  msgid=[esi+0x47], winidx=[esi+0x43]>>16,
call 0x56ad4 (queue msg to window). Need the dispatch on dx that reaches them.
Also census callers of 0x56b5c (send msg to NAMED window) for msg id 1.
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def disasm(start, end, label):
    print(f"\n===== {label}: {hex(start)}..{hex(end)} =====")
    for ins in md.disasm(data[start:end], start):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

disasm(0x2f280, 0x2f540, "child msg handler")
