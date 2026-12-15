#!/usr/bin/env python3
"""t631-ABILCHARGE probe 19: the ABILITYWIN window-class record slots.

Record at 0x8893c region: [.., 0x37ad0, 0x30d08, 0x37b6c(msg), 0x37cf8(paint),
0x311b8, 0x316f0, 0x37844, ...]. Slot order = window vtable. Disassemble the
NEIGHBOURING slots, especially 0x37ad0 (immediately before the msg handler —
a likely OPEN/CREATE or REFRESH slot), and look for a readiness probe (0x43b50)
or a msg-1 send inside them.
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

base = 0x8893c
vals = [struct.unpack("<I", data[q:q+4])[0] for q in range(base-0x20, base+0x30, 4)]
print("class-record window (offset : value):")
for off, v in zip(range(base-0x20, base+0x30, 4), vals):
    print(f"  {off:#x} (rel {off-base:+#x}): {v:#x}")

def dis(a, b, label):
    print(f"\n===== {label} =====")
    for ins in md.disasm(data[a:b], a):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

for a in (0x37ad0, 0x30d08, 0x311b8, 0x316f0, 0x37844):
    dis(a, a+0x44, f"class slot {hex(a)}")
