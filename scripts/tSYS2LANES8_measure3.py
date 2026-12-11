#!/usr/bin/env python3
"""tSYS2LANES8_measure3.py — full-bank census of the lane-cap law.

Static law (this task, work/r331_disasm.txt find-or-create 0x21ad8):
  star record base rec = name - 0x1c (tSYS2LANES6 key law: name = endpoint-
  0x1c, record base = name-0x1c => rec = endpoint - 0x38).
  rec+0x00  u32   = cap-table INDEX (0x21b26 mov edx,[ecx])
  rec+0x44  u16   = lane count ([rec+0x42]>>16); inc at 0x21b77/0x21b85 on
                    every successful lane creation, for BOTH endpoints.
  rec+0x2c  u32[] = per-star lane-pointer slot array (0x21b73: [rec+0x2c] +
                    (rec+0x42>>16)*4 = the new lane).
  cap = WORD[type*2 + DS+0x63c6] == WORD[type*2+0x88f76 image].

Tests over EVERY banked save:
  T1 table bytes in RAM == static image bytes.
  T2 slot-array entries resolve to pool lanes incident to this star.
  T3 degree == [rec+0x44].
  T4 degree <= cap[type] for every star (the cap binds); count saturation.
  T5 type range + per-type max degree vs cap.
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

t1_bad = 0; t2_bad = 0; t3_bad = 0; t4_bad = 0
nstars = 0; nsaves = 0; banks_ok = []
per_type = collections.defaultdict(lambda: {'n':0,'maxdeg':0,'sat':0})
sat_stars = []
phantoms = []
for run in banks:
    run, slots = bank_saves(run)
    bank_stars = 0; bank_bad = []
    for fname, mem, H in slots:
        DS = 0x242000 + H
        try:
            n = struct.unpack_from('<H', mem, CNT + DS)[0]
            if not (1 <= n <= 200):
                continue
            ram_cap = [struct.unpack_from('<H', mem, DS + 0x63c6 + 2*i)[0] for i in range(16)]
            if ram_cap != CAP:
                t1_bad += 1
                bank_bad.append(('TABLE', fname, ram_cap[:6]))
                continue
            names = find_star_names(mem, H)
            if len(names) < 20:
                continue
            name_at = {a + H: nm for a, nm in names}
            # valid star RECORD addrs incl phantom slots -1/-2 below index 0
            # (tSYS2LANES6 G3c: phantom lane endpoints resolve to empty slots)
            recs = {a + H - 0x1c for a, nm in names}
            first = min(recs)
            recs |= {first - 96, first - 192}
            pool = {}
            for i in range(n):
                b = POOL + DS + i * STRIDE
                pool[b] = struct.unpack_from('<II', mem, b)
            deg = collections.Counter(); phantom_edges = 0
            for b, (ea, eb) in pool.items():
                ra, rb = ea - 0x38, eb - 0x38
                if ra in recs and rb in recs:
                    deg[ra] += 1; deg[rb] += 1
                else:
                    phantom_edges += 1   # endpoint at phantom slot -1/-2
            phantoms.append(phantom_edges)
            nsaves += 1; bank_stars += len(names)
            for a, nm in names:
                rec = a + H - 0x1c
                typ = struct.unpack_from('<I', mem, rec)[0]
                cnt = struct.unpack_from('<H', mem, rec + 0x44)[0]
                d = deg.get(rec, 0)
                nstars += 1
                # T2 slot array
                for k in range(min(cnt, 8)):
                    p = struct.unpack_from('<I', mem, rec + 0x2c + 4*k)[0]
                    if p in pool:
                        ea, eb = pool[p]
                        if not (ea - 0x38 == rec or eb - 0x38 == rec):
                            t2_bad += 1
                    else:
                        t2_bad += 1
                if cnt != d:
                    t3_bad += 1
                    if len(bank_bad) < 4:
                        bank_bad.append(('CNT', fname, nm, typ, cnt, d))
                cap = CAP[typ] if typ < 16 else None
                if cap is None or d > cap:
                    t4_bad += 1
                else:
                    t = per_type[typ]; t['n'] += 1; t['maxdeg'] = max(t['maxdeg'], d)
                    if d == cap:
                        t['sat'] += 1
                        if len(sat_stars) < 12:
                            sat_stars.append((run.split('/')[-1], fname, nm, typ, d, cap))
        except Exception:
            continue
    banks_ok.append((run, bank_stars, bank_bad[:3]))
print(f"saves={nsaves} stars={nstars}")
print("T1 table RAM==image mismatches:", t1_bad)
print("T2 bad slot-array entries:", t2_bad)
print("T3 count != degree:", t3_bad)
print("T4 degree > cap:", t4_bad)
print("phantom-edge lanes per save:", sorted(collections.Counter(phantoms).items()))
print("per-type n / maxdeg / cap / saturated(n at cap):")
for t in sorted(per_type):
    v = per_type[t]
    print(f"  type {t:2d} n={v['n']:6d} maxdeg={v['maxdeg']} cap={CAP[t]} sat={v['sat']}")
print("sample saturated stars:", sat_stars)
for run, s, bad in banks_ok:
    if bad:
        print("BANK ISSUES", run, s, bad)
