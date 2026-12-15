#!/usr/bin/env python3
"""probe 7: WHICH WINDOW CLASS owns msg handler 0x3d2fc / paint 0x3db7c, and
which owns 0x3aa08/0x3b96c — the question that decides defect (c) (popup rect
anchored to PLSQUARE 152,120 vs PLANETALLOC 0,0).

Evidence sought:
 (A) the TYPE -> class-descriptor table: a run of u32s pointing into the
     descriptor region 0x88600..0x88c00 (stride 0x18, msg at +8, paint at +0xc
     per _wip_tEVENTBTN).
 (B) the msg-50 arm of the 0x3aa08 handler (0x3b8d7) — does IT store the
     indicator key 0x74528, or forward to the other window?
 (C) the frame-shape id source in the paint (0x6fd8e) vs the button band
     constants 0x151/0x16f: which X0/Y0 makes the frame's button cut-out land
     on y 337..367.
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)


def d(s, e, label):
    print(f"\n===== {label}: {hex(s)}..{hex(e)} =====")
    for ins in md.disasm(data[s:e], s):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")


print("=== (A) u32 pointers into the class-descriptor region 0x88600..0x88c00 ===")
hits = []
for o in range(0, len(data) - 4):
    v = struct.unpack("<I", data[o:o + 4])[0]
    if 0x88600 <= v < 0x88c00 and (v - 0x88600) % 4 == 0:
        hits.append((o, v))
# group into runs
runs = []
for o, v in hits:
    if runs and o - runs[-1][-1][0] <= 4:
        runs[-1].append((o, v))
    else:
        runs.append([(o, v)])
for r in runs:
    if len(r) >= 4:
        print(f"  run at {hex(r[0][0])} len {len(r)}: " +
              " ".join(hex(v) for _, v in r))

d(0x3b8d7, 0x3b900, "B: 0x3aa08-class msg 0x32(50) arm")
d(0x3b8f0, 0x3b96c, "B2: 0x3aa08-class dx<7 arm (mouse msgs)")
