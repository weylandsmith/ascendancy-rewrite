#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSHIPYARD-6 (3): THE READOUT'S FIRST %s IS THE PLAYER'S RACE NAME, read
through the PLAYER'S OWN DIPLOMACY ROW (docs/re/_wip_tSHIPYARD6.md F5).

The design-screen readout's arg1 arithmetic (SHIPDESSCREEN repaint
0x4ebf7..0x4ec1f, scripts/tSHIPYARD5_disasm_range.py):
  0x4ebf7 mov  dl, [0x7458e]            ; the player's race index
  0x4ec00 shl eax,5 ; sub edx ; shl eax,3 ; sub edx   -> eax = 247 * race
  0x4ec0c mov  dl, [eax*2 + 0x12e17]    ; byte[2*247*race + 0x12e17]
                                          == byte[0x12e16 + 0x1ee*race + 1]
                                          because 2*247 == 494 == 0x1ee, and
                                          0x1ee IS THE DIPLOMACY ROW STRIDE
                                          (aicode.md 7.3, diplomacy.md:96).
  0x4ec13 lea eax,[edx*4] ; add eax,edx ; shl eax,2   -> eax = 20 * dl
  0x4ec1f add  eax, 0x74590             ; the stride-20 NAME TABLE
So the index is NOT a race permutation of 0..19 (tSHIPYARD-5 F5's dead end —
values 255/254/205 appear): it is byte +1 of the player's diplomacy row, which
the scenario loader fills with NAME-TABLE INDICES for the scenario's live
races and leaves as out-of-table markers elsewhere.

WHAT THIS MEASURES, per banked save: the player race byte, the 20 index bytes
byte[0x12e16 + 0x1ee*r + 1] for r in 0..19, the 20 names at DAT 0x74590, and
the name the readout would actually draw for the player.
EXIT 0 = census produced; 2 = no readable saves.
"""
import os
import re
import struct
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = os.path.join(ROOT, "work", "r1")
OBJ1 = 0x82bb0
ANCHOR_INTRA = 0x73e40 + 8       # r1_t101 locator ('\x1e\x00Factory')
RACE_CUR = 0x7458E               # the player's race index (2 stores, aicode 7.3)
DIP_BASE = 0x12E16               # diplomacy row base
DIP_STRIDE = 0x1EE               # 494 == 2 * 247 (the readout's arithmetic)
NAME_TBL = 0x74590               # stride-20 name table
NAME_STRIDE = 20


def saves():
    out = []
    for dp, _dn, fn in os.walk(BASE):
        if os.path.basename(dp) in ("save", "ck"):
            out += [os.path.join(dp, f) for f in sorted(fn)
                    if f.endswith(".sav")]
    return out


def cstr(b):
    return b.split(b"\x00")[0].decode("cp437", "replace")


def main():
    combos = {}
    n = 0
    for p in saves():
        try:
            m = zipfile.ZipFile(p).read("Memory")
        except Exception:
            continue
        hits = {mo.start() - (OBJ1 + ANCHOR_INTRA)
                for mo in re.finditer(rb"\x1e\x00Factory", m)}
        if len(hits) != 1:
            continue
        B = hits.pop()
        g = lambda X: B + OBJ1 + X          # noqa: E731
        try:
            race = m[g(RACE_CUR)]
            idx = tuple(m[g(DIP_BASE + DIP_STRIDE * r) + 1] for r in range(20))
            names = tuple(cstr(m[g(NAME_TBL + NAME_STRIDE * k):
                                g(NAME_TBL + NAME_STRIDE * k) + 20])
                          for k in range(20))
        except Exception:
            continue
        n += 1
        key = (race, idx, names)
        combos[key] = combos.get(key, 0) + 1
    print(f"saves read: {n}; distinct (race byte, index row, name table) "
          f"combos: {len(combos)}")
    top = sorted(combos.items(), key=lambda kv: -kv[1])[:3]
    for (race, idx, names), count in top:
        drawn = names[idx[race]] if idx[race] < 20 else f"[{idx[race]}]"
        print(f"  x{count}: player race byte {race}; drawn name = {drawn!r}")
        print(f"     index row = {list(idx)}")
        print(f"     resolved  = {[names[i] if i < 20 else f'[{i}]' for i in idx]}")
    # THE CLAIM: the drawn name is always a REAL name from the table for the
    # player's own row (an out-of-table index would draw garbage).
    bad = [(r, idx[r], nm) for (r, idx, nm), _ in combos.items()
           if idx[r] >= 20 or not nm[idx[r]].strip()]
    print(f"combos whose PLAYER index lands outside the 20-name table or on an "
          f"empty name: {len(bad)}")
    return 0 if n else 2


if __name__ == "__main__":
    sys.exit(main())
