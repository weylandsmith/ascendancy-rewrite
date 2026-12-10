#!/usr/bin/env python3
"""tSYS2LANES6: is the flagged tail set the edges that CONNECT components of
the head graph? (Hypothesis from the static law: the group-connection pass
0x2446c adds lanes to join star groups; those lanes land at tail indices.)
Key law (measured this iteration): star NAME address == lane endpoint - 0x1c.
"""
import os, sys, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

POOL, CNT = 0x16147, 0x177d3
STRIDE = 0x27

def edges_of(run, fname):
    slots = load_slots(run, idx=None)
    fname, mem, H = [s for s in slots if s[0] == fname][0]
    DS = 0x242000 + H
    n = struct.unpack_from("<H", mem, CNT + DS)[0]
    names = find_star_names(mem, H)
    name_at = {q + H: nm for q, nm in names}
    head, tail, phantom = [], [], []
    for i in range(n):
        b = POOL + DS + i * STRIDE
        a, bb = struct.unpack_from("<II", mem, b)
        na, nb = name_at.get(a - 0x1c), name_at.get(bb - 0x1c)
        rec = (i, na, nb)
        if mem[b + 0x23] & 1:
            tail.append(rec)
        else:
            head.append(rec)
        if na is None or nb is None:
            phantom.append(rec)
    return head, tail, phantom

def components(edges):
    adj = collections.defaultdict(set)
    nodes = set()
    for _, a, b in edges:
        if a is None or b is None:
            continue
        adj[a].add(b); adj[b].add(a); nodes.add(a); nodes.add(b)
    seen, out = set(), []
    for v in sorted(nodes):
        if v in seen:
            continue
        st, comp = [v], set()
        while st:
            x = st.pop()
            if x in seen:
                continue
            seen.add(x); comp.add(x); st.extend(adj[x] - seen)
        out.append(sorted(comp))
    return out, nodes

def reach(adj, a, b):
    st, seen = [a], {a}
    while st:
        x = st.pop()
        if x == b:
            return True
        for y in adj[x]:
            if y not in seen:
                seen.add(y); st.append(y)
    return False

for run, fname in (("work/r1/dbg-t338-20261107-224027", "56.sav"),
                   ("work/r1/bank-t273-tutorial645", None)):
    if fname is None:
        fname = sorted(os.listdir(run))[0]
    head, tail, phantom = edges_of(run, fname)
    print(f"\n=== {run}/{fname}: head={len(head)} tail={len(tail)} phantom={len(phantom)} ===")
    ch, nodes_h = components(head)
    print(f"head graph: {len(ch)} components over {len(nodes_h)} stars")
    for c in ch:
        print("   comp:", c if len(c) <= 12 else f"{len(c)} stars")
    adj = collections.defaultdict(set)
    for _, a, b in head:
        if a and b:
            adj[a].add(b); adj[b].add(a)
    n_red = 0
    for i, a, b in tail:
        r = reach(adj, a, b) if a and b else None
        n_red += bool(r)
        print(f"  tail lane{i}: {a} <-> {b}  already-connected-in-head={r}")
    print(f"tail edges redundant in head graph: {n_red}/{len(tail)}")
    ct, _ = components(head + tail)
    print(f"head+tail graph: {len(ct)} components")
