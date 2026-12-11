#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYSVIEWBANK-1: scan the WHOLE save tree for a system-view-OPEN save.

Why: tSYS2-BG2 F14 (docs/re/_wip_tSYS2BG2.md) declared the system-view window
object absent from saves — but that scan covered ONLY the turn-1086 playcap
bank. tSYS2LANES-11 measured 403 save dirs / 40+ distinct vendor maps under
work/. Queue rows BG2-A/B/C and the per-planet field-position law are both
blocked on "a future save bank containing a system-view-open state"; this is
the cheap re-scan of the FULL corpus before accepting that blocker.

Detection law (REUSED from scripts/tSYS2BG2_nebwin.py, offsets from the
disassembly of the item producer/updater, base register = window object):
    +0x1d2e u32 item-array CAPACITY (0x1cfd2 allocates 0x80)
    +0x1d32 u32 item COUNT          (0x1c1c5 per emitted item)
    +0x504a u32 nebula draw toggle, init 0xffffffff (0x1ad9b)
    +0x4e6e f32 focal (no writer in image; live-save-only measurement)
    +0x1d1e 3xf32 current-star xyz
    +0x4f20/+0x4f22 i32 yaw/elev (16.16)
Candidate window block: cap==0x80 & cnt<=0x80 & tog==0xffffffff.
HIT (system-view OPEN state): candidate with cnt>0 AND focal!=0.0.
A candidate with cnt==0 & focal==0.0 is the F14 NEGATIVE signature (window
object resident but never opened, or absent-object false positive).

Pointer law (OQ-011 CLOSED): ds-relative D -> member offset 0x242000 + D + H;
H from the 639/479/640/480 + 'DATA' signature (same find_H as nebwin.py).

Sampling: dirs are probed 2 saves deep first (sorted, first+last); a dir only
deepens when a probe HITS (per assignment). --all forces every save.

