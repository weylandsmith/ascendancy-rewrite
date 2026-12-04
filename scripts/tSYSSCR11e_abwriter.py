#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYSSCR-11e — WHO WRITES A-WITHOUT-B: debug-flag exclusion + onset shape.

tSYSSCR11d measured: B (rec+0x4b) is a strict SUBSET of A (rec+0x4a) — 0
B-only bits in 317 games — with the LOCAL race (ds:0x7458e == 0 in 317/317)
carrying A=11115 / B=12 bits and AI races r1..r3 A==B (r1 A-only 20).
Static writer set (whole-image grep of 0x7478e/0x7478f + [reg+0x4a/0x4b]):
  A+B : 0x46c4d/0x46c5d research completion, 0x46f5f/0x46f64 free-tech grant
  A   : 0x43f3c StealResearch ability; 0x4785f cheat-all-set; 0x478f7
        single-row set; 0x47964 cheat-all-clear   (the last three are the
        research-window debug bodies, gated on ds:0x10ba0 != 0)
  B   : 0x47759 clear-all-B (debug body)
If the debug flag ds:0x10ba0 is ZERO in the saves, the A-only population is
NORMAL PLAY (steal path), not a cheat artefact. This script measures, per
save: ds:0x10ba0 (dword), ds:0x10ba4, research target words 0x76492[0..7],
progress words 0x764a0[0..7], and per-race A/B bit counts, plus the ONSET
shape of A for race 0 across one long lineage (steal = chunk jumps, research
completion = +1 per turn AND B rising with it).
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
DBG_FLAG = 0x10BA0
TARGET_W = 0x76492
PROG_W = 0x764A0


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
    return dict(
        A=A, B=Bb,
        turn=struct.unpack_from("<H", mem, B + TURN_PHYS - IMG)[0],
        dbg=struct.unpack_from("<I", mem, B + DBG_FLAG - IMG)[0],
        dbg_db=struct.unpack_from("<I", mem, DB + DBG_FLAG)[0],
        tgt=[struct.unpack_from("<H", mem, DB + TARGET_W + 2 * r)[0] for r in range(8)],
        prog=[struct.unpack_from("<H", mem, DB + PROG_W + 2 * r)[0] for r in range(8)],
        path=f)


def main():
    pay = open(NEEDLE, "rb").read()
    anch = build_anchors(pay)
    by_dir = collections.defaultdict(list)
    for f in (sorted(glob.glob(os.path.join(ROOT, "work/r1/*/save/*.sav")))
              + sorted(glob.glob(os.path.join(ROOT, "work/r1/*/*.sav")))):
        by_dir[os.path.dirname(f)].append(f)
    sample = [max(v, key=os.path.getmtime) for v in by_dir.values()]

    dbg_hist = collections.Counter()
    tgt_hist = collections.Counter()
    prog_hist = collections.Counter()
    n = 0
    for f in sample:
        d = read(f, pay, anch)
        if not d:
            continue
        n += 1
        dbg_hist[d["dbg"]] += 1
        tgt_hist[d["tgt"][0]] += 1
        prog_hist[1 if d["prog"][0] else 0] += 1
    print(f"games {n}")
    print("T1 ds:0x10ba0 (H-map law) hist:", dict(dbg_hist.most_common(6)))
    print("T1 human research-target word 0x76492[0] hist:",
          dict(tgt_hist.most_common(8)), " (0xffff = never set)")
    print("T1 human progress word 0x764a0[0] nonzero count:", prog_hist)

    # onset shape on the longest lineages
    runs = sorted(by_dir.items(), key=lambda kv: -len(kv[1]))[:3]
    for d0, fs in runs:
        seq = [d for d in (read(f, pay, anch) for f in sorted(fs, key=os.path.getmtime)) if d]
        if len(seq) < 4:
            continue
        print(f"\nT2 lineage {os.path.relpath(d0, ROOT)} saves={len(seq)} "
              f"turns {seq[0]['turn']}..{seq[-1]['turn']}")
        prev = None
        for d in seq:
            ca = [sum((d["A"][i] >> r) & 1 for i in range(N)) for r in range(4)]
            cb = [sum((d["B"][i] >> r) & 1 for i in range(N)) for r in range(4)]
            delta = "" if prev is None else f" dA={[a-p for a, p in zip(ca, prev)]}"
            print(f"  t{d['turn']:5d} A={ca} B={cb} tgt0=0x{d['tgt'][0]:04x} "
                  f"prog0={d['prog'][0]} dbg={d['dbg']}{delta}")
            prev = ca
    return 0


if __name__ == "__main__":
    sys.exit(main())
