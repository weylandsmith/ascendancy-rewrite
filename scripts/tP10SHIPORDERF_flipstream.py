#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SHIPORDER-F W4 — a FRESH 5->4 arrival witness from the live timeline.

WHY: the banked t261-t1255 flips are 163-turn-STALE (prev slot turn 1092, flip
slot turn 1255 — the ring wrapped), so the post-walk position cannot pin the
ARRIVAL SEED band. The live timeline (work/r1/playcap/live-timeline.jsonl) has
PER-TURN ship_raw rows (177 u16 = the whole 0x162 ship record), so a flip
between CONSECUTIVE turns is a fresh witness: the ship has had AT MOST one turn
of walking since the seed (T1 walk = min(d, MOVES) sugar = 160 world units).

TEST PER FLIP: with the lane record read from a banked save of the same game
(lane records are static per game — verified here by the handle resolving and
the cached pair being an exact negation), compute the two candidate seeds
  seedA = cachedA + (r1%200, -200, r2%200) quantised 32   [exit at [lane+0x00]]
  seedB = cachedB + same band                              [exit at [lane+0x04]]
and report |P4 - cachedA| and |P4 - cachedB| against the one-turn walk bound.
The candidate within (bound + 208) of the observed P4 is the seed; the other is
excluded by |cA-cB| ~ 4500 >> the bound.

SHIP RECORD FIELDS in the 177-u16 window (byte offsets): +0x58 state,
+0x59 lane/star handle u32, +0x88 fuel f32, +0x94 moves f32, +0x9e/+0xa2/+0xa6
triple, +0x5d order kind.
"""
import json
import math
import os
import re
import struct
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import r1_stream as RS  # noqa: E402

RUN = os.path.join(ROOT, "work/r1/playcap")
SAVE = os.path.join(ROOT, "work/r1/playcap/save")
STRIDE_LANE = 0x27
SNAME_RE = re.compile(rb"[A-Z][a-z]{2,15}\x00")


def u32(m, o):
    return struct.unpack_from("<I", m, o)[0]


def f32(m, o):
    return struct.unpack_from("<f", m, o)[0]


def vl(a):
    return math.sqrt(sum(v * v for v in a))


def sub(a, b):
    return tuple(a[i] - b[i] for i in range(3))


def main():
    # lane + star reference data from any banked save (static per game)
    import r1_slot as S
    pay = S.load_payload(ROOT)
    anch = S.anchors_cached(ROOT, pay)
    lane_ref = {}
    names = {}
    mem = None
    for f in sorted(os.listdir(SAVE)):
        if not f.endswith(".sav"):
            continue
        mem = zipfile.ZipFile(os.path.join(SAVE, f)).read("Memory")
        B = S.base_of(mem, anch)
        if B is None:
            continue
        for mm in SNAME_RE.finditer(mem):
            nb = mm.start()
            raw = mem[nb:nb + 16].split(b"\x00")[0]
            if 3 <= len(raw) <= 15:
                names[nb] = raw.decode("cp437", "replace")
        print(f"reference save {f}: {len(names)} name candidates")
        break

    def lane_of(handle):
        lo = handle + 0x88
        if lo <= 0x88 or lo + STRIDE_LANE > len(mem):
            return None
        na = names.get(u32(mem, lo) + 0x88 + 0x1c)
        nb = names.get(u32(mem, lo + 4) + 0x88 + 0x1c)
        return dict(na=na, nb=nb,
                    cA=tuple(f32(mem, lo + 8 + 4 * i) for i in range(3)),
                    cB=tuple(f32(mem, lo + 0x14 + 4 * i) for i in range(3)),
                    neg=all(abs(f32(mem, lo + 8 + 4 * i) +
                                f32(mem, lo + 0x14 + 4 * i)) < 1e-3
                            for i in range(3)))

    prev = {}
    flips = 0
    stats = []
    st5 = 0
    for row in RS.observations(RUN, trust=True):
        t = row.get("turn")
        raw = row.get("ship_raw") or {}
        for slot, w in raw.items():
            if not w or len(w) != 177:
                continue
            b = struct.pack("<177H", *w)
            state = b[0x58]
            if state == 5:
                st5 += 1
            h = struct.unpack_from("<I", b, 0x59)[0]
            cur = dict(state=state, h=h,
                       xyz=struct.unpack_from("<3f", b, 0x9e),
                       fuel=f32(b, 0x88), moves=f32(b, 0x94),
                       order=b[0x5d])
            pv = prev.get(slot)
            # NB on a 5->4 flip [ship+0x59] CHANGES (lane ptr -> star ptr,
            # tP9SHIPGONE S1), so the lane handle is the PREVIOUS row's h.
            if pv and pv["state"] == 5 and state == 4 and pv["h"]:
                ld = lane_of(pv["h"])
                flips += 1
                P = cur["xyz"]
                line = (f"t{t} slot{slot} P5={tuple(round(x,1) for x in pv['xyz'])} "
                        f"-> P4={tuple(round(x,1) for x in P)} "
                        f"moves={cur['moves']:.1f} order={cur['order']}")
                if ld:
                    line += (f" lane {ld['na']}<->{ld['nb']} neg={ld['neg']} "
                             f"|P-cA|={vl(sub(P, ld['cA'])):7.1f} "
                             f"|P-cB|={vl(sub(P, ld['cB'])):7.1f} "
                             f"|cA-cB|={vl(sub(ld['cA'], ld['cB'])):7.1f} "
                             f"|P|={vl(P):7.1f}")
                    stats.append((vl(sub(P, ld["cA"])), vl(sub(P, ld["cB"])),
                                  vl(sub(ld["cA"], ld["cB"])), cur["moves"]))
                print(line)
                if flips >= 40:
                    break
            prev[slot] = cur
        if flips >= 40:
            break
    print(f"\nstate-5 rows scanned: {st5}; fresh flips found: {flips}")
    if stats:
        a = sorted(s[0] for s in stats)
        b = sorted(s[1] for s in stats)
        print(f"|P4-cA| min {a[0]:.1f} median {a[len(a)//2]:.1f} max {a[-1]:.1f}")
        print(f"|P4-cB| min {b[0]:.1f} median {b[len(b)//2]:.1f} max {b[-1]:.1f}")


if __name__ == "__main__":
    main()
