#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tQ11-SHIPARM W2-PRE — TEST THE VENDOR PLACEMENT LAW against the 13 banked
kind-2 ship records whose +0x9e triple tQ11-BODYLIFT W2 already proved projects
to the painted words.

THE LAW, read off the runtime code bytes this iteration (save 49.sav,
P0 decoded per tNOTATION-1; FUN_00021f58 tail 0x21f77..0x2202f):

    0x21f77 mov ah,[esi+0x58] / cmp ah,5 / jne 0x22035   ; ONLY state 5 -> 4
    0x21f85 mov eax,[esi+0x59]          ; the LANE record
    0x21f93 cmp edi,[eax]               ; edi == lane endpoint A star?
    0x21f97 lea edx,[eax+8]  -> triple [edx,+4,+8]     = lane+0x08 (A pos)
    0x21faf cmp edi,[eax+4]             ; endpoint B?
    0x21fb4 lea edx,[eax+0x14] -> triple               = lane+0x14 (B pos)
    0x21fdd fld [esp+4] / fadd [0x242aee] / fstp [esp+4]   ; Y += CONST
    0x21feb call 0x7824f (LCG) ; sar/idiv 0xc8 (200) -> rem -> fadd Z
    0x2200c call 0x7824f (LCG) ; sar/idiv 0xc8 (200) -> rem -> fadd X
    0x2202a call 0x49aa8        ; THE QUANTIZING STORE to [ship+0x9e..+0xa6]
    0x2202f mov byte [esi+0x58],4 ; state := 4 (in system)

