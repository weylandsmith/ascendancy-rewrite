#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYSSCR-11h — DECISIVE: A \\ B == the StealResearch grant set?

MEASURED so far (tSYSSCR11b/d/e/g):
  A = byte ds:0x7478e+0x4b*i (rec+0x4a) — read by every gameplay gate
     (legality 0x46d3c, AI picker 0x4004f, gizmo gates, steal counter 0x43f12).
  B = byte ds:0x7478f+0x4b*i (rec+0x4b) — ONE reader: research-window node
     paint 0x4843d (frame index 3).
  B subset A: 0 B-only bits in 317 games. Local race (ds:0x7458e==0 in
  317/317) A=11115 bits vs B=12; AI races r2/r3 A==B exactly, r1 A-only 20.
  Debug flag ds:0x10ba0 == 0 in ordinary playcap saves (data-segment law),
  0xffffffff only in the dbg-*/bank-t261 debug runs, so the debug bodies
  0x478a0/0x47828 (gated `cmp ds:0x10ba0,0; je skip`) are NOT the ordinary
  writer of the A-only bits.
  Static A-only writers: 0x43f3c StealResearch ability — gate 0x43f26
  `cmp edx,2 / jl skip`, holder count loop 0x43eff..0x43f24 counts races
  (0..(ds:0x13b96>>16)-1) whose A bit is set for the row; grant target race
  = [ebp+0]. Cheat bodies 0x4785f/0x478f7 (debug-gated).

TEST (per save, per race r):
  S_r = { row i : popcount over ALL races of A_r'[i] >= 2 }   (steal gate)
  Hypothesis H:  A_r \\ B_r  subset-of  S_r   (every A-only bit is stealable)
  Also report the reverse coverage |A_r \\ B_r  intersect  S_r| / |A_r \\ B_r|
  and the count of A-only bits NOT in S_r (H-violations, listed by row).
If H holds corpus-wide, A = KNOWN (research completion + free grant + STEAL)
and B = RESEARCHED-BY-RACE, and the A/B split is fully explained by the
static writer set.
Exit 0 always.
"""
import glob
import os
import struct
import sys
import zipfile
import collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
from r1_sav_scan import build_anchors, find_base  # noqa: E402

NEEDLE = os.path.join(ROOT, "work", "ascend_payload.bin")
DB_OFF = 0x82BB0
A_BASE, B_BASE, STRIDE, N = 0x7478E, 0x7478F, 0x4B, 66
TURN_PHYS, IMG = 0x254E10, 0x1BF450
PLAYERCNT = 0x13B96          # dword; race count = value >> 16 (0x43f00 law)


def restree_rows():
    rows, started = [], False
    for ln in open(os.path.join(ROOT, "extracted/ascend00/restree.txt"),
                   errors="replace"):
        p = ln.split()
        if not p:
            continue
        if p[0] == "66":
            started = True
            continue
        if not started:
            continue
        if len(p) < 3 or not all(x.isdigit() for x in p[1:]):
            continue
        pre = []
        for n in [int(x) for x in p[3:]]:
            if n == 255:
                break
            pre.append(n)
        rows.append((p[0], pre))
    return rows[:66]


def read(f, pay, anch):
    try:
        mem = zipfile.ZipFile(f).read("Memory")
    except Exception:
        return None
    votes, _ = find_base(mem, anch)
    if not votes or votes.most_common(1)[0][1] < 5:
        return None
    B = votes.most_common(1)[0][0]
    DB = B + DB_OFF
    if DB + A_BASE + STRIDE * N > len(mem):
        return None
    return dict(
        A=[mem[DB + A_BASE + STRIDE * i] for i in range(N)],
        B=[mem[DB + B_BASE + STRIDE * i] for i in range(N)],
        turn=struct.unpack_from("<H", mem, B + TURN_PHYS - IMG)[0],
        nraces=struct.unpack_from("<I", mem, DB + PLAYERCNT)[0] >> 16,
        dbg=struct.unpack_from("<I", mem, DB + 0x10BA0)[0],
        path=f)


def main():
    pay = open(NEEDLE, "rb").read()
    anch = build_anchors(pay)
    rows = restree_rows()
    names = {i: rows[i][0] for i in range(len(rows))}
    runs = collections.defaultdict(list)
    for f in (sorted(glob.glob(os.path.join(ROOT, "work/r1/*/save/*.sav")))
              + sorted(glob.glob(os.path.join(ROOT, "work/r1/*/*.sav")))):
        runs[os.path.dirname(f)].append(f)
    # one representative save per run dir, preferring a late save
    sample = [max(v, key=os.path.getmtime) for v in runs.values()]
    sample = sample[:260]

    nr_hist = collections.Counter()
    tot = collections.Counter()
    viol_rows = collections.Counter()
    viol_race = collections.Counter()
    ex = []
    n = 0
    for f in sample:
        d = read(f, pay, anch)
        if not d:
            continue
        n += 1
        nr_hist[d["nraces"]] += 1
        nr = d["nraces"] if 1 <= d["nraces"] <= 8 else 8
        # debug-flag split: ds:0x10ba0 read through the data-segment law
        db = d["dbg"]
        cls = "dbg-on" if db else "dbg-off"
        for i in range(N):
            holders = sum((d["A"][i] >> r) & 1 for r in range(nr))
            for r in range(nr):
                a = (d["A"][i] >> r) & 1
                b = (d["B"][i] >> r) & 1
                if not (a and not b):
                    continue
                tot["aonly"] += 1
                tot[f"aonly.{cls}"] += 1
                tot[f"aonly.race{r}.{cls}"] += 1
                if holders >= 2:
                    tot["aonly_in_steal_set"] += 1
                    tot[f"stealset.{cls}"] += 1
                else:
                    viol_rows[i] += 1
                    viol_race[r] += 1
                    viol_rows[f"{cls}:{i}"] += 0
                    if len(ex) < 15:
                        ex.append((os.path.relpath(f, ROOT), d["turn"], r, i,
                                   names.get(i), holders, hex(db)))
        # also: is B == A restricted to races with nraces? report B-only again
        for i in range(N):
            for r in range(nr):
                if ((d["B"][i] >> r) & 1) and not ((d["A"][i] >> r) & 1):
                    tot["b_only"] += 1
    print(f"saves {n}; race-count word (ds:0x13b96>>16) hist {dict(nr_hist)}")
    print(f"A-only bits {tot['aonly']}; inside the steal gate (holders>=2) "
          f"{tot['aonly_in_steal_set']}; OUTSIDE (H-violations) "
          f"{tot['aonly']-tot['aonly_in_steal_set']}; B-only {tot['b_only']}")
    print("H-violating rows (row: count):", dict(viol_rows.most_common(20)))
    print("H-violating races:", dict(viol_race.most_common()))
    for e in ex:
        print("   viol:", e)
    return 0


if __name__ == "__main__":
    sys.exit(main())
