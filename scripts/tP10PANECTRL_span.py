#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-PANECTRLS: LINEAR disassembly of a code span from the SAVE's runtime
bytes (tNOTATION-1 law: never read a data immediate out of
work/ascend_restored.bin).

Companion to scripts/tP10SYSROW_decode.py (recursive descent), which floods
context when you only want a fixed range. Loader/H/P0 derivation is imported
verbatim from that module so both agree on the address model.

Usage:
  tP10PANECTRL_span.py span START END [START END ...]   linear disasm, hex bytes
  tP10PANECTRL_span.py callers ADDR                     E8/E9 j-edge census
  tP10PANECTRL_span.py words ADDR N                     runtime u32 dump
Run under /home/hrethric/tools/revenv/bin/python.
"""
import sys

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
from tP10SYSROW_decode import (MEM, H, P0, SAVE, CODE_LO, CODE_HI,  # noqa: E402
                               rt, annotate)

MD = Cs(CS_ARCH_X86, CS_MODE_32)
MD.detail = True


def span(lo, hi):
    out = []
    for ins in MD.disasm(rt(lo, hi - lo), lo):
        an = annotate(ins)
        out.append(f"  {ins.address:05x}  {ins.bytes.hex():<20} "
                   f"{ins.mnemonic} {ins.op_str}"
                   + (f"   ; {an}" if an else ""))
    return out


def callers(target):
    """Census of E8 call / E9 jmp whose displacement lands on `target`."""
    hits = []
    code = rt(CODE_LO, CODE_HI - CODE_LO)
    for i in range(len(code) - 5):
        op = code[i]
        if op in (0xE8, 0xE9):
            rel = int.from_bytes(code[i + 1:i + 5], "little", signed=True)
            if CODE_LO + i + 5 + rel == target:
                hits.append(CODE_LO + i)
    return hits


def words(addr, n):
    import struct
    return [f"+0x{4*i:02x} {struct.unpack_from('<I', MEM, P0 + H + addr + 4*i)[0]:#010x}"
            for i in range(n)]


if __name__ == "__main__":
    mode = sys.argv[1]
    if mode == "span":
        a = sys.argv[2:]
        for i in range(0, len(a), 2):
            lo, hi = int(a[i], 16), int(a[i + 1], 16)
            print(f"--- span {lo:#x}..{hi:#x} (save={SAVE} H={H:#x} P0={P0:#x}) ---")
            print("\n".join(span(lo, hi)))
    elif mode == "callers":
        t = int(sys.argv[2], 16)
        cs = callers(t)
        print(f"callers of {t:#x}: {len(cs)}")
        for c in cs:
            print(f"  {c:#x}")
    elif mode == "words":
        print("\n".join(words(int(sys.argv[2], 16), int(sys.argv[3]))))
