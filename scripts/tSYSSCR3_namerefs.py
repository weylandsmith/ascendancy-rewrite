#!/usr/bin/env python3
"""tSYSSCR-3 S2b: find readers of the class-name buffer 0x48368 (13*20B,
preloaded 0x2266c from static.txt getters 178..190). Scan code for disp32
0x48368 and for imul 0x14 near 0x483.. references."""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
LO, HI = 0x14BB0, 0x82BB0

for target in (0x48368, 0x4837C, 0x4846C):
    disp = target.to_bytes(4, "little")
    hits = []
    i = LO
    while True:
        i = data.find(disp, i + 1, HI)
        if i < 0:
            break
        hits.append(i)
    print(f"disp32 {hex(target)}: {[hex(h) for h in hits]}")
    for h in hits:
        for ins in md.disasm(data[h - 8:h + 6], h - 8):
            if hex(target) in ins.op_str:
                print(f"   {ins.address:05x}: {ins.mnemonic} {ins.op_str}")
                break
