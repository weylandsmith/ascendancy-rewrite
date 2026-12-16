#!/usr/bin/env python3
"""t631-SHIPLISTALIGN: find who installs the TYPE-10 row-paint virtual.

0x33456 is a 3-instruction setter:
    33456 8bc0        mov eax,eax
    33458 8990fa080000 mov [eax+0x8fa], edx
    3345e c3          ret
So the caller sets eax=widget, edx=row-paint fn, then calls it. Scan the
obj0 code range for E8 rel32 calls targeting 0x33456 and disassemble the 6
instructions before each call site to read the edx immediate == the painter.
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

D = open("/home/hrethric/projects/ascendancy/work/ascend_restored.bin", "rb").read()
TARGET = 0x33456
md = Cs(CS_ARCH_X86, CS_MODE_32)

hits = []
for i in range(0x1000, len(D) - 5):
    if D[i] != 0xE8:
        continue
    rel = struct.unpack_from("<i", D, i + 1)[0]
    if i + 5 + rel == TARGET:
        hits.append(i)
print(f"E8 call sites targeting {TARGET:#x}: {[hex(h) for h in hits]}")

for h in hits:
    print(f"\n--- call site {h:#x}, preceding 10 instructions ---")
    start = h - 40
    for ins in md.disasm(D[start:h + 5], start):
        print(f"  {ins.address:05x}  {ins.bytes.hex():<10} {ins.mnemonic} {ins.op_str}")
