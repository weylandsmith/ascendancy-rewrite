#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19h — find the day counter's WRITER.

tP19g F7 established there is NO direct write to the day counter DS+0x12e10
(guest-phys 0x254e10) in the code span, but 27 sites load its ADDRESS. This
probe tests the two remaining shapes a writer can have:

  A  POINTER HOLDER IN DATA: a global u32 that HOLDS 0x254e10, written by code
     at load/init time, then dereferenced (`mov reg,[holder]; inc [reg]`).
     Found by scanning the whole Memory member for the literal u32 and keeping
     the hits that are NOT code-span instruction operands.
  B  TAINT WALK: from each address-of site, follow the register (and copies)
     forward to the first store through it, or to the callee it is passed to;
     then repeat inside those callees.

Coordinate law (scripts/tP19e_dump.py, tNOTATION-1): code bytes live at
mem[p0 + H + CODE_LO : p0 + H + CODE_HI], CODE_LO 0x14bb0, CODE_HI 0x82bb0,
DS 0x242000, and ins.address IS the cited code offset. Member index = runtime
+ H. runtime = p0 + payload_file_offset.

usage: tP19h_writer_scan.py [sav]
"""
import os
import struct
import sys
import zipfile
from collections import Counter

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import (X86_OP_MEM, X86_OP_REG, X86_OP_IMM,
                          X86_REG_EAX, X86_REG_EBX, X86_REG_ECX, X86_REG_EDX,
                          X86_REG_ESI, X86_REG_EDI, X86_REG_EBP, X86_REG_ESP)

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
DAY = 0x254E10
REGS = {X86_REG_EAX: "eax", X86_REG_EBX: "ebx", X86_REG_ECX: "ecx",
        X86_REG_EDX: "edx", X86_REG_ESI: "esi", X86_REG_EDI: "edi",
        X86_REG_EBP: "ebp", X86_REG_ESP: "esp"}
STORE = {"mov", "inc", "dec", "add", "sub", "and", "or", "xor", "not", "neg",
         "adc", "sbb", "rol", "ror", "shl", "shr", "sal", "sar", "xchg",
         "stosd", "stosb", "movbe"}


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def walk(md, code):
    """Byte-precise decode of the whole span (tP19g F5 law: never slide)."""
    out, a, buf = [], CODE_LO, bytes(code)
    while a < CODE_HI:
        got = False
        for ins in md.disasm(buf[a - CODE_LO:a - CODE_LO + 16], a):
            got = True
            out.append(ins)
            a = ins.address + ins.size
        if not got:
            a += 1
    return out


def annot(ins, p0):
    out = []
    for tok in ins.op_str.replace("[", " [").split():
        t = tok.strip("[]")
        try:
            v = int(t, 16)
        except ValueError:
            out.append(tok)
            continue
        if DS <= v < DS + 0x200000:
            out.append(f"{t}(DS+{v - DS:#x})")
        elif v >= p0 and (v - p0) >= CODE_LO:
            out.append(f"{t}(DS+{v - p0 - DS:#x}*)")
        else:
            out.append(tok)
    return f"{ins.mnemonic} " + " ".join(out)


def disp_ops(ins):
    """Absolute-disp32 memory operands only (base==index==0)."""
    return [op.mem.disp for op in ins.operands
            if op.type == X86_OP_MEM and op.mem.base == 0 and op.mem.index == 0]


def reg_of(ins, n=0):
    return REGS.get(ins.operands[n].reg) if (
        n < len(ins.operands) and ins.operands[n].type == X86_OP_REG) else None


def main():
    sav = sys.argv[1] if len(sys.argv) > 1 else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    mem, H, p0 = save_mem(sav)
    code = bytes(mem[p0 + H + CODE_LO: p0 + H + CODE_HI])
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    ins_all = walk(md, code)
    idx = {i.address: n for n, i in enumerate(ins_all)}
    print(f"save={os.path.basename(sav)} H={H:#x} P0={p0:#x} "
          f"decoded={len(ins_all)} ins in {CODE_LO:#x}..{CODE_HI:#x}")

    # ---- A: pointer holders in DATA ------------------------------------
    pat = struct.pack("<I", DAY)
    hits, s = [], 0
    while True:
        i = mem.find(pat, s)
        if i < 0:
            break
        hits.append(i)
        s = i + 1
    holders = []
    for m in hits:
        rt = m - H
        if not (p0 + CODE_LO <= rt < p0 + CODE_HI):
            holders.append(rt)
    print(f"\n(A) literal u32 {DAY:#x}: {len(hits)} occurrences in the Memory "
          f"member; {len(hits) - len(holders)} inside the code span, "
          f"{len(holders)} in DATA")
    for rt in holders:
        print(f"    DATA holder runtime {rt:#x} = DS+{rt - DS:#x} "
              f"(member {rt + H:#x})")
    print("    xrefs to each holder (code, absolute-disp32 form):")
    for rt in holders:
        xr = [i for i in ins_all if rt in disp_ops(i)]
        print(f"    holder {rt:#x}: {len(xr)} code refs")
        for i in xr[:20]:
            w = "WRITE " if (i.mnemonic in STORE and i.operands and
                             i.operands[0].type == X86_OP_MEM) else "read  "
            print(f"      {i.address:#07x}  {w}{annot(i, p0)}")

    # ---- B1: taint walk from the address-of sites ----------------------
    addrof = [i for i in ins_all
              if i.mnemonic == "mov" and reg_of(i) and
              len(i.operands) > 1 and i.operands[1].type == X86_OP_IMM
              and i.operands[1].imm == DAY]
    print(f"\n(B1) address-of sites (mov reg,{DAY:#x}): {len(addrof)}")
    for s_ in addrof:
        tainted = {reg_of(s_)}
        n = idx[s_.address]
        notes = []
        for k in range(n + 1, min(n + 250, len(ins_all))):
            ins = ins_all[k]
            for op in ins.operands:
                if (op.type == X86_OP_MEM and op.mem.base in
                        {r for r in REGS if REGS[r] in tainted} and
                        op.mem.index == 0 and ins.mnemonic in STORE and
                        op.mem.disp == 0):
                    notes.append(f"STORE-THRU {ins.address:#07x} {annot(ins, p0)}")
                elif (op.type == X86_OP_MEM and op.mem.base in
                        {r for r in REGS if REGS[r] in tainted}):
                    notes.append(f"mem-use  {ins.address:#07x} "
                                 f"{ins.mnemonic} {annot(ins, p0)}")
            if ins.mnemonic == "call":
                o = ins.operands[0] if ins.operands else None
                tgt = f"{o.imm:#x}" if (o and o.type == X86_OP_IMM) else "?"
                notes.append(f"call     {ins.address:#07x} -> {tgt} "
                             f"(tainted {sorted(tainted)})")
            if ins.mnemonic in ("ret", "retn"):
                break
            if ins.mnemonic == "mov" and reg_of(ins):
                d, sr = reg_of(ins), reg_of(ins, 1)
                if sr in tainted:
                    tainted.add(d)
                else:
                    tainted.discard(d)
        stores = [x for x in notes if x.startswith("STORE-THRU")]
        print(f"  site {s_.address:#07x}: {len(notes)} taint touches, "
              f"{len(stores)} stores through the tainted reg")
        for x in notes[:8]:
            print(f"      {x}")

    # ---- B2: callee bodies --------------------------------------------
    print("\n(B2) callees the address-of sites reach, and what they do with a "
          "pointer arg")
    seen = set()
    for s_ in addrof:
        n = idx[s_.address]
        for k in range(n + 1, min(n + 6, len(ins_all))):
            ins = ins_all[k]
            if ins.mnemonic == "call" and ins.operands and \
                    ins.operands[0].type == X86_OP_IMM:
                seen.add((s_.address, ins.operands[0].imm))
    for site, tgt in sorted(seen):
        if tgt not in idx:
            print(f"  from {site:#07x} -> {tgt:#x}: not a decoded boundary")
            continue
        n = idx[tgt]
        body = []
        for k in range(n, min(n + 600, len(ins_all))):
            body.append(ins_all[k])
            if ins_all[k].mnemonic in ("ret", "retn"):
                break
        ptrwrites = []
        for ins in body:
            for op in ins.operands:
                if op.type == X86_OP_MEM and ins.mnemonic in STORE and \
                        op.mem.base in (X86_REG_EAX, X86_REG_EBX, X86_REG_ECX,
                                        X86_REG_EDX, X86_REG_ESI, X86_REG_EDI) \
                        and op.mem.disp in (0, 1, 2, 4, 8):
                    ptrwrites.append(f"{ins.address:#07x} {annot(ins, p0)}")
        absdisp = []
        for ins in body:
            for d in disp_ops(ins):
                if DS <= d < DS + 0x200000 and ins.mnemonic in STORE and \
                        ins.operands and ins.operands[0].type == X86_OP_MEM:
                    absdisp.append(f"{ins.address:#07x} {annot(ins, p0)}")
        print(f"  from {site:#07x} -> fn {tgt:#x} ({len(body)} ins): "
              f"{len(ptrwrites)} reg-pointer stores, {len(absdisp)} abs stores")
        for x in ptrwrites[:8]:
            print(f"      PTR  {x}")
        for x in absdisp[:10]:
            print(f"      ABS  {x}")

    # ---- C: stores whose absolute disp lands next to the counter -------
    print("\n(C) every absolute-disp STORE in the span whose target is within "
          "0x40 of the counter")
    for ins in ins_all:
        if ins.mnemonic not in STORE or not ins.operands or \
                ins.operands[0].type != X86_OP_MEM:
            continue
        for d in disp_ops(ins)[:1]:
            if abs(d - DAY) <= 0x40:
                print(f"   {ins.address:#07x}  {annot(ins, p0)}")


if __name__ == "__main__":
    main()
