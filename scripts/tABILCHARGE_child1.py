#!/usr/bin/env python3
"""t631-ABILCHARGE probe 10: the CHILD window's msg id -> parent.

The click loop 0x26fb0 forwards the MOUSE msg to the child itself (0x27003).
So the child's own handler must translate the click into its SENDMESSAGE id
(child+0x47) sent to the PARENT. Find:
  A. every code site reading child+0x47 (the help-block `msg` slot written at
     0x3450f) and how it is used.
  B. the child class record (msg handler / paint slots) for the button child.
"""
import re, struct, collections
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

# A: sites reading [reg+0x47] (mod=01 rm any, disp8=0x47) with mov
sites = []
for o in range(0x14bb0, 0x82bb0-3):
    if data[o] == 0x8b:  # MOV r32, r/m32
        modrm = data[o+1]
        if (modrm >> 6) == 1 and (modrm & 7) != 4 and (modrm & 7) != 5:
            if struct.unpack("b", data[o+2:o+3])[0] == 0x47:
                sites.append(o)
print(f"== {len(sites)} MOV r32,[r+0x47] sites ==")
for o in sites:
    ctx = []
    for ins in md.disasm(data[max(0x14bb0,o-14):o+16], max(0x14bb0, o-14)):
        ctx.append(f"{ins.address:x}:{ins.mnemonic} {ins.op_str}")
    print(f"  @{o:#x}: " + " | ".join(ctx))
