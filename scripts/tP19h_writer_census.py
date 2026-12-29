#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19h: writer census for the day counter DS+0x12e10 (guest-phys 0x254e10).

tP19g F7 proved there is no DIRECT write (`mov [0x254e10], ...`) in the code
span. This census asks the remaining questions that a direct-write sweep cannot
answer, in one pass:

  W1  Does any instruction use a non-DS segment override? (If some code writes
      the counter through fs:/gs:/es:-relative addressing, an absolute-disp
      sweep is blind to it.)
  W2  Every STORE whose memory operand's displacement lands within 0x60 of the
      counter, for ANY base register (catches [base+disp] forms where base is a
      segment base or a struct base that happens to land there).
  W3  Every instruction materialising a DS/image base immediate (the only way a
      [base+disp] writer could reach 0x254e10).
  W4  Code references to the descriptor table around DS+0x5900 (the table whose
      entry DS+0x5920 HOLDS the counter's address).
  W5  Call/push references to the seed-hash pair 0x22574 / 0x22614 / 0x2266c and
      0x26550 (0x22614 is the inverse chain and its address is stored in the
      table at DS+0x591c).

Coordinate law (scripts/tP19e_dump.py, tNOTATION-1): code bytes at
mem[p0 + H + CODE_LO : p0 + H + CODE_HI]; ins.address IS the cited code offset.

usage: tP19h_writer_census.py [sav]
"""
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import (X86_OP_MEM, X86_OP_IMM,
                          X86_REG_EAX, X86_REG_EBX, X86_REG_ECX, X86_REG_EDX,
                          X86_REG_ESI, X86_REG_EDI, X86_REG_EBP, X86_REG_ESP,
                          X86_REG_CS, X86_REG_DS, X86_REG_SS, X86_REG_ES,
                          X86_REG_FS, X86_REG_GS)

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
DAY = 0x254E10
RN = {X86_REG_EAX: "eax", X86_REG_EBX: "ebx", X86_REG_ECX: "ecx",
      X86_REG_EDX: "edx", X86_REG_ESI: "esi", X86_REG_EDI: "edi",
      X86_REG_EBP: "ebp", X86_REG_ESP: "esp", X86_REG_CS: "cs",
      X86_REG_DS: "ds", X86_REG_SS: "ss", X86_REG_ES: "es",
      X86_REG_FS: "fs", X86_REG_GS: "gs"}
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
    print(f"save={os.path.basename(sav)} H={H:#x} P0={p0:#x} "
          f"decoded={len(ins)} ins in {CODE_LO:#x}..{CODE_HI:#x}")

    print("\n=== W1: non-DS segment overrides in the whole code span ===")
    # capstone 5 python binding here exposes no ins.detail.x86, so scan the
    # instruction bytes for segment prefixes (2e cs / 36 ss / 3e ds / 26 es /
    # 64 fs / 65 gs).  A false positive needs a prefix byte as a real opcode,
    # which is why the hits are listed with their disassembly for eyeballing.
    segs = {}
    for x in ins:
        raw = bytes(x.bytes)
        if not raw:
            continue
        b = raw[0]
        nm = {0x2e: "cs", 0x36: "ss", 0x3e: "ds", 0x26: "es",
              0x64: "fs", 0x65: "gs"}.get(b)
        if nm and nm != "ds":
            segs.setdefault(nm, []).append((x.address, x.mnemonic, x.op_str))
    for k, v in sorted(segs.items()):
        print(f"   {k}: {len(v)} sites (first 8):")
        for a, m_, o_ in v[:8]:
            print(f"      {a:#08x} {m_} {o_}")
    if not segs:
        print("   NONE — every access in the span uses the default DS segment")

    print("\n=== W2: STOREs with |disp - 0x254e10| <= 0x60, ANY base ===")
    n = 0
    for x in ins:
        if x.mnemonic not in STORE or not x.operands:
            continue
        o = x.operands[0]
        if o.type != X86_OP_MEM:
            continue
        m = o.mem
        if abs(m.disp - DAY) <= 0x60:
            n += 1
            print(f"   {x.address:#08x} {x.mnemonic:<6} {x.op_str:<40} "
                  f"base={RN.get(m.base, m.base)} idx={RN.get(m.index, m.index)}"
                  f" disp={m.disp:#x} (DS+{m.disp - DS:#x})")
    print(f"   total {n}")

    print("\n=== W3: instructions materialising a DS/image base immediate ===")
    bases = {DS, DS - 0x88, p0, p0 + 0x88, p0 + 0x82bb0, p0 + CODE_LO}
    c = 0
    for x in ins:
        for o in x.operands:
            if o.type == X86_OP_IMM and o.imm in bases:
                print(f"   {x.address:#08x} {x.mnemonic} {x.op_str}")
                c += 1
                break
    print(f"   total {c}")

    print("\n=== W4: code refs into the descriptor table DS+0x58f0..0x59a0 ===")
    for x in ins:
        for o in x.operands:
            if o.type == X86_OP_MEM and 0x58f0 <= o.mem.disp - DS <= 0x59a0:
                store = x.mnemonic in STORE and x.operands[0].type == X86_OP_MEM
                print(f"   {x.address:#08x} {'WRITE' if store else 'read '} "
                      f"{x.mnemonic} {x.op_str} "
                      f"base={RN.get(o.mem.base, o.mem.base)}")
                break

    print("\n=== W5: references to the seed-hash chain functions ===")
    for tgt in (0x22574, 0x22614, 0x2266c, 0x264f0, 0x26510, 0x26530, 0x26550,
                0x26570, 0x26590, 0x265b0, 0x77304, 0x7757c):
        hits = []
        for x in ins:
            if not x.operands:
                continue
            o = x.operands[0]
            if x.mnemonic in ("call", "jmp") and o.type == X86_OP_IMM and o.imm == tgt:
                hits.append((x.address, x.mnemonic))
            elif o.type == X86_OP_IMM and o.imm == tgt + p0:
                hits.append((x.address, x.mnemonic + "-imgptr"))
        print(f"   {tgt:#x}: {len(hits)} refs -> "
              + ", ".join(f"{h:#x}({k})" for h, k in hits[:24]))

    print("\n=== W6: who stores THROUGH a pointer read out of DS+0x5920 ===")
    # fn 0x22614 is stored at DS+0x591c and the counter address at DS+0x5920:
    # dump the 8-byte pair region and every code ref to 0x591c/0x5920 done via
    # a register base (mov reg,[base+disp]).
    for x in ins:
        for o in x.operands:
            if o.type == X86_OP_MEM and o.mem.base and \
                    0x591c <= o.mem.disp - DS <= 0x5924:
                print(f"   {x.address:#08x} {x.mnemonic} {x.op_str} "
                      f"base={RN.get(o.mem.base, o.mem.base)}")


if __name__ == "__main__":
    main()
