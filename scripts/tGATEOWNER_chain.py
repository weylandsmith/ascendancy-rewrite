#!/usr/bin/env python3
"""tGATEOWNER W1/W3 — resolve the object behind the FLEETWND msg-0x1c01 gate.

Chain (disasm work/ascend_restored.bin, file==addr, tGATEOWNER 2026-12-17):
  fn_0x51cc4 (FLEETWND handler) msg 0x1c01 @0x51f3b:
    eax = [FLEETWND_rec + 0xab]            ; = STATSHIPLST registry record
                                           ;   (lazy-init 0x51d3e find-by-name
                                           ;    "STATSHIPLST" via fn_0x56d1c)
    edx = LOW WORD of the msg arg ecx      ; = STATSHIPLST selected-row index
                                           ;   ([w+0x8cd]>>16, fn_0x33320 0x3337c)
    call fn_0x32fa4: return [rec + idx*8 + 0xc7]   ; ROW ITEM POINTER
    gate  0x52059: byte [item + 0x58] must be 1..5 ; = SHIP KIND (ships.md S76)
    datum 0x51fba/0x51ffb: u32 [item + 0x59]       ; = parent star/planet rec

Laws (docs/re/_wip_tFIXUPAUDIT.md F0/F3):
  member(static obj1 offset X) = B + 0x82bb0 + X
  member(pointer value read from memory) = value + 0x88
  .sav is a ZIP -> zipfile.read("Memory")
"""
import os
import struct
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import r1_sav_scan as SS  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAY = os.path.join(ROOT, "work", "ascend_restored.bin")
OFF = 0x82BB0
OBJ = 0x7A35C
MAGIC = 0x12345678


def name_at(mem, guest):
    a = guest + 0x88
    if a < 0 or a + 0x40 > len(mem):
        return None
    if struct.unpack_from("<I", mem, a)[0] != MAGIC:
        return None
    return mem[a + 0x20:a + 0x20 + 32].split(b"\0")[0].decode("cp437", "replace")


def u32(mem, a):
    return struct.unpack_from("<I", mem, a)[0] if 0 <= a <= len(mem) - 4 else None


def main():
    pay = open(PAY, "rb").read()
    anch = SS.build_anchors(pay)
    kinds = {}
    n_saves = n_init = 0
    rows_total = 0
    kinds_seen_per_save = {}
    for path in sys.argv[1:]:
        try:
            mem = zipfile.ZipFile(path).read("Memory")
        except Exception:
            continue
        votes, _ = SS.find_base(mem, anch)
        if not votes:
            continue
        B, nv = votes.most_common(1)[0]
        if nv < 5:
            continue
        base = B + OFF + OBJ
        fv = u32(mem, base + 95 * 12 + 4)          # registry slot 95 = FLEETWND
        if not fv or name_at(mem, fv) != "FLEETWND":
            continue
        n_saves += 1
        frec = fv + 0x88
        ab = u32(mem, frec + 0xab)                 # STATSHIPLST record (guest)
        if not ab:
            continue
        if name_at(mem, ab) != "STATSHIPLST":
            continue
        n_init += 1
        abrec = ab + 0x88
        nrows = struct.unpack_from("<H", mem, abrec + 0x8c7)[0]
        ks = set()
        for i in range(min(nrows, 256)):
            item_g = u32(mem, abrec + 0xc7 + i * 8)
            if not item_g:
                continue
            item = item_g + 0x88
            if item + 0x5d >= len(mem):
                continue
            k = mem[item + 0x58]
            kinds[k] = kinds.get(k, 0) + 1
            rows_total += 1
            ks.add(k)
        kinds_seen_per_save[tuple(sorted(ks))] = \
            kinds_seen_per_save.get(tuple(sorted(ks)), 0) + 1
    print(f"saves with registry slot95=FLEETWND: {n_saves}")
    print(f"saves with [FLEETWND_rec+0xab] == STATSHIPLST rec: {n_init}")
    print(f"row items read: {rows_total}")
    print("kind byte [item+0x58] histogram:", dict(sorted(kinds.items())))
    print("per-save kind sets:", {str(k): v
                                  for k, v in kinds_seen_per_save.items()})


if __name__ == "__main__":
    main()
