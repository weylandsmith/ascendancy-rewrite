#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19h: the day counter's address appears as a VALUE in exactly two data
slots. Characterise both, and find the engine that walks them.

Slot A  DS+0x5920  -- sits in the 7-stage hash table whose sibling slot
        DS+0x591c holds the CODE POINTER 0x22614 (the inverse of the 7-stage
        chain fn 0x22574, which fn 0x21a6b seeds with the day counter).
Slot B  DS+0xa76b0 -- sits immediately after the ASCII magic 'SEED'
        (0x44454553) at DS+0xa76a4, i.e. inside a tagged descriptor record.

This probe dumps both regions with annotations, finds every sibling magic tag
so the record stride is measured rather than assumed, and then lists every code
reference into each region (absolute-disp form) so the walker can be named.

Coordinate law (scripts/tP19e_dump.py, tNOTATION-1): code bytes at
mem[p0 + H + CODE_LO : p0 + H + CODE_HI], ins.address IS the cited code offset;
DS data at mem[DS + H + off].

usage: tP19h_seed_descriptor.py [sav]
"""
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_MEM, X86_OP_IMM

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
DAY = 0x254E10
SLOT_A = DS + 0x5920
SLOT_B = DS + 0xA76B0
STORE = {"mov", "inc", "dec", "add", "sub", "and", "or", "xor", "adc", "sbb",
         "xchg", "shl", "shr", "rol", "ror"}


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def tag(v, p0):
    if v == DAY:
        return "  <<< DAY COUNTER ADDRESS"
    if 0x20000 <= (v >> 16) <= 0x2000 + 0x10 and (v & 0xFF000000) == 0x2400000:
        pass
    if DS <= v < DS + 0x200000:
        return f"  -> DS+{v - DS:#x}"
    if p0 + CODE_LO <= v < p0 + CODE_HI:
        return f"  -> CODE {v - p0:#x}"
    s = struct.pack("<I", v).decode("latin1")
    if all(32 <= ord(c) <= 126 for c in s):
        return f"  ascii {s!r}"
    su = struct.unpack("<i", struct.pack("<I", v))[0]
    return f"  int {su}"


def dump(mem, H, p0, lo, hi, label):
    print(f"\n=== {label}: DS+{lo - DS:#x} .. DS+{hi - DS:#x} ===")
    for off in range(lo, hi, 4):
        v = struct.unpack_from("<I", mem, off + H)[0]
        print(f"  DS+{off - DS:#08x} {v:#010x}{tag(v, p0)}")


def main():
    sav = sys.argv[1] if len(sys.argv) > 1 else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    mem, H, p0 = save_mem(sav)
    print(f"save={os.path.basename(sav)} H={H:#x} P0={p0:#x} "
          f"day@DS+0x12e10 = {struct.unpack_from('<I', mem, DS + H + 0x12e10)[0]}")

    dump(mem, H, p0, SLOT_A - 0x40, SLOT_A + 0x90, "SLOT A (hash-table slot)")
    dump(mem, H, p0, SLOT_B - 0x60, SLOT_B + 0x60, "SLOT B (tagged record)")

    # sibling magic tags: 4-byte ASCII words in the same neighbourhood
    print("\n=== tagged descriptor records near slot B (ASCII magic + 2 ptrs) ===")
    lo, hi = SLOT_B - 0x4000, SLOT_B + 0x4000
    found = []
    for off in range(lo, hi, 4):
        v = struct.unpack_from("<I", mem, off + H)[0]
        s = struct.pack("<I", v).decode("latin1")
        if all(c.isalpha() for c in s) and s == s.upper() and len(s) == 4:
            nxt = [struct.unpack_from("<I", mem, off + H + 4 * k)[0]
                   for k in (1, 2, 3, 4)]
            ptrs = [n for n in nxt if DS <= n < DS + 0x200000]
            codep = [n for n in nxt if p0 + CODE_LO <= n < p0 + CODE_HI]
            if len(ptrs) + len(codep) >= 2:
                found.append((off, s, nxt))
    for off, s, nxt in found[:60]:
        print(f"  DS+{off - DS:#08x} {s!r} " +
              " ".join(f"{n:#010x}{tag(n, p0)}" for n in nxt))
    print(f"  ({len(found)} tagged records in the +-0x4000 window)")

    # code refs into each region
    code = bytes(mem[p0 + H + CODE_LO: p0 + H + CODE_HI])
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    ins, a = [], CODE_LO
    while a < CODE_HI:
        got = False
        for x in md.disasm(code[a - CODE_LO:a - CODE_LO + 16], a):
            got = True
            ins.append(x)
            a = x.address + x.size
        if not got:
            a += 1
    print(f"\n=== code refs into the two regions (absolute disp32), "
          f"{len(ins)} ins decoded ===")
    for name, base, span in (("SLOT A", SLOT_A, 0x90), ("SLOT B", SLOT_B, 0x60)):
        hits = []
        for x in ins:
            for o in x.operands:
                if o.type == X86_OP_MEM and 0 <= o.mem.disp - (base - span) <= 2 * span:
                    hits.append((x.address, x.mnemonic, x.op_str,
                                 "WRITE" if (x.mnemonic in STORE and
                                             x.operands[0].type == X86_OP_MEM)
                                 else "read"))
                    break
        print(f"  {name}: {len(hits)} refs")
        for h in hits[:40]:
            print(f"     {h[0]:#08x} {h[3]:<5} {h[1]} {h[2]}")

    # who calls through a code pointer loaded from slot A's sibling?
    print("\n=== indirect calls (call [mem]) near the two regions ===")
    n = 0
    for x in ins:
        if x.mnemonic in ("call", "jmp") and x.operands and \
                x.operands[0].type == X86_OP_MEM:
            m = x.operands[0].mem
            if m.base == 0 and (0 <= m.disp - (SLOT_A - 0x100) <= 0x200 or
                                0 <= m.disp - (SLOT_B - 0x100) <= 0x200):
                print(f"   {x.address:#08x} {x.mnemonic} [{m.disp:#x}]"
                      f" = DS+{m.disp - DS:#x}")
                n += 1
    print(f"   total {n}")


if __name__ == "__main__":
    main()
