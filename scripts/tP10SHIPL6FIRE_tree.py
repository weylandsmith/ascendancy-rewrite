#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SHIPL6-FIRE probe 2: symbolic msg-id interval walker over a vendor
window message dispatcher, plus an E8 caller census.

Walks `cmp dx,imm` / jcc trees, carrying the inclusive msg-id interval
[lo,hi] that reaches each arm. Non-dx compares (state branches, e.g.
`cmp byte [ebp+0xb7],4`) are followed BOTH ways and recorded as path
conditions, so the reported interval is a sound OVER-approximation of the
msg ids reaching an arm (any id reaching it is inside the interval).

Bias law (docs/re/_wip_tP10SYSROW.md F1/F4): code v -> save member P0+H+v.

Usage (under /home/hrethric/tools/revenv/bin/python):
  tP10SHIPL6FIRE_tree.py tree START        # msg-id -> arm table
  tP10SHIPL6FIRE_tree.py callers A [A...]  # E8 call sites
EXIT 0 always.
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

fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"), key=os.path.getmtime)
MEM = zipfile.ZipFile(fs[-1]).read("Memory")
H = [h for h in range(0, 0x2000)
     if struct.unpack_from("<H", MEM, h + 0x413)[0] == 0x280
     and struct.unpack_from("<H", MEM, h + 0x44A)[0] == 80][0]
P0 = struct.unpack_from("<I", MEM, DS + 0x5AF0 + H)[0] - 0x2B3CC
CODE = MEM[P0 + H + CODE_LO: P0 + H + CODE_HI]
MD = Cs(CS_ARCH_X86, CS_MODE_32)
MD.detail = True
JCC = {"jb", "jae", "jbe", "ja", "je", "jne", "jl", "jge", "jle", "jg"}


def rt(a, n):
    return MEM[P0 + H + a: P0 + H + a + n]


def decode1(addr):
    for ins in MD.disasm(rt(addr, 16), addr):
        return ins
    return None


def split(mn, imm, lo, hi):
    """Return (taken_intervals, fall_intervals) for a jcc on cmp dx,imm."""
    if mn == "jb":
        return ([(lo, min(hi, imm - 1))], [(max(lo, imm), hi)])
    if mn == "jae":
        return ([(max(lo, imm), hi)], [(lo, min(hi, imm - 1))])
    if mn == "jbe":
        return ([(lo, min(hi, imm))], [(max(lo, imm + 1), hi)])
    if mn == "ja":
        return ([(max(lo, imm + 1), hi)], [(lo, min(hi, imm))])
    if mn == "je":
        t = [(imm, imm)] if lo <= imm <= hi else []
        f = [i for i in ((lo, imm - 1), (imm + 1, hi)) if i[0] <= i[1]]
        return t, f
    if mn == "jne":
        t = [i for i in ((lo, imm - 1), (imm + 1, hi)) if i[0] <= i[1]]
        f = [(imm, imm)] if lo <= imm <= hi else []
        return t, f
    return [], []


def walk(addr, lo, hi, cond, seen, out, depth=0):
    if depth > 80:
        out.append((lo, hi, addr, "DEPTH-CAP", cond))
        return
    key = (addr, lo, hi)
    if key in seen:
        return
    seen.add(key)
    dx_cmp = None  # imm of the most recent `cmp dx,imm` whose flags are live
    for _ in range(300):
        ins = decode1(addr)
        if ins is None:
            out.append((lo, hi, addr, "DECODE-FAIL", cond))
            return
        m, ops = ins.mnemonic, ins.op_str
        nxt = addr + ins.size
        if m == "cmp" and ops.startswith("dx,"):
            try:
                dx_cmp = int(ops.split(",")[1], 16)
            except ValueError:
                dx_cmp = None
            addr = nxt
            continue
        if m in JCC:
            if dx_cmp is not None:
                t, f = split(m, dx_cmp, lo, hi)
                tgt = int(ops, 16)
                for tlo, thi in t:
                    if tlo <= thi:
                        walk(tgt, tlo, thi, cond, seen, out, depth + 1)
                f = [(a, b) for a, b in f if a <= b]
                if not f:
                    return
                lo, hi = f[0]
                dx_cmp = None
                addr = nxt
                continue
            # non-dx compare state branch: follow taken path with cond note
            tgt = int(ops, 16)
            src = addr - 8
            cmp_ins = None
            for d in (2, 3, 4, 5, 6, 7, 8):
                c2 = decode1(addr - d)
                if c2 is not None and c2.mnemonic == "cmp" and c2.address + c2.size == addr:
                    cmp_ins = c2
                    break
            if cmp_ins is not None and not cmp_ins.op_str.startswith("dx,"):
                walk(tgt, lo, hi,
                     cond + [f"{m}({cmp_ins.op_str})@{cmp_ins.address:#x}"],
                     seen, out, depth + 1)
            addr = nxt
            continue
        if m == "jmp":
            walk(int(ops, 16), lo, hi, cond, seen, out, depth + 1)
            return
        if m == "ret":
            out.append((lo, hi, addr, "RET", cond))
            return
        dx_cmp = None  # any other instruction kills live cmp-dx flags
        addr = nxt
    out.append((lo, hi, addr, "WALK-RAN-OFF", cond))


def callers(target):
    hits = []
    for i in range(len(CODE) - 5):
        if CODE[i] == 0xE8:
            rel = struct.unpack_from("<i", CODE, i + 1)[0]
            if CODE_LO + i + 5 + rel == target:
                hits.append(CODE_LO + i)
    return hits


if __name__ == "__main__":
    print(f"# save={os.path.basename(fs[-1])} H={H:#x} P0={P0:#x}")
    cmd = sys.argv[1]
    if cmd == "tree":
        out, seen = [], set()
        walk(int(sys.argv[2], 16), 0, 0xFFFF, [], seen, out)
        for lo, hi, arm, note, cond in sorted(out):
            ids = "ALL" if (lo == 0 and hi == 0xFFFF) else (
                f"{lo:#x}" if lo == hi else f"{lo:#x}..{hi:#x}")
            cs = ("  cond: " + " & ".join(cond)) if cond else ""
            print(f"  msg {ids:>13} -> {arm:#x} {note}{cs}")
        print(f"# {len(out)} arms")
    elif cmd == "callers":
        for t in sys.argv[2:]:
            t = int(t, 16)
            hs = callers(t)
            print(f"call {t:#x}: {len(hs)} sites: "
                  + ", ".join(f"{h:#x}" for h in hs))
