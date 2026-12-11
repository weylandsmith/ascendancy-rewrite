#!/usr/bin/env python3
"""tSYS2LANES10_sim.py — SIMULATE the vendor connector pass 0x2446c (and its
caller loop 0x234a4) on top of the VENDOR HEAD EDGES, and compare the produced
tail against the real tail in the two bank maps.

STATIC LAW UNDER TEST (work/r331_disasm.txt, read this iter; banked in
docs/re/_wip_tSYS2LANES10.md F4):

  caller 0x234a4:  memset lane pool; lane count = 0; call head generator
                   0x23e00 (which memsets ADJ at 0x23e1b);
                   WORD[game+0x32dd1] = 2                      (0x234cd)
                   LOOP: if (WORD[game+0x32dd1] <= 1) done     (0x234d6)
                         clear every star's owner word [rec+6] = -1 (0x234f8)
                         build groups (0x24018) -> count = #components
                         ONE connector pass (0x2446c) -> creates `count` lanes
                         jmp LOOP
                   NOTE 0x30701 + 0x26d0 == 0x32dd1, so the builder's memset
                   at 0x2402f zeroes the count WORD and `inc` per flood root
                   (0x24070): the caller's `= 2` only forces ONE loop entry.
                   ADJ (game+0x32ddb, 100x100, indexed by WORD[rec+4]*100 +
                   WORD[rec+4], set by 0x248db/0x24902 on every created lane)
                   is NEVER reset inside the loop -> later passes see it.

  pass 0x2446c, for i = 0 .. n_groups-1 (0x244c5 init 0, 0x2480c bump/test):
    SRC   = member of group i maximising slack = CAP[class(m)] - WORD[m+0x44],
            ties -> LOWEST member index (0x2458a jle on `slack <= best`, best
            starts 0 so slack must be STRICTLY positive; 0x24590/0x24597).
    HUB   = argmin over groups j != i of
            TRUNC(sqrt(|pos(SRC) - CENTROID(j)|^2)), ties -> lowest j
            (0x245ff..0x24687; centroid = group+0x192/0x196/0x19a as three
            FLOAT32s accumulated in member order then *(1/count), 0x240e5..
            0x2419b; distance floats rounded to float32 then sqrt(double)
            then frndint RC=11 TRUNCATE, 0x76da0/0x76e08 = tSYS9 F2 law).
    TARGET= argmin over MEMBERS m OF THE HUB GROUP IN MEMBER ORDER of the same
            truncated distance SRC->m, skipping (a) ADJ[SRC][m] != 0 (0x246e4)
            and (b) CAP[class(m)] - WORD[m+0x44] == 0 (0x2479c); ties -> lowest
            member index (0x247a4 jge).  `[ecx+0x190]` is the hub group's
            MEMBER COUNT, not a threshold.
    CREATE(SRC, TARGET) via 0x21ad8: refuses if deg==CAP either side (0x21b39/
            0x21b4d) or the 148-lane pool is full (0x2485f); else appends the
            lane (endpoint[0]=SRC, [4]=TARGET), sets ADJ both ways, INCs both
            degrees, and sets lane+0x23 |= 1 (the connector flag) plus
            star+0x18 |= 1 on both endpoints.
  GROUPS: components of the CURRENT lane graph; group index = flood discovery
          order over star index order (0x2404b..0x2407f); member order = the
          DFS PRE-ORDER of 0x241fc, whose neighbours come in the star's LANE
          SLOT order, i.e. lane CREATION order (0x2423a..0x2426c).
"""
import os, sys, math, struct, collections
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots

DS_BASE = 0x242000
NSTAR, NLANE, POOL, STRIDE = 0x16145, 0x177d3, 0x16147, 0x27
img = open('work/ascend_restored.bin', 'rb').read()
CAP = [struct.unpack_from('<H', img, 0x88f76 + 2 * i)[0] for i in range(16)]

