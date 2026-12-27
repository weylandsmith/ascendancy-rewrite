#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-LANEBLOCK-PORT probe 3 (definitive +0x3e vs +0x52).

probe2's agreement census was polluted by zero-vs-zero matches (col0 agrees
everywhere because most rows are cat 5 != 0 == zero words). This probe prints
the actual VALUES at +0x3e and +0x52 for every cat 0..4 row next to the file's
Level column, and counts NON-ZERO agreement. Verdict printed at the end.
"""
import re
import sys

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
import tP10SHIPL2_decode as D  # noqa: E402

DS = 0x242000
GIZ = "/home/hrethric/projects/ascendancy/extracted/ascend00/gizmos.txt"


def gizmo_rows():
    lines = open(GIZ, encoding="cp437", errors="replace").read().splitlines()
    h = next(i for i, l in enumerate(lines) if l.strip() == "#")
    rows, i = [], h + 1
    while i < len(lines):
        name = lines[i].strip()
        if not name or i + 1 >= len(lines):
            i += 1
            continue
        try:
            nums = [int(x) for x in re.split(r"[,\s]+", lines[i + 1].strip()) if x]
        except ValueError:
            i += 1
            continue
        rows.append((name.replace("^", " "), nums))
        i += 2
    return rows


def main():
    fbyname = dict(gizmo_rows())
    base = DS + 0x7650c + D.H
    recs = [D.MEM[base + i * 0x6a: base + (i + 1) * 0x6a] for i in range(76)]
    print(f"# save={D.SAVE} H={D.H:#x}")
    print("# idx cat level(file)  live+0x3e  live+0x52  live+0x56  name")
    stats = {}  # cat -> [n, eq3e, eq52, nz3e, nz52, eq3e_nonzero, eq52_nonzero]
    for i, rec in enumerate(recs):
        s = re.search(rb"[ -~]{3,}", rec)
        nm = s.group().decode().replace("^", " ") if s else "?"
        f = fbyname.get(nm)
        if f is None:
            continue
        cat, lvl = rec[0x32], f[3]
        d3e = int.from_bytes(rec[0x3e:0x42], "little")
        d52 = int.from_bytes(rec[0x52:0x56], "little")
        d56 = int.from_bytes(rec[0x56:0x5a], "little")
        st = stats.setdefault(cat, [0, 0, 0])
        st[0] += 1
        st[1] += (d3e == lvl)
        st[2] += (d52 == lvl)
        if cat <= 4:
            print(f"  {i:3d} {cat:3d} {lvl:9d}  {d3e:8d}  {d52:8d}  {d56:8d}  {nm[:28]}")
    for cat in sorted(stats):
        n, e3, e5 = stats[cat]
        print(f"# cat {cat}: n={n}  +0x3e==Level {e3}/{n}   +0x52==Level {e5}/{n}")
    # non-zero discriminator
    nz = {c: [0, 0, 0] for c in stats}
    for i, rec in enumerate(recs):
        s = re.search(rb"[ -~]{3,}", rec)
        f = fbyname.get(s.group().decode().replace("^", " ") if s else "")
        if f is None or f[3] == 0:
            continue
        c = rec[0x32]
        nz[c][0] += 1
        nz[c][1] += (int.from_bytes(rec[0x3e:0x42], "little") == f[3])
        nz[c][2] += (int.from_bytes(rec[0x52:0x56], "little") == f[3])
    for c in sorted(nz):
        n, e3, e5 = nz[c]
        print(f"# cat {c} Level!=0 rows: n={n}  +0x3e==Level {e3}/{n}   +0x52==Level {e5}/{n}")


if __name__ == "__main__":
    main()
