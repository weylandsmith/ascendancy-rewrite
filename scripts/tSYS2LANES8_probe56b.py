#!/usr/bin/env python3
"""tSYS2LANES8_probe56b.py — raw slot-array values for Vega (rec idx 0) and
Vernunft in t338/56.sav, vs the lane-pool address range, to resolve the
pointer unit of the [star+0x2c] lane-slot array.
"""
import os, sys, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

POOL, CNT = 0x16147, 0x177d3
STRIDE = 0x27
RUN = 'work/r1/dbg-t338-20261107-224027'
slots = load_slots(RUN, idx=None)
fname, mem, H = [s for s in slots if s[0] == '56.sav'][0]
DS = 0x242000 + H
n = struct.unpack_from('<H', mem, CNT + DS)[0]
pool_lo, pool_hi = POOL + DS, POOL + DS + n * STRIDE
print(f'H={hex(H)} pool mem-range [{hex(pool_lo)},{hex(pool_hi)}) n={n}')
names = find_star_names(mem, H)
nm_by_rec = {a + H - 0x1c: nm for a, nm in names}
recs = sorted(nm_by_rec)
# lanes touching Vega by endpoint scan
vega = recs[0]
touch = []
for i in range(n):
    b = POOL + DS + i * STRIDE
    ea, eb = struct.unpack_from('<II', mem, b)
    if ea - 0x38 == vega or eb - 0x38 == vega:
        touch.append((i, hex(ea), hex(eb)))
print('Vega rec', hex(vega), 'touching lanes:', touch)
print('Vega raw 0x00..0x48:', mem[vega:vega+0x48].hex())
for nm_want in ('Vega', 'Vernunft', 'Feculon', 'Trovaricon'):
    rec = [r for r in recs if nm_by_rec[r] == nm_want][0]
    vals = struct.unpack_from('<7I', mem, rec + 0x2c)
    print(nm_want, 'slots@+0x2c..', [hex(v) for v in vals],
          'cnt', struct.unpack_from('<H', mem, rec+0x44)[0])
