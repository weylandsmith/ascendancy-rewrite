#!/usr/bin/env python3
"""tABIL-USE-2 step 13: what does a CLICKED CHILD do with mode edx=2?

0x26fbc (parent click loop): on a hit child, 0x26fe5..0x27003 reads the
CHILD's index [child+0x41] and calls WM 0x56ca4(index, mode=edx) — edx comes
from the mouse event ([esp+0x3a]>>16; left click == 2 since the charging-leg
handler's msg 1 is reached by user press). WM 0x56ca4 -> child vtable+8.
So: find every `call dword ptr [reg+8]` whose edx can be 2, and find the
generic child/button handler that FORWARDS its SENDMESSAGE to the parent
(0x56434 = WM send-to-window-index). That closes which msg the Use press
sends the ABILITYWIN handler.
"""
import re, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

# 1) callers of 0x56434 (send msg to window index): show arg setup
target = 0x56434
pat = re.compile(b"\xe8" + struct.pack("<i", target - 0), re.ASCII)
print("== call sites of 0x56434 (send msg to window index) ==")
hits = []
for m in re.finditer(b"\xe8", data):
    o = m.start()
    if o + 5 <= len(data):
        rel = struct.unpack("<i", data[o+1:o+5])[0]
        if o + 5 + rel == target:
            hits.append(o)
print(len(hits), "call sites:", [hex(h) for h in hits])
for h in hits:
    if 0x14bb0 <= h < 0x82bb0:
        print(f"\n-- call@{hex(h)} context --")
        for ins in md.disasm(data[max(0,h-30):h+6], max(0,h-30)):
            mark = "  <== " if ins.address <= h < ins.address+ins.size else "     "
            print(f"{mark}{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
