#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-SHIPART probe 2: locate the race-roster rows and read them, then test
whether the WORD[ds:0x6fd60] ship-lib slot table is indexed by OWNER (slot
content = the owner's species file) or is a FIXED table (slot content constant
across games with different rosters => the index is a fixed file order and the
vendor's index operand must be a 0..6 slot, not a 0..20 species id).

Roster law (docs/re/income-law.md S-TSYSSCR21, writer 0x3e6bc):
  row base = STATE+6 = ds:0x12e16, stride 0x1ee, [row+0] = owner index r,
  [row+1] = specnum (0..20), [row+0x19d] = ability mirror == row+1.
  Race count = [STATE+0xd88] (0x22f6c reads it as a word).
This script DUMPS the candidate addresses rather than trusting one offset,
because the first pass read [4,14,14,14] (duplicates = law violation).
"""
import glob
import os
import struct
import sys
import zipfile
from collections import Counter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
D_BASE = 0x242000
SIG_DIMS = (639, 479, 640, 480)
TABLE_DS = 0x6fd60
CACHE_DS = 0x9f10c
NAME_OFF, NAME_STRIDE = 0x7d0, 0x32


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, D_BASE + 0x48518 + h) == SIG_DIMS
                and mem[D_BASE + 0x48528 + h:D_BASE + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def rname(mem, base, idx):
    p = base + CACHE_DS + NAME_OFF + idx * NAME_STRIDE
    if p < 0 or p + 32 > len(mem):
        return ""
    return mem[p:p + 32].split(b"\0")[0].decode("cp437", "replace").strip()


def main():
    dirs = sys.argv[1:]
    savs = []
    for d in dirs:
        savs += sorted(glob.glob(os.path.join(d, "*.sav")))
        savs += sorted(glob.glob(os.path.join(d, "save", "*.sav")))
    if not savs:
        print("harness-error: no .sav")
        return 2
    tables = Counter()
    per_game = {}
    for slot in savs:
        try:
            mem = zipfile.ZipFile(slot).read("Memory")
        except Exception:
            continue
        H = find_H(mem)
        if H is None:
            continue
        base = D_BASE + H
        tbl = struct.unpack_from("<21H", mem, base + TABLE_DS)
        names = tuple(rname(mem, base, i) for i in tbl)
        tables[names] += 1
        # roster candidate dump: row+0 should be 0,1,2,... and row+1 the specnum
        rows = []
        for r in range(8):
            rb = base + 0x12e16 + 0x1ee * r
            if rb + 0x1ee > len(mem):
                break
            rows.append((r, mem[rb + 0], mem[rb + 1], mem[rb + 0x19d]))
        cnt_w = struct.unpack_from("<H", mem, base + 0x12e10 + 0xd88)[0]
        per_game[os.path.relpath(slot, ROOT)] = (tbl[:8], names[:8], rows, cnt_w)

    if not per_game:
        print("honest negative: no save decoded")
        return 1
    print("== distinct ship-lib slot tables (names of words 0..7) ==")
    for names, n in tables.most_common():
        print("  x%-3d %s" % (n, [os.path.basename(x).lower() for x in names]))
    print("\n== per-save roster row probe (row+0 should == r; row+1 = specnum;"
          " row+0x19d = ability mirror == row+1) ==")
    shown = 0
    for path, (tbl, names, rows, cnt_w) in per_game.items():
        if shown >= 6:
            break
        print("%s  race-count-word[STATE+0xd88]=%d" % (path, cnt_w))
        print("   rows: " + "  ".join("r%d:[r0=%d spec=%d mir=%d]" % r for r in rows))
        print("   tbl0..7=%s" % list(tbl))
        shown += 1
    print("\n== TABLE CONTENT CONSTANT ACROSS ALL SAVED GAMES? ==")
    print("   distinct table name-tuples: %d over %d saves" %
          (len(tables), sum(tables.values())))
    return 0


if __name__ == "__main__":
    sys.exit(main())
