#!/usr/bin/env python3
"""t631-SHIPLISTALIGN-A3: which callback address is LIVE in +0x8fa?

WHY. The PLANLIST msg-51 fill handler installs edx=0x25d4c via 0x33458 at
0x3b743 (F6). But fn 0x25d30 (size 1580 per work/functions_full.tsv) reads
like a DATA REFRESH, not a row painter: 23 calls to the record reader
0x20b44, ZERO calls to any shape blitter (0x5caac/0x5cf96/0x5d5a1) and zero
calls to the text fn 0x2fb38 (call-graph audit this iteration). Meanwhile the
generic TYPE-10 list painter 0x32950 unconditionally `call dword [esi+0x8fa]`
per row at 0x32a9c with eax = esp = the row rect struct. So read the LIVE
widget from a save and see what is actually in +0x8fa / +0x8c9 (pitch).

ADDRESSING (tFIXUPAUDIT convention A + pointer law, docs/re/r1-savestate.md):
  registry object member = B + 0x82bb0 + 0x7a35c, count u16 at +0x3000,
  entry stride 12, entry+4 = guest-linear pointer to a magic-0x12345678
  record with the name at rec+0x20 (t316 S1 / tFIXUPAUDIT F3: entry pointer
  V resolves at member V+0x88).
  The installer writes pitch 0x4b at [obj+0x8c9] and cb at [obj+0x8fa] where
  obj = the 0x56d1c lookup result for name 0x1e90 'PLANLIST'. Whether that
  object IS the magic record (offset 0) or sits 0xb0 below it is not yet
  pinned, so this script PROBES both spellings and lets the pitch=75
  positive control decide.
  Decode a live guest-linear value to Ghidra space: d = v - B + 0x88.

Usage: t631SHIPLISTALIGN_a3_livecb.py SAVE.SAV [more...]
Exit 0 = census produced.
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


def probe(mem, B, wid, label, vals):
    def u32(a):
        return struct.unpack_from("<I", mem, a)[0] if 0 <= a <= len(mem) - 4 else 0

    def u16(a):
        return struct.unpack_from("<H", mem, a)[0] if 0 <= a <= len(mem) - 2 else 0

    cb = u32(wid + 0x8fa)
    cb8f6 = u32(wid + 0x8f6)
    pitch = u16(wid + 0x8c9)
    vals[("pitch@" + label, pitch)] += 1
    vals[("cb@" + label, cb - B if cb else 0)] += 1
    vals[("cb8f6@" + label, cb8f6 - B if cb8f6 else 0)] += 1
    return f"{label}: cb d={cb - B:#x} cb8f6 d={cb8f6 - B:#x} pitch={pitch}"


def main():
    pay = open(PAY, "rb").read()
    anch = SS.build_anchors(pay)
    vals = Counter()
    nsav = 0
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
            print(f"{os.path.basename(path)}: weak base vote {nv}")
            continue
        nsav += 1
        base = B + OFF + OBJ
        count = struct.unpack_from("<H", mem, base + 0x3000)[0]
        descs = []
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
            # probe candidate widget bases: the record itself, and 0xb0 below
            descs.append(f"slot={i:#x} rec={rec:#x} "
                         + " || ".join(probe(mem, B, rec + d, f"rec{d:+#x}", vals)
                                       for d in (0, -0xb0)))
        print(f"{os.path.basename(path)}: B={B:#x} count={count}")
        for t in descs:
            print("   ", t)
    print(f"\nTALLY over {nsav} saves — (what, decoded d / pitch): count")
    for k, n in vals.most_common(24):
        print("  ", k, n)


if __name__ == "__main__":
    main()
