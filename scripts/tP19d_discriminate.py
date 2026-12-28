#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19d discriminator: which race-record byte holds the FACE-FAMILY index?

The live strip paints family bases [20,25,50,30] for slots 0..3
(docs/re/_wip_tP18RACECTRL.md F6), i.e. family indices [0,1,6,2]. Scan every
byte offset of the stride-0x1ee race rows for an offset whose rows 0..3 read
[0,1,6,2] -- that offset is the candidate face-index byte. Rows 4..6 are
filtered live so they cannot discriminate; print them for context.
"""
import os
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
sys.path.insert(0, os.path.join(ROOT, "scripts"))
from r1_sav_scan import build_anchors, find_base  # noqa: E402

pay = open(os.path.join(ROOT, "work", "ascend_payload.bin"), "rb").read()
sav = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, "work/r1/playcap/save/60.sav")
mem = zipfile.ZipFile(sav).read("Memory")
votes, _ = find_base(mem, build_anchors(pay))
B = votes.most_common(1)[0][0]
base = B + 0x82BB0 + 0x12E16
rows = [mem[base + 0x1EE * i: base + 0x1EE * (i + 1)] for i in range(7)]
print("sav", os.path.basename(sav), "B=", hex(B))
target = [0, 1, 6, 2]
hits = [off for off in range(0x1EE) if [r[off] for r in rows[:4]] == target]
print("byte offsets with rows0..3 == [0,1,6,2]:", [hex(h) for h in hits])
for off in hits:
    print("   off", hex(off), "7-vector", [r[off] for r in rows])
for i, r in enumerate(rows):
    print(f"row{i} [0:0x20]", r[:0x20].hex())
