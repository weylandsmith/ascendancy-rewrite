#!/usr/bin/env python3
"""tSYS2LANES8_measure2.py — per-star (type, +0x44 count, lane degree, cap)
across banked saves. Tests:
  T1 degree <= cap[type] for every star (the cap binds).
  T2 what the +0x44 field is: degree? partial? (report the delta histogram)
  T3 cap[type] vs observed max degree per type (does the table explain maxima?)
  T4 type range (how many table entries the game actually uses).
Key law (tSYS2LANES6): name_addr = lane_endpoint - 0x1c; record base =
name - 0x1c => rec = endpoint - 0x38.  cap = WORD[type*2 + DS+0x63c6].
"""
import os, sys, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

POOL, CNT = 0x16147, 0x177d3
STRIDE = 0x27
CAP_DS = 0x63c6
BASE = '/home/hrethric/projects/ascendancy/'
img = open(BASE + 'work/ascend_restored.bin', 'rb').read()
CAP = [struct.unpack_from('<H', img, 0x88f76 + 2*i)[0] for i in range(16)]

RUNS = [('work/r1/dbg-t338-20261107-224027', f) for f in sorted(os.listdir(BASE+'work/r1/dbg-t338-20261107-224027')) if f.endswith('.sav')]
RUNS += [('work/r1/bank-t273-tutorial645', f) for f in sorted(os.listdir(BASE+'work/r1/bank-t273-tutorial645')) if f.endswith('.sav')]
# campaign bank dir from tSYS2LANES5_census2
import re
txt = open(BASE+'scripts/tSYS2LANES5_census2.py').read()
for tok in re.findall(r'work/r1/[A-Za-z0-9_.\-]+', txt):
    if os.path.isdir(BASE+tok):
        RUNS += [(tok, f) for f in sorted(os.listdir(BASE+tok)) if f.endswith('.sav')]
seen, todo = set(), []
for r in RUNS:
    if r not in seen:
        seen.add(r); todo.append(r)

viol_overall = []
delta_hist = collections.Counter()
per_type = collections.defaultdict(lambda: {'n':0, 'maxdeg':0, 'degs':collections.Counter(), 'maxcnt':0})
flag_split = collections.defaultdict(lambda: collections.Counter())
nsaves = 0
for run, fname in todo:
    slots = load_slots(run, idx=None)
    m = [s for s in slots if s[0] == fname]
    if not m:
        continue
    _, mem, H = m[0]
    DS = 0x242000 + H
    n = struct.unpack_from('<H', mem, DS + CNT)[0]
    names = find_star_names(mem, H)
    name_at = {a + H: nm for a, nm in names}
    deg = collections.Counter(); dflag = collections.Counter()
    for i in range(n):
        b = POOL + DS + i * STRIDE
        a, bb = struct.unpack_from('<II', mem, b)
        fl = mem[b + 0x23] & 1
        for e in (a, bb):
            if e - 0x1c in name_at:
                deg[e - 0x38] += 1
                dflag[e - 0x38] += fl
    nsaves += 1
    for a, nm in names:
        rec = a + H - 0x1c
        typ = struct.unpack_from('<I', mem, rec)[0]
        cnt = struct.unpack_from('<H', mem, rec + 0x44)[0]
        d = deg.get(rec, 0)
        cap = CAP[typ] if typ < len(CAP) else None
        t = per_type[typ]; t['n'] += 1; t['degs'][d] += 1
        t['maxdeg'] = max(t['maxdeg'], d); t['maxcnt'] = max(t['maxcnt'], cnt)
        delta_hist[cnt - d] += 1
        if cap is not None and d > cap:
            viol_overall.append((run, fname, nm, typ, cnt, d, cap))
        flag_split[(typ, 'conn')][d] += dflag.get(rec, 0)
        flag_split[(typ, 'head')][d - dflag.get(rec, 0)] += 0  # noop keep
print('saves:', nsaves, ' stars:', sum(v['n'] for v in per_type.values()))
print('cap table (image 0x88f76 == DS 0x63c6):', CAP)
print('T1 degree>cap violations:', len(viol_overall))
for v in viol_overall[:12]:
    print('   ', v)
print('T2 delta (+0x44 count minus pool degree) histogram:', dict(sorted(delta_hist.items())))
print('T3 per type: n / max degree / cap / degree histogram')
for t in sorted(per_type):
    v = per_type[t]
    print(f"   type {t:2d} n={v['n']:5d} maxdeg={v['maxdeg']} maxcnt={v['maxcnt']} cap={CAP[t] if t<len(CAP) else '?'} degs={dict(sorted(v['degs'].items()))}")
