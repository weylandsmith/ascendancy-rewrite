#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSYSSCR-18: THE +0x19d TRAIT-BYTE CENSUS WAS READ AT THE WRONG ROW BASE.

tSYSSCR-17 measured "trait byte +0x19d == 0 for EVERY owning race" and concluded
the FUN_0039b28 barren leg is DEAD for all observed races. That read used base
0x12e10 (the TURN counter, r1_slot.py:92) + r*0x1ee + 0x19d. The race-row base
is documented elsewhere:
  * docs/re/aicode.md 8.2: "esi = 0x12e16 + ds:0x7458e * 0x1ee (LOCAL race row)"
  * docs/re/diplomacy.md:667 (MEASURED 20/20 playcap saves): the scale-2 disp
    [eax*2 + 0x12fb3] with eax = 247*a IS diplo-row(a)+0x19d  =>  base =
    0x12fb3 - 0x19d = 0x12e16.
  * scripts/r270_homeplace.py:129 reads the HOME STAR POINTER at 0x12e1d +
    r*0x1ee == row+7 under that base (independently verified law).
So tSYSSCR-17 read row+0x197, six bytes low.

aicode.md 6.2 additionally pins the value: "+0x19d == byte+1 == dword[+0x19a]
>> 24 = 19/2/11/0 = Chamachies/Orfa/Ungooma/eliminated" in 60.sav, and
rewrite/src/game/species.h SpeciesAbility numbers BuildOnBlack = 2 — i.e. the
trait leg of the colonisation score (barren cells count +1) fires for the
BUILD-ON-BLACK race, which is exactly what the ability means. If true in the
corpus, the barren leg is NOT dead and the score law must carry it.

This probe re-reads the byte at BOTH bases across the corpus, cross-checks the
aicode.md dword[+0x19a]>>24 identity, and reports per-OWNER ability values on
stars those owners colonised (non-home), plus how many colonised-planet picks
the barren leg would flip. Read-only.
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
ROW_BASE_WRONG = 0x12E10   # what tSYSSCR17 used (the turn counter)
ROW_BASE_DOC = 0x12E16     # aicode.md 8.2 / diplomacy.md:667
ABILITY = {-1: "Unknown", 0: "SuperMarines", 1: "DoubleHull", 2: "BuildOnBlack",
           3: "KnowHomeWorlds", 4: "KnowRaces", 5: "HealShips", 6: "ForcePeace",
           7: "DoublePower", 8: "RepelAlienShips", 9: "SapAlienPower",
           10: "Cornucopia", 11: "BumpShipsInLanes", 12: "StealResearch",
           13: "ShieldPlanets", 14: "MoreMaxPop", 15: "KnowStarLanes",
           16: "BlockStarLanes", 17: "CauseWar", 18: "FastLaneTravel",
           19: "FreeResearch", 20: "IndustryBoost"}


def main():
    pay = S.load_payload(".")
    anch = S.anchors_cached(".", pay)
    runs = collections.defaultdict(list)
    for p in sorted(glob.glob("work/r1/**/*.sav", recursive=True)):
        run = p.split("/save/")[0].split("/ck/")[0].split("/ring-final/")[0]
        runs[run].append(p)
    targets = [(r, ps[-1]) for r, ps in sorted(runs.items())]
    for run in ("work/r1/r1ad-20261011-132306", "work/r1/r1ad-20261011-180908"):
        targets += [(run, p) for p in sorted(glob.glob(run + "/ck/*.sav"))]

    wrong_hist = collections.Counter()
    doc_hist = collections.Counter()
    identity_ok = collections.Counter()
    # per-save: which owners hold non-home colonised planets, and their ability
    owner_abil = collections.Counter()
    trait_live_saves = 0
    n_saved = 0
    for run, p in targets:
        try:
            mem = zipfile.ZipFile(p).read("Memory")
        except Exception:
            continue
        B = S.base_of(mem, anch)
        if B is None:
            continue
        n_saved += 1
        races = st.unpack_from("<H", mem, B + OFF + 0x13b98)[0]
        abils = {}
        for r in range(min(races, 8)):
            w = mem[B + OFF + ROW_BASE_WRONG + r * 0x1ee + 0x19d]
            d = mem[B + OFF + ROW_BASE_DOC + r * 0x1ee + 0x19d]
            hi = st.unpack_from("<I", mem, B + OFF + ROW_BASE_DOC + r * 0x1ee + 0x19a)[0] >> 24
            wrong_hist[w] += 1
            doc_hist[d] += 1
            identity_ok["dword19a_eq_doc" if d == hi else "dword19a_NE_doc"] += 1
            abils[r] = d
        if any(v == 2 for v in abils.values()):
            trait_live_saves += 1
        # owners present on non-home stars
        H = B - 0x1BF450
        T = st.unpack_from("<H", mem, B + OFF + 0x16145)[0]
        k0, names = HP.chain(mem, H)
        if k0 is None or len(names) < 45:
            continue
        homes = {}
        for r in range(min(races, 8)):
            ptr = st.unpack_from("<I", mem, B + OFF + 0x12e1d + r * 0x1ee)[0]
            rel = ptr - (k0 - 0x1C)
            if ptr and 0 <= rel and rel % HP.STRIDE_S == 0:
                homes[r] = rel // HP.STRIDE_S
        seen = set()
        for k in range(min(T, len(names))):
            for i in range(5):
                v = st.unpack_from("<I", mem, k0 + k * HP.STRIDE_S - 0x1C + 0x46 + 4 * i + H)[0]
                oo = v - ((HP.PLANET_HINT - 0x24) & 0xFFFFFFFF)
                if not (0 <= oo < 400 * HP.STRIDE_P) or oo % HP.STRIDE_P:
                    continue
                pp = HP.PLANET_HINT + (oo // HP.STRIDE_P) * HP.STRIDE_P + H
                z = mem[pp:pp + 30].find(b"\x00")
                if not (0 <= z <= 25):
                    continue
                if mem[pp:pp + z].decode("ascii", "replace").rsplit(" ", 1)[0] != names[k]:
                    continue
                o = mem[pp + 0x33]
                if o == 255 or homes.get(o) == k:
                    continue
                key = (o, abils.get(o, "NA"))
                if key not in seen:
                    seen.add(key)
                    owner_abil[key] += 1
    print(f"saves analysed {n_saved}")
    print("byte at WRONG base (0x12e10 row + 0x19d) histogram:",
          dict(sorted(wrong_hist.items())))
    print("byte at DOC base (0x12e16 row + 0x19d) histogram:",
          dict(sorted(doc_hist.items())))
    print("aicode.md identity dword[row+0x19a]>>24 == doc-base byte:",
          dict(identity_ok))
    print("saves where SOME race has ability 2 (BuildOnBlack -> barren leg LIVE):",
          f"{trait_live_saves}/{n_saved}")
    print("owners holding non-home colonised planets, by (owner, doc-base ability):")
    for (o, a), c in sorted(owner_abil.items()):
        nm = ABILITY.get(a if isinstance(a, int) else -1, f"?{a}")
        print(f"   owner {o} ability {a} ({nm}): {c} save-star pairs")
    return 0


if __name__ == "__main__":
    sys.exit(main())
