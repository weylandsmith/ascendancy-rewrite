#!/usr/bin/env python3
"""tSTARCLICK: find writers of the status-row item kind byte [obj+0x58] and
the star-record known-mask writers [star+0x16/+0x17] in the restored image."""
import sys
data = open("work/ascend_restored.bin", "rb").read()

def byte_stores(disp):
    hits = []
    for i in range(0x10000, 0x78000):
        if data[i] in (0x88, 0x8a):
            modrm = data[i + 1]
            mod = modrm >> 6
            rm = modrm & 7
            if mod == 1 and rm != 4 and data[i + 2] == disp:
                hits.append(i)
    return hits

for d in (0x58, 0x16, 0x17):
    hs = byte_stores(d)
    print(f"byte stores [reg+0x{d:02x}]:", len(hs), [hex(h) for h in hs[:30]])
