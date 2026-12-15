#!/usr/bin/env python3
"""t631-ABILCHARGE probe 15: (a) the broadcast pump at 0x565f0 — does it deliver
msg id 1 to every window (which would make msg 1 a per-frame broadcast and the
readiness leg an OPEN/repaint-time event)?  (b) every site touching the
countdown text buffer at window+0xcd0 — is the '%d day%s' template formatted
anywhere besides the msg-1 not-ready leg at 0x37c1f?
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def dis(a, b, label):
    print(f"\n===== {label} =====")
    for ins in md.disasm(data[a:b], a):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

dis(0x565f0, 0x5669a, "0x565f0 pump")
for o in range(0x14bb0, 0x82bb0-5):
    if data[o] == 0xe8 and struct.unpack("<i", data[o+1:o+5])[0] + o + 5 == 0x565f0:
        print("caller of 0x565f0:", hex(o))

print("\n== disp32 0xcd0 sites (countdown text buffer) ==")
for o in range(0x14bb0, 0x82bb0-6):
    b1 = data[o+1]
    if (b1 & 0xC7) == 0x80 and struct.unpack("<I", data[o+2:o+6])[0] == 0xcd0:
        ctx = " | ".join(f"{i.address:x}:{i.mnemonic} {i.op_str}"
                         for i in md.disasm(data[o:o+8], o))
        print(" ", hex(o), ctx)

print("\n== disp32 0xccb sites (countdown record TYPE slot) ==")
for o in range(0x14bb0, 0x82bb0-6):
    b1 = data[o+1]
    if (b1 & 0xC7) == 0x80 and struct.unpack("<I", data[o+2:o+6])[0] == 0xccb:
        ctx = " | ".join(f"{i.address:x}:{i.mnemonic} {i.op_str}"
                         for i in md.disasm(data[o:o+8], o))
        print(" ", hex(o), ctx)
