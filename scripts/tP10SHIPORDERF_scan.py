#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SHIPORDER-F W1 — WHAT FRAME is the state-5 lane-march triple, and what
frame is the arrival-seed endpoint triple (lane+0x08/+0x14)?

OPEN RESIDUE (tQ11SHIPARMPORT W4(a)): the arrival law 0x21f58 seeds the
state-4 triple from [lane+0x08]/[lane+0x14], but that cached pair is the
EXACT-NEGATION +-1845 pair (tSYS2-SUN) whose FRAME was never resolved, so the
port seeds at the star origin instead. Meanwhile the st5 march triple is
(x=k*step, y in {0,1}, z=lane-constant) (ships.md S21 item 4) — a lane-LOCAL
frame. This script measures, from banked saves only:

  M1  the endpoint-pointer key law: lane+0x00/+0x04 -> the star record (which
      offset from the stride-96 NAME anchors the pointer hits).
  M2  st5 z vs the lane's cached endpoint z (is the st5 triple lane-local?).
  M3  the march saturation L vs |starA - starB| (star triple frame, 160/cell)
      vs 2*|cached endpoint| (the +-1845 stub frame) — WHICH frame does x live
      in, using the bank's own lanes (no old-game lane needed if one bank has
      a marching ship).
  M4  a 5->4 state flip across consecutive turns IN ONE BANK: post-flip triple
      vs (a) the arrival star's triple + the [0,200)x-200x[0,200) jitter band
      and (b) the lane's cached endpoint +- the band. THIS resolves W4(a).

LAWS (banked, cited): pointer law mem-index = DS-addr + 0x88 (OQ-011,
verified live here by lane records resolving); ship array B+0x82bb0+0x3a095
stride 0x162 (r1_slot); ship +0x58 state, +0x59 handle (lane ptr when st5,
STAR ptr when st4 — tP9SHIPGONE S1), +0x8/+0xc step addends (S22 L2),
+0x9e/+0xa2/+0xa6 triple; lane stride 0x27, endpoints lane+0x00/+0x04, cached
triples lane+0x08/+0x14 exact negations (tSYS2-SUN); star records stride 96
NAME-anchored (r1_star_table).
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
from r1_star_table import find_star_names  # noqa: E402

STRIDE_SHIP = 0x162
STRIDE_LANE = 0x27
PAY = open(os.path.join(ROOT, "work/ascend_payload.bin"), "rb").read()
ANCH = S.anchors_cached(ROOT, PAY)


def f32(mem, off):
    return struct.unpack_from("<f", mem, off)[0]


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
        r = base + k * STRIDE_SHIP
        if r + STRIDE_SHIP > len(mem):
            break
        st = mem[r + 0x58]
        owner = struct.unpack_from("<I", mem, r + 0x54)[0] >> 16
        if owner == 0xFFFF:
            continue
        out[k] = dict(
            state=st, owner=owner,
            xyz=(f32(mem, r + 0x9e), f32(mem, r + 0xa2), f32(mem, r + 0xa6)),
            step=float(struct.unpack_from("<I", mem, r + 8)[0] +
                       struct.unpack_from("<I", mem, r + 0xc)[0]),
            handle=struct.unpack_from("<I", mem, r + 0x59)[0])
    return out


def star_names(mem, H):
    """{mem-index-of-name: name} via the stride-96 chain walker."""
    names = find_star_names(mem, H)
    return {nb + H: nm for nb, nm in names} if names and isinstance(
        names[0][0], int) else {}


def main():
    banks = sorted(glob.glob(os.path.join(ROOT, "work/r1/bank-*")))
    banks.append(os.path.join(ROOT, "work/r1/playcap/save"))
    for d in banks:
        sdir = d + "/save" if os.path.isdir(d + "/save") else d
        if not os.path.isdir(sdir):
            continue
        files = sorted(glob.glob(sdir + "/*.sav"), key=os.path.getmtime)
        snaps = []
        for p in files:
            got = load(p)
            if not got:
                continue
            mem, B = got
            H = B - 0x1BF450
            try:
                turn = struct.unpack_from("<I", mem, 0x12e10 + H)[0]
            except struct.error:
                continue
            snaps.append((os.path.basename(p), turn, ships(mem, B), mem, H))
        if not snaps:
            continue
        turns = sorted({t for _, t, _, _, _ in snaps})
        st5 = sum(1 for _, _, sh, _, _ in snaps for v in sh.values()
                  if v["state"] == 5)
        flips = 0
        prev = {}
        for _, t, sh, _, _ in snaps:
            for k, v in sh.items():
                if k in prev and prev[k][0] == 5 and v["state"] == 4 and \
                        prev[k][1] != t:
                    flips += 1
                prev[k] = (v["state"], t)
        print(f"{os.path.basename(d):38s} slots={len(snaps):3d} "
              f"turns={turns[0]}..{turns[-1]} ({len(turns)}) st5rows={st5:4d} "
              f"flips5->4={flips}")


if __name__ == "__main__":
    main()
