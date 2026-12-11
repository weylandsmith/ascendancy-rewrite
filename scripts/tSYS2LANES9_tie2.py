#!/usr/bin/env python3
"""tSYS2LANES9_tie2.py — why does the campaign map pick Vega (d=218.87) over
Mukwonago (d=218.41) for Oslo? Two hypotheses:
  H1 POSITIONS DRIFT: the save's star positions are not the generator's
     positions (map post-processing / orbital drift), so the near-tie flipped.
  H2 CAP SATURATION: Mukwonago was already at cap[class] when Oslo's turn
     came, so the vendor skipped it.
Also H3: the vendor's A-loop order is not the save's record index order.
"""
import os, sys, math, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tSYS2LANES9_sim as S
from r1_star_table import load_slots

def load(run, fname):
    for fn, m, h in load_slots(run, idx=None):
        if os.path.basename(fn) == fname:
            return m, h
    return None, None

RUN = "work/r1/bank-play-20261111"
files = sorted(f for f in os.listdir(os.path.join(RUN, "save")) if f.endswith(".sav"))

print("=== H1: star position stability across saves (campaign bank)")
first = None
drift = collections.Counter()
for f in files:
    m, h = load(RUN, f)
    n, nl, recs, edges = S.read_map(m, h)
    key = tuple((i, recs[i][1], recs[i][2], recs[i][3], recs[i][0]) for i in sorted(recs))
    if first is None:
        first = key; firstf = f
    else:
        drift[key == first] += 1
print(f"  {len(files)} saves; identical (idx,x,y,z,class) vs {firstf}: "
      f"equal={drift[True]} differing={drift[False]}")
# quantify max drift if any
maxd = 0.0
for f in files:
    m, h = load(RUN, f)
    n, nl, recs, edges = S.read_map(m, h)
    for i in sorted(recs):
        a = first[i]; b = (i, recs[i][1], recs[i][2], recs[i][3], recs[i][0])
        if a != b:
            d = math.dist(a[1:4], b[1:4]); maxd = max(maxd, d)
print(f"  max position drift across bank: {maxd}")

print("\n=== H2: Mukwonago's real creation-count at Oslo's turn")
m, h = load(RUN, "49.sav")
n, nl, recs, edges = S.read_map(m, h)
head = edges[:n]
name2idx = {v[4]: k for k, v in recs.items()}
OSLO, MUK = name2idx["Oslo"], name2idx["Mukwonago"]
print(f"  Oslo idx={OSLO} cls={recs[OSLO][0]}  Mukwonago idx={MUK} cls={recs[MUK][0]} cap={S.CAP[recs[MUK][0]]}")
# head edges grouped by pool order (creation order) with their source index
print(f"  head pool order (first 30): {[(recs[a][4], recs[b][4]) for a,b in head[:30]]}")
inc = collections.Counter()
for k, (a, b) in enumerate(head):
    inc[MUK] += 0
    if a == MUK or b == MUK:
        print(f"    pool#{k:>2} {recs[a][4]}-{recs[b][4]}  (A={a})")
cnt_before = sum(1 for k, (a, b) in enumerate(head)
                 if (a == MUK or b == MUK) and a < OSLO)
print(f"  Mukwonago degree contributed by head edges with source idx < {OSLO}: {cnt_before}"
      f"  (cap {S.CAP[recs[MUK][0]]})")

print("\n=== H2b: is the pool order == creation order? check head/tail split law")
print(f"  n_stars={n} lanes={nl} head={len(head)} tail={len(edges)-n}")
tail = edges[n:]
print(f"  tail edges: {[(recs[a][4], recs[b][4]) for a, b in tail]}")
# does every head edge's first endpoint appear exactly once as first endpoint?
firsts = collections.Counter(a for a, b in head)
print(f"  distinct first-endpoints in head: {len(firsts)} of {len(head)} edges; "
      f"max times as first: {max(firsts.values())}")
missing = [recs[i][4] for i in range(n) if i not in firsts]
extra = {recs[a][4]: c for a, c in firsts.items() if c > 1}
print(f"  stars never a first-endpoint: {missing}")
print(f"  stars appearing >1 as first-endpoint: {extra}")
