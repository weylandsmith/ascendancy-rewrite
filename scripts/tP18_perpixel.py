#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP18 — per-pixel proof that the hover face is the family's +3 member.

tP18_face_family.py established the colour correspondence at the DOMINANT-colour
level (a family's +2 member dominant index == the measured cold colour, its +3
member dominant index == the measured hot colour, within the live x11 drift).
This script closes it PER PIXEL: for a cold frame and its hover frame, every one
of the 289 px in a slot rect is classified against the +2 and +3 members'
palette indices and the transition is tabulated.

PREDICTION (family-swap law): the ~191 dominant px go +2dom -> +3dom, and the
33 idx103 OUTLINE px do NOT move (t425b measured 33 outline px in BOTH members).
A runtime ramp or a fill swap would move the outline px too, or produce colours
matching neither member.

usage: tP18_perpixel.py COLD.png HOT.png SLOT_INDEX(1-7)
The live slot->family mapping is a PERMUTATION of the windows.txt frame column
(tP18 F5), so the family is CHOSEN by colour: the family whose +2 dominant
colour is nearest the cold frame's dominant colour.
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


def crop(path):
    im = Image.open(path).convert("RGB")
    a = np.asarray(im).astype(int)
    if im.size != (640, 480):
        a = a[ORIGIN[1]:ORIGIN[1] + 480, ORIGIN[0]:ORIGIN[0] + 640]
    return a


PALRGB = None


def pal():
    global PALRGB
    if PALRGB is None:
        raw = open(P.join(ROOT, PAL) if not P.isabs(PAL) else PAL, "rb").read()
        PALRGB = np.array([[(raw[i] << 2) | (raw[i] >> 4),
                            (raw[i + 1] << 2) | (raw[i + 1] >> 4),
                            (raw[i + 2] << 2) | (raw[i + 2] >> 4)]
                           for i in range(0, 768, 3)])
    return PALRGB


def member(d, starts, idx, off):
    """-> (index array h x w, rgb array h x w, dominant index)."""
    w, h, rows = decode(d, starts[idx], off if off else 0)
    a = np.array([(r + [0] * (w - len(r)))[:w] for r in rows], dtype=int)
    rgb = pal()[a]
    vals, cnts = np.unique(a, return_counts=True)
    return a, rgb, int(vals[np.argmax(cnts)]), int(cnts.max())


def main():
    cold_p, hot_p, slot = sys.argv[1], sys.argv[2], int(sys.argv[3])
    x0, y0, x1, y1 = SLOTS[slot - 1]
    cold = crop(cold_p)[y0:y1 + 1, x0:x1 + 1]
    hot = crop(hot_p)[y0:y1 + 1, x0:x1 + 1]
    d, count, starts = load(LIB)
    changed = (np.abs(cold - hot).sum(axis=2) > TOL)
    print(f"slot {slot} rect {(x0, y0, x1, y1)}   changed px "
          f"{int(changed.sum())}/{changed.size}")

    dom_cold = np.median(cold.reshape(-1, 3), axis=0)
    fam = {}
    for i in range(7):
        base = 20 + 5 * i
        if base + 4 >= count:
            continue
        a2, rgb2, dom2, n2 = member(d, starts, base + 2, 2)
        a3, rgb3, dom3, n3 = member(d, starts, base + 3, 3)
        fam[i] = dict(base=base, a2=a2, rgb2=rgb2, dom2=dom2, n2=n2,
                      a3=a3, rgb3=rgb3, dom3=dom3, n3=n3,
                      dist=int(np.abs(pal()[dom2] - dom_cold).sum()))
    i = min(fam, key=lambda k: fam[k]["dist"])
    f = fam[i]
    dom2_rgb = tuple(int(v) for v in f["rgb2"].reshape(-1, 3)
                     [f["a2"].ravel() == f["dom2"]][0])
    dom3_rgb = tuple(int(v) for v in f["rgb3"].reshape(-1, 3)
                     [f["a3"].ravel() == f["dom3"]][0])
    print(f"best-matching family index {i+1} (base {f['base']}, windows.txt "
          f"frame {f['base']}): +2 dominant idx{f['dom2']}->{dom2_rgb} "
          f"vs cold median {tuple(int(v) for v in dom_cold)} at L1 {f['dist']}")
    print(f"  +3 dominant idx{f['dom3']} -> {dom3_rgb}")

    # Classify every pixel against the union of the two members' colour sets.
    u2 = f["rgb2"].reshape(-1, 3)
    u3 = f["rgb3"].reshape(-1, 3)
    union = np.concatenate([u2, u3])
    n2 = u2.shape[0]

    def lab(idx):
        return (f"+2 idx{f['a2'].reshape(-1)[idx]}" if idx < n2
                else f"+3 idx{f['a3'].reshape(-1)[idx - n2]}")

    out = []
    for name, img in (("cold", cold), ("hot", hot)):
        px = img.reshape(-1, 3)
        dist = np.abs(px[:, None, :] - union[None, :, :]).sum(axis=2)
        out.append((dist.argmin(axis=1), dist.min(axis=1)))
    ci, cd = out[0]
    hi, hd = out[1]
    ch = changed.reshape(-1)

    trans = collections.Counter((lab(c), lab(h), bool(k))
                                for c, h, k in zip(ci, hi, ch))
    print("\ncold index -> hot index : count (CHANGED only), mean fit distance")
    for (c, h, k), n in sorted(trans.items(), key=lambda z: -z[1]):
        if not k or n < 3:
            continue
        sel = np.array([(cl == c and hl == h) for cl, hl in zip(ci, hi)])
        print(f"  {c:>10} -> {h:<10} x{n:<4} fit cold={cd[sel].mean():5.1f} "
              f"hot={hd[sel].mean():5.1f}")
    unmoved = sum(n for (c, h, k), n in trans.items() if not k)
    print(f"\nunmoved px: {unmoved} / {ch.size}")
    out_c = sum(n for (c, h, k), n in trans.items()
                if k and c.endswith("idx103"))
    print(f"idx103 OUTLINE px that CHANGED on hover: {out_c}  "
          f"(family law predicts 0: both +2 and +3 carry 33 outline px)")


if __name__ == "__main__":
    main()
