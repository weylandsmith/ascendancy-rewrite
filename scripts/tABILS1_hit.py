#!/usr/bin/env python3
"""tABILS1: (a) the generic hit-test 0x56890 — which child fields it compares
the click point against; (b) the ABILITYWIN class record / vtable at file
0x8893c — is 0x37cf8 an entry?; (c) reads of field +0x35 in the WM dispatch
region 0x56890..0x56c60."""
import sys
sys.path.insert(0, "scripts")
from tMSGPARAM1_scan import scan, fmt, DATA

print("=== hit-test 0x56890 ===")
for a, ins in scan(0x56890, 0x56960, None):
    print(fmt(a, ins))

print("\n=== reads of +0x35 in 0x56890..0x56c60 (context) ===")
for a, ins in scan(0x56890, 0x56c60, lambda i: "+ 0x35]" in i.op_str):
    print(fmt(a, ins))

print("\n=== ABILITYWIN class record file 0x8893c (16 dwords, LE) ===")
import struct
base = 0x8893c
for i in range(16):
    v = struct.unpack_from("<I", DATA, base + 4 * i)[0]
    tag = "  <- in code seg 0x14bb0..0x82bb0" if 0x14BB0 <= v <= 0x82BB0 else ""
    print("  +%#04x  %#08x%s" % (4 * i, v, tag))
