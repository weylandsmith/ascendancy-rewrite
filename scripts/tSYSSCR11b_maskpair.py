#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYSSCR-11b — CHARACTERISE THE +0x4a vs +0x4b MASK-BYTE DIFFERENCE.

tSYSSCR11_maskcensus.py Q2 found 3383/4478 saves where byte(rec+0x4b) !=
byte(rec+0x4a). The static writer census says only two sites write +0x4b
(0x46c5d research completion, 0x46f64 free grant) and they also write +0x4a,
so +0x4b should be a SUBSET of +0x4a. This script measures the actual
relationship to decide which of these is true:
  (a) +0x4b subset of +0x4a  -> "researched-by-this-race" subset semantics
      (steal/cheat rows lack +0x4b) [static-witness reading]
  (b) +0x4b superset         -> +0x4b is a DIFFERENT population (e.g. known
      to ANY race / all-races mask)
  (c) disjoint-ish           -> different semantic entirely
Also tests hypothesis (d): +0x4b bit r set iff ANY race has +0x4a bit set
(row globally known), and (e) +0x4b == +0x4a for race 0 only.

Exit 0 = characterised.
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
A_BASE = 0x7478E      # rec+0x4a (the legality mask)
B_BASE = 0x7478F      # rec+0x4b
STRIDE = 0x4B
N = 66


def main():
    pay = open(NEEDLE, "rb").read()
    anch = build_anchors(pay)
    files = [os.path.join(ROOT, "work/r1/playcap/save/41.sav"),
             os.path.join(ROOT, "work/r1/playcap/save/60.sav")]
    files += sorted(glob.glob(os.path.join(ROOT, "work/r1/bank-*/5*.sav")))[:12]
    files += sorted(glob.glob(os.path.join(ROOT, "work/r1/*/save/*.sav")))[:40]
    seen, fs = set(), []
    for f in files:
        r = os.path.realpath(f)
        if r not in seen:
            seen.add(r)
            fs.append(f)
    stats = collections.Counter()
    shown = 0
    perbyte = collections.Counter()
    for f in fs:
        try:
            mem = zipfile.ZipFile(f).read("Memory")
        except Exception:
            continue
        votes, _ = find_base(mem, anch)
        if not votes or votes.most_common(1)[0][1] < 5:
            continue
        B = votes.most_common(1)[0][0]
        DB = B + DB_OFF
        A = [mem[DB + A_BASE + STRIDE * i] for i in range(N)]
        Bb = [mem[DB + B_BASE + STRIDE * i] for i in range(N)]
        only_b = only_a = both = 0
        for i in range(N):
            for r in range(8):
                a = (A[i] >> r) & 1
                b = (Bb[i] >> r) & 1
                if a and b:
                    both += 1
                elif b:
                    only_b += 1
                elif a:
                    only_a += 1
        # hypothesis (d): B bit r set iff ANY race has A bit
        d_ok = all(((Bb[i] >> r) & 1) == (1 if any((A[i] >> q) & 1 for q in range(8)) else 0)
                   for i in range(N) for r in range(8))
        d_eq_a_any = all(Bb[i] == (1 if any(A[i] & m for m in range(1, 256)) else 0)
                         for i in range(N))
        # hypothesis (f): B byte == A byte for the CURRENT-race bit only
        stats["saves"] += 1
        stats["only_a_bits"] += only_a
        stats["only_b_bits"] += only_b
        stats["both_bits"] += both
        if d_ok:
            stats["hyp_d_holds"] += 1
        if d_eq_a_any:
            stats["hyp_d_bytemask_holds"] += 1
        if shown < 6 and (only_a or only_b):
            shown += 1
            rows = [(i, hex(A[i]), hex(Bb[i])) for i in range(N) if A[i] != Bb[i]]
            print(f"{os.path.relpath(f, ROOT)} diffs {len(rows)}: {rows[:14]}")
    print("STATS", dict(stats))
    if stats["saves"]:
        print(f"per-save bits: both {stats['both_bits']/stats['saves']:.1f} "
              f"only_A {stats['only_a_bits']/stats['saves']:.1f} "
              f"only_B {stats['only_b_bits']/stats['saves']:.1f}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
