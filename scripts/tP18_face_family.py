#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP18 — does the measured hover brighten match the t425b face FAMILY?

t425b FACE FAMILY LAW (docs/re/_wip_t425.md F5): slot i owns FIVE 1starmap
records at base = 20 + 5i:
   +0 16x16 dark tone      +1 16x16 brighter tone
   +2 17x17 dark + idx103 outline (the VISIBLE face the vendor paints)
   +3 17x17 brighter + outline
   +4 16x16 GREY neutral (the FILTERED face the vendor paints)

tP18 measured LIVE (work/r1/tP18RACECTRL2, ref BASE_park0, 17x17 = 289 px):
  VISIBLE slots 1-4 hover -> 191 px change with the hue PRESERVED:
     slot1 (0,85,41)->(0,142,66)     mean lum 73.1 -> 104.2
     slot2 (74,40,74)->(132,69,140)  mean lum 74.3 -> 108.1
     slot3 (115,48,0)->(198,97,0)    mean lum 89.7 -> 126.2
     slot4 (165,101,0)->(231,190,66) mean lum 148.2 -> 185.3
  FILTERED slots 5-7 hover -> only the 48 px mouse-arrow overlay (lum 33.2 ->
  55.8 is the arrow's own grey/black pixels; the face pixels do not move).

THE TEST THIS SCRIPT RUNS (static, zero capture): if hover paints the +3 member
instead of +2, then decoding the LIBRARY must give
    lum(+2) ~= measured cold   AND   lum(+3) ~= measured hot     per slot,
and the +2 -> +3 delta must be the same ~+30 lum points measured live. If the
library's +2/+3 pair does NOT reproduce the measured cold/hot pair, the hover
face is NOT the +3 member and the mechanism is something else (a runtime ramp).

Decoder: the CANONICAL 1starmap row-walk imported from t425b_face_census.py
(byte opcodes, consume-until-0-terminator then clamp to W — that file's header
records why the while-len(row)<w variant desyncs on this lib; do not reinvent).
Palette: game.pal 6-bit -> 8-bit via c = (v<<2)|(v>>4) (docs/re/palette.md S2).

Read-only over extracted/. usage: tP18_face_family.py
"""
import os.path as P
import struct
import sys

import numpy as np

ROOT = P.dirname(P.dirname(P.abspath(__file__)))
sys.path.insert(0, P.join(ROOT, "scripts"))
from t425b_face_census import LIB, PAL, decode, load  # canonical walk

BASE_FRAME = 20          # windows.txt RACE1CONTROL frame column
PITCH = 5                # t425b: slot i owns records base..base+4
LUM = np.array([0.299, 0.587, 0.114])

# tP18 live measurement (work/r1/tP18RACECTRL2 census, ref BASE_park0):
# the dominant changed colour pair and the rect mean luminance cold -> hot.
LIVE = {1: ((0, 85, 41), (0, 142, 66), 73.1, 104.2),
        2: ((74, 40, 74), (132, 69, 140), 74.3, 108.1),
        3: ((115, 48, 0), (198, 97, 0), 89.7, 126.2),
        4: ((165, 101, 0), (231, 190, 66), 148.2, 185.3)}
NAMES = {0: "+0 dark16", 1: "+1 bright16", 2: "+2 dark+outline",
         3: "+3 bright+outline", 4: "+4 grey16"}


def main():
    d, count, starts = load(LIB)
    raw = open(P.join(ROOT, PAL) if not P.isabs(PAL) else PAL, "rb").read()
    conv = [tuple((c << 2) | (c >> 4) for c in (raw[i], raw[i + 1], raw[i + 2]))
            for i in range(0, 768, 3)]

    # Decode each family member; report dims, mean luminance, chromaticity,
    # and the idx103 outline pixel count (the +2/+3 discriminator).
    fam = {}
    print(f"lib {LIB} records={count}   family base={BASE_FRAME} pitch={PITCH}")
    print("slot member              dims    meanL  chroma  idx103px  "
          "dominant idx->rgb")
    for i in range(7):
        for off in range(5):
            idx = BASE_FRAME + PITCH * i + off
            if idx >= count:
                continue
            w, h, rows = decode(d, starts[idx], off if off else 0)
            arr = np.array([r if r else [0] for r in rows], dtype=object)
            flat = [v for r in rows for v in r if v is not None and v >= 0]
            if not flat:
                print(f"{i+1:>3}  {NAMES[off]:<18} {w}x{h}  EMPTY")
                continue
            a = np.array(flat, dtype=int)
            rgb = np.array([conv[v] for v in a])
            L = float((rgb * LUM).sum(axis=1).mean())
            chroma = float((rgb.max(axis=1) - rgb.min(axis=1)).mean())
            n_out = int((a == 103).sum())
            vals, cnts = np.unique(a, return_counts=True)
            top_v = vals[np.argmax(cnts)]
            fam[(i, off)] = dict(w=w, h=h, lum=L, chroma=chroma, outline=n_out,
                                 dom=int(top_v), dom_rgb=conv[top_v],
                                 px=len(flat))
            print(f"{i+1:>3}  {NAMES[off]:<18} {w:>3}x{h:<3} {L:6.1f} "
                  f"{chroma:6.0f} {n_out:>8}    idx{top_v}->{conv[top_v]} "
                  f"({int(cnts.max())}/{len(flat)}px)")
        print()

    print("=== THE TEST: does +2 -> +3 reproduce the measured cold -> hot? ===")
    print("slot  lib +2 lum  live cold   lib +3 lum  live hot    lib d  live d  "
          "match?")
    for i, (cold_rgb, hot_rgb, cold_l, hot_l) in LIVE.items():
        f2, f3 = fam.get((i - 1, 2)), fam.get((i - 1, 3))
        if not f2 or not f3:
            print(f"{i:>3}   (family member missing)")
            continue
        dl, dh = f2["lum"] - cold_l, f3["lum"] - hot_l
        ok = abs(dl) <= 12 and abs(dh) <= 12
        print(f"{i:>3}   {f2['lum']:9.1f} {cold_l:8.1f}   {f3['lum']:9.1f} "
              f"{hot_l:8.1f}  {f3['lum']-f2['lum']:+5.1f} "
              f"{hot_l-cold_l:+6.1f}   {'YES' if ok else 'NO'}"
              f"   (+2 dom {f2['dom_rgb']} vs live cold {cold_rgb}; "
              f"+3 dom {f3['dom_rgb']} vs live hot {hot_rgb})")
    print("\nReading: 'match?' YES on all four slots means the hover face IS the "
          "+3\nmember of the t425b family (a static art swap, no runtime ramp). "
          "NO means the\nbrighten is computed at runtime and the family law does "
          "not supply the hot face.")


if __name__ == "__main__":
    main()
