#!/usr/bin/env python3
"""tEVENTBTN W1: which class record does a windows.txt TYPE 23 (EVENTWIN) get,
and does its paint slot (+0xc) chain into the equal-column layout pass 0x34a04?

Facts this probe establishes (payload numbering, base-0x88 NOT applied — same
numbering as docs/re/_wip_tABILS1.md):
  (a) the class-descriptor table around 0x88880 and its stride/shape;
  (b) the code sites that reference descriptors in that region;
  (c) the TYPE -> descriptor dispatch (windows.txt parser / window ctor);
  (d) every descriptor whose +0xc slot is 0x34a04 or chains into it.
"""
import sys, struct
sys.path.insert(0, "scripts")
from tMSGPARAM1_scan import scan, fmt, DATA

R = open("work/ascend_restored.bin", "rb").read()
CODE_LO, CODE_HI = 0x14bb0, 0x82bb0 + 0x88

print("=== (a) descriptor region 0x88860..0x88a60 as u32 + as two u16 halves ===")
for off in range(0x88860, 0x88a60, 4):
    v = struct.unpack_from("<I", R, off)[0]
    lo, hi = v & 0xFFFF, v >> 16
    tag = " [code]" if CODE_LO <= v <= CODE_HI else ""
    if 0x88800 <= v <= 0x88b00:
        tag += " [SELF-REF %s]" % hex(v)
    print("  %07x  %08x  u16(%5d,%5d)%s" % (off, v, lo, hi, tag))

print("\n=== (b) code sites referencing 0x88800..0x88b00 ===")
for a, ins in scan(CODE_LO, CODE_HI,
                   lambda i: any(tok in i.op_str
                                 for tok in ("0x888", "0x889", "0x88a"))):
    print(fmt(a, ins))

print("\n=== (c) disasm of the EVENTWIN opener FUN_00055ae8 (payload 0x55ae8) ===")
for a, ins in scan(0x55ae8, 0x55c40, None):
    print(fmt(a, ins))
