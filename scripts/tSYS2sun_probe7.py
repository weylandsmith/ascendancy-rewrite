#!/usr/bin/env python3
"""tSYS2-SUN probe 7: the stride-39 stalk-item pool (FUN_00028fc0 loop 2:
record = 0x16147 + i*0x27, filter BYTE[rec+0x20] & ds:0x89324, KIND 1).
The projector kind-1 arm projects TWO world points: [rec+0]+8 and [rec+4]+8
through pinhole 0x53374. Dump every stride-39 record whose +0/+4 pointers
point at readable world structs; dump the world structs (xyz at +8/+0xc/
+0x10). Match against the observed stalk bottoms.

Also: the turn counter at member 0x254e98 (phys 0x254e10 + 0x88).
"""
import os, sys, struct, math
import numpy as np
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
turn = struct.unpack_from("<H", mem, 0x254e10 + 0x88)[0]
print("turn counter (member 0x254e98):", turn)
mask = mem[0x89324 + 0x88]
print("ds:0x89324 mask byte =", hex(mask))

POOL = 0x16147
n = struct.unpack_from("<H", mem, 0x177d3 + 0x88)[0]
print("pool count ds:0x177d3 =", n, " (stride 39 at pool base", hex(POOL), ")")

def rd_f32(m, off):
    return struct.unpack_from("<f", m, off)[0]

# dump pool records with mask bit set
hits = []
for i in range(n):
    rb = POOL + i * 39 + Hh
    if rb + 39 > len(mem): break
    m = mem[rb + 0x20]
    p0 = struct.unpack_from("<I", mem, rb)[0]
    p4 = struct.unpack_from("<I", mem, rb + 4)[0]
    if not (m & mask): continue
    hits.append((i, m, p0, p4))
print(f"mask-passing pool records: {len(hits)}")
for i, m, p0, p4 in hits[:40]:
    def wstruct(p):
        if p == 0 or p + 0x14 >= len(mem): return None
        m2 = p + 0x88
        x, y, z = struct.unpack_from("<3f", mem, m2 + 8)
        return (x, y, z)
    w0, w4 = wstruct(p0), wstruct(p4)
    print(f"rec{i:3d} maskbyte={m:#04x} p0={p0:#x}->{w0} p4={p4:#x}->{w4}")
