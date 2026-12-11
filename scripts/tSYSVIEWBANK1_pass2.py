#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYSVIEWBANK-1 PASS 2: full-corpus BatModeWnd scan, NAME-VERIFIED.

Pass 1 (scripts/tSYSVIEWBANK1_scan.py) found the system-view window object in
every save but (a) required the nebula gate to be ON, which would MISS exactly
the interesting case (a save where the gate was toggled off = the BG2-C
witness), and (b) read [win+0x1d36] as inline items when it is an array of
u32 POINTERS.

Two fixes, both measured 2026-12-11 on
work/r1/playcap-20261014-214407/save/41.sav (H=0x88, blob 0x1044088):

  IDENTITY. The signature block at ds-relative 0xd9a89c is the real window
  object: +0x00 magic 0x12345678, +0x20 the class-name string "BatModeWnd",
  +0x1d2e capacity 0x80, +0x504a gate 0xffffffff. So pass 1 locates windows by
  NAME ("BatModeWnd" at +0x20) and then verifies cap==0x80, and does NOT gate
  on +0x504a — the gate becomes a REPORTED field, since a non-default gate is
  a finding rather than a disqualifier.

  ADDRESSING (the F14 bug). The vectorised scan indexes a u32 VIEW whose element
  i sits at byte offset CAP_OFF + 4*i, so the window base is 4*i.
  scripts/tSYS2BG2_nebwin.py:124 computes `int(c) - CAP_OFF` instead — off by
  CAP_OFF + 3*i — reading an unrelated site, which is why F14 reported its one
  candidate as "count is 0 with focal 0.0" and concluded the window object was
  NOT RESIDENT. It is resident, and [win+0x4e6e] (seam BG-2's "measurable only
  from a live save") reads 726.2952270507812.

  ITEM ARRAY. [win+0x1d32] is a count; [win+0x1d36] holds u32 pointers whose
  consecutive non-null entries differ by exactly 0x35 (the item stride from the
  projection pass 0x1c248..0x1c350). They are NOT ds-relative (adding DS+H
  overruns the blob) and dereferencing them lands in a loaded resource blob
  containing batfx.txt text ("data\\nebulae.shp"), so they are selectors into
  another segment. Kind bytes read through them are therefore NOT evidence of
  kind-4 items; the arbiter stays F14's needle scan (kind byte 4 at p-1 with
  dword[p] == 0x4348d + 13*i), which pass 2 runs over every whole blob.

