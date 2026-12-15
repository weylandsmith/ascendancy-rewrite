#!/usr/bin/env python3
"""t631-ABILCHARGE probe 7: the window-class record + who dispatches msg id 1.

0x8893c holds the class record [.., 0x37ad0, 0x30d08, 0x37b6c(msg handler),
0x37cf8(paint), 0x311b8, 0x316f0, ...]. Find who reads such a record and calls
the handler slot with dx = msg id. Then answer: is msg 1 a WM-generated
refresh/paint message (sent by the window manager on open/repaint) or only the
help-block button's SENDMESSAGE value?
"""
import re, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def disasm(start, end, label):
    print(f"\n===== {label}: {hex(start)}..{hex(end)} =====")
    for ins in md.disasm(data[start:end], start):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

disasm(0x56ad4, 0x56b60, "WM fn 0x56ad4 (edx=msg-ish, called with 6)")
disasm(0x56ca4, 0x56d1c, "WM fn 0x56ca4 (window state call, mode=edx)")
disasm(0x56d1c, 0x56da0, "WM fn 0x56d1c (window lookup by name, called pre-open)")

# vtable call sites: ff /2 with disp8 == 8 or 0xc  (call [reg+8] / [reg+0xc])
print("\n== indirect call [reg+disp8] with disp in {8,0xc} ==")
hits8, hitsc = [], []
for o in range(0x14bb0, 0x82bb0-4):
    if data[o] == 0xff and (data[o+1] & 0xc0) in (0x40, 0x80):
        modrm = data[o+1]
        mod = modrm >> 6; rm = modrm & 7
        if mod == 1:
            d = struct.unpack("b", data[o+2:o+3])[0]
            if d == 8: hits8.append(o)
            elif d == 0xc: hitsc.append(o)
print("call [r+8]:", len(hits8), [hex(h) for h in hits8][:40])
print("call [r+0xc]:", len(hitsc), [hex(h) for h in hitsc][:40])
