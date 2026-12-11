#!/usr/bin/env python3
"""tSYS2LANES11_replay.py — steps (2)-(5) of tSYS2LANES-11 over the WHOLE-TREE
distinct-layout set (F1b: 41 distinct layouts, not the 2 the bank-* dirs hold).

For each distinct star layout, take one representative save, split its lane
pool into HEAD (lane+0x23 bit0 == 0) and TAIL (flag set), replay the tSYS2LANES-10
connector pass (scripts/tSYS2LANES10_sim.simulate_connector, reused verbatim)
on the head edges, and compare against the actual tail as a SET and in CREATION
ORDER. Then run the mutation battery for the four unwitnessed clauses:

  C1 target tie first->last wins   (0x247a4 jge flip)
  C2 hub-group tie first->last wins (0x2468x flip)
  C3 remove the 0x246e4 already-adjacent skip
  C4 round-to-nearest instead of TRUNC on the tail distance metric

A clause is MEASURED iff flipping it breaks at least one layout whose BASELINE
reproduces exactly. Instrumentation also counts how often each clause FIRES in
the baseline (a clause that never fires cannot be discriminated, even in
principle). Saves whose head/tail split or lane counts look player-edited are
classified, not fitted.
"""
import os, sys, glob, struct, hashlib, collections, zipfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import importlib.util
spec = importlib.util.spec_from_file_location(
    "sim10", os.path.join(os.path.dirname(os.path.abspath(__file__)),
                          "tSYS2LANES10_sim.py"))
S = importlib.util.module_from_spec(spec)
spec.loader.exec_module(S)                     # reuse read_map, groups_of, dist
from r1_star_table import find_star_names, build_anchors, find_base, PAY

NSTAR, NLANE, POOL, STRIDE = 0x16145, 0x177d3, 0x16147, 0x27
DS_BASE = 0x242000
pay = open('work/ascend_restored.bin', 'rb').read()
anch = build_anchors(pay)


def open_save(p):
    mem = zipfile.ZipFile(p).read("Memory")
    v, _ = find_base(mem, anch)
    if not v:
        return None, None
    return mem, v.most_common(1)[0][0] - 0x1BF450


def layout_hash(mem, H):
    DS = DS_BASE + H
    n = struct.unpack_from('<H', mem, NSTAR + DS)[0]
    if not (1 <= n <= 200):
        return None
    names = find_star_names(mem, H)
    if len(names) < 10:
        return None
    lay = []
    for a, nm in names:
        rec = a + H - 0x1c
        cls, x, y, z = struct.unpack_from('<I3f', mem, rec)
        lay.append((round(x, 4), round(y, 4), round(z, 4), cls))
    return hashlib.sha1(repr(sorted(lay)).encode()).hexdigest()[:12]


# ---------- instrumented simulator (mirrors sim10 with clause hooks) ----------
import math
import numpy as np

