#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SHIPORDER-G probe 3: IS THE KIND-3 (orbiting) TRIPLE ON THE PARENT
PLANET'S ORBIT CIRCLE, and what sets its azimuth?

F1/F2 established: a kind-3 ship's triple is NOT the planet's own position
(0/420) but IS a 32-aligned, y=0, star-local point whose radius is within a
few units of the parent planet's radius. This script measures the radius law
and hunts the azimuth law.

Run: /home/hrethric/tools/revenv/bin/python scripts/tP10SHIPORDERG_orbit.py
"""
import collections
import glob
import math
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


def cstr(raw):
    z = raw.find(b"\x00")
    if not (2 <= z <= 25):
        return None
    s = raw[:z].decode("ascii", "replace")
    return s if s[:1].isalpha() else None


def main():
    banks = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save*"))
    rows = []
    seen_planet_pairs = collections.defaultdict(list)
    for bank in banks:
        for f in sorted(glob.glob(os.path.join(bank, "*.sav")),
                        key=os.path.getmtime):
            mb = load(f)
            if mb is None:
                continue
            mem, B = mb
            H = B - 0x1BF450
            stars = [(pos + H, nm) for pos, nm in find_star_names(mem, H)]
            base, n = S.ship_array_law(mem, B)
            for k in range(n):
                r = base + k * 0x162
                if r + 0x162 > len(mem):
                    break
                owner = struct.unpack_from("<I", mem, r + 0x54)[0] >> 16
                if owner == 0xFFFF or mem[r + 0x58] != 3:
                    continue
                parent = struct.unpack_from("<I", mem, r + 0x59)[0]
                pidx = parent + 0x88
                if pidx + 123 > len(mem):
                    continue
                pname = cstr(mem[pidx + 0x24: pidx + 0x24 + 30])
                if pname is None:
                    continue
                px, py, pz = struct.unpack_from("<3f", mem, pidx)
                sx, sy, sz = struct.unpack_from("<3f", mem, r + 0x9e)
                # the owning star index is u16 at planet rec+0x0a (>>16 of the
                # u32 read there: rec+0x0a holds idx in the high half, verified
                # on 50.sav: Atropos I -> 2 == Atropos' name-0x18 index)
                si = struct.unpack_from("<I", mem, pidx + 0x0a)[0] >> 16
                star = None
                for pos, nm in stars:      # pos is the NAME position
                    if struct.unpack_from("<I", mem, pos - 0x18)[0] == si:
                        star = (pos, nm)
                        break
                if star is None:
                    continue
                # THE FIELD FRAME IS STAR-LOCAL: the star projects at the
                # origin (tQ11PLANETPOS W1 "the star projects at (0,0,0) =
                # the system origin EXACTLY"), so planet rec+0x00/+0x08 ARE
                # star-local plane coords and no star subtract applies (the
                # star record's own triple is its GALACTIC position).
                pr = math.hypot(px, pz)
                sr = math.hypot(sx, sz)
                paz = math.degrees(math.atan2(pz, px))
                saz = math.degrees(math.atan2(sz, sx))
                rows.append(dict(bank=os.path.basename(bank),
                                 f=os.path.basename(f), slot=k, owner=owner,
                                 planet=pname, star=star[1],
                                 pr=pr, sr=sr, dr=sr - pr, paz=paz, saz=saz,
                                 daz=(saz - paz + 540) % 360 - 180,
                                 xyz=(sx, sy, sz)))
    print(f"kind-3 rows with a resolved parent planet + star: {len(rows)}")
    if not rows:
        return 1
    dr = sorted(abs(r["dr"]) for r in rows)
    print(f"|r_ship - r_planet|: min={dr[0]:.2f} med={dr[len(dr)//2]:.2f} "
          f"p90={dr[int(len(dr)*0.9)]:.2f} max={dr[-1]:.2f}")
    print(f"  rows within 16.0 (half a 32-grid cell): "
          f"{sum(1 for v in dr if v <= 16.0)}/{len(dr)}")
    print(f"  rows within 24.0: {sum(1 for v in dr if v <= 24.0)}/{len(dr)}")
    # per-planet: how many distinct azimuths among its orbiters, and are they
    # distinct from each other / from the planet's own azimuth?
    by_planet = collections.defaultdict(set)
    for r in rows:
        by_planet[(r["bank"], r["planet"])].add(round(r["saz"], 1))
    multi = {k: v for k, v in by_planet.items() if len(v) > 1}
    print(f"planets with orbiters: {len(by_planet)}; with >1 distinct orbiter "
          f"azimuth: {len(multi)}")
    az = collections.Counter(round(r["saz"]) for r in rows)
    print(f"distinct orbiter azimuths over all rows: {len(az)}; top: "
          f"{az.most_common(12)}")
    # is the azimuth a function of the ship SLOT index? of the orbit cell?
    slot_az = collections.defaultdict(set)
    for r in rows:
        slot_az[r["slot"]].add(round(r["saz"]))
    print("azimuth set per ship slot (first 12 slots):")
    for k in sorted(slot_az)[:12]:
        print(f"  slot {k:2d}: {sorted(slot_az[k])}")
    # the decisive per-planet table
    print("\nper (bank, planet) orbiter azimuths vs the planet's own azimuth:")
    for (b, p), az_set in list(sorted(by_planet.items()))[:14]:
        prov = [r for r in rows if r["bank"] == b and r["planet"] == p][0]
        print(f"  {b}/{p} (star {prov['star']}, r_planet={prov['pr']:.1f}, "
              f"az_planet={prov['paz']:.1f}): orbiter az {sorted(az_set)} "
              f"d_az {sorted({round(r['daz'],1) for r in rows if r['bank']==b and r['planet']==p})}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
