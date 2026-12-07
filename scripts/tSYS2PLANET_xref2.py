#!/usr/bin/env python3
"""tSYS2-PLANET-ART: who owns fn 0x2c150..0x2ceb0 (the loop-B scaled planets.shp blitter)?

work/ascend_restored.bin is base-0 (image addr == file offset). Two pointer
encodings must both be scanned: RAW image offsets (what the restore tool writes
for IMAGE-class slots) and RUNTIME guest-physical values (P0 + off, P0 = 0x1bf450
per _wip_tSYSSCR8 F7). Report every aligned u32 in either encoding that points
into the function, plus the surrounding table stride so a dispatch window-class
table can be recognised.
"""
import struct

PATH = "work/ascend_restored.bin"
data = open(PATH, "rb").read()
P0 = 0x1BF450
FN_LO, FN_HI = 0x2c150, 0x2ceb0

for label, lo, hi in (("RAW", FN_LO, FN_HI),
                      ("P0-REL", P0 + FN_LO, P0 + FN_HI)):
    hits = []
    for base in range(0, len(data) - 4, 4):
        v = struct.unpack_from("<I", data, base)[0]
        if lo <= v < hi:
            hits.append((base, v))
    print(f"== {label}: {len(hits)} aligned u32 in [{hex(lo)},{hex(hi)})")
    for base, v in hits:
        zone = "code" if 0x14bb0 <= base < 0x82bb0 else ("data" if base >= 0x82bb0 else "hdr")
        print(f"   at {hex(base)} ({zone}) -> {hex(v)} (fn+{hex(v - (P0 if label=='P0-REL' else 0) - FN_LO)})")