Usage: tSYSVIEWBANK1_scan.py [--all] [dir-or-sav ...]   (default: every
work/**/*.sav directory, playcap/wp-* interactive-looking dirs first)
"""
import glob
import os
import struct
import sys
import zipfile

import numpy as np

DS = 0x242000
SIG_OFF = 0x48518
CAP_OFF = 0x1D2E
CNT_OFF = 0x1D32
FOCAL_OFF = 0x4E6E
YAW_OFF = 0x4F20
ELEV_OFF = 0x4F22
CURSTAR_OFF = 0x1D1E
NEBTOG_OFF = 0x504A
ITEMS_OFF = 0x1D36
ITEM_STRIDE = 0x35
TABLE_DS = 0x4348D
COUNT_DS = 0x43502


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, DS + SIG_OFF + h) ==
                (639, 479, 640, 480) and
                mem[DS + 0x48528 + h:DS + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def candidates(mem):
    """Vectorised signature scan (same law as nebwin.find_windows)."""
    n = len(mem)

    def u32(off):
        return np.frombuffer(mem, dtype="<u4", offset=off,
                             count=(n - off) // 4)

    cap = u32(CAP_OFF)
    cnt = u32(CNT_OFF)
    tog = u32(NEBTOG_OFF)
    m = min(len(cap), len(cnt), len(tog), n - NEBTOG_OFF - 4)
    return np.flatnonzero((cap[:m] == 0x80) & (cnt[:m] <= 0x80) &
                          (tog[:m] == 0xFFFFFFFF))


def neb_table_n(mem, b):
    try:
        return struct.unpack_from("<H", mem, b + COUNT_DS)[0]
    except struct.error:
        return -1


def probe(path):
    """Return (status, detail). status: hit|candidate|clean|skip."""
    try:
        mem = zipfile.ZipFile(path).read("Memory")
    except Exception as e:
        return "skip", str(e)[:80]
    H = find_H(mem)
    if H is None:
        return "skip", "no H signature"
    b = DS + H
    cand = candidates(mem)
    if len(cand) == 0:
        return "clean", "0 candidates"
    best = None
    for c in cand[:400]:
        # candidates[] indexes the u32 view whose element c sits at BYTE
        # offset CAP_OFF + 4*c, so the window base (candidate - CAP_OFF) is
        # 4*c. NOTE: scripts/tSYS2BG2_nebwin.py:124 computed `int(c) - CAP_OFF`
        # instead — off by CAP_OFF+3c — which is why F14 reported its single
        # candidate as "count 0 with focal 0.0": it read the wrong bytes.
        base = 4 * int(c)
        cnt = struct.unpack_from("<I", mem, base + CNT_OFF)[0]
        focal = struct.unpack_from("<f", mem, base + FOCAL_OFF)[0]
        if best is None or (cnt > 0 and focal != 0.0):
            best = (cnt, focal, base)
        if cnt > 0 and focal != 0.0:
            break
    cnt, focal, base = best
    if cnt > 0 and focal != 0.0:
        yaw = struct.unpack_from("<i", mem, base + YAW_OFF)[0]
        elev = struct.unpack_from("<i", mem, base + ELEV_OFF)[0]
        cs = struct.unpack_from("<3f", mem, base + CURSTAR_OFF)
        kind4 = 0
        for i in range(min(cnt, 200)):
            q = base + ITEMS_OFF + i * ITEM_STRIDE
            if q < len(mem) and mem[q] == 4:
                kind4 += 1
        return "hit", (f"win@0x{base:x}(ds 0x{base-b:x}) cnt={cnt} "
                       f"kind4={kind4} focal={focal!r} yaw={yaw} "
                       f"elev={elev} curstar={tuple(round(v,1) for v in cs)} "
                       f"neb_table_n={neb_table_n(mem,b)} cands={len(cand)}")
    return "candidate", f"cnt={cnt} focal={focal!r} cands={len(cand)}"


def main(argv):
    all_mode = "--all" in argv
    targets = [a for a in argv if a != "--all"]
    if targets:
        dirs = []
        for t in targets:
            if os.path.isdir(t):
                dirs.append(t)
            else:
                dirs.append(os.path.dirname(t))
    else:
        dirs = sorted({os.path.dirname(p)
                       for p in glob.glob("work/**/*.sav", recursive=True)})
        # interactive-looking dirs first (most likely to hold an open view)
        def rank(d):
            name = d.lower()
            if "playcap" in name:
                return (0, d)
            if "wp-" in name or "-wp" in name:
                return (1, d)
            return (2, d)
        dirs.sort(key=rank)

    stats = {"dirs": 0, "probed": 0, "skip": 0, "clean": 0,
             "candidate": 0, "hit": 0}
    hits = []
    cands = []
    for d in dirs:
        stats["dirs"] += 1
        sv = sorted(glob.glob(os.path.join(d, "*.sav")))
        if not sv:
            continue
        probe_set = sv if all_mode else [sv[0], sv[-1]] if len(sv) > 1 else sv
        dir_hit = None
        for p in probe_set:
            st, detail = probe(p)
            stats["probed"] += 1
            stats[st] += 1
            if st == "hit":
                dir_hit = (p, detail)
                break
            if st == "candidate" and len(cands) < 40:
                cands.append((p, detail))
        if dir_hit:
            hits.append(dir_hit)
            # deepen: scan every save in this dir
            if not all_mode:
                for p in sv:
                    st, detail = probe(p)
                    stats["probed"] += 1
                    if st == "hit":
                        hits.append((p + " (deep)", detail))
            print(f"HIT {dir_hit[0]}\n    {dir_hit[1]}", flush=True)
    print(f"\nSUMMARY dirs={stats['dirs']} saves_probed={stats['probed']} "
          f"skip={stats['skip']} clean={stats['clean']} "
          f"candidate={stats['candidate']} hit={stats['hit']}")
    if cands:
        print("\nnon-hit candidates (cnt==0 or focal==0 — F14 negative "
              "signature):")
        for p, d in cands[:20]:
            print(f"  {p}: {d}")
    return 0 if hits else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
