#!/usr/bin/env python3
"""tSYS2LANES5 census: lane+0x21/0x22/0x23 byte census across saves 41..60 of
the t338 bank, to test the F1 static law: `mov WORD [edx+0x21],0` runs once
per turn-advance over ALL lanes (stride 0x27, count ds:0x177d3) — so bit0 of
+0x23 must be a PER-TURN RECOMPUTED flag, and consecutive-turn saves must show
lanes going SET->CLEARED without any per-lane clear event.

Lane pool: runtime linear 0x16147 + DS (DS = 0x242000 + H, pointer law);
count WORD ds:0x177d3; stride 0x27 (0x2526c add edx,0x27 — the clear loop's
own stride, matching the lane-record size 0x35? NO: see note below).

STRIDE NOTE (this is itself a check): the clear loop strides 0x27=39, and the
lane pool law banked tSYS2-SUN is stride-39 records at ds:0x16147 — consistent.
(F1's earlier "0x35" was the item-array walk's imul at 0x1d3ae, a DIFFERENT
array indexed by lane index with item stride 0x35; the lane pool itself is 39.)

Prints per-save: turn-ish identity (count, +0x21/22/23 census), and for
consecutive saves the SET->CLEAR / CLEAR->SET transition counts per lane.
"""
import os, sys, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots

RUN = "work/r1/dbg-t338-20261107-224027"
POOL = 0x16147
CNT = 0x177d3
STRIDE = 0x27

slots = load_slots(RUN, idx=None)
print(f"slots: {len(slots)}")
prev = None
rows = []
for fname, mem, H in slots:
    DS = 0x242000 + H
    n = struct.unpack_from("<H", mem, CNT + DS)[0]
    b21 = [mem[POOL + DS + i * STRIDE + 0x21] for i in range(n)]
    b22 = [mem[POOL + DS + i * STRIDE + 0x22] for i in range(n)]
    b23 = [mem[POOL + DS + i * STRIDE + 0x23] for i in range(n)]
    set23 = [i for i in range(n) if b23[i] & 1]
    nz2122 = [i for i in range(n) if b21[i] or b22[i]]
    rows.append((fname, n, set23, nz2122, b23))
    print(f"{fname}: count={n} b23&1 set on {len(set23)} lanes {set23} "
          f"b23 vals={sorted(set(b23))} nonzero+0x21/22 on {len(nz2122)} {nz2122[:8]}")

print("\ntransitions (consecutive saves):")
for k in range(1, len(rows)):
    f0, n0, s0, _, b0 = rows[k - 1]
    f1, n1, s1, _, b1 = rows[k]
    if n0 != n1:
        print(f"{f0}->{f1}: count changed {n0}->{n1}, skip")
        continue
    cleared = [i for i in s0 if i not in s1]
    setn = [i for i in s1 if i not in s0]
    print(f"{f0}->{f1}: cleared {cleared} set {setn}")
