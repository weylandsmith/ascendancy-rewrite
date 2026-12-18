#!/usr/bin/env python3
"""tGATEOWNER W2 — what does the STATSHIPLST +0xc7 row-table point AT, and what
lives at entry_target+0x58 (the gate byte) / +0x59 (the datum)?

Chain (disasm this iteration):
  [FLEETWND_rec+0xab] = STATSHIPLST rec (fn_0x51cc4 msg1 lazy-init 0x51d3e)
  fn_0x32fa4(win,idx): return [win + idx*8 + 0xc7]      (idx 0..0xff)
  writer fn_0x32d1c 0x32e90: mov [ebp+ax*8+0xc7], esi   (esi = alloc'd item),
      count word at rec+0x8c7 (0x32eab inc / 33015 clear), item+8 dword cleared.
  gate read 0x52059: byte [item + 0x58] in 1..5; datum 0x51fba [item+0x59] u32.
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
    seen = {}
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
        cnt = struct.unpack_from("<H", mem, base + 0x3000)[0]
        s96 = u32(mem, base + 96 * 12 + 4)
        if not s96 or name_at(mem, s96) != "STATSHIPLST":
            continue
        rec = s96 + 0x88
        # fn_0x32fa4: return [win + idx*8 + 0xc7] -- the 8-stride entry array is
        # INLINE at rec+0xc7 and each entry HOLDS A POINTER (writer 0x32e90
        # stores an allocated item ptr). So row i's item = u32(rec+0xc7+i*8).
        mg = rec + 0xc7  # member address of the inline entry array
        nrows = struct.unpack_from("<H", mem, rec + 0x8c7)[0]
        print(f"{os.path.basename(path)}: STATSHIPLST rec guest={s96:#x} "
              f"inline table member={mg:#x} count+0x8c7={nrows}")
        print("  inline table head 64B:", mem[mg:mg + 64].hex())
        for i in range(min(nrows if nrows < 40 else 40, 12)):
            p = u32(mem, mg + i * 8)
            d2 = u32(mem, mg + i * 8 + 4)
            if not p:
                print(f"  row{i}: NULL {d2}")
                continue
            tgt = p + 0x88
            raw = mem[tgt:tgt + 0x68]
            s = raw.split(b"\0")[0].decode("cp437", "replace")[:32]
            gate = mem[tgt + 0x58] if tgt + 0x58 < len(mem) else None
            dat = u32(mem, tgt + 0x59)
            seen[gate] = seen.get(gate, 0) + 1
            print(f"  row{i}: ptr={p:#x} d2={d2} str={s!r} "
                  f"[+0x50..+0x64]={raw[0x50:0x64].hex()} gate58={gate} dat59={dat}")
        if len(seen) > 4:
            break
    print("gate value histogram:", seen)


if __name__ == "__main__":
    main()
