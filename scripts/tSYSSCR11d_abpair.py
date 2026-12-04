#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYSSCR-11d — A/B MASK-PAIR SEMANTICS + CORRECT-PARSE PREREQ TEST.

Fixes tSYSSCR11c's prereq parse bug (it read parts[2:], which includes the
COST column; the correct slice is parts[3:] — r326/tPF8 parser law: parts[0]
= name, parts[1] = field0, parts[2] = cost, parts[3:] = prereqs 0xFF-term).

A = byte ds:0x7478e + 0x4b*i (rec+0x4a) — the byte every gameplay gate reads
    (legality 0x46d3c, AI picker 0x4004f, gizmo gates, steal counter).
B = byte ds:0x7478f + 0x4b*i (rec+0x4b) — exactly ONE reader in the image:
    research-window node paint 0x4843d (glyph index 3).

tSYSSCR11c measured B SUBSET OF A (only_B = 0 over 317 games) with the
human race (slot 0) carrying A bits but ~zero B bits, AI races A==B.
This script decides what B is:
  T1 per-save LOCAL RACE byte (byte ds:0x7458e) + per-race A/B bit counts;
     list any save where the local race's B bits are nonzero.
  T2 ONSET TRACKING on one multi-save lineage (playcap): for each (race,row)
     record the first save where A sets and the first where B sets. If A-onset
     turns are strictly earlier than B-onset (or B never sets) for the human
     race, B is NOT the human's research-completion flag.
  T3 prereq strict-AND with the CORRECT parse, computed for population A and
     population B separately (prereq-ownership tested in the SAME byte), plus
     the violation row set.
Exit 0 always (measurement script).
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
LOCAL_RACE = 0x7458E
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
        for n in [int(x) for x in p[3:]]:      # parts[3:] = prereqs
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
    A = [mem[DB + A_BASE + STRIDE * i] for i in range(N)]
    Bb = [mem[DB + B_BASE + STRIDE * i] for i in range(N)]
    turn = struct.unpack_from("<H", mem, B + TURN_PHYS - IMG)[0]
    lrace = mem[DB + LOCAL_RACE]
    return dict(A=A, B=Bb, turn=turn, lrace=lrace, path=f)


def main():
    pay = open(NEEDLE, "rb").read()
    anch = build_anchors(pay)
    rows = restree_rows()
    names = {i: rows[i][0] for i in range(len(rows))}
    print("row0 prereqs", rows[0][1], "| row30", rows[30][0], rows[30][1],
          "| row28", rows[28][0], rows[28][1])

    by_dir = collections.defaultdict(list)
    for f in (sorted(glob.glob(os.path.join(ROOT, "work/r1/*/save/*.sav")))
              + sorted(glob.glob(os.path.join(ROOT, "work/r1/*/*.sav")))):
        by_dir[os.path.dirname(f)].append(f)
    sample = [max(v, key=os.path.getmtime) for v in by_dir.values()]

    lr_hist = collections.Counter()
    lrAB = collections.Counter()
    lrB_nonzero_saves = []
    violA = collections.Counter()
    violB = collections.Counter()
    exA = {}
    n = 0
    for f in sample:
        d = read(f, pay, anch)
        if not d:
            continue
        n += 1
        lr_hist[d["lrace"]] += 1
        a_bits = [sum((d["A"][i] >> r) & 1 for i in range(N)) for r in range(8)]
        b_bits = [sum((d["B"][i] >> r) & 1 for i in range(N)) for r in range(8)]
        lrAB["A_local_sum"] += a_bits[d["lrace"]]
        lrAB["B_local_sum"] += b_bits[d["lrace"]]
        if b_bits[d["lrace"]] > 0:
            lrB_nonzero_saves.append(
                (os.path.relpath(f, ROOT), d["lrace"], a_bits[d["lrace"]],
                 b_bits[d["lrace"]]))
        for i in range(N):
            for r in range(8):
                if (d["A"][i] >> r) & 1:
                    for q in rows[i][1]:
                        if q >= N:
                            continue
                        if not (d["A"][q] >> r) & 1:
                            violA[(i, q, r)] += 1
                            exA.setdefault((i, q, r), os.path.relpath(f, ROOT))
                if (d["B"][i] >> r) & 1:
                    for q in rows[i][1]:
                        if q < N and not (d["B"][q] >> r) & 1:
                            violB[(i, q, r)] += 1
    print(f"games decoded {n}")
    print("T1 local-race byte hist:", dict(lr_hist))
    print("T1 local-race A bits total", lrAB["A_local_sum"],
          "B bits total", lrAB["B_local_sum"])
    print(f"T1 saves where LOCAL race has nonzero B: {len(lrB_nonzero_saves)}")
    for s in lrB_nonzero_saves[:10]:
        print("   ", s)
    print(f"T3 (correct parse) A-population strict-AND violations "
          f"{sum(violA.values())} distinct {len(violA)}")
    print(f"T3 B-population strict-AND violations {sum(violB.values())} "
          f"distinct {len(violB)}")
    for k, c in violA.most_common(12):
        print(f"   A-viol {c:5d}x row {k[0]} {names.get(k[0])!r} race{k[2]} "
              f"missing prereq {k[1]} {names.get(k[1])!r} eg {exA[k]}")
    print("   distinct A-viol rows:", sorted({k[0] for k in violA}))
    print("   distinct B-viol rows:", sorted({k[0] for k in violB}))

    # T2 onset tracking on the playcap lineage (longest single run)
    run = max(by_dir.items(), key=lambda kv: len(kv[1]))
    fs = sorted(run[1], key=os.path.getmtime)
    seq = [d for d in (read(f, pay, anch) for f in fs) if d]
    print(f"T2 lineage {os.path.relpath(run[0], ROOT)} saves {len(seq)} "
          f"turns {seq[0]['turn'] if seq else '-'}..{seq[-1]['turn'] if seq else '-'}")
    if seq:
        firstA, firstB = {}, {}
        for d in seq:
            for r in range(8):
                for i in range(N):
                    if (d["A"][i] >> r) & 1 and (i, r) not in firstA:
                        firstA[(i, r)] = d["turn"]
                    if (d["B"][i] >> r) & 1 and (i, r) not in firstB:
                        firstB[(i, r)] = d["turn"]
        lr = seq[-1]["lrace"]
        a_only = [k for k in firstA if k not in firstB]
        both = [k for k in firstA if k in firstB]
        later = [k for k in both if firstB[k] > firstA[k]]
        same = [k for k in both if firstB[k] == firstA[k]]
        print(f"   local race {lr}: onset pairs A-only {len(a_only)}, "
              f"A&B {len(both)} (same-save {len(same)}, B-later {len(later)})")
        print("   A-only examples (row,race,turnA):",
              [(k[0], k[1], firstA[k], names.get(k[0])) for k in a_only[:8]])
        print("   A&B examples (row,race,turnA,turnB):",
              [(k[0], k[1], firstA[k], firstB[k]) for k in both[:8]])
    return 0


if __name__ == "__main__":
    sys.exit(main())
