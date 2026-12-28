#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19d step 8: WHO WRITES the race-record colour byte (row +2 of the stride-
0x1ee diplo/race table at runtime 0x12e16, DS 0x254e18)?

The strip's face family is 20 + 5*row[+2] (producer 0x32000, measured). So the
port needs the byte's PRODUCER, not just its consumer. This script walks the
whole code span with capstone and prints every instruction that WRITES a byte
whose effective address contains an immediate in the race-table range
(0x254e16..0x254e16+7*0x1ee), classified store vs load, so the writer of +2
(0x254e18) can be named.

Also prints, for the banked saves, the row+2 vector next to the row+1 specnum
roster — to test whether row+2 is (a) a permutation of 0..count-1, (b) equal to
the static per-species byte table, or (c) an unassigned/random shuffle.
"""
import glob
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
RACE_LO, RACE_HI = 0x254E16, 0x254E16 + 7 * 0x1EE


def main():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"), key=os.path.getmtime)
    mem = zipfile.ZipFile(fs[-1]).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    stores, loads = [], []
    for ins in md.disasm(code, CODE_LO):
        hit = None
        for op in ins.operands:
            if op.type == X86_OP_IMM and RACE_LO <= op.imm <= RACE_HI:
                hit = ("imm", op.imm)
                break
            if op.type == X86_OP_MEM:
                disp = op.mem.disp
                if disp and RACE_LO - 0x800 <= disp <= RACE_HI:
                    hit = ("disp", disp)
                    break
        if not hit:
            continue
        # store if the MEMORY operand is the destination (operand 0 for mov/stos)
        mem_is_dst = bool(ins.operands) and ins.operands[0].type == X86_OP_MEM \
            and ins.mnemonic.split()[0] in (
                "mov", "mov byte", "mov word", "mov dword", "or", "and", "xor",
                "add", "sub", "inc", "dec", "stos", "rep", "movzx", "movsx")
        rec = f"{ins.address:#07x}  {ins.mnemonic} {ins.op_str}   [{hit[0]} {hex(hit[1])}]"
        (stores if mem_is_dst else loads).append(rec)
    print(f"WRITES touching the race table immediate range: {len(stores)}")
    for s in stores:
        print("  W " + s)
    print(f"\nREADS (count only, first 40): {len(loads)}")
    for s in loads[:40]:
        print("  R " + s)

    # ---- row+2 vector across the banked saves -----------------------------
    sys.path.insert(0, os.path.join(ROOT, "scripts"))
    from r1_sav_scan import build_anchors, find_base
    pay = open(f"{ROOT}/work/ascend_payload.bin", "rb").read()
    dirs = sorted(glob.glob(f"{ROOT}/work/r1/save-bank-*")) + [f"{ROOT}/work/r1/playcap"]
    print("\nrow+2 colour vector per banked save (owner idx / specnum / colour):")
    seen = {}
    for d in dirs:
        sd = os.path.join(d, "save")
        if not os.path.isdir(sd):
            continue
        f = sorted(glob.glob(os.path.join(sd, "*.sav")))
        if not f:
            continue
        m = zipfile.ZipFile(f[-1]).read("Memory")
        votes, _ = find_base(m, build_anchors(pay))
        if not votes:
            continue
        B = votes.most_common(1)[0][0]
        rows = [m[B + 0x82BB0 + RACE_LO - DS + 0x1EE * i:
                  B + 0x82BB0 + RACE_LO - DS + 0x1EE * (i + 1)] for i in range(7)]
        owner = [struct.unpack_from("<H", r, 0)[0] for r in rows]
        spec = [r[1] for r in rows]
        col = [r[2] for r in rows]
        key = (tuple(owner), tuple(spec), tuple(col))
        seen.setdefault(key, []).append(os.path.basename(d))
    for (owner, spec, col), src in seen.items():
        live = [i for i, o in enumerate(owner) if o != 0xFFFF]
        print(f"  n={len(src):2d} owner={list(owner)} spec={list(spec)} colour={list(col)}")
        print(f"        live rows {live}; colour[live]={ [col[i] for i in live] }"
              f" permutation-of-0..n-1? {sorted(col[i] for i in live) == list(range(len(live)))}")
        print(f"        banks: {src[:6]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
