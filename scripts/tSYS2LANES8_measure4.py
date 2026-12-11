#!/usr/bin/env python3
"""tSYS2LANES8_measure4.py — CORRECTED endpoint key law, full-bank census.

KEY LAW CORRECTION UNDER TEST: lane endpoint u32 values are guest-PHYSICAL
(POINTER-VALUE LAW t298, ships.md S26 c.1: target mem index = value + H).
Star record mem base = endpoint + H (NOT endpoint - 0x38 as tSYS2LANES6 used).
Independent static support: the save-restore loop 0x26176..0x26222 rebuilds
each lane's endpoint pointers as starbase + idx*0x60 with starbase =
game_base + 0xdb5, and lane slot arrays [star+0x2c] hold lane-record pointers.

Tests over every banked save:
  T1 count [rec+0x44] == endpoint degree (corrected key).
  T2 slot array [rec+0x2c + 4k] (+H) -> lane record incident to this star.
  T3 degree <= cap[type] (cap table image 0x88f76 == DS 0x63c6).
  T4 phantom count under the corrected key (tSYS2LANES6 G3c 'phantom slots
     -1/-2' prediction: should vanish).
"""
import os, sys, glob, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

ROOT = "work/r1"
banks = sorted(glob.glob(os.path.join(ROOT, "bank-*")) + [os.path.join(ROOT, "dbg-t338-20261107-224027")])
POOL, CNT = 0x16147, 0x177d3
STRIDE = 0x27
img = open('work/ascend_restored.bin', 'rb').read()
CAP = [struct.unpack_from('<H', img, 0x88f76 + 2*i)[0] for i in range(16)]

def bank_saves(run):
    if not os.path.isdir(os.path.join(run, "save")):
        tmp = os.path.join(run, "save")
        try:
            os.mkdir(tmp)
            for f in sorted(os.listdir(run)):
                if f.endswith(".sav"):
                    os.symlink(os.path.abspath(os.path.join(run, f)), os.path.join(tmp, f))
        except OSError:
            return run, []
        run = tmp
    try:
        return run, load_slots(run, idx=None)
    except Exception:
        return run, []

t1_bad = t2_bad = t3_bad = 0
phantom = 0; nstars = 0; nsaves = 0
per_type = collections.defaultdict(lambda: {'n':0,'maxdeg':0,'sat':0})
bad_ex = []
for run in banks:
    run, slots = bank_saves(run)
    for fname, mem, H in slots:
        DS = 0x242000 + H
        try:
            n = struct.unpack_from('<H', mem, CNT + DS)[0]
            if not (1 <= n <= 200):
                continue
            ram_cap = [struct.unpack_from('<H', mem, DS + 0x63c6 + 2*i)[0] for i in range(16)]
            if ram_cap != CAP:
                t3_bad += 1
                continue
            names = find_star_names(mem, H)
            if len(names) < 20:
                continue
            recs = {a + H - 0x1c for a, nm in names}
            pool = {}
            for i in range(n):
                b = POOL + DS + i * STRIDE
                pool[b] = struct.unpack_from('<II', mem, b)
            deg = collections.Counter()
            for b, (ea, eb) in pool.items():
                ra, rb = ea + H, eb + H
                ok = 0
                if ra in recs: deg[ra] += 1; ok |= 1
                if rb in recs: deg[rb] += 1; ok |= 2
                if ok != 3:
                    phantom += 1
                    if len(bad_ex) < 4: bad_ex.append((run, fname, hex(ea), hex(eb)))
            nsaves += 1
            for a, nm in names:
                rec = a + H - 0x1c
                typ = struct.unpack_from('<I', mem, rec)[0]
                cnt = struct.unpack_from('<H', mem, rec + 0x44)[0]
                d = deg.get(rec, 0)
                nstars += 1
                for k in range(min(cnt, 8)):
                    p = struct.unpack_from('<I', mem, rec + 0x2c + 4*k)[0]
                    q = p + H
                    if q in pool:
                        ea, eb = pool[q]
                        if not (ea + H == rec or eb + H == rec):
                            t2_bad += 1
                    else:
                        t2_bad += 1
                if cnt != d:
                    t1_bad += 1
                    if len(bad_ex) < 8: bad_ex.append(('CNT', run, fname, nm, typ, cnt, d))
                cap = CAP[typ] if typ < 16 else None
                if cap is None or d > cap:
                    t3_bad += 1
                    if len(bad_ex) < 12: bad_ex.append(('CAP', run, fname, nm, typ, d, cap))
                else:
                    t = per_type[typ]; t['n'] += 1; t['maxdeg'] = max(t['maxdeg'], d)
                    if d == cap: t['sat'] += 1
        except Exception:
            continue

print(f"saves={nsaves} stars={nstars}")
print("T1 count != degree:", t1_bad)
print("T2 bad slot-array entries:", t2_bad)
print("T3 table-mismatch or degree>cap:", t3_bad)
print("T4 unresolved endpoints (phantoms):", phantom)
print("per-type n / maxdeg / cap / saturated:")
for t in sorted(per_type):
    v = per_type[t]
    print(f"  type {t:2d} n={v['n']:6d} maxdeg={v['maxdeg']} cap={CAP[t]} sat={v['sat']}")
print("examples:", bad_ex[:8])
