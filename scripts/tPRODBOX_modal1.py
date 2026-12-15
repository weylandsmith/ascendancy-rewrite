#!/usr/bin/env python3
"""probe 9: firm up defect (b) — (A) who writes window+0x3d (the third modality
flag the 0x3d7e0/0x3d7b5 consume-gates require), (B) do msg ids 4..7 carry mouse
coordinates (i.e. are they the mouse msgs), via class A's msg-4 arm 0x3af0c and
the WM dispatcher that hands msgs to window handlers.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)


def d(s, e, label):
    print(f"\n===== {label}: {hex(s)}..{hex(e)} =====")
    for ins in md.disasm(data[s:e], s):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")


print("=== (A) writers of dword [reg+0x3d] in the PLSQUARE handler range ===")
for ins in md.disasm(data[0x3d2fc:0x3dc00], 0x3d2fc):
    if ins.mnemonic == "mov" and "+ 0x3d]" in ins.op_str and ins.op_str.startswith("dword ptr ["):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
print("=== (A2) writers of [reg+0x35]/[reg+0x39] in the same range ===")
for ins in md.disasm(data[0x3d2fc:0x3dc00], 0x3d2fc):
    if ins.mnemonic == "mov" and ("+ 0x35], " in ins.op_str or "+ 0x39], " in ins.op_str):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")

d(0x3af0c, 0x3af70, "(B) class A msg-4 arm (mouse?)")
