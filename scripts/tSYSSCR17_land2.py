#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSYSSCR-17 PASS 2: COLONISATION LANDING-EVENT CENSUS (delta-based).

Pass 1 (tSYSSCR17_colonycensus.py) keyed groups at the EARLIEST save per
(run,race,star) — mid-game first saves made LAND==MAX, so it proved only the
branch-(d) shape (61% of non-home owned stars hold multiple planets) and
could not isolate the landing orbit. Pass 2 walks saves in TURN ORDER per run
and diffs consecutive owner snapshots:

  LANDING EVENT  = orbit j of star k flips owner 255 -> r between consecutive
                   distinct-turn saves, on a NON-home star (home ptr row
                   state+0x12e1d + r*0x1ee, t295 join).
  TRANSFER EVENT = orbit j flips owner r1 -> r2 (r1 != 255)  [conquest, NOT
                   counted as colonisation; reported separately].

Per landing event we also record, AT THE SAVE WHERE IT FIRST APPEARS, the
LOWEST VACANT orbit index at that star (min i with owner==255 among valid
planet pointers) — so "landing == lowest-vacant" is testable per event
against the actual pre-landing vacancy pattern (branch (b) discriminator).

Dedup: an identical (run,race,star,orbit) transition observed across several
consecutive identical saves counts ONCE. Events repeated across runs of the
same lineage are kept per-run (honest denominators printed per-run too).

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


def snapshot(path, anch):
    """-> turn, home{race:star}, occ{(race_or_255, star): set(orbit)}, np{star:n}"""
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

    home = {}
    for r in range(min(races, 8)):
        ptr = struct.unpack_from("<I", mem, B + OFF + 0x12e1d + r * 0x1ee)[0]
        rel = ptr - (k0 - 0x1C)
        if ptr and 0 <= rel and rel % HP.STRIDE_S == 0:
            k = rel // HP.STRIDE_S
            if k < min(T, len(names)):
                home[r] = k
    occ = {}   # star -> list owner per orbit slot (None invalid)
    npv = {}
    for k in range(min(T, len(names))):
        slots = []
        for i in range(5):
            v = struct.unpack_from("<I", mem, base(k) + 0x46 + 4 * i + H)[0]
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
            pn = mem[p:p + z].decode("ascii", "replace")
            if pn.rsplit(" ", 1)[0] != names[k]:
                slots.append(None)
                continue
            slots.append(mem[p + 0x33])
        npv[k] = sum(1 for s in slots if s is not None)
        occ[k] = slots
    return {"turn": turn, "home": home, "occ": occ, "np": npv}


