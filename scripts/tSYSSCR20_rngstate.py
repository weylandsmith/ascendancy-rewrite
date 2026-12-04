#!/usr/bin/env python3
"""tSYSSCR-20 — RNG-STATE SEED-INVARIANT TEST for the roster-shuffle law.

LAW (disasm, docs/re/_wip_tSYSSCR20.md F2a/F2b):
  rng 0x7824f: state=[ds:0x9730]; state = state*0x41c64e6d + 0x3039;
  out = (state>>16)&0x7fff.  Roster loop 0x22f6c: owner0 = player spec (no
  draw); owners r>=1: bl = rng()%21, REDRAW on collision with rows 0..r-1.

INVARIANTS (A=0x41c64e6d is ODD => congruence mod 2^16 is invariant under
any number of LCG steps):
  I1 (identity check): within one lineage, state_i == state_j (mod 2^16)
      for ALL saves i,j of that run. Violation => wrong address / reseed.
  I2 (seed law): two runs share a roster => states congruent mod 2^16;
      different rosters => NOT congruent (collision prob ~2^-16 per pair).
  Rosters from tSYSSCR19_rowbase.out (row+1 bytes, earliest save per lineage).
RC=0 always; prints per-lineage state + congruence matrix vs roster groups.
"""
import os, os.path as op, struct, sys, glob, zipfile
from collections import defaultdict

ROOT = op.dirname(op.dirname(op.abspath(__file__)))
sys.path.insert(0, op.join(ROOT, "scripts"))
import r1_slot as S

A, C = 0x41c64e6d, 0x3039
M32 = 0xffffffff
OFF = 0x82bb0
DS_RNG = 0x9730

pay = open(op.join(ROOT, "work/ascend_payload.bin"), "rb").read()

def rng_state(mem, B):
    return struct.unpack_from("<I", mem, B + OFF + DS_RNG)[0]

def roster(mem, B):
    M = B + OFF
    n = struct.unpack_from("<H", mem, M + 0x12e10 + 0xd88)[0]
    return [mem[M + 0x12e16 + 0x1ee * r + 1] for r in range(min(n, 8))]

# roster map from the tSYSSCR-19 output (authoritative, same earliest saves)
rosters = {}
for line in open(op.join(ROOT, "work/tSYSSCR19_rowbase.out")):
    if line.startswith("r1") and "specs=" in line:
        name = line.split()[0]                      # e.g. r1ad-.../41.sav
        lin = name.split("/")[0]
        specs = eval(line.split("specs=")[1])
        rosters[lin] = specs

lineages = sorted(rosters)
print(f"lineages with rosters: {len(lineages)}")

# per-lineage: rng state at earliest readable save + ALL saves (I1 check)
rows = {}
multi = defaultdict(list)
for lin in lineages:
    d = op.join(ROOT, "work/r1", lin)
    if not op.isdir(d):
        print(f"  SKIP missing dir {lin}")
        continue
    saves = sorted(glob.glob(op.join(d, "*.sav")),
                   key=lambda p: int(op.basename(p).split(".")[0]))
    if not saves:
        saves = sorted(glob.glob(op.join(d, "save", "*.sav")),
                       key=lambda p: int(op.basename(p).split(".")[0]))
    states = []
    for sp in saves:
        try:
            mem = zipfile.ZipFile(sp).read("Memory")
            anch = S.anchors_cached(".", pay)
            B = S.base_of(mem, anch)
            if B is None:
                continue
            states.append((op.basename(sp), rng_state(mem, B), roster(mem, B)))
        except Exception as e:
            print(f"  SKIP {sp}: {e}")
    if not states:
        print(f"  SKIP {lin}: no decodable save")
        continue
    rows[lin] = states

# I1: low-16 congruence WITHIN each lineage across all its saves
i1_ok = i1_bad = 0
bad_examples = []
for lin, states in rows.items():
    lows = {s & 0xFFFF for _, s, _ in states}
    if len(lows) == 1:
        i1_ok += 1
    else:
        i1_bad += 1
        bad_examples.append((lin, sorted(lows)[:6], len(states)))
print(f"I1 within-lineage low16 invariant: OK {i1_ok}  VIOLATED {i1_bad}")
for e in bad_examples[:8]:
    print("   viol:", e)

# I2: cross-lineage congruence vs roster equality (earliest save state)
first = {lin: states[0] for lin, states in rows.items()}
lows = {lin: s & 0xFFFF for lin, (fn, s, r) in first.items()}
same_roster_pairs = diff_roster_pairs = 0
agree_same = agree_diff = 0
same_bad = []
cons = defaultdict(list)
for lin in sorted(lows):
    cons[lows[lin]].append(lin)
for lin in sorted(first):
    for lin2 in sorted(first):
        if lin >= lin2:
            continue
        r1, r2 = first[lin][2], first[lin2][2]
        c = lows[lin] == lows[lin2]
        if r1 == r2:
            same_roster_pairs += 1
            if c:
                agree_same += 1
            else:
                same_bad.append((lin, lin2, hex(lows[lin]), hex(lows[lin2])))
        else:
            diff_roster_pairs += 1
            if c:
                agree_diff += 1
print(f"I2 same-roster pairs: {agree_same}/{same_roster_pairs} congruent mod 2^16")
print(f"I2 diff-roster pairs congruent (should be ~0): {agree_diff}/{diff_roster_pairs}")
for e in same_bad[:10]:
    print("   same-roster NOT congruent:", e)

# also: full-state equality across the 5 same-map runs (would mean same seed
# AND same draw count -> identical state)
grp = defaultdict(list)
for lin in sorted(first):
    grp[tuple(first[lin][2])].append((lin, first[lin][1]))
print("\nroster groups (state hex, low16 hex):")
for r, lst in sorted(grp.items(), key=lambda kv: -len(kv[1])):
    print(f"  {list(r)}: " + "  ".join(f"{lin.split('-')[-1]}={s:08x}/{s&0xFFFF:04x}" for lin, s in lst))

print("\nverdict-hint: congruent-low16 groups:",
      {f"{k:04x}": v for k, v in cons.items() if len(v) > 1})