Usage: tSYSVIEWBANK1_pass2.py [--all] [dir ...]
"""
import glob
import json
import os
import struct
import sys
import zipfile

import numpy as np

DS = 0x242000
SIG_OFF = 0x48518
CAP_OFF = 0x1D2E
CNT_OFF = 0x1D32
ITEMS_OFF = 0x1D36
FOCAL_OFF = 0x4E6E
YAW_OFF = 0x4F20
ELEV_OFF = 0x4F22
CURSTAR_OFF = 0x1D1E
NEBTOG_OFF = 0x504A
NAME_OFF = 0x20
MAGIC_OFF = 0x00
STRIDE = 0x35
TABLE_DS = 0x4348D
NAME = b"BatModeWnd"


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, DS + SIG_OFF + h) ==
                (639, 479, 640, 480) and
                mem[DS + 0x48528 + h:DS + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def window_blocks(mem, H):
    """All blocks whose +0x20 is 'BatModeWnd' and whose +0x1d2e == 0x80."""
    n = len(mem)

    def u32(off):
        return np.frombuffer(mem, dtype="<u4", offset=off,
                             count=(n - off) // 4)

    cap = u32(CAP_OFF)
    m = min(len(cap), n - NEBTOG_OFF - 4, n - NAME_OFF - len(NAME))
    out = []
    for c in np.flatnonzero(cap[:m] == 0x80).tolist():
        base = 4 * int(c)
        if mem[base + NAME_OFF:base + NAME_OFF + len(NAME)] != NAME:
            continue
        out.append((base, base - (DS + H)))
    return out


def needle_scan(mem):
    """F14's decisive test: kind-4 item carrying the producer's literal
    payload dword 0x4348d + 13*i at item+1. Returns the first run found."""
    a = np.frombuffer(mem, dtype="<u4")
    n = len(a)
    for i in range(9):
        want = TABLE_DS + 13 * i
        for j in np.flatnonzero(a[:n] == want).tolist():
            off = 4 * j - 1
            if off >= 0 and mem[off] == 4:
                run = []
                for k in range(9):
                    p = off + k * STRIDE
                    if (p + STRIDE > len(mem) or mem[p] != 4 or
                            struct.unpack_from("<I", mem, p + 1)[0] !=
                            TABLE_DS + 13 * k):
                        break
                    run.append((k, p))
                if run:
                    return run
    return []


def probe(path):
    try:
        mem = zipfile.ZipFile(path).read("Memory")
    except Exception as e:
        return {"path": path, "status": "skip", "why": str(e)[:60]}
    H = find_H(mem)
    if H is None:
        return {"path": path, "status": "skip", "why": "no H sig"}
    blocks = window_blocks(mem, H)
    out = {"path": path, "H": H, "nblocks": len(blocks), "status": "ok",
           "blocks": []}
    for base, dsrel in blocks[:4]:
        cnt = int(struct.unpack_from("<I", mem, base + CNT_OFF)[0])
        ptrs = [struct.unpack_from("<I", mem, base + ITEMS_OFF + 4 * i)[0]
                for i in range(min(cnt, 128))]
        deltas = sorted({ptrs[i + 1] - ptrs[i]
                         for i in range(len(ptrs) - 1)
                         if ptrs[i] and ptrs[i + 1]})
        out["blocks"].append({
            "ds": hex(dsrel),
            "magic": hex(struct.unpack_from("<I", mem, base + MAGIC_OFF)[0]),
            "cnt": cnt,
            "gate": hex(struct.unpack_from("<I", mem, base + NEBTOG_OFF)[0]),
            "focal": struct.unpack_from("<f", mem, base + FOCAL_OFF)[0],
            "yaw": struct.unpack_from("<i", mem, base + YAW_OFF)[0],
            "elev": struct.unpack_from("<i", mem, base + ELEV_OFF)[0],
            "curstar": [round(v, 2) for v in
                        struct.unpack_from("<3f", mem, base + CURSTAR_OFF)],
            "ptr_deltas": [hex(d) for d in deltas[:4]],
        })
    run = needle_scan(mem)
    out["needle_run"] = len(run)
    return out


def main(argv):
    all_mode = "--all" in argv
    targets = [a for a in argv if a != "--all"]
    dirs = ([t if os.path.isdir(t) else os.path.dirname(t) for t in targets]
            if targets else
            sorted({os.path.dirname(p)
                    for p in glob.glob("work/**/*.sav", recursive=True)}))

    def rank(d):
        n = d.lower()
        return (0 if "playcap" in n else 1 if ("wp-" in n or "-wp" in n) else 2,
                d)
    dirs.sort(key=rank)

    rows = []
    for d in dirs:
        sv = sorted(glob.glob(os.path.join(d, "*.sav")))
        if not sv:
            continue
        for p in (sv if all_mode else
                  ([sv[0], sv[-1]] if len(sv) > 1 else sv)):
            rows.append(probe(p))
        if len(rows) % 200 == 0:
            print(f"... {len(rows)} saves", file=sys.stderr, flush=True)

    ok = [r for r in rows if r["status"] == "ok" and r["nblocks"]]
    gates, focals, yaws, elevs, dsset, cnts = {}, {}, {}, {}, {}, {}
    for r in ok:
        for b in r["blocks"]:
            gates[b["gate"]] = gates.get(b["gate"], 0) + 1
            focals[round(b["focal"], 6)] = focals.get(round(b["focal"], 6), 0) + 1
            yaws[b["yaw"]] = yaws.get(b["yaw"], 0) + 1
            elevs[b["elev"]] = elevs.get(b["elev"], 0) + 1
            dsset[b["ds"]] = dsset.get(b["ds"], 0) + 1
            cnts[b["cnt"]] = cnts.get(b["cnt"], 0) + 1
    summary = {
        "saves_probed": len(rows),
        "skipped_no_H": sum(1 for r in rows if r["status"] == "skip"),
        "saves_with_named_window": len(ok),
        "saves_without": [r["path"] for r in rows
                          if r["status"] == "ok" and not r["nblocks"]][:10],
        "block_ds_offsets": dsset,
        "magic": sorted({b["magic"] for r in ok for b in r["blocks"]}),
        "gate_values": gates,
        "focal_values": focals,
        "yaw_distinct": len(yaws), "yaw_min": min(yaws) if yaws else None,
        "yaw_max": max(yaws) if yaws else None,
        "elev_values": dict(sorted(elevs.items())),
        "item_counts": dict(sorted(cnts.items())),
        "needle_runs": {r["path"]: r["needle_run"] for r in rows
                        if r.get("needle_run")},
        "ptr_delta_census": sorted({d for r in ok for b in r["blocks"]
                                    for d in b["ptr_deltas"]}),
    }
    print(json.dumps(summary, indent=2))
    nz = [(r["path"], b) for r in ok for b in r["blocks"] if b["cnt"] > 0]
    print(f"\nblocks with non-empty display list A: {len(nz)}")
    for p, b in nz[:15]:
        print(f"  {p} cnt={b['cnt']} gate={b['gate']} focal={b['focal']!r} "
              f"yaw={b['yaw']} elev={b['elev']} ptr_deltas={b['ptr_deltas']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
