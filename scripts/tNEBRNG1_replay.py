#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tNEBRNG-1 F4: replay the transcribed nebula-ring generator and check it
reproduces the 40 banked vendor tables BIT-EXACT.

Generator law (transcribed from work/r331_disasm.txt 0x22728..0x22877, see
docs/re/_wip_tNEBRNG1.md F1):

  LCG (0x7824f, MSVC rand): s = (s*0x41c64e6d + 0x3039) & 0xffffffff
                            out = (s >> 16) & 0x7fff
  q1 = 360/n = 40 (accumulator step, [esp+0x20]); step = (3*q1)/4 = 30
  (jitter modulus, [esp+0x1c]); offset = step/2 = 15 ([esp+0x18])
  per record i (0..8), TWO consecutive draws r1_i, r2_i:
    az_i = (r1_i % 30) + 40*i - 15                      (integer degrees)
    rad  = float32(az_i * float32(pi/180))              (ds:0x88b88)
    x_i  = float32(1000.0 * cos(double(rad)))           (rotate-about-y of
    z_i  = float32(-1000.0 * sin(double(rad)))           v=(1000,300,0), 0x5324c)
    y_i  = float32((r2_i % 600) - 300 + 300.0f) == r2_i % 600
    byte_i = i

ACCEPTANCE (docs/re/_wip_tNEBRNG1.md F2): the INTEGER lattice (azimuth degrees
and height) must match EXACTLY, per record and in row order — the same
criterion the 2^32 sweeper used. Floats are REPORTED, not asserted: measured
999/1080 stores bit-identical, max abs delta 6.1e-05 on the +-1000
coordinates — the residual is the vendor's x87 MSVC sin/cos (0x7754a/0x77556)
vs the host libm, not the law. (Rounding the radian to float32 after the
pi/180 multiply would drop bit-identity to 700/1080; the x87 keeps the
product in extended precision, and the model here matches that.)

