#!/usr/bin/env python3
"""tABILS1: census every reader/writer of the dialog record array (+0xc95,
stride 0x1b, count at +0xda3) and of the child TITLE slot (+0x20), plus the
function boundaries around the help-block loader.

Usage: python3 scripts/tABILS1_census.py
"""
import sys
sys.path.insert(0, "scripts")
from tMSGPARAM1_scan import scan, fmt, DATA

LO, HI = 0x14BB0, 0x82BB0


def disp(ins, want):
    try:
        for op in ins.operands:
            if op.type == 3:  # MEM
                d = op.mem.disp
                if d == want and op.mem.index == 0:
                    return True
    except Exception:
        pass
    return False


for want in (0xC95, 0xDA3):
    print("=== disp 0x%x sites in %05x..%05x ===" % (want, LO, HI))
    for a, ins in scan(LO, HI, lambda i, w=want: disp(i, w)):
        print(fmt(a, ins))
    print()
