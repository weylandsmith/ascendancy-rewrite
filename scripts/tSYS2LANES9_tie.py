#!/usr/bin/env python3
"""tSYS2LANES9_tie.py — two questions about the single campaign mismatch.

Q1: is the head edge set STABLE across every save in a bank? If 41.sav (early)
    and 49.sav differ, the campaign map's head was modified during play and the
    sim should be scored against the EARLIEST save (the generator's own output).
Q2: for the mismatching star, what is the vendor's candidate ranking under the
    sim's rounded-distance law, and is the divergence a rounding tie?
"""
import os, sys, math, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tSYS2LANES9_sim as S

def load(run, fname):
    slots = load_slots(run, idx=None)
    for fn, m, h in slots:
        if os.path.basename(fn) == fname:
            return m, h
    return None, None

print("=== Q1: head-set stability across saves in each bank")
for label, run in (("campaign", "work/r1/bank-play-20261111"),
                   ("tutorial", "work/r1/bank-t273-tutorial645")):
    seen = {}
    for f in sorted(os.listdir(os.path.join(run, "save"))):
        if not f.endswith(".sav"):
            continue
        m, h = load(run, f)
        if m is None:
            continue
        n, nlanes, recs, edges = S.read_map(m, h)
        key = frozenset(frozenset(e) for e in edges[:n])
        seen.setdefault(key, []).append((f, n, nlanes))
    print(f"  {label}: {len(seen)} distinct head set(s) over "
          f"{sum(len(v) for v in seen.values())} saves")
    for i, (k, v) in enumerate(seen.items()):
        print(f"    set{i}: {len(k)} edges, saves {[x[0] for x in v][:12]}"
              f" lanes={[x[2] for x in v]}")
    if len(seen) > 1:
        ks = list(seen)
        d12 = sorted(k for k in ks[0] if k not in ks[1])
        d21 = sorted(k for k in ks[1] if k not in ks[0])
        nm = None
        for f, _, _ in seen[ks[0]]:
            m, h = load(run, f); n, nl, recs, edges = S.read_map(m, h); nm = recs; break
        for e in d12[:8]:
            a, b = tuple(e)
            print(f"      only in set0: {nm[a][4]}-{nm[b][4]}")
        for e in d21[:8]:
            a, b = tuple(e)
            print(f"      only in set1: {nm[a][4]}-{nm[b][4]}")

print("\n=== Q2: the campaign mismatch, star-by-star")
m, h = load("work/r1/bank-play-20261111", "49.sav")
n, nlanes, recs, edges = S.read_map(m, h)
head = edges[:n]
real_by_a = {}
for a, b in head:
    real_by_a.setdefault(a, []).append(b)

def dround(a, b):
    _, ax, ay, az, _, _ = recs[a]; _, bx, by, bz, _, _ = recs[b]
    d2 = (ax-bx)**2 + (ay-by)**2 + (az-bz)**2
    d = math.sqrt(d2)
    return d, S.rnd_nearest_even(d)

sim_edges, sim_count = S.simulate(n, recs, S.CAP)
sim_by_a = {a: b for a, b in sim_edges}

for a in range(n):
    sim_b = sim_by_a.get(a)
    real_b = real_by_a.get(a)
    real_set = set(real_b or [])
    if sim_b is not None and sim_b in real_set:
        continue
    cands = []
    for b in range(n):
        if b == a: continue
        d, dr = dround(a, b)
        cands.append((dr, d, b))
    cands.sort()
    print(f"  A={recs[a][4]}(idx{a},cls{recs[a][0]}) sim->{sim_b} real->{[recs[b][4] for b in (real_b or [])]}")
    for dr, d, b in cands[:6]:
        mark = ""
        if sim_b is not None and b == sim_b: mark += " <SIM"
        if b in real_set: mark += " <REAL"
        print(f"      idx{b:>2} {recs[b][4]:<12} cls{recs[b][0]:>2} d={d:.6f} round={dr}{mark}")
# also: is the reverse direction the law? (B picks A)
print("\n=== Q2b: does an earlier-index star already occupy the pair?")
for a in range(n):
    sim_b = sim_by_a.get(a)
    real_b = set(real_by_a.get(a) or [])
    if sim_b is None or sim_b in real_b:
        continue
    print(f"  mismatch A={recs[a][4]}(idx{a}) sim B={recs[sim_b][4]}(idx{sim_b}) real B={sorted(recs[b][4] for b in real_b)}")
    print(f"    sim picks of stars with idx <= max(a,B): "
          f"{[(recs[x][4], recs[y][4]) for x,y in sim_edges if x <= max(a,sim_b)][:40]}")
