#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SHIPORDER-G: THE LEAVE-ORBIT SEED — banked-save census.

Question (STATE.md NEXT tP10-SHIPORDER-G): what does the vendor leave in the
ship record's position triple rec+0x9e/+0xa2/+0xa6 when a ship transitions
kind 3 (orbiting) -> kind 4 (in-system)? 0x22127 re-points the parent only
(ships.md S76 W1.3); no seed was ever found there.

HYPOTHESIS H1 (from the live-timeline signature): a kind-3 ship's triple IS
its parent PLANET's field position (rec+0x00 x, rec+0x08 z, y=0 —
tQ11PLANETPOS W1/W4: planets carry their field position at rec+0x00/+0x08
with y EXACTLY 0; live-timeline state-3 ships show y EXACTLY 0.0 while
state-4/5 rows never do). If H1 holds AND a 3->4 transition leaves the triple
UNCHANGED, the leave-orbit seed is simply the planet position inherited from
orbit entry, and the port's bug is that its orbiter carries (0,0,0) —
exactly the playtest-10 "ship drawn on the sun" complaint.

LAWS used (all banked): ship array base B+0x82bb0+0x3a095 stride 0x162,
count u32 B+0x82bb0+0x43489>>16 (r1_slot.ship_array_law); state byte +0x58;
parent handle u32 +0x59 (POINTER-VALUE LAW: stored u32 is guest-physical,
member index = value + 0x88); planet record stride 123, name at +0x24, field
position f32 x at +0x00 / z at +0x08, y=0 (tQ11PLANETPOS W1, 3/3 witnesses
+ W4 145/145 y=0).

Run: /home/hrethric/tools/revenv/bin/python scripts/tP10SHIPORDERG_census.py
Exit 0 with findings, 1 negative.
"""
import glob
import os
import struct
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import r1_slot as S  # noqa: E402

PAY = S.load_payload(ROOT)
ANCH = S.anchors_cached(ROOT, PAY)


def load(p):
    try:
        mem = zipfile.ZipFile(p).read("Memory")
    except Exception:
        return None
    B = S.base_of(mem, ANCH)
    if B is None:
        return None
    return mem, B


def ships(mem, B):
    base, n = S.ship_array_law(mem, B)
    out = {}
    for k in range(n):
        r = base + k * 0x162
        if r + 0x162 > len(mem):
            break
        owner = struct.unpack_from("<I", mem, r + 0x54)[0] >> 16
        if owner == 0xFFFF:
            continue
        out[k] = dict(
            owner=owner,
            state=mem[r + 0x58],
            parent=struct.unpack_from("<I", mem, r + 0x59)[0],
            xyz=struct.unpack_from("<3f", mem, r + 0x9e),
        )
    return out


def planet_at(mem, parent_val):
    """Resolve a parent pointer value to a planet record; return
    (name, x, y, z) or None. POINTER-VALUE LAW: member index = val + 0x88."""
    idx = parent_val + 0x88
    if idx < 0 or idx + 123 > len(mem):
        return None
    raw = mem[idx + 0x24: idx + 0x24 + 30]
    z = raw.find(b"\x00")
    if not (2 <= z <= 25):
        return None
    name = raw[:z].decode("ascii", "replace")
    ok = all(c.isalpha() or c in " IVX-" for c in name)
    if not ok:
        return None
    x, y, zz = struct.unpack_from("<3f", mem, idx)
    return name, x, y, zz


def turn_of(mem, B):
    return struct.unpack_from("<I", mem, B + S.OFF + 0x12E10)[0]


def main():
    banks = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save*"))
    h1_yes = h1_no = 0
    h1_examples = []
    h1_y_nonzero = 0
    trans = []
    for bank in banks:
        files = sorted(glob.glob(os.path.join(bank, "*.sav")),
                       key=os.path.getmtime)
        prev = None
        prev_f = None
        for f in files:
            mb = load(f)
            if mb is None:
                continue
            mem, B = mb
            sh = ships(mem, B)
            t = turn_of(mem, B)
            # H1 census: every kind-3 ship vs its parent planet position
            for k, s in sh.items():
                if s["state"] != 3:
                    continue
                pl = planet_at(mem, s["parent"])
                if pl is None:
                    continue
                name, px, py, pz = pl
                sx, sy, sz = s["xyz"]
                if sy != 0.0:
                    h1_y_nonzero += 1
                if abs(sx - px) < 0.51 and abs(sz - pz) < 0.51 and sy == py:
                    h1_yes += 1
                else:
                    h1_no += 1
                    if len(h1_examples) < 8:
                        h1_examples.append(
                            f"  bank={os.path.basename(bank)} {os.path.basename(f)} "
                            f"t={t} slot={k} owner={s['owner']} planet={name} "
                            f"planet_xyz=({px:.1f},{py:.1f},{pz:.1f}) "
                            f"ship_xyz=({sx:.1f},{sy:.1f},{sz:.1f})")
            # 3->4 transition census across consecutive saves
            if prev is not None:
                for k, s in sh.items():
                    p = prev.get(k)
                    if p and p["state"] == 3 and s["state"] == 4:
                        trans.append(
                            f"  bank={os.path.basename(bank)} {prev_f}->{os.path.basename(f)} "
                            f"t {p.get('turn')}->{t} slot={k} owner={s['owner']}\n"
                            f"    parent {p['parent']:#x}->{s['parent']:#x} "
                            f"(planet {planet_at(mem, p['parent'])})\n"
                            f"    xyz {p['xyz']} -> {s['xyz']}")
            for s in sh.values():
                s["turn"] = t
            prev = sh
            prev_f = os.path.basename(f)
    print(f"H1 (kind-3 triple == parent planet x/z, y==0): MATCH {h1_yes}  "
          f"NO-MATCH {h1_no}  (kind-3 rows with y!=0: {h1_y_nonzero})")
    for e in h1_examples:
        print(e)
    print(f"\n3->4 transitions found across consecutive saves: {len(trans)}")
    for tline in trans[:20]:
        print(tline)
    return 0 if (h1_yes or trans) else 1


if __name__ == "__main__":
    sys.exit(main())
