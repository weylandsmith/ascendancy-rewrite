#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSHIPYARD-5 (5): the HULL-tab readout's race index + suffix strings.

Two corrections to the first pass (tSHIPYARD5_hullname.py item (c)):

  * The readout's index arithmetic (repaint 0x4ebfe..0x4ec1f) is
        eax = r;  shl 5, sub edx -> 31r;  shl 3, sub edx -> 247r
        dl  = byte[0x12e17 + 2*(247r)]        ; race -> NAME-TABLE index
        eax = 20*dl ; add eax, 0x74590        ; stride-20 name table
    (my first pass guarded 247*r < 4096 and therefore skipped every row.)

  * The string pool is NOT offset-addressable: 0x21a20 indexes a POINTER
    TABLE at DAT 0x10ba8 (`mov eax,[ecx*4+0x10ba8]`, count [0x12e0c]=191),
    and the entries point at arbitrary offsets in the pool blob (tail-shared:
    pool[0x85]='rogress)' is a tail of "(No Progress)").  So pool[i] must be
    read as *the u32 at the table slot*, dereferenced as a guest-linear
    address (mem offset == the pointer value itself, verified by the hull
    names: pool[0x88] points inside the string block that also holds
    'Small'/'Medium'/'Large'/'Enormous' at 0x253135..0x253148).

Measures, per save: [0x7458e] (the value the readout multiplies by 247),
byte[0x12e17+494*r] for r in 0..19, the name it selects in DAT 0x74590, and
pool[0x1c]/[0x1d]/[0x87] (the sprintf format + its two arguments for the
suffix the readout appends).
"""
import struct, os, sys, zipfile, re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = os.path.join(ROOT, "work/r1")
OBJ1 = 0x82bb0
ANCHOR_INTRA = 0x73e40 + 8
POOL_TABLE = 0x10ba8
POOL_COUNT = 0x12e0c
RACE_TABLE = 0x74590
IDX_TBL = 0x12e17
RACE_CUR = 0x7458e
WANT = [0x1c, 0x1d, 0x87, 0x280c, 0x281e]


def cstr(b, n=60):
    return b[:n].split(b"\x00")[0].decode("cp437", "replace")


def main():
    n_ok = 0
    seen = {}
    for dp, dn, fn in os.walk(BASE):
        if os.path.basename(dp) not in ("save", "ck"):
            continue
        for name in sorted(fn):
            if not name.endswith(".sav"):
                continue
            fp = os.path.join(dp, name)
            try:
                m = zipfile.ZipFile(fp).read("Memory")
            except Exception:
                continue
            hits = {mo.start() - (OBJ1 + ANCHOR_INTRA)
                    for mo in re.finditer(rb"\x1e\x00Factory", m)}
            if len(hits) != 1:
                continue
            B = hits.pop()
            g = lambda X: B + OBJ1 + X
            try:
                raw_race = struct.unpack_from("<I", m, g(RACE_CUR))[0]
                r = raw_race & 0xFF
                n_pool = struct.unpack_from("<I", m, g(POOL_COUNT))[0]
                tb = g(POOL_TABLE)
                idx = m[g(IDX_TBL) + 494 * r] if 494 * r + 1 < 8192 else -1
                names = [cstr(m[g(RACE_TABLE) + 20 * k: g(RACE_TABLE) + 20 * k + 20])
                         for k in range(20)]
                print(f"save {os.path.relpath(fp, BASE)}")
                print(f"  [0x7458e] dword={hex(raw_race)} byte0={r}  "
                      f"pool count={n_pool}")
                print(f"  byte[0x12e17 + 494*{r}] = {idx} -> name table -> "
                      f"{names[idx] if 0 <= idx < 20 else '<out of range>'}")
                print(f"  idx bytes r=0..19: "
                      f"{[m[g(IDX_TBL) + 494 * k] for k in range(20)]}")
                for i in WANT:
                    ptr = struct.unpack_from("<I", m, tb + 4 * i)[0]
                    s = cstr(m[ptr:ptr + 60]) if ptr < len(m) else "<OOM>"
                    seen.setdefault(i, set()).add(s)
                    print(f"  pool[{hex(i)}] = {hex(ptr)} -> {s!r}")
            except Exception as e:
                print(f"save {fp}: skipped ({e})")
                continue
            n_ok += 1
            break
        if n_ok:
            break
    if not n_ok:
        return 2
    print("\nDistinct pool strings sampled:")
    for i in WANT:
        print(f"  pool[{hex(i)}]: {sorted(seen.get(i, []))}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
