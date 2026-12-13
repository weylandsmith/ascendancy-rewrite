#!/usr/bin/env python3
"""tABILS1: (a) restored-image vtable around 0x8893c — is 0x37b6c vtable+8 (msg
proc) and 0x37cf8 vtable+0xc (paint proc)?; (b) callers of the hit-test arm
0x30e0e; (c) the loop that reaches it."""
import sys, struct
sys.path.insert(0, "scripts")
from tMSGPARAM1_scan import scan, fmt

R = open("work/ascend_restored.bin", "rb").read()
print("=== restored image dwords 0x88920..0x88950 (vtable candidate) ===")
for off in range(0x88920, 0x88954, 4):
    v = struct.unpack_from("<I", R, off)[0]
    tag = ""
    if v == 0x37B6C: tag = "  <== ABILITYWIN MSG HANDLER"
    if v == 0x37CF8: tag = "  <== 0x37cf8 (the fn whose first call is 0x34a04)"
    if 0x14BB0 + 0x88 <= v <= 0x82BB0 + 0x88: tag += " [code]"
    print("  restored %#07x -> %#08x%s" % (off, v, tag))

print("\n=== jumps/calls targeting 0x30e0e (the hit-test arm) ===")
for a, ins in scan(0x14BB0, 0x82BB0, lambda i: i.mnemonic in ("call", "jmp")
                   and i.op_str.startswith("0x30e")):
    print("  ", fmt(a, ins))

print("\n=== function head above the hit-test arm: 0x30dc0..0x30e12 ===")
for a, ins in scan(0x30dc0, 0x30e12, None):
    print(fmt(a, ins))
