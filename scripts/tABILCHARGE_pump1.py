#!/usr/bin/env python3
"""t631-ABILCHARGE probe 11: the WM message pump.

0x56ad4 queues a message: WM+0x44aa>>16 = queue count, entry stride 10 at
WM+0x422c: +0 u16 msgid, +2 u32 param1, +6 u32 param2; count++ at +0x44ac.
0x56434 CLEARS entries by msgid. The PUMP must read WM+0x422c and dispatch to
the window handler (vtable+8). Find the pump and see what msg ids it generates
itself (esp. id 1) vs. only forwarding queued ids.
"""
import re, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

# find code referencing WM+0x422c (queue entries)
pats = [b"\x2c\x42"], 
hits = []
for o in range(0x14bb0, 0x82bb0-4):
    for m in re.finditer(re.escape(b"\x2c\x42"), data[o:o+4]):
        hits.append(o)
print("raw hits of 2c 42 in code:", len(hits))

# better: scan for modrm forms with disp32 == 0x422c
hits = []
for o in range(0x14bb0, 0x82bb0-8):
    b0, b1 = data[o], data[o+1]
    if (b1 & 0xc7) == 0x80:  # mod=10, rm!=100
        disp = struct.unpack("<I", data[o+2:o+6])[0]
        if disp == 0x422c:
            hits.append(o)
print(f"== {len(hits)} sites with disp32 0x422c ==")
for o in hits:
    ctx = []
    for ins in md.disasm(data[max(0x14bb0,o-8):o+24], max(0x14bb0, o-8)):
        ctx.append(f"{ins.address:x}:{ins.mnemonic} {ins.op_str}")
    print(f"  @{o:#x}: " + " | ".join(ctx))
