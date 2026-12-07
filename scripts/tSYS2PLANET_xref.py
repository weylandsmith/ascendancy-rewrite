#!/usr/bin/env python3
"""tSYS2-PLANET-ART: who calls fn 0x2c150..0x2ceb0?

Static xref census over work/ascend_restored.bin (base-0 image: image addr ==
file offset) for the function holding the loop-B scaled planets.shp blit at
0x2cdcc. Finds (a) direct E8 rel32 calls into the fn entry candidates,
(b) absolute u32 pointers to addresses inside the fn (vtable/dispatch tables),
(c) the fn entry itself (a function this large must be entered somewhere).
"""
import struct, sys

PATH = sys.argv[1] if len(sys.argv) > 1 else "work/ascend_restored.bin"
data = open(PATH, "rb").read()
FN_LO, FN_HI = 0x2c150, 0x2ceb0

# entry candidates: 0x2c156 (jmp target from 0x2c151 epilogue-style jump),
# 0x2c385 (jump target), plus the nominal 0x2c150.
for t in (0x2c150, 0x2c156, 0x2c385):
    hits = []
    for off in range(0, len(data) - 5):
        if data[off] == 0xE8:
            tgt = off + 5 + struct.unpack_from("<i", data, off + 1)[0]
            if tgt == t:
                hits.append(hex(off))
    print(f"E8 calls -> {hex(t)}: {hits[:24]} ({len(hits)} total)")

for t in (0x2c150, 0x2c156, 0x2c385):
    pk = struct.pack("<I", t)
    hits, s = [], 0
    while True:
        i = data.find(pk, s)
        if i < 0:
            break
        hits.append(hex(i))
        s = i + 1
    print(f"abs u32 ptr -> {hex(t)}: {hits[:24]} ({len(hits)} total)")

# any pointer into the whole fn range (dispatch tables may point mid-fn)
hits = []
for base in range(0, len(data) - 4, 4):
    v = struct.unpack_from("<I", data, base)[0]
    if FN_LO <= v < FN_HI:
        hits.append((hex(base), hex(v)))
print(f"aligned u32 pointing into [{hex(FN_LO)},{hex(FN_HI)}): {len(hits)}")
for h in hits[:40]:
    print("   ", h)
