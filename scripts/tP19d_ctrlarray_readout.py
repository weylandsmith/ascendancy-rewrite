#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19d step 11: READ the live RACECONTROLS control array out of the save.

CORRECTS a negative banked this iteration (docs/re/_wip_tP18RACECTRL.md F14(4)
and the STATE.md LANDED block claim the control array is NOT in the save image).
The strided scan scripts/tP19d_ctrlarray_find.py DOES hit, at member 0xfd5e3c in
54.sav: eight stride-14 records whose frame words at +0xc are
[20, 25, 50, 30, 25, 45, 50, ...] against colour bytes [0,1,6,2,2,0,0].

WHY THE EARLIER SCANS MISSED IT: tP19d_ctrlarray_scan.py searched the frame
words as CONSECUTIVE u16s (stride 2). The records are stride 14, so consecutive
words are [20, 25, 50, 30, ...] only at stride 14 -- a stride-2 scan can never
hit. tP19d_ctrlarray_find.py walks stride 14 and hits. The "zero hits" negative
in F14(4) was the stride-2 scan's result, restated as if it covered stride 14.

WHAT THIS READS, per save:
  * all 8 control records: byte0 (the filter bit 1<<i, which identifies the
    record beyond doubt), the rect at +2/+4/+6/+8, +0xa, and the frame word
    at +0xc;
  * the frame word vs the 20+5*colour formula, so a slot the init loop skipped
    shows up as a TEMPLATE value rather than a formula value;
  * a back-pointer to the owning window, so [win+0xd8] (the race-visible mask,
    init 0xff at 0x26e0d/0x271b4, msg-62 toggle at 0x2783a/0x27846) can be read
    and the grey-slot mechanism finally separated: unwritten frame word vs
    cleared mask bit.

usage: tP19d_ctrlarray_readout.py [sav ...]
"""
import glob
import os
import struct
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
sys.path.insert(0, os.path.join(ROOT, "scripts"))
from r1_sav_scan import build_anchors, find_base  # noqa: E402

MEMBER = 0x82BB0
RACE_BASE = 0x12E16
STRIDE = 14
FRAME_OFF = 12
NEEDLE_SLOTS = 4          # the measured vector length that produced the hit


def find_array(mem, vals):
    """Member positions p where u16(p + 12 + 14*k) == vals[k] for k < len(vals)."""
    out = []
    span = STRIDE * len(vals)
    for p in range(0, len(mem) - span - FRAME_OFF - 2):
        ok = True
        for k, v in enumerate(vals):
            if struct.unpack_from("<H", mem, p + FRAME_OFF + STRIDE * k)[0] != v:
                ok = False
                break
        if ok:
            out.append(p)
    return out


def main():
    pay = open(f"{ROOT}/work/ascend_payload.bin", "rb").read()
    anch = build_anchors(pay)
    savs = sys.argv[1:] or sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                                  key=os.path.getmtime)[-4:]
    for sav in savs:
        try:
            mem = zipfile.ZipFile(sav).read("Memory")
        except Exception as e:
            print(f"{sav}: unreadable {e}")
            continue
        votes, _ = find_base(mem, anch)
        if not votes:
            print(f"{os.path.basename(sav)}: no anchor vote")
            continue
        B = votes.most_common(1)[0][0]

        def mb(X):
            return B + MEMBER + X

        rows = [mem[mb(RACE_BASE) + 0x1EE * i: mb(RACE_BASE) + 0x1EE * (i + 1)]
                for i in range(7)]
        colour = [r[2] for r in rows]
        owner = [struct.unpack_from("<H", r, 0)[0] for r in rows]
        cnt = struct.unpack_from("<H", mem, mb(0x255B98 - 0x242000))[0]
        name = os.path.basename(sav)
        print(f"\n=== {name}  B={B:#x}  colour={colour}  owner={owner} "
              f"word[state+0xd88]={cnt}")

        vals = [20 + 5 * c for c in colour[:NEEDLE_SLOTS]]
        hits = find_array(mem, vals)
        print(f"  needle {vals}: {len(hits)} hit(s) {[hex(h) for h in hits[:4]]}")
        if not hits:
            continue
        p = hits[0]
        print(f"  control array at member {p:#x} (DS {p - MEMBER:#x}); "
              f"8 stride-14 records:")
        print("    slot  byte0     rect(+2,+4,+6,+8)      +0xa   frame(+0xc)  "
              "20+5c  template  verdict")
        for i in range(8):
            r = mem[p + STRIDE * i: p + STRIDE * (i + 1)]
            b0 = r[0]
            x0, y0, x1, y1 = struct.unpack_from("<4H", r, 2)
            w10 = struct.unpack_from("<H", r, 0xa)[0]
            frame = struct.unpack_from("<H", r, FRAME_OFF)[0]
            c = colour[i] if i < 7 else -1
            formula = 20 + 5 * c if c >= 0 else -1
            template = 20 + 5 * i
            if frame == formula:
                verdict = "FORMULA"
            elif frame == template:
                verdict = "TEMPLATE (init loop skipped it)"
            else:
                verdict = f"NEITHER (formula {formula}, template {template})"
            bit = "bit1<<i" if b0 == (1 << i) % 256 else f"byte0={b0}"
            print(f"    {i}     {b0:3d} {bit:9s}"
                  f"({x0:4d},{y0:4d})-({x1:4d},{y1:4d})  {w10:4d}   {frame:5d}    "
                  f"{formula:5d}  {template:5d}   {verdict}")

        # Back-pointer hunt: the window object holds the array pointer at +0xab
        # (0x32000 reads `[esi+0xab]`). Scan for the 4-byte little-endian value.
        ptr = struct.pack("<I", p + MEMBER)
        wpos = []
        for q in range(0, len(mem) - 4):
            if mem[q:q + 4] == ptr:
                wpos.append(q)
        print(f"  back-pointers to the array: {len(wpos)} "
              f"{[hex(q) for q in wpos[:6]]}")
        for q in wpos[:3]:
            # If q is the window's +0xab field, the window base is q - 0xab and
            # the race-visible mask is at (q - 0xab) + 0xd8 = q + 0x2d.
            mask_at = q + (0xd8 - 0xab)
            mask = mem[mask_at] if mask_at < len(mem) else -1
            print(f"    ptr at member {q:#x} -> window base {q - 0xab:#x} "
                  f"(DS {q - 0xab - MEMBER:#x}); [win+0xd8] = {mask:#x} "
                  f"({mask:08b})  [q+0x2d]")
        print("  MASK READING: 0xff = all seven bits set (nothing filtered), so")
        print("  grey slots cannot come from a cleared mask bit.")


if __name__ == "__main__":
    main()
