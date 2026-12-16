#!/usr/bin/env python3
"""t631-SHIPLISTALIGN-B3: disassemble the REAL PLANLIST row painter from the
LIVE save image, not the restored image.

Established this iteration (B2, scripts/t631SHIPLISTALIGN_b2_delta.py):
across payload 0x1000..0x62000 there are exactly 71 sites where a live u32
decodes (d = live - P0) to file_value + 0x14bb0, and ALL 71 sit at offsets
with off%4 != 0 — r1_restore_sites.py rewrites only ALIGNED differing u32s,
so UNALIGNED link-time immediates survive unrelocated into
work/ascend_restored.bin. H1 (target = live - P0) beats H2 (target = the
stale file value) 20/71 vs 0/71 on the prologue test. One of the 71 is the
PLANLIST row-callback installer at 0x3b71d: file edx=0x25d4c, live
edx=0x1f9d4c -> 0x3a8fc.

So every byte of the painter must be read LIVE. This script diffs the live
image against the restored image over the painter and its callees, prints
any differing offset (flagging off%4 != 0, i.e. a stale immediate in the
restored image), and disassembles the LIVE bytes.
"""
import os
import struct
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_sav_scan as SS  # noqa: E402
from capstone import Cs, CS_ARCH_X86, CS_MODE_32  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAY = os.path.join(ROOT, "work", "ascend_restored.bin")
md = Cs(CS_ARCH_X86, CS_MODE_32)
REGIONS = {
    "row painter 0x3a8fc..0x3aa0a": (0x3a8fc, 0x3aa0a),
    "anchor fn 0x2fed0": (0x2fed0, 0x2ffc0),
    "shape resolve 0x3c84c": (0x3c84c, 0x3c8c0),
    "text fn 0x2fb38": (0x2fb38, 0x2fbc0),
    "blitter 0x5d5a1": (0x5d5a1, 0x5d620),
    "installer 0x3b710..0x3b748": (0x3b710, 0x3b748),
    "ctor init 0x32546..0x32648": (0x32546, 0x32648),
    "list paint 0x32950..0x32b00": (0x32950, 0x32b00),
}


def main():
    pay = open(PAY, "rb").read()
    anch = SS.build_anchors(pay)
    mem = zipfile.ZipFile(sys.argv[1]).read("Memory")
    votes, _ = SS.find_base(mem, anch)
    B, nv = votes.most_common(1)[0]
    P0 = B - 0x88
    print(f"B={B:#x} P0={P0:#x} votes={nv}/{len(anch)}")
    want = sys.argv[2:] or list(REGIONS)
    for name in want:
        lo, hi = REGIONS[name]
        f, l = pay[lo:hi], mem[B + lo:B + hi]
        diffs = []
        for i in range(hi - lo):
            if f[i] != l[i]:
                off = lo + i
                # index within the region buffer, not the absolute offset
                u = struct.unpack_from("<I", l, i)[0] if i + 4 <= hi - lo else 0
                uf = struct.unpack_from("<I", f, i)[0] if i + 4 <= hi - lo else 0
                diffs.append((off, off % 4, uf, u, u - P0))
        print(f"\n===== {name}: live-vs-restored differing bytes: "
              f"{len(diffs)} (unaligned-u32 sites: "
              f"{sum(1 for d in diffs if d[1])})")
        for off, m, uf, u, d in diffs:
            print(f"   off={off:#x} mod4={m} file_u32={uf:#x} live_u32={u:#x} "
                  f"live-P0={d:#x} {'STALE-IN-RESTORED' if m else ''}")
        for ins in md.disasm(l, lo):
            mark = "  <== LIVE-ONLY BYTES" if any(
                ins.address <= d[0] < ins.address + ins.size for d in diffs) else ""
            print(f"{ins.address:#07x}  {ins.mnemonic}\t{ins.op_str}{mark}")


if __name__ == "__main__":
    main()
