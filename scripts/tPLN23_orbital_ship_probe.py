#!/usr/bin/env python3
# tPLN23 probe: D43 item 3 — the orbital SHIP slot art law (0x3c8b0 ship
# branch, work/r331_disasm.txt 0x3c8b0..0x3c970). For every banked save:
#  (a) planet cells >= surfaceCells holding item byte 23 (Ship) — the
#      orbital slot the user sees as MISSILE BASE art;
#  (b) ship records kind BYTE[+0x58]==3 (orbiting; parent ptr +0x59 == the
#      PLANET record, tSHIP-ORBIT law docs/re/_wip_tSHIPORBIT.md W1.1);
#  (c) [ship+0x54]>>16 (the 0x3c936 specnum index into ds:0x6fd60) and
#      BYTE[ship+0xaa] (the 0x3c968 record selector, asserted <4 at 0x3c94e).
# Expect: specnum in the P-permutation domain 0..20, hull class in 0..3,
# one orbiting ship per item-23 orbital cell.
import os, sys, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_income_law as IL
from r1_slot import SHIP
import struct

def main():
    root = os.path.expanduser("~/projects/ascendancy")
    dirs = sorted(glob.glob(os.path.join(root, "work/r1/bank-*")))
    tot_cells = tot_ships = matched = saves = 0
    hull_hist, spec_hist = {}, {}
    mismatches = []
    for d in dirs:
        savs = sorted(glob.glob(os.path.join(d, "*.sav")) +
                      glob.glob(os.path.join(d, "save", "*.sav")) +
                      glob.glob(os.path.join(d, "ck", "*.sav")))
        if not savs:
            continue
        path = savs[-1]
        try:
            import zipfile
            m = zipfile.ZipFile(path).read("Memory")
        except Exception:
            continue
        from r1_sav_scan import build_anchors, find_base
        pay = open(IL.PAY, "rb").read()
        anch = build_anchors(pay)
        v, _ = find_base(m, anch)
        if not v:
            continue
        B = v.most_common(1)[0][0]
        OFF = 0x82BB0
        recs = IL.find_records(m)
        sbase = B + OFF + SHIP["x"]
        try:
            nship = struct.unpack_from("<I", m, B + OFF + SHIP["count"])[0] >> 16
        except Exception:
            continue
        nship = min(nship, 0x6b)
        ships = []
        for k in range(nship):
            r = sbase + k * SHIP["stride"]
            if r + SHIP["stride"] > len(m):
                break
            kind = m[r + 0x58]
            if kind != 3:
                continue
            parent = struct.unpack_from("<I", m, r + 0x59)[0]
            spec = struct.unpack_from("<I", m, r + 0x54)[0] >> 16
            hull = m[r + 0xaa]
            ships.append((parent, spec, hull))
        tot_ships += len(ships)
        for p, s, h in ships:
            spec_hist[s] = spec_hist.get(s, 0) + 1
            hull_hist[h] = hull_hist.get(h, 0) + 1
        parents_item23 = set()
        for (base, cells, cap, arr) in recs:
            for c in range(cells, cap):
                off = arr + 4 * c
                if off + 4 > len(m):
                    break
                if m[off + 1] == 23:
                    tot_cells += 1
                    parents_item23.add(base)
        for p, s, h in ships:
            # POINTER-VALUE LAW (t298): values STORED in RAM are guest-
            # physical; the member index is value + 0x88 (find_records'
            # base is a member index).
            if p + 0x88 in parents_item23 or p in parents_item23:
                matched += 1
            elif len(mismatches) < 5:
                mismatches.append((os.path.basename(path), p, s, h))
        saves += 1
        if ships or parents_item23:
            print(f"{os.path.basename(d)}/{os.path.basename(path)}: "
                  f"kind3={len(ships)} item23orbcells={len(parents_item23)} "
                  f"hulls={[h for _,_,h in ships]} specs={[s for _,s,_ in ships]}")
    print("SAVES scanned:", saves)
    print("TOTAL item-23 orbital cells:", tot_cells)
    print("TOTAL kind-3 (orbiting) ship records:", tot_ships)
    print("matched ship.parent == planet-with-item23-cell:", matched)
    print("hull-class (+0xaa) histogram:", hull_hist)
    print("specnum (+0x54>>16) histogram:", spec_hist)
    print("sample unmatched kind-3 ships:", mismatches)
    ok = all(h in (0, 1, 2, 3) for h in hull_hist)
    print("HULL CLASS IN 0..3 (0x3c94e assert domain):", "PASS" if ok else "FAIL")

main()
