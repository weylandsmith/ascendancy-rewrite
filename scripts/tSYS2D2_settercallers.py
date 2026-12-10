#!/usr/bin/env python3
"""Find call sites of a function by scanning E8 rel32 correctly:
   target == pos + 5 + rel32."""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("/home/hrethric/projects/ascendancy/work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def callers(target, back=48):
    out = []
    for pos in range(len(data) - 5):
        if data[pos] == 0xE8:
            rel = int.from_bytes(data[pos+1:pos+5], "little", signed=True)
            if pos + 5 + rel == target:
                out.append(pos)
    return out

for target in (0x33458, 0x33460):
    cs = callers(target)
    print(f"== callers of {hex(target)}: {[hex(c) for c in cs]}")
    for c in cs:
        print(f"  context @{hex(c)}:")
        for ins in md.disasm(data[c - 48:c + 5], c - 48):
            print(f"    {ins.address:05x} {ins.mnemonic} {ins.op_str}")
