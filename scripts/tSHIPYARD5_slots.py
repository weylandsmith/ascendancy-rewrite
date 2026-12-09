#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSHIPYARD-5 DO-FIRST (1): the DESIGN RECORD in banked saves.

Question the port needs answered before it serialises anything:
  (a) does the vendor PERSIST the design record (slot bytes at rec+0xab..)
      with the ship, i.e. do live saves carry non-0xff slots?
  (b) do the stride-7 slots hold anything in bytes +1..+6 (the OQ-019
      per-slot-stats seam), or is byte 0 the only live byte?
  (c) is the stride 7 or 9?  tSHIPYARD-3 F2 disassembly says the writers use
      `lea edx,[ebx*8]; sub edx,ebx` == *7 (0x496a3/0x496c3/0x496e7).
      ships.md S18 says stride 7.  A census of which stride makes the
      cap/filled invariant hold across the corpus settles it from DATA.

Locator (r1_t101 anchor, reused verbatim from scripts/r1_t184_inv_law.py):
  guest linear = B + 0x82bb0 + intra, B located by the unique
  b"\\x1e\\x00Factory" anchor. Item/ship table: base intra 0x3a095, stride
  0x162, count = hi16 of dword at intra 0x43489 clamped 0x6b, owned rows are
  those with byte3 of dword[+0x54] < 20.  Record fields (ships.md S18):
  slot ring rec+0xab (25 slots), cap dword rec+0x15a, filled dword rec+0x15e,
  hull class = byte3 of dword[rec+0xa7].

Exit 0 = corpus readable and (a)+(b) answered; 2 = harness broken.
"""
import struct, os, sys, zipfile, re, collections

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
    n_ok = 0
    n_rows = 0
    # (b) byte-population census over the stride-7 slot ring
    byte_hist = [collections.Counter() for _ in range(7)]
    nonzero_slots = 0          # slots with byte0 != 0xff
    slots_hi_nonzero = 0       # slots whose +1..+6 are not all zero
    hi_examples = []
    # (c) stride evidence: filled == count(byte0 != 0xff over 0..cap) per row
    inv7_ok = inv7_bad = 0
    inv7_incl_cap_ok = inv7_incl_bad = 0
    cap_hist = collections.Counter()
    filled_hist = collections.Counter()
    # which slot indices are occupied (does anything live past the cap?)
    occ_idx = collections.Counter()
    # per-save: does the row set look persisted (non-trivial designs)?
    saves_with_design = 0
    design_hist = collections.Counter()
    distinct_records = collections.Counter()

    for p in saves():
        try:
            m = zipfile.ZipFile(p).read("Memory")
        except Exception:
            continue
        hits = {mo.start() - (OBJ1 + ANCHOR_INTRA)
                for mo in re.finditer(rb"\x1e\x00Factory", m)}
        if len(hits) != 1:
            continue
        B = hits.pop()
        g = lambda X: B + OBJ1 + X
        try:
            n = struct.unpack_from("<I", m, g(COUNT_INTRA))[0] >> 16
        except Exception:
            continue
        n = min(n, 0x6b)
        save_has_design = False
        try:
            for k in range(n):
                r = g(TAB_INTRA) + k * TAB_STRIDE
                own = struct.unpack_from("<I", m, r + 0x54)[0] >> 16
                if own >= 20:
                    continue
                n_rows += 1
                cap = struct.unpack_from("<I", m, r + 0x15a)[0]
                filled = struct.unpack_from("<I", m, r + 0x15e)[0]
                cap_hist[cap] += 1
                filled_hist[filled] += 1
                base = r + 0xab
                slots = [m[base + 7 * i + j] for i in range(SLOTS)
                         for j in range(7)]
                for i in range(SLOTS):
                    b0 = slots[7 * i]
                    hi = slots[7 * i + 1:7 * i + 7]
                    for j in range(7):
                        byte_hist[j][slots[7 * i + j]] += 1
                    if b0 != 0xff:
                        nonzero_slots += 1
                        occ_idx[i] += 1
                        save_has_design = True
                        if any(hi):
                            slots_hi_nonzero += 1
                            if len(hi_examples) < 12:
                                hi_examples.append(
                                    (os.path.basename(p), k, i, b0,
                                     [hex(x) for x in hi]))
                occ_lt_cap = sum(1 for i in range(cap)
                                 if slots[7 * i] != 0xff)
                occ_incl = sum(1 for i in range(cap + 1)
                               if i < SLOTS and slots[7 * i] != 0xff)
                if occ_lt_cap == filled:
                    inv7_ok += 1
                else:
                    inv7_bad += 1
                if occ_incl == filled:
                    inv7_incl_cap_ok += 1
                else:
                    inv7_incl_bad += 1
                sig = tuple(slots[7 * i] for i in range(SLOTS))
                distinct_records[sig] += 1
        except Exception:
            continue
        n_ok += 1
        if save_has_design:
            saves_with_design += 1

    print(f"saves readable: {n_ok}   owned design rows: {n_rows}")
    if n_ok < 5:
        return 2
    print(f"saves carrying >=1 occupied slot: {saves_with_design}/{n_ok}")
    print(f"occupied slots (byte0 != 0xff): {nonzero_slots}  "
          f"of {n_rows * SLOTS} slots read")
    print(f"occupied slots whose bytes +1..+6 are NOT all zero: "
          f"{slots_hi_nonzero}")
    if hi_examples:
        print("  examples (save, row, slot, byte0, [+1..+6]):")
        for e in hi_examples:
            print("   ", e)
    print("\nPER-BYTE-POSITION VALUE HISTOGRAM (stride 7, 25 slots, all rows)")
    for j in range(7):
        top = byte_hist[j].most_common(6)
        tot = sum(byte_hist[j].values())
        print(f"  slot byte +{j}: total {tot} top: " +
              ", ".join(f"{hex(v)}x{c}" for v, c in top))
    print("\nOCCUPIED SLOT INDEX DISTRIBUTION (is anything past the cap?):")
    print("  ", dict(sorted(occ_idx.items())))
    print("\nCAP histogram:", dict(sorted(cap_hist.items())))
    print("FILLED histogram:", dict(sorted(filled_hist.items())))
    print(f"\nSTRIDE-7 INVARIANT filled == count(byte0!=ff over 0..cap-1): "
          f"OK {inv7_ok} BAD {inv7_bad}")
    print(f"STRIDE-7 INVARIANT (cap INCLUSIVE, the phantom-slot law): "
          f"OK {inv7_incl_cap_ok} BAD {inv7_incl_bad}")
    print(f"\ndistinct 25-slot byte0 signatures across corpus: "
          f"{len(distinct_records)}")
    print("top 5 signatures (byte0 of each slot):")
    for sig, c in distinct_records.most_common(5):
        print(f"  x{c}: {[hex(x) for x in sig]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
