#!/usr/bin/env python3
"""tSYS2LANES9_tail.py — the vendor HEAD graph's component structure and the
TAIL's redundancy, measured with the corrected key (record = endpoint + H), and
compared against what the transcribed generator reproduces.

Why: tSYS2LANES6 F4 reported "head graph 7 components, tail 8 connectors,
0/8 redundant" — which is arithmetically impossible (merging 7 components to 1
needs 6 edges, so 8 tail edges must contain 2 cycle-closers). tSYS2LANES8 F4
said the component/redundancy numbers SURVIVED the key fix because relabelling
is an isomorphism; the arithmetic was never rechecked. This measures both
numbers cleanly and reports the sim's own component count alongside.
"""
import os, sys, math
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import importlib.util
spec = importlib.util.spec_from_file_location("sim9", os.path.join(
    os.path.dirname(os.path.abspath(__file__)), "tSYS2LANES9_sim.py"))
S = importlib.util.module_from_spec(spec); spec.loader.exec_module(S)
from r1_star_table import load_slots


def comps(n, edges):
    par = list(range(n))
    def f(x):
        while par[x] != x:
            par[x] = par[par[x]]; x = par[x]
        return x
    merged = 0
    for a, b in edges:
        ra, rb = f(a), f(b)
        if ra != rb:
            par[ra] = rb; merged += 1
    return len({f(i) for i in range(n)}), merged


def load(run, fname):
    for fn, m, h in load_slots(run, idx=None):
        if os.path.basename(fn) == fname:
            return m, h
    return None, None


def dtrunc(a, b):
    dx, dy, dz = a[1]-b[1], a[2]-b[2], a[3]-b[3]
    return int(math.sqrt(dx*dx + dy*dy + dz*dz))


for label, run, f in (("campaign", "work/r1/bank-play-20261111", "49.sav"),
                      ("tutorial", "work/r1/bank-t273-tutorial645", "48.sav")):
    m, h = load(run, f)
    n, nlanes, recs, edges = S.read_map(m, h)
    head, tail = edges[:n], edges[n:]
    hc, hm = comps(n, head)
    tc, tm = comps(n, head + tail)
    print(f"\n=== {label}: n={n} lanes={nlanes} head={len(head)} tail={len(tail)}")
    print(f"  head: {hc} components, {hm} of {len(head)} head edges are merge-edges"
          f" -> {len(head)-hm} head cycles")
    print(f"  head+tail: {tc} components, {tm-hm} of {len(tail)} tail edges are"
          f" merge-edges -> {len(tail)-(tm-hm)} tail cycles (redundant)")
    # isolated stars in the head graph
    deg = [0]*n
    for a, b in head:
        deg[a] += 1; deg[b] += 1
    iso = [recs[i][4] for i in range(n) if deg[i] == 0]
    print(f"  head-degree hist: {sorted(__import__('collections').Counter(deg).items())}")
    print(f"  head-isolated stars ({len(iso)}): {iso}")
    # what the transcribed generator reproduces
    sim, count = S.simulate(n, recs, S.CAP)
    sc, sm = comps(n, sim)
    print(f"  SIM head: {len(sim)} edges, {sc} components, {len(sim)-sm} cycles"
          f"  -> {'MATCH' if sc == hc and len(sim) == len(head) else 'differs'}")
    simset = {frozenset(e) for e in sim}
    print(f"  SIM/REAL head set equality: "
          f"{'EXACT' if simset == {frozenset(e) for e in head} else 'NO'}")
    # degree of the sim vs real
    sdeg = [0]*n
    for a, b in sim:
        sdeg[a] += 1; sdeg[b] += 1
    print(f"  sim head-degree hist: {sorted(__import__('collections').Counter(sdeg).items())}")
    print(f"  stars at cap at end (real): "
          f"{sum(1 for i in range(n) if deg[i] == S.CAP[recs[i][0]])}"
          f" / sim: {sum(1 for i in range(n) if sdeg[i] == S.CAP[recs[i][0]])}")
