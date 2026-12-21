#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP9MUSICCYCLE-2: does the re-arm chain close? (stream-service gate census)

Chain established this iteration (runtime-byte disassembly, no restored-image
notation involved):

  pump 0x54cbb: edi=[obj+0x223]; cmp -1,edi; cmp edi,[obj+0x227];
                cmp [obj+0x227],[obj+0x22b]
                -> all three equal  => 0x54ce3 call 0x4f9bc  (STOP)
                -> else             => 0x54cea call 0x4fa54  (STREAM SERVICE)
  measured in 602/662 saves: (0x223,0x227,0x22b) == (-1,-1,0)
     => -1 == -1 ok, -1 == -1 ok, -1 != 0  => the STREAM SERVICE runs every
        pump pass. (F7's "no song-end poll exists" only checked the
        all-three-equal STOP leg, which indeed never fires.)

  0x4fa54 guards:  [obj+0x22b] == -1 -> exit   (measured 0, so it does NOT exit)
                   [obj+0x20b] == 0  -> exit   <-- THIS CENSUS measures it
  then reads the stream position (0x69065), advances a buffer via 0x20b44, and
  on a zero-length read (0x4faee test eax,eax / je path) calls 0x4f9bc at
  0x4fafd == STOP, which stores obj+0x227 = 0 -> the pump's play-leg predicate
  0x54bc3 (cmp [obj+0x227],0 / jne) becomes TRUE -> next pass plays the next
  mod-5 tune. That is the TRIGGER: stream EOF, not a timer.

This script measures obj+0x20b (DS 0x78843) and the stream bookkeeping fields
across the bank, plus the attribution witness DS 0x6a54 == obj+0x6fc.
EXIT 0 descriptive.
"""
import glob
import os
import re
import struct
import sys
import zipfile
from collections import Counter

ROOT = "/home/hrethric/projects/ascendancy"
DS = 0x242000
TAIL = bytes.fromhex("8b9208020000")
OBJ_DS = 0x78638          # audio object (runtime 0x2ba638)
FIELDS = {"20b": 0x20b, "223": 0x223, "227": 0x227, "22b": 0x22b,
          "22f": 0x22f, "233": 0x233, "234": 0x234, "237": 0x237,
          "358": 0x358, "6fa": 0x6fa, "6fc": 0x6fc}
D_LASTTUNE, D_TICK, D_MOUSEX = 0x6a54, 0xa2044, 0x484ec


def bda_h(m):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", m, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", m, h + 0x44A)[0] == 80]


def audio_object(mem, H):
    for m in re.finditer(re.escape(TAIL), mem):
        p = m.start()
        if p >= 5 and mem[p - 5] == 0xB8:
            v = struct.unpack_from("<I", mem, p - 4)[0]
            if 0x100000 < v < 0x400000:
                return v
    return None


def selftest(mem, H):
    base = DS + 0x73e40 + H
    row = mem[base:base + 0x28]
    return len(row) == 0x28 and row[5] == 0xFF and row[0] == 1


def main():
    pats = sys.argv[1:] or ["work/r1/bank-*", "work/r1/playcap/save"]
    files = []
    for pat in pats:
        p = pat if pat.startswith("/") else os.path.join(ROOT, pat)
        files += sorted(glob.glob(os.path.join(p, "**", "*.sav"),
                                  recursive=True), key=os.path.getmtime)
    files = sorted(dict.fromkeys(files), key=os.path.getmtime)
    if not files:
        print("harness-error: no saves")
        return 2
    n = 0
    g20b = Counter()
    trip = Counter()
    agree = 0
    mod5 = Counter()
    prev = None
    trans_mod5 = Counter()
    first_mismatch = []
    for f in files:
        try:
            mem = zipfile.ZipFile(f).read("Memory")
        except Exception:
            continue
        hs = bda_h(mem)
        if len(hs) != 1 or not selftest(mem, hs[0]):
            continue
        H = hs[0]
        esi = audio_object(mem, H)
        if esi is None:
            continue

        def ds(d, fmt):
            return struct.unpack_from(fmt, mem, DS + d + H)[0]
        o = {}
        for k, v in FIELDS.items():
            fmt = "<h" if k in ("6fa", "6fc") else "<i"
            o[k] = struct.unpack_from(fmt, mem, esi + v + H)[0]
        r = {"file": os.path.basename(f), "cur": o["6fc"], "last": ds(D_LASTTUNE, "<h"),
             "tick": ds(D_TICK, "<I"), "mx": ds(D_MOUSEX, "<I"),
             "state": ds(0x7a35c + 0x4226, "<I") >> 16,
             "g20b": o["20b"], "o": o}
        n += 1
        g20b[r["g20b"]] += 1
        trip[(o["223"], o["227"], o["22b"])] += 1
        if r["cur"] == r["last"]:
            agree += 1
        elif len(first_mismatch) < 12:
            first_mismatch.append(r)
        cand = ((r["tick"] + r["mx"]) // 5) % 5
        mod5[(cand == r["cur"], cand == r["last"])] += 1
        if prev and prev["cur"] != r["cur"]:
            # mod-5 law: cand if cand != last else (last+1)%5
            pred = cand if cand != prev["last"] else (prev["last"] + 1) % 5
            trans_mod5[(pred == r["cur"], r["cur"] <= 4)] += 1
        prev = r
    print(f"saves={n}")
    print("\n== obj+0x20b (the stream-service early-exit gate at 0x4fa69) ==")
    for k, c in g20b.most_common():
        print(f"   {k:>12}  saves={c}   "
              f"{'SERVICE EXITS (no stop, no re-arm)' if k == 0 else 'SERVICE RUNS (EOF check active)'}")
    print("\n== pump stop/service leg (0x223,0x227,0x22b) ==")
    for k, c in trip.most_common():
        leg = ("all equal -> 0x54ce3 STOP" if k[0] == k[1] == k[2]
               else "not all equal -> 0x54cea STREAM SERVICE")
        print(f"   {k} saves={c}  {leg}")
    print(f"\n== attribution witness: pump's exclusive store DS 0x6a54 == "
          f"obj+0x6fc: {agree}/{n} ({100.0*agree/max(n,1):.1f}%) ==")
    print("   mismatches (state, cur, last, 227):")
    for r in first_mismatch:
        print(f"     {r['file']:>9} state={r['state']:<3} cur={r['cur']:<3} "
              f"last={r['last']:<3} obj+0x227={r['o']['227']}")
    print("\n== mod-5 law agreement (cand = (tick+mouseX)/5 % 5) ==")
    for k, c in mod5.most_common():
        print(f"   cand==cur:{k[0]} cand==last:{k[1]}  saves={c}")
    print("\n== transitions: does cand!=last?cand:(last+1)%5 predict the new tune ==")
    for k, c in trans_mod5.most_common():
        print(f"   predicted==actual:{k[0]} in-pool:{k[1]}  transitions={c}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
