#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19e: what IS the RACECONTROLS control record's +0xa field?

F16 measured +0xa = 5 for exactly the four in-count slots and 0 for the three
out-of-count ones, and called it "still unexplained; candidate reading: a
state/kind enum where 5 = initialised-visible. NOT claimed."

This tool tests the ENUM hypothesis against the code. Method: find every
function in the code span that touches the CONTROL TABLE (i.e. reads the
window's table base [win+0xab] or the control count [win+0xaf]) and, inside
such a function, every read/write of a record field offset (+0x0 filter bit id,
+0x2/+0x4/+0x6/+0x8 rect, +0xa flags, +0xc shapeframe). If +0xa were an enum
the consumers would `cmp` it against constants; if it is a BITFIELD they test
single bits (`and dl,1`, `or byte[..],4`).

usage: tP19e_ctrl_flags.py [sav]
"""
import os
import re
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
MEMBER = 0x82BB0
FIELDS = {0x0: "id", 0x2: "x0", 0x4: "x1", 0x6: "y0", 0x8: "y1",
          0xa: "FLAGS", 0xc: "FRAME"}
DISP_RE = re.compile(r"\[([^\]]*?)([+-])\s*0x([0-9a-f]+)\]")


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def functions(ins):
    """Crude function grouping: start a new function at each ret-then-instruction
    boundary (a `ret`/`retf` followed by a non-nop instruction)."""
    funcs = []
    cur = []
    for i, x in enumerate(ins):
        cur.append(x)
        if x.mnemonic in ("ret", "retf") and i + 1 < len(ins):
            nxt = ins[i + 1]
            if nxt.mnemonic not in ("nop",) and nxt.address >= x.address + x.size:
                funcs.append(cur)
                cur = []
    if cur:
        funcs.append(cur)
    return funcs


def main():
    sav = sys.argv[1] if len(sys.argv) > 1 else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    mem, H, p0 = save_mem(sav)
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    ins = []
    a = CODE_LO
    while a < CODE_HI:
        got = False
        for x in md.disasm(bytes(code[a - CODE_LO:a - CODE_LO + 16]), a):
            got = True
            ins.append(x)
            a = x.address + x.size
        if not got:
            a += 1
    print(f"save={os.path.basename(sav)} insns={len(ins)}")

    hits = []
    for f in functions(ins):
        txt = [f"{x.address:#07x} {x.mnemonic} {x.op_str}" for x in f]
        joined = "\n".join(txt)
        # control-table consumer: touches [reg+0xab] (table base) or [reg+0xaf]
        # (control count) or the stride-14 index idiom
        uses_table = ("+ 0xab]" in joined) or ("+ 0xaf]" in joined)
        if not uses_table:
            continue
        fld_lines = []
        for x in txt:
            m = DISP_RE.search(x)
            if not m:
                continue
            sign, v = m.group(2), int(m.group(3), 16)
            d = -v if sign == "-" else v
            if d in FIELDS and m.group(1).strip() != "":
                fld_lines.append(f"      {x}   ; +0x{d:x} = {FIELDS[d]}")
        if fld_lines:
            hits.append((f[0].address, f[-1].address, len(f), fld_lines))
    print(f"\ncontrol-table-consuming functions with field accesses: {len(hits)}")
    for lo, hi, n, fl in hits:
        print(f"\n== fn {lo:#x}..{hi:#x} ({n} insns)")
        for l in fl:
            print(l)


if __name__ == "__main__":
    main()