def main():
    pay = S.load_payload(".")
    anch = S.anchors_cached(".", pay)
    targets = sorted(glob.glob("work/r1/**/*.sav", recursive=True))
    runs = collections.defaultdict(list)
    for path in targets:
        run = path.split("/save/")[0].split("/ck/")[0].split("/ring-final/")[0]
        runs[run].append(path)
    print(f"corpus: {len(targets)} savs across {len(runs)} runs")

    land_events = []   # dicts: run,turn,race,star,orbit,vacant_lo,minvac,np
    transfers = 0
    n_ok = n_err = 0
    for run, paths in sorted(runs.items()):
        snaps = []
        for p in paths:
            s = snapshot(p, anch)
            if "err" not in s:
                snaps.append(s)
        if not snaps:
            continue
        # dedup consecutive identical turns, keep order of first occurrence
        seq = []
        prev_sig = None
        for s in snaps:
            sig = tuple((k, tuple(v)) for k, v in sorted(s["occ"].items()))
            seq.append((s, sig))
        # walk consecutive DIFFERENT-sig snapshots in turn order
        seq.sort(key=lambda t: t[0]["turn"])
        for (a, _sa), (b, sb) in zip(seq, seq[1:]):
            if a["turn"] == b["turn"]:
                continue
            for k, slots_b in b["occ"].items():
                slots_a = a["occ"].get(k, [None] * 5)
                for i, ob in enumerate(slots_b):
                    oa = slots_a[i] if i < len(slots_a) else None
                    if ob is None or ob == 255:
                        continue
                    if oa == ob:
                        continue
                    if oa is not None and oa != 255:
                        transfers += 1
                        continue
                    if b["home"].get(ob) == k:
                        continue  # home star: the 0x239af law, not colonisation
                    vacant = [ii for ii, oo in enumerate(slots_a)
                              if oo is not None and oo == 255]
                    # NOTE: at b, orbit i is now owned; pre-landing vacancy from a
                    land_events.append({
                        "run": run, "turn": b["turn"], "race": ob, "star": k,
                        "orbit": i,
                        "minvac": min(vacant) if vacant else -1,
                        "vacant": vacant, "np": b["np"].get(k, 0)})
    print(f"saves ok {n_ok} err {n_err}; transfer(conquest) flips {transfers}")
    print(f"LANDING EVENTS (non-home star, 255->owner): {len(land_events)}")
    runs_with = collections.Counter(e["run"] for e in land_events)
    print(f"runs contributing: {len(runs_with)}; top: {runs_with.most_common(6)}")
    if not land_events:
        print("VERDICT: zero landing events -> census cannot discriminate the "
              "landing orbit (fallback: named non-port, zero-sample).")
        return 0

    hist = collections.Counter(e["orbit"] for e in land_events)
    tot = sum(hist.values())
    print("\nLANDING orbit histogram:")
    for j in sorted(hist):
        print(f"  orbit {j}: {hist[j]:5d}  {100.0*hist[j]/tot:5.1f}%")

    # branch (b) test: landing orbit == min vacant at the pre-landing save
    eq = sum(1 for e in land_events if e["orbit"] == e["minvac"])
    no_vac = sum(1 for e in land_events if e["minvac"] < 0)
    print(f"\nlanding == lowest-vacant: {eq}/{tot-no_vac} "
          f"(events with no recorded vacancy: {no_vac})")
    # how often was orbit 0 vacant at pre-landing but NOT chosen?
    o0vac_not = [e for e in land_events if 0 in e["vacant"] and e["orbit"] != 0]
    print(f"events where orbit 0 WAS vacant but landing chose >0: {len(o0vac_not)}")
    print("  chosen-orbit dist for those:",
          dict(sorted(collections.Counter(e['orbit'] for e in o0vac_not).items())))
    # per-race breakdown (is it AI-path only?)
    print("by race:", dict(sorted(collections.Counter(e['race'] for e in land_events).items())))
    # star re-colonisation: multiple landings same (run,race,star)?
    per_star = collections.Counter((e["run"], e["race"], e["star"]) for e in land_events)
    multi = [c for c in per_star.values() if c > 1]
    print(f"(run,race,star) landing groups: {len(per_star)}, with >1 landing: {len(multi)}, "
          f"max landings/star {max(per_star.values())}")
    # sequential landing order within multi-landing groups: increasing?
    inc = dec = other = 0
    bykey = collections.defaultdict(list)
    for e in sorted(land_events, key=lambda e: (e["run"], e["turn"])):
        bykey[(e["run"], e["race"], e["star"])].append(e["orbit"])
    for k, seq in bykey.items():
        if len(seq) < 2:
            continue
        if all(b > a for a, b in zip(seq, seq[1:])):
            inc += 1
        elif all(b < a for a, b in zip(seq, seq[1:])):
            dec += 1
        else:
            other += 1
    print(f"multi-landing star sequences: strictly increasing {inc}, "
          f"decreasing {dec}, other {other}")
    with open("work/tSYSSCR17_land2.json", "w") as f:
        json.dump(land_events, f)
    print("dump -> work/tSYSSCR17_land2.json")
    return 0


if __name__ == "__main__":
    sys.exit(main())
