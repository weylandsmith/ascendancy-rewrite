#!/usr/bin/env python3
"""tCOSFOV-1 (a): census of callers of the vendor camera-init fn 0x203b8 and of
readers of the packed viewport dword [win+0x574].

work/ascend_restored.bin is the base-0 restored image (file offset == address,
fixups resolved). obj0 code range = [0x14bb0, 0x82bb0) per the pointer law
(OQ-011 CLOSED).

Usage: tCOSFOV1_callers.py
"""
import os, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

IMG = os.path.join(os.path.dirname(__file__), "..", "work", "ascend_restored.bin")
data = open(IMG, "rb").read()
LO, HI = 0x14BB0, 0x82BB0
md = Cs(CS_ARCH_X86, CS_MODE_32)

TARGET = 0x203B8
callers = []
for addr in range(LO, HI):
    if data[addr] == 0xE8:  # call rel32
        rel = struct.unpack_from("<i", data, addr + 1)[0]
        tgt = addr + 5 + rel
        if tgt == TARGET:
            callers.append(addr)

print(f"callers of 0x{TARGET:x}: {len(callers)}")
for c in callers:
    # disassemble a window ending just past the call, to show the pushed args
    start = max(LO, c - 40)
    print(f"----- call site {c:#x} (context {start:#x}..{c+5:#x})")
    for ins in md.disasm(data[start:c + 5], start):
        print(f"  {ins.address:#07x}  {ins.mnemonic}\t{ins.op_str}")

# readers/writers of disp32 == 0x574 (the packed viewport dword)
print("\n=== disp32 == 0x574 sites ===")
n = 0
for addr in range(LO, HI):
    if b"\x74\x05\x00\x00" in data[addr:addr + 4]:
        for ins in md.disasm(data[addr:addr + 16], addr):
            if "0x574" in ins.op_str:
                print(f"  {ins.address:#07x}  {ins.mnemonic}\t{ins.op_str}")
                n += 1
        # skip ahead so we don't rescan the same instruction bytes
print(f"({n} sites)")
