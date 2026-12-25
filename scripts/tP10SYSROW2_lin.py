#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SYSROW-DCLICK-A: bounded LINEAR disassembly of the 0x15xxx/0x16xxx
BatControlWnd family from the SAVE's runtime code bytes, plus targeted grep.

Why a second script: tP10SYSROW_decode.py's `disasm` is recursive-descent and
explodes on this family (the handlers are huge switch bodies). Here you name a
range and get lines, optionally filtered, so dumps stay bounded (context law).

Usage (all under /home/hrethric/tools/revenv/bin/python):
  tP10SYSROW2_lin.py dump START END [grep-regex]
  tP10SYSROW2_lin.py table GUEST_ADDR N        # jump/data table, +H biased
  tP10SYSROW2_lin.py xref DISP [LO HI]          # insns referencing a DS disp32
Run under /home/hrethric/tools/revenv/bin/python.
"""
import re
import sys

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
import tP10SYSROW_decode as D  # noqa: E402


def md():
    m = Cs(CS_ARCH_X86, CS_MODE_32)
    m.detail = True
    return m


def dump(lo, hi, pat=None):
    out = []
    for ins in md().disasm(D.rt(lo, hi - lo), lo):
        note = D.annotate(ins)
        line = (f"  {ins.address:05x}  {ins.bytes.hex():<10} "
                f"{ins.mnemonic} {ins.op_str}"
                + (f"   ; {note}" if note else ""))
        if pat is None or re.search(pat, line):
            out.append(line)
    return out


if __name__ == "__main__":
    mode = sys.argv[1]
    print(f"# save={D.SAVE} H={D.H:#x} P0={D.P0:#x}")
    if mode == "dump":
        lo, hi = int(sys.argv[2], 16), int(sys.argv[3], 16)
        pat = sys.argv[4] if len(sys.argv) > 4 else None
        lines = dump(lo, hi, pat)
        print("\n".join(lines))
        print(f"# {len(lines)} lines shown (range {lo:#x}..{hi:#x})")
    elif mode == "table":
        a = int(sys.argv[2], 16)
        n = int(sys.argv[3])
        for i, guest, foff in D.jump_table(a, n):
            print(f"  [{i}] guest={guest:#07x} file={'' if foff is None else hex(foff)}")
