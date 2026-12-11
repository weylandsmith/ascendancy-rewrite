#!/usr/bin/env python3
"""tSYS2LANES8_measure.py — MEASURE the vendor per-star lane-cap table law.

Static law (this task, work/r331_disasm.txt):
  star record base B = lane-endpoint - 0x1c (tSYS2LANES6 key law).
  B+0x00  = star TYPE index (dword)          [0x21b26 mov edx,[ecx]]
  B+0x42>>16 == B+0x44 WORD = lane COUNT     [0x21ae6/0x21b28]
  cap = WORD [type*2 + 0x63c6] (DS form) == WORD [type*2 + 0x88f76] (image
        form; 0x88f76-0x82bb0 == 0x63c6)  -- ONE table.
  find-or-create 0x21ad8 refuses when count == cap[type] for EITHER endpoint.

Measure in banked saves:
  1. RAM table WORDs at DS+0x63c6 (DS = 0x242000 + H) vs the static image
     values at 0x88f76 -> is the table static across saves?
  2. per-star: type = u32 @ name-0x1c, count = u16 @ name+0x28,
     degree = lanes in the pool touching the star.  Predictions:
       count == degree (the count field IS the degree),
       degree <= cap[type] with equality on many stars (the cap binds).
  3. type value range (how many entries does the table need?).
"""
import os, sys, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

POOL, CNT = 0x16147, 0x177d3
STRIDE = 0x27
CAP_IMG = 0x88f76
CAP_DS = 0x63c6

img = open('/home/hrethric/projects/ascendancy/work/ascend_restored.bin', 'rb').read()
img_cap = [struct.unpack_from('<H', img, CAP_IMG + 2*i)[0] for i in range(20)]
print('static image cap table (20 words):', img_cap)

runs = []
for d in ('work/r1/dbg-t338-20261107-224027', 'work/r1/bank-t273-tutorial645'):
    p = os.path.join('/home/hrethric/projects/ascendancy', d)
    if os.path.isdir(p):
        for f in sorted(os.listdir(p)):
            if f.endswith('.sav'):
                runs.append((d, f))
# also the campaign bank used by tSYS2LANES5_census2
cens = '/home/hrethric/projects/ascendancy/scripts/tSYS2LANES5_census2.py'
if os.path.exists(cens):
    txt = open(cens).read()
    for tok in txt.replace('"', ' ').replace("'", ' ').split():
        if 'work/r1/' in tok and 'bank' in tok:
            p = os.path.join('/home/hrethric/projects/ascendancy', tok.strip('(),'))
            if os.path.isdir(p):
                for f in sorted(os.listdir(p)):
                    if f.endswith('.sav'):
                        runs.append((tok.strip('(),'), f))
seen, todo = set(), []
for r in runs:
    if r not in seen:
        seen.add(r); todo.append(r)
print('saves to measure:', len(todo))

type_hist = collections.Counter()
viol = 0; checked = 0; eq = 0
table_mismatch = 0
for run, fname in todo:
    slots = load_slots(run, idx=None)
    match = [s for s in slots if s[0] == fname]
    if not match:
        continue
    _, mem, H = match[0]
    DS = 0x242000 + H
    ram_cap = [struct.unpack_from('<H', mem, DS + CAP_DS + 2*i)[0] for i in range(20)]
    if ram_cap != img_cap:
        table_mismatch += 1
        print(f'  TABLE DIFF {run}/{fname}: {ram_cap}')
    n = struct.unpack_from('<H', mem, DS + CNT)[0]
    names = find_star_names(mem, H)          # [(name_addr, name)]
    name_at = {a + H: nm for a, nm in names}
    # degree from the lane pool. KEY LAW (tSYS2LANES6): name_addr =
    # endpoint - 0x1c; record base = name - 0x1c, so rec = endpoint - 0x38.
    deg = collections.Counter(); star_addr = {}
    for i in range(n):
        b = POOL + DS + i * STRIDE
        a, bb = struct.unpack_from('<II', mem, b)
        for e in (a, bb):
            if e - 0x1c in name_at:
                deg[e - 0x38] += 1
    for a, nm in names:
        rec = a + H - 0x1c        # record base = name - 0x1c
        typ = struct.unpack_from('<I', mem, rec)[0]
        cnt = struct.unpack_from('<H', mem, rec + 0x44)[0]
        d = deg.get(rec, 0)
        type_hist[typ] += 1
        checked += 1
        if cnt != d:
            viol += 1
            if viol <= 6:
                print(f'  COUNT!=DEGREE {run}/{fname} {nm}: count={cnt} degree={d}')
        else:
            if typ < len(ram_cap) and d == ram_cap[typ]:
                eq += 1
print('table mismatches vs image:', table_mismatch, '/', len(todo))
print('stars checked:', checked, ' count!=degree:', viol, ' degree==cap:', eq)
print('type histogram:', dict(sorted(type_hist.items())))
