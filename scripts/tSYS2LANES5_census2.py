#!/usr/bin/env python3
"""tSYS2LANES5 census v2: lane+0x23 bit0 ACROSS TURN BOUNDARIES.

v1 finding: the t338 bank (saves 41..60) is ONE game state (no turn advance),
so it shows zero transitions — useless for G3. This walks every bank dir with
per-save turn identity, so we can compare lane flag state turn-over-turn.

Laws used (all banked):
  pointer law: guest linear = DS + image offset, DS = 0x242000 + H (per save).
  campaign/game struct base = DS + 0x12e10 (arithmetic proof: the turn fn at
  0x25056 uses [ebp+0xd86] where ds:0x13b96/0x13b98 is read absolutely
  elsewhere in the same fn; ebp + 0x3337 == DS + 0x16147 = the lane pool).
  turn counter = DWORD [ebp+0] = DS + 0x12e10 (0x252cd `inc [ebp+0]`).
  lane pool  = DS + 0x16147, count WORD DS+0x177d3, STRIDE 0x27 (the clear
  loop's own stride 0x2526c `add edx,0x27`).
  lane endpoints: lane+0 / lane+4 = star-record pointers (tSYS2-SUN law).
"""
import os, sys, glob, struct, zipfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

ROOT = "work/r1"
banks = sorted(glob.glob(os.path.join(ROOT, "bank-*")) + [os.path.join(ROOT, "dbg-t338-20261107-224027")])
POOL, CNT, GAME = 0x16147, 0x177d3, 0x12e10
STRIDE = 0x27

def census_run(run):
    out = []
    if not os.path.isdir(os.path.join(run, "save")):
        # bank dirs keep .sav files at top level; load_slots wants a save/ subdir
        tmp = os.path.join(run, "save")
        try:
            os.mkdir(tmp)
            for f in sorted(os.listdir(run)):
                if f.endswith(".sav"):
                    os.symlink(os.path.abspath(os.path.join(run, f)), os.path.join(tmp, f))
        except OSError:
            return out
        run = tmp
    try:
        slots = load_slots(run, idx=None)
    except Exception as e:
        return out
    for fname, mem, H in slots:
        DS = 0x242000 + H
        try:
            turn = struct.unpack_from("<I", mem, GAME + DS)[0]
            n = struct.unpack_from("<H", mem, CNT + DS)[0]
        except Exception:
            continue
        if not (1 <= n <= 200):
            continue
        b23 = [mem[POOL + DS + i * STRIDE + 0x23] for i in range(n)]
        b21 = [mem[POOL + DS + i * STRIDE + 0x21] for i in range(n)]
        b22 = [mem[POOL + DS + i * STRIDE + 0x22] for i in range(n)]
        out.append((os.path.basename(run) + "/" + fname, turn, n,
                    frozenset(i for i in range(n) if b23[i] & 1),
                    tuple(b21), tuple(b22)))
    return out

all_rows = []
for b in banks:
    rows = census_run(b)
    if rows:
        all_rows.append((b, rows))

for b, rows in all_rows:
    turns = sorted({r[1] for r in rows})
    print(f"{b}: {len(rows)} saves turns={turns[:6]}{'...' if len(turns)>6 else ''}")
    # transitions within bank where turn changes OR save order changes
    for k in range(1, len(rows)):
        f0, t0, n0, s0, b21_0, b22_0 = rows[k-1]
        f1, t1, n1, s1, b21_1, b22_1 = rows[k]
        if n0 != n1:
            print(f"  {f0} -> {f1}: lane count {n0}->{n1} SKIP")
            continue
        cleared = sorted(s0 - s1); setn = sorted(s1 - s0)
        chg21 = [i for i in range(n0) if b21_0[i] != b21_1[i]]
        chg22 = [i for i in range(n0) if b22_0[i] != b22_1[i]]
        if cleared or setn or chg21 or chg22:
            print(f"  {f0}(t{t0}) -> {f1}(t{t1}): +23 cleared {cleared} set {setn} | +21 chg {chg21[:10]} +22 chg {chg22[:10]}")

# one full per-lane dump from t338 56.sav for the shape of +0x21/22/23
print("\n--- per-lane dump 56.sav (t338) ---")
run = os.path.join(ROOT, "dbg-t338-20261107-224027")
slots = load_slots(run, idx=None)
fname, mem, H = [s for s in slots if s[0] == "56.sav"][0]
DS = 0x242000 + H
names = find_star_names(mem, H)
byaddr = {p + H - 0x1c: nm for p, nm in names}
n = struct.unpack_from("<H", mem, CNT + DS)[0]
for i in range(n):
    base = POOL + DS + i * STRIDE
    a = struct.unpack_from("<I", mem, base)[0]
    b_ = struct.unpack_from("<I", mem, base + 4)[0]
    print(f"lane{i:2d} +0x21={mem[base+0x21]:3d} +0x22={mem[base+0x22]:3d} +0x23={mem[base+0x23]} "
          f"endpoints {byaddr.get(a - H, hex(a))} <-> {byaddr.get(b_ - H, hex(b_))}")
