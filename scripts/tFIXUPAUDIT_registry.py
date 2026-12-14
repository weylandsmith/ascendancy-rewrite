#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tFIXUPAUDIT C1 — re-read the t316 WINDOW REGISTRY at the CORRECT address.

Why this script exists. tSTYLEBLOCK (2026-12-13) established that static
immediates to data are INTRA-OBJECT offsets the loader fixes up at load
(guest = P0 + obj-file-base + imm; obj1 base 0x82bb0, so guest = 0x242000+imm
for this build). The tree's mainstream census scripts (r1_slot.OFF,
r205_table_identity, r319_gate_read) already add that base:
    member(static offset X) = B + 0x82bb0 + X          [CONVENTION A - correct]
Two other addressing habits are WRONG and both were used to make "reads zero
in N/N saves" claims:
    (N1) mem[B + X]                  — the raw immediate as a member offset
                                       (DOS low area; calibration prints
                                       turn=13042354 for this, garbage)
    (N2) mem[<runtime pointer value>] — dereferencing a fixed-up GUEST value as
                                       a member offset. Since
                                       guest(X) = member(X) - 0x88, this reads
                                       136 bytes BELOW the intended target.
C0 (scripts/tFIXUPAUDIT_calib.py) settles which is which with positive
controls (turn/race/star counters) and proves the 0x88 skew by content.

TARGET OF THIS SCRIPT: the claim in docs/re/_wip_t316.md S4/S5 that "the
registry TABLE (obj 0x2bc35c area) reads zero in 685/685 saves" — the honest
negative that keeps OQ-019 open. The scripts that made it are mis-addressed:
  scripts/r316_registry_dump.py  REG = B + 0x7a35c           -> N1
  scripts/r316_registry_probe.py obj = patched imm (GUEST) then mem[obj+...]  -> N2
Both were verified to contain neither 0x82bb0 nor an 0x88 correction (grep).

Laws used (cited):
- core object static offset 0x7a35c (the `mov $0x7a35c,%eax` imm at file
  0x33397); patched value 0x2bc35c = 0x242000 + 0x7a35c (r316 S3) => obj1 base.
- registry layout (r316 S1, objdump-verbatim): stride 12, entry+4 = window
  magic-rec pointer, valid iff != 0, count at [obj+0x3000] (loop bound <=0x400),
  name at [rec+0x20], magic u32 0x12345678 at rec+0.
- STATSHIPLST's slot id = rec+0x63 == 95 (t316 S4, addressing-independent:
  found by magic-back-walk from the string hits).

Prints, per save, the registry under BOTH conventions so the flip is visible:
count, mode4226, valid-entry count, and the slot-95 window name; plus the
0x88-skew discriminator (does an entry value V point to a magic rec at member
V, or at V+0x88?).

Usage: tFIXUPAUDIT_registry.py SAVE.SAV [more.sav ...]
Exit 0 = census produced (does NOT assert a verdict).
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
OFF = 0x82bb0            # obj1 payload-file base (OQ-011 pointer law)
OBJ = 0x7a35c            # static offset of the window-registry object
MAGIC = struct.pack("<I", 0x12345678)
STATSHIPLST_SLOT = 95    # t316 S4: rec+0x63 == 0x5f in 685/685


def name_at(mem, a):
    if a < 0 or a + 32 > len(mem):
        return "<oob>"
    if struct.unpack_from("<I", mem, a)[0] != 0x12345678:
        return None
    return mem[a + 0x20:a + 0x20 + 32].split(b"\0")[0].decode("cp437", "replace")


