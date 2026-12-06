#!/usr/bin/env python3
"""tSYS2-SUN probe 9: corroborate F5 — the stride-39 pool records are
STAR-LANE records: endpoints p0/p4 are STAR RECORD addresses (record base =
name-0x18 in member space). Count how many of the 58 records resolve BOTH
endpoints to star records, and which lanes touch Icarus (the captured view's
star)."""
import struct, sys, collections
sys.path.insert(0, "scripts")
from r1_star_table import load_slots, find_star_names
RUN = "work/r1/dbg-t338-20261107-224027"
slots = load_slots(RUN, idx=None)
fname, mem, Hh = [s for s in slots if s[0] == "56.sav"][0]
DS = 0x242000 + Hh
names = find_star_names(mem, Hh)
# star record base = name-0x1c (projector projects src+8 = name-0x14 = the
# f32[3] xyz triple; r1_star_table's name-0x18 = index word sits at base+4)
bybase = {p - 0x1c: nm for p, nm in names}   # member-space record bases
POOL = 0x16147 + DS
n = struct.unpack_from("<H", mem, 0x177d3 + DS)[0]
mask = mem[0x89324 + DS]
print("mask", hex(mask), "count", n)
ic = [b for b, nm in bybase.items() if nm == "Icarus"][0]
print("Icarus rec base (member)", hex(ic))
rows = []
for i in range(n):
    rb = POOL + i * 39
    p0 = struct.unpack_from("<I", mem, rb)[0]
    p4 = struct.unpack_from("<I", mem, rb + 4)[0]
    # pool pointer VALUES are member-space (rec0 p4=0x256825 == Icarus rec
    # base printed above): use the value as-is.
    n0 = bybase.get(p0)
    n4 = bybase.get(p4)
    mb = mem[rb + 0x20]
    rows.append((i, mb, n0, n4))
both = [r for r in rows if r[2] and r[3]]
print("records with BOTH endpoints resolving to star records:", len(both), "of", n)
print("lanes touching Icarus:", [r for r in rows if r[2] == "Icarus" or r[3] == "Icarus"])
mbit = [r for r in rows if (r[1] >> 0) & 1]
print("records with +0x20 bit0 set:", len(mbit), "of", n)
print("first 12 records:", rows[:12])
