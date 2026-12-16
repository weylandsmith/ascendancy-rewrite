#!/usr/bin/env python3
"""t631-SHIPLISTALIGN-B4: does any save witness the PLANLIST widget with the
msg-51 install applied, and is the ctor default painter 0x32498?

B3 read the live PLANLIST widget (registry record 0xfe689c, rect
120,120,520,420, +0xc5=0xf2 / +0xc6=0 exactly as the TYPE-10 ctor writes at
0x32589/0x32596/0x3259f) and found +0x8fa = 0x32498 and +0x8c9 (pitch) = 14 —
i.e. the CTOR DEFAULT, not the msg-51 install's 0x3a8fc / pitch 75. Either the
fill handler never ran in these saves, or the object the fill handler writes
(aug 0x56d1c lookup of pool string 0x1e90) is not the object the registry
lists. This probe decides between those:

 (A) verify the ctor default decode: the ctor's install site 0x32613 is in the
     +0x14bb0 class, so its LIVE edx must be 0x1f6a48 = P0 + 0x32498. If the
     live widget's +0x8fa equals that, the widget is in ctor-default state.
 (B) enumerate EVERY TYPE-10 widget in each save (ctor signature +0xc4=0x31
     +0xc5=0xf2 +0xc6=00, aligned) and print (name via the magic record at
     +0xb0, pitch +0x8c9, decoded +0x8fa). If ANY widget shows pitch 75 with
     +0x8fa = P0+0x3a8fc, the install is witnessed and the 0x3a8fc reading is
     confirmed from a second, independent direction. If NONE does, the install
     state exists in no save and the install-site reading stands alone.
"""
import os
import struct
import sys
import zipfile
from collections import Counter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_sav_scan as SS  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAY = os.path.join(ROOT, "work", "ascend_restored.bin")
MAGIC = struct.pack("<I", 0x12345678)
SIG = bytes([0x31, 0xf2, 0x00])
CTOR_SITE = 0x32612          # `mov edx, imm32` (file imm 0x1d8e8)


def main():
    pay = open(PAY, "rb").read()
    anch = SS.build_anchors(pay)
    tally = Counter()
    for path in sys.argv[1:]:
        mem = zipfile.ZipFile(path).read("Memory")
        votes, _ = SS.find_base(mem, anch)
        if not votes:
            continue
        B, nv = votes.most_common(1)[0]
        P0 = B - 0x88
        ctor_imm = struct.unpack_from("<I", mem, B + CTOR_SITE + 1)[0]
        print(f"== {os.path.basename(path)} B={B:#x} P0={P0:#x} "
              f"ctor-imm-live={ctor_imm:#x} decodes={ctor_imm - P0:#x}")
        hits, s = [], 0
        while True:
            o = mem.find(SIG, s)
            if o < 0:
                break
            if o % 4 == 0 and o >= 0xc4:
                hits.append(o - 0xc4)
            s = o + 1
        for bse in hits:
            if bse + 0x8fd > len(mem):
                continue
            nm = None
            for off in (0xb0, -0xb0):
                a = bse + off
                if 0 <= a <= len(mem) - 0x40 and mem[a:a + 4] == MAGIC:
                    nm = mem[a + 0x20:a + 0x60].split(b"\0")[0].decode(
                        "cp437", "replace")
                    break
            pitch = struct.unpack_from("<H", mem, bse + 0x8c9)[0]
            cb = struct.unpack_from("<I", mem, bse + 0x8fa)[0]
            d = cb - P0
            if nm is None and pitch == 0:
                continue
            tally[(nm, pitch, d)] += 1
            if pitch != 0 or nm:
                print(f"   widget base={bse:#x} name={nm!r} pitch={pitch} "
                      f"cb={cb:#x} d={d:#x}")
    print("\nTALLY (name, pitch, decoded +0x8fa): count")
    for k, n in tally.most_common(40):
        print("  ", k, n)


if __name__ == "__main__":
    main()
