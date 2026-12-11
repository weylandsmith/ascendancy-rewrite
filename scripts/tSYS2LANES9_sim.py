#!/usr/bin/env python3
"""tSYS2LANES9_sim.py — SIMULATE the vendor lane generator 0x23e00 and compare
its head-edge set against the two unique vendor maps in the bank corpus.

STATIC LAW UNDER TEST (work/r331_disasm.txt 0x23e00..0x24015, read this iter;
docs/re/_wip_tSYS2LANES9.md F1):

  ADJ = 100x100 byte matrix at game+0x32ddb (row stride 100); memset 0 at
  0x23e1b; diagonal pre-set to 1 at 0x23e3a (a star is never its own partner).
  for A in 0..n-1:                                  (0x23e69 outer loop)
      if count[A] == cap[class[A]]: continue         (0x23e92/0x23e96/0x23e9e)
      best = -1; bestd = 5000                        (0x23ea0/0x23eb7)
      for B in 0..n-1:                               (0x23ee6/0x23ef4)
          if ADJ[A][B]: continue                     (0x23f04)
          if count[B] == cap[class[B]]: continue     (0x23f15/0x23f1b)
          d = int_round(sqrt(dx^2+dy^2+dz^2))        (0x23f3b..0x23fb2;
               0x76e08 = frndint with cw high byte 0x1f -> rounding mode 00 =
               round-to-nearest-even, then fistp)
          if bestd > d:  bestd = d; best = B         (0x23fba STRICT: first
               lowest-index B wins ties; d >= 5000 never accepted)
      if best == -1: continue                        (0x23fd5)
      allocate A-best via 0x21ad8 -> 0x24834: refuses if ADJ[A][best] already
          set (0x2488b) or the 148-lane pool is full (0x2485f), else sets
          ADJ both ways (0x248db / 0x248fc) and INCs count[A], count[best]
          (0x21b77/0x21b85).

KEY LAW (tSYS2LANES8_measure4, 643 saves / 32150 stars, 0 violations): star
record = lane endpoint + H; record base = star NAME + H - 0x1c; class = u32
rec+0x00; star index = u32 rec+0x04 (name-0x18); position f32 x,y,z =
rec+0x8/0xc/0x10 (name-0x14); lane count = u16 rec+0x44; lane pool records
stride 0x27 at DS+0x16147 holding two u32 endpoints; head lanes are the FIRST
n_stars pool records (flag == index >= n_stars, tSYS2LANES5/6 law).
"""
import os, sys, glob, math, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

DS_BASE = 0x242000
# game base in save-mem = DS + 0x12e10 (DS+0x16147 == game+0x3337 = lane pool,
# tSYS2LANES8 F3). So [game+0x3335] (star count) = DS+0x16145 and
# [game+0x49c3] (lane count) = DS+0x177d3.
NSTAR, NLANE, POOL, STRIDE = 0x16145, 0x177d3, 0x16147, 0x27
img = open('work/ascend_restored.bin', 'rb').read()
CAP = [struct.unpack_from('<H', img, 0x88f76 + 2 * i)[0] for i in range(16)]

TARGETS = [("campaign", "work/r1/bank-play-20261111/49.sav"),
           ("tutorial", "work/r1/bank-t273-tutorial645/48.sav")]


def read_map(mem, H):
    """-> (n_stars, {idx: (class, x, y, z, name, rec)}, head_edges, tail_edges)"""
    DS = DS_BASE + H
    nlanes = struct.unpack_from('<H', mem, NLANE + DS)[0]
    names = find_star_names(mem, H)
    recs = {}
    for a, nm in names:
        rec = a + H - 0x1c
        idx = struct.unpack_from('<I', mem, rec + 0x04)[0]
        cls = struct.unpack_from('<I', mem, rec + 0x00)[0]
        x, y, z = struct.unpack_from('<3f', mem, rec + 0x08)
        recs[idx] = (cls, x, y, z, nm, rec)
    n = struct.unpack_from('<H', mem, NSTAR + DS)[0]
    byaddr = {v[5]: k for k, v in recs.items()}   # record addr -> star index
    edges = []
    for i in range(nlanes):
        b = POOL + DS + i * STRIDE
        ea, eb = struct.unpack_from('<II', mem, b)
        ra, rb = ea + H, eb + H
        if ra in byaddr and rb in byaddr and ra != rb:
            edges.append((byaddr[ra], byaddr[rb]))
    return n, nlanes, recs, edges


def rnd_nearest_even(x):
    """THE VENDOR'S ROUNDING: 0x76e08 does fnstcw / push / mov BYTE [esp+0x1],
    0x1f / fldcw / frndint, so control-word bits 8..11 = 0b1111 -> PC=11
    (extended precision) and RC=0b11 = TRUNCATE TOWARD ZERO, then 0x23fb2
    fistp. MEASURED load-bearing (scripts/tSYS2LANES9_metric.py): truncation
    reproduces 50/50 head edges on BOTH vendor maps; round-to-nearest-even or
    a raw-float comparison reproduces only 49/50 on the campaign map, because
    Oslo's two nearest candidates 218.411569 / 218.873133 truncate to a
    218/218 tie that the strict `jle` at 0x23fbc breaks toward the lower star
    index (Vega), which is what the vendor's save contains."""
    return int(x)   # C-style truncation toward zero (distances are >= 0)