TARGETS = [("campaign", "work/r1/bank-play-20261111/49.sav"),
           ("tutorial", "work/r1/bank-t273-tutorial645/48.sav")]


def read_map(mem, H):
    DS = DS_BASE + H
    nlanes = struct.unpack_from('<H', mem, NLANE + DS)[0]
    from r1_star_table import find_star_names
    recs = {}
    for a, nm in find_star_names(mem, H):
        rec = a + H - 0x1c
        idx = struct.unpack_from('<I', mem, rec + 0x04)[0]
        cls = struct.unpack_from('<I', mem, rec + 0x00)[0]
        x, y, z = struct.unpack_from('<3f', mem, rec + 0x08)
        recs[idx] = (cls, np.float32(x), np.float32(y), np.float32(z), nm, rec)
    n = struct.unpack_from('<H', mem, NSTAR + DS)[0]
    byaddr = {v[5]: k for k, v in recs.items()}
    edges = []
    for i in range(nlanes):
        b = POOL + DS + i * STRIDE
        ea, eb = struct.unpack_from('<II', mem, b)
        ra, rb = ea + H, eb + H
        if ra in byaddr and rb in byaddr and ra != rb:
            edges.append((byaddr[ra], byaddr[rb]))
    return n, nlanes, recs, edges


def trunc_sqrt(d2):
    """0x76da0 sqrt(double) then 0x76e08 frndint RC=11 then fistp."""
    return int(math.sqrt(d2))


def dist(src_pos, tgt_pos):
    """The pass's distance: float32 differences, double sum of squares, sqrt,
    TRUNCATE (0x24605..0x24679 / 0x24707..0x24798)."""
    dx = float(np.float32(np.float32(src_pos[0]) - np.float32(tgt_pos[0])))
    dy = float(np.float32(np.float32(src_pos[1]) - np.float32(tgt_pos[1])))
    dz = float(np.float32(np.float32(src_pos[2]) - np.float32(tgt_pos[2])))
    return trunc_sqrt(dx * dx + dy * dy + dz * dz)


def groups_of(n, incident):
    """0x24018 + 0x241fc: components in star-index order, members in DFS
    pre-order over incident-lane order (lane creation order)."""
    owner = [-1] * n
    groups = []
    for s in range(n):
        if owner[s] != -1:
            continue
        gi = len(groups)
        members = []
        stack = [s]
        owner[s] = gi

        def flood(node):
            members.append(node)
            for other in incident[node]:
                if owner[other] == -1:
                    owner[other] = gi
                    flood(other)
        flood(s)
        groups.append(members)
    return groups, owner


def centroid(members, pos):
    """0x240e5..0x2419b: float32 accumulate in member order, then *(1/count)."""
    c = []
    for axis in range(3):
        s = np.float32(0.0)
        for m in members:
            s = np.float32(float(s) + float(pos[m][axis]))
        c.append(np.float32(float(s) * (1.0 / len(members))))
    return c


