#!/usr/bin/env python3
"""t631-ABILCHARGE probe 28 (THE trigger): find the window-message queue's
POSTER and enumerate who posts msg id 1 to a window.

Established: TWO queues live in the WM block at 0x7a35c.
  Q1 (WM's own events): writer 0x56ad4 — entry stride 10 at +0x422c
      {+0 u16 id, +2 u32, +6 u32}, index [WM+0x44aa]>>16, count +0x44ac, full
      assert at 32. The pump 0x55df0 copies it to +0x436c and dispatches ids
      0..8 via the jump table at 0x41220 (ids > 8 hit the assert at 0x56336).
  Q2 (window messages): entries stride 0x16 at +0x44ae {+0 u16 id, +2 u16
      window index, +6/+0xa/+0xe params}, count +0x460e. 0x56434 REMOVES by id;
      0x56608 DISPATCHES each entry -> 0x56ca4 (window vtable+8, dx = id).
So the poster of window messages is whoever writes +0x44ae / +0x460e. Find it,
then enumerate its callers by msg id. If something posts id 1 (the generic
REFRESH whose generic handler invalidates+repaints at 0x34033) to every window
on a repaint/turn tick, ABILITYWIN's msg-1 override makes the collapse
REFRESH-driven — which is the user's reported open-state behaviour.
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def sites(disp):
    out = []
    for o in range(0x14bb0, 0x82bb0-8):
        b1 = data[o+1]
        if (b1 & 0xC0) == 0x80 and (b1 & 7) != 4:
            if struct.unpack("<I", data[o+2:o+6])[0] == disp:
                out.append(o)
        elif (b1 & 0xC7) == 0x84:
            if struct.unpack("<I", data[o+3:o+7])[0] == disp:
                out.append(o)
    return out

for disp in (0x44ae, 0x460e):
    s = sites(disp)
    print(f"\n== disp32 {hex(disp)}: {len(s)} sites ==")
    for o in s:
        ctx = " | ".join(f"{i.address:x}:{i.mnemonic} {i.op_str}"
                         for i in md.disasm(data[o:o+9], o))
        print("  ", ctx)
