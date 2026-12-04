#!/usr/bin/env python3
"""tSYSSCR-20d — DEEP BACKWARD SIGNATURE SCAN (fixes tSYSSCR20c's early-abort
bug: machines die quickly so the old loop stopped at depth ~64, while the
roster draws sit THOUSANDS of draws behind the first autosave — mapgen
consumes the stream after the roster).

LAW UNDER TEST (disasm 0x22f6c, docs/re/_wip_tSYSSCR20.md F2a):
  owner 0 = player spec, NO DRAW; owners r=1..N-1: v = rng()%21, accept iff v
  not in rows[0..r-1] else REDRAW (each rejection consumes a draw).
  rng (0x7824f): s = s*0x41c64e6d + 0x3039 mod 2^32; out = (s>>16)&0x7fff.

METHOD: build the backward value stream vals[i] = out(back(s_cap, i+1)) % 21
for i < DEPTH, then for every start depth d run the acceptance automaton
BACKWARD (i = d, d-1, ...): v==R[j] -> j-=1 (accept); v in set(R[:j]) ->
rejection, continue; else ABORT this start depth. A completed automaton at
j==0 is a signature hit: the roster's draw sequence ends exactly DEPTH-d
draws before the capture state. False-positive rate per start depth =
1/PROD(21-j) = 1/(20*19*18*17) = 8.6e-6 (N=5) / 1/(20..15)=2.3e-9 (N=7).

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
DEPTH = int(sys.argv[1]) if len(sys.argv) > 1 else 400000

pay = open(op.join(ROOT, "work/ascend_payload.bin"), "rb").read()
anch = S.anchors_cached(".", pay)

rosters, turns = {}, {}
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

def cap_state(lin):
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

def backward_vals(s_cap, depth):
    """vals[i] = (out of the state i steps BEFORE s_cap) % 21, i>=1."""
    vals = [0] * (depth + 1)
    s = s_cap
    for i in range(1, depth + 1):
        s = ((s - C) * AINV) & M32
        vals[i] = ((s >> 16) & 0x7FFF) % 21
    return vals

def scan(s_cap, R, depth):
    N = len(R)
    if N < 2:
        return []
    vals = backward_vals(s_cap, depth)
    hits = []
    for d in range(1, depth + 1):
        j = N - 1
        i = d
        while i >= 1:
            v = vals[i]
            if v == R[j]:
                j -= 1
                if j == 0:
                    hits.append((d, d - i + 1))
                    break
            elif v not in R[:j]:
                pass
            else:
                break
            i -= 1
        # NOTE loop above: continue scanning from the same d downward
    return hits

def scan2(s_cap, R, depth):
    """Cleaner: for each start depth d, walk backward consuming."""
    N = len(R)
    vals = backward_vals(s_cap, depth)
    hits = []
    for d in range(1, depth + 1):
        j = N - 1
        consumed = 0
        i = d
        ok = False
        while i >= 1 and j >= 1:
            v = vals[i]
            consumed += 1
            if v == R[j]:
                j -= 1
            elif v not in R[:j]:
                break
            i -= 1
        if j == 0:
            ok = True
        if ok:
            hits.append((d, consumed))
    return hits

results = {}
for lin in sorted(rosters):
    st, name = cap_state(lin)
    if st is None:
        print(f"  SKIP {lin}")
        continue
    R = rosters[lin]
    hits = scan2(st, R, DEPTH)
    results[lin] = (st, name, R, hits)
    tag = f"MATCH x{len(hits)}" if hits else "no-match"
    hs = ", ".join(f"depth={d} draws={k} s_roster={(((((st-C)*AINV)&M32) if False else 0)):08x}" for d, k in hits[:2])
    print(f"{lin:28s} t={turns[lin]:4d} s_cap={st:08x} R={R} {tag}")
    if hits:
        d0, k = hits[0]
        s = st
        for _ in range(d0):
            s = ((s - C) * AINV) & M32
        print(f"      FIRST hit: roster-start state s={s:08x} ({d0} draws back, {k} consumed), low16={s & 0xFFFF:04x}")
        print(f"      all hits (depth,draws): {hits[:8]}")

n_match = sum(1 for v in results.values() if v[3])
print(f"\nDEPTH={DEPTH}  lineages matched: {n_match}/{len(results)}")
grp = defaultdict(list)
for lin, (st, name, R, hits) in results.items():
    if hits:
        d0, k = hits[0]
        s = st
        for _ in range(d0):
            s = ((s - C) * AINV) & M32
        grp[tuple(R)].append((lin, s, k))
print("roster groups with hits:")
for R, lst in sorted(grp.items(), key=lambda kv: -len(kv[1])):
    print(f"  {list(R)}: " + "  ".join(f"{l.split('-')[-1]}:{s:08x}/{s & 0xFFFF:04x}" for l, s, _ in lst))
    if len(lst) > 1:
        ss = [s for _, s, _ in lst]
        print(f"      identical: {len(set(ss)) == 1}  low16-equal: {len({s & 0xFFFF for s in ss}) == 1}")
