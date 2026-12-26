#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SHIPORDER-G probe 2: the kind-3 (orbiting) triple SIGNATURE, and a
3->4 transition witness matched by SHIP NAME (slot indices are reused across
turns; the name at rec+0x34 is stable per ship).

Measures:
  S1  per-state y-value histogram (is y==0 EXACTLY a kind-3 signature?)
  S2  kind-3 x/z 32-alignment census + radius from the parent's star
  S3  3->4 transitions (name+owner matched across turn-differing saves in a
      bank): does the triple change on the transition, and if so how
      (unchanged / y->-200 / star-mouth seed / other)?
  S4  kind-4 y histogram split by "ever seen as kind 3" (if leave-orbit leaves
      the triple, a left-orbit ship should carry y=0 until its first move).
"""
import collections
import glob
import os
import struct
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import r1_slot as S  # noqa: E402
from r1_star_table import find_star_names  # noqa: E402

PAY = S.load_payload(ROOT)
ANCH = S.anchors_cached(ROOT, PAY)


def load(p):
    try:
        mem = zipfile.ZipFile(p).read("Memory")
    except Exception:
        return None
    B = S.base_of(mem, ANCH)
    return None if B is None else (mem, B)


def ship_name(mem, r):
    # ship name at rec+0x1a (the live-timeline ship_raw dump shows the name
    # u16s starting at word 13 = byte 26 = 0x1a: e.g. slot 7 "Fleet 1")
    raw = mem[r + 0x1A: r + 0x1A + 16]
    z = raw.find(b"\x00")
    if not (2 <= z <= 15):
        return None
    s = raw[:z].decode("ascii", "replace")
    return s if s[:1].isalpha() else None


def ships_named(mem, B):
    base, n = S.ship_array_law(mem, B)
    out = {}
    for k in range(n):
        r = base + k * 0x162
        if r + 0x162 > len(mem):
            break
        owner = struct.unpack_from("<I", mem, r + 0x54)[0] >> 16
        if owner == 0xFFFF:
            continue
        nm = ship_name(mem, r)
        if nm is None:
            continue
        out[nm] = dict(
            owner=owner, state=mem[r + 0x58],
            parent=struct.unpack_from("<I", mem, r + 0x59)[0],
            xyz=struct.unpack_from("<3f", mem, r + 0x9e), slot=k)
    return out


def star_xyz_at(mem, parent_val):
    """parent (planet rec) -> its star's xyz via parent+0xa >>16, star stride
    96, xyz at star name-0x14 (S_IDX law)."""
    idx = parent_val + 0x88
    if idx + 0x0e > len(mem):
        return None
    si = struct.unpack_from("<I", mem, idx + 0x0a)[0] >> 16
    names = star_cache.setdefault(os.getpid(), find_star_names(mem, H))
    for pos, nm in names:
        if pos - 0x24 == si or pos == si:
            pass
    # star record base = name-0x24; xyz at name-0x14
    try:
        x, y, z = struct.unpack_from("<3f", mem, si + 0x24 - 0x14)
        return si, (x, y, z)
    except Exception:
        return None


star_cache = {}
H = 0  # set per file below


def main():
    global H
    banks = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save*"))
    yhist = {1: collections.Counter(), 2: collections.Counter(),
             3: collections.Counter(), 4: collections.Counter(),
             5: collections.Counter()}
    align3 = collections.Counter()
    rad3 = []
    trans = []
    ever3 = {}
    kind4_after3 = []
    for bank in banks:
        files = sorted(glob.glob(os.path.join(bank, "*.sav")),
                       key=os.path.getmtime)
        prev = None
        prev_f = prev_t = None
        for f in files:
            mb = load(f)
            if mb is None:
                continue
            mem, B = mb
            H = 0  # find_star_names adds H itself; pass 0 (member-idx space)
            star_cache[os.getpid()] = find_star_names(mem, 0)
            sh = ships_named(mem, B)
            t = struct.unpack_from("<I", mem, B + S.OFF + 0x12E10)[0]
            for nm, s in sh.items():
                if s["state"] in yhist:
                    yhist[s["state"]][s["xyz"][1]] += 1
                if s["state"] == 3:
                    x, y, z = s["xyz"]
                    align3[(x % 32 == 0, z % 32 == 0)] += 1
                    st = star_xyz_at(mem, s["parent"])
                    if st:
                        sx, sy, sz = st[1]
                        rad3.append(((x - sx) ** 2 + (z - sz) ** 2) ** 0.5)
                    ever3.setdefault(nm, []).append((os.path.basename(f), t))
                if s["state"] == 4 and nm in ever3:
                    kind4_after3.append((nm, os.path.basename(bank), f, t, s["xyz"]))
            if prev is not None and t != prev_t:
                for nm, s in sh.items():
                    p = prev.get(nm)
                    if p and p["state"] == 3 and s["state"] == 4:
                        trans.append(
                            f"  {os.path.basename(bank)}/{prev_f}(t{prev_t}) -> "
                            f"{os.path.basename(f)}(t{t}) ship={nm!r} owner={s['owner']}\n"
                            f"    parent {p['parent']:#x} -> {s['parent']:#x}\n"
                            f"    xyz {p['xyz']} -> {s['xyz']}")
            prev, prev_f, prev_t = sh, os.path.basename(f), t
    print("S1 y-histogram per state (top 8):")
    for st, c in yhist.items():
        if c:
            print(f"  state {st}: {c.most_common(8)}")
    print(f"\nS2 kind-3 x/z 32-alignment (x%32==0, z%32==0) -> count: "
          f"{dict(align3)}")
    if rad3:
        rad3.sort()
        print(f"S2 kind-3 radius from parent star: n={len(rad3)} "
              f"min={rad3[0]:.1f} p25={rad3[len(rad3)//4]:.1f} "
              f"med={rad3[len(rad3)//2]:.1f} p75={rad3[3*len(rad3)//4]:.1f} "
              f"max={rad3[-1]:.1f}")
    print(f"\nS3 3->4 transitions across turns (name-matched): {len(trans)}")
    for t in trans[:30]:
        print(t)
    print(f"\nS4 kind-4 rows for ships ever seen kind-3: {len(kind4_after3)}")
    for nm, b, f, t, xyz in kind4_after3[:15]:
        print(f"  {b}/{os.path.basename(f)} t{t} {nm!r} xyz={xyz}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
