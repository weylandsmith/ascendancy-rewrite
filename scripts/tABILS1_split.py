#!/usr/bin/env python3
"""tABILS1: (1) find E8-rel32 callers of the bar-split painter 0x34a04;
(2) census disp32 0x35 stores in the windows.txt parser region to pin which
windows.txt field lives at child/record +0x35; (3) dump the pool strings the
split painter references."""
import sys
sys.path.insert(0, "scripts")
from tMSGPARAM1_scan import scan, fmt, DATA

LO, HI = 0x14BB0, 0x82BB0
TARGET = 0x34A04

print("=== callers of %#x (E8 rel32) ===" % TARGET)
for a, ins in scan(LO, HI, lambda i: i.mnemonic == "call" and i.op_str.startswith("0x")):
    try:
        t = int(ins.op_str, 16)
    except ValueError:
        continue
    if t == TARGET:
        print(fmt(a, ins))

print("\n=== all E8 calls into 0x34a00..0x34d20 (the painter fn) ===")
for a, ins in scan(LO, HI, lambda i: i.mnemonic == "call" and i.op_str.startswith("0x")):
    try:
        t = int(ins.op_str, 16)
    except ValueError:
        continue
    if 0x34A00 <= t <= 0x34D18 and a != 0:
        print("  call %#07x -> %#07x" % (a, t))

print("\n=== disp 0x35 stores/loads in the windows.txt parser 0x575e4..0x5978f ===")
for a, ins in scan(0x575E4, 0x5978F,
                   lambda i: "0x35]" in i.op_str or "+ 0x35" in i.op_str):
    print(fmt(a, ins))

POOL = 0x82BB0
print("\n=== pool strings referenced by the painter (0x6fd44 palette? 0x9f10c) ===")
for off in (0x6FD44, 0x6FD8E):
    print("  file %#x bytes: %s" % (off, DATA[off:off+32].hex()))
