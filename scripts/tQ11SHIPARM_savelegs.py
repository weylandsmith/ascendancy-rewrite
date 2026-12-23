#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tQ11-SHIPARM W1b — two save-side legs, no rig, no timeline scan.

LEG A (cross-yaw): compare rec+0x9e per ship slot between the two banked
  captures whose system-view camera basis is known and DIFFERENT:
    yaw0-145312  tilt basis [1,0,0 | 0,.948683,-.316228 | 0,.316228,.948683]
                 (identity yaw) — work/r1/tP9SHIPGONE-20261222-145312
                 MEM_W3_PAINT#0_WIN_*.BIN win+0x4e46
    yaw32-013650 basis [0.848048,-0,0.529919 | 0.167575,0.948683,-0.268176 |
                 -0.502726,0.316228,0.804529] (yaw ~32 deg) —
                 work/r1/tQ11NEB2-20261223-013650/q11_summary.json rest_mats
  The captures are at different turns, so MOVING ships legitimately differ;
  the test is on ships whose state is stationary (state 5 = in orbit, the
  state the system-view object pass SKIPS) and on the aggregate: if +0x9e were
  a projection cache the painter rewrites at each repaint, no ship's triple
  could be byte-identical across a yaw change.

LEG D (32-lattice, independent of the camera): ships.md S68 (quantizer
  FUN_000533e0 with g = DAT_000895dc = 32, 4020 live rest rows) states every
  COMMITTED galactic position is 32-aligned in WORLD units. A view-space
  projection cache cannot be 32-aligned in world units at every yaw. Census
  x/z alignment of rec+0x9e/+0xa6 by ship STATE over the banked save rings.

Both legs read rec+0x9e through the closed ship-array law
(scripts/r1_slot.py: base = B + 0x82bb0 + 0x3a095, stride 0x162).
EXIT 0 always.
"""
import glob
import json
import os
import os.path as op
import struct
import sys
import zipfile
from collections import Counter, defaultdict

ROOT = "/home/hrethric/projects/ascendancy"
sys.path.insert(0, op.join(ROOT, "scripts"))
import r1_slot as S  # noqa: E402

CAPTURES = {
    "yaw0-145312": "work/r1/tP9SHIPGONE-20261222-145312",
    "yaw32-013650": "work/r1/tQ11NEB2-20261223-013650",
}
RINGS = sorted(glob.glob(op.join(ROOT, "work/r1/playcap/save-bank-*", "save"))
               + [op.join(ROOT, "work/r1/playcap/save")])


def mem_of(p):
    return zipfile.ZipFile(p).read("Memory")


def ship_rows(mem, B):
    base, n = S.ship_array_law(mem, B)
    out = {}
    for k in range(n):
        r = base + k * S.SHIP["stride"]
        if r + S.SHIP["stride"] > len(mem):
            break
        out[k] = (struct.unpack_from("<I", mem, r + 0x54)[0] >> 16,
                  mem[r + 0x58],
                  struct.unpack_from("<3f", mem, r + 0x9e))
    return out


def leg_a(pay, anch):
    per_tag = {}
    for tag, rel in CAPTURES.items():
        saves = sorted(glob.glob(op.join(ROOT, rel, "save", "*.sav")),
                       key=os.path.getmtime)
        rows = {}
        for p in saves:
            mem = mem_of(p)
            B = S.base_of(mem, anch)
            if B is None:
                continue
            rows[op.basename(p)] = {"mtime": os.path.getmtime(p),
                                    "turn": S.read_slot(p, mem, B)["turn"],
                                    "ships": ship_rows(mem, B)}
        per_tag[tag] = rows
        print(f"LEG A {tag}: {len(rows)} saves, turns "
              f"{sorted({v['turn'] for v in rows.values()})}")
    tags = list(per_tag)
    for i in range(len(tags)):
        for j in range(i + 1, len(tags)):
            a = max(per_tag[tags[i]].values(), key=lambda v: v["mtime"])
            b = max(per_tag[tags[j]].values(), key=lambda v: v["mtime"])
            ident, diff = [], []
            for k in sorted(set(a["ships"]) & set(b["ships"])):
                oa, sa, xa = a["ships"][k]
                ob, sb, xb = b["ships"][k]
                if oa == 65535 or ob == 65535:
                    continue
                (ident if (xa == xb and sa == sb) else diff).append(
                    (k, sa, xa, sb, xb))
            print(f"LEG A {tags[i]}(t{a['turn']}) vs {tags[j]}(t{b['turn']}): "
                  f"identical triple+state {len(ident)}, differing {len(diff)}")
            for k, sa, xa, sb, xb in diff:
                print(f"   slot {k:>2} st{sa}->{sb} "
                      f"{[round(v,3) for v in xa]} -> {[round(v,3) for v in xb]}")
            for k, sa, xa, sb, xb in ident[:20]:
                print(f"   SAME slot {k:>2} st{sa} {[round(v,3) for v in xa]}")


def leg_d(pay, anch):
    stats = defaultdict(Counter)
    distinct = defaultdict(set)
    nsaves = 0
    for ring in RINGS:
        for p in sorted(glob.glob(op.join(ring, "*.sav"))):
            try:
                mem = mem_of(p)
            except Exception:
                continue
            B = S.base_of(mem, anch)
            if B is None:
                continue
            nsaves += 1
            for k, (owner, st, xyz) in ship_rows(mem, B).items():
                if owner == 65535:
                    continue
                x, y, z = xyz
                al = all(abs(v / 32.0 - round(v / 32.0)) < 1e-6 for v in (x, z))
                stats[st]["aligned" if al else "offgrid"] += 1
                distinct[(k, st)].add((x, y, z))
    print(f"LEG D: {nsaves} saves over {len(RINGS)} rings")
    ta = to = 0
    for st in sorted(stats):
        a, o = stats[st]["aligned"], stats[st]["offgrid"]
        ta += a
        to += o
        print(f"  state {st}: x/z 32-aligned {a}  off-grid {o}")
    print(f"  TOTAL aligned {ta}  off-grid {to}")
    off = sorted({k for k, v in distinct.items()
                  if any(abs(x / 32.0 - round(x / 32.0)) > 1e-6
                         or abs(z / 32.0 - round(z / 32.0)) > 1e-6
                         for (x, y, z) in v)})
    print(f"  (slot,state) pairs ever off-grid: {len(off)} -> {off[:12]}")
    for k in off[:8]:
        print(f"   {k}: {sorted(distinct[k])[:6]}")


if __name__ == "__main__":
    pay = S.load_payload(ROOT)
    anch = S.anchors_cached(ROOT, pay)
    which = sys.argv[1] if len(sys.argv) > 1 else "ad"
    if "a" in which:
        leg_a(pay, anch)
    if "d" in which:
        leg_d(pay, anch)
