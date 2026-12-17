#!/usr/bin/env python3
"""t631-R3 step 6: windows.txt census — every record with a TEXTITEM, all TYPE
values, all STATE values. Question: does the vendor's window system even have
a bottom-button row primitive, and does any record live in the design screen's
bottom band (guest y 430..472)?"""
import re
from collections import Counter

p = '/home/hrethric/projects/ascendancy/extracted/ascend00/windows.txt'
txt = open(p, errors='replace').read().replace('\r\n', '\n')
lines = txt.split('\n')
recs = []; cur = {}; start = None
for i, ln in enumerate(lines):
    if ln.strip() == '':
        if cur:
            recs.append((start, cur)); cur = {}; start = None
        continue
    m = re.match(r'^([A-Z][A-Z0-9]*)\s+(.*)$', ln)
    if m:
        if start is None:
            start = i + 1
        cur[m.group(1)] = m.group(2).strip()
if cur:
    recs.append((start, cur))
print('total records', len(recs))
print('--- records with TEXTITEM ---')
for ln, r in recs:
    if 'TEXTITEM' in r:
        print(ln, r.get('TYPE'), r.get('NAME'), r.get('PARENT'), r.get('STATE'),
              r.get('X0'), r.get('Y0'), r.get('X1'), r.get('Y1'),
              'MSG', r.get('SENDMESSAGE'), 'TEXTITEM', repr(r.get('TEXTITEM')))
print('--- TYPE census ---')
print(Counter(r.get('TYPE') for _, r in recs))
print('--- STATE census ---')
print(Counter(r.get('STATE') for _, r in recs))
print('--- records whose Y1 >= 430 (bottom band candidates) ---')
for ln, r in recs:
    try:
        y1 = int(r.get('Y1', '0'))
    except ValueError:
        continue
    if y1 >= 430:
        print(ln, r.get('TYPE'), r.get('NAME'), r.get('PARENT'), r.get('STATE'),
              r.get('X0'), r.get('Y0'), r.get('X1'), y1, 'MSG', r.get('SENDMESSAGE'))
