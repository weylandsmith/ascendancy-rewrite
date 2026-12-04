#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSYSSCR-17 pass-3: TEST THE CITED CHOOSER LAW (FUN_004105c argmax +
FUN_0039b28 terrain score) AGAINST CLEAN LANDING EVENTS from pass 2.

SUPERSEDED (tSYSSCR-18/19): the trait read below at 0x12e10 + r*0x1ee + 0x19d
is SIX BYTES LOW (0x12e10 is the STATE base; the race-row base is 0x12e16, so
this reads row+0x197) AND the banked score law it tests conflated barren with
class-1. Use scripts/tSYSSCR17_argmax_endstate.py (T17_LAW=2, corrected base)
-- see docs/re/income-law.md S-TSYSSCR18 and docs/re/_wip_tSYSSCR19.md F3.

Cited law (work/r331_disasm.txt, banked; see docs/re/_wip_tSYSSCR17.md F0):
  FUN_004105c 0x410e3..0x41116: over planet slots i with owner byte
    [planet+0x57]==0xff, pick ARGMAX of FUN_0039b28(planet, ebp); ties ->
    LOWEST orbit index (0x4110d `jbe` keeps the earlier candidate).
  FUN_0039b28 0x39b28..0x39b69: score = sum over slot array of
    terrain byte0 >= 2 -> +2 ; else (ebp != 0) -> +1 ; else 0.
    ebp = -1 iff race-row trait byte +0x19d == 2 (0x410d1 setne/dec), else 0.
Slot array access idiom VERBATIM from scripts/r1_cb_picker_law.py:100:
  ptr = u32[recbase+0x10] + 0x88 ; count WORD[recbase+0x18] ; slot k dword
  at ptr+4k, byte0 = terrain class.
Planet record base = name-ptr - 0x24 (pointer law). Race row =
B+OFF+0x12e10 + r*0x1ee.

For each CLEAN pass-2 event (prev save shows the star with valid VACANT
planet records): score the landed planet at the LANDING save and every vacant
candidate at the PREVIOUS save; test landed == argmax (lowest-index tie-break)
under BOTH trait readings. Small n -> print every mismatch.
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


def snap_full(mem, anch):
    B = S.base_of(mem, anch)
    if B is None:
        return None
    H = B - 0x1BF450
    turn = st.unpack_from("<I", mem, B + OFF + 0x12e10)[0]
    T = st.unpack_from("<H", mem, B + OFF + 0x16145)[0]
    k0, names = HP.chain(mem, H)
    if len(names) < 45 or k0 is None:
        return None

    def base(k):
        return k0 + k * HP.STRIDE_S - 0x1C

    def score(recbase):
        # FUN_0039b28 slot walk, idiom r1_cb_picker_law.py:100
        try:
            ptr = st.unpack_from("<I", mem, recbase + 0x10)[0] + 0x88
            cnt = st.unpack_from("<H", mem, recbase + 0x18)[0]
        except Exception:
            return None
        if cnt == 0 or cnt > 64 or ptr + 4 * cnt > len(mem):
            return None
        s0 = s1 = 0
        for i in range(cnt):
            t = mem[ptr + 4 * i]
            if t >= 2:
                s0 += 2
                s1 += 2
            else:
                s1 += 1
        return (s0, s1)

    occ = {}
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
            pn = mem[p:p + z].decode("ascii", "replace")
            if pn.rsplit(" ", 1)[0] != names[k]:
                slots.append(None)
                continue
            slots.append({"owner": mem[p + 0x33], "rec": p - 0x24,
                          "name": pn, "score": score(p - 0x24)})
        occ[k] = slots
    traits = {}
    for r in range(8):
        traits[r] = mem[B + OFF + 0x12e10 + r * 0x1ee + 0x19d]
    homes = {}
    for r in range(8):
        ptr = st.unpack_from("<I", mem, B + OFF + 0x12e1d + r * 0x1ee)[0]
        rel = ptr - (k0 - 0x1C)
        if ptr and 0 <= rel and rel % HP.STRIDE_S == 0:
            kk = rel // HP.STRIDE_S
            if kk < min(T, len(names)):
                homes[r] = kk
    return {"turn": turn, "occ": occ, "traits": traits, "homes": homes}


def main():
    pay = S.load_payload(".")
    anch = S.anchors_cached(".", pay)
    ev = json.load(open("work/tSYSSCR17_land2.json"))
    # restrict to SINGLE-FLIP transitions: if several planets of the same star
    # flipped in the same (run,turn) transition, the prev-save vacancy set
    # includes planets taken by the SAME batch -> argmax comparison invalid.
    per_trans = collections.Counter((e["run"], e["turn"], e["star"]) for e in ev)
    ev = [e for e in ev if per_trans[(e["run"], e["turn"], e["star"])] == 1]
    clean = [e for e in ev if e["minvac"] >= 0]
    print(f"single-flip events {len(ev)}; clean {len(clean)}")
    snaps = {}
    for e in clean:
        run = e["run"]
        if run not in snaps:
            paths = sorted(glob.glob(run + "/save/*.sav") +
                           glob.glob(run + "/ck/*.sav") +
                           glob.glob(run + "/*.sav") +
                           glob.glob(run + "/ring-final/*.sav"))
            ss = []
            for pth in paths:
                try:
                    m = zipfile.ZipFile(pth).read("Memory")
                except Exception:
                    continue
                s = snap_full(m, anch)
                if s:
                    ss.append(s)
            ss.sort(key=lambda s: s["turn"])
            snaps[run] = ss
    agree = {0: 0, 1: 0}
    scored = 0
    traits_seen = collections.Counter()
    mism = []
    for e in clean:
        ss = snaps[e["run"]]
        idx = next((i for i, s in enumerate(ss) if s["turn"] == e["turn"]), None)
        if idx is None or idx == 0:
            continue
        prev, now = ss[idx - 1], ss[idx]
        sp, sn = prev["occ"].get(e["star"]), now["occ"].get(e["star"])
        if not sp or not sn:
            continue
        landed = sn[e["orbit"]] if e["orbit"] < len(sn) else None
        if not landed or landed["owner"] != e["race"]:
            continue
        sc_l = landed["score"]
        if sc_l is None:
            continue
        vacant = {i: sp[i]["score"] for i, s in enumerate(sp)
                  if s and s["owner"] == 255 and i < 5 and s["score"] is not None}
        if e["orbit"] not in vacant:
            continue
        scored += 1
        tr = now["traits"].get(e["race"], 255)
        traits_seen[tr] += 1
        for mode in (0, 1):
            best = max(v[mode] for v in vacant.values())
            argmax = min(i for i, v in vacant.items() if v[mode] == best)
            if argmax == e["orbit"]:
                agree[mode] += 1
        mism.append((e["run"].split("/")[-1], e["turn"], e["race"],
                     e["star"], e["orbit"],
                     {i: vacant[i] for i in sorted(vacant)}, sc_l, tr))
    print(f"scored events: {scored}")
    print(f"argmax match trait-rule A (terrain<2 scores 0): {agree[0]}/{scored}")
    print(f"argmax match trait-rule B (terrain<2 scores +1): {agree[1]}/{scored}")
    print("race trait byte +0x19d seen on landing races:", dict(traits_seen))
    print("events (vacant scores (A,B) vs landed):")
    for m in mism[:20]:
        print("  ", m[0], "t", m[1], "race", m[2], "star", m[3],
              "landed orb", m[4], "landed", m[6], "trait", m[7])
        print("      vacant:", m[5])


if __name__ == "__main__":
    sys.exit(main())
