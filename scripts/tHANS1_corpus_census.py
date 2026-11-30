#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only

"""tHANS1_corpus_census.py — tHANS-1 step (1): ability-4 (HANSHAKS) pairs'
diplo STATE bytes across the existing save corpus (ZERO capture).

Question (docs/STATE.md tHANS-1): D35 user law says the Hanshaks "can see
all the AI opponents from the beginning" / every race is "available to be
talked to". The ABILITY-byte consumer sweeps came up NEGATIVE
(diplomacy.md §22), but the DATA side was banked unresolved: does the
scenario seed (0x4460f path, running AFTER init writer 0x3e69c) put
state!=0 on pairs involving an ability-4 race in FRESH saves?

Record algebra (cited, scripts/r207_opinion_census.py + r259 verified):
  Memory zip member; B = S.base_of(mem, anchors); M = B + OFF(0x82BB0).
  race/diplo row a: M + 0x12E16 + 494*a  (stride 494 == 0x1ee; row+0 race
  byte per aicode.md:80). ability byte row+0x19d. states byte row+0x1C0+a
  (r207 reading). att word row+0x1B2+2*a. nraces u32[+0x13B96]>>16.
  turn u32[+0x12e10]. player species byte ds:0x7458e -> M-relative
  0x7458e-0x1d4000 is NOT right (data segment); use the known-good
  r207-free approach: read candidate at M+0x7458e-0x82bb0 guarded by
  sanity (0<=v<21) and REPORT, not assert.
State enum (t85b/t187/t189b): 0 UNKNOWN, 1 CONTACT, 2 WAR, 3 ALLIANCE.

Outputs per-save lines only for saves that CONTAIN an ability-4 race, plus
an EARLY (t<=10) aggregate: Hanshak-pair state histogram vs non-Hanshak-
pair state histogram, and the ability-byte distribution overall.
Exit 0 = census produced.
"""
import glob
import os
import struct
import sys
import zipfile
from collections import Counter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_slot as S

OFF = 0x82BB0
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    os.chdir(ROOT)
    pay = S.load_payload(ROOT)
    anch = S.anchors_cached(ROOT, pay)

    dirs = sorted(glob.glob("work/r1/bank-*")) + ["work/r1/playcap/save"]
    ab_dist = Counter()
    n_saves = 0
    n_with_h = 0
    early_h = Counter()      # Hanshak-pair states at t<=10
    early_o = Counter()      # other-pair states at t<=10
    early_saves = 0
    h_player_species = Counter()

    for d in dirs:
        for sp in sorted(glob.glob(os.path.join(d, "*.sav"))):
            try:
                mem = zipfile.ZipFile(sp).read("Memory")
            except Exception:
                continue
            if len(mem) < 0x90000:
                del mem
                continue
            B = S.base_of(mem, anch)
            if B is None:
                del mem
                continue
            n_saves += 1
            M = B + OFF
            nr = struct.unpack_from("<I", mem, M + 0x13B96)[0] >> 16
            t = struct.unpack_from("<I", mem, M + 0x12E10)[0]
            if nr == 0 or nr > 21:
                del mem
                continue
            ab = [mem[M + 0x12E16 + 494 * a + 0x19D] for a in range(nr)]
            for v in ab:
                ab_dist[v] += 1
            h_idx = [a for a in range(nr) if ab[a] == 4]
            # player species candidate (REPORT not assert)
            ps = None
            cand = M + 0x7458E  # DS addrs map directly M+addr (r207 law)
            if 0 <= cand < len(mem) - 1:
                ps = mem[cand]
                h_player_species[ps] += 1
            if h_idx:
                n_with_h += 1
                print(f"{sp}: t={t} nr={nr} hIdx={h_idx} ab={ab} "
                      f"psCand={ps}")
            if t <= 10:
                early_saves += 1
                for v in range(nr):
                    row = M + 0x12E16 + 494 * v
                    for a in range(nr):
                        if a == v:
                            continue
                        st = mem[row + 0x1C0 + a]
                        tgt = early_h if (a in h_idx or v in h_idx) else early_o
                        tgt[st] += 1
            del mem

    print("=== SUMMARY")
    print(f"saves={n_saves} with_ability4_race={n_with_h} "
          f"early_saves(t<=10)={early_saves}")
    print(f"ability_byte_distribution={dict(sorted(ab_dist.items()))}")
    print(f"EARLY hanshak-pair states={dict(sorted(early_h.items()))}")
    print(f"EARLY other-pair   states={dict(sorted(early_o.items()))}")
    print(f"player_species_candidates={dict(sorted(h_player_species.items()))}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
