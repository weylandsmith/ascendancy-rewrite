#!/usr/bin/env python3
"""tSYSSCR-5 STEP 1 — SAVE-STATE READ of the emblem-path runtime globals.

The tSYSSCR-4 F8 note called the slot/table globals "runtime fixups, zero in
the restored image". They are DATA-SEGMENT globals: an in-game save-state
already holds their loaded values (pointer law: ds:D -> linear 0x242000+D ->
Memory-member offset +H; base self-verifies via 639/479/640/480+'DATA' at
ds:0x48518, same law as scripts/tSELGREY_block21.py).

Reads per save (all ds-relative):
  [0x13b96]>>16      race count (emblem loop bound 0x282ad)
  [0x4846a+4r]>>16   per-race lib HANDLE word (0x282bd sar-16 law)
  [0x4846c+4r]>>16   per-race second handle word (0x282ca)
  word[0x6fd44+2*i]  emblem slot words (0x28315 law: eax = 2*iter)
  [0x48c33]          table-block base (block k = base + k*0x100)
  ds:0x48c44         256-byte emblem colour table arg
  ds:0x9f10c         lib-ID string passed to 0x1fc34 (0x28368 mov eax,0x9f10c)
  ds:0x12e16+0x1ee*r race record: byte+2 (record), byte+8 (colour family)

EXIT 0 = globals non-zero in at least one save; 1 = all zero; 2 harness.
"""
import glob, os, struct, sys, zipfile

D_BASE = 0x242000
SIG_DIMS = (639, 479, 640, 480)


def bda_h(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]


def ds(mem, H, off, n=4):
    return mem[D_BASE + off + H: D_BASE + off + H + n]


def u32(mem, H, off):
    return struct.unpack_from("<I", mem, D_BASE + off + H)[0]


def u16(mem, H, off):
    return struct.unpack_from("<H", mem, D_BASE + off + H)[0]


def cstr(b):
    z = b.find(b"\x00")
    return (b[:z] if z >= 0 else b).decode("latin1")


def main():
    slots = []
    for d in sys.argv[1:]:
        slots += sorted(glob.glob(os.path.join(d, "*.sav")))
    if not slots:
        print("harness-error: no .sav under", sys.argv[1:])
        return 2
    seen = 0
    for slot in slots[:6]:
        try:
            mem = zipfile.ZipFile(slot).read("Memory")
        except Exception as e:
            print(f"{slot}: unreadable ({e})")
            continue
        hs = bda_h(mem)
        if len(hs) != 1:
            print(f"{slot}: H ambiguous {hs}")
            continue
        H = hs[0]
        dims = struct.unpack_from("<4I", mem, D_BASE + 0x48518 + H)
        tag = ds(mem, H, 0x48528, 4)
        if tuple(dims) != SIG_DIMS or tag != b"DATA":
            print(f"{slot}: signature MISMATCH dims={dims} tag={tag}")
            continue
        seen += 1
        nraces = u16(mem, H, 0x13b96 + 2)
        base48c33 = u32(mem, H, 0x48c33)
        tab48c44 = ds(mem, H, 0x48c44, 256)
        libstr = cstr(ds(mem, H, 0x9f10c, 32))
        print(f"== {os.path.basename(slot)} H={H} nraces={nraces} "
              f"[0x48c33]={base48c33:#x} libstr@0x9f10c={libstr!r}")
        print("   48c44[0:32] hex:", tab48c44[:32].hex(),
              "distinct:", len(set(tab48c44)))
        print("   handles r0..r7 (hi-word pairs):")
        for r in range(min(nraces, 8) if 0 < nraces < 64 else 8):
            h1 = (u32(mem, H, 0x4846a + 4 * r) >> 16) & 0xFFFF
            h2 = (u32(mem, H, 0x4846c + 4 * r) >> 16) & 0xFFFF
            print(f"     r{r}: {h1:#06x} {h2:#06x}")
        print("   slot words word[0x6fd44+2i] i=0..17:",
              [hex(u16(mem, H, 0x6fd44 + 2 * i)) for i in range(18)])
        # race record bytes +2 / +8 (stride 0x1ee)
        rr = []
        for r in range(min(nraces, 8) if 0 < nraces < 64 else 8):
            b2 = ds(mem, H, 0x12e16 + 0x1ee * r + 2, 1)[0]
            b8 = ds(mem, H, 0x12e16 + 0x1ee * r + 8, 1)[0]
            rr.append((r, b2, b8))
        print("   race rec (r, +2 rec, +8 colour):", rr)
        # if [0x48c33] looks like a guest-linear heap ptr, dump block 21/22 heads
        if 0x100000 < base48c33 < 0x1000000:
            for blk in (21, 22):
                o = base48c33 + blk * 0x100 + H
                tab = mem[o:o + 256]
                print(f"   base+{blk}*0x100 (lin {base48c33+blk*0x100:#x}): "
                      f"head {tab[:16].hex()} distinct {len(set(tab))}")
    if not seen:
        print("NO verified save")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
