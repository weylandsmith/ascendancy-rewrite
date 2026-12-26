#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SHIPCMD-L2: raw-byte census of WRITES to BatControlWnd fields +0xb9
(panel mode), +0xba (detail-row filter), +0xab (selection kind), +0xac
(selected record) across the code span, decoded with capstone at each hit.

Why raw-byte scanning instead of a linear walk: a linear capstone pass over
13 KB of this family DESYNCS (multi-byte immediates / padding — same defect
that makes the restored image unusable here), which is why a disasm-filtered
census returned nothing. ModR/M encodings for `[reg + disp32]` with mod=10
are matched on the disp bytes directly, then each hit is disassembled in
isolation to recover mnemonic + register, and only DESTINATION writes are
kept (opcode families that store: 88/89 r-m, c6/c7 /0 imm, 80/81 /0,/4,/6..
and fe/ff /0,/1 for inc/dec).

Run under /home/hrethric/tools/revenv/bin/python. EXIT 0 always.
"""
import struct
import sys

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
import tP10SHIPL2_decode as D  # noqa: E402
from capstone import Cs, CS_ARCH_X86, CS_MODE_32  # noqa: E402

CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
# opcode -> (needs_rex_w, comment)
STORE_OPS = {0x88: "mov rm,r8", 0x89: "mov rm,r32",
             0xc6: "mov rm,imm8", 0xc7: "mov rm,imm32",
             0x80: "op rm,imm8", 0x81: "op rm,imm32",
             0xfe: "inc/dec rm(byte)", 0xff: "inc/dec rm"}
# for 80/81 the /digit selects the op; only these mutate the destination
MUTATING_DIGITS = {0x80: {0, 1, 2, 3, 4, 5}, 0x81: {0, 1, 2, 3, 4, 5},
                   0xfe: {0, 1}, 0xff: {0, 1}, 0xc6: {0}, 0xc7: {0}}


def scan(fields):
    code = D.rt(CODE_LO, CODE_HI - CODE_LO)
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    hits = []
    for disp in fields:
        dispb = struct.pack("<I", disp)
        start = 0
        while True:
            i = code.find(dispb, start)
            if i < 0:
                break
            start = i + 1
            if i < 2:
                continue
            op = code[i - 2]
            modrm = code[i - 1]
            mod, reg, rm = modrm >> 6, (modrm >> 3) & 7, modrm & 7
            if mod != 2 or rm == 4:      # [reg+disp32] only, no SIB
                continue
            if op not in STORE_OPS:
                continue
            if op in MUTATING_DIGITS and reg not in MUTATING_DIGITS[op]:
                continue                 # cmp/test, not a write
            va = CODE_LO + i - 2
            ins = next(md.disasm(D.rt(va, 16), va), None)
            if ins is None:
                continue
            first = ins.op_str.split(",")[0]
            if f"0x{disp:x}]" not in first:
                continue                 # disp belongs to the source operand
            hits.append((va, disp, f"  {va:05x}  {ins.bytes.hex():<12} "
                                   f"{ins.mnemonic} {ins.op_str}"))
    return hits


if __name__ == "__main__":
    print(f"# save={D.SAVE} H={D.H:#x} P0={D.P0:#x}")
    fields = {"+0xb9": 0xb9, "+0xba": 0xba, "+0xab": 0xab, "+0xac": 0xac}
    hits = scan(list(fields.values()))
    byf = {}
    for va, disp, line in hits:
        byf.setdefault(disp, []).append((va, line))
    for name, disp in fields.items():
        rows = sorted(byf.get(disp, []))
        print(f"\n## writes to [reg{name}]: {len(rows)}")
        for va, line in rows:
            print(line)
