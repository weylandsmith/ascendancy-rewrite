#!/usr/bin/env python3
"""tSYSSCR-3: all CALL sites of the string getter FUN_00021a20 within the
state-16 painter region 0x27000..0x29200, with the preceding 24 bytes decoded
to show how the index is computed."""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

IMG = "work/ascend_restored.bin"
data = open(IMG, "rb").read()
GETTER = 0x21a20
LO, HI = 0x27000, 0x29200
md = Cs(CS_ARCH_X86, CS_MODE_32)

i = LO
sites = []
while True:
    i = data.find(b"\xe8", i + 1, HI)
    if i < 0:
        break
    rel = int.from_bytes(data[i + 1:i + 5], "little", signed=True)
    if (i + 5 + rel) & 0xFFFFFFFF == GETTER:
        sites.append(i)
print("getter call sites in region:", [hex(s) for s in sites])
for s in sites:
    start = s - 28
    print(f"\n--- around {hex(s)} ---")
    for ins in md.disasm(data[start:s + 5], start):
        print(f"  {ins.address:05x}  {ins.mnemonic} {ins.op_str}")
