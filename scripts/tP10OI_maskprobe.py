#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-OTHERITEMS F6 PROBE: the ctor's mode-seed mask semantics.

The BatControlWnd ctor arm 0x1582f..0x1584b (runtime bytes, save 52.sav):
    ebx = [DS 0x43504]                 ; the CURRENT-SYSTEM STAR record
    dl  = byte [ebx+0x15]
    al  = byte [ebx+0x14]
    cl  = [DS 0x7458e]                 ; the ACTOR race
    al |= dl                             ; THE MASK IS THE u16 [star+0x14]
    edx = 1 << cl
    test al, edx -> mode 1 (MyItems) else mode 4 (OtherItems)
So the ctor opens the pane in MyItems iff the ACTOR's bit is set in the
viewed star's [star+0x14] u16. t248 already established byte [star+0x14]&0x7f
== OR(1<<owner) over the star's colonised planets. This probe measures, per
star, whether the FULL u16 equals the colonised-owner mask (low 7 bits) and
whether the HIGH byte tracks the races with kind-4 SHIPS at that star.

Verdicts:
  A (ships-in-system): high byte == mask of races with a kind-4 ship there.
  B (owner mask only): u16 == colonised-owner mask for every star.
  C (unexplained): neither holds -> the ctor seed stays UNRESOLVED and the
     port must NOT invent a seed rule.

Run under any python3 (stdlib only; no capstone needed).
"""
import glob
import os
import struct
import sys
import zipfile

DS = 0x242000
SHIP_OFF = 0x3a095     # fn 0x22304 base imm 0x27c095 == DS 0x3a095
SHIP_STRIDE = 0x162
SHIP_CAP = 0x6B
STAR_NAME_STRIDE = 96  # r1_star_table law (name-anchored, per-run H)


def header(mem):
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        raise RuntimeError("BDA header shift not unique")
    return hs[0]


def probe(path, nstars=50, verbose=True):
    mem = zipfile.ZipFile(path).read("Memory")
    H = header(mem)
    n = min(struct.unpack_from("<I", mem, DS + 0x43489 + H)[0] >> 16, SHIP_CAP)
    base = DS + SHIP_OFF + H
    ships = {}
    for i in range(n):
        rec = base + SHIP_STRIDE * i
        o = struct.unpack_from("<I", mem, rec + 0x54)[0] >> 16
        if o == 0xFFFFFFFF or o > 20:
            continue
        if mem[rec + 0x58] == 4:
            p = struct.unpack_from("<I", mem, rec + 0x59)[0]
            ships.setdefault(p, set()).add(o)
    nmbase = None
    # Derive the star name grid from the CURRENT-SYSTEM star record:
    # r1_star_table law — name at record+0x1c, system index u32 at record+0x18,
    # stride 96. (Autodiscovering an ASCII grid matches text blobs — measured.)
    core = struct.unpack_from("<I", mem, DS + 0x43504 + H)[0]
    if core:
        idx = struct.unpack_from("<I", mem, core + 0x18 + H)[0]
        nm0 = core + 0x1c - STAR_NAME_STRIDE * idx
        if 0 < nm0 < len(mem) - STAR_NAME_STRIDE * nstars:
            nmbase = nm0
    if nmbase is None:
        return None
    lo_ok = 0
    hi_ok = 0
    tot = 0
    rows = []
    for k in range(nstars):
        nm_addr = nmbase + STAR_NAME_STRIDE * k
        rec = nm_addr - 0x1c
        if not mem[nm_addr + H:nm_addr + 4 + H].isalpha():
            continue
        mask = struct.unpack_from("<H", mem, rec + 0x14 + H)[0]
        nc = mem[rec + 0x5a + H]
        ownmask = 0
        for i in range(min(nc, 5)):
            p = struct.unpack_from("<I", mem, rec + 0x46 + 4 * i + H)[0]
            # r1_star_table: the stored pointer = planet NAME addr - 0x24, so
            # the t248 owner byte NAME+0x33 sits at ptr+0x57 (exactly what the
            # mode-4 LOOP B reads: [edx+0x57] with edx = [core+0x46+4i]).
            # Tail slots hold allocator GARBAGE pointers (documented), so
            # bounds-check and validate the owner byte.
            if p == 0 or p + 0x57 + H >= len(mem) or p + 0x57 + H < 0:
                continue
            o = mem[p + 0x57 + H]
            if o != 0xFF:
                ownmask |= 1 << o
        presmask = 0
        for o in ships.get(rec, set()):
            presmask |= 1 << o
        tot += 1
        a = (mask & 0x7F) == ownmask
        b = ((mask >> 8) & 0xFF) == (presmask & 0xFF)
        lo_ok += a
        hi_ok += b
        nm = mem[nm_addr + H:nm_addr + 14 + H].split(b"\x00")[0].decode(
            "latin1", "replace")
        rows.append((k, nm[:12], mask, ownmask, a, presmask, b))
    if verbose:
        print(f"== {os.path.basename(path)} nrec={n} stars={tot}")
        for k, nm, mask, own, a, pres, b in rows:
            if (mask >> 8) or pres:
                print(f"  {k:2d} {nm:12s} mask={mask:#06x} own={own:#04x} "
                      f"low7ok={a} shipowners={pres:#04x} hiook={b}")
        print(f"  LOW7==owner-mask {lo_ok}/{tot}   HIGH==ship-present-mask "
              f"{hi_ok}/{tot}")
    return lo_ok, hi_ok, tot


if __name__ == "__main__":
    pats = sys.argv[1:] or ["work/r1/playcap/save/*.sav"]
    files = []
    for p in pats:
        files += sorted(glob.glob(p), key=os.path.getmtime)[-4:]
    tot_lo = tot_hi = tot_n = 0
    for f in files:
        r = probe(f)
        if r:
            tot_lo += r[0]
            tot_hi += r[1]
            tot_n += r[2]
    print(f"TOTAL low7 {tot_lo}/{tot_n}  high {tot_hi}/{tot_n}")
