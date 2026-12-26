#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SHIPORDER-F W3 — WHICH endpoint triple does the 5->4 arrival seed use,
and does the post-arrival WALK explain the ambiguity in the bank witnesses?

W2 measured (this session, same bank): the lane's cached pair lane+0x08/+0x14
IS the system-view stub vector: |cachedA| = 25/22*|starB-starA| + 2000 to
0.1 units, parallel to the star delta within 0.5 units — so the arrival seed
0x21f58 (`edi==[lane] -> [lane+0x08] else [lane+0x14]`, + LCG%200 X, -200 Y,
LCG%200 Z, quantised g=32) seeds in the FIELD frame at the stub end.
The two bank witnesses (52.sav flips) sit 1122 / 4333 units from the two
candidate ends — ambiguous because the T1 WALK (ships.md T1: per-turn
displacement = normalize(target-pos) * walk, walk = min(d, MOVES[+0x94]) sugar
= 160 world units each) moves the ship AFTER the seed. THIS SCRIPT resolves
the ambiguity three ways:
  (1) the turn number of every bank slot (turn = u32 at B+0x82bb0+0x12e10,
      r1_slot law) — how many turns of walking could have elapsed;
  (2) the post-flip trajectory: extrapolate the per-turn walk BACKWARD one
      step and see which candidate end it lands nearer (the seed is one walk
      step BEHIND the first post-flip observation at most);
  (3) the ship's own budget fields at the flip: FUEL +0x88, MOVES +0x94 ->
      the max one-turn displacement (walk*160) bounds |P4 - seed|.
"""
import glob
import math
import os
import re
import struct
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import r1_slot as S  # noqa: E402

STRIDE_SHIP = 0x162
STRIDE_LANE = 0x27
PAY = open(os.path.join(ROOT, "work/ascend_payload.bin"), "rb").read()
ANCH = S.anchors_cached(ROOT, PAY)
SNAME_RE = re.compile(rb"[A-Z][a-z]{2,15}\x00")


def f32(m, o):
    return struct.unpack_from("<f", m, o)[0]


def u32(m, o):
    return struct.unpack_from("<I", m, o)[0]


def rows(mem, B):
    base, n = S.ship_array_law(mem, B)
    out = {}
    for k in range(n):
        r = base + k * STRIDE_SHIP
        if r + STRIDE_SHIP > len(mem):
            break
        if u32(mem, r + 0x54) >> 16 == 0xFFFF:
            continue
        out[k] = dict(state=mem[r + 0x58], owner=u32(mem, r + 0x54) >> 16,
                      xyz=(f32(mem, r + 0x9e), f32(mem, r + 0xa2),
                           f32(mem, r + 0xa6)),
                      fuel=f32(mem, r + 0x88), moves=f32(mem, r + 0x94),
                      order=mem[r + 0x5d], handle=u32(mem, r + 0x59),
                      tgt=u32(mem, r + 0x5e))
    return out


def main():
    banks = ["work/r1/bank-t261-t1255", "work/r1/bank-t261-final-1255"]
    for bank in banks:
        d = os.path.join(ROOT, bank)
        files = sorted(glob.glob(d + "/*.sav"), key=os.path.getmtime)
        snaps = []
        names = None
        for p in files:
            mem = zipfile.ZipFile(p).read("Memory")
            B = S.base_of(mem, ANCH)
            if B is None:
                continue
            if names is None:
                names = {}
                for mm in SNAME_RE.finditer(mem):
                    nb = mm.start()
                    raw = mem[nb:nb + 16].split(b"\x00")[0]
                    if 3 <= len(raw) <= 15:
                        names[nb] = raw.decode("cp437", "replace")
            turn = struct.unpack_from("<I", mem, B + 0x82bb0 + 0x12e10)[0]
            snaps.append((os.path.basename(p), turn, rows(mem, B), mem))
        print(f"\n==== {bank} ====")
        print("slot turns (mtime order):", [t for _, t, _, _ in snaps])

        def star_of(mem, p):
            key = p + 0x88 + 0x1c
            nm = names.get(key)
            if nm is None:
                return None, None
            return nm, tuple(f32(mem, key - 0x14 + 4 * i) for i in range(3))

        def lane(mem, h):
            lo = h + 0x88
            if lo <= 0x88 or lo + STRIDE_LANE > len(mem):
                return None
            na, sa = star_of(mem, u32(mem, lo))
            nb, sb = star_of(mem, u32(mem, lo + 4))
            return dict(na=na, nb=nb,
                        cA=tuple(f32(mem, lo + 8 + 4 * i) for i in range(3)),
                        cB=tuple(f32(mem, lo + 0x14 + 4 * i) for i in range(3)),
                        sA=sa, sB=sb)

        def vl(a):
            return math.sqrt(sum(v * v for v in a))

        def sub(a, b):
            return tuple(a[i] - b[i] for i in range(3))

        prev = {}
        traj = {}
        for si, (fname, turn, sh, mem) in enumerate(snaps):
            for k, v in sh.items():
                pv = prev.get(k)
                if pv and pv["state"] == 5 and v["state"] == 4:
                    ld = lane(mem, pv["handle"])
                    P = v["xyz"]
                    dst, dtri = star_of(mem, v["handle"])
                    print(f"\n FLIP slot{k} own{v['owner']} at slot#{si} "
                          f"{fname} turn={turn} (prev slot turn={prev[k].get('turn')})")
                    print(f"   P5={tuple(round(x,1) for x in pv['xyz'])} "
                          f"x={pv['xyz'][0]:.4f} step={pv['step'] if 'step' in pv else '?'}")
                    print(f"   P4={tuple(round(x,1) for x in P)} fuel={v['fuel']:.2f} "
                          f"moves={v['moves']:.2f} order={v['order']} "
                          f"dest-star={dst}")
                    if ld:
                        print(f"   lane {ld['na']}<->{ld['nb']} "
                              f"cA={tuple(round(x,1) for x in ld['cA'])} "
                              f"cB={tuple(round(x,1) for x in ld['cB'])}")
                        print(f"   |P4-cA|={vl(sub(P, ld['cA'])):8.1f}  "
                              f"|P4-cB|={vl(sub(P, ld['cB'])):8.1f}  "
                              f"|cA-cB|={vl(sub(ld['cA'], ld['cB'])):8.1f}")
                        print(f"   one-turn walk bound = moves*160 = "
                              f"{v['moves']*160:.0f} units")
                        traj.setdefault(k, []).append((si, turn, P, "P4"))
                elif pv and pv["state"] == 4 and v["state"] == 4 and k in traj:
                    traj[k].append((si, turn, v["xyz"], "P"))
                v["turn"] = turn
                prev[k] = v
        for k, tr in traj.items():
            print(f"\n trajectory slot{k} after flip:")
            for si, turn, P, tag in tr[:8]:
                print(f"   slot#{si} t{turn} {tag} {tuple(round(x,1) for x in P)}")


if __name__ == "__main__":
    main()
