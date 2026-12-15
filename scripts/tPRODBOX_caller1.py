#!/usr/bin/env python3
"""t631-PRODBOXPOPUP probe 2: (1) callers of the msg-50 builder 0x3db80 — what
record is eax (the clicked widget? the parent? the popup window?); (2) the
msg-1 button-composition leg 0x3d397..0x3d72e in FULL, including the
key != 3 (indicator) legs — does an indicator popup get a button array at all;
(3) the msg-50 click arm 0x3d80b.

D46 roles: 0x3d80b = TRIGGER (msg 50 from the TYPE-29 child's SENDMESSAGE);
0x3d397 key legs = PREDICATE (which buttons exist); 0x3db80 = RESOLVER/PRESENT-
ATION (content + rect).
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)


def disasm(start, end, label, stop_at_ret=False):
    print(f"\n===== {label}: {hex(start)}..{hex(end)} =====")
    for ins in md.disasm(data[start:end], start):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")


# 1. callers of 0x3db80
callers = []
for o in range(0x14bb0, 0x82bb0 - 5):
    if data[o] == 0xe8:
        rel = struct.unpack("<i", data[o + 1:o + 5])[0]
        if o + 5 + rel == 0x3db80:
            callers.append(o)
print(f"== {len(callers)} call sites of 0x3db80: {[hex(c) for c in callers]}")
for c in callers:
    disasm(max(0x14bb0, c - 0x40), c + 8, f"caller context {hex(c)}")
