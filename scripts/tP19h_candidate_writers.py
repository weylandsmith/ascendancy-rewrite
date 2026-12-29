#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19h: the day-differential candidate set, and which candidates HAVE a writer.

scripts/tP19h_day_diff.py diffed two adjacent-day saves from one campaign
(day 1235 -> 1236, work/r1/bank-t261-final-1236/save/58.sav vs 59.sav) and
returned the u32 words that moved by exactly +1. DS+0x12e10 is in that set,
which CONFIRMS the address. But so are ~20 others, and the static sweep found
NO store to 0x254e10 anywhere in the code payload.

If one of the co-ticking words DOES have a direct writer, then that word is the
counter the engine increments and 0x254e10 is a derived copy — which would
explain the missing writer and re-point the whole task. This script tests every
candidate for a direct store, a store through an address-of pointer, and a
store with a [reg+disp] form that could reach it.

usage: tP19h_candidate_writers.py [sav]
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
# the +1 co-movers from the day differential (DS-relative), plus the counter
CANDS = [0x12E10, 0x12FB4, 0x2B33C, 0x2B900, 0x2C860, 0x2CA10, 0x2D7C8,
         0x2D9AC, 0x2DD84, 0x2E15C, 0x2EAF8, 0x2ECE4, 0xA6B70, 0xB4E5C,
         0x141F44]
STORE = {"mov", "inc", "dec", "add", "sub", "and", "or", "xor", "not", "neg",
         "adc", "sbb", "rol", "ror", "shl", "shr", "sal", "sar", "xchg"}


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def main():
    sav = sys.argv[1] if len(sys.argv) > 1 else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    mem, H, p0 = save_mem(sav)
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
    print(f"save={os.path.basename(sav)} P0={p0:#x} decoded={len(ins)}")

    # classify every memory STORE in the span by its absolute target when the
    # target is determinable (base==index==0), and separately collect every
    # store whose displacement is a small DS-offset (possible [dsbase+disp]).
    abs_store = {}
    small_disp_stores = {}
    addrof = {}
    for x in ins:
        if not x.operands:
            continue
        is_store = x.mnemonic in STORE and x.operands[0].type == X86_OP_MEM
        for o in x.operands:
            if o.type != X86_OP_MEM:
                continue
            d = o.mem.disp
            if o.mem.base == 0 and o.mem.index == 0:
                if DS <= d < DS + 0x200000 and is_store:
                    abs_store.setdefault(d, []).append(
                        (x.address, x.mnemonic, x.op_str))
                if DS <= d < DS + 0x200000:
                    addrof.setdefault(d, []).append(
                        (x.address, x.mnemonic, x.op_str))
            elif is_store and 0 < d < 0x200000:
                small_disp_stores.setdefault(d, []).append(
                    (x.address, x.mnemonic, x.op_str))
            # address-of (imm32 == target) handled below via operands[1]
        if x.mnemonic == "mov" and len(x.operands) > 1 and \
                x.operands[1].type == X86_OP_IMM and \
                DS <= x.operands[1].imm < DS + 0x200000:
            addrof.setdefault(x.operands[1].imm, []).append(
                (x.address, "ADDR-OF", x.op_str))

    print(f"\ncandidate      direct-stores  addr-refs  small-disp-stores")
    for c in CANDS:
        absa = DS + c
        ds_ = abs_store.get(absa, [])
        ar = addrof.get(absa, [])
        sd = small_disp_stores.get(absa, [])
        print(f"  DS+{c:#08x}  {len(ds_):>4}  {len(ar):>6}  {len(sd):>6}")
        for s in ds_[:6]:
            print(f"       DIRECT  {s[0]:#08x} {s[1]} {s[2]}")
        for s in sd[:6]:
            print(f"       SMALPD  {s[0]:#08x} {s[1]} {s[2]}")

    print("\n=== the counter DS+0x12e10: every reference, classified ===")
    for a_, m_, o_ in sorted(addrof.get(DS + 0x12E10, [])):
        kind = "STORE" if m_ in STORE and "ADDR" not in m_ else (
            "ADDR-OF" if m_ == "ADDR-OF" else "read")
        print(f"   {a_:#08x} {kind:<8} {m_} {o_}")


if __name__ == "__main__":
    main()
