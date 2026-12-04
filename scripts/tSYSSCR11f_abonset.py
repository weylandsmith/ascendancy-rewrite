#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYSSCR-11f — ATTRIBUTING THE A/B MASK SPLIT (who writes rec+0x48-only).

MEASURED (tSYSSCR11d/e, 317 games): A = byte 0x7478e+0x4b*i (the byte every
gameplay gate reads: legality 0x46d3c, AI picker 0x4004f, gizmo gates, steal
counter 0x43f12) is a strict SUPERSET of B = byte 0x7478f+0x4b*i (single
reader: research-window node paint 0x4843d -> glyph 3). Local race (ds:0x7458e
== 0 in 317/317 saves) carries A=11115 bits vs B=12; AI races r2/r3 A==B
exactly, r1 A-only 20 (StealResearch writer 0x43f3c writes A only).

Static writer set (whole-image grep):
  A+B: 0x46c4d/0x46c5d (per-turn research completion FUN_00046aec),
       0x46f5f/0x46f64 (free-tech grant FUN_00046e84)
  A  : 0x43f3c StealResearch; 0x4785f cheat-set-all; 0x478f7 single-row set +
       clears target word 0x76492[race] + progress 0x764a0[race] + call 0x47478
       (the research-window select fn) => THE HUMAN COMPLETION PATH CANDIDATE
  clears: A 0x47964 (all rows), B 0x47759 (all rows)

TEST: walk multi-turn lineages (bank-t261-* per-turn banks + any run dir with
>=3 distinct turns) save by save and record, for each row whose race-0 A bit
newly SETS at this save: whether B bit0 also set at the same save, plus the
human target word 0x76492[0] and progress 0x764a0[0] before/after (a research
COMPLETION shows as target==row then target->0xffff/progress->0).
PREDICTION if 0x478f7 is the human completion path: A flips, B stays clear,
target word was that row in the previous save and resets.
If instead B flips with the completion, 0x478f7 is a debug-only body and the
human completion is the shared 0x46c4d path.

Also reads ds:0x10ba0 (the gate the 0x47828/0x47929 bodies test) through the
DATA-SEGMENT pointer law (B+0x82bb0+X) — the previous script read it through
the H-map law and got garbage.

Exit 0 always.
"""
import glob
import os
import struct
import sys
import collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
from r1_sav_scan import build_anchors, find_base  # noqa: E402

NEEDLE = os.path.join(ROOT, "work", "ascend_payload.bin")
DB_OFF = 0x82BB0
A_BASE, B_BASE, STRIDE, N = 0x7478E, 0x7478F, 0x4B, 66
TURN_PHYS, IMG = 0x254E10, 0x1BF450
TARGET_W, PROG_W, DBG = 0x76492, 0x764A0, 0x10BA0
NAMES = {}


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
        tgt=[struct.unpack_from("<H", mem, DB + TARGET_W + 2 * r)[0] for r in range(4)],
        prog=[struct.unpack_from("<H", mem, DB + PROG_W + 2 * r)[0] for r in range(4)],
        dbg=struct.unpack_from("<I", mem, DB + DBG)[0],
        path=f)


import zipfile  # noqa: E402  (used by read())


def main():
    pay = open(NEEDLE, "rb").read()
    anch = build_anchors(pay)
    rows = restree_rows()
    NAMES.update({i: rows[i][0] for i in range(len(rows))})

    runs = collections.defaultdict(list)
    for pat in ("work/r1/bank-t261-*/save/*.sav", "work/r1/bank-t261-*/*.sav",
                "work/r1/*/save/*.sav"):
        for f in sorted(glob.glob(os.path.join(ROOT, pat))):
            runs[os.path.dirname(f)].append(f)
    # BUDGET: anchor-scan is the cost; cap dirs, prefer bank-t261 (per-turn banks)
    keys = sorted(runs)
    pref = [k for k in keys if "bank-t261" in k]
    rest = [k for k in keys if "bank-t261" not in k]
    runs = {k: runs[k] for k in (pref + rest)[:40]}
    dbg_hist = collections.Counter()
    events = collections.Counter()
    shown = 0
    lineages_used = 0
    for d, fs in sorted(runs.items()):
        seq = [x for x in (read(f, pay, anch) for f in fs) if x]
        if len({x["turn"] for x in seq}) < 3:
            continue
        lineages_used += 1
        prev = None
        for cur in seq:
            for r in range(2):
                newly_a = [i for i in range(N)
                           if (cur["A"][i] >> r) & 1 and not ((prev["A"][i] >> r) & 1 if prev else 0)]
                newly_b = {i for i in range(N)
                           if (cur["B"][i] >> r) & 1 and not ((prev["B"][i] >> r) & 1 if prev else 0)}
                for i in newly_a:
                    was_target = prev and prev["tgt"][r] == i
                    reset = prev and (cur["tgt"][r] == 0xFFFF or cur["prog"][r] < prev["prog"][r])
                    key = ("A+B" if i in newly_b else "A-only",
                           "was-target" if was_target else "not-target",
                           "reset" if reset else "no-reset")
                    events[key] += 1
                    if shown < 25 and (was_target or reset):
                        shown += 1
                        print(f"  {os.path.relpath(cur['path'], ROOT)} t{cur['turn']} "
                              f"race{r} row {i} {NAMES.get(i)!r} "
                              f"B_set={i in newly_b} prev_tgt={prev['tgt'][r] if prev else '-'} "
                              f"now_tgt={cur['tgt'][r]} prog {prev['prog'][r] if prev else '-'}"
                              f"->{cur['prog'][r]} dbg=0x{cur['dbg']:x}")
            prev = cur
            dbg_hist[cur["dbg"]] += 1
    print(f"lineages with >=3 distinct turns: {lineages_used}")
    print("ds:0x10ba0 (data-segment law) hist:", dict(dbg_hist.most_common(6)))
    print("race0/1 A-bit ONSET events (B co-set? / target relation):")
    for k, c in events.most_common():
        print(f"   {c:5d}  {k[0]:7s} {k[1]:11s} {k[2]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
