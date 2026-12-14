#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tFIXUPAUDIT C2 — the t315/t317 FLEETWND gate byte 0x600058 read at the
CORRECT member offset, plus the FLEETWND rec fields.

The claim under audit (docs/re/_wip_t315.md:160, docs/OPEN-QUESTIONS.md:1172):
  "gate byte [rec+0x58] = 0x600058 == 0 and datum 0x600059..0x60005c == 0 in
   212/212 saves"  — the honest negative that keeps OQ-019's live edge open.

scripts/r317_gate_probe.py reads it as `mem[0x600058]` with NO base
correction (GATE = 0x600058 indexed straight into the Memory member). Per
F0 (scripts/tFIXUPAUDIT_calib.py, positive controls turn/race/star):
    member(guest) = guest + 136  (0x88)
so that probe reads guest 0x5FFF70, i.e. 136 bytes BELOW its stated target —
the same error class as N2. 0x600000 is a HEAP address (obj1's guest span is
[0x2c4bb0, 0x2cecb0) per the OQ-011 pointer law), so it carries no static base
of its own; only the +0x88 member skew applies.

This script reads the gate under BOTH spellings and reports which one lands on
a plausible FLEETWND record, using a CONTENT check rather than a rule: the
FLEETWND magic rec is located by its NAME bytes plus the magic u32 0x12345678
at rec+0 (t313/t315 law), and the gate byte is documented as rec+0x58.

Usage: tFIXUPAUDIT_gate.py SAVE.SAV [more ...]
"""
import os
import re
import struct
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_sav_scan as SS  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAY = os.path.join(ROOT, "work", "ascend_restored.bin")
SKEW = 0x88                      # member = guest + 136 (F0, measured)
GUEST_GATE = 0x600058            # t315's stated gate datum address (guest)
GUEST_FLEET_REC = 0xfe7a90       # t315/t316's FLEETWND magic rec (guest)


def main():
    pay = open(PAY, "rb").read()
    anch = SS.build_anchors(pay)
    tally = {}
    for path in sys.argv[1:]:
        mem = zipfile.ZipFile(path).read("Memory")
        votes, _ = SS.find_base(mem, anch)
        if not votes:
            print(f"{os.path.basename(path)}: NO BASE VOTE")
            continue
        B, nv = votes.most_common(1)[0]
        if nv < 5:
            print(f"{os.path.basename(path)}: weak vote {nv}")
            continue

        def u8(a):
            return mem[a] if 0 <= a < len(mem) else None

        def u32(a):
            return struct.unpack_from("<I", mem, a)[0] \
                if 0 <= a <= len(mem) - 4 else None

        # locate FLEETWND's magic rec by CONTENT (name bytes + magic back-walk)
        recs = set()
        for m in re.finditer(re.escape(b"FLEETWND"), mem):
            h = m.start()
            for back in range(0, 0x40):
                if h - back >= 0 and u32(h - back) == 0x12345678:
                    recs.add(h - back)
                    break
        rec = sorted(recs)[0] if recs else None
        g_raw = u8(GUEST_GATE)
        g_fix = u8(GUEST_GATE + SKEW)
        rec_gate_raw = u8(GUEST_FLEET_REC + 0x58)
        rec_gate_fix = u8(GUEST_FLEET_REC + SKEW + 0x58)
        at_rec = u8(rec + 0x58) if rec else None
        delta = (rec - GUEST_FLEET_REC) if rec else None
        print(f"{os.path.basename(path)} B={B:#x}")
        print(f"  gate as-written mem[0x{GUEST_GATE:x}] = {g_raw} "
              f"datum={mem[GUEST_GATE+1:GUEST_GATE+5].hex()}")
        print(f"  gate +0x88      mem[0x{GUEST_GATE+SKEW:x}] = {g_fix} "
              f"datum={mem[GUEST_GATE+SKEW+1:GUEST_GATE+SKEW+5].hex()}")
        print(f"  FLEETWND rec by content: member={rec and hex(rec)} "
              f"(guest {rec and hex(rec - SKEW)}; delta vs t315's "
              f"0x{GUEST_FLEET_REC:x} = {delta})")
        print(f"  rec+0x58 (content-anchored) = {at_rec}")
        print(f"  t315-const rec+0x58: raw={rec_gate_raw} +0x88={rec_gate_fix}")
        tally["g_raw_zero"] = tally.get("g_raw_zero", 0) + (g_raw == 0)
        tally["g_fix_zero"] = tally.get("g_fix_zero", 0) + (g_fix == 0)
        tally.setdefault("g_fix_vals", {}).setdefault(g_fix, 0)
        tally["g_fix_vals"][g_fix] += 1
        tally["rec_found"] = tally.get("rec_found", 0) + (rec is not None)
        tally["rec58_zero"] = tally.get("rec58_zero", 0) + (at_rec == 0)
        tally.setdefault("rec_deltas", set()).add(delta)
        tally["n"] = tally.get("n", 0) + 1
    n = tally.get("n", 0)
    print(f"\n== SUMMARY over {n} saves ==")
    print(f"  gate as-written (guest addr, no skew) == 0 : "
          f"{tally.get('g_raw_zero',0)}/{n}")
    print(f"  gate at +0x88 (correct member) == 0        : "
          f"{tally.get('g_fix_zero',0)}/{n}  values={tally.get('g_fix_vals')}")
    print(f"  FLEETWND rec found by content              : "
          f"{tally.get('rec_found',0)}/{n}; member-vs-guest deltas="
          f"{sorted(x for x in tally.get('rec_deltas', set()) if x is not None)[:5]}")
    print(f"  content-anchored rec+0x58 == 0             : "
          f"{tally.get('rec58_zero',0)}/{n}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
