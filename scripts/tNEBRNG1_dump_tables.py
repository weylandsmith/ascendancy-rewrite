#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tNEBRNG-1 F2: dump every DISTINCT vendor nebula ring table from the save
corpus IN RECORD ORDER, for generator replay.

Table law (static, work/r331_disasm.txt 0x22728 writer, transcribed
docs/re/_wip_tNEBRNG1.md F1):
  base = ebp+0x3067d == ds:0x4348d (game base ebp=0x12e10), stride 13
  count = WORD ds:0x43502
  record = BYTE row-index + float32 rec+1 + float32 rec+5 + float32 rec+9

Pointer law (OQ-011 CLOSED): ds-relative D -> member offset 0x242000 + D + H;
H from the 639/479/640/480 + 'DATA' signature (same finder as
scripts/tSYS2BG2_nebtable.py).

Writes work/tNEBRNG1_tables.json: a list of distinct tables, each
  {"dir":..., "n":int, "recs":[{"row":int,"a":float,"b":float,"c":float}]}
where a = rec+1, b = rec+5 (the height slot), c = rec+9.

Usage: tNEBRNG1_dump_tables.py [--dirs N] [dir ...]
"""
import glob
import json
import os
import struct
import sys
import zipfile

D_BASE = 0x242000
SIG_DIMS = (639, 479, 640, 480)
TABLE_DS = 0x4348D
COUNT_DS = 0x43502
STRIDE = 13


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, D_BASE + 0x48518 + h) == SIG_DIMS
                and mem[D_BASE + 0x48528 + h:D_BASE + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def read_table(path):
    try:
        mem = zipfile.ZipFile(path).read("Memory")
    except Exception:
        return None
    H = find_H(mem)
    if H is None:
        return None
    b = D_BASE + H
    n = struct.unpack_from("<H", mem, b + COUNT_DS)[0]
    if n == 0 or n > 64:
        return None
    recs = []
    for i in range(n):
        r = mem[b + TABLE_DS + i * STRIDE: b + TABLE_DS + i * STRIDE + STRIDE]
        if len(r) < STRIDE:
            return None
        a, b2, c = struct.unpack("<3f", r[1:13])
        recs.append({"row": r[0], "a": a, "b": b2, "c": c})
    return {"n": n, "recs": recs}


def main(argv):
    max_dirs = None
    targets = []
    it = iter(argv)
    for a in argv:
        if a == "--dirs":
            max_dirs = int(next(it))
        elif a.startswith("--"):
            continue
        else:
            targets.append(a)
    dirs = ([t if os.path.isdir(t) else os.path.dirname(t) for t in targets]
            if targets else
            sorted({os.path.dirname(p)
                    for p in glob.glob("work/**/*.sav", recursive=True)}))

    def rank(d):
        n = d.lower()
        return (0 if "playcap" in n else 1 if ("wp-" in n or "-wp" in n) else 2, d)
    dirs.sort(key=rank)
    if max_dirs:
        dirs = dirs[:max_dirs]

    seen = {}
    probed = 0
    with open("work/tNEBRNG1_tables.jsonl", "w") as jl:
        for d in dirs:
            sv = sorted(glob.glob(os.path.join(d, "*.sav")))
            if not sv:
                continue
            t = read_table(sv[0])
            probed += 1
            if t is None:
                continue
            key = json.dumps([[r["row"], round(r["a"], 4), round(r["b"], 4),
                               round(r["c"], 4)] for r in t["recs"]])
            if key not in seen:
                t["dir"] = sv[0]
                seen[key] = t
                jl.write(json.dumps(t) + "\n")
                jl.flush()
    out = list(seen.values())
    with open("work/tNEBRNG1_tables.json", "w") as f:
        json.dump(out, f)
    print(f"dirs probed {probed}; distinct tables {len(out)}")
    for t in out[:3]:
        print(t["dir"], t["n"], [(r["row"], round(r["a"], 1), round(r["b"], 1),
                                  round(r["c"], 1)) for r in t["recs"]])


if __name__ == "__main__":
    main(sys.argv[1:])
