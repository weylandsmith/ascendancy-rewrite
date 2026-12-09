#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSHIPYARD-5b: the 230 rows where the STRICT stride-7 filled invariant fails.

tSHIPYARD5_slots.py printed two counts for the same invariant:
  filled == count(byte0 != 0xff over slots 0..cap-1)   -> OK 70580 BAD 230
  filled == count(byte0 != 0xff over slots 0..cap)     -> OK 70810 BAD 0
so the 230 exceptions are rows with an OCCUPIED SLOT AT INDEX == cap, and the
cap-inclusive count is what the vendor's own `filled` field tracks. This script
decides WHICH reading is the law, because the two differ in a way the port
cares about: strict means cap is a slot COUNT, inclusive means cap is a max
INDEX and a hull can legally carry cap+1 modules.

Prints, for the exception rows only: cap, filled, strict count, the gizmo id at
slot index == cap, the hull class, and whether anything sits at cap+1. Then the
same summary bucketed by cap so a systematic off-by-one separates from a
redesign-sweep leftover.
"""
import os, re, sys, zipfile, struct, collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = os.path.join(ROOT, "work/r1")
OBJ1 = 0x82bb0
ANCHOR_INTRA = 0x73e40 + 8
TAB_INTRA = 0x3a095
TAB_STRIDE = 0x162
COUNT_INTRA = 0x43489
SLOTS = 25


def saves():
    out = []
    for dp, dn, fn in os.walk(BASE):
        if os.path.basename(dp) in ("save", "ck"):
            for f in sorted(fn):
                if f.endswith(".sav"):
                    out.append(os.path.join(dp, f))
    return out


def main():
    rows = 0
    bad = 0
    by_cap = collections.Counter()          # cap -> exception count
    by_capfilled = collections.Counter()    # (cap, filled, strict) -> count
    gizmo_at_cap = collections.Counter()    # gizmo id sitting at index == cap
    past_cap = collections.Counter()        # occupied indices beyond cap
    hull_at_cap = collections.Counter()
    charge_at_cap = collections.Counter()
    sample = []
    for p in saves():
        try:
            m = zipfile.ZipFile(p).read("Memory")
        except Exception:
            continue
        hits = {mo.start() - (OBJ1 + ANCHOR_INTRA)
                for mo in re.finditer(rb"\x1e\x00Factory", m)}
        if len(hits) != 1:          # same unique-anchor guard as tSHIPYARD5_slots
            continue
        B = hits.pop()
        g = lambda X: B + OBJ1 + X
        try:
            cnt = struct.unpack_from("<I", m, g(COUNT_INTRA))[0] >> 16
        except Exception:
            continue
        cnt = min(cnt, 0x6B)
        for k in range(cnt):
            r = g(TAB_INTRA) + k * TAB_STRIDE
            try:
                # OWNERSHIP IS THE HI HALF of dword[+0x54] (the same filter
                # tSHIPYARD5_slots.py uses); byte3 is the HULL CLASS.
                if (struct.unpack_from("<I", m, r + 0x54)[0] >> 16) >= 20:
                    continue
                cap = struct.unpack_from("<I", m, r + 0x15a)[0]
                filled = struct.unpack_from("<I", m, r + 0x15e)[0]
                hull = (struct.unpack_from("<I", m, r + 0xa7)[0] >> 24) & 0xFF
            except Exception:
                continue
            rows += 1
            if cap > SLOTS:
                continue
            base = r + 0xab
            occ_lt = sum(1 for k in range(cap)
                         if m[base + 7 * k] != 0xFF)
            if occ_lt == filled:
                continue
            bad += 1
            by_cap[cap] += 1
            by_capfilled[(cap, filled, occ_lt)] += 1
            hull_at_cap[hull] += 1
            if cap < SLOTS:
                gizmo_at_cap[m[base + 7 * cap]] += 1
                ch = struct.unpack_from("<I", m, base + 7 * cap + 3)[0]
                charge_at_cap[ch] += 1
            for k in range(cap + 1, SLOTS):
                if m[base + 7 * k] != 0xFF:
                    past_cap[k - cap] += 1
            if len(sample) < 8:
                sample.append((os.path.basename(p), cap, filled, occ_lt, hull,
                               m[base + 7 * cap],
                               struct.unpack_from("<I", m,
                                                  base + 7 * cap + 3)[0]))
    print(f"owned rows read: {rows}   strict-invariant exceptions: {bad}")
    print(f"\ncap of the exception rows: {dict(sorted(by_cap.items()))}")
    print(f"hull class of the exception rows: {dict(sorted(hull_at_cap.items()))}")
    print(f"\n(cap, filled, strict_count) -> rows:")
    for k, c in sorted(by_capfilled.items(), key=lambda x: -x[1])[:14]:
        print(f"   cap={k[0]:3d} filled={k[1]:3d} strict={k[2]:3d}  x{c}")
    print(f"\ngizmo id AT slot index == cap: "
          f"{dict(sorted(gizmo_at_cap.items(), key=lambda x: -x[1])[:10])}")
    print(f"charge dword at that slot: "
          f"{dict(sorted(charge_at_cap.items(), key=lambda x: -x[1])[:6])}")
    print(f"occupied slots FURTHER out (offset past cap): {dict(sorted(past_cap.items()))}")
    print("\nsamples (save, cap, filled, strict, hull, gizmo@cap, charge@cap):")
    for s in sample:
        print("   ", s)
    return 0


if __name__ == "__main__":
    sys.exit(main())
