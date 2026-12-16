#!/usr/bin/env python3
"""t631-SHIPLISTALIGN-A3b: locate the LIVE PLANLIST widget instance and read
its row-paint callback (+0x8fa), row pitch (+0x8c9) and +0x8f6.

A3 (same iteration) read +0x8fa at the registry's magic-record address and got
d=0x32410 / pitch=14 — NOT the installer's 0x25d4c/75, so the magic record is
not the widget object. This script finds the widget by a POSITIVE CONTROL that
does not depend on the record offset: the PLANLIST's windows.txt rect is
120,120..520,420 (windows.txt ln1504; planets-ui.md S13), so scan a window
around the record for four u32s == (120,120,520,420) at base+8..+0x14, then
read base+0x8c9 (expect 75 = the installer's 0x4b — a second control) and
base+0x8fa / base+0x8f6.

Independent cross-check, no record needed: scan the whole 16 MiB for live
pointers to the three candidate callbacks (0x25d4c the PLANLIST installer's
value, 0x1d8e8 the TYPE-10 ctor default per tSHIPYARD4b F2, 0x50d10 the fleet
painter) and report each hit's offset relative to the located widget base.

Decoding: live values are guest-linear; d = v - B + 0x88 (pointer law,
docs/re/r1-savestate.md; B = anchor base of payload offset 0 in the member).
"""
import os
import struct
import sys
import zipfile
from collections import Counter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_sav_scan as SS  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAY = os.path.join(ROOT, "work", "ascend_restored.bin")
OFF = 0x82bb0
OBJ = 0x7a35c
MAGIC = struct.pack("<I", 0x12345678)
RECT = struct.pack("<4I", 120, 120, 520, 420)
CANDS = {0x25d4c: "PLANLIST installer value (0x3b743 edx)",
         0x1d8e8: "TYPE-10 ctor default painter (0x32612 edx)",
         0x50d10: "fleet row painter (0x51d7b edx)"}


def main():
    pay = open(PAY, "rb").read()
    anch = SS.build_anchors(pay)
    tally = Counter()
    for path in sys.argv[1:]:
        try:
            mem = zipfile.ZipFile(path).read("Memory")
        except Exception as e:                          # noqa: BLE001
            print(f"{os.path.basename(path)}: UNREADABLE {e}")
            continue
        votes, _ = SS.find_base(mem, anch)
        if not votes:
            print(f"{os.path.basename(path)}: NO BASE VOTE")
            continue
        B, nv = votes.most_common(1)[0]
        if nv < 5:
            continue
        base = B + OFF + OBJ
        count = struct.unpack_from("<H", mem, base + 0x3000)[0]
        recs = []
        for i in range(min(count or 0, 0x400)):
            v = struct.unpack_from("<I", mem, base + i * 12 + 4)[0]
            if not v or v + 0x40 + 0x88 > len(mem):
                continue
            rec = v + 0x88 if mem[v + 0x88:v + 0x8c] == MAGIC else \
                  (v if mem[v:v + 4] == MAGIC else 0)
            if not rec:
                continue
            nm = mem[rec + 0x20:rec + 0x20 + 32].split(b"\0")[0]
            if nm == b"PLANLIST":
                recs.append((i, rec))
        out = [f"{os.path.basename(path)} B={B:#x} count={count}"]
        for i, rec in recs:
            lo, hi = max(0, rec - 0x400), min(len(mem) - 0x910, rec + 0x400)
            hits = []
            s = lo
            while True:
                o = mem.find(RECT, s, hi)
                if o < 0:
                    break
                hits.append(o - 8)          # base such that base+8 == rect
                s = o + 1
            for bse in hits:
                cb = struct.unpack_from("<I", mem, bse + 0x8fa)[0]
                cb8f6 = struct.unpack_from("<I", mem, bse + 0x8f6)[0]
                pitch = struct.unpack_from("<H", mem, bse + 0x8c9)[0]
                c6 = mem[bse + 0xc6]
                c5 = mem[bse + 0xc5]
                out.append(f"  slot={i:#x} rec={rec:#x} base={bse:#x} "
                           f"delta_rec_base={bse-rec:#x} pitch={pitch} "
                           f"b_c5={c5:#x} b_c6={c6:#x} "
                           f"cb d={cb-B+0x88:#x} cb8f6 d={cb8f6-B+0x88:#x}")
                tally[("pitch", pitch)] += 1
                tally[("cb", cb - B + 0x88)] += 1
                tally[("delta", bse - rec)] += 1
            if not hits:
                out.append(f"  slot={i:#x} rec={rec:#x}: no 120,120,520,420 "
                           f"in rec-0x400..rec+0x400")
        # global scan: live pointers to the candidate callbacks
        for cand, what in CANDS.items():
            pat = struct.pack("<I", B - 0x88 + cand)
            n, s, where = 0, 0, []
            while True:
                o = mem.find(pat, s)
                if o < 0:
                    break
                n += 1
                if len(where) < 6:
                    where.append(hex(o))
                s = o + 1
            out.append(f"  live ptrs -> {cand:#x} ({what}): {n} at {where}")
            tally[("globalptr", cand)] += n
        print("\n".join(out))
    print("\nTALLY")
    for k, n in tally.most_common(30):
        print("  ", k, n)


if __name__ == "__main__":
    main()
