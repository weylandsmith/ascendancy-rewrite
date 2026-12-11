#!/usr/bin/env python3
"""tSYS2LANES11_distinct.py — STEP 1 of tSYS2LANES-11: COUNT DISTINCT MAPS.

The task gate: if the 643-save bank is one campaign saved N times (fewer than
~10 distinct star layouts), the connector-pass witness is NOT independent and
the whole replay task is worthless.  Hash each save's star layout as the
sorted (x,y,z,class) tuple and count distinct hashes.

Read-only over work/r1/bank-*/ and work/r1/dbg-* using the same loader +
record key law as tSYS2LANES8_measure3.py (rec = name_addr + H - 0x1c;
idx rec+0x04, class rec+0x00, pos f32 rec+0x08/0x0c/0x10).
"""
import os, sys, glob, struct, hashlib, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

ROOT = "work/r1"
banks = sorted(glob.glob(os.path.join(ROOT, "bank-*"))
               + glob.glob(os.path.join(ROOT, "dbg-t338-*")))
POOL, NSTAR, STRIDE = 0x16147, 0x16145, 0x27
DS_BASE = 0x242000


def bank_saves(run):
    if not os.path.isdir(os.path.join(run, "save")):
        tmp = os.path.join(run, "save")
        try:
            os.mkdir(tmp)
            for f in sorted(os.listdir(run)):
                if f.endswith(".sav"):
                    os.symlink(os.path.abspath(os.path.join(run, f)),
                               os.path.join(tmp, f))
        except OSError:
            return run, []
        run = tmp
    try:
        return run, load_slots(run, idx=None)
    except Exception:
        return run, []


layout_map = collections.defaultdict(list)   # hash -> [(bank, file)]
n_saves = 0
n_skip = 0
for run in banks:
    run, slots = bank_saves(run)
    bank = os.path.basename(os.path.dirname(run)) if os.path.basename(run) == "save" else os.path.basename(run)
    for fname, mem, H in slots:
        DS = DS_BASE + H
        try:
            n = struct.unpack_from('<H', mem, NSTAR + DS)[0]
            if not (1 <= n <= 200):
                n_skip += 1
                continue
            names = find_star_names(mem, H)
            if len(names) < 10:
                n_skip += 1
                continue
            lay = []
            for a, nm in names:
                rec = a + H - 0x1c
                cls, x, y, z = struct.unpack_from('<I3f', mem, rec)
                lay.append((round(x, 4), round(y, 4), round(z, 4), cls))
            h = hashlib.sha1(repr(sorted(lay)).encode()).hexdigest()[:12]
            layout_map[h].append((bank, fname, n, len(names)))
            n_saves += 1
        except Exception as e:
            n_skip += 1

print(f"saves read: {n_saves}   skipped: {n_skip}")
print(f"DISTINCT STAR LAYOUTS: {len(layout_map)}")
for h, members in sorted(layout_map.items(), key=lambda kv: -len(kv[1])):
    banks_in = collections.Counter(b for b, f, n, k in members)
    ns = sorted({n for _, _, n, _ in members})
    print(f"  {h}: {len(members):>4} saves, n_stars {ns[:4]}{'...' if len(ns)>4 else ''}, "
          f"{len(banks_in)} banks: {sorted(banks_in)[:6]}{'...' if len(banks_in)>6 else ''}")
