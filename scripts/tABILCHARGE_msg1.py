#!/usr/bin/env python3
"""t631-ABILCHARGE probe 4: what IS msg id 1 in the ABILITYWIN handler at
0x37b90? Either (a) the child button's SENDMESSAGE value (child+0x47), or
(b) a window-manager PAINT/OPEN message. Decisive question: does the WM ever
deliver msg 1 to a window on its own (open/paint), or only via a child press?

Probes:
 A. disasm WM send fn 0x56434 (send msg to window index)
 B. all call sites of 0x56434 with the edx (msg) setup visible
 C. the child click loop 0x26fbc..0x27010 (what msg does a pressed child send)
 D. who calls the window handler at all: find the dispatcher that passes dx=msg
"""
import re, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def disasm(start, end, label):
    print(f"\n===== {label}: {hex(start)}..{hex(end)} =====")
    for ins in md.disasm(data[start:end], start):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

disasm(0x56434, 0x564c0, "A: WM send-msg-to-window-index 0x56434")
disasm(0x26f80, 0x27020, "C: parent child-click loop")

print("\n===== B: call sites of 0x56434 with 24B context =====")
hits = []
for m in re.finditer(b"\xe8", data):
    o = m.start()
    if o + 5 > len(data): continue
    rel = struct.unpack("<i", data[o+1:o+5])[0]
    if o + 5 + rel == 0x56434 and 0x14bb0 <= o < 0x82bb0:
        hits.append(o)
print(len(hits), [hex(h) for h in hits])
for h in hits[:40]:
    ctx = []
    for ins in md.disasm(data[max(0,h-24):h+6], max(0, h-24)):
        ctx.append(f"{ins.address:x}:{ins.mnemonic} {ins.op_str}")
    print(f"  @{h:#x}: " + " | ".join(ctx))
