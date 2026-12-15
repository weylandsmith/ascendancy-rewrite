#!/usr/bin/env python3
"""t631-ABILCHARGE probe 23 (DECISIVE): every dispatch into a window's message
-handler vtable slot (call dword [reg+8]) and the msg id (dx) it feeds.

Established this session:
  * 0x56ca4 = SEND MESSAGE TO WINDOW BY INDEX -> window vtable+8 (dx = msg id).
  * generic handler 0x33ff8: dx==1 -> set [win+0x35]/[+0x39] = -1 and repaint:
    so MSG ID 1 IS THE GENERIC REFRESH/INVALIDATE MESSAGE.
  * ABILITYWIN handler 0x37b6c OVERRIDES msg 1 with the readiness probe.
Question: does any OPEN/SHOW path dispatch msg 1, or only the child press
(child SENDMESSAGE 1 forwarded at 0x2f32c/0x2f4f9 via the queue 0x56ad4)?
Also: what does the child handler do with msg 2 (the mode the not-ready leg
sends to child[0]) -- hide, or something else?
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def dis(a, b, label):
    print(f"\n===== {label} =====")
    for ins in md.disasm(data[a:b], a):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

print("== every `call dword [reg+8]` (vtable+8 = msg handler) with dx setup ==")
hits = []
for o in range(0x14bb0, 0x82bb0-4):
    if data[o] == 0xFF and (data[o+1] & 0xC0) == 0x40 and (data[o+1] & 7) != 4:
        d = struct.unpack("b", data[o+2:o+3])[0]
        if d == 8:
            hits.append(o)
print(len(hits), "sites")
for o in hits:
    dx = None
    for ins in md.disasm(data[max(0x14bb0, o-40):o+5], max(0x14bb0, o-40)):
        if ins.mnemonic == "mov" and ins.op_str.startswith("dx,"):
            dx = ins.op_str.split(",", 1)[1].strip()
        if ins.mnemonic == "movsx" and ins.op_str.startswith("dx,"):
            dx = ins.op_str.split(",", 1)[1].strip()
        if ins.mnemonic == "xor" and ins.op_str == "edx, edx":
            dx = "0"
    print(f"  {o:#x}: dx={dx}")

dis(0x33ef8, 0x33f40, "window ctor 0x33ef8 (called by ABILITYWIN class ctor 0x37ad0)")
dis(0x2f260, 0x2f2e0, "child(button) handler head / msg dispatch")
