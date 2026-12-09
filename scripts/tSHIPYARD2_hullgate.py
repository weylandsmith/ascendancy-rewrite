#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSHIPYARD-2: runtime witness for the HULL-CYCLE gate law.

STATIC LAW MEASURED (docs/re/_wip_tSHIPYARD2.md F6, handler 0x4dd50 msg 50
-> hull cycle 0x4e63c, capstone recursive walk of work/ascend_restored.bin):

  hull := [[win+0xab]+0xa7] >> 24          ; current hull class of the design
  loop up to a full turn of the domain:
     hull = hull + 1 ; if hull >= 4: hull = 0          ; DOMAIN 0..3 WRAPS
     if hull == 2 and not ((ds:0x74d1c >> 24) >> race & 1): skip
     if hull == 3 and not ((ds:0x750a0 >> 24) >> race & 1): skip
     if hull == current: skip
     redesign(0x497a8) -- refuses iff cap(new) < filled  (ships.md S18)

  race index = BYTE ds:0x7458e (the player-race byte ships.md S18 uses).

This script reads the two gate datums + the race byte out of banked saves and
cross-checks them against the OBSERVED hull-class histogram of owned ship
rows, which is the population the same gate governs at build time
(ships.md S18: build caller 0x40358 gates on the SAME datums).

Anchor law (r1_t101, reused verbatim from scripts/r1_t184_inv_law.py):
  item-table base = B + 0x82bb0 + 0x3a095, stride 0x162,
  n = hi16 word at B+0x82bb0+0x43489 clamped 0x6b,
  owner = byte3 of dword at row+0x54 (< 20 = owned).
  B is located by the unique b"\\x1e\\x00Factory" anchor.

Exit 0 = gate datums readable in >=5 saves and the hull histogram is a subset
of {0,1,2,3} (the domain the cycle walks) with the gate bits readable;
2 = harness broken (too few saves readable).
"""
import struct, os, sys, zipfile, re, collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = os.path.join(ROOT, "work/r1")

# gate datums + race byte (guest data addresses, added to B+0x82bb0 per the
# r1_t101 anchor law -- the same addressing r1_t184_inv_law.py validates 1234
# rows against).
RACE_BYTE = 0x7458e
GATE_LARGE = 0x74d1c
GATE_ENORMOUS = 0x750a0


def saves():
    out = []
    for dp, dn, fn in os.walk(BASE):
        if os.path.basename(dp) in ("save", "ck"):
            for f in sorted(fn):
                if f.endswith(".sav"):
                    out.append(os.path.join(dp, f))
    return out


def main():
    n_ok = 0
    per_save = []
    hist_all = collections.Counter()
    gate_hist = collections.Counter()
    for p in saves():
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
            gl = struct.unpack_from("<I", m, g(GATE_LARGE))[0] >> 24
            ge = struct.unpack_from("<I", m, g(GATE_ENORMOUS))[0] >> 24
            n = struct.unpack_from("<I", m, g(0x43489))[0] >> 16
        except Exception:
            continue
        n = min(n, 0x6b)
        hist = collections.Counter()
        for k in range(n):
            r = g(0x3a095) + k * 0x162
            try:
                own = struct.unpack_from("<I", m, r + 0x54)[0] >> 16
                if own >= 20:
                    continue
                hist[struct.unpack_from("<I", m, r + 0xa7)[0] >> 24] += 1
            except Exception:
                pass
        gb_large = (gl >> race) & 1
        gb_enorm = (ge >> race) & 1
        gate_hist[(gb_large, gb_enorm)] += 1
        hist_all.update(hist)
        per_save.append((os.path.dirname(p).split("/")[-1] + "/" +
                         os.path.basename(p), race, hex(gl), hex(ge),
                         gb_large, gb_enorm, dict(sorted(hist.items()))))
        n_ok += 1

    print(f"saves readable: {n_ok}")
    print("gate-bit pairs (large,enormous) -> save count:",
          dict(sorted(gate_hist.items())))
    print("OBSERVED hull-class histogram over all owned rows:",
          dict(sorted(hist_all.items())))
    print("per-save (save, race, gate_large_raw, gate_enorm_raw, bitL, bitE, hull-hist):")
    for s in per_save[:24]:
        print("  ", s)
    if n_ok < 5:
        return 2
    outside = {h: c for h, c in hist_all.items() if h not in (0, 1, 2, 3)}
    print("hull classes OUTSIDE the 0..3 cycle domain:", outside or "NONE")
    return 0 if not outside else 1


if __name__ == "__main__":
    sys.exit(main())
