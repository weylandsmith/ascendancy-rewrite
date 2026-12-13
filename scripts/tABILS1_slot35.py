#!/usr/bin/env python3
"""tABILS1: (a) WM dispatch region 0x56bf0..0x56ca4 — how field +0x35 is used
   when a click is routed; (b) u32 refs to 0x37cf8 (is it a vtable slot?);
   (c) the ABILITYWIN class record region around file 0x8893c for 0x37cf8."""
import sys, struct
sys.path.insert(0, "scripts")
from tMSGPARAM1_scan import scan, fmt, DATA

print("=== WM dispatch 0x56bf0..0x56ca8 ===")
for a, ins in scan(0x56BF0, 0x56CA8, None):
    print(fmt(a, ins))

print("\n=== u32 little-endian refs to 0x37cf8 / 0x34a04 anywhere in image ===")
for target in (0x37CF8, 0x34A04, 0x37B6C):
    pat = struct.pack("<I", target)
    hits = []
    start = 0
    while True:
        i = DATA.find(pat, start)
        if i < 0:
            break
        hits.append(hex(i))
        start = i + 1
    print("  %#x -> %s" % (target, hits[:20]))

print("\n=== class-record region file 0x88920..0x88990 (dwords, tag code-seg ptrs) ===")
for off in range(0x88920, 0x88990, 4):
    v = struct.unpack_from("<I", DATA, off)[0]
    tag = "  <- code" if 0x14BB0 <= v <= 0x82BB0 else ""
    print("  %#07x  %#08x%s" % (off, v, tag))
