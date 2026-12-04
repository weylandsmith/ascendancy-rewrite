#!/usr/bin/env python3
"""tSYSSCR-20b — rng-state trajectory diagnosis (ds:0x9730 state word).

State law (disasm 0x78249/0x7824f/0x78273): state is the DWORD AT ds:0x9730
(getter returns the ADDRESS 0x9730; sole reference in the code segment; the
setter 0x78273 writes through the same getter => single state word).
LCG: s' = A*s + C mod 2^32, A=0x41c64e6d, C=0x3039; out = (s>>16)&0x7fff.

Tests:
 T1 within-lineage: is s_j an LCG-ADVANCE of s_i for every later save j?
    (k = 0,1,2,... up to 40 draws -> catches "quiet game, few draws")
 T2 cross-lineage same-roster: does s_a advance to s_b in <= 4000 steps?
 T3 low-16 congruence (the P1 clock hypothesis) with the trajectory counted.
Prints per-lineage first/last states + advance facts. RC=0 always.
"""
import os, os.path as op, struct, sys, glob, zipfile
from collections import defaultdict

ROOT = op.dirname(op.dirname(op.abspath(__file__)))
sys.path.insert(0, op.join(ROOT, "scripts"))
import r1_slot as S

A, C, M32 = 0x41c64e6d, 0x3039, 0xffffffff
OFF = 0x82bb0
DS_RNG = 0x9730
pay = open(op.join(ROOT, "work/ascend_payload.bin"), "rb").read()
anch = S.anchors_cached(".", pay)

def state_of(mem):
    B = S.base_of(mem, anch)
    if B is None:
        return None
    return struct.unpack_from("<I", mem, B + OFF + DS_RNG)[0]

def advance(s, k):
    for _ in range(k):
        s = (A * s + C) & M32
    return s

rosters = {}
for line in open(op.join(ROOT, "work/tSYSSCR19_rowbase.out")):
    if line.startswith("r1") and "specs=" in line:
        lin = line.split()[0].split("/")[0]
        rosters[lin] = eval(line.split("specs=")[1])

def saves_of(lin):
    for pat in (op.join(ROOT, "work/r1", lin, "*.sav"),
                op.join(ROOT, "work/r1", lin, "save", "*.sav")):
        s = sorted(glob.glob(pat), key=lambda p: int(op.basename(p).split(".")[0]))
        if s:
            return s
    return []

data = {}   # lin -> list of (savename, state, roster)
for lin in sorted(rosters):
    ss = []
    for sp in saves_of(lin):
        try:
            mem = zipfile.ZipFile(sp).read("Memory")
            st = state_of(mem)
            if st is None:
                continue
            M = S.base_of(mem, anch) + OFF
            n = struct.unpack_from("<H", mem, M + 0x12e10 + 0xd88)[0]
            ros = tuple(mem[M + 0x12e16 + 0x1ee * r + 1] for r in range(min(n, 8)))
            ss.append((op.basename(sp), st, ros))
        except Exception:
            pass
    if ss:
        data[lin] = ss

# T1 within-lineage advance
print("== T1 within-lineage: later state == advance(earlier, k<=40)? ==")
ok = fail = 0
for lin, ss in data.items():
    s0 = ss[0][1]
    bad = []
    for name, s, _ in ss[1:6]:
        k = next((k for k in range(41) if advance(s0, k) == s), None)
        if k is None:
            bad.append((name, f"{s:08x}"))
    if bad:
        fail += 1
        print(f"  {lin}: s0={s0:08x} first-mismatch {bad[0]}  (n={len(ss)})")
    else:
        ok += 1
print(f"  advance-consistent lineages (first 5 saves): {ok}  inconsistent {fail}")

# T2 same-roster cross-lineage: bounded forward advance from earlier state
print("== T2 same-roster cross-lineage advance (<= 200000 steps) ==")
grouped = defaultdict(list)
for lin, ss in data.items():
    grouped[ss[0][2]].append((lin, ss[0][1]))
for ros, members in grouped.items():
    if len(members) < 2:
        continue
    print(f"  roster {list(ros)}: " + ", ".join(f"{l.split('-')[-1]}={s:08x}" for l, s in members))
    for i in range(len(members)):
        for j in range(len(members)):
            if i == j:
                continue
            la, sa = members[i]
            lb, sb = members[j]
            s = sa
            hit = None
            for k in range(200001):
                if s == sb:
                    hit = k
                    break
                s = (A * s + C) & M32
            if hit is not None:
                print(f"    {la} -> {lb}: advance {hit} steps")

# T3: is the state EVER an advance of another run's state mod 2^16? print low16
print("== T3 low16 sets per lineage (first save) ==")
lows = defaultdict(list)
for lin, ss in data.items():
    lows[ss[0][2]].append((lin.split("-")[-1], ss[0][1] & 0xFFFF))
for ros, lst in sorted(grouped.items(), key=lambda kv: -len(kv[1])):
    if len(lst) >= 2:
        print(f"  {list(ros)} low16 {['%04x' % v for _, v in lows[ros]]}")
