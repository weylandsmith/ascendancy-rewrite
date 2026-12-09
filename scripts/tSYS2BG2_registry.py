#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-BG2 CENSUS 1: the shape-cache registry, dumped whole.

Why: the lane-sprite lesson — three sprite sweeps were burned before the
registry join found the sprite. The registry is the cheap first move, so dump
ALL 200 slots from real saves and see (a) whether nebulae.shp is loaded at all
during SYSTEM-view play, (b) under which slot id, (c) which other background-ish
libs (cos_star, suns, lanes, stars) sit beside it.

Registry law (docs/re/shp.md S11 item 2, verified from raw asm 0x1fc34):
  singleton at image VA ds:0x9f10c; 200 slots (u16 idx < 0xc8);
  name at ctx + 0x7d0 + idx*0x32, cp437 NUL-terminated;
  REGISTERED = byte at ctx + idx*0x32 + 0x7cd != 0;
  payload ptr u32 at ctx + 4*idx; payload size u32 at ctx + 0x320 + 4*idx.
Pointer law (OQ-011 CLOSED): ds-relative D -> member offset 0x242000 + D + H;
H per save from the 639/479/640/480 + 'DATA' signature.

Names are WINDOWS paths ("data\\smship19.shp"): split on BOTH separators
(tSYS2-SHIPART pitfall #1).

Usage: tSYS2BG2_registry.py <save.sav> [save.sav ...]
"""
import os
import struct
import sys
import zipfile
from collections import Counter, defaultdict

D_BASE = 0x242000
SIG_DIMS = (639, 479, 640, 480)
CACHE_DS = 0x9f10c
NAME_OFF, NAME_STRIDE = 0x7d0, 0x32
REG_FLAG_OFF = 0x7cd
N_SLOTS = 0xc8


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, D_BASE + 0x48518 + h) == SIG_DIMS
                and mem[D_BASE + 0x48528 + h:D_BASE + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def basename(s):
    return s.replace("\\", "/").rsplit("/", 1)[-1].lower()


def main(paths):
    # name -> set(slot ids) across all saves; plus per-save presence
    name_slots = defaultdict(set)
    per_save = {}
    for path in paths:
        try:
            mem = zipfile.ZipFile(path).read("Memory")
        except Exception as e:
            print(f"  SKIP {os.path.basename(path)}: {e}")
            continue
        H = find_H(mem)
        if H is None:
            print(f"  SKIP {os.path.basename(path)}: no H signature")
            continue
        base = D_BASE + H
        magic = struct.unpack_from("<I", mem, base + CACHE_DS + 0x2eec)[0]
        names = {}
        for idx in range(N_SLOTS):
            # shp.md S11 item 2 (verified from raw asm 0x1fc34): REGISTERED =
            # byte at ctx + idx*0x32 + 0x7d0 != 0 -- and names live at
            # ctx + 0x7d0 + idx*0x32, i.e. THE FLAG IS THE NAME'S FIRST BYTE.
            # (An earlier draft of this script gated on +0x7cd and got
            # 0/200 registered: 0x7cd is the tail of the PREVIOUS slot's
            # 0x32-byte name field, which is NUL padding. My bug, not the
            # doc's.) Gate on non-empty name == same test.
            p = base + CACHE_DS + NAME_OFF + idx * NAME_STRIDE
            nm = mem[p:p + 0x32].split(b"\0")[0].decode("cp437", "replace").strip()
            if not nm:
                continue
            names[idx] = nm
            name_slots[basename(nm)].add(idx)
        per_save[os.path.basename(path)] = names
        print(f"{os.path.basename(path)}: H=0x{H:x} magic=0x{magic:08x} "
              f"registered_slots={len(names)}")
    print()
    print("== distinct library names across all saves (name -> slot ids) ==")
    for nm in sorted(name_slots):
        print(f"  {nm:<28s} {sorted(name_slots[nm])}")
    print()
    print("== TARGET LOOKUP ==")
    for probe in ("nebulae.shp", "cos_star.shp", "suns.shp", "lanes.shp",
                  "16battle.shp", "planets.shp", "stars.shp", "galaxy.shp"):
        hits = sorted(name_slots.get(probe, ()))
        print(f"  {probe:<16s} slots={hits if hits else 'ABSENT'}")
    print()
    print("== per-save: is nebulae registered? ==")
    c = Counter()
    for sv, names in per_save.items():
        has = any(basename(v) == "nebulae.shp" for v in names.values())
        c[has] += 1
    print(f"  saves with nebulae.shp registered: {c[True]}/{len(per_save)}")
    return 0 if per_save else 2


if __name__ == "__main__":
    args = sys.argv[1:]
    if not args:
        print(__doc__)
        sys.exit(2)
    sys.exit(main(args))
