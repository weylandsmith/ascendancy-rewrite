#!/usr/bin/env python3
"""tP10SHIPL4 probe 4: locate the CS-relative jump table the order-state
switch at 0x41e1e (`2e ff 24 85 94 06 20 00` = jmp [0x200694+eax*4], states
1..7) actually reads. The linear read at P0+H+0x200694 is zero, so the table
is RELOCATED. Hunt: 8 consecutive u32s in the save's memory image where every
value is a plausible code address in 0x41e34..0x43000 (the switch's case arms
follow the jmp) and case index 6 (state 7) is non-zero. Print each candidate
with its member index so the P0/DS law can convert it."""
import struct
import sys

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
import tP10SHIPL2_decode as D  # noqa: E402

lo, hi = 0x41e34, 0x46000
cands = []
n = len(D.MEM)
for i in range(0, n - 32, 4):
    vals = struct.unpack_from("<8I", D.MEM, i)
    if all(lo <= v < hi for v in vals):
        cands.append((i, vals))
print(f"MEM len={n:#x} P0={D.P0:#x} H={D.H:#x}")
print(f"candidates: {len(cands)}")
for i, vals in cands[:20]:
    print(f"  member idx {i:#x} -> file/linear {i-D.H:#x} (P0-rel {i-D.H-D.P0:#x})")
    for k, v in enumerate(vals):
        print(f"      state {k+1}: {v:#x}")
