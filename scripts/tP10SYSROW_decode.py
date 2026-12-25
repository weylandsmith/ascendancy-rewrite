#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SYSVIEW-remnant(d): decode the system-view list-window message handler
from the SAVE's RUNTIME code bytes (tNOTATION-1 law: never read a data
immediate out of work/ascend_restored.bin).

Why this exists: the BatListWnd message handler region 0x16741.. disassembles
into garbage out of work/ascend_restored.bin (the restored image's aligned-u32
rewrite corrupts instruction bodies, BLOCKED.md tNOTATION-1 defect (a)), and
its jump table at 0x1b94 reads 0x70001/0x980208c3 out of the image. The save's
runtime code bytes are ground truth.

Derivation of H and P0 is verbatim from scripts/tP9MUSICPORT_decode.py.

Usage:
  tP10SYSROW_decode.py disasm START [START...]      recursive descent
  tP10SYSROW_decode.py words ADDR [N]               runtime u32 dump
  tP10SYSROW_decode.py bytes ADDR N                 runtime byte dump
  tP10SYSROW_decode.py callers ADDR                 E8/E9 call+jmp census in
                                                    the code span
Run under /home/hrethric/tools/revenv/bin/python.
"""
import glob
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
DS_LIMIT = 0x82BB0


def load():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime)
    mem = zipfile.ZipFile(fs[-1]).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        raise RuntimeError(f"BDA header shift not unique ({hs})")
    H = hs[0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0, os.path.basename(fs[-1])


MEM, H, P0, SAVE = load()
CODE = MEM[P0 + H + CODE_LO: P0 + H + CODE_HI]


def rt(addr, n):
    """Runtime bytes at code-relative address `addr` (linear==file offset
    convention for the code span)."""
    return MEM[P0 + H + addr: P0 + H + addr + n]


def annotate(ins):
    out = []
    for op in ins.operands:
        if op.type == 3 and op.mem.base == 0 and op.mem.index == 0:
            d = op.mem.disp & 0xFFFFFFFF
            if d >= DS:
                out.append(f"[DS {d - DS:#x}]")
            elif d >= DS_LIMIT:
                out.append(f"[DS {d - DS_LIMIT:#x}*(img)]")
            else:
                out.append(f"[{d:#x}?]")
        elif op.type == 2:
            v = op.imm & 0xFFFFFFFF
            if DS <= v < DS + 0x200000:
                out.append(f"imm->DS {v - DS:#x}")
            elif DS_LIMIT <= v < DS_LIMIT + 0x200000:
                out.append(f"imm->DS {v - DS_LIMIT:#x}*(img)")
    return " ".join(out)


def guest_to_file(v):
    """A code-address operand in the RUNTIME image is a GUEST address; the
    blob index is guest + H, so file-offset = guest - P0 - H."""
    return v - P0 - H


def jump_table(disp, n=6):
    """Resolve a `jmp dword cs:[eax*4 + disp]` table. disp is a GUEST address
    (verified 2026-12-25: the 0x16782 table's entries decode to code guest
    addresses only after adding H; reading them blob-indexed-as-guest gives
    garbage)."""
    idx = disp + H
    out = []
    for i in range(n):
        v = struct.unpack_from("<I", MEM, idx + 4 * i)[0]
        out.append((i, v, guest_to_file(v) if P0 <= v < P0 + 0x400000 else None))
    return out


def disasm(starts, lo=None, hi=None, depth_tables=True):
    lo = lo or CODE_LO
    hi = hi or CODE_HI
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    seen, out = set(), {}
    tables = {}
    work = list(starts)
    while work:
        s = work.pop()
        if s in seen or not (lo <= s < hi):
            continue
        seen.add(s)
        seq = []
        for ins in md.disasm(rt(s, hi - s), s):
            seq.append(ins)
            m = ins.mnemonic
            if m == "jmp":
                if "[" in ins.op_str and depth_tables:
                    disp = ins.operands[0].mem.disp & 0xFFFFFFFF
                    ents = jump_table(disp)
                    good = [e for e in ents if e[2] is not None]
                    if good:
                        tables[s] = ents
                        for _, _, f in good:
                            work.append(f)
                        break
                try:
                    work.append(int(ins.op_str, 16))
                except ValueError:
                    pass
                break
            if m in ("ret", "retf"):
                break
            if m.startswith("j"):
                try:
                    work.append(int(ins.op_str, 16))
                except ValueError:
                    pass
        if seq:
            out[s] = seq
    out["__TABLES__"] = tables
    return out


def show_table(addr, n):
    print(f"--- jump/data table @runtime {addr:#x} ---")
    for i in range(n):
        v = struct.unpack_from("<I", rt(addr + 4 * i, 4))[0]
        print(f"  {addr + 4 * i:#07x} -> {v:#07x}")


def callers(target):
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    hits = []
    a = CODE_LO
    while a < CODE_HI - 6:
        b = CODE[a - CODE_LO]
        if b in (0xE8, 0xE9):
            rel = struct.unpack_from("<i", CODE, a - CODE_LO + 1)[0]
            if a + 5 + rel == target:
                hits.append((a, "call" if b == 0xE8 else "jmp"))
        a += 1
    return hits


if __name__ == "__main__":
    mode = sys.argv[1]
    print(f"# save={SAVE} H={H:#x} P0={P0:#x}")
    if mode == "disasm":
        args = [int(x, 16) for x in sys.argv[2:]]
        bs = disasm(args)
        tables = bs.pop("__TABLES__", {})
        for s in sorted(bs):
            print(f"--- block @0x{s:x} ---")
            for ins in bs[s]:
                note = annotate(ins)
                print(f"  {ins.address:05x}  {ins.bytes.hex():<10} "
                      f"{ins.mnemonic} {ins.op_str}"
                      + (f"   ; {note}" if note else ""))
                if ins.address in tables:
                    for i, guest, foff in tables[ins.address]:
                        print(f"      table[{i}] guest={guest:#x} "
                              f"fileoff={foff if foff is None else hex(foff)}")
    elif mode == "words":
        a = int(sys.argv[2], 16)
        n = int(sys.argv[3]) if len(sys.argv) > 3 else 16
        for i in range(n):
            v = struct.unpack_from("<I", rt(a + 4 * i, 4))[0]
            print(f"  {a + 4 * i:#07x} {v:#010x} {v}")
    elif mode == "bytes":
        a, n = int(sys.argv[2], 16), int(sys.argv[3])
        print(rt(a, n).hex())
    elif mode == "callers":
        t = int(sys.argv[2], 16)
        for a, kind in callers(t):
            print(f"  {a:#07x} {kind} {t:#x}")
        print(f"  total {len(callers(t))}")
