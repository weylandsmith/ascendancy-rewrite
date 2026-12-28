#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP17-HOTFACE-INTEL — census helper for the Intelligence rail row.

Crops an 800x600 root grab to the 640x480 game frame (+80+100, t250 law),
resolves the capture shift per frame (max-navy, t386 law / tP16 F5.1), and
reports navy/teal pixel counts per rail rect with L1<=6 tolerance (live x11
colour drift +-1, tP16 F6).

Rects are windows.txt verbatim (work/r1/game-t288/windows.txt):
  RACES        ln181  474,286-632,316   STATE "1 1"
  Intelligence ln844  474,303-632,333   STATE "1 7"   <- overlaps RACES by 14 rows
The Intel rect overlaps RACES (tP16 F5.3), so the census ALSO reports the
Intel-exclusive band y317-333 which cannot belong to any other rail row.

usage: tP17INTEL_census.py IMG [IMG ...]
"""
import sys
import numpy as np
from PIL import Image

NAVY = (12, 32, 48)   # palette 242 cold fill (t400 S5)
TEAL = (16, 69, 77)   # palette 150 hot fill (tP14/tP15/tP16 F6)
RAIL = {"STATUS": (474, 130, 632, 160), "FLEET": (474, 169, 632, 199),
        "RESEARCH": (474, 208, 632, 238), "SPECIALAB": (474, 247, 632, 277),
        "RACES": (474, 286, 632, 316), "INTEL": (474, 303, 632, 333)}
# The band of the Intel rect no other rail rect covers (RACES ends y316).
INTEL_ONLY = (474, 317, 632, 333)
TOL = 6


def crop(path):
    im = Image.open(path).convert("RGB")
    a = np.asarray(im).astype(int)
    if im.size != (640, 480):
        a = a[100:580, 80:720]
    return a


def close(z, c, tol=TOL):
    return int((np.abs(z - np.array(c)).sum(axis=2) <= tol).sum())


def resolve_shift(a):
    return max(((sum(close(a[y0 + sh:y1 + sh, x0:x1 + 1], NAVY)
                    for x0, y0, x1, y1 in RAIL.values()), sh)
                for sh in (0, 40)))[1]


def census(a, sh):
    out = {}
    for n, (x0, y0, x1, y1) in RAIL.items():
        z = a[y0 + sh:y1 + sh, x0:x1 + 1]
        out[n] = (close(z, NAVY), close(z, TEAL))
    x0, y0, x1, y1 = INTEL_ONLY
    z = a[y0 + sh:y1 + sh, x0:x1 + 1]
    out["INTEL_ONLY"] = (close(z, NAVY), close(z, TEAL))
    return out


def main():
    for p in sys.argv[1:]:
        a = crop(p)
        sh = resolve_shift(a)
        c = census(a, sh)
        print(f"{p} shift={sh} " + " ".join(f"{k} n={v[0]} t={v[1]}"
                                            for k, v in c.items()))


if __name__ == "__main__":
    main()
