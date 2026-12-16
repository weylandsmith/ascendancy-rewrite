#!/usr/bin/env python3
"""t631-SHIPLISTALIGN-A3d: locate the LIVE TYPE-10 widget objects and read
their row-paint callback (+0x8fa), pitch (+0x8c9), background bytes (+0xc5).

A3c established, per save (46): the PLANLIST installer immediate at payload
0x3b71e is UNPATCHED at runtime (live u32 0x8b00025d == file bytes, so edx =
0x25d4c verbatim; the fixup_sites.tsv diff at the enclosing aligned site
0x3b71c is code-divergence noise, its decoded value 0x1f81586a is not a
pointer) — while the FLEET installer immediate at payload 0x51d7c IS patched
to the guest-linear value (live 0x210160 = P0 + 0x50d10, class
image-payload). So the value the vendor installs is knowable from the static
image; what is NOT yet known is WHERE the live widget object lives (A3b's
rec-0xb0 / rec guesses were wrong: pitch read 14, cb decoded to 0x32498).

PROBE: whole-member scan for the ctor's three consecutive field bytes
+0xc4=0x31 +0xc5=0xf2 +0xc6=0x00 (TYPE-10 ctor 0x32589/0x32596/0x3259f),
aligned so that the hit is base+0xc4. For each hit report pitch u16(+0x8c9),
decoded cb u32(+0x8fa) and cb(+0x8f6), decoded cb(+0x8fe), the rect
u32(+8..+0x14), and whether a magic window record (0x12345678, name +0x20)
sits at base+0xb0 / base-0xb0. That pins the record<->object offset AND names
each widget by name, so the PLANLIST instance can be identified by NAME rather
than by a guessed offset.
"""
import os
import struct
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_sav_scan as SS  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAY = os.path.join(ROOT, "work", "ascend_restored.bin")
MAGIC = struct.pack("<I", 0x12345678)
SIG = bytes([0x31, 0xf2, 0x00])


def name_at(mem, a):
    if a < 0 or a + 0x40 > len(mem) or mem[a:a + 4] != MAGIC:
        return None
    return mem[a + 0x20:a + 0x20 + 32].split(b"\0")[0].decode("cp437", "replace")


def main():
    pay = open(PAY, "rb").read()
    anch = SS.build_anchors(pay)
    path = sys.argv[1]
    mem = zipfile.ZipFile(path).read("Memory")
    votes, _ = SS.find_base(mem, anch)
    B, nv = votes.most_common(1)[0]
    P0 = B - 0x88
    print(f"{os.path.basename(path)} B={B:#x} P0={P0:#x} len={len(mem):#x}")
    hits = []
    s = 0
    while True:
        o = mem.find(SIG, s)
        if o < 0:
            break
        if o % 4 == 0:
            hits.append(o - 0xc4)
        s = o + 1
    print(f"ctor-signature candidate widget bases: {len(hits)}")
    for bse in hits:
        def u32(off):
            return struct.unpack_from("<I", mem, bse + off)[0]
        def u16(off):
            return struct.unpack_from("<H", mem, bse + off)[0]
        pitch = u16(0x8c9)
        cb = u32(0x8fa)
        cb6 = u32(0x8f6)
        cb14 = u32(0x8fe)
        rect = struct.unpack_from("<4I", mem, bse + 8)
        dcb = cb - P0
        rec_up = name_at(mem, bse + 0xb0)
        rec_dn = name_at(mem, bse - 0xb0)
        rec_self = name_at(mem, bse)
        if not (rec_up or rec_dn or rec_self):
            continue
        print(f"base={bse:#x} rec@+0xb0={rec_up!r} rec@-0xb0={rec_dn!r} "
              f"rec@0={rec_self!r}")
        print(f"   pitch(+0x8c9)={pitch} cb(+0x8fa)={cb:#x} d={dcb:#x} "
              f"cb8f6 d={cb6-P0:#x} cb8fe d={cb14-P0:#x}")
        print(f"   rect(+8)={rect}  +0xab={u32(0xab):#x} +0xb3={u32(0xb3)} "
              f"+0xc7={u32(0xc7):#x} +0x8c7={u16(0x8c7)} +0x8cd={u16(0x8cd)}")


if __name__ == "__main__":
    main()
