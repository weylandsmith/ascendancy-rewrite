#!/usr/bin/env python3
"""probe 2b: 0x3db80 has zero direct call sites -> find it as a pointer (jump
table / vtable / handler table) and via indirect dispatch."""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
target = 0x3db80
le = struct.pack("<I", target)
hits = []
off = 0
while True:
    i = data.find(le, off)
    if i < 0:
        break
    hits.append(i)
    off = i + 1
print(f"u32 LE {hex(target)} occurrences: {[hex(h) for h in hits]}")
for h in hits:
    # is the hit inside code (obj0) or data?
    region = "obj0-code" if 0x14bb0 <= h < 0x82bb0 else ("data" if h >= 0x82bb0 else "pre-code")
    print(f"  {hex(h)} [{region}]")
# disasm around code-region hits
for h in hits:
    if 0x14bb0 <= h < 0x82bb0:
        s = h - 0x30
        print(f"\n--- context around {hex(h)} ---")
        for ins in md.disasm(data[s:h + 0x20], s):
            print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
# also: any disp32 load of the address in code (mov reg, 0x3db80)
print("\n== imm32 0x3db80 loads in code ==")
for o in range(0x14bb0, 0x82bb0 - 6):
    if le in data[o:o+6]:
        print(f"  {hex(o)}: {data[o:o+8].hex()}")
