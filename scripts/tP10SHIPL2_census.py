#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SHIPCMD-L2: two measurements for the ship-context right pane.

(1) FIELD-WRITER CENSUS: every write to the BatControlWnd fields +0xba /
    +0xb9 / +0xab / +0xac inside the window's own code span, so the panel-mode
    byte (+0xb9), the selection KIND (+0xab) and the row FILTER (+0xba) each
    get a named writer instead of an assumption.
(2) GIZMO TABLE CENSUS from SAVE RUNTIME RAM: the ship-detail row list is
    built off the DESIGN table (stride 0x6a, base DS 0x7650c — the same base
    the 0x1c01 arm indexes at 0x16033 and the row painter at 0x15307/0x1536a),
    reading byte[+0x32] (the filter's comparison field), word[+0x33] (bits
    0x80/0x20/0x40 gate inclusion and the row mode), dword[+0x36] and
    dword[+0x42]. This prints the CATEGORY HISTOGRAM and the NAME OFFSET so
    the port's row list can be built from real columns.

Run under /home/hrethric/tools/revenv/bin/python. EXIT 0 always.
"""
import re
import sys

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
import tP10SHIPL2_decode as D  # noqa: E402
from capstone import Cs, CS_ARCH_X86, CS_MODE_32  # noqa: E402

FIELDS = ("ba", "b9", "ab", "ac")
STORES = {"mov", "or", "and", "add", "sub", "inc", "dec", "xor", "movsx"}


def field_writers(lo, hi):
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    out = []
    pat = re.compile(r"\+\s*(0x(?:ba|b9|ab|ac))\]")
    for ins in md.disasm(D.rt(lo, hi - lo), lo):
        if ins.mnemonic not in STORES:
            continue
        m = pat.search(ins.op_str)
        if not m:
            continue
        # only writes where the FIELD is the destination (first operand)
        first = ins.op_str.split(",")[0]
        mm = pat.search(first)
        if not mm:
            continue
        out.append(f"  {ins.address:05x}  {ins.mnemonic} {ins.op_str}"
                   f"   ; +{mm.group(1)[2:]}")
    return out


def gizmo_table():
    DS = 0x242000
    base = DS + 0x7650c + D.H
    print(f"# design table guest {DS + 0x7650c:#x} member {base:#x}")
    cats, rows = {}, []
    name_off = None
    for i in range(76):
        rec = D.MEM[base + i * 0x6a: base + (i + 1) * 0x6a]
        cat = rec[0x32]
        w33 = int.from_bytes(rec[0x33:0x35], "little")
        d36 = int.from_bytes(rec[0x36:0x3a], "little")
        d42 = int.from_bytes(rec[0x42:0x46], "little")
        cats[cat] = cats.get(cat, 0) + 1
        # name: first printable run in the record
        s = re.search(rb"[ -~]{3,}", rec)
        if s and name_off is None:
            name_off = s.start()
        rows.append((i, cat, w33, d36, d42,
                     s.group().decode() if s else "",
                     s.start() if s else -1))
    print(f"# category byte[+0x32] histogram over 76 records: "
          f"{dict(sorted(cats.items()))}")
    print(f"# first name run found at record offset {name_off}")
    print("#  idx cat w33   d36      d42     name@off  name")
    for i, cat, w33, d36, d42, nm, off in rows:
        print(f"  {i:3d} {cat:3d} 0x{w33:04x} {d36:6d} {d42:6d}  "
              f"{off:3d}  {nm[:28]}")


if __name__ == "__main__":
    print(f"# save={D.SAVE} H={D.H:#x} P0={D.P0:#x}")
    if sys.argv[1] == "writers":
        lo, hi = int(sys.argv[2], 16), int(sys.argv[3], 16)
        for line in field_writers(lo, hi):
            print(line)
    else:
        gizmo_table()
