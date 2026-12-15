#!/usr/bin/env python3
"""probe 5: (A) the msg-1 BUTTON-COMPOSITION leg in full — which KEY gets which
buttons (defect (a): does the INDICATOR popup get a single OK?);
(C) who writes window+0xa7 (the class-descriptor slot) and from what table —
needed to name WHICH WINDOW class the builder 0x3db7c paints (PLSQUARE vs
PLANETALLOC vs the TYPE-29 panels), which decides defect (c).
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)


def d(s, e, label):
    print(f"\n===== {label}: {hex(s)}..{hex(e)} =====")
    for ins in md.disasm(data[s:e], s):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")


d(0x3d397, 0x3d520, "A1 msg-1 composition head + key gate")
d(0x3d520, 0x3d730, "A2 legs + consumer (n==1 -> getter(30) OK)")

# C: writers of [reg+0xa7] (class descriptor store) in the WM region
print("\n===== C: writes to [reg+0xa7] in 0x54000..0x57800 =====")
for ins in md.disasm(data[0x54000:0x57800], 0x54000):
    if ins.mnemonic == "mov" and "+ 0xa7]" in ins.op_str and ins.op_str.startswith("dword ptr ["):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
