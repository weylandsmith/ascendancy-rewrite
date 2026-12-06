#!/usr/bin/env python3
"""tSYS2-SUN probe 1: identify the star shown in the t338 state-16 shot and
dump its save-side geometry.

Save side (pointer-value law t298: u32 values stored in RAM are
guest-PHYSICAL; member index = value + 0x88): star record name at
0x255be1+H+96k (hint anchor), star xy f32[2] at name-0x14, planet ptrs
u32[5] at name+0x2A, planet name at (ptr+0x88)+0x24 member, orbit pair f32
x@(name+0x57) y@(name+0x5f) (r1-savestate.md STAR TABLE + ORBIT LAWS).

Hypothesis under test: the system-field stalk bottoms are
(pair - star_xy)/Gx plane cells (orbit pair is galacto-centric; the field is
star-centred => the vendor must subtract the star position).
"""
import os, sys, struct
sys.path.insert(0, "scripts")
from r1_star_table import load_slots, find_star_names, PLANET_N, STRIDE_P, PNAME_RE
import re

RUN = "work/r1/dbg-t338-20261107-224027"
slots = load_slots(RUN, idx=None)
target = [s for s in slots if s[0] == "56.sav"]
if not target:
    print("56.sav not found; files:", [s[0] for s in slots]); sys.exit(1)
fname, mem, H = target[0]
print("using", fname, "H=", hex(H))

names = find_star_names(mem, H)
print("stars found:", len(names))
import math
for p, nm in names[:60]:
    star_xy = struct.unpack_from("<2f", mem, p + H - 0x14)
    idx = struct.unpack_from("<I", mem, p + H - 0x18)[0]
    ptrs = struct.unpack_from("<5I", mem, p + H + 0x2A)
    rows = []
    for j, q in enumerate(ptrs):
        if q == 0: continue
        m = q + 0x88 + 0x24          # planet NAME member idx (ptr target =
                                     # record start = name-0x24; member = phys+0x88)
        if not (0 <= m < len(mem)): continue
        z = mem[m:m+30].find(b"\x00")
        pn = mem[m:m+(z if 0 <= z <= 25 else 0)].decode("ascii", "replace")
        if not pn.startswith(nm):    # LIVE rule: prefix == star name
            continue
        ox = struct.unpack_from("<f", mem, m + 0x57)[0]
        oy = struct.unpack_from("<f", mem, m + 0x5f)[0]   # 8-byte gap law
        rx, ry = ox - star_xy[0], oy - star_xy[1]
        rows.append((pn, ox, oy, rx, ry))
    if rows:
        print(f"k={idx:2d} {nm:12s} star=({star_xy[0]:8.1f},{star_xy[1]:8.1f})")
        for pn, ox, oy, rx, ry in rows:
            print(f"   {pn:16s} pair=({ox:8.1f},{oy:8.1f}) rel=({rx:8.1f},{ry:8.1f}) |rel|={math.hypot(rx,ry):7.1f}")
