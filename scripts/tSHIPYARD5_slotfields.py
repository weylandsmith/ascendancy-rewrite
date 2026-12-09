#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSHIPYARD-5 (2): WHAT THE STRIDE BYTES +1..+6 MEAN, cross-tabbed per gizmo.

Static law that motivates this census (docs/re/_wip_tSHIPYARD5.md F2):
  FUN_0004a658 upkeep walk 0x4a6b6..0x4a727 walks the ring at rec+0xab stride 7
  (`add ebx,7` at 0x4a6cf) and for each occupied slot does
      0x4a6f9  cmp dword ptr [ebx + 3], -1
      0x4a6fd  jne  <next slot>
  i.e. a module draws upkeep power ONLY when the slot's dword at +3 equals
  0xffffffff.  So the slot's +3..+6 dword is NOT padding: it is the reader's
  gate.  Byte +1 (u16 with +2) is read by nothing in the design-record family
  -- this census measures its population per gizmo id so the port can decide
  whether to store it.

Census questions, per gizmo id (slot byte 0):
  (a) how many occupied slots carry dword[+3] == 0xffffffff ("charged");
  (b) the value distribution of u16[+1] (0/1/2/3 seen in the first pass);
  (c) whether +1 and the charged flag are gizmo-correlated (a per-gizmo
      property => derived from the gizmo table, not saved state).

Locator identical to scripts/tSHIPYARD5_slots.py (r1_t101 anchor).
Exit 0 = census produced; 2 = harness broken.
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
    # per gizmo id -> {occ: int, charged: int(+3..+6 == ff ff ff ff), u16: Counter}
    per_gizmo = collections.defaultdict(
        lambda: {"occ": 0, "charged": 0, "u16": collections.Counter()})
    n_ok = 0
    charged_total = 0
    u16_values = collections.Counter()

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
        try:
            for k in range(n):
                r = g(TAB_INTRA) + k * TAB_STRIDE
                if struct.unpack_from("<I", m, r + 0x54)[0] >> 16 >= 20:
                    continue
                base = r + 0xab
                for i in range(SLOTS):
                    b0 = m[base + 7 * i]
                    if b0 == 0xff:
                        continue
                    u16 = struct.unpack_from("<H", m, base + 7 * i + 1)[0]
                    dw = struct.unpack_from("<I", m, base + 7 * i + 3)[0]
                    e = per_gizmo[b0]
                    e["occ"] += 1
                    if dw == 0xffffffff:
                        e["charged"] += 1
                        charged_total += 1
                    e["u16"][u16] += 1
                    u16_values[u16] += 1
        except Exception:
            continue
        n_ok += 1

    print(f"saves readable: {n_ok}")
    if n_ok < 5:
        return 2
    print(f"charged slots (dword[+3] == 0xffffffff): {charged_total}")
    print(f"u16[+1] value histogram over occupied slots: "
          f"{dict(sorted(u16_values.items()))}")
    print("\nPER-GIZMO (id: occupied, charged, u16[+1] hist)")
    for gid in sorted(per_gizmo):
        e = per_gizmo[gid]
        occ, ch, hist = e["occ"], e["charged"], e["u16"]
        print(f"  gizmo 0x{gid:02x}: occ={occ:7d} charged={ch:6d} "
              f"({100.0*ch/occ:5.1f}%)  u16={dict(sorted(hist.items()))}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
