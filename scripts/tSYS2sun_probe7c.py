#!/usr/bin/env python3
"""tSYS2-SUN probe 7c: stride-39 stalk-item pool dump, CORRECTED member
conversion (ds address D -> member D + 0x88; banked law "member byte ->
physical = member - 0x88", verified by the star table at ds 0x13bc5).
Pool ds 0x16147 stride 39 count ds:0x177d3; filter byte rec+0x20 AND
ds:0x89324; stalk endpoints = ptr[rec+0], ptr[rec+4] -> world struct at
member (ptr+0x88), xyz f32 at struct+8/+0xc/+0x10 (FUN_000284bc kind-1 arm
projects [p]+8)."""
import os, sys, struct, math
from collections import Counter
sys.path.insert(0, "scripts")
from r1_star_table import load_slots, find_star_names

RUN = "work/r1/dbg-t338-20261107-224027"
H, B, DC, S0, CX = -4.50, 15831.7, 48.60, 0.04843, 238.0
def to_plane(x, y):
    return ((x - CX) / ((y - H) * S0), B / (y - H) - DC)
STALKS = [(163.5, 275), (179, 284), (204, 448), (217.5, 364), (244, 301), (236, 322)]
obs = [to_plane(x, y) for x, y in STALKS]
print("observed stalk bottoms plane:", [(round(a,2), round(b,2)) for a,b in obs])

slots = load_slots(RUN, idx=None)
fname, mem, Hh = [s for s in slots if s[0] == "56.sav"][0]
print("H=", hex(Hh), "turn=", struct.unpack_from("<H", mem, 0x254e10 + 0x88)[0])
# POINTER LAW (STATE.md): Ghidra ds address X -> guest-phys X+0x242000 ->
# member index X + 0x242000 + H. Verified anchor: ds:0x12e10 turn counter ->
# member 0x254e98 read 1086. (r1_star_table's pool slot 0x258147 cited by
# r1_star_table == guest-phys of pool slot 8; base 0x16147+0x242000=0x258147
# minus 8*39=0x138 gives 0x25800F... consistency check printed below.)
DS = 0x242000
mask = mem[0x89324 + DS + Hh]
n = struct.unpack_from("<H", mem, 0x177d3 + DS + Hh)[0]
print("mask ds:0x89324 =", hex(mask), " pool count ds:0x177d3 =", n)

POOL = 0x16147 + 0x88
c = Counter()
recs = []
for i in range(n):
    rb = POOL + i * 39 + Hh
    if rb + 39 > len(mem): break
    mb = mem[rb + 0x20]
    c[mb] += 1
    p0 = struct.unpack_from("<I", mem, rb)[0]
    p4 = struct.unpack_from("<I", mem, rb + 4)[0]
    recs.append((i, mb, p0, p4))
print("mask-byte census:", dict(sorted(c.items())))

def wstruct(p):
    m2 = p + 0x88   # pointer values are guest-PHYSICAL (t298 law)
    if m2 + 0x14 >= len(mem): return None
    x, y, z = struct.unpack_from("<3f", mem, m2 + 8)
    if not all(math.isfinite(v) and abs(v) < 20000 for v in (x, y, z)): return None
    return (x, y, z)

mp = [r for r in recs if r[1] & mask]
print(f"mask-passing records: {len(mp)}")
for i, mb, p0, p4 in mp[:40]:
    print(f"rec{i:3d} mb={mb:#04x} p0={p0:#08x}->{wstruct(p0)} p4={p4:#08x}->{wstruct(p4)}")
