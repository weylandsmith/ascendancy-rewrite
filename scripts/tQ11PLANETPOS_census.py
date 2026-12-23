#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tQ11-PLANETPOS-PORT W0: census the vendor planet-record field triple across
banked saves, so the port's synthesised triple is drawn from a MEASURED
population instead of an invented one.

Laws this leans on (all previously closed, cited):
  * pointer law OQ-011: file offset = guest-linear rec - P0; P0 from the
    window-class vtable anchor (DS 0x5af0 entry0 == P0 + 0x2b3cc).
  * planet record triple: rec+0x08 f32[3], rec+0x14 f32[3] = EXACT negation
    (docs/re/_wip_tQ11NEBULA3.md F2-CLOSED; item flags33 bit0 picks the arm).
  * the stride-123 planet name table (r1_planet_layout.py, 2026-10-05k).
Exit 0 always.
"""
import glob
import math
import os
import struct
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
DS = 0x242000


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        return None, None
    return mem, hs[0]


def find_planet_table(mem, H):
    """Locate the stride-123 name table (r1_planet_layout.py law)."""
    import re
    name_re = re.compile(rb"[A-Z][A-Za-z]{2,}(?: [IVX]+)?\x00")
    hits = set(m.start() for m in name_re.finditer(mem))
    best = (0, None)
    for h in sorted(hits):
        n, p = 0, h
        while p in hits:
            n += 1
            p += 123
        if n > best[0]:
            best = (n, h)
    return best  # (count, first-name offset)


def main():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime)
    radii, ys, pairs, total = [], [], [], 0
    per_save = []
    for p in fs[-12:]:
        mem, H = save_mem(p)
        if mem is None:
            continue
        p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
        n, name0 = find_planet_table(mem, H)
        if not name0 or n < 10:
            per_save.append((os.path.basename(p), "no table"))
            continue
        # record base = name offset - name offset within record. r1_planet_layout
        # measured first name at member 0x26d07b+H i.e. the name field sits at
        # record+0x??; discover it by scanning backwards for a plausible record
        # start: the triple law says rec+0x08 is a float triple whose negation
        # sits at rec+0x14. Try name offsets 0x20..0x40.
        base = None
        for name_off in range(0x20, 0x41):
            rb = name0 - name_off
            ok = 0
            for k in range(min(n, 8)):
                ro = rb + 123 * k
                t8 = struct.unpack_from("<3f", mem, ro + 0x08)
                t14 = struct.unpack_from("<3f", mem, ro + 0x14)
                if all(abs(v) < 1e4 and math.isfinite(v) for v in t8 + t14) and \
                   all(abs(t8[i] + t14[i]) < 1e-3 for i in range(3) for _ in [0]):
                    ok += 1
            if ok >= max(3, min(n, 8) - 1):
                base = rb
                break
        if base is None:
            per_save.append((os.path.basename(p), f"table {name0:#x}/{n} no triple fit"))
            continue
        cnt = 0
        for k in range(n):
            ro = base + 123 * k
            t8 = struct.unpack_from("<3f", mem, ro + 0x08)
            t14 = struct.unpack_from("<3f", mem, ro + 0x14)
            if not all(math.isfinite(v) and abs(v) < 1e4 for v in t8 + t14):
                continue
            if not all(abs(t8[i] + t14[i]) < 1e-3 for i in range(3)):
                continue
            r = math.sqrt(sum(v * v for v in t8))
            if r == 0:
                continue
            radii.append(r)
            ys.append(t8[1])
            pairs.append(abs(t8[1]) / r)
            cnt += 1
        total += cnt
        per_save.append((os.path.basename(p), f"base {base:#x} name@+{name0-base:#x} n={cnt}/{n}"))
    for s, note in per_save:
        print(f"  {s}: {note}")
    if radii:
        radii.sort()
        ys_sorted = sorted(ys)
        q = lambda a, f: a[int(f * (len(a) - 1))]
        print(f"\nplanet records with mirrored triple: {total}")
        print(f"radius world units: min {radii[0]:.1f} p10 {q(radii,.1):.1f} "
              f"median {q(radii,.5):.1f} p90 {q(radii,.9):.1f} max {radii[-1]:.1f}")
        print(f"radius CELLS (/160): min {radii[0]/160:.2f} median {q(radii,.5)/160:.2f} max {radii[-1]/160:.2f}")
        print(f"y (height) units: min {ys_sorted[0]:.1f} median {q(ys_sorted,.5):.1f} max {ys_sorted[-1]:.1f}")
        ratios = sorted(pairs)
        print(f"|y|/r: p10 {q(ratios,.1):.3f} median {q(ratios,.5):.3f} p90 {q(ratios,.9):.3f}")
    else:
        print("NO triple-fit planet tables found — honest negative")


if __name__ == "__main__":
    main()
