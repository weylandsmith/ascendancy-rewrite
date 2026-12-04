#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSYSSCR13-B: HOME-PLANET ORBIT CENSUS at turn<=2 (OQ-016 tail item B).

Question: the t295 docstring predicts home orbit k = rng % nplanets
(0x239af static reading) -> P(orbit=j | nlive=n) = 1/n. The pooled P4
histogram (all turns) is skewed to orbit I, but late saves are confounded:
`mine[0]` = LOWEST owned orbit, and colonization adds owned planets at the
home star, pulling mine[0] toward I. This census restricts to turn<=2
(pre-colonisation) rows, where mine[0] IS the home planet (owner byte set at
setup only for the home; colonisation takes >=1 turn).

For each early row: (orbit_index_of_home, nlive_at_home_star). Tests:
  H1 exact-home identification: at turn<=1 the race owns EXACTLY ONE planet
     at its home star (nlive_mine == 1); report violations (they are
     colonisation or law breakage, listed not hidden).
  H2 uniform-over-nplanets: pooled expectation E[count j] =
     sum_rows 1/nlive(row) for j <= nlive; chi-square vs observed.
  H3 always-orbit-I alternative: count orbits==I vs >I.

Laws/locators reused VERBATIM from scripts/r295_home_draw.py (keeper):
pointer law member = phys + H, H = B - 0x1BF450; star chain anchor
r270_homeplace.chain; home ptr row dword[state+0x12e1d + r*0x1ee]; planets
u32[5] @ base(k)+0x46+H; planet owner byte +0x33; name prefix match.
Exit 0 = census ran (verdict printed); 2 = harness error.
"""
import glob
import math
import os
import struct
import sys
import zipfile
import collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_sav_scan as SS
import r1_slot as S
import r270_homeplace as HP

OFF = 0x82bb0
ROM = {"I": 1, "II": 2, "III": 3, "IV": 4, "V": 5}


def rows_of(path, anch, pay):
    try:
        mem = zipfile.ZipFile(path).read("Memory")
    except Exception as e:
        return {"err": str(e)}
    B = S.base_of(mem, anch)
    if B is None:
        return {"err": "no-base"}
    turn = struct.unpack_from("<I", mem, B + OFF + 0x12e10)[0]
    T = struct.unpack_from("<H", mem, B + OFF + 0x16145)[0]
    races = struct.unpack_from("<H", mem, B + OFF + 0x13b98)[0]
    if turn == 0:
        return {"err": "turn0"}
    k0, names = HP.chain(mem, H := B - 0x1BF450)
    if len(names) < 45 or k0 is None:
        return {"err": "no-chain"}

    def base(k):
        return k0 + k * HP.STRIDE_S - 0x1C

    out = []
    for r in range(min(races, 8)):
        ptr = struct.unpack_from("<I", mem, B + OFF + 0x12e1d + r * 0x1ee)[0]
        rel = ptr - (k0 - 0x1C)
        if ptr == 0 or rel < 0 or rel % HP.STRIDE_S:
            continue
        k = rel // HP.STRIDE_S
        if k >= min(T, len(names)):
            continue
        sn = names[k]
        live = []
        for i in range(5):
            v = struct.unpack_from("<I", mem, base(k) + 0x46 + 4 * i + H)[0]
            oo = v - ((HP.PLANET_HINT - 0x24) & 0xFFFFFFFF)
            if not (0 <= oo < 400 * HP.STRIDE_P) or oo % HP.STRIDE_P:
                continue
            j = oo // HP.STRIDE_P
            p = HP.PLANET_HINT + j * HP.STRIDE_P + H
            z = mem[p:p + 30].find(b"\x00")
            if not (0 <= z <= 25):
                continue
            pn = mem[p:p + z].decode("ascii", "replace")
            if pn.rsplit(" ", 1)[0] != sn:
                continue
            live.append((pn, mem[p + 0x33], i))
        mine = [p for p in live if p[1] == r]
        if not mine:
            continue
        orbit = ROM.get(mine[0][0].rsplit(" ", 1)[1]) if " " in mine[0][0] else None
        out.append({"race": r, "k": k, "orbit": orbit, "nlive": len(live),
                    "nmine": len(mine)})
    return {"turn": turn, "T": T, "rows": out}


def main():
    pay = S.load_payload(".")
    anch = S.anchors_cached(".", pay)
    targets = []
    for run in sorted(glob.glob("work/r1/r1deep-*") + glob.glob("work/r1/r1ad-*")
                      + glob.glob("work/r1/bank-*")):
        sd = os.path.join(run, "save")
        if not os.path.isdir(sd):
            continue
        for f in sorted(glob.glob(sd + "/*.sav"), key=lambda f: os.stat(f).st_mtime):
            targets.append((os.path.basename(run), f))
    early = []
    seen_sigs = set()
    n_ok = 0
    for label, path in targets:
        r = rows_of(path, anch, pay)
        if "err" in r:
            continue
        n_ok += 1
        if r["turn"] <= 2:
            sig = (label, tuple((x["race"], x["k"], x["orbit"]) for x in r["rows"]))
            if sig in seen_sigs:
                continue
            seen_sigs.add(sig)
            early.append((label, r))
    print(f"saves decoded: {n_ok}; early(turn<=2) lineage rows: {len(early)}")
    viol = []
    orb = collections.Counter()
    nlv = collections.Counter()
    exp = collections.Counter()
    for label, r in early:
        for x in r["rows"]:
            if x["nmine"] != 1 or x["orbit"] is None:
                viol.append((label, x))
                continue
            orb[x["orbit"]] += 1
            nlv[x["nlive"]] += 1
            for j in range(1, x["nlive"] + 1):
                exp[j] += 1.0 / x["nlive"]
    n = sum(orb.values())
    print(f"usable home rows (race owns exactly 1 planet at home star): {n}")
    print("violations (nmine!=1 or unnamed):", len(viol))
    for v in viol[:10]:
        print("   ", v[0][:24], v[1])
    print("observed orbit hist:", dict(sorted(orb.items())))
    print("nlive hist:", dict(sorted(nlv.items())))
    print("expected under uniform-over-nplanets:",
          {j: round(exp[j], 2) for j in sorted(exp)})
    # chi2 only over j with expectation >= 1 (small-sample honesty)
    keys = sorted(j for j in exp if exp[j] >= 1.0)
    chi2 = sum((orb.get(j, 0) - exp[j]) ** 2 / exp[j] for j in keys)
    df = len(keys) - 1
    # crit at .01 for df<=8 (chi2 table)
    crit = {1: 6.63, 2: 9.21, 3: 11.34, 4: 13.28, 5: 15.09, 6: 16.81,
            7: 18.48, 8: 20.09}.get(df, float("nan"))
    print(f"chi2={chi2:.1f} df={df} crit@.01={crit} -> "
          f"{'REJECT uniform-over-nplanets' if chi2 > crit else 'uniform-over-nplanets NOT rejected'}")
    print(f"orbit-I count {orb.get(1,0)}/{n} "
          f"(expected {round(exp.get(1,0),2)} under uniform-over-nplanets)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
