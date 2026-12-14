#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tFIXUPAUDIT C0 — settle the member-offset <-> guest-address mapping.

Two conventions coexist in the tree and they differ by 136 (0x88):
  (A) r1_slot / r205 / r319 : member offset of static data offset X
      = B + 0x82bb0 + X          (B = anchor-derived member offset of payload)
  (B) tSTYLEBLOCK_fixup     : P0 = B - 136, guest(X) = P0 + 0x82bb0 + X,
      and then reads mem[guest] directly (i.e. member == guest).
Exactly one of them can be right. This script decides it with POSITIVE
CONTROLS whose true values are independently known:
  turn counter        static 0x12e10 u32  (playcap saves are t~1000+)
  race count          static 0x13b98 u16  (== 4 in the shipped scenario)
  star count          static 0x16145 u16  (~50)
  readout name pool   the runtime bytes the tSTYLEBLOCK F5/F6 read (the
                      InVoid/InShipyard pool) located by STRING SEARCH, so the
                      alignment question is answered by content, not by a rule.
Also resolves the tSTYLEBLOCK F6 alignment claim: is the 50-byte copy's target
at member B+0x82bb0+0x6978 (A) or 136 bytes lower (B)?

Usage: tFIXUPAUDIT_calib.py SAVE.SAV [more.sav ...]
Exit 0 = mapping decided.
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
OFF = 0x82bb0


def main():
    pay = open(PAY, "rb").read()
    anch = SS.build_anchors(pay)
    for path in sys.argv[1:]:
        mem = zipfile.ZipFile(path).read("Memory")
        votes, _pos = SS.find_base(mem, anch)
        if not votes:
            print(f"{path}: NO BASE VOTE")
            continue
        B, n = votes.most_common(1)[0]
        P0 = B - 136
        print(f"\n== {os.path.basename(path)} mem={len(mem)} B={B:#x} "
              f"votes={n} P0(B-136)={P0:#x}")

        # --- positive controls, both conventions -------------------------
        for label, X, fmt, size in (
                ("turn  u32 @0x12e10", 0x12e10, "<I", 4),
                ("race  u16 @0x13b98", 0x13b98, "<H", 2),
                ("stars u16 @0x16145", 0x16145, "<H", 2)):
            a = struct.unpack_from(fmt, mem, B + OFF + X)[0]
            b = struct.unpack_from(fmt, mem, B + X)[0]
            c = struct.unpack_from(fmt, mem, P0 + OFF + X)[0]
            print(f"  {label}: A(B+0x82bb0+X)={a}  naive(B+X)={b}  "
                  f"Bconv(P0+0x82bb0+X)={c}")

        # --- code-side fixup value (tSTYLEBLOCK F5 site) ----------------
        site = 0x4eb47
        runtime = struct.unpack_from("<I", mem, B + site)[0]
        print(f"  code imm @B+0x{site:x} = {runtime:#x} "
              f"(static 0x6978; +0x242000 fixup => "
              f"{'CONFIRMED' if runtime == 0x6978 + 0x242000 else 'NO'})")

        # --- locate the name pool by content ----------------------------
        # obj1 file offsets of the pool strings (tSTYLEBLOCK F6):
        for foff, tag in ((0x89528, "block 0x6978"),
                          (0x8943c, "file 0x8943c"),
                          (0x894a8, "file 0x894a8")):
            want = pay[foff:foff + 16]
            print(f"  payload@{foff:#x}[16]={want.hex()}")
        for s in (b"InShipyard", b"InStarLane", b"InShipdock"):
            hits = [m.start() for m in re.finditer(re.escape(s), mem)]
            print(f"  {s.decode():12s} member offsets {[hex(h) for h in hits[:6]]}"
                  f"{' ...' if len(hits) > 6 else ''} (n={len(hits)})")
            for h in hits[:6]:
                print(f"      {h:#x}: A-form X={h - B - OFF:#x} "
                      f"guestA={h:#x} naive-B+X={h - B:#x} "
                      f"delta_vs_A_block={h - (B + OFF + 0x6978):+d}")
        # what each convention says the 50-byte readout block is
        for nm, addr in (("A  B+0x82bb0+0x6978", B + OFF + 0x6978),
                         ("B  P0+0x82bb0+0x6978", P0 + OFF + 0x6978),
                         ("naive B+0x6978", B + 0x6978),
                         ("runtime-imm value", runtime)):
            print(f"  block[{nm}] @{addr:#x}: {mem[addr:addr+32].hex()}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
