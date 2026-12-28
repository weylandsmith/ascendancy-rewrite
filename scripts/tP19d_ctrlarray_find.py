#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19d step 7: find the LIVE RACECONTROLS control array in the save image.

0x32000 stores `word ptr [i*0xe + [esi+0xab] + 0xc] = 20 + 5*race_row(i)[+2]`,
so the frames sit at OFFSET 12 inside each 14-byte control record — the earlier
scan (tP19d_ctrlarray_scan.py) searched them as CONSECUTIVE words and therefore
could not hit. This scan walks stride 14 with the 6 in-between bytes
unconstrained, for the measured colour vector and for the windows.txt template.

Measured colour vector this sitting (tP19d_raceslot_race.py, 20 saves):
row+2 = [0,1,6,2,2,0,0]  ->  20+5c = [20,25,50,30,30,20,20]
Template (windows.txt ln429-435 SHAPEFRAME column) = [20,25,30,35,40,45,50].
Also probe +2 (visible member) and +4 (grey member) offsets in case the store
keeps the member offset in the record.

If a hit is found, print the surrounding record and hunt a back-pointer to the
owning window so win+0xd8 (the race-visible mask) and win+0xab can be read.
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


def find_strided(mem, vals, stride=STRIDE, off=FRAME_OFF):
    """positions p where u16(p+off+stride*k) == vals[k] for all k."""
    n = len(vals)
    span = stride * (n - 1) + 2
    hits = []
    p = 0
    limit = len(mem) - span
    while p < limit:
        if struct.unpack_from("<H", mem, p + off)[0] == vals[0]:
            ok = True
            for k in range(1, n):
                if struct.unpack_from("<H", mem, p + off + stride * k)[0] != vals[k]:
                    ok = False
                    break
            if ok:
                hits.append(p)
        p += 1
    return hits


def main():
    pay = open(f"{ROOT}/work/ascend_payload.bin", "rb").read()
    savs = sys.argv[1:] or sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                                  key=os.path.getmtime)[-1:]
    for sav in savs:
        mem = zipfile.ZipFile(sav).read("Memory")
        votes, _ = find_base(mem, build_anchors(pay))
        B = votes.most_common(1)[0][0]
        rows = [mem[B + MEMBER + RACE_BASE + 0x1EE * i:
                    B + MEMBER + RACE_BASE + 0x1EE * (i + 1)] for i in range(7)]
        colour = [r[2] for r in rows]
        base = [20 + 5 * c for c in colour]
        print(f"\n=== {os.path.basename(sav)} B={B:#x} colour={colour}")
        for name, vals in (("colour 20+5c (4 slots)", base[:4]),
                           ("colour 20+5c +2", [v + 2 for v in base[:4]]),
                           ("colour 20+5c +4", [v + 4 for v in base[:4]]),
                           ("windows.txt template", [20, 25, 30, 35])):
            h = find_strided(mem, vals)
            print(f"  {name:26s} {vals}: {len(h)} hits {[hex(x) for x in h[:8]]}")
            for p in h[:4]:
                recs = [struct.unpack_from("<7H", mem, p + STRIDE * k)
                        for k in range(7) if p + STRIDE * k + 14 <= len(mem)]
                print(f"    p={p:#x} (DS {p - B - MEMBER:#x}) recs +0/+2/+4/+6/+8/+a/+c/+e:")
                for k, r in enumerate(recs):
                    print(f"      slot{k}: " + " ".join(f"{v:6d}" for v in r))
    return 0


if __name__ == "__main__":
    sys.exit(main())