def make_sim(variant, stats):
    """variant: set of flipped clauses from {C1,C2,C3,C4}. stats: counters."""
    CAP = S.CAP

    def dist(src_pos, tgt_pos):
        dx = float(np.float32(np.float32(src_pos[0]) - np.float32(tgt_pos[0])))
        dy = float(np.float32(np.float32(src_pos[1]) - np.float32(tgt_pos[1])))
        dz = float(np.float32(np.float32(src_pos[2]) - np.float32(tgt_pos[2])))
        d2 = dx * dx + dy * dy + dz * dz
        if "C4" in variant:
            r = math.sqrt(d2)
            return int(math.floor(r + 0.5))          # round-half-up
        return int(math.sqrt(d2))                    # trunc (vendor RC=11)

    def simulate(n, pos, cls, head_edges):
        deg = [0] * n
        adj = [[False] * n for _ in range(n)]
        incident = [[] for _ in range(n)]
        for a, b in head_edges:
            adj[a][b] = adj[b][a] = True
            incident[a].append(b); incident[b].append(a)
            deg[a] += 1; deg[b] += 1
        tail = []
        passes = []
        count = 2
        while count > 1:
            groups, owner = S.groups_of(n, incident)
            count = len(groups)
            if count <= 1:
                break
            made = []
            for i in range(count):
                g = groups[i]
                best_slack, src = 0, None
                for m in g:
                    slack = CAP[cls[m]] - deg[m]
                    if slack > best_slack:
                        best_slack, src = slack, m
                if src is None:
                    # every member of group i saturated: the vendor's best-slack
                    # search (0x24532 best=0, strict >) finds no source. No
                    # witness for what the vendor does here; count and stop
                    # this layout's sim rather than invent behaviour.
                    stats["src_none"] += 1
                    made.append((None, None, 'ASSERT'))
                    break
                hub_g, hub_d = None, 99999
                for j in range(count):
                    if j == i:
                        continue
                    d = dist(pos[src], S.centroid(groups[j], pos))
                    if hub_g is not None and d == hub_d:
                        stats["hub_tie"] += 1
                    if d < hub_d or ("C2" in variant and d == hub_d):
                        hub_d, hub_g = d, j
                tgt, tgt_d = None, 99999
                for m in groups[hub_g]:
                    if adj[src][m]:
                        stats["adj_skip_fire"] += 1
                        if "C3" not in variant:
                            continue
                    d = dist(pos[src], pos[m])
                    if CAP[cls[m]] - deg[m] == 0:
                        continue
                    if tgt is not None and d == tgt_d:
                        stats["tgt_tie"] += 1
                    if d < tgt_d or ("C1" in variant and d == tgt_d):
                        tgt_d, tgt = d, m
                if src is None or hub_g is None or tgt is None:
                    made.append((src, tgt, 'ASSERT'))
                    continue
                adj[src][tgt] = adj[tgt][src] = True
                incident[src].append(tgt); incident[tgt].append(src)
                deg[src] += 1; deg[tgt] += 1
                made.append((src, tgt, hub_d))
            tail.extend((a, b) for a, b, _ in made)
            passes.append(count)
            if len(passes) >= 12:
                break
        return tail, passes
    return simulate


def canon(edges):
    return sorted(frozenset((a, b)) for a, b in edges)


