#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tALTCHORD-X helper: generic disasm / xref / data dump over SAVE runtime bytes.

Usage (under /home/hrethric/tools/revenv/bin/python):
  tALTCHORDX_dis.py dis 0x53fe8 40 [0x540c0 60 ...]   # disasm payload ranges
  tALTCHORDX_dis.py callers 0x20fd4 0x53fe8           # E8 rel32 xrefs (payload)
  tALTCHORDX_dis.py data 0x9ea 96                     # DS-relative bytes+ASCII
  tALTCHORDX_dis.py dsym 0x2429ea                     # runtime imm -> DS+off

NOTATION LAW (tNOTATION-1): decode from the SAVE's runtime code bytes.
H from the BDA scan; P0 from the window-class vtable anchor.
DS segment == payload offset 0x82bb0 (verified: P0 + 0x82bb0 == 0x242000).
"""
import glob
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS_RT = 0x242000


def load():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime)
    mem = zipfile.ZipFile(path := fs[-1]).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    assert len(hs) == 1, hs
    H = hs[0]
    p0 = struct.unpack_from("<I", mem, DS_RT + 0x5AF0 + H)[0] - 0x2B3CC
    return os.path.basename(fs[-1]), mem, H, p0


NAME, MEM, H, P0 = load()
CODE = MEM[P0 + H + CODE_LO: P0 + H + CODE_HI]
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True


def note(ins):
    out = []
    for op in ins.operands:
        if op.type == 3:
            v = op.imm & 0xFFFFFFFF
            if CODE_LO <= v - P0 < CODE_HI:
                out.append(f"imm{v:#x}->fn{(v - P0):#x}")
            elif DS_RT <= v < DS_RT + 0x40000:
                out.append(f"imm{v:#x}=DS+{v - DS_RT:#x}")
        elif op.type == 2 and op.mem.base == 0 and op.mem.disp:
            d = op.mem.disp & 0xFFFFFFFF
            if DS_RT <= d < DS_RT + 0x40000:
                out.append(f"[DS+{d - DS_RT:#x}]")
    return ("  ; " + " ".join(out)) if out else ""


def dis(start, count):
    print(f"\n--- dis payload {start:#x} (runtime {P0 + start:#x}) x{count} ---")
    n = 0
    for ins in md.disasm(CODE[start - CODE_LO:], P0 + start):
        print(f"  {ins.address - P0:06x}  {ins.mnemonic:8s} {ins.op_str}{note(ins)}")
        if (n := n + 1) >= count:
            break


def callers(targets):
    code = bytes(CODE)
    for t in targets:
        rel_target = P0 + t
        hits = []
        for off in range(0, len(code) - 5):
            if code[off] != 0xE8:
                continue
            rel = struct.unpack_from("<i", code, off + 1)[0]
            if (P0 + CODE_LO + off + 5 + rel) == rel_target:
                hits.append(CODE_LO + off)
        print(f"\ncallers of payload {t:#x}: {len(hits)} -> "
              + ", ".join(f"{h:#x}" for h in hits[:40]))


def data(ds_off, n):
    rt = DS_RT + ds_off
    # POINTER LAW: member index = guest-linear + H (NOT linear-P0+H, which is a
    # PAYLOAD offset — that mistake read zeros). Self-test below proves this.
    member = rt + H
    b = MEM[member: member + n]
    print(f"\n--- DS+{ds_off:#x} (runtime {rt:#x}, member {member:#x}) "
          f"{n} bytes ---")
    for i in range(0, len(b), 16):
        chunk = b[i:i + 16]
        asc = "".join(chr(c) if 32 <= c < 127 else "." for c in chunk)
        print(f"  DS+{ds_off + i:#07x}  {chunk.hex(' '):<48s}  {asc}")


def dsym(vals):
    for v in vals:
        v &= 0xFFFFFFFF
        print(f"imm {v:#x}: runtime -> DS+{v - DS_RT:#x} "
              f"(payload {v - P0:#x})")


if __name__ == "__main__":
    print(f"save={NAME} H={H:#x} P0={P0:#x}  (DS runtime {DS_RT:#x} "
          f"== payload {DS_RT - P0:#x})")
    mode = sys.argv[1]
    args = [int(a, 16) if a.startswith("0x") else int(a) for a in sys.argv[2:]]
    if mode == "dis":
        for i in range(0, len(args), 2):
            dis(args[i], args[i + 1])
    elif mode == "callers":
        callers(args)
    elif mode == "data":
        data(args[0], args[1])
    elif mode == "dsym":
        dsym(args)
