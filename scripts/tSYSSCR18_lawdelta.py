#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSYSSCR-18: DISCRIMINATE THE TWO READINGS OF FUN_0039b28 ON THE SAVE CORPUS.

tSYSSCR-17 banked the chooser score as
    (byte0 >= 2) ? +2 : (trait ? +1 : 0)                     [LAW-A "stale"]
Re-reading 0x39b28..0x39b69 verbatim the +1 leg is gated on `test cl,cl / je`
(0x39b3a/0x39b3c), i.e. it fires ONLY for byte0 == 0 (barren), while byte0 == 1
falls through to an UNCONDITIONAL `inc eax`:
    2*#{>=2} + 1*#{==1} + (trait ? 1*#{==0} : 0)              [LAW-B "corrected"]
With the measured trait byte +0x19d == 0 on every observed race (tSYSSCR-17),
LAW-B for the live races = 2*rich + 1*class1.

tSYSSCR17_argmax_endstate.py reports ~the same T1 match rate under both, which
is only meaningful if the two laws RARELY disagree on the argmax (or if ties
dominate and the lowest-index tie-break hides the difference). This script
MEASURES the discriminator directly, per non-home star, over the corpus:

  D1  argmax(LAW-A) vs argmax(LAW-B) agreement, and the tie structure under
      each (unique max vs tie -> lowest index).
  D2  ON TIED-UNDER-A stars (the only stars where the laws can differ): which
      law's argmax is the planet the game actually gave the owner?  That is the
      discriminating population; on unique-max-under-A stars LAW-B can still
      differ by breaking A's tie, so D2 splits by A-tie / B-tie.
  D3  score-distribution sanity: is score == nonbarren + rich (the LAW-B
      identity vs capBase = nonbarren/3+5, 0x37f8b) consistent with the +0x18
      slot count, i.e. does LAW-B ever exceed the cell count?