def main():
    dirs = sorted({os.path.dirname(p) for p in glob.glob('work/**/*.sav', recursive=True)})
    reps = {}          # layout hash -> (dir, file, mem, H)
    seen_layout_dirs = collections.defaultdict(set)
    for d in dirs:
        for p in sorted(glob.glob(os.path.join(d, '*.sav')))[:2]:
            try:
                mem, H = open_save(p)
                if mem is None:
                    continue
                h = layout_hash(mem, H)
                if h is None:
                    continue
                seen_layout_dirs[h].add(d)
                if h not in reps:
                    reps[h] = (d, p, mem, H)
            except Exception:
                continue
    print(f"distinct layouts: {len(reps)}")

    results = []
    for h in sorted(reps):
        d, p, mem, H = reps[h]
        n, nlanes, recs, edges = S.read_map(mem, H)
        DS = DS_BASE + H
        n_counter = struct.unpack_from('<H', mem, NSTAR + DS)[0]
        # find_star_names caps enumeration at 61 names (r1_star_table k>60
        # break). Saves whose NSTAR counter != enumerated name count are the
        # r1size/r1dens star-count EXPERIMENT saves (counter 15..100 vs a
        # truncated name grid) — not clean mapgen witnesses; classify+skip.
        if n_counter != len(recs):
            print(f"{h if (h:=layout_hash(mem,H)) else '?'} SKIP experiment/"
                  f"truncated save {d}: NSTAR={n_counter} names={len(recs)}")
            continue
        flags = [mem[POOL + DS + i * STRIDE + 0x23] & 1 for i in range(nlanes)]
        # split by POOL index (read_map drops phantom-endpoint lanes, so
        # slicing its filtered list by a pool-index boundary would mis-split)
        byaddr = {v[5]: k for k, v in recs.items()}
        head, tail, dropped = [], [], 0
        for i in range(nlanes):
            b = POOL + DS + i * STRIDE
            ea, eb = struct.unpack_from('<II', mem, b)
            ra, rb = ea + H, eb + H
            if ra not in byaddr or rb not in byaddr or ra == rb:
                dropped += 1
                continue
            e = (byaddr[ra], byaddr[rb])
            (tail if flags[i] else head).append(e)
        head_end = len(head)
        # flag_ok: flagged lanes are exactly a contiguous TRAILING block of the pool
        flag_ok = ([i for i, f in enumerate(flags) if f] ==
                   list(range(nlanes - len(tail), nlanes)))
        # r1size/r1dens experiment saves carry an NSTAR counter that disagrees
        # with the allocated star records (e.g. counter 75, 61 records). The
        # pass loops over ALLOCATED stars (the group builder floods the record
        # table), so use the record count, not the counter.
        n = len(recs)
        n_counter = struct.unpack_from('<H', mem, NSTAR + DS)[0]
        pos = {k: v[1:4] for k, v in recs.items()}
        cls = {k: v[0] for k, v in recs.items()}
        stats = collections.Counter()
        base = make_sim(set(), stats)
        sim_tail, passes = base(n, pos, cls, head)
        set_eq = canon(sim_tail) == canon(tail)
        ord_eq = [tuple(e) for e in sim_tail] == [tuple(e) for e in tail]
        # redundant tail edges in the ACTUAL tail over the head graph
        par = list(range(n))
        def find(x):
            while par[x] != x:
                par[x] = par[par[x]]; x = par[x]
            return x
        for a, b in head:
            ra, rb = find(a), find(b)
            if ra != rb: par[ra] = rb
        reds = sum(1 for a, b in tail if find(a) == find(b))
        mut = {}
        if set_eq:
            for cl in ("C1", "C2", "C3", "C4"):
                st2 = collections.Counter()
                s2 = make_sim({cl}, st2)
                t2, _ = s2(n, pos, cls, head)
                mut[cl] = "breaks" if canon(t2) != canon(tail) else "same"
        results.append(dict(h=h, d=d, p=p, n=n, n_counter=n_counter,
                            nlanes=nlanes,
                            head=head_end, tail=len(tail), flag_ok=flag_ok,
                            set_eq=set_eq, ord_eq=ord_eq, K=len(passes),
                            passes=passes, reds=reds, stats=dict(stats),
                            mut=mut,
                            n_dirs=len(seen_layout_dirs[h])))
        tag = "SET-OK" if set_eq else "MISMATCH"
        print(f"{h} n={n:<3} lanes={nlanes:<3} head={head_end:<3} "
              f"tail={len(tail):<3} flag_split={'ok' if flag_ok else 'ANOMALY'} "
              f"{tag} order={'ok' if ord_eq else 'differs'} K={len(passes)} "
              f"reds={reds} fires={dict(stats)} mut={mut} dirs={len(seen_layout_dirs[h])}")

    # ---- aggregate ----
    ok = [r for r in results if r['set_eq']]
    print(f"\nBASELINE: {len(ok)}/{len(results)} layouts reproduce the tail as a SET; "
          f"{sum(1 for r in results if r['ord_eq'])} in creation ORDER")
    print("K distribution (sim passes):", collections.Counter(r['K'] for r in ok))
    print("actual tail len distribution:", collections.Counter(r['tail'] for r in results))
    tot = collections.Counter()
    for r in results:
        for k, v in r['stats'].items():
            tot[k] += v
    print("baseline clause fire counts (all layouts):", dict(tot))
    for cl in ("C1", "C2", "C3", "C4"):
        brk = [r['h'] for r in ok if r['mut'].get(cl) == "breaks"]
        same = [r['h'] for r in ok if r['mut'].get(cl) == "same"]
        verdict = "MEASURED" if brk else ("WITNESSED-BUT-NOT-DISCRIMINATED" if same else "NEVER-FIRED-ON-REPRODUCING-LAYOUTS")
        print(f"{cl}: breaks {len(brk)} layouts {brk[:5]} | same {len(same)} -> {verdict}")
    mism = [r for r in results if not r['set_eq']]
    if mism:
        print("\nMISMATCHED layouts (classify, do not fit):")
        for r in mism:
            print(f"  {r['h']} {r['d']} lanes={r['nlanes']} head={r['head']} "
                  f"tail={r['tail']} flag_ok={r['flag_ok']} K={r['K']}")


if __name__ == '__main__':
    main()