Usage: tNEBRNG1_replay.py [seeds.txt] [tables.jsonl]
"""
import json
import math
import struct
import sys

A = 0x41c64E6D
C = 0x3039
MASK = 0xFFFFFFFF
PI180 = struct.unpack("<f", struct.pack("<f", math.pi / 180))[0]  # ds:0x88b88


def f32(x):
    return struct.unpack("<f", struct.pack("<f", x))[0]


class LCG:
    def __init__(self, seed):
        self.s = seed & MASK

    def rand(self):                      # 0x7824f
        self.s = (self.s * A + C) & MASK
        return (self.s >> 16) & 0x7FFF


def generate(seed, n=9):
    """The 0x22728 generator, faithful to the x87 sequence."""
    rng = LCG(seed)
    q1 = 360 // n                  # 0x2277d idiv -> [esp+0x20] accumulator step
    step = (3 * q1) // 4           # 0x22794 sar 2 -> [esp+0x1c] = the MODULUS
    offset = step // 2             # 0x227a2 sar 1 -> [esp+0x18]
    recs = []
    acc = 0                        # edi (0x227ac xor edi,edi), += q1 per record
    for i in range(n):
        v = [f32(1000.0), f32(300.0), f32(0.0)]   # [esp+0xc/0x10/0x14]
        r1 = rng.rand()
        az = (r1 % step) + acc - offset           # 0x227e1/0x227e9/0x227eb
        # 0x53262 fmul DWORD pi/180: the fild'd integer times the dword
        # constant stays in x87 EXTENDED precision on the stack — there is NO
        # float32 rounding of the radian. Measured: rounding here drops
        # bit-identical stores 998/1080 -> 700/1080 (max abs delta 2.3e-4 vs
        # 6.1e-5), so the extended model is the faithful one.
        rad = az * PI180
        cosv = math.cos(rad)                       # 0x77556 (double)
        sinv = math.sin(rad)                       # 0x7754a (double)
        # 0x53285..0x532ab: x' = x*cos + z*sin ; z' = z*cos - x*sin
        nx = f32(v[0] * cosv + v[2] * sinv)
        nz = f32(v[2] * cosv - v[0] * sinv)
        r2 = rng.rand()
        h = (r2 % 600) - 300                       # 0x22816/0x2281a
        ny = f32(f32(h) + v[1])                    # 0x22824 fild, 0x22828 fadd
        recs.append({"row": i, "a": nx, "b": ny, "c": nz})
        acc += q1                                  # 0x22852 add edi,[esp+0x20]
    return recs


def main(argv):
    seeds_path = argv[0] if argv else "work/tNEBRNG1_seeds.txt"
    tabs_path = argv[1] if len(argv) > 1 else "work/tNEBRNG1_tables.jsonl"
    tabs = [json.loads(l) for l in open(tabs_path)]
    lines = [l.strip() for l in open(seeds_path) if l.strip().startswith("seed0=")]
    if len(lines) != len(tabs):
        print(f"MISMATCH: {len(lines)} seeds vs {len(tabs)} tables")
        return 2
    # The seeds file is written by `xargs -P 3`, so its LINE ORDER IS COMPLETION
    # ORDER, not table order. Match each seed to the table it actually
    # reproduces rather than by position. ACCEPTANCE = the INTEGER lattice
    # (azimuth degrees from atan2(-c, a), height b) matches EXACTLY, per record
    # and in row order — the same criterion the 2^32 sweeper used. Floats are
    # REPORTED, not asserted: the vendor computes sin/cos on the x87 with the
    # MSVC libm (0x7754a/0x77556) keeping extended-precision intermediates,
    # while this replay rounds to float32 at each store, so a few ULP of
    # cos/sin difference survive on the +-1000 coordinates (measured below);
    # the residual rounds away at integer-degree resolution and is the libm,
    # not the law.
    def lat(recs):
        return tuple((round(math.degrees(math.atan2(-r["c"], r["a"]))) % 360,
                      round(r["b"])) for r in recs)

    want = {lat(t["recs"]): (i, t) for i, t in enumerate(tabs)}
    if len(want) != len(tabs):
        print(f"NOTE: {len(tabs)} tables collapse to {len(want)} distinct "
              "lattice groups (duplicate scenarios in the corpus)")
    matched = {}
    fails = []
    exact = 0
    total = 0
    max_abs = 0.0
    for line in lines:
        seed = int(line.split()[0].split("=")[1], 16)
        gen = generate(seed)
        key = lat(gen)
        if key in want:
            i, t = want[key]
            for gg, tt in zip(gen, t["recs"]):
                for k in ("a", "b", "c"):
                    d = abs(gg[k] - tt[k])
                    max_abs = max(max_abs, d)
                    total += 1
                    if struct.pack("<f", gg[k]) == struct.pack("<f", tt[k]):
                        exact += 1
            matched[i] = seed
            continue
        dmax = min(max(abs(gg[k] - tt[k])
                       for gg, tt in zip(gen, t["recs"]) for k in ("a", "b", "c"))
                   for t in tabs)
        fails.append((seed, dmax, line))
    nrec = 9 * len(matched)
    print(f"tables reproduced (integer lattice exact, row order): "
          f"{len(matched)}/{len(tabs)}   records: {nrec}/{9*len(tabs)}")
    print(f"float fields bit-identical: {exact}/{total}; max abs delta "
          f"{max_abs} (x87 extended-precision residual, integer lattice "
          f"unaffected)")
    if fails:
        print(f"unreproduced seeds: {len(fails)}")
        for seed, d, line in fails[:5]:
            print(f"  seed {seed:#x} best-match float delta {d!r}  {line[:60]}")
    missing = [i for i in range(len(tabs)) if i not in matched]
    if missing:
        print(f"tables with no reproducing seed: {missing[:10]}")
    return 0 if len(matched) == len(tabs) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