def main():
    pay = open(PAY, "rb").read()
    anch = SS.build_anchors(pay)
    tally = {"A_valid": 0, "A95_named": 0, "A_count0": 0,
             "N1_valid": 0, "N1_count0": 0, "N2_valid": 0, "N2_count0": 0,
             "skew_at_V": 0, "skew_at_V88": 0, "n": 0}
    names_seen = {}
    for path in sys.argv[1:]:
        try:
            mem = zipfile.ZipFile(path).read("Memory")
        except Exception as e:                       # noqa: BLE001
            print(f"{os.path.basename(path)}: UNREADABLE {e}")
            continue
        votes, _ = SS.find_base(mem, anch)
        if not votes:
            print(f"{os.path.basename(path)}: NO BASE VOTE")
            continue
        B, nv = votes.most_common(1)[0]
        if nv < 5:
            print(f"{os.path.basename(path)}: weak base vote {nv}")
            continue
        tally["n"] += 1

        def census(base, label):
            def u32(a):
                return struct.unpack_from("<I", mem, a)[0] \
                    if 0 <= a <= len(mem) - 4 else 0
            # t316 S1 cites the loop bound as u32 [obj+0x3000] <= 0x400. Measured
            # here (F3): the u32 there is 0x0002_007C in saves whose valid-entry
            # count is 124 = 0x7C, so the COUNT FIELD IS THE LOW u16 and the high
            # u16 is a separate field. Read u16; report both halves.
            count = struct.unpack_from("<H", mem, base + 0x3000)[0]
            count_hi = struct.unpack_from("<H", mem, base + 0x3002)[0]
            mode = u32(base + 0x4226)
            nvalid, named, s95 = 0, 0, None
            for i in range(min(count if count else 0, 0x400)):
                v = u32(base + i * 12 + 4)
                if v == 0:
                    continue
                nvalid += 1
                nm = name_at(mem, v) or name_at(mem, v + 0x88)
                if nm:
                    named += 1
                    names_seen[nm] = names_seen.get(nm, 0) + 1
                    if i == STATSHIPLST_SLOT:
                        s95 = nm
            print(f"  {label} base={base:#x} count={count} (hi={count_hi:#x}) "
                  f"mode4226={mode:#x} valid={nvalid} named={named} "
                  f"slot95={s95!r}")
            return count, nvalid

        cA, vA = census(B + OFF + OBJ, "A  (B+0x82bb0+0x7a35c)")
        cN1, vN1 = census(B + OBJ, "N1 (B+0x7a35c, no obj base)")
        # N2 = r316_registry_probe.py's habit: read the PATCHED immediate out
        # of the loaded code (a guest-linear value) and index the Memory member
        # with it directly. Correct member = guest + 0x88, so N2 reads 0x88 low.
        guest = struct.unpack_from("<I", mem, B + 0x33398)[0]
        cN2, vN2 = census(guest, f"N2 (guest imm {guest:#x} as member, 0x88 low)")

        tally["A_count0"] += (cA == 0)
        tally["A_valid"] += vA
        # entry pointers are GUEST-LINEAR (magic rec found at member V+0x88,
        # measured in F3), so the named check must try both spellings.
        v95 = struct.unpack_from(
            "<I", mem, B + OFF + OBJ + STATSHIPLST_SLOT * 12 + 4)[0]
        tally["A95_named"] += bool(v95 and (name_at(mem, v95)
                                            or name_at(mem, v95 + 0x88)))
        tally["N1_count0"] += (cN1 == 0)
        tally["N1_valid"] += vN1
        tally["N2_count0"] += (cN2 == 0)
        tally["N2_valid"] += vN2

        # 0x88-skew discriminator over the CORRECT convention's entries
        for i in range(min(cA if cA else 0, 0x400)):
            v = struct.unpack_from("<I", mem, B + OFF + OBJ + i * 12 + 4)[0]
            if not v:
                continue
            if name_at(mem, v):
                tally["skew_at_V"] += 1
            if name_at(mem, v + 0x88):
                tally["skew_at_V88"] += 1

    n = tally["n"] or 1
    print(f"\n== SUMMARY over {tally['n']} saves ==")
    print(f"  A  : count==0 in {tally['A_count0']}/{tally['n']}, "
          f"total valid entries {tally['A_valid']}, "
          f"save-with-named-slot95 {tally['A95_named']}/{tally['n']}")
    print(f"  N1 : count==0 in {tally['N1_count0']}/{tally['n']}, "
          f"valid {tally['N1_valid']}")
    print(f"  N2 : count==0 in {tally['N2_count0']}/{tally['n']}, "
          f"valid {tally['N2_valid']}")
    print(f"  entry-pointer magic hits at member V: {tally['skew_at_V']}, "
          f"at member V+0x88: {tally['skew_at_V88']}")
    if names_seen:
        top = sorted(names_seen.items(), key=lambda kv: -kv[1])[:20]
        print("  named window recs (name, saves): " +
              ", ".join(f"{k}={v}" for k, v in top))
    return 0


if __name__ == "__main__":
    sys.exit(main())
