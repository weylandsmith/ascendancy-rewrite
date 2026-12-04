#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYSSCR-11c — DECISIVE TEST: +0x4a (KNOWN) vs +0x4b (RESEARCHED).

Static writer census (work/t91_code_disasm.txt):
  writes BOTH +0x4a and +0x4b: 0x46c4d/0x46c5d (per-turn research COMPLETION,
    FUN_00046aec, target DAT_00076492[race]) and 0x46f55/0x46f64 (FREE-TECH
    grant FUN_00046e84 — aicode.md t203 S1: grants BYPASS the prereq chain).
  writes +0x4a ONLY: 0x43f3c StealResearch ability (gate 0x43f26 popcount>=2),
    cheat bodies 0x4785f / 0x478f7 (set), 0x47759 / 0x47964 (clear).
  readers: +0x4a = every gameplay gate (legality 0x46d3c, AI picker 0x4004f,
    gizmo/gift gates, steal counter); +0x4b = EXACTLY ONE reader, research-
    window node paint 0x4843d (glyph index 3).
tSYSSCR11b measured only_B bits = 0 over 54 saves => +0x4b is a SUBSET of
+0x4a, and the human's (race 0's) techs carry +0x4a WITHOUT +0x4b.

TESTS (one save per run dir = one game lineage, latest save):
 T1 subset: only_B count over the whole sample (expect 0).
 T2 per-race A/B bit counts (expect A==B for AI races, B~0 for race 0 if the
    human completion path is the +0x4a-only writer).
 T3 PREREQ SPLIT: strict-AND violations (owned row i, prereq q<66 not owned)
    counted SEPARATELY for the +0x4a population and the +0x4b population.
    PREDICTION if the semantics are as the disasm says: B-violations == 0
    (research enforces prereqs at commit 0x46d3c) while A-violations are the
    granted/stolen rows (grant path writes ownership without prereqs).
Exit 0 = verdict printed.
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
        for n in [int(x) for x in p[2:]]:
            if n == 255:
                break
            pre.append(n)
        rows.append((p[0], pre))
    return rows[:66]


def main():
    pay = open(NEEDLE, "rb").read()
    anch = build_anchors(pay)
    rows = restree_rows()
    names = {i: rows[i][0] for i in range(len(rows))}
    # one save per run dir (latest by mtime) = one game lineage sample
    by_dir = collections.defaultdict(list)
    for f in (sorted(glob.glob(os.path.join(ROOT, "work/r1/*/save/*.sav")))
              + sorted(glob.glob(os.path.join(ROOT, "work/r1/*/*.sav")))):
        by_dir[os.path.dirname(f)].append(f)
    sample = [max(v, key=os.path.getmtime) for v in by_dir.values()]
    print(f"sample: {len(sample)} saves (latest per run dir)")

    only_b = only_a = both = 0
    perace = collections.Counter()
    violA = collections.Counter()
    violB = collections.Counter()
    exA, exB = {}, {}
    n_saved = 0
    subset_viol_games = 0
    for f in sample:
        try:
            mem = zipfile.ZipFile(f).read("Memory")
        except Exception:
            continue
        votes, _ = find_base(mem, anch)
        if not votes or votes.most_common(1)[0][1] < 5:
            continue
        DB = votes.most_common(1)[0][0] + DB_OFF
        if DB + A_BASE + STRIDE * N > len(mem):
            continue
        A = [mem[DB + A_BASE + STRIDE * i] for i in range(N)]
        B = [mem[DB + B_BASE + STRIDE * i] for i in range(N)]
        n_saved += 1
        game_bad = False
        for i in range(N):
            for r in range(8):
                a, b = (A[i] >> r) & 1, (B[i] >> r) & 1
                if a and b:
                    both += 1
                elif a:
                    only_a += 1
                    perace[f"A_only_r{r}"] += 1
                elif b:
                    only_b += 1
                    game_bad = True
                    perace[f"B_only_r{r}"] += 1
                if a:
                    perace[f"A_r{r}"] += 1
                if b:
                    perace[f"B_r{r}"] += 1
                if a:
                    for q in rows[i][1]:
                        if q >= N:
                            continue
                        if not (A[i] >> r) & 1 or not (A[q] >> r) & 1:
                            violA[(i, q, r)] += 1
                            exA.setdefault((i, q, r), os.path.relpath(f, ROOT))
                        if b and not (A[q] >> r) & 1:
                            violB[(i, q, r)] += 1
                            exB.setdefault((i, q, r), os.path.relpath(f, ROOT))
        if game_bad:
            subset_viol_games += 1
    print(f"decoded {n_saved} games")
    print(f"T1 only-B bits = {only_b} (games with any subset violation "
          f"{subset_viol_games})  both={both} only-A={only_a}")
    print("T2 per-race bit totals:",
          " ".join(f"r{r}: A={perace[f'A_r{r}']} B={perace[f'B_r{r}']} "
                   f"Aonly={perace[f'A_only_r{r}']}" for r in range(8)))
    print(f"T3 strict-AND violations among +0x4a(KNOWN) bits: {sum(violA.values())} "
          f"distinct triples {len(violA)}")
    print(f"T3 strict-AND violations among +0x4b(RESEARCHED) bits: "
          f"{sum(violB.values())} distinct triples {len(violB)}")
    for k, c in violB.most_common(10):
        print(f"   B-VIOL {c:5d}x row {k[0]} {names.get(k[0])!r} race{k[2]} "
              f"missing prereq {k[1]} {names.get(k[1])!r} eg {exB[k]}")
    for k, c in violA.most_common(12):
        if violB.get(k):
            continue
        print(f"   A-only-viol {c:5d}x row {k[0]} {names.get(k[0])!r} "
              f"race{k[2]} missing prereq {k[1]} {names.get(k[1])!r} eg {exA[k]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
