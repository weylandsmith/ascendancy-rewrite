#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSHIPYARD-1 W2: shape-family census for the ship-design screen.

Two halves, both MEASURED (no codec guesses):

(1) RAM shape-cache registry (law: docs/re/shp.md S11 item 2, verified from raw
    asm FUN_0001fc34; reader pattern from scripts/tSYS2BG2_registry.py):
    singleton ctx ds:0x9f10c; 200 slots; name at ctx+0x7d0+idx*0x32 cp437 NUL;
    REGISTERED == name non-empty (the +0x7cd flag byte IS the previous slot's
    NUL padding -- tSYS2BG2 pitfall). Pointer law OQ-011: member offset =
    0x242000 + ds_addr + H, H from the 639/479/640/480 + 'DATA' signature.
    Prints which ship-design libs are resident and under which slot id.

(2) Container census (law shp.md S1, verified 208/208 files; dims law tA1:
    dims = (R-L+1, B-T+1) of the signed bbox quad at stream offset 0x10):
    for 8shipdes.shp / gizmos.shp / shipicon.shp / dkshipNN.shp -- record
    count, per-record span, and bbox-derived WxH. The DIMS are what decide
    which record can be the tab tile (30x30 / 69x30) vs a hull render vs a
    gizmo row icon.

Usage: tSHIPYARD1_shapes.py [save.sav ...]
"""
import os
import struct
import sys
import zipfile

D_BASE = 0x242000
SIG_DIMS = (639, 479, 640, 480)
CACHE_DS = 0x9f10c
NAME_OFF, NAME_STRIDE = 0x7d0, 0x32
N_SLOTS = 0xc8

DATA = "/home/hrethric/projects/ascendancy/extracted/ascend01/data"
TARGETS = ("8shipdes.shp", "gizmos.shp", "shipicon.shp")
DKSHIP = tuple(f"dkship{n:02d}.shp" for n in range(21))


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, D_BASE + 0x48518 + h) == SIG_DIMS
                and mem[D_BASE + 0x48528 + h:D_BASE + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def registry(saves):
    """name -> set(slot ids); plus payload ptr/size for the targets."""
    name_slots = {}
    payload = {}
    for path in saves:
        try:
            mem = zipfile.ZipFile(path).read("Memory")
        except Exception as e:
            print(f"  SKIP {os.path.basename(path)}: {e}")
            continue
        H = find_H(mem)
        if H is None:
            print(f"  SKIP {os.path.basename(path)}: no H signature")
            continue
        base = D_BASE + H
        for idx in range(N_SLOTS):
            p = base + CACHE_DS + NAME_OFF + idx * NAME_STRIDE
            nm = mem[p:p + NAME_STRIDE].split(b"\0")[0].decode("cp437", "replace").strip()
            if not nm:
                continue
            low = nm.replace("\\", "/").rsplit("/", 1)[-1].lower()
            name_slots.setdefault(low, set()).add(idx)
            if low in TARGETS or low.startswith("dkship") or low.startswith("smship"):
                ptr = struct.unpack_from("<I", mem, base + CACHE_DS + 4 * idx)[0]
                size = struct.unpack_from("<I", mem, base + CACHE_DS + 0x320 + 4 * idx)[0]
                payload.setdefault(low, set()).add((idx, ptr, size))
    return name_slots, payload


def container(path):
    """shp.md S1 container + tA1 dims law. Returns list of (rec, span, w, h, raw)."""
    blob = open(path, "rb").read()
    if blob[:4] != b"1.10":
        return None
    n = struct.unpack_from("<I", blob, 4)[0]
    tsz = struct.unpack_from("<I", blob, 8)[0]
    table_end = 0x10 + 8 * (n + 1)
    if tsz != 8 * (n + 1):
        return ("TSZ-MISMATCH", n, tsz)
    slots = [struct.unpack_from("<Q", blob, 0x10 + 8 * i)[0] for i in range(n + 1)]
    out = []
    for rec in range(n):
        start = table_end if rec == 0 else slots[rec - 1]
        end = len(blob) if rec == n - 1 else slots[rec]
        span = end - start
        # tA1 dims law: signed bbox quad at stream offset 0x10. Record 0's
        # header starts at stream 0; k>=1 records carry a 0x10-byte prefix
        # (shp.md S16) so their quad sits at +0. Both are tried and reported.
        def quad(off):
            if start + off + 8 > len(blob):
                return None
            L, T, R, B = struct.unpack_from("<4h", blob, start + off)
            return L, T, R, B, R - L + 1, B - T + 1
        out.append((rec, span, quad(0x10), quad(0x00)))
    return n, tsz, out


def main():
    saves = sys.argv[1:]
    if saves:
        name_slots, payload = registry(saves)
        print(f"== RAM registry ({len(saves)} saves): ship-design family residency ==")
        for nm in sorted(name_slots):
            if (nm in TARGETS or nm.startswith("dkship")
                    or nm.startswith("smship")):
                print(f"  {nm:<18s} slots={sorted(name_slots[nm])}")
        print("\n== payload ptr/size (cache ctx ds:0x9f10c+4*idx / +0x320+4*idx) ==")
        for nm in sorted(payload):
            print(f"  {nm:<18s} {sorted(payload[nm])}")
        print()

    print("== container census (extracted/ascend01/data) ==")
    for nm in TARGETS:
        p = os.path.join(DATA, nm)
        r = container(p)
        if r is None:
            print(f"  {nm}: NOT a 1.10 container / missing")
            continue
        n, tsz, recs = r
        print(f"  {nm}: count={n} tsz={tsz}")
        for rec, span, q10, q0 in recs:
            d10 = (f"quad@0x10 L{q10[0]} T{q10[1]} R{q10[2]} B{q10[3]} "
                   f"-> {q10[4]}x{q10[5]}") if q10 else "-"
            d0 = f"quad@0x00 -> {q0[4]}x{q0[5]}" if q0 else "-"
            print(f"    rec{rec:<3} span={span:<7} {d10:<34} {d0}")
    print("\n== dkship/smship record counts (hull-render candidates) ==")
    for nm in list(DKSHIP)[:3] + [f"smship{n:02d}.shp" for n in (0, 19)]:
        p = os.path.join(DATA, nm)
        if not os.path.exists(p):
            print(f"  {nm}: missing")
            continue
        r = container(p)
        if isinstance(r, tuple) and len(r) == 2:
            print(f"  {nm}: {r}")
            continue
        if r is None:
            print(f"  {nm}: not 1.10")
            continue
        n, tsz, recs = r
        dims = [(q10[4], q10[5]) if q10 else None for _, _, q10, _ in recs]
        print(f"  {nm}: count={n} dims(first 12)={dims[:12]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
