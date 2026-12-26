#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SHIPORDER-G probe 4 — WIDE orbit-slot census + the STABILITY question.

Probe 3 measured (420/420 kind-3 rows, playcap banks): an orbiting ship's
triple is a 32-aligned y=0 point whose RADIUS FROM THE STAR equals the parent
planet's radius to within 10.5 units (< half a 32-grid cell), at a per-ship
AZIMUTH that is not the planet's. This script widens that to every save bank
under work/r1 (many distinct games, many more ships) and answers the two
questions the port needs:

  Q1 does the radius law hold outside the playcap campaign?
  Q2 does an orbiter's triple CHANGE across turns (does the orbiter animate
     around its orbit), or is it fixed at creation?
  Q3 how many DISTINCT azimuths per game / per ship (is the azimuth a
     per-ship constant)?

Run: /home/hrethric/tools/revenv/bin/python scripts/tP10SHIPORDERG_wide.py
"""
import glob
import math
import os
import struct
import sys
import zipfile
import collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import r1_slot as S  # noqa: E402
from r1_star_table import find_star_names  # noqa: E402

PAY = S.load_payload(ROOT)
ANCH = S.anchors_cached(ROOT, PAY)


def rows_of(mem, B):
    H = B - 0x1BF450
    stars = {}
    for pos, nm in find_star_names(mem, H):
        stars[struct.unpack_from("<I", mem, pos - 0x18)[0]] = (pos + H, nm)
    base, n = S.ship_array_law(mem, B)
    out = []
    for k in range(n):
        r = base + k * 0x162
        if r + 0x162 > len(mem):
            break
        owner = struct.unpack_from("<I", mem, r + 0x54)[0] >> 16
        if owner == 0xFFFF:
            continue
        st = mem[r + 0x58]
        if st not in (3, 4):
            continue
        parent = struct.unpack_from("<I", mem, r + 0x59)[0]
        pidx = parent + 0x88
        px = py = pz = None
        pname = None
        if st == 3 and pidx + 123 <= len(mem):
            nm = mem[pidx + 0x24:pidx + 0x24 + 30].split(b"\x00")[0]
            if 2 <= len(nm) <= 25 and nm[:1].isalpha():
                pname = nm.decode("ascii", "replace")
                px, py, pz = struct.unpack_from("<3f", mem, pidx)
        sx, sy, sz = struct.unpack_from("<3f", mem, r + 0x9e)
        out.append(dict(slot=k, owner=owner, state=st, pname=pname,
                        planet=(px, py, pz), xyz=(sx, sy, sz)))
    return out, stars


def main():
    dirs = sorted(glob.glob(f"{ROOT}/work/r1/**/save", recursive=True))
    # Bounded sample: the sweep is a BDA-scan per save (~0.6 s each) and the
    # corpus is ~600 dirs; cap by env so a full sweep is still one command.
    lim = int(os.environ.get("WIDE_LIMIT", "120"))
    if lim > 0:
        step = max(1, len(dirs) // lim)
        dirs = dirs[::step][:lim]
    print(f"save dirs: {len(dirs)}")
    radius_err = []
    per_game_az = collections.defaultdict(set)
    per_ship_az = collections.defaultdict(set)
    stability = collections.defaultdict(dict)   # dir -> (slot) -> {turn: xyz}
    games_with_k3 = 0
    n3 = n4 = 0
    for d in dirs:
        files = sorted(glob.glob(os.path.join(d, "*.sav")),
                       key=os.path.getmtime)
        # the ring holds ~20 saves of ONE game; 3 slots per dir is enough to
        # answer the stability question and keeps the sweep bounded
        files = files[::7][:3]
        seen_game = False
        for f in files:
            try:
                mem = zipfile.ZipFile(f).read("Memory")
            except Exception:
                continue
            B = S.base_of(mem, ANCH)
            if B is None:
                continue
            turn = struct.unpack_from("<I", mem, B + S.OFF + 0x12E10)[0]
            rr, _ = rows_of(mem, B)
            for r in rr:
                if r["state"] == 3:
                    n3 += 1
                    seen_game = True
                    px, py, pz = r["planet"]
                    sx, sy, sz = r["xyz"]
                    if px is None:
                        continue
                    pr = math.hypot(px, pz)
                    sr = math.hypot(sx, sz)
                    if pr > 1:
                        radius_err.append(abs(sr - pr) / pr)
                    az = round(math.degrees(math.atan2(sz, sx)), 1)
                    per_game_az[d].add(az)
                    per_ship_az[(d, r["slot"], r["pname"])].add(az)
                    stability[d].setdefault(r["slot"], {})[turn] = (r["xyz"], az)
                else:
                    n4 += 1
            if seen_game:
                pass
        if seen_game:
            games_with_k3 += 1
    print(f"kind-3 rows {n3}, kind-4 rows {n4}, dirs with orbiters "
          f"{games_with_k3}")
    radius_err.sort()
    if radius_err:
        n = len(radius_err)
        print(f"relative radius error |r_ship-r_planet|/r_planet: "
              f"min={radius_err[0]:.4f} med={radius_err[n//2]:.4f} "
              f"p95={radius_err[int(n*0.95)]:.4f} max={radius_err[-1]:.4f}")
        print(f"  <=0.02 (2%): {sum(1 for v in radius_err if v<=0.02)}/{n}"
              f"   <=0.05: {sum(1 for v in radius_err if v<=0.05)}/{n}"
              f"   <=0.10: {sum(1 for v in radius_err if v<=0.10)}/{n}")
    print("\ndistinct orbiter azimuths per game (top 12 games by count):")
    for d, s in sorted(per_game_az.items(), key=lambda kv: -len(kv[1]))[:12]:
        print(f"  {len(s):3d} az  {os.path.relpath(d, ROOT)}  {sorted(s)[:8]}")
    multi = {k: v for k, v in per_ship_az.items() if len(v) > 1}
    print(f"\n(game, slot, planet) keys with >1 distinct azimuth across turns: "
          f"{len(multi)} of {len(per_ship_az)}")
    for k, v in list(multi.items())[:10]:
        print(f"  {os.path.basename(os.path.dirname(k[0]))} slot {k[1]} "
              f"{k[2]}: {sorted(v)}")
    # per-ship azimuth stability detail for the first few games
    print("\nper-slot xyz across turns (first 3 games with orbiters):")
    shown = 0
    for d, slots in stability.items():
        if shown >= 3:
            break
        for slot, tmap in sorted(slots.items()):
            if len(tmap) < 2:
                continue
            ts = sorted(tmap)
            print(f"  {os.path.relpath(d, ROOT)} slot {slot}: "
                  + ", ".join(f"t{t}={tmap[t][0]}@{tmap[t][1]}deg"
                              for t in ts[:8]))
            shown += 1
            if shown >= 3:
                break
    return 0


if __name__ == "__main__":
    sys.exit(main())
