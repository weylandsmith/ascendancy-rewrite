#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYSSCR-11g — ATTRIBUTE THE A-ONLY BITS (debug body vs normal play).

tSYSSCR11f measured, 8 lineages: race-0 A-bit onsets 360 'A-only not-target
no-reset' vs 6 'A+B was-target reset' (the 6 match the per-turn completion
signature 0x46c4d + target->0xffff). Candidate for the A-only writer: the
research-window DEBUG body 0x478a0 (gate `cmp DWORD ds:0x10ba0,0 / je skip`,
writes A for the TARGET row at 0x478f7, then target->0xffff + progress->0),
which is A-ONLY. If the recorded corpus runs under the debug flag, the
A-only population could be that body.

TESTS:
 T1 ds:0x10ba0 value per save under BOTH address laws (data-segment
    B+0x82bb0+X; H-map B+X-0x1bf450) across the corpus — if the flag is
    0 in ordinary playcap saves and nonzero only in dbg-* runs, the
    A-only bits in ordinary saves cannot come from the debug body.
 T2 EARLY-CENSUS: saves at turn<=5 across the corpus — do A-only bits exist
    at game start (setup writer) or only later (runtime writer)?
 T3 ONSET CORRELATION on multi-turn lineages: for each race-0 A-only onset,
    was the human target word 0x76492[0] == that row in the PREVIOUS save
    (debug-body signature: body completes THE TARGET row) and does the
    target go to 0xffff after (its side effect)?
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
TARGET_W, PROG_W, DBG = 0x76492, 0x764A0, 0x10BA0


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
        tgt0=struct.unpack_from("<H", mem, DB + TARGET_W)[0],
        prog0=struct.unpack_from("<H", mem, DB + PROG_W)[0],
        dbg_db=struct.unpack_from("<I", mem, DB + DBG)[0],
        dbg_hm=struct.unpack_from("<I", mem, B + DBG - IMG)[0],
        path=f)


def main():
    pay = open(NEEDLE, "rb").read()
    anch = build_anchors(pay)
    runs = collections.defaultdict(list)
    for f in (sorted(glob.glob(os.path.join(ROOT, "work/r1/*/save/*.sav")))
              + sorted(glob.glob(os.path.join(ROOT, "work/r1/*/*.sav")))):
        runs[os.path.dirname(f)].append(f)

    # T1: debug-flag value by run-dir class (sample 1 save per dir, cheap set)
    dbg_hist = collections.defaultdict(collections.Counter)
    early = []          # (relpath, turn, A_bits_race0, B_bits_race0)
    decoded = {}
    for d, fs in sorted(runs.items()):
        f = max(fs, key=os.path.getmtime)
        r = read(f, pay, anch)
        if not r:
            continue
        decoded[d] = r
        cls = ("dbg" if os.path.basename(d).startswith("dbg")
               else "playcap" if "playcap" in d
               else "bank" if "bank" in d else "other")
        dbg_hist[cls]["n"] += 1
        dbg_hist[cls][f"db={r['dbg_db']:#x}"] += 1
        dbg_hist[cls][f"hm={r['dbg_hm']:#x}"] += 1
    print("T1 debug-flag ds:0x10ba0 by run class:")
    for cls, c in dbg_hist.items():
        print("   ", cls, dict(c.most_common(6)))

    # T2: early saves (turn<=5) across the corpus
    early_files = []
    for d, fs in runs.items():
        for f in fs:
            early_files.append(f)
    early_files = early_files[:400]
    n_early = a_nonzero = b_nonzero = 0
    ex = []
    for f in early_files:
        r = read(f, pay, anch)
        if not r or r["turn"] > 5:
            continue
        n_early += 1
        a0 = sum((r["A"][i] >> 0) & 1 for i in range(N))
        b0 = sum((r["B"][i] >> 0) & 1 for i in range(N))
        a_all = sum(bin(x & 0xFF).count("1") for x in r["A"])
        if a_all:
            a_nonzero += 1
            if len(ex) < 6:
                ex.append((os.path.relpath(f, ROOT), r["turn"], a_all))
        if b0:
            b_nonzero += 1
    print(f"T2 turn<=5 saves sampled {n_early}: ANY race A-bit nonzero in "
          f"{a_nonzero}; race-0 B-bit nonzero in {b_nonzero}")
    for e in ex:
        print("    early-nonzero:", e)

    # T3 onset correlation on the longest lineages with distinct turns
    runs_sorted = sorted(runs.items(), key=lambda kv: -len(kv[1]))
    ev = collections.Counter()
    shown = 0
    for d, fs in runs_sorted[:14]:
        seq = [x for x in (read(f, pay, anch) for f in sorted(fs, key=os.path.getmtime)) if x]
        if len({x["turn"] for x in seq}) < 3:
            continue
        prev = None
        for cur in seq:
            if prev is not None:
                for i in range(N):
                    a_now, a_prev = (cur["A"][i] & 1), (prev["A"][i] & 1)
                    b_now, b_prev = (cur["B"][i] & 1), (prev["B"][i] & 1)
                    if a_now and not a_prev:
                        sig = ("B-along" if (b_now and not b_prev)
                               else "A-only")
                        tgt = "tgt==row" if prev["tgt0"] == i else (
                            "tgt=ffff" if prev["tgt0"] == 0xFFFF else "tgt-other")
                        after = ("tgt->ffff" if cur["tgt0"] == 0xFFFF
                                 else "tgt-kept")
                        ev[(sig, tgt, after)] += 1
                        if sig == "A-only" and shown < 12:
                            shown += 1
                            print(f"   A-only {os.path.relpath(cur['path'],ROOT)} "
                                  f"t{prev['turn']}->{cur['turn']} row {i} "
                                  f"prev_tgt={prev['tgt0']} now_tgt={cur['tgt0']} "
                                  f"prog {prev['prog0']}->{cur['prog0']} "
                                  f"dbg_db={cur['dbg_db']:#x}")
            prev = cur
    print("T3 race-0 A-onset event classes (B co-set / prev target / target after):")
    for k, c in ev.most_common():
        print(f"   {c:5d}  {k[0]:8s} {k[1]:10s} {k[2]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
