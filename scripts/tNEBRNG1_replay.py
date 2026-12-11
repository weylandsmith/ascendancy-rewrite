#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tNEBRNG-1 F4: replay the transcribed nebula-ring generator and check it
reproduces the 40 banked vendor tables BIT-EXACT.

Generator law (transcribed from work/r331_disasm.txt 0x22728..0x22877, see
docs/re/_wip_tNEBRNG1.md F1):

  LCG (0x7824f, MSVC rand): s = (s*0x41c64e6d + 0x3039) & 0xffffffff
                            out = (s >> 16) & 0x7fff
  STEP = 30, OFFSET = 15 (from 360/n with n = 9, 0x2277d/0x22794/0x227a2)
  per record i (0..8), TWO consecutive draws r1_i, r2_i:
    az_i = (r1_i % 30) + 30*i - 15                      (integer degrees)
    rad  = float32(az_i * float32(pi/180))              (ds:0x88b88)
    x_i  = float32(1000.0 * cos(double(rad)))           (rotate-about-y of
    z_i  = float32(-1000.0 * sin(double(rad)))           v=(1000,300,0), 0x5324c)
    y_i  = float32((r2_i % 600) - 300 + 300.0f) == r2_i % 600
    byte_i = i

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
        rad = f32(az * PI180)                      # 0x53262 fmul float32
        cosv = math.cos(rad)                       # 0x77556 (double)
        sinv = math.sin(rad)                       # 0x7754a (double)
        # 0x53285..0x532ab: x' = x*cos + z*sin ; z' = z*cos - x*sin
        nx = f32(f32(v[0] * cosv) + f32(v[2] * sinv))
        nz = f32(f32(v[2] * cosv) - f32(v[0] * sinv))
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
    # reproduces (bit-exact on all 9 records) rather than by position.
    def bits(recs):
        return b"".join(struct.pack("<3f", r["a"], r["b"], r["c"])
                        + bytes([r["row"]]) for r in recs)
    want = {bits(t["recs"]): (i, t["dir"]) for i, t in enumerate(tabs)}
    if len(want) != len(tabs):
        print(f"NOTE: {len(tabs)} tables collapse to {len(want)} distinct "
              "fingerprint groups (duplicate scenarios in the corpus)")
    matched = {}
    fails = []
    worst = 0.0
    for line in lines:
        seed = int(line.split()[0].split("=")[1], 16)
        gen = generate(seed)
        g = bits(gen)
        if g in want:
            i, d = want[g]
            matched[i] = (seed, d)
            continue
        dmax = 0.0
        for t in tabs:
            d = max(abs(gg[k] - tt[k])
                    for gg, tt in zip(gen, t["recs"]) for k in ("a", "b", "c"))
            dmax = min(dmax, d)
        worst = max(worst, dmax)
        fails.append((seed, dmax, line))
    nrec = sum(9 for _ in matched)
    print(f"tables reproduced BIT-EXACT from a brute-forced LCG seed: "
          f"{len(matched)}/{len(tabs)}   records: {nrec}/{9*len(tabs)}")
    if fails:
        print(f"unreproduced seeds: {len(fails)} (worst best-match float delta "
              f"{worst!r})")
        for seed, d, line in fails[:5]:
            print(f"  seed {seed:#x} best-delta {d!r}  {line[:60]}")
    missing = [i for i in range(len(tabs)) if i not in matched]
    if missing:
        print(f"tables with no reproducing seed: {missing[:10]}")
    return 0 if len(matched) == len(tabs) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
