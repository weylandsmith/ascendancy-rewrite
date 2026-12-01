#!/usr/bin/env python3
"""tSTARCLICK: who WRITES the star-record select-mask byte [star+0x17] in the
vendor image, and what does the writing context look like (which fn)."""
data = open("work/ascend_restored.bin", "rb").read()

sites = []
for i in range(0x10000, 0x78000):
    if data[i] == 0x88:  # mov byte [rm], r8 (store reg->mem)
        modrm = data[i + 1]
        mod = modrm >> 6
        rm = modrm & 7
        if mod == 1 and rm != 4 and data[i + 2] == 0x17:
            sites.append(i)
print("writers of [reg+0x17]:", [hex(s) for s in sites])

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
md = Cs(CS_ARCH_X86, CS_MODE_32)
for s in sites:
    lo = max(0x10000, s - 40)
    print(f"--- context {hex(s)}")
    for ins in md.disasm(data[lo:s + 4], lo):
        if ins.address >= s - 2:
            print(f"  {ins.address:#07x}  {ins.mnemonic}\t{ins.op_str}")
