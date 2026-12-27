#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-PANECTRLS: ABSOLUTE-DS write/read census from the save's runtime code
bytes. tNOTATION1_writes.py censuses [base+disp] FIELD offsets; the system
round-actor byte is an ABSOLUTE DS operand (mov cl, byte [0x2b658e] =
DS 0x7458e), which that tool reports as 0 by construction. This censuses
absolute-form operands only.

RESYNC LAW (measured here): a single linear md.disasm() over the whole code
span STOPS at the first data-in-code gap — 36,724 of 140,190 instructions,
silently. Decode in 16-byte windows and step one byte when a window decodes
nothing (the tNOTATION1_sitetab.py pattern), or the census has a huge blind
spot.

Usage: tP10PANECTRL_abs.py DSOFF [DSOFF...]   (e.g. 0x7458e)
Run under /home/hrethric/tools/revenv/bin/python.
"""
import sys

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
from tP10SYSROW_decode import MEM, H, P0, SAVE, CODE_LO, CODE_HI, rt  # noqa: E402

DS = 0x242000
NON_STORE = {"cmp", "test", "scasb", "scasd", "fld", "fldenv", "fxam"}

MD = Cs(CS_ARCH_X86, CS_MODE_32)
MD.detail = True


def main(targets):
    writes = {t: [] for t in targets}
    reads = {t: [] for t in targets}
    n = 0
    code = rt(CODE_LO, CODE_HI - CODE_LO)
    a = CODE_LO
    while a < CODE_HI:
        got = False
        for ins in MD.disasm(bytes(code[a - CODE_LO:a - CODE_LO + 16]), a):
            got = True
            a = ins.address + ins.size
            n += 1
            memops = [o for o in ins.operands
                      if o.type == 3 and o.mem.base == 0
                      and o.mem.index == 0 and o.mem.scale in (0, 1)]
            for op in memops:
                d = op.mem.disp & 0xFFFFFFFF
                if not (DS <= d < DS + 0x200000):
                    continue
                off = d - DS
                if off not in targets:
                    continue
                # Destination = first operand when it is the same absolute
                # operand (cmp/test never write).
                is_store = (ins.mnemonic not in NON_STORE and
                            ins.operands[0] is op)
                (writes if is_store else reads)[off].append(
                    (ins.address, ins.mnemonic, ins.bytes.hex(), ins.op_str))
        if not got:
            a += 1
    print(f"save={SAVE} insns={n}")
    for t in targets:
        print(f"\n== DS {t:#x}: WRITES {len(writes[t])} READS {len(reads[t])} ==")
        for a2, mn, by, ops in writes[t]:
            print(f"  W {a2:#07x}  {by:<18} {mn} {ops}")
        for a2, mn, by, ops in reads[t][:60]:
            print(f"  R {a2:#07x}  {by:<18} {mn} {ops}")
        if len(reads[t]) > 60:
            print(f"  ... {len(reads[t]) - 60} more reads")


if __name__ == "__main__":
    main([int(a, 16) for a in sys.argv[1:]])
