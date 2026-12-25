#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SYSROW-DCLICK-A: find code refs to a displacement with ANY base
(the queue fields at mgr+0x422c/0x44aa/0x44ac are indexed-disp, so the
base==0 xref tool misses them).

Usage: tP10SYSROW2_dispx.py DISP [DISP...]   # absolute disp32, hex
Run under /home/hrethric/tools/revenv/bin/python.
"""
import sys

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
import tP10SYSROW_decode as D  # noqa: E402

targets = {int(a, 16) for a in sys.argv[1:]}
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True
hits = {}
a = D.CODE_LO
while a < D.CODE_HI - 6:
    off = a - D.CODE_LO
    try:
        for ins in md.disasm(D.CODE[off:off + 15], a):
            for op in ins.operands:
                if op.type == 3 and (op.mem.disp & 0xFFFFFFFF) in targets:
                    hits.setdefault(op.mem.disp & 0xFFFFFFFF, []).append(
                        (a, ins.mnemonic + " " + ins.op_str))
            break
    except Exception:
        pass
    a += 1

for k in sorted(hits):
    print(f"== disp {k:#x}: {len(hits[k])} refs")
    for addr, s in hits[k]:
        print(f"   {addr:#07x} {s}")
if not hits:
    print("no refs")