No port code involved; read-only over work/r1/**/*.sav.
"""
import collections
import glob
import os
import struct as st
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_slot as S
import r270_homeplace as HP

OFF = 0x82bb0


def scores(mem, recbase):
    """Return (count, n_ge2, n_eq1, n_eq0) for one planet record, or None."""
    try:
        ptr = st.unpack_from("<I", mem, recbase + 0x10)[0] + 0x88
        cnt = st.unpack_from("<H", mem, recbase + 0x18)[0]
    except Exception:
        return None
    if cnt == 0 or cnt > 64 or ptr + 4 * cnt > len(mem):
        return None
    ge2 = eq1 = eq0 = 0
    for i in range(cnt):
        b = mem[ptr + 4 * i]
        if b >= 2:
            ge2 += 1
        elif b == 1:
            eq1 += 1
        else:
            eq0 += 1
    return cnt, ge2, eq1, eq0


def argmax(vals):
    """vals: list of (score, valid). Returns (index, n_tied_at_best)."""
    best = None
    idx = None
    for i, v in enumerate(vals):
        if v is None:
            continue
        if best is None or v > best:
            best, idx = v, i
    if idx is None:
        return None, 0
    tied = sum(1 for v in vals if v is not None and v == best)
    return idx, tied


def analyse(path, anch):
    try:
        mem = zipfile.ZipFile(path).read("Memory")
    except Exception:
        return None
    B = S.base_of(mem, anch)
    if B is None:
        return None
    H = B - 0x1BF450
    races = st.unpack_from("<H", mem, B + OFF + 0x13b98)[0]
    k0, names = HP.chain(mem, H)
    if len(names) < 45 or k0 is None:
        return None
    homes = {}
    for r in range(min(races, 8)):
        ptr = st.unpack_from("<I", mem, B + OFF + 0x12e1d + r * 0x1ee)[0]
        rel = ptr - (k0 - 0x1C)
        if ptr and 0 <= rel and rel % HP.STRIDE_S == 0:
            kk = rel // HP.STRIDE_S
            if kk < min(st.unpack_from("<H", mem, B + OFF + 0x16145)[0], len(names)):
                homes[r] = kk

    def base(k):
        return k0 + k * HP.STRIDE_S - 0x1C

    rows = []
    for k in range(min(len(names), st.unpack_from("<H", mem, B + OFF + 0x16145)[0])):
        slots = []
        for i in range(5):
            v = st.unpack_from("<I", mem, base(k) + 0x46 + 4 * i + H)[0]
            oo = v - ((HP.PLANET_HINT - 0x24) & 0xFFFFFFFF)
            bad = not (0 <= oo < 400 * HP.STRIDE_P) or oo % HP.STRIDE_P
            if bad:
                slots.append(None)
                continue
            p = HP.PLANET_HINT + (oo // HP.STRIDE_P) * HP.STRIDE_P + H
            z = mem[p:p + 30].find(b"\x00")
            if not (0 <= z <= 25) or mem[p:p + z].decode("ascii", "replace"
                                                         ).rsplit(" ", 1)[0] != names[k]:
                slots.append(None)
                continue
            sc = scores(mem, p - 0x24)
            slots.append(None if sc is None else
                         {"owner": mem[p + 0x33], "cnt": sc[0], "ge2": sc[1],
                          "eq1": sc[2], "eq0": sc[3],
                          "a": 2 * sc[1],                      # LAW-A trait-dead
                          "b": 2 * sc[1] + sc[2]})             # LAW-B trait-dead
        rows.append({"k": k, "name": names[k], "slots": slots})
    return {"homes": homes, "rows": rows}


def main():
    pay = S.load_payload(".")
    anch = S.anchors_cached(".", pay)
    runs = collections.defaultdict(list)
    for p in sorted(glob.glob("work/r1/**/*.sav", recursive=True)):
        run = p.split("/save/")[0].split("/ck/")[0].split("/ring-final/")[0]
        runs[run].append(p)
    targets = [(run, ps[-1]) for run, ps in sorted(runs.items())]
    for run in ("work/r1/r1ad-20261011-132306", "work/r1/r1ad-20261011-180908"):
        targets += [(run, p) for p in sorted(glob.glob(run + "/ck/*.sav"))]

    d1 = collections.Counter()
    d2 = collections.Counter()
    d3 = collections.Counter()
    examples = []
    n_saved = 0
    for run, p in targets:
        a = analyse(p, anch)
        if a is None:
            continue
        n_saved += 1
        for row in a["rows"]:
            slots = row["slots"]
            valid = [i for i, s in enumerate(slots) if s is not None]
            if len(valid) < 2:
                continue
            by_owner = collections.defaultdict(list)
            for i in valid:
                if slots[i]["owner"] != 255:
                    by_owner[slots[i]["owner"]].append(i)
            others = [i for i in valid if slots[i]["owner"] == 255]
            for o, owned in by_owner.items():
                if a["homes"].get(o) == row["k"] or len(owned) != 1 or not others:
                    continue
                avail = [i for i in valid if slots[i]["owner"] in (o, 255)]
                va = [slots[i]["a"] if i in avail else None for i in range(len(slots))]
                vb = [slots[i]["b"] if i in avail else None for i in range(len(slots))]
                ia, ta = argmax(va)
                ib, tb = argmax(vb)
                d1["total"] += 1
                d1["tie_A"] += (ta > 1)
                d1["tie_B"] += (tb > 1)
                d1["argmax_agree"] += (ia == ib)
                d1["A_tie_B_unique"] += (ta > 1 and tb == 1)
                # D2: the discriminating population = laws disagree.
                if ia != ib:
                    d2["disagree"] += 1
                    d2["A_matches_owner"] += (ia == owned[0])
                    d2["B_matches_owner"] += (ib == owned[0])
                    d2["neither"] += (ia != owned[0] and ib != owned[0])
                    if len(examples) < 10:
                        examples.append((os.path.basename(run) if "/" not in run
                                         else run.split("/")[-1], os.path.basename(p),
                                         row["name"], owned[0], ia, ib,
                                         [(i, slots[i]["a"], slots[i]["b"])
                                          for i in valid]))
                # D3: LAW-B identity score == nonbarren + rich, bounded by cells.
                for i in valid:
                    s = slots[i]
                    d3["cells"] += 1
                    d3["b_exceeds_cells"] += (s["b"] > s["cnt"])
                    d3["b_eq_cnt"] += (s["b"] == s["cnt"])
                    d3["barren_present"] += (s["eq0"] > 0)
    print(f"saves analysed {n_saved} (targets {len(targets)})")
    print("D1 argmax structure (singleton non-home owned, avail = own+unowned):")
    tot = max(1, d1["total"])
    for k in ("total", "tie_A", "tie_B", "argmax_agree", "A_tie_B_unique"):
        print(f"   {k:16s} {d1[k]:6d}  {100.0*d1[k]/tot:5.1f}%")
    print("D2 THE DISCRIMINATOR (stars where LAW-A and LAW-B argmax differ):")
    dt = max(1, d2["disagree"])
    for k in ("disagree", "A_matches_owner", "B_matches_owner", "neither"):
        print(f"   {k:16s} {d2[k]:6d}  {100.0*d2[k]/dt:5.1f}% of disagreements")
    print("D3 LAW-B score bound (score_b = 2*rich + class1 over +0x18 slots):")
    ct = max(1, d3["cells"])
    for k in ("cells", "b_exceeds_cells", "b_eq_cnt", "barren_present"):
        print(f"   {k:16s} {d3[k]:6d}  {100.0*d3[k]/ct:5.1f}%")
    print("D2 examples (run, save, star, ownedIdx, argA, argB, [(i, scoreA, scoreB)]):")
    for e in examples:
        print("  ", e)
    return 0


if __name__ == "__main__":
    sys.exit(main())
