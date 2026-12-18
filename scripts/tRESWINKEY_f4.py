#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tRESWINKEY_f4.py — MEASURE the [0x9f108] pump-scale key constants at RUNTIME.

Static trap (F3): the f64 immediates in the Z/X arms 0x479e1/0x47a1c are
FIXUP-SITE pointers into the obj1 data pool (file offsets 0x24f4/0x2504), so
work/ascend_restored.bin shows garbage there. The runtime guest-linear
address is 0x242000 + file_off (OQ-011 POINTER LAW), and a guest linear L
lives at Memory-member offset L + H (H = BDA-derived header shift).

Reads per save (all guest-linear, D_BASE = 0x242000):
  0x24f4 f64  MULT_X  (X-arm multiplier, guard HI)
  0x24fc f64  LO      (Z-arm lower guard)
  0x2504 f64  MULT_Z  (Z-arm multiplier)
  0x850a0-pool-relative f32 HI guard: file 0x850a0 is image-payload data
        (NOT a fixup target here — the fcomp at 0x47a22's immediate decoded
        0x850a0, so runtime linear = 0x242000+0x850a0? NO: decoded_off is the
        payload offset; runtime linear = P0 + off. We read BOTH the payload
        f32 at 0x850a0 (static) and the runtime copy via member.)
  0x9f108 f32 THE PUMP SCALE itself, plus neighbours 0x9f100..0x9f114.
Exit 0 always; prints a histogram.
"""
import math, os, struct, sys, zipfile
from collections import Counter

D_BASE = 0x242000

def bda_h(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]

def main():
    dirs = sys.argv[1:] or ["work/r1/playcap/save"]
    hist_scale = Counter()
    hist_multz = Counter()
    hist_multx = Counter()
    hist_lo = Counter()
    hist_hi = Counter()
    rows = []
    n = 0
    for d in dirs:
        for root, _, files in os.walk(d):
            for fn in sorted(files):
                if not fn.endswith(".sav"):
                    continue
                p = os.path.join(root, fn)
                try:
                    with zipfile.ZipFile(p) as z:
                        if "Memory" not in z.namelist():
                            continue
                        mem = z.read("Memory")
                except Exception as e:
                    rows.append((p, "ERR", str(e)[:60])); continue
                hs = bda_h(mem)
                if len(hs) != 1:
                    rows.append((p, "H?", str(hs))); continue
                h = hs[0]
                def f32(off): return struct.unpack_from("<f", mem, D_BASE + off + h)[0]
                def f64(off): return struct.unpack_from("<d", mem, D_BASE + off + h)[0]
                try:
                    scale = f32(0x9f108)
                    mult_x = f64(0x24f4)
                    lo = f64(0x24fc)
                    mult_z = f64(0x2504)
                    hi = f32(0x24f0)
                    nb = [f32(0x9f100 + 4*i) for i in range(6)]
                except struct.error as e:
                    rows.append((p, "OOB", str(e))); continue
                n += 1
                hist_scale[repr(scale)] += 1
                hist_multz[repr(mult_z)] += 1
                hist_multx[repr(mult_x)] += 1
                hist_lo[repr(lo)] += 1
                hist_hi[repr(hi)] += 1
                if n <= 3:
                    rows.append((p, "sample", f"scale={scale!r} multZ={mult_z!r} "
                                 f"LO={lo!r} multX={mult_x!r} HI={hi!r} nb={[f'{v:.4g}' for v in nb]}"))
    print(f"saves decoded: {n}")
    for name, hist in (("scale[0x9f108]", hist_scale), ("MULT_Z[0x2504]", hist_multz),
                       ("LO[0x24fc]", hist_lo), ("MULT_X[0x24f4]", hist_multx),
                       ("HI[0x850a0 f32]", hist_hi)):
        print(f"{name}: {dict(hist.most_common(5))}")
    for r in rows[:12]:
        print(r)

main()
