#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-LANEBLOCK-PORT FIRST PROBE: which live design-table offset carries the
Level the CLEAR leg 0x4cbf3 reads?

The CLEAR leg reads dword [design+0x52] and requires > 1 (docs/re/
_wip_tT377POLARITY.md F6/F7). shipsim.h:110 banks "cat0 weapon +0x52=Level"
(from the recalc 0x49b52..0x49b8e slot law), but the SimDesign struct's
`level` field comment says +0x3e. This probe dumps BOTH offsets for every
cat-0 row of the LIVE design table and cross-checks each against the
gizmos.txt Level column (v[3]) by NAME, so the port reads the right word.

Also dumps the lane records' +0x23 byte census (are any lanes blocked in the
live save?) and the [ship+0x56]/star+0x17 fields the parent-or leg needs.

Design table: stride 0x6a, 76 rows, base DS 0x7650c (census law,
scripts/tP10SHIPL2_census.py). Run under /home/hrethric/tools/revenv/bin/
python. EXIT 0 always.
"""
import re
import sys

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
import tP10SHIPL2_decode as D  # noqa: E402

DS = 0x242000
GIZ = "/home/hrethric/projects/ascendancy/extracted/ascend00/gizmos.txt"


def gizmo_rows():
    """Parse gizmos.txt name/number rows -> (name, cat, power, range, level)."""
    lines = open(GIZ, encoding="cp437", errors="replace").read().splitlines()
    hash_i = next(i for i, l in enumerate(lines) if l.strip() == "#")
    rows = []
    i = hash_i + 1
    while i < len(lines):
        name = lines[i].strip()
        if not name:
            break
        nums = [int(x) for x in re.split(r"[,\s]+", lines[i + 1].strip()) if x]
        rows.append((name, nums))
        i += 2
    return rows


def main():
    rows = gizmo_rows()
    print(f"# gizmos.txt rows parsed: {len(rows)}")
    base = DS + 0x7650c + D.H
    print(f"# save={D.SAVE} H={D.H:#x} P0={D.P0:#x} design table member {base:#x}")
    print("#  idx cat w33    d36 pow  d3a rng  d3e      d52      name(file idx)")
    cat0_match_3e = cat0_match_52 = cat0_n = 0
    mismatches = []
    for i in range(76):
        rec = D.MEM[base + i * 0x6a: base + (i + 1) * 0x6a]
        cat = rec[0x32]
        w33 = int.from_bytes(rec[0x33:0x35], "little")
        d36 = int.from_bytes(rec[0x36:0x3a], "little")
        d3a = int.from_bytes(rec[0x3a:0x3e], "little")
        d3e = int.from_bytes(rec[0x3e:0x42], "little")
        d52 = int.from_bytes(rec[0x52:0x56], "little")
        s = re.search(rb"[ -~]{3,}", rec)
        nm = s.group().decode().replace("^", " ") if s else "?"
        fidx = next((k for k, (n, _) in enumerate(rows)
                     if n.replace("^", " ") == nm), None)
        if cat == 0:
            cat0_n += 1
            lvl = rows[fidx][1][3] if fidx is not None else None
            if lvl == d3e:
                cat0_match_3e += 1
            if lvl == d52:
                cat0_match_52 += 1
            if lvl is not None and d3e != d52:
                mismatches.append((i, nm, lvl, d3e, d52))
        print(f"  {i:3d} {cat:3d} 0x{w33:04x} {d36:6d}   {d3a:6d}   {d3e:6d} "
              f"{d52:6d}  {nm[:26]} (file {fidx})")
    print(f"# cat-0 rows: {cat0_n}; gizmos-Level matches +0x3e on "
          f"{cat0_match_3e}, matches +0x52 on {cat0_match_52}")
    print("# cat-0 rows where +0x3e != +0x52 (idx, name, file Level, d3e, d52):")
    for m in mismatches:
        print(f"#   {m}")


if __name__ == "__main__":
    main()
