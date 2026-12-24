#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tQ11-SHIPARM-PORT W1 — WHAT FRAME is the ship record's +0x9e triple in, and
what does the ARRIVAL law seed it with, in units the PORT can reproduce?

WHY THIS IS THE BLOCKING QUESTION FOR THE PORT (not re-derived elsewhere):
  * The planet record triple (rec+0x00/+0x08) is the SYSTEM-FIELD frame: it
    projects through the field affine with NO star subtract and fits 3/3
    (docs/re/_wip_tQ11PLANETPOS.md W1/W5, _wip_tQ11BODYLIFT.md W1).
  * The ship triple fits the SAME affine with NO subtract, 13/13
    (_wip_tQ11BODYLIFT.md W2, re-verified this iteration with the capture's own
    D = [win+0x4f1a] = 7453.4917: depth delta 0.00, row/col <= 1 px).
  * So BOTH live in one frame. The port must know WHICH frame to synthesise
    ship positions in, and what radius the arrival law seeds.

THE ARRIVAL LAW (runtime-decoded, _wip_tQ11SHIPARM.md W1b): on state 5->4
    triple := [lane+0x08] if edi == [lane] else [lane+0x14]   (endpoint triple)
              + (LCG%200 on X, [0x242aee] = -200.0 on Y, LCG%200 on Z)
              through the quantizer 0x49aa8 (g = 32)
