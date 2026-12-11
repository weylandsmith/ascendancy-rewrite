#!/usr/bin/env python3
"""tSYS2LANES8_probe56.py — per-star ground truth on t338 56.sav.

Questions:
  Q1 slot-array units: are [rec+0x2c+4k] lane pointers in the same coord
     system as lane-pool addresses (mem index) or guest-physical (+0x88+H)?
  Q2 why count([rec+0x44]) != pool-endpoint degree for some stars.
  Q3 slot array capacity: +0x2c..+0x43 = 6 slots == cap table max 6?
Dump per star: idx, name, type=[rec]u32, count=[rec+0x44]u16, slot ptrs,
pool-degree (endpoint-0x38 mapping), and the raw record bytes 0x2c..0x48.
"""
import os, sys, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

POOL, CNT = 0x16147, 0x177d3
STRIDE = 0x27
RUN = 'work/r1/dbg-t338-20261107-224027'
slots = load_slots(RUN, idx=None)
fname, mem, H = [s for s in slots if s[0] == '56.sav'][0]
DS = 0x242000 + H
n = struct.unpack_from('<H', mem, CNT + DS)[0]
print('lane count', n, 'H', hex(H))
names = find_star_names(mem, H)
print('stars', len(names))
first_name = min(a + H for a, _ in names)
recs = sorted(a + H - 0x1c for a, _ in names)
nm_by_rec = {a + H - 0x1c: nm for a, nm in names}
pool = {}
for i in range(n):
    b = POOL + DS + i * STRIDE
    pool[b] = struct.unpack_from('<II', mem, b)
deg = collections.Counter()
for b, (ea, eb) in pool.items():
    for e in (ea, eb):
        deg[e - 0x38] += 1

# also try pointer-value-law units for slot ptrs: mem_idx = val + 0x88 + H?
for rec in recs:
    typ = struct.unpack_from('<I', mem, rec)[0]
    cnt = struct.unpack_from('<H', mem, rec + 0x44)[0]
    raw = mem[rec + 0x2c:rec + 0x46]
    ptrs = struct.unpack('<6I', mem[rec + 0x2c:rec + 0x44])
    resolved = []
    for p in ptrs[:cnt]:
        for label, q in (('direct', p), ('phys', p + 0x88 + H)):
            if q in pool:
                ea, eb = pool[q]
                resolved.append(f"{label}:{(ea-0x38==rec)-(eb-0x38==rec)}")
                break
        else:
            resolved.append('X')
    print(f"{nm_by_rec[rec]:>14s} idx_off={(rec-recs[0])//96:2d} type={typ:2d} cnt={cnt} deg={deg.get(rec,0):2d} slots={resolved}")
