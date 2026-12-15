#!/usr/bin/env python3
"""t631-ABILCHARGE probe 17 (decisive): who WRITES the countdown text buffer
window+0xcd0 and the countdown record TYPE window+0xccb?

Corrected modrm mask (previous scan required rm==0; [ebp+0xcd0] is mod=10 rm=5).
If the ONLY writer of the formatted countdown string is the msg-1 not-ready leg
(0x37bc5..0x37c48), then the user's charging screenshot (which shows a FORMATTED
"It will take 23 days ..." line AND one OK bar) is necessarily a POST-msg-1
state, i.e. the collapse and the formatting are the same leg.
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def sites_for(disp, lo=0x14bb0, hi=0x82bb0):
    out = []
    for o in range(lo, hi-6):
        b1 = data[o+1]
        if (b1 & 0xC0) == 0x80 and (b1 & 7) != 4:      # mod=10, non-SIB
            if struct.unpack("<I", data[o+2:o+6])[0] == disp:
                out.append(o)
        elif (b1 & 0xC7) == 0x84:                       # mod=10 SIB
            if struct.unpack("<I", data[o+3:o+7])[0] == disp:
                out.append(o)
    return out

for disp in (0xcd0, 0xccb, 0xcca, 0xcc9):
    s = sites_for(disp)
    print(f"\n== disp32 {hex(disp)}: {len(s)} sites ==")
    for o in s:
        ctx = " | ".join(f"{i.address:x}:{i.mnemonic} {i.op_str}"
                         for i in md.disasm(data[o:o+10], o))
        print("  ", ctx)