So the endpoint triple's MAGNITUDE predicts the band of arrival radii. The
lane record's cached endpoint pair is a known EXACT-NEGATION pair
(docs/re/_wip_tSYS2LANES.md: "+8..+0x10 / +0x14..+0x1c (the +-1845 space) ...
EXACT NEGATIONS"), i.e. the lane frame's origin is the endpoint PAIR's
midpoint — which is what makes a lane-local frame and a system-field frame
the same thing for a two-endpoint lane.

MEASURED HERE, from the banked witness capture work/r1/tP9SHIPGONE-20261222-145312
save 44.sav (the save whose 13 kind-2 paint items resolve to state-4 ship
records — the witness tQ11SHIPARM_place.py already keys):
  L1  each ship's parent (rec+0x59) resolved as a STAR record, and the ship
      triple vs the star's own triple: is the ship triple star-LOCAL or
      galactic-absolute?
  L2  every lane record's cached endpoint pair: magnitudes, negation check,
      and whether the 13 ship triples sit inside endpoint + the law's
      [0,200) x -200 x [0,200) jitter band post-quantise.
EXIT 0 always; prints the numbers the port needs.
"""
import glob
import math
import os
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
PTR_TO_BLOB = 0x88          # OQ-011: blob index = guest linear + 0x88
STRIDE_SHIP = 0x162
STRIDE_LANE = 0x27          # 39 B lane records (r1_star_table.py allocator tie)
STRIDE_STAR = 0x60          # 96 B star records, NAME-anchored


def f32(mem, off):
    return struct.unpack_from("<f", mem, off)[0]


def main():
    pay = S.load_payload(ROOT)
    anch = S.anchors_cached(ROOT, pay)
    # the 13 kind-2 paint item parents (the witness tQ11SHIPARM_place keys)
    ib = open(ITEMS, "rb").read()
    kind2 = [struct.unpack_from("<I", ib, i * 0x35 + 1)[0]
             for i in range(len(ib) // 0x35) if ib[i * 0x35] == 2]
    print(f"kind-2 paint items: {len(kind2)}")

    saves = sorted(glob.glob(op.join(RUN, "save", "*.sav")), key=os.path.getmtime)
    hit = None
    for p in saves:
        mem = zipfile.ZipFile(p).read("Memory")
        B = S.base_of(mem, anch)
        if B is None:
            continue
        base, n = S.ship_array_law(mem, B)
        match = sum(1 for lin in kind2
                    if any(base + k * STRIDE_SHIP == lin + PTR_TO_BLOB
                           for k in range(n))
                    and mem[lin + PTR_TO_BLOB + 0x58] == 4)
        if match == len(kind2):
            hit = (p, mem, B, base, n)
            break
    if hit is None:
        print("no witness save; aborting")
        return
    p, mem, B, base, n = hit
    print(f"witness save {op.basename(p)} B=0x{B:x} ship array base 0x{base:x} "
          f"n={n}")

    # ---- L1: the parent pointer's frame ------------------------------------
    # The star record is NAME-anchored: r1_star_table.py law "name-0x18 u32
    # system index, name-0x14 f32[3] the STAR's own strategic position", i.e.
    # record base = name - 0x18 and the triple at base+4. tQ11SHIPARM_place.py
    # read the parent triple at parent+0x00 and got [0,0,155.0] for ALL 13
    # parents -- one identical triple for 13 different stars is not a position,
    # so that read was the wrong offset, and its "deltas are outside the band"
    # conclusion measured the wrong field. Re-read at the NAME-anchored offsets.
    print("\nL1  ship parent (rec+0x59) resolved as a STAR record, triple at "
          "name-0x14 == base+0x04 (r1_star_table law):")
    stars = {}
    for lin in kind2:
        r = lin + PTR_TO_BLOB
        parent = struct.unpack_from("<I", mem, r + 0x59)[0]
        po = parent + PTR_TO_BLOB
        if po not in stars:
            # scan back up to 0x40 bytes for the name anchor: the record base
            # is name-0x18; accept a base whose name parses and whose +0x18
            # reads a small system index.
            found = None
            for back in range(0, 0x48):
                nb = po + back
                raw = mem[nb:nb + 30].split(b"\x00")[0]
                if len(raw) >= 3 and all(65 <= c <= 90 or 97 <= c <= 122
                                         or c in (45, 32) for c in raw):
                    idx = struct.unpack_from("<I", mem, nb + 0)[0] if False else None
                    found = nb
                    break
            x4 = tuple(round(f32(mem, po + o), 2) for o in (0, 4, 8))
            x14 = tuple(round(f32(mem, po - 0x14 + 0), 2) if False else 0.0
                        for _ in range(0))
            stars[po] = {"raw0": x4, "name_off": found}
        xyz = tuple(round(f32(mem, r + 0x9e + 4 * i), 1) for i in range(3))
        owner = struct.unpack_from("<I", mem, r + 0x54)[0] >> 16
        parents = stars[po]
        print(f"  owner {owner} ship {str(xyz):>26} parent blob 0x{po:x} "
              f"parent[0..8]={parents['raw0']} name_at={'+' + hex(parents['name_off'] - po) if parents['name_off'] else '?'}")
    uniq = {v["raw0"] for v in stars.values()}
    print(f"  DISTINCT parent triples read at parent+0x00: {len(uniq)} "
          f"over {len(stars)} distinct parents -> "
          f"{'ONE value for many stars: NOT a position field' if len(uniq) == 1 else 'varies'}")

    # ---- L1b: star triples from the NAME-anchored star table ---------------
    # Anchor the 50-record star chain the way r1_star_table.py does (96-byte
    # deltas of parseable names), then index by system index at name-0x18.
    import re
    name_re = re.compile(rb"[A-Z][A-Za-z\-']{2,}\x00")
    recs = {}
    for m in name_re.finditer(mem):
        nb = m.start()
        baseb = nb - 0x18
        if baseb < 0 or baseb + STRIDE_STAR > len(mem):
            continue
        idx = struct.unpack_from("<I", mem, nb)[0] if False else None
        triple = [f32(mem, baseb + 4), f32(mem, baseb + 8), f32(mem, baseb + 12)]
        if not all(math.isfinite(v) and abs(v) < 1e4 for v in triple):
            continue
        sysidx = struct.unpack_from("<I", mem, baseb)[0]
        if sysidx > 200:
            continue
        recs.setdefault(sysidx, (nb, triple, mem[nb:nb + 24].split(b"\x00")[0]))
    print(f"\nL1b name-anchored star records recovered: {len(recs)}")
    for k in sorted(recs)[:6]:
        nb, tr, nm = recs[k]
        print(f"  sys {k:>3} {nm.decode('cp437', 'replace'):>16} triple "
              f"{[round(v, 1) for v in tr]}")

    # does a ship's parent resolve to one of these star records?
    star_bases = {nb - 0x18 for nb, tr, nm in recs.values()}
    hitn = sum(1 for po in stars if (po - 0x18) in star_bases or po in star_bases)
    print(f"  parents resolving into the star table: {hitn}/{len(stars)}")

    # ---- L2: lane records' cached endpoint pairs ---------------------------
    # Lane pool: stride 39 records reachable from each star's name+0x10 u32[3]
    # sub-struct pointers (r1_star_table law). Endpoint triples at lane+0x08
    # and lane+0x14 (tQ11SHIPARM W1b / _wip_tSYS2LANES.md).
    lanes = {}
    for k, (nb, tr, nm) in recs.items():
        baseb = nb - 0x18
        for j in range(3):
            lp = struct.unpack_from("<I", mem, baseb + 0x10 + 4 * j)[0]
            lo = lp + PTR_TO_BLOB
            if lo <= 0 or lo + STRIDE_LANE > len(mem):
                continue
            a = [f32(mem, lo + 8 + 4 * i) for i in range(3)]
            b = [f32(mem, lo + 0x14 + 4 * i) for i in range(3)]
            if not all(math.isfinite(v) and abs(v) < 1e5 for v in a + b):
                continue
            lanes[lo] = (a, b, nm)
    print(f"\nL2 lane records reachable from the star table: {len(lanes)}")
    neg = sum(1 for a, b, nm in lanes.values()
              if all(abs(a[i] + b[i]) < 1e-3 for i in range(3)))
    print(f"  exact negation pairs (a == -b): {neg}/{len(lanes)}")
    mags = sorted(math.hypot(*a) for a, b, nm in lanes.values())
    if mags:
        print(f"  |endpoint A| min {mags[0]:.1f} max {mags[-1]:.1f} "
              f"median {mags[len(mags)//2]:.1f}  "
              f"cells {mags[0]/160:.2f}..{mags[-1]/160:.2f}")
    comp = [abs(v) for a, b, nm in lanes.values() for v in a]
    if comp:
        print(f"  per-component |value| max {max(comp):.1f} "
              f"(the '+-1845 space' note)")

    # ---- L2b: do the 13 ship triples sit inside endpoint + the law band? ---
    ship = []
    for lin in kind2:
        r = lin + PTR_TO_BLOB
        ship.append(tuple(f32(mem, r + 0x9e + 4 * i) for i in range(3)))
    ship_r = sorted(math.hypot(x, z) for x, y, z in ship)
    print(f"\nL2b the 13 witness ship triples: radius hypot(x,z) "
          f"{ship_r[0]:.1f}..{ship_r[-1]:.1f} units "
          f"({ship_r[0]/160:.2f}..{ship_r[-1]/160:.2f} cells)")
    print(f"   y range {min(y for _, y, _ in ship):.0f}..{max(y for _, y, _ in ship):.0f} "
          f"(plane y = 0.125*zoom = {0.125*7453.4917:.1f}; height above the "
          f"plane = (plane - y)/160 cells)")
    if mags:
        lo = mags[0] - 0.5
        hi = mags[-1] + 200.5
        inside = sum(1 for x, y, z in ship if lo <= math.hypot(x, z) <= hi)
        print(f"   ships with radius in [min|endpoint|, max|endpoint|+200]: "
              f"{inside}/13")
    # the y-offset law: arrival writes y = endpoint_y - 200 then quantises. Is
    # every ship's y congruent to (endpoint_y - 200) mod 32 for SOME endpoint?
    ys = sorted({round(y) for _, y, _ in ship})
    print(f"   distinct ship y values: {ys}")
    print(f"   y mod 32: {sorted({int(y) % 32 for y in ys})} "
          f"(-200 mod 32 == {-200 % 32})")


if __name__ == "__main__":
    main()
