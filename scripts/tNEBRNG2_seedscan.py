#!/usr/bin/env python3
"""tNEBRNG-2: is the nebula-ring seed PERSISTED anywhere in a save?

Inputs: work/tNEBRNG1_tables.json (40 distinct vendor ring tables, each with
its save dir) and work/tNEBRNG1_seeds.txt (40 brute-forced witness seeds with
their (j,h) lattice).  Seeds are PAIRED TO TABLES BY REPLAY of the closed
generator law (docs/re/_wip_tNEBRNG1.md F1/F3), never by line order:

    LCG   s = s*0x41C64E6D + 0x3039 ; out = (s>>16) & 0x7fff   (0x7824f)
    az_i  = 40*i + (r1_i % 30) - 15        j_i = r1_i % 30
    h_i   = r2_i % 600

For each save that yielded a table, three measurements:

  (A) THE FIELD THE ASSIGNMENT NAMED: DS+0x12e10 + 0x48a6 = DS 0x176b6.
      Static census (docs/re/_wip_tNEBRNG2.md F1) shows the only three writers
      of [reg+0x48a6] store the CONSTANTS 0 / 0xffffffff, so it cannot hold a
      seed.  Read it anyway and census the values.
      Pointer law (OQ-011 CLOSED): DS-relative D -> member offset
      0x242000 + D + H; H from the 639/479/640/480 + 'DATA' signature.

  (B) THE DECISIVE TEST: scan the ENTIRE Memory member for the witness seed's
      own 4 bytes, and for its LCG predecessor and its first 8 successors.
      If the value appears NOWHERE in a save, the seed is not persisted at ANY
      offset -- the citable negative that closes seam BG2-A.

  (C) ds:0x9730, the single global LCG state (the rand/srand pair
      0x7824f/0x78273 is its only writer in the whole image).

NOTE (correction to the tNEBRNG-2 assignment text): the inverse it supplied,
0xB9B33993, is WRONG -- assert nxt(prev(s))==s fails for it.  The true inverse
of 0x41C64E6D mod 2^32 is 0xeeb9eb65 (verified below by construction).

Usage: tNEBRNG2_seedscan.py [--max N]
"""
import json
import math
import os
import struct
import sys
import zipfile

D_BASE = 0x242000
SIG_DIMS = (639, 479, 640, 480)
SEED_FIELD_DS = 0x12e10 + 0x48a6   # 0x176b6, per the assignment's base law
LCG_STATE_DS = 0x9730              # ds:0x9730, the sole rand() state
A = 0x41C64E6D
C = 0x3039
M = 1 << 32
INV_A = 0xEEB9EB65


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, D_BASE + 0x48518 + h) == SIG_DIMS
                and mem[D_BASE + 0x48528 + h:D_BASE + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def nxt(s):
    return (s * A + C) % M


def prev(s):
    return ((s - C) * INV_A) % M


def lat(recs):
    """the INTEGER lattice criterion tNEBRNG-1 used (scripts/tNEBRNG1_replay.py
    lat()): azimuth degrees from atan2(-z, x) rounded, plus the height.  The
    table stores x/y/z (rec a/b/c), NOT the azimuth, so the azimuth must be
    recovered by atan2 the same way the replay verifier does."""
    return tuple((round(math.degrees(math.atan2(-r["c"], r["a"]))) % 360,
                  round(r["b"])) for r in recs)


def main(argv):
    for s in (0x12345678, 0xDEADBEEF, 0x30C937B3, 0, 1):
        assert nxt(prev(s)) == s, "LCG inverse wrong"
        assert prev(nxt(s)) == s, "LCG inverse wrong"
    print("LCG inverse verified: inv(0x41C64E6D) = 0x%X (the assignment's "
          "0xB9B33993 FAILS this assert)" % INV_A)

    maxn = None
    if "--max" in argv:
        maxn = int(argv[argv.index("--max") + 1])

    tables = json.load(open("work/tNEBRNG1_tables.json"))
    seeds = []
    for line in open("work/tNEBRNG1_seeds.txt"):
        if "seed0=" not in line:
            continue
        seeds.append((int(line.split("seed0=")[1].split()[0], 16),
                      [int(x) for x in line.split("|")[1].split()]))
    print("tables %d, witness seeds %d" % (len(tables), len(seeds)))

    # pair by replay: seed -> lattice must equal the table's lattice
    # pair by the tNEBRNG-1 lattice criterion: replay each seed with the
    # transcribed generator and match the integer lattice to a table.
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import importlib.util
    _spec = importlib.util.spec_from_file_location(
        "replay_tn1", os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                   "tNEBRNG1_replay.py"))
    _rp = importlib.util.module_from_spec(_spec)
    _spec.loader.exec_module(_rp)
    want = {lat(t["recs"]): t for t in tables}
    pairs = []
    unmatched_seeds = []
    for seed, _flat in seeds:
        key = lat(_rp.generate(seed))
        if key in want:
            pairs.append((want.pop(key), seed))
        else:
            unmatched_seeds.append(hex(seed))
    if unmatched_seeds:
        print("SEEDS WITH NO MATCHING TABLE:", unmatched_seeds)
    print("paired by replay: %d/%d tables" % (len(pairs), len(tables)))

    rows = []
    for t, seed in pairs[:maxn] if maxn else pairs:
        d = os.path.dirname(t["dir"])
        try:
            mem = zipfile.ZipFile(t["dir"]).read("Memory")
        except Exception as e:
            rows.append({"dir": d, "err": str(e)})
            continue
        H = find_H(mem)
        if H is None:
            rows.append({"dir": d, "err": "no H"})
            continue
        seed_field = struct.unpack_from("<I", mem, D_BASE + SEED_FIELD_DS + H)[0]
        lcg = struct.unpack_from("<I", mem, D_BASE + LCG_STATE_DS + H)[0]
        cands = {"seed": seed, "prev": prev(seed)}
        s = seed
        for k in range(1, 9):
            s = nxt(s)
            cands["next%d" % k] = s
        hits = {}
        for name, v in cands.items():
            p = mem.find(struct.pack("<I", v))
            if p >= 0:
                hits[name] = hex(p)
        rows.append({"dir": d, "seed": hex(seed), "seed_field_176b6": hex(seed_field),
                     "lcg_9730": hex(lcg), "blob_hits": hits})
        print("%-44s seed=%-12s [176b6]=%-12s [9730]=%-12s hits=%s"
              % (d, hex(seed), hex(seed_field), hex(lcg), hits or "NONE"))

    ok = [r for r in rows if "seed_field_176b6" in r]
    vals = {}
    for r in ok:
        vals[r["seed_field_176b6"]] = vals.get(r["seed_field_176b6"], 0) + 1
    print("\n== SUMMARY over %d paired saves (%d readable) ==" % (len(rows), len(ok)))
    print("DS 0x176b6 value census:", vals)
    print("witness-seed-value hits anywhere in the Memory blob:",
          sum(1 for r in ok if r["blob_hits"]), "of", len(ok))
    lcgs = [r["lcg_9730"] for r in ok]
    print("ds:0x9730 distinct:", len(set(lcgs)), sorted(set(lcgs))[:8])
    json.dump(rows, open("work/tNEBRNG2_seedscan.json", "w"), indent=1)


if __name__ == "__main__":
    main(sys.argv[1:])
