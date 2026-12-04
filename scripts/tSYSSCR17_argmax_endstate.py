#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSYSSCR-17 PASS 4: TEST THE CITED COLONISATION TARGET LAW ON END STATES.

Pass 2 proved the corpus holds NO genuine mid-game landing transitions (all
872 delta events sit on a run's FIRST save transition turn0->midgame: the
captures are short), so the landing ORDER cannot be observed. But the cited
chooser score FUN_0039b28 reads only STATIC terrain bytes (slot dword byte0,
income-law.md S6g slot shape), so the LAW IS TESTABLE ON END STATES:

  FUN_004105c 0x410e3..0x41116 (cited): among the star's UNOWNED planet
    records ([planet+0x57]==0xff), pick ARGMAX of score(planet); ties -> the
    LOWEST orbit index (0x4110d `jbe` skips equal scores).
  FUN_0039b28 0x39b28..0x39b69 (cited): score = sum over slot array of
    (terrain byte0 >= 2) ? +2 : (trait-gate ? +1 : 0); trait gate = race row
    byte +0x19d == 2 (0x410d1 setne/dec -> ebp=-1 -> +1 leg live).

TESTS (per non-home star, per owner):
  T1 m==1 (owner holds exactly ONE planet at a star it does not home):
     owned planet's score == max over the star's planets; on ties the owned
     one is the LOWEST-index max scorer. (First colonisation = argmax over
     all planets; nobody else present.)
  T2 m>=2: the owner's set == the m highest-scoring planets under the same
     tie-break (successive colonisations each took the remaining argmax).
  T3 NEGATIVE CONTROL: the port's default (record 0) — how often would orbit
     0 be the argmax? That measures what the port's colonisedOrbit()==0
     abstraction costs under the cited law.
Slot-array idiom VERBATIM r1_cb_picker_law.py:100:
  ptr = u32[recbase+0x10] + 0x88 ; count WORD[recbase+0x18] ; byte0 = terrain.
