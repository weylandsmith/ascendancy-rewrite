#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tPLN24_dig_offer.py — D43 item 4 measurement (tPLN2-4).

CLAIM UNDER TEST (static read of checker FUN_0003830c, work/r331_disasm.txt):
  RULE C  0x384db: guard `cmp dl,0x1e / ja 0x38519` — items > 30 SKIP the
          surface/orbital XOR. Dig (38) is NOT forced orbital by rule C.
  RULE D  0x38519: veto iff (cell byte0 & 8) != (item == 0x26). The cell byte
          read is [planet+0x10]+0x88 + slot*4 — the SAME slot array for
          surface AND ring slots (ring = slots [surf, surf+10)).
M1 ring-slot byte0 census: if ring slots hold a nonzero class, rule D vetoes
   EVERY ring slot for dig -> dig is SURFACE-ONLY by the checker, and legal
   ONLY on a ruins cell. That is the vendor law the user saw broken.
M2 any item-38 record observed, and on which slot (surface vs ring).
M3 ds:0x73e3c / 0x73e3e loader counts in saves (record only).
Read-only over banked saves. JSON summary on stdout.
"""
import glob, os, struct, sys, zipfile, collections, json

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_sav_scan import build_anchors, find_base
import r1_income_law as IL

IMG = 0x1BF450

def main():
    needle = open("work/ascend_payload.bin", "rb").read()
    anch = build_anchors(needle)
    runs = sorted(glob.glob("work/r1/r1deep-*")) + \
           sorted(glob.glob("work/r1/bank-play-*")) + \
           sorted(glob.glob("work/r1/bank-t*")) + \
           ["work/r1/t340-shieldc-20261108-014705"]
    ring_b0 = collections.Counter()
    surf_b0 = collections.Counter()
    dig_slots = []
    nsaves = 0
    hwc = collections.Counter()
    hwe = collections.Counter()
    ruins_planets = 0
    owned_planets = 0
    for run in runs:
        paths = sorted(glob.glob(os.path.join(run, "save", "*.sav"))) + \
                sorted(glob.glob(os.path.join(run, "ring-final", "*.sav")))
        if not paths:
            continue
        step = max(1, len(paths) // 3)
        for p in paths[::step][:3]:
            try:
                m = zipfile.ZipFile(p).read("Memory")
            except Exception:
                continue
            votes, _ = find_base(m, anch)
            if not votes:
                continue
            base = votes.most_common(1)[0][0]
            recs = IL.find_records(m)
            if not recs or len(recs) < 100:
                continue
            nsaves += 1
            try:
                # ds-seg addr -> image addr: +0x82BB0 (obj1 data segment,
                # OQ-011; the tSYS2SUN double-offset trap); member = image +
                # base (STATE pointer law: member = B + 0x82BB0 + X).
                hwc[struct.unpack_from("<H", m,
                                       0x73e3c + 0x82BB0 + base)[0]] += 1
                hwe[struct.unpack_from("<H", m,
                                       0x73e3e + 0x82BB0 + base)[0]] += 1
            except Exception:
                pass
            for (base, surf, cap, arr) in recs:
                owner = m[base + 0x57]
                if owner == 0xFF:
                    continue
                owned_planets += 1
                has_ruin = False
                for s in range(min(cap, surf + 10)):
                    b0 = m[arr + s*4]
                    if s < surf:
                        surf_b0[b0] += 1
                        if b0 & 8:
                            has_ruin = True
                    else:
                        ring_b0[b0] += 1
                    item = m[arr + s*4 + 1]
                    if item == 38:
                        dig_slots.append([os.path.relpath(p), s, b0,
                                          s < surf])
                if has_ruin:
                    ruins_planets += 1
    print(json.dumps({
        "saves": nsaves, "owned_planets": owned_planets,
        "planets_with_ruin_cell": ruins_planets,
        "ds_73e3c": dict(hwc), "ds_73e3e": dict(hwe),
        "surface_byte0_hist": {str(k): v for k, v in sorted(surf_b0.items())},
        "ring_byte0_hist": {str(k): v for k, v in sorted(ring_b0.items())},
        "dig_records_total": len(dig_slots),
        "dig_records_sample": dig_slots[:20],
    }, indent=1))

if __name__ == "__main__":
    main()
