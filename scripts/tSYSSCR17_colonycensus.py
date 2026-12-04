#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSYSSCR-17: COLONISED-ORBIT INDEX CENSUS (OQ-016 tail / tSYSSCR-16 residual).

Question: when a race owns planets at a NON-home star (colonisation), WHICH
planet records (orbit indices) carry its owner byte (+0x33)? The home star's
index is the cited 0x239af draw (tSYSSCR-13B measured, tSYSSCR-16 ported);
the colonised-star index is the one named non-port. Branches:
  (a) always orbit 0 (record 0 unless taken)
  (b) lowest-vacant (owned set at a star is a prefix {0..m-1})
  (c) uniform random over the star's planets
  (d) colonies fill every orbit (multi-planet stars = full span)

Locators REUSED VERBATIM from scripts/tSYSSCR13_homeorbit.py (keeper):
pointer law phys+H, H = B - 0x1BF450; star chain anchor r270_homeplace.chain
(stride 96); planets u32[5] @ base(k)+0x46+H; planet record
PLANET_HINT + j*STRIDE_P + H; owner byte +0x33; home ptr row dword at
[state+0x12e1d + r*0x1ee] joined to the star chain (t295 join).

Corpus: EVERY .sav under work/r1 (bank-play* human late-game runs are the
colonisation-rich stratum; r1deep/r1ad auto-captures fill early turns).
Per save, per (race, star): the SORTED ORBIT SET of records whose name
prefix-matches the star and whose owner byte == race. Home stars tagged via
the race-row home pointer.

Observation model (growth-chain safe):
  per (run, race, star): snapshots in TURN order.
    LAND  = orbit set at the earliest turn the group exists (the landing /
            setup event; a colonisation lands as a singleton).
    MAX   = largest set seen across the run (end-state growth).
  Dedup identical sets per group so 20-checkpoint runs don't overweight MAX
  stats; LAND is one observation per (run, race, star).

