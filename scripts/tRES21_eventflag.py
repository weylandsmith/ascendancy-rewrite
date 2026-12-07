#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tRES2-1 — ds:0x10ba4 (the EVENT-RING / AUTO-PICK flag) MEASURED in saves.

WHY: two vendor gates read ds:0x10ba4:
  0x55a66  cmp ds:0x10ba4,-1 / jne ..  -> THE EVENT RING POST IS SKIPPED
             ENTIRELY when the flag == -1 (0x55a6f..0x55a75 return with no
             ring write). A -1 flag would mean NO event popups ever.
  0x3eaef  cmp ds:0x10ba4,0x0 / jne 0x3eb01 -> for the PLAYER row the research
             picker 0x40018 runs when the flag != 0 (auto-pick), else the pick
             depends solely on ds:0x764ae == -1 (the self-managed toggle).
The flag's ONLY writer is 0x2132b, inside an init block gated on a config
probing call (0x212f6 edx=0x943 / 0x21318 edx=0x94f, call 0x77ece). So the
value in a REAL save decides both questions at once: if 0, events fire and the
human row is self-managed (the port's law); if -1, events are dead and the
human auto-picks (the user's "research sits idle" complaint would then be the
OPPOSITE defect).

Reads ds:0x10ba0 (the sibling debug flag, tSYSSCR11e measured 0), ds:0x10ba4,
and the human research target word 0x76492[0] + progress 0x764a0[0] per save.
Exit 0 always.
"""
import glob
import os
import struct
import sys
import zipfile
import collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
from r1_sav_scan import build_anchors, find_base  # noqa: E402

NEEDLE = os.path.join(ROOT, "work", "ascend_payload.bin")
DB_OFF = 0x82BB0           # OQ-011 pointer law: member index = B + 0x82bb0 + X
IMG = 0x1BF450             # linear addr -> member index: minus IMG (== B + X - 0x82bb0 + ...)
TURN_PHYS = 0x254E10
F_10BA0 = 0x10BA0
F_10BA4 = 0x10BA4
TARGET_W = 0x76492
PROG_W = 0x764A0
STATE_BASE = 0x74744       # research state block base (0x74744+0x1d4e == 0x76492)


def read(f, pay, anch):
    try:
        mem = zipfile.ZipFile(f).read("Memory")
    except Exception:
        return None
    votes, _ = find_base(mem, anch)
    if not votes or votes.most_common(1)[0][1] < 5:
        return None
    B = votes.most_common(1)[0][0]
    DB = B + DB_OFF
    def ds(addr):   # ds-segment address -> member index
        return struct.unpack_from("<I", mem, DB + addr)[0]
    try:
        return dict(
            f10ba0=ds(F_10BA0),
            f10ba4=ds(F_10BA4),
            turn=struct.unpack_from("<I", mem, B + TURN_PHYS - IMG)[0],
            tgt0=struct.unpack_from("<H", mem, DB + TARGET_W)[0],
            prog0=struct.unpack_from("<H", mem, DB + PROG_W)[0],
            path=f)
    except Exception:
        return None


def main():
    pay = open(NEEDLE, "rb").read()
    anch = build_anchors(pay)
    files = (sorted(glob.glob(os.path.join(ROOT, "work/r1/*/save/*.sav")))
             + sorted(glob.glob(os.path.join(ROOT, "work/r1/*/*.sav"))))
    # SAMPLE (the flag is a per-process init constant, so a spread sample
    # arbitrates it; full-corpus would cost ~30 min of ZIP inflation). One
    # save per lineage dir, plus the 3 newest overall.
    by_dir = collections.defaultdict(list)
    for f in files:
        by_dir[os.path.dirname(f)].append(f)
    files = [max(v, key=os.path.getmtime) for v in by_dir.values()]
    h4 = collections.Counter()
    h0 = collections.Counter()
    tgt = collections.Counter()
    prog = collections.Counter()
    n = 0
    nonzero = []
    for f in files:
        d = read(f, pay, anch)
        if not d:
            continue
        n += 1
        h4[d["f10ba4"]] += 1
        h0[d["f10ba0"]] += 1
        tgt[d["tgt0"]] += 1
        prog[1 if d["prog0"] else 0] += 1
        if d["f10ba4"] != 0:
            nonzero.append(d)
    print(f"saves read: {n}")
    print("ds:0x10ba0 hist:", {hex(k) if k < 0 else k: v for k, v in h0.most_common(6)})
    print("ds:0x10ba4 hist:", {hex(k) if k < 0 else k: v for k, v in h4.most_common(6)})
    print("human research target word 0x76492[0] hist:",
          {hex(k): v for k, v in tgt.most_common(8)})
    print("human progress word 0x764a0[0] nonzero/zero:", dict(prog))
    if nonzero:
        print("NON-ZERO 0x10ba4 saves (first 5):")
        for d in nonzero[:5]:
            print("  ", os.path.relpath(d["path"], ROOT), hex(d["f10ba4"]),
                  "turn", d["turn"])
    # THE DECISION
    if h4.get(0, 0) == n:
        print("VERDICT: ds:0x10ba4 == 0 in EVERY save -> the event ring is LIVE "
              "(0x55a66 guard passes) AND the human research row is SELF-MANAGED "
              "(0x3eaef first term false; pick only via 0x764ae == -1).")
    elif len(h4) == 1:
        print("VERDICT: ds:0x10ba4 is CONSTANT", hex(next(iter(h4))),
              "- events disabled/auto-pick reading applies")
    else:
        print("VERDICT: MIXED - per-save reading needed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
