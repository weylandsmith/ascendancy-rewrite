#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19h: differential across the save corpus — WHERE does the day counter live?

The static sweep (scripts/tP19h_writer_scan.py, tP19h_writer_census.py) proved
there is no store to guest-phys 0x254e10 anywhere in the code payload. The
surviving explanations are (a) the counter the game actually increments is at a
different address in some builds/sessions, or (b) something outside the game's
own code writes it. A differential settles (a) cheaply: find two saves with
DIFFERENT day values and diff the whole Memory member. The set of addresses
that changed by the day delta is the candidate set; if 0x254e10 is the only
place the day lives, the candidate set is tiny and its address is confirmed.

usage: tP19h_day_diff.py [savdir ...]
"""
import glob
import os
import struct
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
DS = 0x242000
DAY_OFF = 0x12E10


def load(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    return mem, H


def main():
    dirs = sys.argv[1:] or [
        f"{ROOT}/work/r1/playcap/save",
        f"{ROOT}/work/r1/save-bank-20261226",
    ]
    seen = {}
    files = []
    for d in dirs:
        for f in sorted(glob.glob(os.path.join(d, "*.sav"))):
            try:
                mem, H = load(f)
            except Exception as e:
                print(f"skip {f}: {e}")
                continue
            day = struct.unpack_from("<I", mem, DS + H + DAY_OFF)[0]
            files.append((f, day, mem, H))
            seen.setdefault(day, []).append(f)
    print(f"{len(files)} saves readable; "
          f"{len(seen)} distinct day values at DS+0x{DAY_OFF:x}")
    for day in sorted(seen, reverse=True)[:15]:
        print(f"   day {day}: {len(seen[day])} saves, e.g. "
              f"{os.path.basename(seen[day][0])}")
    days = sorted(seen, reverse=True)
    if len(days) < 2:
        print("\nDIFFERENTIAL NOT AVAILABLE: only one day value in the corpus.")
        return
    # prefer an ADJACENT-day pair (delta 1) from the same directory: that is a
    # single round advance, so the diff is the round's effect and nothing else.
    pair = None
    for i in range(len(days) - 1):
        if days[i] - days[i + 1] == 1:
            da, db = days[i], days[i + 1]
            dirsa = {os.path.dirname(x[0]) for x in files if x[1] == da}
            dirsb = {os.path.dirname(x[0]) for x in files if x[1] == db}
            common = dirsa & dirsb
            if common:
                d = sorted(common)[0]
                fa = next(x for x in files if x[1] == da and os.path.dirname(x[0]) == d)
                fb = next(x for x in files if x[1] == db and os.path.dirname(x[0]) == d)
                pair = (fa, fb)
                break
    if pair is None:
        fa = next(x for x in files if x[1] == days[0])
        fb = next(x for x in files if x[1] == days[1])
        pair = (fa, fb)
    fa, da, mema, Ha = pair[0]
    fb, db, memb, Hb = pair[1]
    print(f"\ndiffing day {da} ({fa}) vs day {db} ({fb}), delta {da - db}")
    n = min(len(mema), len(memb))
    diffs = [i for i in range(n) if mema[i] != memb[i]]
    print(f"   {len(diffs)} differing bytes in the first {n - Ha} runtime bytes")
    hits = []
    for i in range(0, n - 4, 4):
        va = struct.unpack_from("<I", mema, i)[0]
        vb = struct.unpack_from("<I", memb, i)[0]
        if va - vb == da - db and va > 50:
            hits.append((i - Ha, va, vb))
    print(f"   u32-aligned words that moved by exactly the day delta: {len(hits)}")
    p0 = struct.unpack_from("<I", mema, DS + Ha + 0x5AF0)[0] - 0x2B3CC
    for rt, va, vb in hits[:60]:
        where = (f"DS+{rt - DS:#x}" if DS <= rt < DS + 0x200000 else
                 f"code {rt - p0:#x}" if p0 <= rt < p0 + 0x82bb0 else
                 f"runtime {rt:#x}")
        print(f"      {where:<18} {vb} -> {va}")


if __name__ == "__main__":
    main()
