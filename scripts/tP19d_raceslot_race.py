#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19d-RACESLOT-RACEORDER — which RACE does race-filter slot i paint?

QUESTION (docs/re/_wip_tP18RACECTRL.md F6): the windows.txt RACE<N>CONTROL rows
give SHAPEFRAME 20/25/30/35/40/45/50 in TABLE order (1..7), but the live strip
paints, in slot order 1..4, family bases 20,25,50,30 -- a permutation. So the
vendor's face index is NOT the slot index. This script reads the stride-0x1ee
race table at runtime 0x12e16 out of the production ring autosaves and prints,
per row i (i = owner index = filter bit 1<<i, per t425: byte[esi+0xd8] bit i
filters "race idx i" and the star-draw loop 0x27258..0x272ac skips race i's
stride-0x1ee records when bit i is clear):

    +0  owner index r          (income-law S-TSYSSCR21)
    +1  specnum 0..20          (raceNN data side, OQ-009)
    +2  RACE COLOUR BYTE       (0x29980 `mov al,[ebp+0x12e18]` -> star-paint
                                colour index 0x13 + 4*byte, t425b S-f)
    +3,+4  neighbours for context
    +0x19d ability mirror       (== row+1, income-law cross-check)

and pairs that with the FACE FAMILY measured live by tP18 F5/F6.

THE FACE-FAMILY <-> COLOUR-BYTE IDENTITY (derived here, verified below):
  tP18_memberid measured the +2 member's dominant palette index per family:
     family base 20 -> idx16, 25 -> idx20, 30 -> idx24, 50 -> idx40
     i.e. dominant idx = 16 + 4*k   where k = (base-20)/5 = family index
  t425b's star-paint law gives colour idx = 0x10 + 4*byte(+2) (16 + 4*v).
  Same ramp, so: family index k == race-record byte +2.
  => PREDICTION: slot i paints family base 20 + 5*byte(+2 of row i).
     tP18 measured live bases [20,25,50,30] for slots 1..4, so byte+2 of rows
     0..3 MUST read [0,1,6,2] if the colour byte is the face index.

Exit 0 = prediction confirmed on >=1 save; 1 = refuted / nothing decoded;
2 = harness error.
"""
import os
import struct
import sys
import zipfile
from collections import Counter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
from r1_sav_scan import build_anchors, find_base  # noqa: E402

NEEDLE = os.path.join(ROOT, "work", "ascend_payload.bin")
STRIDE = 0x1EE
RACE_BASE = 0x12E16          # &DAT_00012e16
MEMBER_OF_CODE = 0x82BB0     # payload file offset -> member (OQ-011)

# tP18 F5/F6 measured family bases per live slot (slots 1..4 of 1..7; slots
# 5..7 were FILTERED so their face is the +4 grey member, family-invariant).
MEASURED_BASE = {0: 20, 1: 25, 2: 50, 3: 30}


def rows_from_slot(mem, pay):
    anch = build_anchors(pay)
    votes, _ = find_base(mem, anch)
    if not votes or votes.most_common(1)[0][1] < 5:
        return None, None
    B = votes.most_common(1)[0][0]
    base_member = B + MEMBER_OF_CODE + RACE_BASE
    out = []
    for i in range(7):
        off = base_member + STRIDE * i
        rec = mem[off:off + 0x220]
        if len(rec) < 0x220:
            return B, None
        out.append(dict(
            i=i,
            owner=rec[0],
            spec=rec[1],
            colour=rec[2],
            b3=rec[3],
            b4=rec[4],
            mirror=struct.unpack_from("<H", rec, 0x19d)[0],
        ))
    return B, out


def main():
    if not os.path.exists(NEEDLE):
        print(f"harness: needle missing {NEEDLE}")
        return 2
    pay = open(NEEDLE, "rb").read()
    dirs = sys.argv[1:] or [os.path.join(ROOT, "work/r1/playcap")]
    seen = 0
    vectors = Counter()
    verdicts = Counter()
    for d in dirs:
        savedir = d if os.path.isdir(os.path.join(d, "save")) is False and \
            os.path.isdir(d) and any(x.endswith(".sav") for x in os.listdir(d)) \
            else os.path.join(d, "save")
        if not os.path.isdir(savedir):
            continue
        for f in sorted(x for x in os.listdir(savedir) if x.endswith(".sav")):
            try:
                mem = zipfile.ZipFile(os.path.join(savedir, f)).read("Memory")
            except Exception:
                continue
            B, rows = rows_from_slot(mem, pay)
            if not rows:
                continue
            seen += 1
            colour = [r["colour"] for r in rows]
            spec = [r["spec"] for r in rows]
            vectors[(tuple(colour), tuple(spec))] += 1
            if seen <= 2 or seen % 20 == 0:
                print(f"{f}: B={B:#x} owner={[r['owner'] for r in rows]} "
                      f"spec={spec} colour={colour} "
                      f"face_base={[20 + 5 * c if c < 7 else None for c in colour]} "
                      f"mirror@19d={[r['mirror'] for r in rows]}")
            pred = [20 + 5 * c for c in colour]
            ok = all(pred[k] == v for k, v in MEASURED_BASE.items())
            verdicts["match" if ok else "MISMATCH"] += 1
    if not seen:
        print("negative: no slot decoded")
        return 2
    print(f"\nSLOTS {seen}  verdicts: {dict(verdicts)}")
    print("distinct (colour, spec) vectors:")
    for (c, s), n in vectors.most_common():
        print(f"  n={n} colour={list(c)} spec={list(s)} "
              f"face_base={[20 + 5 * x if x < 7 else None for x in c]}")
    print("PREDICTION slot i -> family 20+5*colour_byte(row i):",
          "CONFIRMED" if verdicts.get("match") == seen else "REFUTED/Partial")
    return 0 if verdicts.get("match") else 1


if __name__ == "__main__":
    sys.exit(main())
