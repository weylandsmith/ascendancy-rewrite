#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tQ11-SHIPARM-PORT W2 — THE FRAME AND THE SEED of the ship record's +0x9e
triple, measured against the LANE RECORDS of the viewed system.

WHAT IS ALREADY MEASURED (do not re-derive):
  * the kind-2 ship item projects from FLOAT[rec+0x9e/+0xa2/+0xa6] through the
    pinned field affine with NO star subtract, 13/13 depth-EXACT
    (docs/re/_wip_tQ11BODYLIFT.md W2; re-verified this iteration against the
    capture's own D = [win+0x4f1a] = 7453.4917: dx<=1px, dy<=1px, ddepth 0.00).
  * the PLANET record triple projects the same way with no subtract, and the
    viewed STAR projects at exactly the pinhole centre with depth exactly
    win+0x4f1a (docs/re/_wip_tQ11PLANETPOS.md W1/W5) => the affine's frame is
    STAR-LOCAL: the viewed star is the origin.
  * the ARRIVAL law (FUN_00021f58 tail, decoded from runtime bytes this
    iteration at scripts/tQ11SHIPARMPORT_jittersign.py, save 60.sav):
        0x21fdd fld [esp+4]; fadd [0x242aee] (= -200.0); fstp [esp+4]   ; Y
        0x21feb call 0x7824f (LCG) ; mov edx,eax ; sar edx,0x1f ; idiv 200
        0x21ffc mov [esp+0xc],edx ; fild ; fadd [esp+8]  ; fstp [esp+8] ; Z
        0x2200c call 0x7824f (LCG) ; sar/idiv 200 -> remainder -> X
        0x2202a call 0x49aa8        (quantizing store, g = 32)
    FUN_0007824f returns eax = (state>>16) & 0x7fff — NON-NEGATIVE — so
    `sar edx,0x1f` is 0 and the idiv remainder is NON-NEGATIVE: the jitter is
    [0,199] on X and Z, NOT +-(200,200). Snapped to 32 that is {0,32,...,192};
    Y = -200 snaps to -192.
  * the lane record's cached endpoint pair (lane+0x08, lane+0x14) is an EXACT
    NEGATION pair in a +-1845 space, NOT the strategic +-440 space
    (docs/re/_wip_tSYS2LANES.md), and lane+0x00/+0x04 hold the endpoint STAR
    RECORD POINTERS (58/58 resolve, record base = name-0x1c).

THE QUESTION THIS SCRIPT ANSWERS: the arrival law seeds the ship triple from
the ENDPOINT TRIPLE, so if the ship triples are endpoint+jitter they live in
the lane pair's frame and the port can seed them exactly. Test: for the viewed
system's lanes, is any ship triple within the measured jitter band
(x,z in [0,192], y == -192) of an endpoint triple?
"""
import glob
import math
import os.path as op
import struct
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
sys.path.insert(0, op.join(ROOT, "scripts"))
import r1_slot as S  # noqa: E402

RUN = op.join(ROOT, "work/r1/tP9SHIPGONE-20261222-145312")
ITEMS = op.join(RUN, "MEM_W3_PAINT#0_ITEMS_000000_00FE18F0.BIN")
DS = 0x242000
LANE_POOL = 0x242000 + 0x16147      # ds:0x16147 (tSYS2LANES.md)
LANE_COUNT = 0x242000 + 0x177D3     # ds:0x177d3, WORD count
PTR = 0x88                          # guest linear -> blob offset


def f32(mem, off):
    return struct.unpack_from("<f", mem, off)[0]


def main():
    pay = S.load_payload(ROOT)
    anch = S.anchors_cached(ROOT, pay)
    mem = zipfile.ZipFile(op.join(RUN, "save", "44.sav")).read("Memory")
    B = S.base_of(mem, anch)
    ib = open(ITEMS, "rb").read()
    kind2 = [struct.unpack_from("<I", ib, i * 0x35 + 1)[0]
             for i in range(len(ib) // 0x35) if ib[i * 35] == 2]
    n = struct.unpack_from("<H", mem, LANE_COUNT + B)[0]
    print(f"B=0x{B:x}  lane pool blob 0x{LANE_POOL + B:x}  count WORD = {n}")
    lanes = []
    for i in range(min(n, 200)):
        lo = LANE_POOL + B + 39 * i
        a_ptr = struct.unpack_from("<I", mem, lo)[0]
        b_ptr = struct.unpack_from("<I", mem, lo + 4)[0]
        a = [f32(mem, lo + 8 + 4 * k) for k in range(3)]
        b = [f32(mem, lo + 0x14 + 4 * k) for k in range(3)]
        neg = all(abs(a[k] + b[k]) < 1e-3 for k in range(3))
        lanes.append((i, a_ptr, b_ptr, a, b, neg))
    nneg = sum(1 for *_, neg in lanes if neg)
    print(f"lane records read: {len(lanes)}, exact negation pairs: {nneg}")
    mag = sorted(math.hypot(math.hypot(a[0], a[2]), 0.0) for _, _, _, a, _, _ in lanes)
    print(f"|endpoint A| (x,z) min {mag[0]:.1f} median {mag[len(mag)//2]:.1f} "
          f"max {mag[-1]:.1f}  -> cells {mag[0]/160:.2f}..{mag[-1]/160:.2f}")

    # the viewed system's star record: the 13 kind-2 item parents all share one
    # parent (rec+0x59); its NAME sits at parent+0x1c (tSYS2LANES record base =
    # name-0x1c) and its triple at parent+0x08 (r1_star_table: name-0x14).
    parent = struct.unpack_from("<I", mem, kind2[0] + PTR + 0x59)[0] + PTR
    name = mem[parent + 0x1c:parent + 0x1c + 30].split(b"\x00")[0]
    star = [f32(mem, parent + 8 + 4 * k) for k in range(3)]
    print(f"\nviewed star: parent blob 0x{parent:x} name "
          f"{name.decode('cp437', 'replace')!r} triple {[round(v, 1) for v in star]}")
    mine = [l for l in lanes if l[1] - PTR == parent or l[2] - PTR == parent]
    print(f"lanes incident to that star record: {len(mine)}")
    for i, ap, bp, a, b, neg in mine:
        print(f"  lane {i:>3} A_ptr 0x{ap:x} B_ptr 0x{bp:x} neg={neg} "
              f"A={[round(v, 1) for v in a]} B={[round(v, 1) for v in b]}")

    ships = []
    for lin in kind2:
        r = lin + PTR
        ships.append(tuple(f32(mem, r + 0x9e + 4 * k) for k in range(3)))
    print(f"\nthe 13 witness ship triples and their distance to the nearest "
          f"incident-lane endpoint:")
    endpoints = [a for _, _, _, a, _, _ in mine] + [b for _, _, _, _, b, _ in mine]
    hits = 0
    for s in ships:
        best = None
        for e in endpoints:
            d = [s[k] - e[k] for k in range(3)]
            score = abs(d[0]) + abs(d[1]) + abs(d[2])
            if best is None or score < best[0]:
                best = (score, d)
        ok = 0 <= best[1][0] <= 192 and 0 <= best[1][2] <= 192 and abs(best[1][1] + 192) < 1
        hits += ok
        print(f"  {str([round(v, 1) for v in s]):>26} nearest endpoint delta "
              f"{[round(v, 1) for v in best[1]]}  in-band={ok}")
    print(f"ships inside the arrival band (x,z in [0,192], y == -192) of an "
          f"incident lane endpoint: {hits}/13")
    # also: distance to the STAR's own triple, and the radius distribution
    print("\nship radius about the FIELD ORIGIN (hypot(x,z)/160 cells):")
    rr = sorted(round(math.hypot(x, z) / 160.0, 2) for x, y, z in ships)
    print(f"  {rr}")
    print("ship y (world units) and height above the plane "
          "((0.125*7453.4917 - y)/160 cells):")
    for x, y, z in sorted(ships, key=lambda t: t[1]):
        print(f"  y {y:>8.1f}  height {(0.125 * 7453.4917 - y) / 160:>6.2f} cells")


if __name__ == "__main__":
    main()
