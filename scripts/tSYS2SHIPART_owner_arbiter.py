#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-SHIPART ARBITRATION: is WORD[ds:0x6fd60 + 2*i] indexed by OWNER or by
SPECNUM? (docs/re/_wip_tSYS2SHIPART.md S1; docs disagree: tSYS2DETAIL.md:98 +
tSYS2HOVER.md:255 say OWNER, tPF4.md:107 + tPLN2-3.md:56 say SPECNUM.)

THE TEST (needs saves from games with DIFFERENT rosters — one lineage cannot
distinguish the two laws, which is exactly why tPLN2-3 closed on a
witness-coincidence: in the banked lineage the player is owner 0 AND spec 19,
and slot 0 holds smship19, so both readings draw the same file there).

Per save:
  ROSTER  row base ds:0x12e16 = STATE+6, stride 0x1ee, [row+0] = owner index r,
          [row+1] = specnum 0..20 (writer 0x3e6bc, docs/re/income-law.md
          S-TSYSSCR21; row+1 frozen after setup, 0/530 changes).
  TABLE   WORD[ds:0x6fd60 + 2*i] i=0..6 -> shape-cache registry name at
          ctx ds:0x9f10c + 0x7d0 + id*0x32 (shp.md S2).
  TEST-A  OWNER law:    name(TABLE[r]) == smship{roster[r]} for every owner r
  TEST-B  SPECNUM law:  name(TABLE[s]) == smship{s} for every spec s in roster
          (i.e. the table would be smship00, smship01, ... in file order)

Pointer law (CLOSED docs/re/r1-savestate.md): ds-relative D -> member offset
0x242000 + D + H; H per save from the 639/479/640/480 + 'DATA' signature.

