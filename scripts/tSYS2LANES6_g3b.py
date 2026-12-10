#!/usr/bin/env python3
"""tSYS2LANES6 G3b: what are the flagged tail lanes?

Uses the CORRECTED endpoint key law measured this iteration
(scripts/tSYS2LANES6_key.py): star NAME read address == endpoint pointer - 0x1c.

Tests:
  (a) duplicate pairs — unordered AND ordered — among all lanes, and
      specifically whether the flagged tail lanes duplicate a head lane.
  (b) lane+0x20 mask census: flagged vs unflagged, across banks, vs the
      viewer-race mask at DS+0x89324.
  (c) cross-bank stability: which lanes reference star slots OUTSIDE the named
      star array (the empty-slot endpoints), and whether the flagged index set
      is always {n_lanes - k .. n_lanes-1} vs star count.
"""
import os, sys, glob, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

ROOT = "work/r1"
banks = sorted(glob.glob(os.path.join(ROOT, "bank-*")) +
               [os.path.join(ROOT, "dbg-t338-20261107-224027")])
POOL, CNT, STARCNT, GAME = 0x16147, 0x177d3, 0x16145, 0x12e10
STRIDE = 0x27
RACE_MASK = 0x89324        # viewer-race mask (writer 0x21aa6: dl = 1<<(race|0xff))
KEYDELTA = 0x1c

def bank_dir(run):
    if os.path.isdir(os.path.join(run, "save")):
        return run
    tmp = os.path.join(run, "save")
    try:
        os.mkdir(tmp)
        for f in sorted(os.listdir(run)):
            if f.endswith(".sav"):
                os.symlink(os.path.abspath(os.path.join(run, f)),
                           os.path.join(tmp, f))
    except OSError:
        return None
    return tmp

summary = []
for b in banks:
    d = bank_dir(b)
    if not d:
        continue
    try:
        slots = load_slots(d, idx=None)
    except Exception as e:
        print(f"SKIP {b}: {e}")
        continue
    for fname, mem, H in slots[:1]:          # one save per bank is enough here
        DS = 0x242000 + H
        n = struct.unpack_from("<H", mem, CNT + DS)[0]
        ns = struct.unpack_from("<H", mem, STARCNT + DS)[0]
        if not (1 <= n <= 200):
            continue
        names = find_star_names(mem, H)
        name_at = {q + H: nm for q, nm in names}
        turn = struct.unpack_from("<I", mem, GAME + DS)[0]
        lanes = []
        for i in range(n):
            base = POOL + DS + i * STRIDE
            a = struct.unpack_from("<I", mem, base)[0]
            bb = struct.unpack_from("<I", mem, base + 4)[0]
            lanes.append(dict(i=i, flag=mem[base + 0x23] & 1,
                              m20=mem[base + 0x20], b21=mem[base + 0x21],
                              raw=bytes(mem[base:base + STRIDE]),
                              a=a, b=bb,
                              na=name_at.get(a - KEYDELTA),
                              nb=name_at.get(bb - KEYDELTA)))
        flagged = [l for l in lanes if l["flag"]]
        unres = [l["i"] for l in lanes if l["na"] is None or l["nb"] is None]
        # (a) duplicates
        pairs_u = collections.Counter()
        pairs_o = collections.Counter()
        for l in lanes:
            if l["na"] and l["nb"]:
                pairs_u[frozenset((l["na"], l["nb"]))] += 1
                pairs_o[(l["na"], l["nb"])] += 1
        dup_u = {tuple(sorted(k)): v for k, v in pairs_u.items() if v > 1}
        dup_o = {k: v for k, v in pairs_o.items() if v > 1}
        rev = {k for k in pairs_o if (k[1], k[0]) in pairs_o}
        mask = struct.unpack_from("<I", mem, RACE_MASK + DS)[0] if RACE_MASK + DS + 4 <= len(mem) else None
        m20f = sorted({l["m20"] for l in flagged})
        m20u = sorted({l["m20"] for l in lanes if not l["flag"]})
        summary.append((os.path.basename(b), fname, turn, n, ns, len(names),
                        [l["i"] for l in flagged], unres, dup_u, dup_o, rev,
                        mask, m20f, m20u))

print("bank / save / turn / n_lanes / n_stars / named / flagged_idx / unresolved")
sig = collections.Counter()
for (bn, fn, turn, n, ns, nn, fl, unres, du, do_, rev, mask, m20f, m20u) in summary:
    sig[(n, ns, tuple(fl), tuple(unres))] += 1
    print(f"{bn}/{fn} t{turn} lanes={n} stars={ns} named={nn} "
          f"flagged={fl} unresolved={unres} mask@0x89324={mask}")
print("\nsignature tally (n_lanes, n_stars, flagged, unresolved):")
for k, v in sig.items():
    print(f"  x{v}: lanes={k[0]} stars={k[1]} flagged={list(k[2])} unresolved={list(k[3])}")

print("\n--- duplicate census per bank (only banks with any duplicate) ---")
for (bn, fn, turn, n, ns, nn, fl, unres, du, do_, rev, mask, m20f, m20u) in summary:
    if du or do_:
        print(f"{bn}/{fn}: unordered_dups={du} ordered_dups={do_} mutual_reverse={sorted(rev)}")
print("(none printed above == zero duplicate pairs in every bank)")

print("\n--- lane+0x20 mask value families ---")
fam = collections.Counter()
for (bn, fn, turn, n, ns, nn, fl, unres, du, do_, rev, mask, m20f, m20u) in summary:
    fam[(tuple(m20f), tuple(m20u))] += 1
for k, v in fam.items():
    print(f"  x{v}: flagged_values={list(k[0])} unflagged_values={list(k[1])}")
