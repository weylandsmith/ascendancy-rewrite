#!/usr/bin/env python3
"""tSYS2LANES11_dense.py — replay the connector-pass law + C1..C4 mutation
battery on the DENSE maps (n=75/100) the 61-name cap had hidden.

F1b census classified 10 layouts as 'experiment' saves because NSTAR !=
enumerated name count under find_star_names' k>60 cap. Uncapped enumeration
(r1_star_table constants, cap raised to 200) reads 100 VALID records (idx==k,
cls<13, |xyz|<5000) in those saves — the grid is 100 wide there. n for the
pass = NSTAR when NSTAR <= grid_count (the generator activates the first
NSTAR records; verify by checking lane endpoints never reference idx >= NSTAR
when NSTAR < grid... measured below, not assumed).
"""
import os, sys, struct, zipfile, re, collections, hashlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import importlib.util
spec = importlib.util.spec_from_file_location(
    "sim10", os.path.join(os.path.dirname(os.path.abspath(__file__)),
                          "tSYS2LANES10_sim.py"))
S = importlib.util.module_from_spec(spec)
spec.loader.exec_module(S)
from r1_star_table import (build_anchors, find_base, PAY, NAME_ANCHOR_HINT,
                           STRIDE_S, SNAME_RE)

pay = open('work/ascend_restored.bin', 'rb').read()
anch = build_anchors(pay)
NSTAR, NLANE, POOL, STRIDE, DS0 = 0x16145, 0x177d3, 0x16147, 0x27, 0x242000


def names_uncapped(mem, H, cap=200):
    best = []
    for delta in range(0x21):
        for sign in (-1, 1):
            cand = NAME_ANCHOR_HINT + sign * delta
            names = []
            k = 0
            while True:
                q = cand + k * STRIDE_S + H
                m = re.match(SNAME_RE, mem[q:q + 18])
                if not m:
                    break
                names.append((cand + k * STRIDE_S, m.group()[:-1].decode()))
                k += 1
                if k > cap:
                    break
            if len(names) > len(best):
                best = names
    return best


def load_dense(p):
    mem = zipfile.ZipFile(p).read('Memory')
    v, _ = find_base(mem, anch)
    if not v:
        return None
    H = v.most_common(1)[0][0] - 0x1BF450
    DS = DS0 + H
    n_ctr = struct.unpack_from('<H', mem, NSTAR + DS)[0]
    names = names_uncapped(mem, H)
    recs = {}
    for k, (a, nm) in enumerate(names):
        rec = a + H - 0x1c
        idx = struct.unpack_from('<I', mem, rec + 4)[0]
        cls = struct.unpack_from('<I', mem, rec)[0]
        x, y, z = struct.unpack_from('<3f', mem, rec + 8)
        if idx != k or cls >= 13 or max(abs(x), abs(y), abs(z)) >= 5000:
            return None
        recs[idx] = (cls, float(x), float(y), float(z), nm, rec)
    nlanes = struct.unpack_from('<H', mem, NLANE + DS)[0]
    byaddr = {v[5]: k for k, v in recs.items()}
    head, tail, dropped, oob = [], [], 0, 0
    for i in range(nlanes):
        b = POOL + DS + i * STRIDE
        ea, eb = struct.unpack_from('<II', mem, b)
        ra, rb = ea + H, eb + H
        if ra not in byaddr or rb not in byaddr or ra == rb:
            dropped += 1
            continue
        ia, ib = byaddr[ra], byaddr[rb]
        if ia >= n_ctr or ib >= n_ctr:
            oob += 1
        (tail if mem[b + 0x23] & 1 else head).append((ia, ib))
    return dict(p=p, n=n_ctr, grid=len(recs), nlanes=nlanes, head=head,
                tail=tail, dropped=dropped, oob=oob, recs=recs)


def canon(edges):
    return sorted(frozenset((a, b)) for a, b in edges)


sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tSYS2LANES11_replay as R   # reuse make_sim

DENSE = []
seen = set()
for d in sorted({os.path.dirname(p) for p in
                 __import__('glob').glob('work/**/*.sav', recursive=True)}):
    for p in sorted(__import__('glob').glob(os.path.join(d, '*.sav')))[:2]:
        try:
            r = load_dense(p)
        except Exception:
            continue
        if not r or r['n'] <= 50:
            continue
        lay = tuple(sorted((round(v[1], 4), round(v[2], 4), round(v[3], 4), v[0])
                           for v in r['recs'].values()))
        h = hashlib.sha1(repr(lay).encode()).hexdigest()[:12]
        if h in seen:
            continue
        seen.add(h)
        DENSE.append((h, r))

print(f"dense layouts found: {len(DENSE)}")
tot_fire = collections.Counter()
for h, r in DENSE:
    n, recs = r['n'], r['recs']
    pos = {k: v[1:4] for k, v in recs.items()}
    cls = {k: v[0] for k, v in recs.items()}
    stats = collections.Counter()
    base = R.make_sim(set(), stats)
    sim_tail, passes = base(n, pos, cls, r['head'])
    set_eq = canon(sim_tail) == canon(r['tail'])
    ord_eq = [tuple(e) for e in sim_tail] == [tuple(e) for e in r['tail']]
    mut = {}
    if set_eq:
        for cl in ("C1", "C2", "C3", "C4"):
            st2 = collections.Counter()
            t2, _ = R.make_sim({cl}, st2)(n, pos, cls, r['head'])
            mut[cl] = "breaks" if canon(t2) != canon(r['tail']) else "same"
    tot_fire.update(stats)
    print(f"{h} n={n} grid={r['grid']} lanes={r['nlanes']} "
          f"head={len(r['head'])} tail={len(r['tail'])} dropped={r['dropped']} "
          f"oob_endpoints={r['oob']} {'SET-OK' if set_eq else 'MISMATCH'} "
          f"order={'ok' if ord_eq else 'differs'} K={len(passes)} "
          f"fires={dict(stats)} mut={mut}")
print("total fires:", dict(tot_fire))
