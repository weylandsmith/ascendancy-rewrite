#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tROSTERREADOUT (1): THE READOUT'S NAME TABLE IS THE 21-RACE SPECNUM TABLE.

The design-screen readout's arg1 (0x4ebf7..0x4ec30, SHIPDESSCREEN repaint):
  0x4ebf7 mov  dl,[0x7458e]              ; the player's dip-row index
  0x4ec00 shl eax,5; sub edx; shl eax,3; sub edx   -> eax = 247*race
  0x4ec0c mov  dl,[eax*2+0x12e17]        ; = byte[0x12e16 + 0x1ee*race + 1]
                                          (0x1ee = diplomacy row stride)
  0x4ec13 lea eax,[edx*4]; add eax,edx; shl eax,2  -> eax = 20*dl
  0x4ec1f add  eax,0x74590               ; stride-20 NAME TABLE -> sprintf arg1
tSHIPYARD-6 F5 measured 79/79 combos resolving inside a 20-entry dump. This
script dumps k=0..30 instead and MEASURES the claim that the table is the
21-race SPECNUM table (static.txt lines 302-322 / pool 101..121):
  (a) names[0..20] are byte-CONSTANT across every distinct combo and save;
  (b) they equal the static.txt race block in file order;
  (c) the PLAYER slot (byte +1 of dip row [0x7458e]) resolves to a non-empty
      name in ALL combos, including the tSHIPYARD6-census "out-of-table"
      combo whose index was 20 — that is Nimbuloids, the 21st race, not an
      error (its dump stopped at k=19).
EXIT 0 = claims hold; 2 = no readable saves; 1 = a claim failed.
"""
import os
import re
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = os.path.join(ROOT, "work", "r1")
OBJ1 = 0x82bb0
ANCHOR_INTRA = 0x73e40 + 8       # r1_t101 locator ('\x1e\x00Factory')
RACE_CUR = 0x7458E
DIP_BASE = 0x12E16
DIP_STRIDE = 0x1EE
NAME_TBL = 0x74590
NAME_STRIDE = 20
N_NAMES = 30                     # dump past the 21 to show the tail


def saves():
    out = []
    for dp, _dn, fn in os.walk(BASE):
        if os.path.basename(dp) in ("save", "ck"):
            out += [os.path.join(dp, f) for f in sorted(fn)
                    if f.endswith(".sav")]
    return out


def cstr(b):
    return b.split(b"\x00")[0].decode("cp437", "replace")


def static_race_block():
    """static.txt lines 303-323: the quoted race block under '// 101-121'
    (line numbers verified: 'Chamachies' is line 322, 'Nimbuloids' 323)."""
    path = os.path.join(ROOT, "extracted", "ascend00", "static.txt")
    with open(path, "r", encoding="latin-1") as f:
        lines = f.read().splitlines()
    names = []
    for ln in lines[301:323]:
        ln = ln.strip()
        if ln.startswith('"') and ln.endswith('"'):
            names.append(ln[1:-1])
    return names


def main():
    combos = {}
    for p in saves():
        try:
            m = zipfile.ZipFile(p).read("Memory")
        except Exception:
            continue
        hits = {mo.start() - (OBJ1 + ANCHOR_INTRA)
                for mo in re.finditer(rb"\x1e\x00Factory", m)}
        if len(hits) != 1:
            continue
        B = hits.pop()
        g = lambda X: B + OBJ1 + X          # noqa: E731
        try:
            race = m[g(RACE_CUR)]
            idx = tuple(m[g(DIP_BASE + DIP_STRIDE * r) + 1] for r in range(20))
            names = tuple(cstr(m[g(NAME_TBL + NAME_STRIDE * k):
                                g(NAME_TBL + NAME_STRIDE * k) + 20])
                          for k in range(N_NAMES))
        except Exception:
            continue
        combos[(race, idx, names)] = combos.get((race, idx, names), 0) + 1
    if not combos:
        print("no readable saves")
        return 2
    print(f"distinct (race byte, index row, name table) combos: {len(combos)}")

    # (a) per-slot constancy over the 21 RACE slots. Slots 21+ are the shared
    # name-pool tail (research fragments bleed in: 'bital Structures' etc.)
    # and are NOT part of the race table — their variation is not a failure.
    per_slot = {}
    for (_r, _i, names), _c in combos.items():
        for k, nm in enumerate(names):
            per_slot.setdefault(k, set()).add(nm)
    varying = {k: v for k, v in per_slot.items() if len(v) > 1}
    race_varying = sorted(k for k in varying if k < 21)
    print(f"(a) race slots 0..20 with more than one distinct value: "
          f"{race_varying if race_varying else 'NONE'} "
          f"(tail slots varying: {sorted(k for k in varying if k >= 21)})")

    # (b) equal to the static.txt race block
    want = static_race_block()
    got = [next(iter(per_slot[k])) for k in range(len(want))]
    print(f"(b) names[0..{len(want)-1}] == static.txt race block "
          f"(lines 302-322): {got == want}")
    if got != want:
        print("   want:", want)
        print("   got :", got)
        for k in range(21, N_NAMES):
            print(f"   names[{k}] = {next(iter(per_slot[k]))!r}")
        return 1
    print(f"   names[21..{N_NAMES-1}] tail (non-race table entries): "
          + ", ".join(f"{k}={next(iter(per_slot[k]))!r}"
                      for k in range(21, N_NAMES)))

    # (c) the player slot always resolves to a real RACE name (index < 21;
    # an index into the 21+ tail would draw research garbage, not a race).
    bad = []
    for (race, idx, names), c in combos.items():
        i = idx[race]
        if i >= 21 or names[i] not in want:
            bad.append((race, i, c))
    print(f"(c) combos whose PLAYER slot fails to resolve to a race name: "
          f"{len(bad)}")
    for race, i, c in bad[:5]:
        print(f"    race byte {race}, index {i}, x{c}")
    return 0 if not bad and not race_varying else 1


if __name__ == "__main__":
    sys.exit(main())
