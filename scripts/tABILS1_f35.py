#!/usr/bin/env python3
"""tABILS1: (a) what writes child/record +0x35 (the split loop's filter field);
(b) what WM mode-2 (0x56ca4) writes; (c) is 0x37cf8 the ABILITYWIN draw proc."""
import sys
sys.path.insert(0, "scripts")
from tMSGPARAM1_scan import scan, fmt, DATA

LO, HI = 0x14BB0, 0x82BB0

print("=== writes to disp +0x35 (register-store) whole code segment ===")
hits = []
for a, ins in scan(LO, HI, lambda i: i.mnemonic.startswith("mov") and "+ 0x35]" in i.op_str):
    hits.append((a, ins))
for a, ins in hits:
    print(fmt(a, ins))
print("count", len(hits))

print("\n=== 0x56ca4 body (WM per-window state call) ===")
for a, ins in scan(0x56CA4, 0x56D20, None):
    print(fmt(a, ins))
