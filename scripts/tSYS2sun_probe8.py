#!/usr/bin/env python3
"""tSYS2-SUN probe 8 (v2): THE STALKS ARE STAR ITEMS (FUN_00028fc0 loop 1).

Loop 1 (disasm 0x28fe8..0x29067): iterates the STAR TABLE (ds 0x13bc5 + i*60,
count ds:0x16145), SKIPS byte[star+0x15]==0, visibility call 0x22304, emits
KIND-0 items whose src pointer = the star record; projector arm 0x28538
projects [src]+8 = the star's f32[3] position (star name-0x14). The sun's
stalk bottom measured at plane (0,0) = the SELECTED star's own ground point
(vertical drop-line: same world X,Y, different z -> constant screen x).

TEST: (1) count stars with byte[star+0x15]!=0 in 56.sav (the stalk
population); (2) fit the 6 non-sun stalk bottoms to (star_xy - Icarus_xy)
with ONE global yaw + ONE isotropic scale, assignment free.
"""
import os, sys, struct, math, itertools
import numpy as np
sys.path.insert(0, "scripts")
from r1_star_table import load_slots, find_star_names

RUN = "work/r1/dbg-t338-20261107-224027"
H, B, DC, S0, CX = -4.50, 15831.7, 48.60, 0.04843, 238.0
def to_plane(x, y):
    return ((x - CX) / ((y - H) * S0), B / (y - H) - DC)
# ALL non-sun stalk bottoms (tilted stalks: bottom = max-y end)
BOTTOMS = [(145, 265), (164, 275), (180, 284), (205, 448), (218, 364), (244, 301), (397, 219)]
obs = np.array([to_plane(x, y) for x, y in BOTTOMS])
print("non-sun stalk bottoms plane:", [(round(a,2), round(b,2)) for a,b in obs])

slots = load_slots(RUN, idx=None)
fname, mem, Hh = [s for s in slots if s[0] == "56.sav"][0]
names = find_star_names(mem, Hh)
STARD = 0x13bc5
stars = []
for p, nm in names:
    sx, sy = struct.unpack_from("<2f", mem, p + Hh - 0x14)
    v15 = mem[STARD + Hh + (p + Hh - STARD) ] if False else None
    stars.append((nm, sx, sy))
# byte[star+0x15]: star record anchored where? r1_star_table: name-0x18 =
# system index; the loop uses record base 0x13bc5 with byte +0x15 -> NAME is
# at record+0x1c-ish? index word at name-0x18 => record base = name-0x18-? ;
# loop idx word at [rec+? ] ... use name - 0x18 + 0x15 = name-3 for +0x15 IF
# record base = name-0x18... CHECK: name-0x18 = index u32 => rec+0 = name-0x18
# => byte+0x15 = mem[name-0x18+0x15] = mem[name-3].
vis = []
for p, nm in names:
    b15 = mem[p + Hh - 3]
    vis.append((nm, b15))
nvis = [(nm, b) for nm, b in vis if b != 0]
print(f"stars with byte[rec+0x15]!=0 (name-3 read): {len(nvis)}/{len(vis)}")
print([(nm, hex(b)) for nm, b in nvis])