def simulate(n, recs, cap):
    """The vendor generator 0x23e00, transcribed. Returns head edge set."""
    adj = [[False] * 100 for _ in range(100)]
    for i in range(n):
        adj[i][i] = True                      # 0x23e3a diagonal
    count = [0] * n
    edges = []
    for A in range(n):                        # 0x23e69
        clsA = recs[A][0]
        if count[A] == cap[clsA]:             # 0x23e96
            continue
        bestd, best = 5000, -1                # 0x23ea0 / 0x23eb7
        _, ax, ay, az, _, _ = recs[A]
        for B in range(n):                    # 0x23ef4
            if adj[A][B]:                     # 0x23f04
                continue
            if count[B] == cap[recs[B][0]]:   # 0x23f1b
                continue
            _, bx, by, bz, _, _ = recs[B]
            d2 = (ax - bx) ** 2 + (ay - by) ** 2 + (az - bz) ** 2
            d = rnd_nearest_even(math.sqrt(d2))
            if bestd > d:                     # 0x23fba strict
                bestd, best = d, B
        if best < 0:                          # 0x23fd5
            continue
        if adj[A][best] or adj[best][A]:      # 0x2488b
            continue
        adj[A][best] = adj[best][A] = True    # 0x248db / 0x248fc
        count[A] += 1
        count[best] += 1                      # 0x21b77 / 0x21b85
        edges.append((A, best))
    return edges, count


def comps(n, edges):
    par = list(range(n))
    def f(x):
        while par[x] != x:
            par[x] = par[par[x]]; x = par[x]
        return x
    for a, b in edges:
        ra, rb = f(a), f(b)
        if ra != rb:
            par[ra] = rb
    return len({f(i) for i in range(n)})


def canon(edges):
    return sorted(frozenset((a, b)) for a, b in edges)


def main():
    ok_all = True
    for label, path in TARGETS:
        run = os.path.dirname(path)
        slots = load_slots(run, idx=None)
        fname = os.path.basename(path)
        mem = H = None
        for fn, m, h in slots:
            if os.path.basename(fn) == fname or fn == fname:
                mem, H = m, h
                break
        if mem is None:
            print(f"{label}: SAVE {fname} NOT FOUND in {run} ({len(slots)} slots)")
            continue
        n, nlanes, recs, edges = read_map(mem, H)
        head = edges[:n]
        tail = edges[n:]
        print(f"\n=== {label} {fname}: n_stars={n} lanes={nlanes} resolved={len(edges)} head={len(head)} tail={len(tail)}")
        print(f"    star idx contiguous 0..n-1: {sorted(recs) == list(range(n))} (n_recs={len(recs)})")
        print(f"    classes seen: {sorted(collections.Counter(v[0] for v in recs.values()).items())}")
        sim, count = simulate(n, recs, CAP)
        print(f"    SIM head lanes={len(sim)} components={comps(n, sim)}  "
              f"REAL head components={comps(n, head)}")
        S, R = canon(sim), canon(head)
        inter = sum(1 for e in S if e in R)
        print(f"    SET EQUALITY: sim={len(S)} real={len(R)} intersection={inter} "
              f"-> {'EXACT MATCH' if S == R else 'MISMATCH'}")
        if S != R:
            only_sim = [e for e in S if e not in set(R)]
            only_real = [e for e in R if e not in set(S)]
            def dist(e):
                a, b = tuple(e)
                _, ax, ay, az, _, _ = recs[a]; _, bx, by, bz, _, _ = recs[b]
                return rnd_nearest_even(math.sqrt((ax-bx)**2 + (ay-by)**2 + (az-bz)**2))
            for e in only_sim[:12]:
                a, b = tuple(e)
                print(f"      SIM  {recs[a][4]:<12} cls{recs[a][0]:>2} -> {recs[b][4]:<12} cls{recs[b][0]:>2} d={dist(e)} cntA={count[a]} cntB={count[b]}")
            for e in only_real[:12]:
                a, b = tuple(e)
                print(f"      REAL {recs[a][4]:<12} cls{recs[a][0]:>2} -> {recs[b][4]:<12} cls{recs[b][0]:>2} d={dist(e)}")
        # degree profile of the real head vs sim
        rd = collections.Counter(); sd = collections.Counter()
        for a, b in head: rd[a] += 1; rd[b] += 1
        for a, b in sim: sd[a] += 1; sd[b] += 1
        print(f"    real head degree hist {sorted(collections.Counter(rd.values()).items())} "
              f"sim {sorted(collections.Counter(sd.values()).items())}")
        if S != R:
            ok_all = False

    print("\nRESULT:", "LAW REPRODUCES BOTH VENDOR MAPS EXACTLY" if ok_all else "LAW DOES NOT REPRODUCE")


if __name__ == '__main__':
    main()
