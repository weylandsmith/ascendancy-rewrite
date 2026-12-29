#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tALTCHORD-X: NAME the two loop-exit teardown calls of pump fn 0x20fd4.

Task (docs/STATE.md NEXT ACTION tALTCHORD-X step 1): the vendor's Alt-X arm
0x54dc7 clears [0x660c], the guard at 0x217d5 stops looping, the cfg save runs
at 0x217e3, and then the pump makes EXACTLY TWO calls before returning:
    0x217ef  call 0x53fe8     (eax=0x9ea, edx=0)
    0x217fb  call 0x20778     (eax = esp+0x418 -> a 0x418-byte stack blob)
Naming them is the predicate the campaign-rail Alt-X port needs (D46: no
resolver-as-trigger quit path).

NOTATION LAW (tNOTATION-1): decode from the SAVE's runtime code bytes, never
from work/ascend_restored.bin. H from the BDA scan, P0 from the window-class
vtable anchor (DS 0x5af0 entry0 == P0 + 0x2b3cc). Data immediates are reported
BOTH as runtime-linear and as P0-subtracted payload offsets so a jumptable
target is never mistaken for a file offset (tP20B F12c trap).

Run under /home/hrethric/tools/revenv/bin/python. EXIT 0 always.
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


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        raise RuntimeError(f"{path}: BDA header shift not unique ({hs})")
    return mem, hs[0]


def main():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime)
    mem, H = save_mem(fs[-1])
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    print(f"save={os.path.basename(fs[-1])} H={H:#x} P0={p0:#x}")
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]

    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True

    def note(ins):
        """Annotate absolute operands: runtime-linear vs payload offset."""
        out = []
        for op in ins.operands:
            if op.type == 3:  # imm
                v = op.imm & 0xFFFFFFFF
                if CODE_LO <= v < CODE_HI:
                    out.append(f"imm{v:#x}=CODE")
                elif v >= 0x1000:
                    out.append(f"imm{v:#x}")
            elif op.type == 3 - 1 and op.mem.base == 0 and op.mem.disp:
                d = op.mem.disp & 0xFFFFFFFF
                if DS <= d < DS + 0x82BB0:
                    out.append(f"[{d:#x}]")
        return "  ; " + " ".join(out) if out else ""

    def disasm(start, count, label):
        print(f"\n=== {label} @ payload {start:#x} "
              f"(runtime {p0 + start:#x}) ===")
        n = 0
        for ins in md.disasm(code[start - CODE_LO:], p0 + start):
            print(f"  {ins.address - p0:06x}  {ins.mnemonic:8s} "
                  f"{ins.op_str}{note(ins)}")
            n += 1
            if n >= count:
                break

    # Step 1: the two teardown callees, and the call site for context.
    disasm(0x217d0, 22, "TEARDOWN SITE (pump fn 0x20fd4 tail)")
    disasm(0x53fe8, 60, "TEARDOWN CALL 1  fn 0x53fe8(eax=0x9ea, edx=0)")
    disasm(0x20778, 60, "TEARDOWN CALL 2  fn 0x20778(eax=esp+0x418)")

    # Step 2: what the caller of 0x20fd4 does on return.
    disasm(0x2180c, 24, "AFTER 0x20fd4's ret (0x2180c block)")


if __name__ == "__main__":
    try:
        main()
    except Exception as e:  # noqa: BLE001
        print(f"ERROR {type(e).__name__}: {e}")
    sys.exit(0)
