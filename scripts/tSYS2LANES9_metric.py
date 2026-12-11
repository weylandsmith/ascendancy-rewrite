#!/usr/bin/env python3
"""tSYS2LANES9_metric.py — the generator law reproduces 50/50 tutorial and
49/50 campaign head edges, edge-for-edge in pool (creation) order. The one
divergence: for Oslo(idx25) the sim picks Mukwonago d=218.411569, the vendor
picked Vega d=218.873133. Neither a cap skip nor an adjacency skip explains it
(Mukwonago's creation-count at Oslo's turn is 2, cap 4; no prior Oslo-Muk lane),
so the DISTANCE FUNCTION is the suspect.

Test metric hypotheses H against BOTH maps, scoring exact head-set equality and
exact creation-order equality over all 100 picks. A hypothesis must reproduce
100/100 to be the law; anything less is an honest negative.
"""
import os, sys, math, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tSYS2LANES9_sim as S

def load(run, fname):
    for fn, m, h in load_slots(run, idx=None):
        if os.path.basename(fn) == fname:
            return m, h
    return None, None
from r1_star_table import load_slots

MAPS = []
for label, run, f in (("campaign", "work/r1/bank-play-20261111", "49.sav"),
                      ("tutorial", "work/r1/bank-t273-tutorial645", "48.sav")):
    m, h = load(run, f)
    n, nl, recs, edges = S.read_map(m, h)
    MAPS.append((label, n, recs, edges[:n]))

print("=== raw deltas for the divergent pair (campaign Oslo)")
label, n, recs, head = MAPS[0]
name2idx = {v[4]: k for k, v in recs.items()}
O, M, V = name2idx["Oslo"], name2idx["Mukwonago"], name2idx["Vega"]
for nm, b in (("Mukwonago", M), ("Vega", V)):
    ax, ay, az = recs[O][1:4]; bx, by, bz = recs[b][1:4]
    dx, dy, dz = ax - bx, ay - by, az - bz
    f32 = lambda v: struct.unpack('<f', struct.pack('<f', v))[0]
    fdx, fdy, fdz = f32(dx), f32(dy), f32(dz)
    print(f"  Oslo->{nm:<10} dx={dx:>10.4f} dy={dy:>10.4f} dz={dz:>10.4f}  "
          f"d3={math.sqrt(dx*dx+dy*dy+dz*dz):.6f}  "
          f"d2(xy)={math.hypot(dx,dy):.6f}  "
          f"cheb={max(abs(dx),abs(dy),abs(dz)):.4f}  "
          f"man={abs(dx)+abs(dy)+abs(dz):.4f}  "
          f"f32d3={math.sqrt(f32(fdx*fdx)+fdy*fdy+fdz*fdz):.6f}")

def simulate(n, recs, cap, dist, tie_low=True):
    adj = [[False] * 100 for _ in range(100)]
    for i in range(n): adj[i][i] = True
    count = [0] * n
    out = []
    for A in range(n):
        if count[A] == cap[recs[A][0]]: continue
        best, bestd = -1, None
        for B in range(n):
            if adj[A][B]: continue
            if count[B] == cap[recs[B][0]]: continue
            d = dist(recs[A], recs[B])
            if bestd is None or (d < bestd if tie_low else d <= bestd):
                bestd, best = d, B
        if best < 0: continue
        adj[A][best] = adj[best][A] = True
        count[A] += 1; count[best] += 1
        out.append((A, best))
    return out

f32 = lambda v: struct.unpack('<f', struct.pack('<f', v))[0]
def d3(a, b):
    dx, dy, dz = a[1]-b[1], a[2]-b[2], a[3]-b[3]
    return S.rnd_nearest_even(math.sqrt(dx*dx + dy*dy + dz*dz))
def d3raw(a, b):
    dx, dy, dz = a[1]-b[1], a[2]-b[2], a[3]-b[3]
    return math.sqrt(dx*dx + dy*dy + dz*dz)
def d3f32(a, b):
    dx, dy, dz = f32(a[1]-b[1]), f32(a[2]-b[2]), f32(a[3]-b[3])
    return S.rnd_nearest_even(math.sqrt(dx*dx + dy*dy + dz*dz))
def d2(a, b):
    dx, dy = a[1]-b[1], a[2]-b[2]
    return S.rnd_nearest_even(math.sqrt(dx*dx + dy*dy))
def d2sq(a, b):
    dx, dy = a[1]-b[1], a[2]-b[2]
    return dx*dx + dy*dy
def d3sq(a, b):
    dx, dy, dz = a[1]-b[1], a[2]-b[2], a[3]-b[3]
    return dx*dx + dy*dy + dz*dz
def dman(a, b):
    return abs(a[1]-b[1]) + abs(a[2]-b[2]) + abs(a[3]-b[3])
def dman2(a, b):
    return abs(a[1]-b[1]) + abs(a[2]-b[2])
def dcheb(a, b):
    return max(abs(a[1]-b[1]), abs(a[2]-b[2]), abs(a[3]-b[3]))

def dtrunc(a, b):
    dx, dy, dz = a[1]-b[1], a[2]-b[2], a[3]-b[3]
    return math.trunc(math.sqrt(dx*dx + dy*dy + dz*dz))
def dtrunc_f32(a, b):
    dx, dy, dz = f32(a[1]-b[1]), f32(a[2]-b[2]), f32(a[3]-b[3])
    return math.trunc(math.sqrt(f32(dx*dx) + f32(dy*dy) + f32(dz*dz)))

HYP = {"d TRUNCATED (cw 0x1f RC=11)": (dtrunc, True),
       "d TRUNCATED ties->HIGH idx": (dtrunc, False),
       "d TRUNC f32-intermediate": (dtrunc_f32, True),
       "d3 rounded (previous guess)": (d3, True), "d3 raw": (d3raw, True),
       "d3 f32-rounded": (d3f32, True), "d2 xy rounded": (d2, True),
       "d2 xy raw": (d2sq, True), "d3 squared": (d3sq, True),
       "manhattan3": (dman, True), "manhattan2": (dman2, True),
       "chebyshev3": (dcheb, True),
       "d3 rounded ties->HIGH idx": (d3, False)}

print("\n=== metric hypotheses scored over both vendor maps (100 head picks)")
for name, (fn, tie) in sorted(HYP.items()):
    tot = okset = okorder = 0
    detail = []
    for label, n, recs, head in MAPS:
        sim = simulate(n, recs, S.CAP, fn, tie)
        real = [(a, b) for a, b in head]
        ok = sum(1 for e in sim if frozenset(e) in {frozenset(x) for x in real})
        tot += len(real)
        okset += ok
        okorder += sum(1 for x, y in zip(sim, real) if frozenset(x) == frozenset(y))
        detail.append(f"{label} {ok}/{len(real)} set, {okorder if label=='campaign' else ''}")
    print(f"  {name:<30} set {okset}/{tot}  order-prefix-per-map: " +
          " ".join(d for d in detail))
