#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSHIPYARD-2 witness, part 2: PLAYER-OWNED hull classes vs the PLAYER's
gate bits (research-row ownership bytes ds:0x74d1c / ds:0x750a0, byte +3 of
the 0x4b-stride RESTREE runtime row, bit = race index ds:0x7458e).

LAW UNDER TEST (docs/re/_wip_tSHIPYARD2.md F6, handler 0x4dd50 msg 50 ->
0x4e63c): the HULL button cycles class 0->1->2->3->0, SKIPPING class 2 unless
bit(race) in ds:0x74d1c>>24 is set and SKIPPING class 3 unless bit(race) in
ds:0x750a0>>24 is set. Consequence for the save data: a PLAYER-owned ship of
class 2 can only exist if the player owns row 19, and class 3 only if the
player owns row 31.

Row identity (docs/re/aicode.md 7.3 + OQ-013 RESTREE live-table law):
  0x74d1c - 0x7478b = 0x591 = 75*19  -> restree row 19 'Advanced^Exploration'
  0x750a0 - 0x7478b = 0x915 = 75*31  -> restree row 31 'Large^Scale^Construction'
  (0x7478b + 0x4b*k is the row base; byte +3 = the per-race ownership mask.)

Usage: tSHIPYARD2_hullgate2.py [MAX_SAVES]
"""
import struct, os, sys, zipfile, re, collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = os.path.join(ROOT, "work/r1")
RACE_BYTE, GATE_LARGE, GATE_ENORM = 0x7458e, 0x74d1c, 0x750a0


def saves(limit):
    out = []
    for dp, dn, fn in os.walk(BASE):
        if os.path.basename(dp) in ("save", "ck"):
            for f in sorted(fn):
                if f.endswith(".sav"):
                    out.append(os.path.join(dp, f))
    out.sort()
    step = max(1, len(out) // limit)
    return out[::step][:limit]


def main():
    limit = int(sys.argv[1]) if len(sys.argv) > 1 else 500
    # (bitL, bitE) -> hull histogram of PLAYER-owned rows
    buckets = collections.defaultdict(collections.Counter)
    n_saves = 0
    rows_player = 0
    for p in saves(limit):
        try:
            m = zipfile.ZipFile(p).read("Memory")
        except Exception:
            continue
        hits = {mo.start() - (0x82bb0 + 0x73e40 + 8)
                for mo in re.finditer(rb"\x1e\x00Factory", m)}
        if len(hits) != 1:
            continue
        B = hits.pop()
        g = lambda X: B + 0x82bb0 + X
        try:
            race = struct.unpack_from("<B", m, g(RACE_BYTE))[0]
            gl = struct.unpack_from("<B", m, g(GATE_LARGE) + 3)[0]
            ge = struct.unpack_from("<B", m, g(GATE_ENORM) + 3)[0]
            n = min(struct.unpack_from("<I", m, g(0x43489))[0] >> 16, 0x6b)
        except Exception:
            continue
        key = ((gl >> race) & 1, (ge >> race) & 1)
        for k in range(n):
            r = g(0x3a095) + k * 0x162
            try:
                own = struct.unpack_from("<I", m, r + 0x54)[0] >> 16
                if own != race:
                    continue
                buckets[key][struct.unpack_from("<I", m, r + 0xa7)[0] >> 24] += 1
                rows_player += 1
            except Exception:
                pass
        n_saves += 1

    print(f"saves sampled: {n_saves}   player-owned ship rows: {rows_player}")
    print("gate bits (large=row19, enormous=row31) -> player hull-class histogram:")
    viol = 0
    for key in sorted(buckets):
        h = buckets[key]
        print(f"  (large={key[0]}, enormous={key[1]}): {dict(sorted(h.items()))}")
        if key[0] == 0:
            viol += h.get(2, 0)
        if key[1] == 0:
            viol += h.get(3, 0)
    print(f"GATE VIOLATIONS (ship of a class the player's gates forbid): {viol}")
    return 0 if n_saves >= 20 else 2


if __name__ == "__main__":
    sys.exit(main())
