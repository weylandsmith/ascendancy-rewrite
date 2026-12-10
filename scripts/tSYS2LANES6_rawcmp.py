#!/usr/bin/env python3
"""tSYS2LANES6: full raw byte census of lane records — flagged tail (50..57)
vs head (0..49) vs empty-slot-endpoint lanes (0,1,25,34,41), 56.sav, to find
any byte that distinguishes the flagged class.
"""
import os, sys, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots

RUN = "work/r1/dbg-t338-20261107-224027"
POOL, CNT = 0x16147, 0x177d3
STRIDE = 0x27
fname, mem, H = [s for s in load_slots(RUN, idx=None) if s[0] == "56.sav"][0]
DS = 0x242000 + H
n = struct.unpack_from("<H", mem, CNT + DS)[0]

recs = {}
for i in range(n):
    b = POOL + DS + i * STRIDE
    recs[i] = bytes(mem[b:b + STRIDE])

print("raw 39-byte lane records (hex), tail vs a few head:")
for i in list(range(0, 6)) + list(range(48, 58)):
    r = recs[i]
    print(f"lane{i:2d} f={r[0x23]&1} " + " ".join(f"{x:02x}" for x in r))

# per-byte-offset value sets
print("\nper-offset distinct values head(0..49) vs tail(50..57):")
for off in range(STRIDE):
    hv = sorted({recs[i][off] for i in range(50)})
    tv = sorted({recs[i][off] for i in range(50, 58)})
    sep = "  <== SEPARATES" if set(tv).isdisjoint(hv) else ""
    print(f"  +0x{off:02x}: head={hv} tail={tv}{sep}")

# dword fields where head/tail ranges differ
print("\ndword fields (aligned u32, offsets 0..0x24 step 4) head vs tail ranges:")
for off in range(0, 0x24, 4):
    hv = [struct.unpack_from("<I", recs[i], off)[0] for i in range(50)]
    tv = [struct.unpack_from("<I", recs[i], off)[0] for i in range(50, 58)]
    print(f"  +0x{off:02x}: head min/max {min(hv):#x}/{max(hv):#x}  "
          f"tail min/max {min(tv):#x}/{max(tv):#x}")
