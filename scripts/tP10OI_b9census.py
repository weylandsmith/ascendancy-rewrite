#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-OTHERITEMS: census every code site in the runtime code span that READS
or WRITES a memory operand with displacement 0xb9 (the BatControlWnd
object-list MODE byte: 1 = My^Items, 4 = Other^Items), and every site reading
displacement 0x67 / 0x6b (the child-shape array + count the mode switch's
redraw fn 0x16cf0 walks).

Why a byte census and not a Ghidra xref: tNOTATION-1 — data immediates in
work/ascend_restored.bin are corrupted by the aligned-u32 rewrite; the SAVE's
runtime code bytes are ground truth.

Usage (under /home/hrethric/tools/revenv/bin/python):
  tP10OI_b9census.py [DISP ...]     default DISP = b9 67 6b
"""
import sys

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
from tP10SYSROW_decode import CODE_LO, CODE_HI, rt, annotate, SAVE, H, P0  # noqa: E402

MD = Cs(CS_ARCH_X86, CS_MODE_32)
MD.detail = True


def census(disp):
    code = rt(CODE_LO, CODE_HI - CODE_LO)
    hits = []
    # Decode the whole span linearly ONCE per disp (cheap enough: 0x6E000 bytes)
    for ins in MD.disasm(code, CODE_LO):
        for op in ins.operands:
            if op.type == 3:
                m = op.mem
                d = m.disp & 0xFFFFFFFF
                if d == disp and m.base != 0 and m.index == 0:
                    an = annotate(ins)
                    hits.append(f"  {ins.address:05x}  {ins.mnemonic} "
                                f"{ins.op_str}   ; {an}")
                    break
    return hits


if __name__ == "__main__":
    disps = [int(a, 16) for a in sys.argv[1:]] or [0xb9, 0x67, 0x6b]
    print(f"save={SAVE} H={H:#x} P0={P0:#x} code {CODE_LO:#x}..{CODE_HI:#x}")
    for d in disps:
        hs = census(d)
        print(f"\n=== disp +0x{d:x}: {len(hs)} sites ===")
        print("\n".join(hs))
