#!/usr/bin/env python3
"""probe 8: NAME the two candidate window classes by TYPE.

Two class descriptors own the code in question:
  A: file 0x889a0 -> ctor 0x3a76c, msg 0x3aa08, paint 0x3b96c   (looks up
     'PLANLIST' 0x1e90 + 'PLSQUARE' 0x1e99 by name at its head)
  B: file 0x88a00 -> ctor 0x3d25c, msg 0x3d2fc, paint 0x3db7c   (the popup
     painter; reads [win+0xab] as a surface-cell index)

(A) find the TYPE -> constructor table: locate u32 pointers to 0x3a76c and
    0x3d25c; their positions in one table give each class's TYPE index, which
    maps to windows.txt TYPE (PLANETALLOC=7, PLANLIST=10, PLSQUARE=14,
    TYPE-29 panels=29).
(B) class A's msg-50 arm 0x3b540 — does it store the indicator key itself or
    forward msg 50 to a sibling/child?  Decides WHICH window's record supplies
    the popup rect in the paint slot (defect (c)).
(C) class A's arm at 0x3ac02: which two window records' +0x35 flags gate the
    hover/click path (defect (b) modality).
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

print("=== (A) pointers to the two constructors ===")
for ctor in (0x3a76c, 0x3d25c, 0x3aa08, 0x3d2fc):
    le = struct.pack("<I", ctor)
    hits, off = [], 0
    while True:
        i = data.find(le, off)
        if i < 0:
            break
        hits.append(i)
        off = i + 1
    print(f"  {hex(ctor)}: {[hex(h) for h in hits]}")

# dump the table region around any hits found in the data segment
for ctor in (0x3a76c, 0x3d25c):
    le = struct.pack("<I", ctor)
    i = data.find(le)
    if i is None or i < 0:
        continue
    base = i - (i % 4)
    print(f"\n  table around {hex(base)} (stride 4, 40 entries, index = TYPE?):")
    row = []
    for k in range(-6, 34):
        o = base + k * 4
        v = struct.unpack("<I", data[o:o + 4])[0]
        mark = " <==" if v in (0x3a76c, 0x3d25c) else ""
        row.append(f"{k:+d}@{hex(o)}={hex(v)}{mark}")
    for r in row:
        print("   ", r)


def d(s, e, label):
    print(f"\n===== {label}: {hex(s)}..{hex(e)} =====")
    for ins in md.disasm(data[s:e], s):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")


d(0x3b540, 0x3b5c0, "B: class A msg-50 arm")
d(0x3aba8, 0x3ac10, "C: class A hover arm +0x35 gate (eax/ecx provenance above)")