"""
import glob
import json
import os
import struct as st
import sys
import zipfile
import collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_slot as S
import r270_homeplace as HP

OFF = 0x82bb0
# Which score reading the trait-dead races are scored with (see score()).
LAW = int(os.environ.get("T17_LAW", "2"))


def analyse(path, anch):
    try:
        mem = zipfile.ZipFile(path).read("Memory")
    except Exception:
        return None
    B = S.base_of(mem, anch)
    if B is None:
        return None
    H = B - 0x1BF450
    turn = st.unpack_from("<I", mem, B + OFF + 0x12e10)[0]
    T = st.unpack_from("<H", mem, B + OFF + 0x16145)[0]
    races = st.unpack_from("<H", mem, B + OFF + 0x13b98)[0]
    k0, names = HP.chain(mem, H)
    if len(names) < 45 or k0 is None:
        return None

    def base(k):
        return k0 + k * HP.STRIDE_S - 0x1C

    def score(recbase):
        try:
            ptr = st.unpack_from("<I", mem, recbase + 0x10)[0] + 0x88
            cnt = st.unpack_from("<H", mem, recbase + 0x18)[0]
        except Exception:
            return None
        if cnt == 0 or cnt > 64 or ptr + 4 * cnt > len(mem):
            return None
        # tSYSSCR-18 CORRECTION: the banked law ("class>=2 -> +2 else +1 iff
        # trait") MISREAD 0x39b3a. Verbatim: `mov cl,[edx]` (zero-ext) ->
        # `cmp ecx,2 / jl` -> class>=2: add 2; class<2 falls to `test cl,cl`:
        #   je  -> class==0 (BARREN) -> +1 iff trait-live (ebp!=0)
        #   else-> class==1          -> +1 UNCONDITIONALLY
        # so the trait leg is BARREN-ONLY. mode0 = stale banked law (kept for
        # the delta record), mode1 = trait-live variant, mode2 = CORRECT law
        # for the measured trait-dead races (byte0==0 -> +0).
        s0 = s1 = s2 = s3 = 0
        for i in range(cnt):
            b = mem[ptr + 4 * i]
            if b >= 2:
                s0 += 2
                s1 += 2
                s2 += 2
                s3 += 2
            elif b == 1:
                s1 += 1
                s2 += 1
                s3 += 1
            else:                       # barren (byte0 == 0)
                s1 += 1
                s3 += 1                 # only when the trait leg is LIVE
        # mode 0 = STALE banked law (class<2 -> 0 for trait-dead)
        # mode 1 = barren+1 (the trait-live reading; the tSYSSCR-17 script's
        #          "trait==2" branch, which its wrong row base never selected)
        # mode 2 = CORRECTED law, trait-dead coloniser (barren +0, class1 +1)
        # mode 3 = CORRECTED law, trait-LIVE coloniser SA_BuildOnBlack (+1 barren)
        return (s0, s1, s2, s3)

    # tSYSSCR-18 F6 FIX: the race-row base is 0x12e16 (aicode.md 8.2 "esi =
    # 0x12e16 + ds:0x7458e*0x1ee"; diplomacy.md:667 pins 0x12fb3 = row+0x19d
    # measured 20/20; r270_homeplace.py:129 home ptr 0x12e1d == row+7). The
    # tSYSSCR-17 read used 0x12e10 = THE TURN COUNTER (r1_slot.py:92) -> read
    # row+0x197, six bytes low, always 0, which is what produced the wrong
    # "trait leg dead for all races" conclusion. Identity dword[row+0x19a]
    # >>24 == row+0x19d verified 4881/4881 (scripts/tSYSSCR18_traitbase.py).
    traits = {}
    for r in range(min(races, 8)):
        traits[r] = mem[B + OFF + 0x12e16 + r * 0x1ee + 0x19d]
    homes = {}
    for r in range(min(races, 8)):
        ptr = st.unpack_from("<I", mem, B + OFF + 0x12e1d + r * 0x1ee)[0]
        rel = ptr - (k0 - 0x1C)
        if ptr and 0 <= rel and rel % HP.STRIDE_S == 0:
            kk = rel // HP.STRIDE_S
            if kk < min(T, len(names)):
                homes[r] = kk
    rows = []
    for k in range(min(T, len(names))):
        slots = []
        for i in range(5):
            v = st.unpack_from("<I", mem, base(k) + 0x46 + 4 * i + H)[0]
            oo = v - ((HP.PLANET_HINT - 0x24) & 0xFFFFFFFF)
            if not (0 <= oo < 400 * HP.STRIDE_P) or oo % HP.STRIDE_P:
                slots.append(None)
                continue
            j = oo // HP.STRIDE_P
            p = HP.PLANET_HINT + j * HP.STRIDE_P + H
            z = mem[p:p + 30].find(b"\x00")
            if not (0 <= z <= 25):
                slots.append(None)
                continue
            if mem[p:p + z].decode("ascii", "replace").rsplit(" ", 1)[0] != names[k]:
                slots.append(None)
                continue
            slots.append({"owner": mem[p + 0x33], "score": score(p - 0x24)})
        slots = [s for s in slots]
        rows.append({"k": k, "name": names[k], "slots": slots})
    return {"turn": turn, "rows": rows, "homes": homes, "traits": traits}


def argmax(slots, mode, cand):
    """cited tie-break: strict > keeps first (lowest index) max."""
    best = None
    bi = None
    for i in sorted(cand):
        s = slots[i]
        if s is None or s["score"] is None:
            continue
        v = s["score"][mode]
        if best is None or v > best:
            best, bi = v, i
    return bi


def main():
    pay = S.load_payload(".")
    anch = S.anchors_cached(".", pay)
    runs = collections.defaultdict(list)
    for p in sorted(glob.glob("work/r1/**/*.sav", recursive=True)):
        run = p.split("/save/")[0].split("/ck/")[0].split("/ring-final/")[0]
        runs[run].append(p)
    # LATE-GAME STRATUM: the last save of each run + every save of the long
    # checkpoint runs (colonisation-rich); cap total analysed saves.
    targets = []
    for run, ps in sorted(runs.items()):
        targets.append((run, ps[-1]))
    for run in ("work/r1/r1ad-20261011-132306", "work/r1/r1ad-20261011-180908"):
        targets += [(run, p) for p in sorted(glob.glob(run + "/ck/*.sav"))]
    print(f"targets: {len(targets)} saves ; trait-dead score mode index = {LAW}"
          f" (0=stale banked, 2=CORRECTED 0x39b3a barren-only trait leg)")

    t1 = collections.Counter()
    t2 = collections.Counter()
    t3 = collections.Counter()
    trait_hist = collections.Counter()
    mism_c = collections.Counter()
    n_saved = 0
    mism = []
    for run, p in targets:
        a = analyse(p, anch)
        if a is None:
            continue
        n_saved += 1
        for row in a["rows"]:
            slots = row["slots"]
            valid = [i for i, s in enumerate(slots)
                     if s is not None and s["score"] is not None]
            if len(valid) < 2:
                continue
            by_owner = collections.defaultdict(list)
            for i in valid:
                o = slots[i]["owner"]
                if o != 255:
                    by_owner[o].append(i)
            others = [i for i in valid if slots[i]["owner"] == 255]
            for o, owned in by_owner.items():
                if a["homes"].get(o) == row["k"]:
                    continue          # home star: 0x239af law, not this one
                # LAW selector: index 1 = trait-live leg (byte0==0 counts +1),
                # index 0 = the STALE banked reading (class<2 counts 0), index
                # 2 = CORRECTED law for trait-dead races (0x39b3a: class==1 +1
                # unconditional, barren +0). tSYSSCR-18 runs the script twice,
                # T17_LAW=0 (reproduce the banked numbers) and T17_LAW=2.
                # Trait leg selector, per COLONISER (tSYSSCR-18 F6: row base
                # fixed to 0x12e16, so this now selects the real ability).
                mode = 3 if a["traits"].get(o) == 2 else LAW
                trait_hist[(o, a["traits"].get(o))] += 1
                if not others:
                    # every planet owned -> argmax test impossible; count only
                    t3["all_owned"] += 1
                    continue
                # candidate set at colonisation time = this owner's planets
                # + still-unowned planets (other owners took theirs EARLIER;
                # the score reads STATIC terrain bytes, so their terrain is
                # still readable, they were simply not eligible).
                avail = [i for i in valid
                         if slots[i]["owner"] == o or slots[i]["owner"] == 255]
                if len(owned) == 1:
                    am = argmax(slots, mode, avail)
                    t1["total"] += 1
                    # tSYSSCR-18: per-owner split -- the trait leg is LIVE only
                    # for ability 2 (SA_BuildOnBlack); owner 0 measured ability
                    # 19/0/20 (dead), owner 1 measured ability 2 (LIVE, 838
                    # save-star pairs, scripts/tSYSSCR18_traitbase.py).
                    t1[f"total_abil{a['traits'].get(o)}"] += 1
                    if am == owned[0]:
                        t1[f"match_abil{a['traits'].get(o)}"] += 1
                    if am == owned[0]:
                        t1["argmax_match"] += 1
                    elif slots[owned[0]]["score"][mode] == slots[am]["score"][mode]:
                        t1["tie_lower_index_only"] += 1
                    else:
                        t1["strict_mismatch"] += 1
                        mk = (run.split("/")[-1].rsplit("-2026", 1)[0],
                              row["name"], o)
                        mism_c[mk] += 1
                        if len(mism) < 12:
                            mism.append((run.split("/")[-1], row["name"], o,
                                         owned, [(i, slots[i]["score"][mode])
                                                 for i in valid]))
                    # T3: what would orbit 0 (the port default) have picked?
                    t3["orbit0_is_argmax"] += (valid[0] == am)
                    t3["total"] += 1
                else:
                    # T2: greedy top-m over the candidates that WERE available
                    # at colonisation time = this owner's planets + still-
                    # unowned planets (other owners' planets were taken before).
                    rem = [i for i in valid
                           if slots[i]["owner"] == o or slots[i]["owner"] == 255]
                    picked = []
                    for _ in range(len(owned)):
                        am = argmax(slots, mode, rem)
                        if am is None:
                            break
                        picked.append(am)
                        rem.remove(am)
                    t2["total"] += 1
                    t2["set_match"] += (sorted(picked) == sorted(owned))
                    t2["score_multiset_match"] += (
                        sorted(slots[i]["score"][mode] for i in picked) ==
                        sorted(slots[i]["score"][mode] for i in owned))
    print(f"saves analysed {n_saved}")
    print("trait byte +0x19d per (race,val) on non-home owned stars:",
          dict(sorted(trait_hist.items())))
    print(f"T1 m==1 argmax over all planets: {t1}")
    print(f"T2 m>=2 greedy top-m set equality: {t2}")
    print(f"T3 port-default orbit-0 == argmax: {t3}")
    print("strict-mismatch (run-family, star, race) counts:",
          mism_c.most_common(15))
    print("strict-mismatch AI-only (race!=0):",
          sum(v for k, v in mism_c.items() if k[2] != 0),
          " human(race 0):", sum(v for k, v in mism_c.items() if k[2] == 0))
    for m in mism:
        print("   MISMATCH", m)
    return 0


if __name__ == "__main__":
    sys.exit(main())
