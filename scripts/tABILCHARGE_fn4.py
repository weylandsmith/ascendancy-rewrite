#!/usr/bin/env python3
"""t631-ABILCHARGE probe 25: function 0x3aa0a (size 0x3938, contains BOTH the
countdown formatter 0x3b28f and the only two msg-1 senders 0x3b6d3/0x3b7ed).
Who calls it, and which dispatch key reaches the msg-1 blocks?
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

callers = []
for o in range(0x14bb0, 0x82bb0-5):
    if data[o] == 0xe8:
        t = o + 5 + struct.unpack("<i", data[o+1:o+5])[0]
        if t == 0x3aa0a:
            callers.append(o)
print("callers of 0x3aa0a:", [hex(c) for c in callers])
for c in callers:
    s = max(0x14bb0, c-0x50)
    print(f"\n-- context @{hex(c)} --")
    for ins in md.disasm(data[s:c+8], s):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

print("\n== fn head 0x3aa0a ==")
for ins in md.disasm(data[0x3aa0a:0x3aa90], 0x3aa0a):
    print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
