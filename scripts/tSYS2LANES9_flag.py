#!/usr/bin/env python3
"""tSYS2LANES9_flag.py — is the vendor's CONNECTOR tail redundancy-free?

tSYS2LANES6 F4 / the port's connector pass both assume the flagged tail is
exactly the MERGE set ("0/8 and 0/6 redundant"). tSYS2LANES9_tail.py's graph
arithmetic says otherwise: the campaign head has 6 components (needs 5 merges)
but the tail has 8 edges, and the tutorial head has 6 components but the tail
has 6. Read the flag byte itself (lane+0x23 bit0, tSYS2LANES5/6 law) and count
redundant tail edges directly, per map.
"""
import os, sys, importlib.util
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
spec = importlib.util.spec_from_file_location("sim9", os.path.join(
    os.path.dirname(os.path.abspath(__file__)), "tSYS2LANES9_sim.py"))
S = importlib.util.module_from_spec(spec); spec.loader.exec_module(S)
from r1_star_table import load_slots

DS_BASE, POOL, STRIDE = 0x242000, 0x16147, 0x27


def load(run, fname):
    for fn, m, h in load_slots(run, idx=None):
        if os.path.basename(fn) == fname:
            return m, h
    return None, None


for label, run, f in (("campaign", "work/r1/bank-play-20261111", "49.sav"),
                      ("tutorial", "work/r1/bank-t273-tutorial645", "48.sav")):
    m, h = load(run, f)
    n, nlanes, recs, edges = S.read_map(m, h)
    DS = DS_BASE + h
    flags = []
    for i in range(nlanes):
        b = POOL + DS + i * STRIDE
        flags.append(m[b + 0x23] & 1)
    print(f"\n=== {label}: n={n} lanes={nlanes}")
    print(f"  flag byte lane+0x23 bit0 per lane index: {flags}")
    print(f"  flagged indices: {[i for i, v in enumerate(flags) if v]}")
    print(f"  law 'flag == (index >= n_stars)' holds: "
          f"{all(v == (1 if i >= n else 0) for i, v in enumerate(flags))}")
    # redundancy of the flagged set alone, over the head graph
    par = list(range(n))
    def find(x):
        while par[x] != x:
            par[x] = par[par[x]]; x = par[x]
        return x
    for a, b in edges[:n]:
        ra, rb = find(a), find(b)
        if ra != rb: par[ra] = rb
    comps0 = len({find(i) for i in range(n)})
    merges = reds = 0
    red_edges = []
    for i in range(n, nlanes):
        a, b = edges[i]
        ra, rb = find(a), find(b)
        if ra != rb:
            par[ra] = rb; merges += 1
        else:
            reds += 1
            red_edges.append((recs[a][4], recs[b][4]))
    print(f"  head components {comps0}; tail edges {nlanes-n}: {merges} merges, "
          f"{reds} REDUNDANT (cycle-closing)")
    print(f"  redundant tail edges: {red_edges}")