So ARRIVAL PLACEMENT = endpoint-star position + (jitterX in [0,200), YCONST,
jitterZ in [0,200)), then each axis snapped to the 32 lattice (S68). Testable
offline with zero free parameters: for a state-4 ship, delta = (+0x9e triple)
- (its star's position triple) must be a multiple of 32 in x and z, and the
pre-quantise jitter range 0..200 bounds it to 0..208 post-quantise.

Prints, per banked ship: the delta to its star, whether x/z are 32-aligned,
and whether the delta is inside the jitter window. Also dumps the Y constant.
EXIT 0 always.
"""
import glob
import os
import os.path as op
import struct
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
sys.path.insert(0, op.join(ROOT, "scripts"))
import r1_slot as S  # noqa: E402

RUN = op.join(ROOT, "work/r1/tP9SHIPGONE-20261222-145312")
# the 13 kind-2 item parents, from docs/re/_wip_tQ11BODYLIFT.md W2 and
# _wip_tP9SHIPGONE1.md S5g (item#8..#20 parent = the 13 state-4 ships,
# slots 1,2,3,4,6,9,11,12,14,15,19,21,23 of that capture)
STATE4_SLOTS = [1, 2, 3, 4, 6, 9, 11, 12, 14, 15, 19, 21, 23]
DS = 0x242000
YCONST_ADDR = 0x242AEE


def main():
    pay = S.load_payload(ROOT)
    anch = S.anchors_cached(ROOT, pay)
    saves = sorted(glob.glob(op.join(RUN, "save", "*.sav")), key=os.path.getmtime)
    # THE WITNESS IS THE PAINT DUMP, not a slot guess: the 13 kind-2 items of
    # MEM_W3_PAINT#0_ITEMS_*.BIN each carry their ship-record pointer at
    # item+0x01 (guest LINEAR; blob offset = linear + 0x88 per pointer law
    # OQ-011). Find the save whose ship records match those pointers AND whose
    # state bytes are 4, then test the placement law on exactly those 13.
    ib = open(op.join(RUN, "MEM_W3_PAINT#0_ITEMS_000000_00FE18F0.BIN"),
              "rb").read()
    kind2 = []
    for i in range(len(ib) // 0x35):
        o = i * 0x35
        if ib[o] != 2:
            continue
        kind2.append((i, struct.unpack_from("<I", ib, o + 1)[0]))
    print(f"kind-2 paint items: {len(kind2)}")
    hit = None
    for p in saves:
        mem = zipfile.ZipFile(p).read("Memory")
        B = S.base_of(mem, anch)
        if B is None:
            continue
        turn = S.read_slot(p, mem, B)["turn"]
        base, n = S.ship_array_law(mem, B)
        n4 = sum(1 for k in range(n)
                 if mem[base + k * S.SHIP["stride"] + 0x58] == 4)
        # how many of the 13 item parents land on a state-4 ship record here?
        match = 0
        for _, lin in kind2:
            bo = lin + 0x88
            st = None
            for k in range(n):
                if base + k * S.SHIP["stride"] == bo:
                    st = mem[bo + 0x58]
                    break
            if st == 4:
                match += 1
        print(f"  {op.basename(p)} turn={turn} ships={n} state4={n4} "
              f"item-parents-on-state4={match}/{len(kind2)}")
        if match == len(kind2) and hit is None:
            hit = (p, mem, B, base, n, turn, [lin for _, lin in kind2])
    if hit is None:
        print("NO save reproduces the 13 item parents as state-4 records; "
              "aborting rather than testing the wrong records")
        return
    p, mem, B, base, n, turn, recs = hit
    print(f"\nWITNESS SAVE: {op.basename(p)} turn={turn} "
          f"({len(recs)} item-parent records, all state 4)")

    # the Y-offset constant [0x242aee] (obj1 data: blob = B + 0x82bb0 + (A-DS))
    off = B + 0x82BB0 + (YCONST_ADDR - DS)
    yconst = struct.unpack_from("<f", mem, off)[0]
    print(f"[0x242aee] Y-placement constant = {yconst!r} "
          f"({yconst / 160.0:.4f} cells)")

    # star record position: the placement law reads a LANE record's endpoint
    # triples at lane+0x08 / lane+0x14. A state-4 ship's [rec+0x59] is the STAR
    # record (S5g: parent = the star record), so dump the star's own triple at
    # +0x00/+0x04/+0x08 AND the lane-endpoint offsets, then test every
    # candidate so the test does not presuppose which one holds.
    print(f"\n{'slot':>4} {'owner':>5} {'ship +0x9e triple':>34}  "
          f"{'parent cand +0x00':>26} {'dx,dy,dz':>28} {'x/z%32':>8} {'in 0..208':>9}")
    rows = []
    for k, lin in enumerate(sorted(recs)):
        r = lin + 0x88   # guest LINEAR -> save blob offset (pointer law OQ-011)
        st = mem[r + 0x58]
        owner = struct.unpack_from("<I", mem, r + 0x54)[0] >> 16
        xyz = struct.unpack_from("<3f", mem, r + 0x9e)
        parent = struct.unpack_from("<I", mem, r + 0x59)[0]
        po = parent + 0x88 if parent < 0x800000 else parent
        cand = struct.unpack_from("<3f", mem, po)
        cand14 = struct.unpack_from("<3f", mem, po + 0x14)
        d = tuple(xyz[i] - cand[i] for i in range(3))
        al = (abs(d[0] / 32 - round(d[0] / 32)) < 1e-6,
              abs(d[2] / 32 - round(d[2] / 32)) < 1e-6)
        inw = (-0.5 <= d[0] <= 208.5) and (-0.5 <= d[2] <= 208.5)
        rows.append((k, owner, st, xyz, cand, cand14, d, al, inw))
        print(f"{k:>4} {owner:>5} {str([round(v,2) for v in xyz]):>34}  "
              f"{str([round(v,2) for v in cand]):>26} "
              f"{str([round(v,1) for v in d]):>28} "
              f"{str(al):>8} {str(inw):>9}")
    ok = sum(1 for r in rows if r[7][0] and r[7][1])
    inw = sum(1 for r in rows if r[8])
    print(f"\nx AND z of (ship - parent@+0x00) are 32-aligned: {ok}/{len(rows)}")
    print(f"delta inside the [0,208] jitter window:          {inw}/{len(rows)}")
    print("\nparent +0x14 triple (the law's OTHER endpoint) for reference:")
    for k, owner, st, xyz, cand, cand14, d, al, inw in rows[:5]:
        print(f"  slot {k}: +0x14 = {[round(v,2) for v in cand14]}")


if __name__ == "__main__":
    main()
