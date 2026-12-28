#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-OTHERITEMS F6b: what is the HIGH BYTE of the star's [star+0x14] u16?

F6a (scripts/tP10OI_maskprobe.py) measured LOW7 == OR(1<<planet owner) on
72/72 star-reads, and the high byte matched "races with a kind-4 ship at the
star" on 68/72 — i.e. NOT exactly it. This dumps every star of one save with
mask, colonised-owner mask, kind-4 ship owners, kind-3 (orbiting) owners, and
kind-5 (in-transit) owners whose [rec+0x59] parent == the star record, so the
high byte's real predicate can be read off the table.
"""
import struct
import sys
import zipfile

DS = 0x242000
SHIP_OFF = 0x3a095
SHIP_STRIDE = 0x162
SHIP_CAP = 0x6B
STRIDE = 96


def header(mem):
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    return hs[0]


path = sys.argv[1] if len(sys.argv) > 1 else "work/r1/playcap/save/60.sav"
mem = zipfile.ZipFile(path).read("Memory")
H = header(mem)
core = struct.unpack_from("<I", mem, DS + 0x43504 + H)[0]
idx = struct.unpack_from("<I", mem, core + 0x18 + H)[0]
nm0 = core + 0x1c - STRIDE * idx
n = min(struct.unpack_from("<I", mem, DS + 0x43489 + H)[0] >> 16, SHIP_CAP)
base = DS + SHIP_OFF + H
by_kind = {}
for i in range(n):
    rec = base + SHIP_STRIDE * i
    o = struct.unpack_from("<I", mem, rec + 0x54)[0] >> 16
    if o == 0xFFFFFFFF or o > 20:
        continue
    kind = mem[rec + 0x58]
    p = struct.unpack_from("<I", mem, rec + 0x59)[0]
    by_kind.setdefault(kind, {}).setdefault(p, set()).add(o)
print(f"{path}: core={core:#x} idx={idx} nrec={n} actor="
      f"{mem[DS + 0x7458e + H]}")
print("  k  name          mask   own7  k4    k3    k5    hi")
for k in range(50):
    nm_addr = nm0 + STRIDE * k
    rec = nm_addr - 0x1c
    if not mem[nm_addr + H:nm_addr + 4 + H].isalnum():
        continue
    mask = struct.unpack_from("<H", mem, rec + 0x14 + H)[0]
    nc = mem[rec + 0x5a + H]
    own = 0
    for i in range(min(nc, 5)):
        p = struct.unpack_from("<I", mem, rec + 0x46 + 4 * i + H)[0]
        if p == 0 or p + 0x57 + H >= len(mem):
            continue
        o = mem[p + 0x57 + H]
        if o != 0xFF:
            own |= 1 << o
    m4 = 0
    for o in by_kind.get(4, {}).get(rec, ()):
        m4 |= 1 << o
    m3 = 0
    for o in by_kind.get(3, {}).get(rec, ()):
        m3 |= 1 << o
    m5 = 0
    for o in by_kind.get(5, {}).get(rec, ()):
        m5 |= 1 << o
    nm = mem[nm_addr + H:nm_addr + 13 + H].split(b"\x00")[0].decode(
        "latin1", "replace")
    print(f"{k:3d} {nm:13s} {mask:#06x} {own:#05x} {m4:#05x} {m3:#05x} "
          f"{m5:#05x} hi={mask >> 8:#04x}"
          + ("  <== VIEWED" if rec == core else ""))