EXIT 0 = decoded saves from >=1 lineage AND a unanimous TEST-A YES / TEST-B NO;
1 = decoded but mixed (report per lineage, do not generalise); 2 = harness.
"""
import glob
import os
import struct
import sys
import zipfile
from collections import Counter, defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
D_BASE = 0x242000
SIG_DIMS = (639, 479, 640, 480)
TABLE_DS = 0x6fd60
CACHE_DS = 0x9f10c
NAME_OFF, NAME_STRIDE = 0x7d0, 0x32
ROW_BASE_DS = 0x12e16          # STATE+6 (income-law.md S-TSYSSCR18/21)
ROW_STRIDE = 0x1ee


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, D_BASE + 0x48518 + h) == SIG_DIMS
                and mem[D_BASE + 0x48528 + h:D_BASE + 0x48528 + h + 4]
                == b"DATA"):
            return h
    return None


def rname(mem, base, idx):
    p = base + CACHE_DS + NAME_OFF + idx * NAME_STRIDE
    if p < 0 or p + 32 > len(mem):
        return ""
    s = mem[p:p + 32].split(b"\0")[0].decode("cp437", "replace").strip()
    # Windows paths in the registry: os.path.basename does NOT split
    # backslashes on Linux — split on BOTH separators or every comparison
    # silently fails (measured: 0/10 yes on a law that is actually 10/10).
    return s.replace("\\", "/").rsplit("/", 1)[-1].lower()


def read_save(path):
    """-> (roster, table_names) or None."""
    try:
        mem = zipfile.ZipFile(path).read("Memory")
    except Exception:
        return None
    H = find_H(mem)
    if H is None:
        return None
    base = D_BASE + H
    roster = []
    for r in range(8):
        rb = base + ROW_BASE_DS + ROW_STRIDE * r
        if rb + ROW_STRIDE > len(mem):
            break
        if mem[rb] != r:          # row+0 == r is the row-validity law
            break
        spec = mem[rb + 1]
        if spec > 20:
            break
        roster.append(spec)
    if len(roster) < 2:
        return None
    tbl = struct.unpack_from("<21H", mem, base + TABLE_DS)
    return tuple(roster), tuple(rname(mem, base, i) for i in tbl)


def main():
    dirs = sys.argv[1:]
    savs = []
    for d in dirs:
        savs += sorted(glob.glob(os.path.join(d, "*.sav")))
        savs += sorted(glob.glob(os.path.join(d, "save", "*.sav")))
    if not savs:
        print("harness-error: no .sav under %s" % dirs)
        return 2

    # Group by ROSTER: saves of one game share a roster (row+1 frozen after
    # setup, 0/530 changes measured in income-law.md), so one entry per
    # distinct roster = one lineage sample.
    by_roster = defaultdict(list)
    decoded = 0
    for s in savs:
        r = read_save(s)
        if r is None:
            continue
        decoded += 1
        by_roster[r[0]].append((os.path.relpath(s, ROOT), r[1]))
    if not decoded:
        print("honest negative: no save decoded")
        return 1

    print("== %d saves decoded, %d DISTINCT ROSTERS (one per game lineage) =="
          % (decoded, len(by_roster)))
    a_yes = a_no = b_yes = b_no = 0
    lineages = []
    for roster, entries in sorted(by_roster.items(), key=lambda kv: -len(kv[1])):
        # the table must be unanimous within a lineage (it is set at setup)
        tbls = {t for _, t in entries}
        tbl = sorted(tbls)[0] if len(tbls) == 1 else None
        n = len(roster)
        owner_ok = [tbl[i] == "smship%02d.shp" % roster[i] for i in range(n)] \
            if tbl else []
        # TEST-B fair form: index the FULL 21-slot table by specnum. Slots
        # 7..20 hold dkship*/gizmos/planets/planitem/restree/raceflag/
        # racering/smhome, so a species with specnum >= 7 cannot resolve to
        # its own ship file under this reading — that is the refutation.
        spec_ok = [(tbl[s] if s < len(tbl) else "") == "smship%02d.shp" % s
                   for s in roster] if tbl else []
        a_yes += sum(owner_ok)
        a_no += len(owner_ok) - sum(owner_ok)
        b_yes += sum(spec_ok)
        b_no += len(spec_ok) - sum(spec_ok)
        lineages.append((roster, tbl, owner_ok, spec_ok, len(entries)))
        print("\nroster(specnum per owner) = %s   [%d saves, table unanimous: %s]"
              % (list(roster), len(entries), tbl is not None))
        print("  table slots 0..%d      = %s" % (n - 1, list(tbl[:n])
                                                 if tbl else "MIXED"))
        print("  smship{roster[r]}      = %s"
              % ["smship%02d.shp" % s for s in roster])
        print("  TEST-A owner-index  : %s" % ("ALL MATCH" if all(owner_ok)
                                              else "mismatch at owners %s"
                                              % [i for i, v in enumerate(owner_ok)
                                                 if not v]))
        print("  TEST-B specnum-index: %s" % ("ALL MATCH" if all(spec_ok)
                                              else "mismatch at specs %s"
                                              % [s for s, v in zip(roster, spec_ok)
                                                 if not v]))
    print("\n== AGGREGATE over %d lineages ==" % len(lineages))
    print("  TEST-A (TABLE[r] == smship{roster[r]}): yes %d  no %d"
          % (a_yes, a_no))
    print("  TEST-B (TABLE[spec] == smship{spec}):   yes %d  no %d"
          % (b_yes, b_no))
    if a_no == 0 and a_yes > 0 and b_no > 0:
        print("\nVERDICT: OWNER-index law CONFIRMED, specnum-index REFUTED.")
        print("The slot table is the race libs in OWNER order — its content IS")
        print("the game's roster. kShipShapeFile (19,2,11,0,9,5,6) is this")
        print("corpus's roster baked in as a constant, so indexing it by")
        print("specnum is a double indirection that only works when the")
        print("roster happens to be the identity permutation.")
        return 0
    if a_yes and a_no:
        print("\nVERDICT: MIXED — do not generalise; see per-lineage detail.")
        return 1
    print("\nVERDICT: negative for the owner-index law.")
    return 1


if __name__ == "__main__":
    sys.exit(main())
