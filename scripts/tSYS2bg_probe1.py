#!/usr/bin/env python3
"""tSYS2-BG probe 1b: locate the star block fn 0x1e698 iterates and measure
the sprite-index word + the distance-class histogram.

fn 0x1e698 loop (work/r331_disasm.txt 0x1e7e8..0x1e81f):
  count = u32[0x16143] >> 16 (static data-seg addr -> +0x242000+H)
  item  = 0x13bc5 + idx*0x60 (+0x8 for the triple read: `mov esi,0x13bc5`
          then the prologue `add esi,0x8`, loop tail `add esi,0x60`)
Two candidate bases are tested because the runtime star table is reached two
ways in this image (the name grid at name-anchor+H per r1_star_table.py, and
the STATIC data-seg block 0x13bc5 per aicode.md/combat.md stride-0x60 law):
  A) block_k = 0x13bc5 + 0x242000 + H + 96k   (static data-seg base)
  B) block_k = name_addr_k + H - 0x1c          (name-grid base)
Whichever base holds the star NAME at +0x1c (or the xyz triple at +8 matching
the name-grid triple) is THE table the background pass reads.
"""
import os, sys, struct
from collections import Counter
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

RUN = "work/r1/playcap"
MID = 440.0


def classify(d):
    v = round(d - MID)
    return 0 if v > 220 else 1 if v > 0 else 2 if v > -220 else 3


def cstr(mem, p, n=18):
    raw = mem[p:p + n]
    z = raw.find(b"\0")
    if z == 0:
        return ""
    if z < 0:
        return ""
    s = raw[:z]
    return s.decode("cp437", "replace") if all(32 <= b < 127 for b in s) else ""


fname, mem, H = load_slots(RUN, idx=None)[0]
DS = 0x242000 + H
names = find_star_names(mem, H)
T = struct.unpack_from("<I", mem, 0x16143 + DS)[0] >> 16
print(f"save={fname} H=0x{H:x} T(star count 0x16143>>16)={T} names={len(names)}")

print("\n-- BASE A: static data-seg 0x13bc5 + 0x242000 + H + 96k --")
baseA = 0x13bc5 + DS
for k in range(4):
    b = baseA + 96 * k
    print(f"  k={k} +0x00 word={struct.unpack_from('<h', mem, b)[0]:6d} "
          f"words[0..5]={struct.unpack_from('<6h', mem, b)} "
          f"xyz@+8={tuple(round(v,1) for v in struct.unpack_from('<3f', mem, b+8))} "
          f"str@+0x1c={cstr(mem,b+0x1c)!r} str@+0x2a={cstr(mem,b+0x2a)!r}")

print("\n-- BASE B: name-grid  name_addr + H - 0x1c --")
for a, nm in names[:4]:
    b = a + H - 0x1c
    print(f"  {nm:<14s} word@+0={struct.unpack_from('<h', mem, b)[0]:6d} "
          f"xyz@+8={tuple(round(v,1) for v in struct.unpack_from('<3f', mem, b+8))} "
          f"(name-grid xyz@name-0x14={tuple(round(v,1) for v in struct.unpack_from('<3f', mem, a+H-0x14))})")

# Which base matches the name-grid xyz triple (name-0x14)?
matchA = sum(1 for k, (a, nm) in enumerate(names)
             if struct.unpack_from("<3f", mem, baseA + 96*k + 8) ==
                struct.unpack_from("<3f", mem, a + H - 0x14))
matchB = sum(1 for a, nm in names
             if struct.unpack_from("<3f", mem, a + H - 0x1c + 8) ==
                struct.unpack_from("<3f", mem, a + H - 0x14))
print(f"\nxyz-match vs name-grid triple: BASE A {matchA}/{len(names)}  "
      f"BASE B {matchB}/{len(names)} (B is identity, A is the real test)")
