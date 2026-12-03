#!/usr/bin/env python3
"""tSYSSCR-9M — T18 SAVE-STABILITY CENSUS (S3c planet-name ink ramp).

LAW [cited docs/re/_wip_tSYSSCR9l.md F2/F3 + disasm this session]:
the system-view PLANET-row name ink is 0x13 + 4*T18[owner], T18 =
byte[0x12e18 + 494*race] (0x14cad: al = byte[eax*2+0x12e18], eax = 247*
[esi+0x57] owner byte; shl 2 / add 0x13 at 0x14cb9/0x14cbc; owner==0xff ->
ink stays the 0xf3 DEFAULT, 0x14c81). 0x12e18 = race-record byte +2 of the
stride-0x1ee diplomacy table at 0x12e16 (t425b F6, same byte, independent
census). This script answers ONE question: is T18[race] SAVE-STABLE across
the banked corpus (per race index), i.e. portable as cited data?

READ PATH (pointer law OQ-011 CLOSED, docs/re/r1-savestate.md): runtime X
-> ZIP member index B + 0x82bb0 + X, B via r1_sav_scan anchor vote.
VALIDATION per save: race row byte+0 == row index i for present rows
(t425b validation), rows 5/6 may be 0xFF-absent.

usage: tSYSSCR9m_t18.py [dir ...]   (default: all work/r1/bank-*/save)
exit 0 = census produced; 1 = nothing decoded.
"""
import glob
import os
import struct
import sys
import zipfile
from collections import Counter, defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
from r1_sav_scan import build_anchors, find_base  # noqa: E402

NEEDLE = os.path.join(ROOT, "work", "ascend_payload.bin")
STRIDE = 0x1EE
RACE_BASE = 0x12E16          # row base; byte+2 = T18 colour byte
T18_OFF = 0x12E18
MEMBER_OF_CODE = 0x82BB0
NROW = 7                     # loop bound 0xd82 = 7*0x1ee (t425b F6(i))


def t18_of(mem, pay):
    anch = build_anchors(pay)
    votes, _ = find_base(mem, anch)
    if not votes or votes.most_common(1)[0][1] < 5:
        return None, None
    B = votes.most_common(1)[0][0]
    base_member = B + MEMBER_OF_CODE + RACE_BASE
    rows = []
    for i in range(NROW):
        off = base_member + STRIDE * i
        if off + 0x10 > len(mem):
            return B, None
        b0, b2 = mem[off], mem[off + 2]
        rows.append((b0, b2))
    return B, rows


def main():
    if not os.path.exists(NEEDLE):
        print("harness: needle missing", NEEDLE)
        return 2
    pay = open(NEEDLE, "rb").read()
    if len(sys.argv) > 1:
        dirs = sys.argv[1:]
    else:
        dirs = sorted(glob.glob(os.path.join(ROOT, "work", "r1", "bank-*")))
        dirs = [d for d in dirs
                if os.path.isdir(os.path.join(d, "save"))
                or glob.glob(os.path.join(d, "*.sav"))]
    per_run = defaultdict(list)          # run dir -> list of (save, rows)
    ok = bad = 0
    for d in dirs:
        savedir = os.path.join(d, "save")
        if not os.path.isdir(savedir):
            savedir = d          # banks hold *.sav directly
        for f in sorted(x for x in os.listdir(savedir) if x.endswith(".sav")):
            try:
                mem = zipfile.ZipFile(os.path.join(savedir, f)).read("Memory")
            except Exception:
                continue
            B, rows = t18_of(mem, pay)
            if rows is None:
                bad += 1
                continue
            ok += 1
            per_run[os.path.basename(d)].append((f, rows))
    print(f"saves decoded {ok} undecodable {bad} runs {len(per_run)}")
    # per-race value distribution over ALL saves
    per_race = [Counter() for _ in range(NROW)]
    present_bad = 0
    for run, lst in per_run.items():
        for f, rows in lst:
            for i, (b0, b2) in enumerate(rows):
                per_race[i][b2] += 1
                if b0 != i and b0 != 0xFF:
                    present_bad += 1
    print("per-race T18 distribution (byte+2) over all decoded saves:")
    for i in range(NROW):
        print(f"  race {i}: {dict(sorted(per_race[i].items()))}")
    # per-run stability: does any run disagree internally, do runs disagree?
    run_val = {}
    print("per-run vectors (race0..6):")
    disagree_runs = set()
    for run in sorted(per_run):
        vecs = Counter()
        for f, rows in per_run[run]:
            vecs[tuple(b2 for _, b2 in rows)] += 1
        for v, n in vecs.items():
            print(f"  {run}: {v} x{n}")
        run_val[run] = vecs
        if len(vecs) > 1:
            disagree_runs.add(run)
    allvecs = Counter()
    for run, vecs in run_val.items():
        for v in vecs:
            allvecs[v] += 1
    print("DISTINCT VECTORS across corpus:", dict(allvecs))
    print("runs with internal disagreement:", sorted(disagree_runs) or "NONE")
    print("byte+0 != row idx and != 0xFF violations:", present_bad)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
