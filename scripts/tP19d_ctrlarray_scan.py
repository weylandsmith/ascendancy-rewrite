#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19d step 5: DIRECT witness — find the live RACECONTROLS control array and
read the shapeframe words the vendor actually stored.

Producer (static, save-runtime code, tP19d_ctrlarray_read.py header): 0x32000
writes `word ptr [i*0xe + [esi+0xab] + 0xc] = 20 + 5*race_row(i)[+2]` for
i < word[state+0xd88] (DS 0x255b98, the t295 RACE-COUNT word).

So the control array is a stride-14 record array whose +0xc words are the
shapeframes. For this save the colour bytes are [0,1,6,2,2,0,0] so the vendor's
stored frames must be 20+5c = [20,25,50,30,30,20,20] and the PAINTED frame
(visible = +2, filtered = +4) must show 22/27/52/32 or 24/29/54/34 in the
records. Scan the whole saved memory image for stride-14 runs matching either
vector, print the records, and dump the enclosing object (+0xab back-pointer).

POINTER LAW: DS offset X -> member B+0x82bb0+X ; u32 value in RAM is
guest-physical -> member = value - 0x88.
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
CNT_DS = 0x255B98 - 0x242000


def main():
    pay = open(f"{ROOT}/work/ascend_payload.bin", "rb").read()
    savs = sys.argv[1:] or sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                                  key=os.path.getmtime)[-2:]
    for sav in savs:
        mem = zipfile.ZipFile(sav).read("Memory")
        votes, _ = find_base(mem, build_anchors(pay))
        B = votes.most_common(1)[0][0]
        mb = lambda X: B + MEMBER + X          # noqa: E731
        rows = [mem[mb(RACE_BASE) + 0x1EE * i: mb(RACE_BASE) + 0x1EE * (i + 1)]
                for i in range(7)]
        colour = [r[2] for r in rows]
        cnt = struct.unpack_from("<H", mem, mb(CNT_DS))[0]
        print(f"\n=== {os.path.basename(sav)}  B={B:#x} race_count[0x255b98]={cnt}")
        print(f"    race rows: owner={[r[0] for r in rows]} spec={[r[1] for r in rows]} "
              f"colour(+2)={colour}")
        for tag, vec in (("base  20+5c", [20 + 5 * c for c in colour]),
                         ("vis+2", [20 + 5 * c + 2 for c in colour]),
                         ("filt+4", [20 + 5 * c + 4 for c in colour]),
                         ("table 20+5i", [20 + 5 * i for i in range(7)])):
            pat = struct.pack("<4H", *vec[:4])
            hits, s = [], 0
            while True:
                k = mem.find(pat, s)
                if k < 0:
                    break
                hits.append(k)
                s = k + 1
            print(f"    {tag:12s} {vec[:4]} stride-14 4-word hits: {len(hits)} "
                  f"{[hex(h) for h in hits[:6]]}")
            for k in hits[:6]:
                recs = [struct.unpack_from("<4H", mem, k + 14 * i) for i in range(7)
                        if k + 14 * i + 8 <= len(mem)]
                print(f"      @{hex(k)} (DS {k - B - MEMBER:#x}) recs +0/+2/+4/+6: {recs}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
