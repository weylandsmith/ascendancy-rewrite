#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-BG2: where does the vendor's nebula placement table come from?

The live-RAM table at ds:0x4348d (stride 13, count WORD ds:0x43502) holds 9
records of BYTE shape-index + 3 floats. Record 0 = (0, 996.195, 339.0, -87.156).
This script searches every file under the given roots for the 12-byte float
triple of record 0 (and the whole 13-byte record) to find the SOURCE FILE, so
the port can READ the table instead of hard-coding it.

Usage: tSYS2BG2_findtable.py [root ...]   (default: extracted game)
"""
import os
import struct
import sys

# EXACT bytes lifted from live RAM (work/r1/playcap/save/41.sav @ ds:0x4348d):
#   00 76 0c 79 44 00 80 a9 43 bd 4f ae c2
REC0_FLOATS = bytes.fromhex("760c7944" "0080a943" "bd4faec2")
REC0 = b"\x00" + REC0_FLOATS


def main(roots):
    hits_full, hits_floats = [], []
    for root in roots:
        for dp, _dn, fn in os.walk(root):
            for f in fn:
                p = os.path.join(dp, f)
                try:
                    with open(p, "rb") as fh:
                        d = fh.read()
                except Exception:
                    continue
                i = d.find(REC0)
                if i >= 0:
                    hits_full.append((p, hex(i)))
                j = d.find(REC0_FLOATS)
                if j >= 0:
                    hits_floats.append((p, hex(j)))
    print("exact 13-byte record (byte 0 + 3 floats) hits:", hits_full or "NONE")
    print("12-byte float triple hits:", hits_floats or "NONE")
    for p, off in hits_floats:
        with open(p, "rb") as fh:
            d = fh.read()
        o = int(off, 16)
        print(f"\n{p} at {off}: context (records at stride 13, forwards):")
        for k in range(-1, 10):
            q = o + 13 * k
            if q < 0 or q + 13 > len(d):
                continue
            idx = d[q]
            try:
                x, y, z = struct.unpack_from("<3f", d, q + 1)
            except Exception:
                continue
            print(f"  k={k:>2} idx={idx:3d} {x:10.3f} {y:9.3f} {z:10.3f}"
                  f"  r={((x*x+z*z) ** 0.5):9.3f}")


if __name__ == "__main__":
    main(sys.argv[1:] or ["extracted", "game"])
