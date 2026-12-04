#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYSSCR-11 — KNOWN-TECH MASK FIELD CENSUS (OQ-016 residue (1)).

FIELD (pinned this session, docs/re/_wip_tSYSSCR11.md F1): the per-row
per-race OWNED mask byte is rec+0x4a of the stride-0x4b restree runtime
record = ds:0x7478e + 0x4b*i (save member = B + 0x82bb0 + that, pointer law
OQ-011). Three banked spellings (0x7478e / 0x74743+i*0x4b / dword[rec+0x47]
>>24) are ONE byte: the cheat body 0x47853 read + 0x4785f post-increment
write, and the legality reader 0x46d73 `sar eax,0x18` top-byte, all land on
0x7478e+0x4b*i. Mirror byte rec+0x4b (0x7478f+0x4b*i) is written ONLY in
pair with +0x4a (0x46c4d+0x46c5d, 0x46f55+0x46f64, 0x4785f) and has exactly
ONE reader in the image (0x4843d research-window node-art state).

QUESTIONS THIS CENSUS ANSWERS (decides whether the port's known-tech seeding
needs the field, and whether the mask semantics are PROVEN not merely
corroborated):
  Q1 count word == 66 and rows 66..99 mask bytes ZERO (variant rows never
     loaded per research.md 6c -> their mask bytes must stay 0).
  Q2 MIRROR LAW: byte(+0x4b) == byte(+0x4a) for every row/save (they are
     written in pairs; a divergence would name a second semantic).
  Q3 STABLE-ONSET LAW: per (run dir, race, row) the bit is 0 for a turn
     prefix then 1 for a suffix — never re-clears. Monotone growth = the
     "known tech" semantics; re-clearing would break it.
  Q4 BOOT LAW: every save at turn <= 1 (fresh campaign) has an ALL-ZERO mask
     for every race (the port seeds zero known techs per tPF8; this widens
     tPF8's 72 saves to the whole corpus).
  Q5 STRICT-AND PREREQ CLOSURE per race (owned row i => every in-play prereq
     q<66 owned). t326 measured 10 violations / 110 edges on 1 save; the
     corpus number decides whether the mask is the legality input (a
     violation-free law) or something looser. Report the violating (row,
     prereq, race) set verbatim and whether violations CO-OCCUR with the
     free-tech grant path (0x46f4f marks owned WITHOUT the 0x46d3c prereq
     check — aicode.md t203 S1: grants bypass the prereq chain BY DESIGN, so
     violations are EXPECTED only for granted rows).
  Q6 per-race bit-count vs turn: the growth curve shape (sanity, cheap).

Exit 0 = census produced a verdict; 2 = harness broken.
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
MEMBER_OF_CODE = 0x82BB0
MASK_BASE = 0x7478E          # rec+0x4a of row 0 (record base 0x74744+2)
MIRROR_BASE = 0x7478F         # rec+0x4b
COUNT_W = 0x74744
TURN_PHYS = 0x254E10
IMG = 0x1BF450
STRIDE = 0x4B
NROW = 100                   # capacity 100 (research.md S6: cap min(parsed,100))
NROW_INPLAY = 66


def restree_rows():
    rows = []
    started = False
    for ln in open(os.path.join(ROOT, "extracted/ascend00/restree.txt"),
                   errors="replace"):
        parts = ln.split()
        if not parts:
            continue
        if parts[0] == "66":
            started = True
            continue
        if not started:
            continue
        nums = []
        ok = True
        for x in parts[1:]:
            if not x.isdigit():
                ok = False
                break
            nums.append(int(x))
        if not ok or len(nums) < 2:
            continue
        pre = []
        for n in nums[2:]:
            if n == 255:
                break
            pre.append(n)
        rows.append((parts[0], pre))
    return rows[:66]


def save_dirs():
    pats = [os.path.join(ROOT, "work/r1/playcap/save/*.sav")]
    pats += glob.glob(os.path.join(ROOT, "work/r1/*/save/*.sav"))
    pats += glob.glob(os.path.join(ROOT, "work/r1/*/*.sav"))
    seen, out = set(), []
    for pat in pats:
        for p in sorted(glob.glob(pat)):
            rp = os.path.realpath(p)
            if rp not in seen:
                seen.add(rp)
                out.append(p)
    return out


def main():
    if not os.path.exists(NEEDLE):
        print("harness: needle missing", NEEDLE)
        return 2
    pay = open(NEEDLE, "rb").read()
    anch = build_anchors(pay)
    rows = restree_rows()
    names = {i: rows[i][0] for i in range(len(rows))}
    saves = save_dirs()
    print(f"restree rows parsed {len(rows)}; candidate saves {len(saves)}")

    recs = []          # (run, path, turn, count, masks[100], mirror[100])
    bad = noanchor = 0
    for p in saves:
        try:
            mem = zipfile.ZipFile(p).read("Memory")
        except Exception:
            bad += 1
            continue
        votes, _ = find_base(mem, anch)
        if not votes or votes.most_common(1)[0][1] < 5:
            noanchor += 1
            continue
        B = votes.most_common(1)[0][0]
        DB = B + MEMBER_OF_CODE
        try:
            cnt = struct.unpack_from("<H", mem, DB + COUNT_W)[0]
            # turn counter uses the H-map law (member = B + X - IMG), NOT the
            # data-segment law: verified this session on playcap 58..60.sav —
            # B+0x254E10-IMG -> 1086 (correct), B+0x82bb0+0x254E10 -> 0.
            turn = struct.unpack_from("<H", mem, B + TURN_PHYS - IMG)[0]
            base_off = DB + MASK_BASE
            if base_off + STRIDE * NROW > len(mem):
                noanchor += 1
                continue
            masks = [mem[base_off + STRIDE * i] for i in range(NROW)]
            mirr = [mem[DB + MIRROR_BASE + STRIDE * i] for i in range(NROW)]
        except Exception:
            bad += 1
            continue
        run = os.path.relpath(os.path.dirname(p), os.path.join(ROOT, "work/r1"))
        recs.append((run, p, turn, cnt, masks, mirr))
    print(f"decoded {len(recs)} saves; unreadable {bad}; no-anchor {noanchor}")
    if not recs:
        return 2

    # Q1 count word + variant rows
    c_hist = collections.Counter(r[3] for r in recs)
    print(f"Q1 count word hist: {dict(c_hist)}")
    bad_variant = [r for r in recs if any(r[4][NROW_INPLAY:])]
    nz = collections.Counter()
    for r in bad_variant:
        for i in range(NROW_INPLAY, NROW):
            if r[4][i]:
                nz[i] += 1
    print(f"Q1 saves with NONZERO variant-row (66..99) mask byte: "
          f"{len(bad_variant)}/{len(recs)} rows={dict(nz)}")

    # Q2 mirror law
    mir_mismatch = []
    for r in recs:
        d = [i for i in range(NROW) if r[4][i] != r[5][i]]
        if d:
            mir_mismatch.append((r[1], d[:6], len(d)))
    print(f"Q2 mirror(+0x4b) != owned(+0x4a): {len(mir_mismatch)}/{len(recs)} saves")
    for m in mir_mismatch[:8]:
        print("   ", os.path.relpath(m[0], ROOT), "ndiff", m[2], "rows", m[1])

    # Q3 stable-onset per (run, race, row)
    by_run = collections.defaultdict(list)
    for r in recs:
        by_run[r[0]].append(r)
    nonmono = collections.Counter()
    nonmono_ex = []
    runs_multi = 0
    for run, rs in by_run.items():
        if len(rs) < 2:
            continue
        runs_multi += 1
        rs.sort(key=lambda r: (r[2], r[1]))
        for race in range(8):
            prev = {}
            for r in rs:
                for i in range(NROW_INPLAY):
                    b = (r[4][i] >> race) & 1
                    if i in prev and prev[i] == 1 and b == 0:
                        nonmono[race] += 1
                        if len(nonmono_ex) < 12:
                            nonmono_ex.append(
                                (run, os.path.basename(r[1]), r[2], race, i,
                                 names.get(i, "?")))
                    prev[i] = b
    print(f"Q3 runs with >=2 saves: {runs_multi}; RE-CLEAR events "
          f"(bit 1->0 across turn order): {sum(nonmono.values())} "
          f"per-race {dict(nonmono)}")
    for e in nonmono_ex:
        print("    reclear:", e)

    # Q4 boot law
    boots = [r for r in recs if r[2] <= 1]
    dirty = [(os.path.relpath(r[1], ROOT), r[2],
              [i for i in range(NROW_INPLAY) if r[4][i]]) for r in boots]
    dirty = [d for d in dirty if d[2]]
    print(f"Q4 turn<=1 saves: {len(boots)}; with ANY nonzero mask: {len(dirty)}")
    for d in dirty[:10]:
        print("    boot-nonzero:", d[0], "turn", d[1], "rows", d[2][:12])

    # Q5 strict-AND prereq closure
    tot = viol = 0
    vset = collections.Counter()
    vexample = {}
    for r in recs:
        for race in range(8):
            owned = {i for i in range(NROW_INPLAY) if (r[4][i] >> race) & 1}
            if not owned:
                continue
            for i in owned:
                for q in rows[i][1]:
                    if q >= NROW_INPLAY:
                        continue
                    tot += 1
                    if q not in owned:
                        viol += 1
                        vset[(i, q, race)] += 1
                        vexample.setdefault((i, q, race),
                                            os.path.relpath(r[1], ROOT))
    print(f"Q5 strict-AND closure: {tot} checks {viol} violations "
          f"({100.0*viol/max(tot,1):.2f}%) distinct (row,pre,race) triples "
          f"{len(vset)}")
    for (i, q, race), c in vset.most_common(15):
        print(f"    {c:6d}x tech {i} {names.get(i,'?')!r} race{race} "
              f"missing prereq {q} {names.get(q,'?')!r} "
              f"eg {vexample[(i,q,race)]}")
    # rows appearing in violations vs rows never violating
    viol_rows = collections.Counter(i for (i, q, race) in vset)
    print(f"Q5 distinct violating TECH rows: {sorted(viol_rows)}")

    # Q6 growth curve
    print("Q6 owned-row count per race by turn bucket (max over saves in bucket):")
    buck = collections.defaultdict(lambda: [0] * 8)
    for r in recs:
        b = min(r[2] // 50, 20)
        for race in range(8):
            n = sum(1 for i in range(NROW_INPLAY) if (r[4][i] >> race) & 1)
            buck[b][race] = max(buck[b][race], n)
    for b in sorted(buck):
        print(f"    turn {b*50:4d}..{b*50+49:<4d} " +
              " ".join(f"r{race}={buck[b][race]:2d}" for race in range(8)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
