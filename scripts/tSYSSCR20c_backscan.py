#!/usr/bin/env python3
"""tSYSSCR-20c — BACKWARD LCG SIGNATURE TEST: does the measured roster match
the disassembled roster law (0x22f6c: owner0 = player spec NO DRAW; owners
r>=1: bl = rng()%21, REDRAW while bl collides with rows 0..r-1) with the
vendor LCG (0x7824f: s' = s*0x41c64e6d + 0x3039, out = (s>>16)&0x7fff)?

METHOD (no seed needed — the LCG is invertible, A odd):
  s_prev = (s - C) * Ainv mod 2^32.  Take the rng state word saved at a run's
  EARLIEST save (ds:0x9730, pointer-law read), walk BACKWARD through the draw
  history, and look for the roster's reverse-acceptance signature:
     values read backward from the capture: skip post-roster draws until a
     value == R[N-1] (last owner's accepted spec); then rejections must lie in
     {R[0..N-2]} (the collision set at that owner); the next non-set value must
     be R[N-2]; ... until R[1]. Owner 0 consumes NO draw (0x22f86) and R[0] is
     in every rejection set. A value outside {R[0..j]} ABORTS that start depth.
  Signature strength: (N-1) specific values in order => ~21^-(N-1) per start
  depth (21^-4 = 5.1e-6 for 5-owner runs, 21^-6 = 7.6e-9 for 7-owner).
  Report per run: matched start-depth(s) and the RECOVERED roster-start state
  (the state just BEFORE the first roster draw) = advance_back(depth_final).

ALSO: verifies the state word identity first (T1 in tSYSSCR20b: 24/28
lineages LCG-advance-consistent across saves — that established ds:0x9730 IS
the rng state and the LCG law is right).

RC=0 always.
"""
import os, os.path as op, struct, sys, glob, zipfile
from collections import defaultdict

ROOT = op.dirname(op.dirname(op.abspath(__file__)))
sys.path.insert(0, op.join(ROOT, "scripts"))
import r1_slot as S

A, C, M32 = 0x41c64e6d, 0x3039, 0xffffffff
AINV = pow(A, -1, 1 << 32)
OFF = 0x82bb0
DS_RNG = 0x9730
MAXBACK = 300000

pay = open(op.join(ROOT, "work/ascend_payload.bin"), "rb").read()
anch = S.anchors_cached(".", pay)

def back(s, k=1):
    for _ in range(k):
        s = ((s - C) * AINV) & M32
    return s

def out(s):
    return (s >> 16) & 0x7FFF

rosters = {}
turns = {}
for line in open(op.join(ROOT, "work/tSYSSCR19_rowbase.out")):
    if line.startswith("r1") and "specs=" in line:
        lin = line.split()[0].split("/")[0]
        rosters[lin] = eval(line.split("specs=")[1])
        turns[lin] = int(line.split("t=")[1].split()[0])

def saves_of(lin):
    for pat in (op.join(ROOT, "work/r1", lin, "*.sav"),
                op.join(ROOT, "work/r1", lin, "save", "*.sav")):
        s = sorted(glob.glob(pat), key=lambda p: int(op.basename(p).split(".")[0]))
        if s:
            return s
    return []

def scan(s_cap, R):
    """Return list of (start_depth, state_before_first_roster_draw, n_draws)."""
    N = len(R)
    if N < 2:
        return []
    accepted_set_prefix = [set(R[:j]) for j in range(N)]  # collision set at owner j
    hits = []
    # walk backward once, keeping a set of "machines" in flight keyed by start depth
    machines = []          # each: (start_depth, j_remaining, draws_seen)
    s = s_cap
    for d in range(MAXBACK):
        v = out(s) % 21
        # start a new machine at this depth expecting R[N-1]
        machines.append((d, N - 1, 0))
        nxt = []
        for (d0, j, k) in machines:
            if v == R[j]:
                k += 1
                j -= 1
                if j == 0:
                    hits.append((d0, back(s, k), k))
                    continue
            elif v in accepted_set_prefix[j]:
                pass          # rejection, stay at owner j
            else:
                continue      # abort this machine
            nxt.append((d0, j, k))
        machines = nxt
        s = back(s)
        if d > 64 and not machines:
            break
    return hits

def state_of_first_save(lin):
    for sp in saves_of(lin):
        try:
            mem = zipfile.ZipFile(sp).read("Memory")
            B = S.base_of(mem, anch)
            if B is None:
                continue
            return struct.unpack_from("<I", mem, B + OFF + DS_RNG)[0], op.basename(sp)
        except Exception:
            pass
    return None, None

results = {}
for lin in sorted(rosters):
    st, name = state_of_first_save(lin)
    if st is None:
        print(f"  SKIP {lin}")
        continue
    R = rosters[lin]
    hits = scan(st, R)
    results[lin] = (st, name, R, hits)
    tag = "MATCH" if hits else "no-match"
    hs = ", ".join(f"d0={d0} draws={k} s_roster={s:08x}" for d0, s, k in hits[:3])
    print(f"{lin:28s} t={turns[lin]:4d} save={name:8s} s_cap={st:08x} R={R} {tag} {hs}")

n_match = sum(1 for v in results.values() if v[3])
print(f"\nlineages matched: {n_match}/{len(results)}")
# same-roster group: do recovered roster-start states agree?
grp = defaultdict(list)
for lin, (st, name, R, hits) in results.items():
    if hits:
        grp[tuple(R)].append((lin, hits[0][1], hits[0][2]))
print("\nrecovered roster-start states per roster group:")
for R, lst in sorted(grp.items(), key=lambda kv: -len(kv[1])):
    print(f"  {list(R)}")
    for lin, s0, k in lst:
        print(f"      {lin}  s_roster={s0:08x} draws={k} low16={s0 & 0xFFFF:04x} hi15={(s0 >> 16) & 0x7fff:04x}")
    if len(lst) > 1:
        s0s = [s for _, s, _ in lst]
        print(f"      identical states: {len(set(s0s)) == 1}   congruent mod 2^16: {len({s & 0xFFFF for s in s0s}) == 1}")
