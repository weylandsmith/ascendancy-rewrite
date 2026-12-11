#!/usr/bin/env python3
"""tSYS2LANES8_typecheck.py — is the vendor star-record +0x00 class index the
SAME taxonomy as starstat.txt TYPE_0..12 (the port's Star::type)?

Test: per UNIQUE map (dedupe by sorted star-name list), histogram the class
index [rec+0x00] and compare to the starstat percent column. Also per-class
observed max degree vs the cap table.
"""
import os, sys, glob, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

ROOT = "work/r1"
banks = sorted(glob.glob(os.path.join(ROOT, "bank-*")) + [os.path.join(ROOT, "dbg-t338-20261107-224027")])
POOL, CNT, STRIDE = 0x16147, 0x177d3, 0x27
img = open('work/ascend_restored.bin', 'rb').read()
CAP = [struct.unpack_from('<H', img, 0x88f76 + 2*i)[0] for i in range(13)]

def bank_saves(run):
    if not os.path.isdir(os.path.join(run, "save")):
        tmp = os.path.join(run, "save")
        try:
            os.mkdir(tmp)
            for f in sorted(os.listdir(run)):
                if f.endswith(".sav"):
                    os.symlink(os.path.abspath(os.path.join(run, f)), os.path.join(tmp, f))
        except OSError:
            return run, []
        run = tmp
    try:
        return run, load_slots(run, idx=None)
    except Exception:
        return run, []

maps = {}   # frozenset(names) -> (typemap, degmap)
for run in banks:
    run, slots = bank_saves(run)
    for fname, mem, H in slots:
        DS = 0x242000 + H
        try:
            n = struct.unpack_from('<H', mem, CNT + DS)[0]
            if not (1 <= n <= 200):
                continue
            names = find_star_names(mem, H)
            if len(names) < 20:
                continue
            recs = {a + H - 0x1c for a, nm in names}
            key = frozenset(nm for _, nm in names)
            if key in maps:
                continue
            deg = collections.Counter()
            for i in range(n):
                b = POOL + DS + i * STRIDE
                ea, eb = struct.unpack_from('<II', mem, b)
                for e in (ea, eb):
                    if e + H in recs:
                        deg[e + H] += 1
            types = {}
            for a, nm in names:
                rec = a + H - 0x1c
                types[nm] = (struct.unpack_from('<I', mem, rec)[0], deg.get(rec, 0))
            maps[key] = types
        except Exception:
            continue

print('unique maps:', len(maps))
hist = collections.Counter(); maxdeg = collections.defaultdict(int); nstars = 0
for types in maps.values():
    for nm, (t, d) in types.items():
        hist[t] += 1; maxdeg[t] = max(maxdeg[t], d); nstars += 1
print(f'stars across unique maps: {nstars}')
print('class  pct_observed  starstat_pct  cap  maxdeg_observed')
stat = [12.57,3.14,5.55,5.55,10.35,12.38,13.31,8.50,4.07,5.73,1.48,9.06,8.32]
for t in range(13):
    pct = 100.0 * hist[t] / nstars if nstars else 0
    print(f'  {t:2d}   {pct:6.2f}        {stat[t]:5.2f}      {CAP[t]}   {maxdeg[t]}')
