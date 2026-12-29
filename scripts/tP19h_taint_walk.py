#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19h: INTERPROCEDURAL taint walk on the day counter's escaped address.

Why this probe exists. The static census (tP19h_writer_scan.py,
tP19h_writer_census.py) proved:
  * ZERO stores to the absolute operand 0x254e10 in the whole code payload.
  * ZERO stores with any [base+disp] form whose displacement could land on it.
  * The counter has 40 read refs and 27 ADDRESS-OF refs (`mov eax, 0x254e10`).
So the writer must take the address from one of those 27 sites. The earlier
taint walk only looked INSIDE the enclosing function and only at displacements
0/1/2/4/8 — and it already caught fn 0x226e4 doing `mov word ptr [eax+4], 0`
with eax = &day, i.e. a store to DAY+4 THROUGH THE ESCAPED POINTER. That proves
the escape route is live, so the walk has to be interprocedural and must accept
ANY displacement.

This walk: for each address-of site, seed the taint set with the destination
register; walk forward to the enclosing `ret`; on a direct call, re-enter the
callee with eax/edx/ecx seeded if they were tainted at the call site; report
every store whose base register is tainted, at any displacement, with the
effective target computed when the displacement is a constant.

usage: tP19h_taint_walk.py [sav]
"""
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_MEM, X86_OP_IMM, X86_OP_REG, \
    X86_REG_EAX, X86_REG_EBX, X86_REG_ECX, X86_REG_EDX, X86_REG_ESI, \
    X86_REG_EDI, X86_REG_EBP, X86_REG_ESP

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
DAY = 0x254E10
RN = {X86_REG_EAX: "eax", X86_REG_EBX: "ebx", X86_REG_ECX: "ecx",
      X86_REG_EDX: "edx", X86_REG_ESI: "esi", X86_REG_EDI: "edi",
      X86_REG_EBP: "ebp", X86_REG_ESP: "esp"}
INV = {v: k for k, v in RN.items()}
STORE = {"mov", "inc", "dec", "add", "sub", "and", "or", "xor", "not", "neg",
         "adc", "sbb", "rol", "ror", "shl", "shr", "sal", "sar", "xchg"}
CALLEE_DEPTH = 3
MAX_STEPS = 4000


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
    idx = {x.address: n for n, x in enumerate(ins)}
    print(f"save={os.path.basename(sav)} P0={p0:#x} decoded={len(ins)}")

    addrof = [x for x in ins
              if x.mnemonic == "mov" and len(x.operands) > 1
              and x.operands[0].type == X86_OP_REG
              and x.operands[1].type == X86_OP_IMM
              and x.operands[1].imm == DAY]
    print(f"address-of sites (mov reg, {DAY:#x}): {len(addrof)}")

    def walk(start_idx, tainted, depth, trail, out, steps):
        if depth > CALLEE_DEPTH:
            return
        n = start_idx
        while n < len(ins) and steps[0] < MAX_STEPS:
            steps[0] += 1
            x = ins[n]
            # stores through a tainted base
            if x.mnemonic in STORE and x.operands and \
                    x.operands[0].type == X86_OP_MEM:
                m = x.operands[0].mem
                base = RN.get(m.base)
                if base and base in tainted:
                    tgt = DAY + m.disp if m.index == 0 else None
                    hit = "  <<<< HITS DAY" if (
                        tgt is not None and abs(m.disp) == 0) else (
                        "  (day+n)" if tgt is not None and 0 < m.disp <= 8 else "")
                    out.append(f"      d{depth} {x.address:#08x} "
                               f"{x.mnemonic} {x.op_str} "
                               f"[{base}=&day +{m.disp:#x}]{hit}")
            # taint transfer / kill
            if x.mnemonic == "mov" and len(x.operands) > 1 and \
                    x.operands[0].type == X86_OP_REG:
                d = RN.get(x.operands[0].reg)
                s = RN.get(x.operands[1].reg) if \
                    x.operands[1].type == X86_OP_REG else None
                if s and s in tainted:
                    tainted.add(d)
                elif d:
                    tainted.discard(d)
            elif x.mnemonic == "lea" and len(x.operands) > 1 and \
                    x.operands[0].type == X86_OP_REG:
                # lea dst, [src+disp]: dst is overwritten; it inherits the taint
                # only if the base register was tainted and disp == 0.
                d = RN.get(x.operands[0].reg)
                src = x.operands[1]
                tainted.discard(d)
                if d and src.type == X86_OP_MEM and src.mem.disp == 0 and \
                        src.mem.index == 0 and RN.get(src.mem.base) in tainted:
                    tainted.add(d)
            elif x.mnemonic in ("xchg",) and len(x.operands) > 1 and \
                    x.operands[0].type == X86_OP_REG and \
                    x.operands[1].type == X86_OP_REG:
                d, s = RN.get(x.operands[0].reg), RN.get(x.operands[1].reg)
                tainted.discard(d)
                if s in tainted:
                    tainted.add(d)
            if x.mnemonic in ("ret", "retn", "iret"):
                return
            if x.mnemonic == "call":
                direct = x.operands and x.operands[0].type == X86_OP_IMM
                # Watcom cdecl: args in eax/edx/ecx; eax/ecx/edx are CALLER-SAVED,
                # ebx/esi/edi/ebp are callee-saved. A call therefore KILLS the
                # caller's tainted eax/ecx/edx (the callee is free to reuse them,
                # e.g. 0x7824f reloads eax from 0x78249 before storing). Without
                # this kill the walk reports the callee's unrelated stores as
                # stores through the caller's pointer (measured false positive:
                # 0x78265 stores to DS+0x9730, the LCG state, not &day).
                passed = ({r for r in ("eax", "edx", "ecx") if r in tainted}
                          if direct else set())
                tainted -= {"eax", "ecx", "edx"}
                if direct:
                    tgt = x.operands[0].imm
                    if tgt in idx and passed:
                        walk(idx[tgt], set(passed), depth + 1,
                             trail + [x.address], out, steps)
            n += 1

    hits_by_site = {}
    for s in addrof:
        out, steps = [], [0]
        walk(idx[s.address] + 1, {RN[s.operands[0].reg]}, 0, [], out, steps)
        dayhits = [o for o in out if "HITS DAY" in o]
        nearhits = [o for o in out if "(day+n)" in o]
        hits_by_site[s.address] = (out, dayhits, nearhits)
        print(f"\n  site {s.address:#07x}: {len(out)} tainted stores, "
              f"{len(dayhits)} AT day+0, {len(nearhits)} at day+1..8")
        for o in (dayhits + nearhits)[:10]:
            print(o)

    print("\n=== SUMMARY: tainted stores AT day+0 across all 27 sites ===")
    tot = 0
    for s in addrof:
        for o in hits_by_site[s.address][1]:
            print(o)
            tot += 1
    print(f"total stores through the escaped &day pointer at offset 0: {tot}")


if __name__ == "__main__":
    main()
