#!/usr/bin/env python3
"""Find writers of the listbox paint-vtable slot [obj+0x8fa] and the row-mode
dispatch context (0x33058 uses [esi+0x8fa](eax=list+0x8d1, ebx=mode, edx=row
data)). Scan work/ascend_restored.bin (linear==file, imagebase 0) for stores
to +0x8fa and for the vtable image containing a code pointer called with that
shape."""
import sys

data = open("/home/hrethric/projects/ascendancy/work/ascend_restored.bin", "rb").read()

def stores(disp):
    d = disp.to_bytes(4, "little")
    out = []
    for i in range(len(data) - 10):
        if data[i] == 0x89 and 0x80 <= data[i + 1] <= 0xBF and data[i + 2:i + 6] == d:
            modrm = data[i + 1]
            mod, reg, rm = modrm >> 6, (modrm >> 3) & 7, modrm & 7
            regs = ["eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi"]
            out.append((hex(i), f"mov [{regs[rm]}+0x{disp:x}], {regs[reg]}"))
        if data[i] == 0xC7 and 0x80 <= data[i + 1] <= 0xBF and data[i + 2:i + 6] == d:
            imm = int.from_bytes(data[i + 6:i + 10], "little")
            out.append((hex(i), f"mov [{['eax','ecx','edx','ebx','esp','ebp','esi','edi'][data[i+1]&7]}+0x{disp:x}], 0x{imm:x}"))
    return out

for disp in (0x8fa, 0x8f6, 0x8cd):
    h = stores(disp)
    print(f"== stores to +0x{disp:x}: {len(h)}")
    for a, s in h[:30]:
        print("  ", a, s)
