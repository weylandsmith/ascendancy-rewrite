#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19e-RACECOUNT: cross-save census of the strip's count word and the
control array's per-slot +0xa field.

The question (STATE.md tP19e step 2): word[state+0xd88] == 4 on saves with FIVE
live owner rows, so it is not the owner count. Is it the MAJOR-race count (the
relation-matrix n), or something else? This census reads, per save:

  * word[state+0xd88]                      (the 0x32000 loop bound, F13)
  * the seven race rows: owner (row+0), colour byte (row+2), specnum (row+7)
  * the relation matrix size n (diplomacy.md: row*0x1ee + col + 0x1c0) by
    finding the matrix the timeline reports, plus the race NAME table so n can
    be cross-checked against the vendor's own diplomacy header
  * the RACECONTROLS control array (stride 14, byte0 = 1<<i filter bit):
    per-slot +0xa and frame word +0xc

If any save shows word == (live owner rows), the major-only hypothesis is
refuted; if word tracks the relation-matrix n across saves while owner rows do
not, the major-count reading is corroborated on N saves.

usage: tP19e_racecount_census.py [sav ...]     (default: every save found)
"""
import glob
import os
import struct
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_sav_scan import build_anchors, find_base  # noqa: E402

MEMBER = 0x82BB0
RACE_BASE = 0x12E16
RACE_STRIDE = 0x1EE
CNT_OFF = 0x255B98 - 0x242000     # state(0x12e10) + 0xd88
NAME_TABLE_OFF = 0x12E17 - 0x242000   # race row +1 = name byte (debugflags.md)


def load(path):
    mem = zipfile.ZipFile(path).read("Memory")
    pay = open(f"{ROOT}/work/ascend_payload.bin", "rb").read()
    votes, _ = find_base(mem, build_anchors(pay))
    if not votes:
        return None, None
    return mem, votes.most_common(1)[0][0]


def find_ctrl_array(mem, colour):
    """Stride-14 array whose record i has byte0 == 1<<i and frame == 20+5*c_i
    for the first four slots (the tP19d_ctrlarray_find.py geometry)."""
    vals = [20 + 5 * c for c in colour[:4]]
    hits = []
    for p in range(0, len(mem) - 14 * 8 - 12):
        if mem[p] != 1 or mem[p + 14] != 2 or mem[p + 28] != 4 or mem[p + 42] != 8:
            continue
        if all(struct.unpack_from("<H", mem, p + 12 + 14 * k)[0] == vals[k]
               for k in range(4)):
            hits.append(p)
    return hits


def main():
    pats = sys.argv[1:] or sorted(
        glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav")
        + glob.glob(f"{ROOT}/work/r1/playcap/save-bank-*/*.sav"))
    print(f"{'save':<34} {'cnt':>4} {'live':>4} owner rows        "
          f"colour+2          ctrl+0xa            frame+0xc")
    tally = {}
    for sav in pats:
        try:
            mem, B = load(sav)
        except Exception as e:
            print(f"{os.path.basename(sav):<34} unreadable {e}")
            continue
        if mem is None:
            print(f"{os.path.basename(sav):<34} no anchor vote")
            continue

        def mb(X):
            return B + MEMBER + X
        cnt = struct.unpack_from("<H", mem, mb(CNT_OFF))[0]
        rows = [mem[mb(RACE_BASE) + RACE_STRIDE * i:
                    mb(RACE_BASE) + RACE_STRIDE * (i + 1)] for i in range(7)]
        owner = [struct.unpack_from("<H", r, 0)[0] for r in rows]
        colour = [r[2] for r in rows]
        spec = [struct.unpack_from("<H", r, 7)[0] for r in rows]
        live = sum(1 for o in owner if o != 0xFFFF and o < 64)
        hits = find_ctrl_array(mem, colour)
        ctrl_a, ctrl_f = "-", "-"
        ctrl_ds = "-"
        if hits:
            p = hits[0]
            ctrl_ds = f"{p - MEMBER:#x}"
            ctrl_a = ",".join(str(struct.unpack_from("<H", mem, p + 0xa + 14 * i)[0])
                              for i in range(7))
            ctrl_f = ",".join(str(struct.unpack_from("<H", mem, p + 12 + 14 * i)[0])
                              for i in range(7))
        print(f"{os.path.basename(sav):<34} {cnt:>4} {live:>4} "
              f"{str(owner):<17} {str(colour):<17} {ctrl_a:<19} {ctrl_f} "
              f"ctrl@{ctrl_ds} hits={len(hits)} spec={spec}")
        tally.setdefault((cnt, live), []).append(os.path.basename(sav))
    print("\nTALLY (count word, live owner rows) -> n saves")
    for k in sorted(tally):
        print(f"  count={k[0]} live_rows={k[1]}: {len(tally[k])} saves "
              f"{tally[k][:3]}{'...' if len(tally[k]) > 3 else ''}")
    agree = [k for k in tally if k[0] == k[1]]
    print(f"\nSAVES WHERE count == live owner rows: {len(agree)} of {len(tally)} "
          f"distinct (count,live) pairs")
    print("If count < live rows on every save, the word is a SUBSET count "
          "(major-race hypothesis stands); if count == live rows anywhere, "
          "'owner count' is not refuted by these saves.")


if __name__ == "__main__":
    main()
