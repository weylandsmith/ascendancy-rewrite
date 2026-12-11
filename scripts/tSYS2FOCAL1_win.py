#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2FOCAL-1 (1b) — is the vendor focal a VERBATIM struct copy?

COB side (scripts/tSYS2FOCAL1_cob.py, measured): the float 726.2952270507812
occurs 14x in game/ascend02.cob, one PAIR per TSV blob (battle, beginnew,
galactic, planet, ship, species, tutintro), each inside the float sextet

    ..., 1.0, 35.0, 726.2952, 1.0, 100000.0, 0.0, 0.0, -1500, ...

and 726.2952270507812 is BIT-EXACTLY 229/tan(35.0deg/2) (bits 0x443592e5), so
the adjacent 35.0 is a horizontal FOV in degrees and 229 px is the half-width
it was computed for.

Disassembly side (work/r331_disasm.txt): the window block reads [w+0x4e6e]
(focal) and ALSO fcomps [w+0x4e72] and [w+0x4e76] at 0x1c50f/0x1c525/0x1c5c5 —
offsets that would be exactly the `1.0` and `100000.0` neighbours if the record
were copied into the window at the SAME relative offsets.

This script reads the window block (ds 0xd9a89c, located by name "BatModeWnd"
at +0x20, per tSYSVIEWBANK-1 pass 2) in real saves and dumps the float field
lattice around +0x4e6e to test the verbatim-copy hypothesis, plus the two
screen-centre fields +0x4f20/+0x4f22 as 16.16 px.
"""
import glob
import os
import struct
import sys
import zipfile

DS = 0x242000
SIG_OFF = 0x48518
CAP_OFF = 0x1D2E
NAME_OFF = 0x20
FOCAL_OFF = 0x4E6E


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, DS + SIG_OFF + h) ==
                (639, 479, 640, 480) and
                mem[DS + 0x48528 + h:DS + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def load_sav(path):
    with zipfile.ZipFile(path) as z:
        for n in z.namelist():
            if n == "Memory":
                return z.read(n)
        for n in z.namelist():
            if n.lower().endswith(".dat"):
                return z.read(n)
    return None


def main(paths):
    for path in paths:
        mem = load_sav(path)
        if mem is None:
            print("%s: no .dat" % path)
            continue
        h = find_H(mem)
        if h is None:
            print("%s: no H" % path)
            continue
        # locate the window by name
        base = None
        want = b"BatModeWnd"
        i = mem.find(want)
        while i >= 0:
            cand = i - NAME_OFF
            if struct.unpack_from("<I", mem, cand + CAP_OFF)[0] == 0x80:
                base = cand
                break
            i = mem.find(want, i + 1)
        if base is None:
            print("%s: no BatModeWnd block" % path)
            continue
        dsrel = base - DS - h
        print("== %s  H=0x%x  window linear 0x%x  ds 0x%x" %
              (os.path.basename(path), h, base, dsrel))
        foc = struct.unpack_from("<f", mem, base + FOCAL_OFF)[0]
        print("   focal[+0x4e6e] = %.7f  bits 0x%08x" %
              (foc, struct.unpack_from("<I", mem, base + FOCAL_OFF)[0]))
        print("   float lattice around the focal (offset relative to +0x4e6e):")
        row = []
        for k in range(-16, 17):
            off = FOCAL_OFF + 4 * k
            v = struct.unpack_from("<f", mem, base + off)[0]
            row.append("%+d:%.6g" % (4 * k, v))
        for i in range(0, len(row), 8):
            print("     " + "  ".join(row[i:i + 8]))
        print("   COB sextet for comparison: -8:1  -4:35  +0:726.295  "
              "+4:1  +8:100000  +12:0  +16:0  +20:-1500")
        for name, off in (("centre-x +0x4f20", 0x4F20),
                          ("centre-y +0x4f22", 0x4F22),
                          ("zoom +0x4f16", 0x4F16)):
            u = struct.unpack_from("<I", mem, base + off)[0]
            print("   %-16s raw 0x%08x  /65536 = %.4f" %
                  (name, u, u / 65536.0))
        # the window rect: the BatModeWnd screen rows 7..473 are pinned in
        # _wip_tSYS2BG.md F16; look for them as a WORD quad near the object head
        print("   head words +0x00..+0x40:",
              " ".join("%d" % w for w in
                       struct.unpack_from("<20H", mem, base)))


if __name__ == "__main__":
    args = sys.argv[1:]
    if not args:
        args = ["work/r1/playcap/save/41.sav",
                "work/r1/playcap/save/60.sav",
                "work/r1/playcap-20261014-214407/save/41.sav"]
    main(args)
