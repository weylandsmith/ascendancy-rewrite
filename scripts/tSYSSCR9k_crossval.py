#!/usr/bin/env python3
"""tSYSSCR-9K P2 — cross-validate [rec+0xa7]>>24 = HULL CLASS across banks.

Law under test (ships.md S18 t184 + this session's F3):
  cap dword[rec+0x15a] == u16_live(0x6842 + 2*hull) where hull = a7>>24
  name@rec+0x34 == hull-name table DAT_00078484 + hull*0x14 (AI ships;
  player ships carry custom names per the t184 skip law).
Usage: tSYSSCR9k_crossval.py [savedir ...]
"""
import glob
import os
import re
import struct
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OFF = 0x82bb0
DIRS = sys.argv[1:] or [
    "work/r1/bank-t1086-preplay", "work/r1/bank-play-20261111-t377",
    "work/r1/bank-t1096", "work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/save",
    "work/r1/bank-t1254"]


def main():
    hulls = {}
    capok = captot = nameok = nametot = 0
    uniq = {}
    bad = []
    for d in DIRS:
        if not os.path.isdir(d):
            print(f"skip missing {d}")
            continue
        for p in sorted(glob.glob(os.path.join(d, "*.sav"))):
            try:
                mem = zipfile.ZipFile(p).read("Memory")
            except Exception:
                continue
            hits = {mo.start() - (OFF + 0x73e40 + 8)
                    for mo in re.finditer(b"\x1e\x00Factory", mem)}
            if len(hits) != 1:
                continue
            B = hits.pop()
            g = lambda X: B + OFF + X
            try:
                n = min(struct.unpack_from("<I", mem, g(0x43489))[0] >> 16,
                        107)
            except Exception:
                continue
            for k in range(n):
                r = g(0x3a095) + k * 0x162
                own = struct.unpack_from("<I", mem, r + 0x54)[0] >> 16
                if own >= 20 or mem[r + 0x58] != 4:
                    continue
                a7 = struct.unpack_from("<I", mem, r + 0xa7)[0]
                hull = a7 >> 24
                cap = struct.unpack_from("<I", mem, r + 0x15a)[0]
                try:
                    lawv = struct.unpack_from(
                        "<I", mem, g(0x6842) + 2 * hull)[0] >> 16
                except Exception:
                    lawv = None
                captot += 1
                ok = lawv == cap
                capok += ok
                if not ok:
                    bad.append((d, os.path.basename(p), k, hex(a7), hull,
                                cap, lawv))
                nm = mem[r + 0x34:r + 0x34 + 30].split(b"\x00")[0]
                hn = mem[g(0x78484) + hull * 0x14:
                         g(0x78484) + hull * 0x14 + 0x14].split(b"\x00")[0]
                if own != 0:      # AI rows: name-copy NOT skipped
                    nametot += 1
                    nameok += (nm == hn)
                hulls[hull] = hulls.get(hull, 0) + 1
                uniq[(k, own, a7, nm)] = uniq.get((k, own, a7, nm), 0) + 1
    print(f"kind4 rows={captot} cap-law match {capok}/{captot} "
          f"AI name==hull-table {nameok}/{nametot}")
    print("hull histogram:", dict(sorted(hulls.items())))
    if bad:
        print("cap-law violations (first 10):")
        for b in bad[:10]:
            print("  ", b)
    print("distinct (rec,own,a7,name) tuples across banks:")
    for (k, own, a7, nm), c in sorted(uniq.items()):
        print(f"  rec{k:3d} own{own} a7={a7:#09x} hull={a7>>24} "
              f"name={nm.decode('latin1','replace')!r} x{c}")


if __name__ == "__main__":
    main()