Exit 0 = census ran (verdict printed); 2 = harness error.
"""
import glob
import json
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


def census_of(path, anch):
    try:
        mem = zipfile.ZipFile(path).read("Memory")
    except Exception as e:
        return {"err": str(e)}
    B = S.base_of(mem, anch)
    if B is None:
        return {"err": "no-base"}
    H = B - 0x1BF450
    turn = struct.unpack_from("<I", mem, B + OFF + 0x12e10)[0]
    T = struct.unpack_from("<H", mem, B + OFF + 0x16145)[0]
    races = struct.unpack_from("<H", mem, B + OFF + 0x13b98)[0]
    k0, names = HP.chain(mem, H)
    if len(names) < 45 or k0 is None:
        return {"err": "no-chain"}

    def base(k):
        return k0 + k * HP.STRIDE_S - 0x1C

    # home star index per race (t295 join)
    home = {}
    for r in range(min(races, 8)):
        ptr = struct.unpack_from("<I", mem, B + OFF + 0x12e1d + r * 0x1ee)[0]
        rel = ptr - (k0 - 0x1C)
        if ptr and 0 <= rel and rel % HP.STRIDE_S == 0:
            k = rel // HP.STRIDE_S
            if k < min(T, len(names)):
                home[r] = k

    groups = collections.defaultdict(set)   # (race, star) -> orbit set
    npov = {}                               # star -> valid planet ptr count
    for k in range(min(T, len(names))):
        n = 0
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
            if pn.rsplit(" ", 1)[0] != names[k]:
                continue
            n += 1
            o = mem[p + 0x33]
            if 0 <= o < 8:
                groups[(o, k)].add(i)
        if n:
            npov[k] = n
    rows = []
    for (o, k), orbits in groups.items():
        rows.append((o, k, home.get(o) == k, tuple(sorted(orbits)),
                     npov.get(k, 0)))
    return {"turn": turn, "T": T, "rows": rows}


def main():
    pay = S.load_payload(".")
    anch = S.anchors_cached(".", pay)
    targets = sorted(glob.glob("work/r1/**/*.sav", recursive=True))
    print(f"corpus: {len(targets)} .sav files")
    n_ok = n_err = 0
    errc = collections.Counter()
    # (run, race, star) -> list of (turn, home, orbits, np)
    per_group = collections.defaultdict(list)
    for path in targets:
        run = path.split("/save/")[0].split("/ck/")[0].split("/ring-final/")[0]
        r = census_of(path, anch)
        if "err" in r:
            n_err += 1
            errc[r["err"][:30]] += 1
            continue
        n_ok += 1
        for (o, k, is_home, orbits, np_) in r["rows"]:
            per_group[(run, o, k)].append((r["turn"], is_home, orbits, np_))
    print(f"decoded {n_ok} saves, {n_err} errors {dict(errc.most_common(4))}")
    print(f"groups (run,race,star): {len(per_group)}")

    land = []   # one per group: earliest-turn snapshot
    maxi = []   # one per group: largest-set snapshot
    for (run, o, k), snaps in per_group.items():
        snaps.sort()
        turns = sorted({t for t, _h, _s, _n in snaps})
        first_turn = turns[0]
        lt, lh, ls, ln = next(s for s in snaps if s[0] == first_turn)
        land.append({"run": run, "race": o, "k": k, "home": lh,
                     "orbits": ls, "turn": first_turn, "np": ln})
        mt, mh, ms, mn = max(snaps, key=lambda s: (len(s[2]), s[0]))
        maxi.append({"run": run, "race": o, "k": k, "home": mh,
                     "orbits": ms, "turn": mt, "np": mn})

    def split(rows):
        return ([x for x in rows if x["home"]], [x for x in rows if not x["home"]])

    hg_l, nh_l = split(land)
    hg_m, nh_m = split(maxi)
    print(f"\nLAND snapshots: home {len(hg_l)}  non-home {len(nh_l)}")
    print(f"MAX  snapshots: home {len(hg_m)}  non-home {len(nh_m)}")

    # sanity on the home LAW (should reproduce tSYSSCR-13B: singleton, k
    # uniform-ish) — guards the locators before trusting the non-home stats
    hl_single = [x for x in hg_l if len(x["orbits"]) == 1]
    hhist = collections.Counter(x["orbits"][0] for x in hl_single)
    print(f"home LAND singleton orbit hist: {dict(sorted(hhist.items()))} "
          f"(single {len(hl_single)}/{len(hg_l)})")

    print("\n== NON-HOME LANDINGS (the colonisation event) ==")
    hist = collections.Counter(x["orbits"][0] for x in nh_l
                               if len(x["orbits"]) == 1)
    multi_land = [x for x in nh_l if len(x["orbits"]) > 1]
    tot = sum(hist.values())
    print(f"singleton landings n={tot}, multi-at-first-sight {len(multi_land)}")
    for j in sorted(hist):
        print(f"  orbit {j}: {hist[j]:5d}  {100.0*hist[j]/tot:5.1f}%")
    if multi_land:
        print("  multi-at-first-sight sets:",
              collections.Counter(x["orbits"] for x in multi_land).most_common(8))

    print("\n== NON-HOME MAX STATE (end-of-run growth) ==")
    single = [x for x in nh_m if len(x["orbits"]) == 1]
    multi = [x for x in nh_m if len(x["orbits"]) > 1]
    print(f"singleton {len(single)}, multi-planet {len(multi)}")
    hist1 = collections.Counter(x["orbits"][0] for x in single)
    t1 = sum(hist1.values())
    for j in sorted(hist1):
        print(f"  singleton orbit {j}: {hist1[j]:5d}  {100.0*hist1[j]/max(1,t1):5.1f}%")
    pref = sum(1 for x in multi if x["orbits"] == tuple(range(len(x["orbits"]))))
    gap = [x for x in multi if x["orbits"] != tuple(range(len(x["orbits"])))]
    full = sum(1 for x in multi if len(x["orbits"]) >= x["np"])
    print(f"multi sets {len(multi)}: prefix {{0..m-1}} {pref}, with gaps {len(gap)}, "
          f"== full np {full}")
    gc = collections.Counter(x["orbits"] for x in gap)
    print("top gapped sets:", gc.most_common(10))
    no0 = [x for x in nh_m if 0 not in x["orbits"]]
    print(f"non-home MAX groups WITHOUT orbit 0: {len(no0)} / {len(nh_m)}")
    print("  their sets:", collections.Counter(x["orbits"] for x in no0).most_common(8))
    print("np hist on non-home owned stars:",
          dict(sorted(collections.Counter(x["np"] for x in nh_m).items())))

    if not nh_l:
        print("\nVERDICT: corpus has NO non-home owned star — census cannot "
              "discriminate (fallback: named non-port, zero-sample).")
    else:
        frac0 = hist.get(0, 0) / tot if tot else 0.0
        print(f"\nSUMMARY: P(orbit=0 | singleton landing) = {frac0:.3f}; "
              f"multi-planet fraction (MAX) = {len(multi)/max(1,len(nh_m)):.3f}; "
              f"prefix-of-multi = {pref}/{len(multi)}")
    with open("work/tSYSSCR17_census.json", "w") as f:
        json.dump({"land": land, "max": maxi}, f)
    print("full dump -> work/tSYSSCR17_census.json")
    return 0


if __name__ == "__main__":
    sys.exit(main())
