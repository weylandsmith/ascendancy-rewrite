#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-LANEBLOCK-PORT probe 2: resolve WHICH live design-table dword the
CLEAR leg 0x4cbf3 `cmp dword [design+0x52],1` reads.

Probe 1 (tP10LANEBLOCK_probe.py) measured on live save 59.sav:
  cat-0 rows: +0x3e == +0x52 == gizmos.txt Level (10/10)
  cat-1 shield rows: +0x3e == Level, +0x52 == 0
So +0x52 is NOT the file's Level column verbatim; it looks like the recalc
accumulator slot (recalc 0x49ad5 zero-wipe + 0x49b52 `cat==0 ? level : 0`).
This probe settles it two ways:
  (A) full column-map: for each file column v[k], find every live dword
      offset where the value agrees on ALL rows of the row's category —
      the +0x3e vs +0x52 question becomes a census, not an assumption.
  (B) the recalc site itself: disassemble 0x49ad5..0x49b90 from the SAVE's
      runtime code bytes and list every store offset + its guard, so the
      accumulator layout is read from the vendor's own code.
"""
import re
import sys

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
import tP10SHIPL2_decode as D  # noqa: E402
from capstone import Cs, CS_ARCH_X86, CS_MODE_32  # noqa: E402

DS = 0x242000
GIZ = "/home/hrethric/projects/ascendancy/extracted/ascend00/gizmos.txt"


def gizmo_rows():
    """Parse the name/number-block after '#': NAME line, NUMS line, blank."""
    lines = open(GIZ, encoding="cp437", errors="replace").read().splitlines()
    h = next(i for i, l in enumerate(lines) if l.strip() == "#")
    rows, i = [], h + 1
    while i < len(lines):
        name = lines[i].strip()
        if not name:
            i += 1
            continue
        if i + 1 >= len(lines):
            break
        try:
            nums = [int(x) for x in re.split(r"[,\s]+", lines[i + 1].strip()) if x]
        except ValueError:
            break
        rows.append((name.replace("^", " "), nums))
        i += 2
    return rows


def main():
    rows = gizmo_rows()
    print(f"# gizmos.txt rows parsed: {len(rows)} (expect 76)")
    base = DS + 0x7650c + D.H
    recs = [D.MEM[base + i * 0x6a: base + (i + 1) * 0x6a] for i in range(76)]

    def live_name(rec):
        s = re.search(rb"[ -~]{3,}", rec)
        return s.group().decode().replace("^", " ") if s else "?"

    # align file rows to live rows by name
    fbyname = {n: nums for n, nums in rows}
    aligned = [(i, live_name(r), fbyname.get(live_name(r))) for i, r in enumerate(recs)]
    n_align = sum(1 for _, _, f in aligned if f is not None)
    print(f"# live<->file name alignment: {n_align}/76")

    # (A) per-category column map: file column k -> live dword offsets where
    # the value agrees on every row of the row's category (skip k>=9 flags).
    print("# (A) file-column -> live-dword agreement per category")
    print("#   col meaning: 0=cat 1=power 2=range 3=level 4=numuses 5=industry 6=spec1 7=spec2 8=resReq")
    agree = {}  # (col) -> {offset: count}
    for i, nm, f in aligned:
        if f is None:
            continue
        cat = recs[i][0x32]
        for k in range(0, 9):
            if k >= len(f) - 1:  # last is 255 terminator
                continue
            v = f[k]
            for off in range(0x30, 0x6a, 4):
                lv = int.from_bytes(recs[i][off:off + 4], "little")
                agree.setdefault(k, {}).setdefault(off, [0, 0])
                agree[k][off][0] += 1
                if lv == v:
                    agree[k][off][1] += 1
    for k in sorted(agree):
        offs = sorted((o, c[1], c[0]) for o, c in agree[k].items() if c[1] > 0)
        s = ", ".join(f"+0x{o:x}:{n}/{t}" for o, n, t in offs)
        print(f"#  col{k}: {s if s else '(no agreement)'}")

    # cat-0-only agreement (the CLEAR leg's population)
    print("# (A2) cat-0-only agreement")
    for k in sorted(agree):
        hits = []
        for off in range(0x30, 0x6a, 4):
            n = t = 0
            for i, nm, f in aligned:
                if f is None or recs[i][0x32] != 0:
                    continue
                t += 1
                if k < len(f) - 1 and int.from_bytes(recs[i][off:off+4], "little") == f[k]:
                    n += 1
            if n:
                hits.append(f"+0x{off:x}:{n}/{t}")
        if hits:
            print(f"#  col{k}: {', '.join(hits)}")

    # (B) the recalc store census: 0x49ad5..0x49b90
    print("# (B) recalc 0x49ad5..0x49b90 stores (save runtime bytes)")
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    for ins in md.disasm(D.rt(0x49ad5, 0x49b90 - 0x49ad5), 0x49ad5):
        if ins.mnemonic in ("mov", "or", "add", "and") and "[" in ins.op_str.split(",")[0]:
            print(f"  {ins.address:05x}  {ins.mnemonic} {ins.op_str}")
        elif ins.mnemonic in ("cmp", "jle", "jge", "je", "jne", "jl", "jg", "switch"):
            print(f"  {ins.address:05x}  {ins.mnemonic} {ins.op_str}")


if __name__ == "__main__":
    main()
