#!/usr/bin/env python3
"""t631-SHIPLISTALIGN-A3c: where does the live +0x8fa actually live, and does
the loader patch the installer's immediate?

A3b found: (a) the PLANLIST magic record at member 0xfe689c in all 20 saves,
with the windows.txt rect 120,120,520,420 at rec+8; (b) reading +0x8fa there
yields a value decoding to 0x32498 and pitch(+0x8c9)=14 — NOT the installer's
0x25d4c/75; (c) a whole-memory search for the GUEST-LINEAR encoding of
0x50d10 hit exactly once, at payload 0x51d7c = the immediate inside the fleet
installer's own `mov edx,0x50d10` (0x51d7b) — i.e. no live widget field held
it; and (d) ZERO hits for the guest encoding of 0x25d4c, even though the
PLANLIST installer's immediate at payload 0x3b71e must hold one of the two
encodings. (d) is the discriminator this probe settles.

PROBE 1: live bytes at the two installer immediates (payload 0x3b71e and
  0x51d7c): raw file value vs live value, per save.
PROBE 2: whole-member search for BOTH encodings (raw payload-offset form and
  guest-linear form) of every +0x8fa installer value from the 20 call sites of
  FUN_00033458 (0x33458): 0x1d8e8 ctor default, plus the per-widget values.
  Report payload offsets of hits so a hit inside code is distinguishable from
  a hit in a widget object.
PROBE 3: dump the neighbourhood of the PLANLIST record to locate the real
  widget object: scan rec-0x800..rec+0x1400 (aligned) for u16(+0x8c9) in
  10..200 AND u32(+0x8fa) decoding into code range 0x10000..0x60000.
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
OFF, OBJ = 0x82bb0, 0x7a35c
MAGIC = struct.pack("<I", 0x12345678)
# the 20 edx-immediates at the call sites of FUN_00033458 (from
# scripts/t631SHIPLISTALIGN_rowcb.py, read off the disassembly)
CB_VALUES = {0x1d8e8: "ctor default (0x32612)",
             0x25d4c: "PLANLIST fill installer (0x3b743)",
             0x50d10: "fleet (0x51d86)", 0x3b920: "site 0x518df",
             0x4d6c4: "GIZLIST (0x4df8a)", 0x20838: "site 0x355d1",
             0x20170: "site 0x355f3", 0x21690: "site 0x36405",
             0x227bc: "site 0x378db"}
IMM_SITES = {"PLANLIST installer imm": 0x3b71e, "fleet installer imm": 0x51d7c}


def main():
    pay = open(PAY, "rb").read()
    anch = SS.build_anchors(pay)
    tally = Counter()
    for path in sys.argv[1:]:
        mem = zipfile.ZipFile(path).read("Memory")
        votes, _ = SS.find_base(mem, anch)
        if not votes:
            print(f"{os.path.basename(path)}: NO BASE VOTE")
            continue
        B, nv = votes.most_common(1)[0]
        P0 = B - 0x88
        print(f"== {os.path.basename(path)} B={B:#x} P0={P0:#x}")
        # PROBE 1
        for name, p in IMM_SITES.items():
            raw = struct.unpack_from("<I", pay, p)[0]
            live = struct.unpack_from("<I", mem, B + p)[0]
            print(f"   {name} payload {p:#x}: file={raw:#x} live={live:#x} "
                  f"live-decodes={live - P0:#x}")
            tally[("imm", name, live == raw, live - P0)] += 1
        # PROBE 2
        for cand, what in CB_VALUES.items():
            raw_hits, live_hits = [], []
            pr, pl = struct.pack("<I", cand), struct.pack("<I", P0 + cand)
            for pat, sink in ((pr, raw_hits), (pl, live_hits)):
                s = 0
                while True:
                    o = mem.find(pat, s)
                    if o < 0:
                        break
                    sink.append(o - B)
                    s = o + 1
            print(f"   cand {cand:#x} ({what}): raw-hits={len(raw_hits)} "
                  f"{[hex(x) for x in raw_hits[:8]]} "
                  f"live-hits={len(live_hits)} {[hex(x) for x in live_hits[:8]]}")
            tally[("cand", cand, len(live_hits), len(raw_hits))] += 1
        # PROBE 3
        base = B + OFF + OBJ
        count = struct.unpack_from("<H", mem, base + 0x3000)[0]
        for i in range(min(count or 0, 0x400)):
            v = struct.unpack_from("<I", mem, base + i * 12 + 4)[0]
            if not v or v + 0x40 + 0x88 > len(mem):
                continue
            rec = v + 0x88 if mem[v + 0x88:v + 0x8c] == MAGIC else \
                  (v if mem[v:v + 4] == MAGIC else 0)
            if not rec:
                continue
            nm = mem[rec + 0x20:rec + 0x20 + 32].split(b"\0")[0]
            if nm != b"PLANLIST":
                continue
            hits = []
            for bse in range(max(0, rec - 0x800) & ~3,
                             min(len(mem) - 0x1400, rec + 0x1400), 4):
                pitch = struct.unpack_from("<H", mem, bse + 0x8c9)[0]
                cb = struct.unpack_from("<I", mem, bse + 0x8fa)[0]
                d = cb - P0
                if 10 <= pitch <= 200 and 0x10000 <= d <= 0x60000:
                    hits.append((bse - rec, pitch, d))
            print(f"   PLANLIST rec={rec:#x} widget-candidates "
                  f"(delta,pitch,cb_d): {[(hex(a), p, hex(c)) for a, p, c in hits[:12]]}")
            for h in hits:
                tally[("widget", h[0], h[1], h[2])] += 1
    print("\nTALLY")
    for k, n in tally.most_common(40):
        print("  ", k, n)


if __name__ == "__main__":
    main()
