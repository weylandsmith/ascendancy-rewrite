#!/usr/bin/env python3
"""tSYS2-SUN probe 7b: stride-39 pool dump WITHOUT the mask gate; world
struct at member = ptr + 0x88 (pointer-value law), xyz at +8/+0xc/+0x10."""
import os, sys, struct, math
sys.path.insert(0, "scripts")
from r1_star_table import load_slots, find_star_names

RUN = "work/r1/dbg-t338-20261107-224027"
H, B, DC, S0, CX = -4.50, 15831.7, 48.60, 0.04843, 238.0
def to_plane(x, y):
    return ((x - CX) / ((y - H) * S0), B / (y - H) - DC)
STALKS = [(163.5, 275), (179, 284), (204, 448), (217.5, 364), (244, 301), (236, 322)]
obs = [to_plane(x, y) for x, y in STALKS]

slots = load_slots(RUN, idx=None)
fname, mem, Hh = [s for s in slots if s[0] == "56.sav"][0]
POOL = 0x16147
n = struct.unpack_from("<H", mem, 0x177d3 + 0x88)[0]
print("pool count:", n)
# mask byte census
from collections import Counter
c = Counter()
for i in range(n):
    rb = POOL + i * 39 + Hh
    if rb + 39 > len(mem): break
    c[mem[rb + 0x20]] += 1
print("mask byte census:", dict(c))

# dump records whose p0/p4 look like world-struct pointers (plausible range)
def wstruct(p):
    m2 = p + 0x88
    if m2 + 0x14 >= len(mem): return None
    x, y, z = struct.unpack_from("<3f", mem, m2 + 8)
    return (round(x,1), round(y,1), round(z,1))

rows = []
for i in range(n):
    rb = POOL + i * 39 + Hh
    if rb + 39 > len(mem): break
    p0 = struct.unpack_from("<I", mem, rb)[0]
    p4 = struct.unpack_from("<I", mem, rb + 4)[0]
    w0, w4 = wstruct(p0), wstruct(p4)
    if w0 and w4 and all(abs(v) < 20000 for v in w0) and all(abs(v) < 20000 for v in w4):
        rows.append((i, mem[rb+0x20], p0, w0, p4, w4))
print(f"struct-looking pool records: {len(rows)}")
for r in rows[:50]:
    i, mb, p0, w0, p4, w4 = r
    d = math.dist(w0[:2], w4[:2])
    print(f"rec{i:3d} mb={mb:#04x} w0={w0} w4={w4} dxy={d:.1f}")