def simulate_connector(n, recs, head_edges, max_passes=12, trace=False):
    pos = {k: v[1:4] for k, v in recs.items()}
    cls = {k: v[0] for k, v in recs.items()}
    deg = [0] * n
    adj = [[False] * n for _ in range(n)]
    incident = [[] for _ in range(n)]        # lane creation order per star
    for a, b in head_edges:
        adj[a][b] = adj[b][a] = True
        incident[a].append(b)
        incident[b].append(a)
        deg[a] += 1
        deg[b] += 1
    tail = []                                  # created lanes, in order
    passes = []
    count = 2                                  # 0x234cd forces first entry
    while count > 1:
        groups, owner = groups_of(n, incident)
        count = len(groups)
        if count <= 1:
            break
        made = []
        for i in range(count):                 # 0x244dc .. 0x24823
            g = groups[i]
            best_slack, src = 0, None          # 0x24532 / 0x24525
            for m in g:                        # 0x24544 member loop
                slack = CAP[cls[m]] - deg[m]
                if slack > best_slack:
                    best_slack, src = slack, m
            hub_g, hub_d = None, 99999         # 0x2451d / 0x245d2
            for j in range(count):
                if j == i:
                    continue
                d = dist(pos[src], centroid(groups[j], pos))
                if d < hub_d:
                    hub_d, hub_g = d, j
            tgt, tgt_d = None, 99999           # 0x24521 / 0x246b2
            for m in groups[hub_g]:
                if adj[src][m]:
                    continue
                if CAP[cls[m]] - deg[m] == 0:
                    continue
                d = dist(pos[src], pos[m])
                if d < tgt_d:
                    tgt_d, tgt = d, m
            if src is None or hub_g is None or tgt is None:
                made.append((src, tgt, 'ASSERT'))
                continue
            adj[src][tgt] = adj[tgt][src] = True
            incident[src].append(tgt)
            incident[tgt].append(src)
            deg[src] += 1
            deg[tgt] += 1
            made.append((src, tgt, hub_d))
        tail.extend((a, b) for a, b, _ in made)
        passes.append((count, made))
        if trace:
            print(f"  pass: n_groups={count}")
            for i, (a, b, hd) in enumerate(made):
                nm = lambda x: recs[x][4] if x is not None else "?"
                print(f"    g{i:>2} src={nm(a):<13} -> {nm(b):<13} "
                      f"hubd={hd if isinstance(hd,str) else f'{hd:>5}'}")
        if len(passes) >= max_passes:
            break
    return tail, passes


def canon(edges):
    return sorted(frozenset((a, b)) for a, b in edges)


def main():
    all_ok = True
    for label, path in TARGETS:
        run, fname = os.path.dirname(path), os.path.basename(path)
        mem = H = None
        for fn, m, h in load_slots(run, idx=None):
            if os.path.basename(fn) == fname or fn == fname:
                mem, H = m, h
                break
        if mem is None:
            print(f"{label}: SAVE {fname} NOT FOUND"); all_ok = False; continue
        n, nlanes, recs, edges = read_map(mem, H)
        head, tail = edges[:n], edges[n:]
        print(f"\n=== {label} {fname}: n={n} lanes={nlanes} head={len(head)} "
              f"tail={len(tail)}")
        sim_tail, passes = simulate_connector(n, recs, head, trace=True)
        print(f"  SIM tail = {len(sim_tail)} (passes "
              f"{[p[0] for p in passes]})   VENDOR tail = {len(tail)}")
        S, R = canon(sim_tail), canon(tail)
        inter = sum(1 for e in S if e in set(R))
        print(f"  SET EQUALITY: sim={len(S)} real={len(R)} inter={inter} -> "
              f"{'EXACT MATCH' if S == R else 'MISMATCH'}")
        if S != R:
            all_ok = False
            nm = lambda x: recs[x][4]
            only_sim = [e for e in S if e not in set(R)]
            only_real = [e for e in R if e not in set(S)]
            for e in only_sim[:12]:
                a, b = tuple(e)
                print(f"    SIM-ONLY  {nm(a):<13} -- {nm(b)}")
            for e in only_real[:12]:
                a, b = tuple(e)
                print(f"    VENDOR-ONLY {nm(a):<13} -- {nm(b)}")
        # ORDER equality (the pass emits in a fixed order the save preserves)
        print(f"  ORDER EQUALITY (as-created pairs): "
              f"{'MATCH' if [tuple(e) for e in sim_tail] == [tuple(e) for e in tail] else 'differs'}")
        print(f"  sim order : {[ (recs[a][4], recs[b][4]) for a,b in sim_tail ]}")
        print(f"  vendor    : {[ (recs[a][4], recs[b][4]) for a,b in tail ]}")
    print("\nRESULT:", "CONNECTOR LAW REPRODUCES BOTH VENDOR MAPS" if all_ok
          else "LAW DOES NOT REPRODUCE")


if __name__ == '__main__':
    main()
