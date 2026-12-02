#!/usr/bin/env python3
"""tSYSSCR-7 F7b: resolve the surface PIXEL linear address for the BPLM
watchpoint, and verify it against the MEASURED disc ramp (t338: centre
(489.5,21.5), core {15,87}, ramp pairs {82,83}..{86,87}/{113..118,119}/
{228..232,233}).

Pointer law (F5, re-verified this script): linear = member - 0x88 where
member = 0x242000 + data-seg-offset. The surface struct the blit rect-block
0x4850c points at: member 0x28a594 -> ptr 0x28a4f8 (header); pixels ptr at
header+0x88 = member 0x28a580 value 0x2f2af8.

Prints, per bank: the two candidate pixel-base laws and the disc-rect strip
under each; then a GLOBAL scan for the disc core signature (row of 15,87 at
x489..490 and 487..488) to locate the surface unambiguously if both fail.
"""
import struct, sys, zipfile, glob

D = 0x242000

def strip(mem, base, y, x0, x1):
    if base + y*640 + x1 > len(mem):
        return None
    return list(mem[base + y*640 + x0: base + y*640 + x1])

def main():
    banks = sorted(glob.glob('work/r1/bank-*/41.sav'))
    # prefer banks likely to hold a SYSTEM-VIEW screen: scan ALL for the disc
    sig_hits = []
    for p in banks:
        mem = zipfile.ZipFile(p).read("Memory")
        if len(mem) < 0x900000:
            continue
        # disc core law (t338 F2): centre (489.5,21.5) -> rows 21,22 carry
        # core pairs at x488..491. Search for ANY row y where
        # mem[b+y*640+488..492] in {(15,87,87,15),(87,15,15,87)} style:
        # accept rows where the 4 bytes are a 2:2 mix of {15,87}.
        core = ({15, 87})
        for b in (0x2f2af8, 0x2f2af8 + D, 0x2f2af8 - 0x88, 0x2f2af8 + D - 0x88):
            ok = 0
            for y in (20, 21, 22, 23):
                if b + y*640 + 496 >= len(mem):
                    continue
                row = mem[b + y*640 + 482: b + y*640 + 497]
                setrow = set(row)
                if setrow <= core and len(setrow) >= 1 and 15 in setrow:
                    ok += 1
            if ok:
                sig_hits.append((p, hex(b), y, ok, strip(mem, b, 21, 478, 502)))
        # global scan fallback for the first few banks: find bases where rows
        # 21-22 both have {15,87}-only 4-wide core at x488..491 within a
        # 640-stride raster. Scan every 0x10-aligned base? too big — instead
        # scan for the 8-byte pattern of rows 21/22 core at stride 640.
    print("SIG HITS (bank, base, last y, n rows, strip y21 x478..501):")
    for h in sig_hits:
        print(" ", h)
    if not sig_hits:
        print("no core-15 hit under the 4 candidate bases — global scan:")
        p = banks[-1]
        mem = zipfile.ZipFile(p).read("Memory")
        # pattern: y21 x488..491 and y22 x488..491 each 2:2 of {15,87}
        import re
        pats = []
        for a in (15, 87):
            for b2 in (15, 87):
                pat = bytes([a, b2, a, b2]) + bytes([15, 87, 15, 87])
                pats.append(pat)
        found = []
        for off in range(0, len(mem) - 8):
            if mem[off] in (15, 87) and mem[off:off+4] == bytes([mem[off], mem[off+1], mem[off], mem[off+1]]) \
               and set(mem[off:off+8]) == {15, 87} and len(set(mem[off:off+8])) == 2:
                found.append(off)
                if len(found) > 20:
                    break
        print(" ", p, "candidate offsets (row21 x488, stride 640 implied):",
              [hex(x) for x in found[:20]])
    # also print struct check
    p = 'work/r1/bank-t1086-preplay/41.sav'
    mem = zipfile.ZipFile(p).read("Memory")
    m = struct.unpack_from("<I", mem, D + 0x4850c)[0]
    print(f"struct@data0x4850c -> member {m:#x} (expect 0x28a4f8)")
    pix = struct.unpack_from("<I", mem, m - 0x88 + 0x88)[0]
    print(f"pixels ptr @header+0x88 (member {m-0x88+0x88:#x}) = {pix:#x}")
    for name, b in (("lin=ptr", pix), ("lin=ptr+D-0x88", pix + D - 0x88),
                    ("lin=ptr+D", pix + D), ("lin=ptr-0x88", pix - 0x88)):
        print(f"  {name}: base={b:#x} y21 x478..501 = {strip(mem, b, 21, 478, 502)}")

main()
