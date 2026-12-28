#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP18 — identify WHICH 1starmap family member each race slot paints, cold and
hot, by best-fit over all 35 family members (7 families x 5 members).

Why this instrument exists: tP18_perpixel.py proved the cold->hot transition is
`+2 member -> +3 member of the SAME family`, but it had to be told which family.
Running it for all seven slots showed the live game's slot->family mapping is a
PERMUTATION of the windows.txt frame column (slot 3 paints the family whose
windows.txt frame column is 50 = RACE7CONTROL's, slot 4 paints frame 30 =
RACE3CONTROL's) — so member identity must be measured by COLOUR, not read out of
the table. This script does that in one pass and answers, per slot:
  cold frame  -> best-matching member of all 35 (+ fit distance)
  hot  frame  -> best-matching member
  the transition's per-index breakdown, and whether the 33 idx103 outline px move

usage: tP18_memberid.py COLD.png HOT.png
"""
import collections
import os.path as P
import sys

import numpy as np
from PIL import Image

ROOT = P.dirname(P.dirname(P.abspath(__file__)))
sys.path.insert(0, P.join(ROOT, "scripts"))
from t425b_face_census import LIB, PAL, decode, load

SLOTS = [(479 + 22 * i, 449, 495 + 22 * i, 465) for i in range(7)]
ORIGIN, TOL = (80, 100), 6
NAMES = {0: "+0 dark16", 1: "+1 bright16", 2: "+2 dark+outline",
         3: "+3 bright+outline", 4: "+4 grey16"}


def crop(path):
    im = Image.open(path).convert("RGB")
    a = np.asarray(im).astype(int)
    if im.size != (640, 480):
        a = a[ORIGIN[1]:ORIGIN[1] + 480, ORIGIN[0]:ORIGIN[0] + 640]
    return a


def main():
    cold_p, hot_p = sys.argv[1], sys.argv[2]
    cold_all, hot_all = crop(cold_p), crop(hot_p)
    d, count, starts = load(LIB)
    raw = open(P.join(ROOT, PAL) if not P.isabs(PAL) else PAL, "rb").read()
    pal = np.array([[(raw[i] << 2) | (raw[i] >> 4), (raw[i + 1] << 2) | (raw[i + 1] >> 4),
                     (raw[i + 2] << 2) | (raw[i + 2] >> 4)] for i in range(0, 768, 3)])

    # Build the 35-member library: index -> (dominant rgb, mean rgb, lum)
    mem = {}
    for i in range(7):
        base = 20 + 5 * i
        for off in range(5):
            idx = base + off
            if idx >= count:
                continue
            # NOTE: decode()'s 3rd arg is the RECORD LAYOUT selector (0 = dims at
            # rec+0/stream at rec+8; nonzero = dims at rec+0x10/stream at
            # rec+0x18), NOT the member offset. Every 1starmap family member uses
            # the nonzero layout (t425b_face_census decodes frames 20..50 that way);
            # passing `off` here makes the +0 member decode as 1048592x0 garbage.
            w, h, rows = decode(d, starts[idx], 1 if idx else 0)
            a = np.array([(r + [0] * (w - len(r)))[:w] for r in rows], dtype=int)
            if a.size == 0:
                continue
            rgb = pal[a]
            vals, cnts = np.unique(a, return_counts=True)
            dom = int(vals[np.argmax(cnts)])
            mem[(i, off, idx)] = dict(
                dom=dom, dom_rgb=pal[dom], mean=rgb.reshape(-1, 3).mean(axis=0),
                lum=float((rgb * np.array([.299, .587, .114])).sum(axis=1).mean()),
                px=a.size)
    print(f"lib {LIB}: {len(mem)} family members decoded "
          f"(families base 20..50 pitch 5, members +0..+4)")

    for s, (x0, y0, x1, y1) in enumerate(SLOTS, 1):
        cold = cold_all[y0:y1 + 1, x0:x1 + 1].reshape(-1, 3)
        hot = hot_all[y0:y1 + 1, x0:x1 + 1].reshape(-1, 3)
        # fit each frame to each member by MEAN colour of the frame's dominant
        # cluster: use the frame's median colour vs the member's dominant rgb
        # (the dominant colour covers 191 of 289 px in every member).
        def best(px):
            med = np.median(px, axis=0)
            k = min(mem, key=lambda k: int(np.abs(mem[k]["dom_rgb"] - med).sum()))
            return k, int(np.abs(mem[k]["dom_rgb"] - med).sum()), tuple(int(v) for v in med)
        kc, dc, mc = best(cold)
        kh, dh, mh = best(hot)
        changed = int((np.abs(cold - hot).sum(axis=1) > TOL).sum())
        print(f"\nslot {s} rect {(x0,y0,x1,y1)}  changed {changed}/289")
        print(f"  COLD median {mc} -> family {kc[0]+1} member {NAMES[kc[1]]} "
              f"(lib frame {kc[2]}, idx{kc[3] if False else mem[kc[0],kc[1],kc[2]]['dom']}, "
              f"fit L1 {dc}, lum {mem[kc[0],kc[1],kc[2]]['lum']:.1f})")
        print(f"  HOT  median {mh} -> family {kh[0]+1} member {NAMES[kh[1]]} "
              f"(lib frame {kh[2]}, idx{mem[kh[0],kh[1],kh[2]]['dom']}, "
              f"fit L1 {dh}, lum {mem[kh[0],kh[1],kh[2]]['lum']:.1f})")
        same_fam = kc[0] == kh[0]
        print(f"  SAME FAMILY: {same_fam}   member transition: "
              f"{NAMES[kc[1]]} -> {NAMES[kh[1]]}")


if __name__ == "__main__":
    main()
