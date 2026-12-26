#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SHIPORDER-F W1 — WHAT FRAME is the state-5 lane-march x in?

THE OPEN QUESTION (STATE.md NEXT tP10-SHIPORDER-F, residue W4(a) of
tQ11-SHIPARM-PORT): the vendor's lane march advances [ship+0x9e] as
x := min(x + step, lane_len), y/z pinned (ships.md S22 L1, cited bytes
0x4a824..0x4a8af), with lane_len = |A - B| computed by the MARCH LAW from
the ENDPOINT STAR RECORDS' triples ([ptr[A]+8/+c/+10] = the star record's
name-0x14 triple under the r1_star_table convention). But the lane
record's CACHED endpoint pair (lane+0x08 / lane+0x14) is an exact-negation
pair in a +-1845 space (tSYS2-SUN), and the drawer ignores the cached pair
(0x285fa projects the endpoint STARs' own triples). So which frame does the
march x live in, and what is its origin?

HYPOTHESES TESTED HERE (banked saves only, no new capture):
  H1  the cached pair lane+0x08/+0x14 is an exact negation pair (re-verify
      tSYS2-SUN on the SHIP-BANK saves, not just t338).
  H2  lane_len (the march saturation value of x) == |A - B| from the
      endpoint STAR triples (strategic units, 160/cell) -> the march frame
      is the STAR-TRIPLE FRAME scaled 1:1, origin = the departure endpoint.
  H3  |lane+0x08| (cached half-vector magnitude) vs |A-B|: the ratio
      tests the tSYS2LANES stub law |T| = 25/22*|d| + 2000 (the cached pair
      is the system-view STUB vector space, not the march space).
  H4  per-ship: x series over consecutive turns with the handle resolved to
      (starA, starB) names, step vs float([+8]+[+0xc]), and the x==L
      saturation; plus the arrival-turn state flip 5->4 and the post-flip
      triple vs the endpoint star triple (does the seeded triple sit at
      endpoint + jitter, i.e. is the st4 frame the SAME origin as the lane
      x origin?).

LAWS USED (all banked, cited):
  pointer law: blob index = guest linear + 0x88 (OQ-011).
  ship array B + 0x82bb0 + 0x3a095, stride 0x162, count u32[B+0x82bb0+0x43489]>>16
    (r1_slot.ship_array_law).
  ship fields: +0x58 state, +0x54>>16 owner, +0x59 lane-record pointer
    (S22 L1), +0x8/+0xc step addends (S22 L2), +0x9e/+0xa2/+0xa6 triple.
  lane record stride 0x27, endpoints lane+0x00/+0x04 = STAR-RECORD pointers,
    cached triple pair lane+0x08 / lane+0x14 (tSYS2-SUN, 58/58 negation).
  star records NAME-anchored stride 96: base = name - 0x18, triple at
    base+0x04 (r1_star_table S_XYZ = name-0x14).
EXIT 0 always; prints the numbers.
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
STRIDE_STAR = 0x60
SNAME_RE = re.compile(rb"[A-Z][a-z]{2,15}\x00")

BANKS = [
    "work/r1/playcap/save",
    "work/r1/bank-t1253-preresolve",
    "work/r1/bank-t1254",
    "work/r1/bank-t1255-live1255" if os.path.isdir(
        os.path.join(ROOT, "work/r1/bank-t1255-live1255")) else
    "work/r1/bank-t261-final-1255",
]


def f32(mem, off):
    return struct.unpack_from("<f", mem, off)[0]


def star_table(mem):
    """name-anchored star records: {blob_base: (name, (x,y,z))}."""
    out = {}
    for m in SNAME_RE.finditer(mem):
        nb = m.start()
        base = nb - 0x18
        if base < 0 or base + STRIDE_STAR > len(mem):
            continue
        try:
            tr = (f32(mem, base + 4), f32(mem, base + 8), f32(mem, base + 12))
        except struct.error:
            continue
        if not all(math.isfinite(v) and abs(v) < 1e4 for v in tr):
            continue
        out[base] = (mem[nb:nb + 16].split(b"\x00")[0].decode("cp437",
                                                             "replace"), tr)
    return out


def read_bank(sav_dir):
    """Returns per-save snapshots: turn, ships, lanes."""
    snaps = []
    for p in sorted(glob.glob(os.path.join(sav_dir, "*.sav")),
                    key=os.path.getmtime):
        try:
            mem = zipfile.ZipFile(p).read("Memory")
        except Exception:
            continue
        B = S.base_of(mem, S.anchors_cached(ROOT, open(os.path.join(
            ROOT, "work/ascend_payload.bin"), "rb").read()) if False else
            _ANCH)
        if B is None:
            continue
        OFF = 0x82bb0
        try:
            turn = struct.unpack_from("<I", mem, B + OFF + 0x12e10)[0]
        except struct.error:
            continue
        base, n = S.ship_array_law(mem, B)
        ships = []
        for k in range(n):
            r = base + k * STRIDE_SHIP
            if r + STRIDE_SHIP > len(mem):
                break
            st = mem[r + 0x58]
            if st not in (4, 5):
                continue
            owner = struct.unpack_from("<I", mem, r + 0x54)[0] >> 16
            if owner == 0xFFFF:
                continue
            ships.append(dict(
                slot=k, state=st, owner=owner,
                xyz=(f32(mem, r + 0x9e), f32(mem, r + 0xa2), f32(mem, r + 0xa6)),
                w8=struct.unpack_from("<I", mem, r + 0x8)[0],
                wc=struct.unpack_from("<I", mem, r + 0xc)[0],
                handle=struct.unpack_from("<I", mem, r + 0x59)[0],
            ))
        snaps.append((os.path.basename(p), turn, ships, mem))
    return snaps


def lane_info(mem, handle):
    lo = handle + 0x88
    if lo <= 0 or lo + STRIDE_LANE > len(mem):
        return None
    a = struct.unpack_from("<I", mem, lo + 0x00)[0]
    b = struct.unpack_from("<I", mem, lo + 0x04)[0]
    ca = tuple(f32(mem, lo + 8 + 4 * i) for i in range(3))
    cb = tuple(f32(mem, lo + 0x14 + 4 * i) for i in range(3))
    return a + 0x88, b + 0x88, ca, cb


_ANCH = None


def main():
    global _ANCH
    pay = S.load_payload(ROOT)
    _ANCH = S.anchors_cached(ROOT, pay)

    for bank in BANKS:
        d = os.path.join(ROOT, bank)
        if os.path.isdir(d + "/save"):
            d = d + "/save"
        if not os.path.isdir(d):
            continue
        snaps = read_bank(d)
        if not snaps:
            continue
        print(f"=== bank {bank}: {len(snaps)} slots ===")
        stars = star_table(snaps[0][3])
        print(f"star records anchored: {len(stars)}")
        # per-slot state series
        series = {}
        for fname, turn, ships, mem in snaps:
            for s in ships:
                series.setdefault(s["slot"], []).append(
                    (turn, s["state"], s["xyz"], s["handle"], s["w8"], s["wc"],
                     fname))
        n5 = sum(1 for v in series.values() for t in v if t[1] == 5)
        print(f"state-5 ship-rows: {n5}; state-4 rows: "
              f"{sum(1 for v in series.values() for t in v if t[1] == 4)}")
        for slot, rows in sorted(series.items()):
            states = [t[1] for t in rows]
            if 5 not in states:
                continue
            print(f"\n-- slot {slot} owner {rows[0][0] and ''}turns "
                  f"{rows[0][0]}..{rows[-1][0]} states {states}")
            prev = None
            for (turn, st, xyz, h, w8, wc, fname) in rows:
                li = lane_info(snaps[0][3] if False else
                               next(m for f, t2, s2, m in snaps if f == fname),
                               h) if h else None
                info = ""
                if li:
                    (ab, bb, ca, cb) = li
                    na = stars.get(ab, (f"?0x{ab:x}", None))
                    nb = stars.get(bb, (f"?0x{bb:x}", None))
                    neg = all(abs(ca[i] + cb[i]) < 1e-3 for i in range(3))
                    mag = math.sqrt(sum(v * v for v in ca))
                    dAB = None
                    if na[1] and nb[1]:
                        dAB = math.sqrt(sum((na[1][i] - nb[1][i]) ** 2
                                            for i in range(3)))
                    info = (f" laneA={na[0]} laneB={nb[0]} "
                            f"|A-B|={dAB if dAB is None else round(dAB, 1)} "
                            f"|cachedA|={mag:.1f} neg={neg}")
                step = float(w8 + wc)
                d = "" if prev is None else f" dx={xyz[0] - prev:.4f}"
                print(f"   t{turn} {fname} st{st} xyz=({xyz[0]:.4f},"
                      f"{xyz[1]:.1f},{xyz[2]:.1f}) step0={step:.4f}{d}{info}")
                prev = xyz[0] if st == 5 else None
        break  # first bank with state-5 rows is enough for W1; rerun per-bank


if __name__ == "__main__":
    main()
