#!/usr/bin/env python3
"""tSYSSCR-7 F6: resolve lib [0x9f10c] + frame slot table [0x6fd52+2*race] in
LIVE save RAM (pointer law: data-seg addr X -> member index 0x242000+X+0x88,
live = member-0x88; stored u32 = guest-PHYSICAL, read target at value+0x88).
Dump the lib header, frame name table (lib+0x7d0, stride 18), and the record
pointer for the race slots."""
import glob, struct, zipfile, sys

D = 0x242000


def bda_h(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]


def rd32(mem, data_addr):
    return struct.unpack_from("<I", mem, D + data_addr + H)[0]


def rd16(mem, data_addr):
    return struct.unpack_from("<H", mem, D + data_addr + H)[0]


def phys(rd):
    """stored u32 (guest-physical) -> member index"""
    return rd + 0x88


def main():
    global H
    for sav in sorted(glob.glob("work/r1/bank-t1086-preplay/4*.sav"))[:2]:
        mem = zipfile.ZipFile(sav).read("Memory")
        H = bda_h(mem)[0]
        print("=== ", sav, "H", H)
        lib = rd32(mem, 0x9F10C)
        print("lib [0x9f10c] = %08x (member %08x)" % (lib, phys(lib)))
        race = rd16(mem, 0x89325) if False else None
        print("[0x89325] byte:", mem[D + 0x89325 + H])
        slots = [struct.unpack_from("<H", mem, D + 0x6FD52 + H + 2 * i)[0]
                 for i in range(8)]
        print("frame slots [0x6fd52+2i] i=0..7:", slots)
        if lib < 0x10000 or phys(lib) + 0x1000 > len(mem):
            print("lib ptr out of range"); continue
        base = phys(lib)
        hdr = mem[base:base + 64]
        print("lib hdr:", hdr[:32].hex())
        print("lib hdr ascii:", hdr[:48])
        cap = struct.unpack_from("<I", mem, base + 0x2ee8)[0]
        loaded2eec = struct.unpack_from("<I", mem, base + 0x2eec)[0]
        print("lib +0x2ee8 (cap?)", cap, "+0x2eec", loaded2eec)
        # frame names at +0x7d0 stride 18: name ptr? or inline? 0x1fcd3:
        # lea ebp,[esi+0x7d0]; add ebp, idx*18 -> then 0x207ac(esp, ebp) = name
        # loader arg => INLINE ASCIIZ or ptr; dump first 9 entries raw
        for i in range(9):
            e = mem[base + 0x7d0 + 18 * i: base + 0x7d0 + 18 * (i + 1)]
            rec = struct.unpack_from("<I", mem, base + 4 * i)[0]
            print(f"frame {i}: entry18={e.hex()} recptr={rec:08x}"
                  f" (member {rec+0x88:08x})")
        # dump the RACE-0 frame record header if loaded
        idx = slots[0]
        rec = struct.unpack_from("<I", mem, base + 4 * idx)[0]
        print("race0 frame idx", idx, "rec", hex(rec))
        if 0x1000 < rec < 0x2000000:
            rh = mem[rec + 0x88: rec + 0x88 + 0x40]
            print("rec hdr:", rh.hex())
            print("rec ascii:", rh[:40])
            # stride-9-dword table walk per 0x5cb50: esi = rec*9+8?? check
            # what [rec*9+8..+0x14] reads (the blit rect fields)
            t = rec * 9 + 8
            if t + 0x20 < len(mem):
                print("rec*9+8 fields:",
                      struct.unpack_from("<6I", mem, t))
        sys.stdout.flush()


if __name__ == "__main__":
    raise SystemExit(main())
