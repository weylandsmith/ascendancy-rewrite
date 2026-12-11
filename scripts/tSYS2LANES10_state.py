#!/usr/bin/env python3
"""tSYS2LANES10_state.py — read the connector pass's RUNTIME STATE out of
banked saves so the static law (docs/re/_wip_tSYS2LANES10.md F1-F3) can be
pinned to measured values.

Fields read (all offsets relative to the game base; game base in save-mem =
DS_BASE + H - 0x12e10, since game+0x3335 == DS+0x16145 per tSYS2LANES8 F3):

  game+0x32dcf DWORD  loop param; ONLY the high WORD is ever read
                      (0x234d6 / 0x244a6 / 0x2420e / 0x25b93). The loop at
                      0x234d6 runs while (param>>16) > 1, so high-16 = the
                      number of connector passes K.
  game+0x32dd1 WORD   group count (0x24070 increments per flood root)
  game+0x32dd3 WORD   divisor of the discarded idiv at 0x2450a
  game+0x32dd5 WORD   mean group size (0x241cf total/groups, frndint-truncated)
  game+0x30701        group table, stride 0x19e:
                        +0x000 member DWORD ptrs (to STAR RECORDS)
                        +0x190 WORD member count
                        +0x192 f64 centroid (sum/count)
  star rec +0x06 WORD  group owner (0x2420a; caller clears to -1 at 0x234f8)
  star rec +0x42 WORD  read by the slack select at 0x24565
  star rec +0x44 WORD  lane count (tSYS2LANES8 key law)
"""
import os, sys, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

DS_BASE = 0x242000
GAME_OFF = 0x12e10          # game = DS - 0x12e10
NSTAR, NLANE, POOL, STRIDE = 0x16145, 0x177d3, 0x16147, 0x27
img = open('work/ascend_restored.bin', 'rb').read()
CAP = [struct.unpack_from('<H', img, 0x88f76 + 2 * i)[0] for i in range(16)]

TARGETS = [("campaign", "work/r1/bank-play-20261111/49.sav"),
           ("tutorial", "work/r1/bank-t273-tutorial645/48.sav")]


def load(run, fname):
    for fn, m, h in load_slots(run, idx=None):
        if os.path.basename(fn) == fname:
            return m, h
    return None, None


for label, path in TARGETS:
    m, h = load(os.path.dirname(path), os.path.basename(path))
    if m is None:
        print(f"{label}: save not found"); continue
    G = DS_BASE + h + GAME_OFF          # game base in save-mem (DS+0x12e10)
    param = struct.unpack_from('<I', m, G + 0x32dcf)[0]
    ngrp = struct.unpack_from('<H', m, G + 0x32dd1)[0]
    div3 = struct.unpack_from('<H', m, G + 0x32dd3)[0]
    mean = struct.unpack_from('<H', m, G + 0x32dd5)[0]
    n = struct.unpack_from('<H', m, DS_BASE + h + NSTAR)[0]
    nlanes = struct.unpack_from('<H', m, DS_BASE + h + NLANE)[0]
    print(f"\n=== {label} {os.path.basename(path)}: n_stars={n} lanes={nlanes}")
    print(f"  game+0x32dcf = {param:#010x}  hi16={param>>16} lo16={param&0xffff}"
          f"   -> K (connector passes) = {param>>16}")
    print(f"  game+0x32dd1 n_groups = {ngrp}")
    print(f"  game+0x32dd3 = {div3}   game+0x32dd5 mean_group = {mean}")

    # group table
    gb = G + 0x30701
    names = find_star_names(m, h)
    recidx = {}
    for a, nm in names:
        rec = a + h - 0x1c
        recidx[rec] = (struct.unpack_from('<I', m, rec + 0x04)[0], nm)
    print(f"  group table @ {gb:#x} (stride 0x19e):")
    tot = 0
    for g in range(min(ngrp, 12)):
        base = gb + g * 0x19e
        cnt = struct.unpack_from('<H', m, base + 0x190)[0]
        cen = struct.unpack_from('<d', m, base + 0x192)[0]
        mem = []
        for k in range(min(cnt, 60)):
            p = struct.unpack_from('<I', m, base + 4 * k)[0]
            if p in recidx:
                mem.append(recidx[p][1])
            else:
                mem.append(f"?{p:#x}")
        tot += cnt
        print(f"    g{g:>2} count={cnt:>3} cen=({cen:9.2f}) {mem}")
    print(f"  member total={tot} vs n_stars={n}  (0x32dd5 says {mean})")

    # per-star: owner word +0x06, +0x42, +0x44 vs cap
    print("  per-star: idx name cls cap deg(+0x44) v42(+0x42) owner(+0x06)")
    rows = []
    for rec, (idx, nm) in sorted(recidx.items()):
        cls = struct.unpack_from('<I', m, rec + 0x00)[0]
        d44 = struct.unpack_from('<H', m, rec + 0x44)[0]
        d42 = struct.unpack_from('<H', m, rec + 0x42)[0]
        own = struct.unpack_from('<h', m, rec + 0x06)[0]
        rows.append((idx, nm, cls, CAP[cls] if cls < 16 else -1, d44, d42, own))
    rows.sort()
    for r in rows:
        print(f"    {r[0]:>3} {r[1]:<13} cls{r[2]:>2} cap{r[3]} deg={r[4]} v42={r[5]} grp={r[6]}")
