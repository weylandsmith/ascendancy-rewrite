#!/usr/bin/env python3
"""tADJ-AI-CORPUS: corpus census validating the ported AI orbital-arms law
(fn 0x3f758 arms A/B, docs/re/_wip_tADJAI.md W0/W2) against banked vendor
saves. ZERO CAPTURE.

Laws under test (all cited, work/r331_disasm.txt 0x3fa2b..0x3fc40):
  ARM A fires iff q_A = (IND+RES)/max(1,BYTE[rb+0x59]) > 18 - adj  (0x3fa66
        jle->armB), kept list {26,27} cap 2 filtered by research OWNED bit
        BYTE[0x7478b + req*0x4b]>>24 bit (1<<race), req from BYTE[0x73e45+
        item*0x28] (26->0, 27->43).
  ARM B fires iff q_B = (IND+RES)/max(1,BYTE[rb+0x58]) > 22 - adj, kept
        {28,29,30} cap 3, reqs 9/37/61.
  PRE-GATE: WORD[rb+0x1e] empty ring slots >= 2 (0x3f9b3 jl).
  adj = v<3 ? 2*(3-v) : 0, v = BYTE[0x45beb + 100*star + home(race)] (BFS
        hops; tADJAI_lanetable C2 5000/5000).
  Selector runs only when the planet queue is EMPTY (0x3ead6 caller law,
        income-law.md: queue word rb+0x54, 0xffff = idle).
TESTS (per AI-owned planet-snapshot, owner != 0):
  T1 research-filter necessity: item 27 present => owned(43); 29 => owned(37);
     30 => owned(61). Violation count must be 0.
  T2 arm-A presence-rate split: planets with owned(0) [always true] bucketed
     q_A > 18-adj vs <=; presence of {26,27} (built or queued). Expect strong
     monotone separation (arms fire every idle-turn above threshold).
  T3 arm-B presence-rate split with divisor +0x58, threshold 22-adj, items
     {28,29,30}, conditioned on owned(req) of at least one of 9/37/61.
  T4 divisor-zero census (0x3f758 clamps 0->1 at 0x3fa36/0x3fb3e).
  T5 ADJ necessity: among q-only-fires-because-of-adj planets (18-adj < q <=
     18), presence rate must exceed the below-threshold baseline (the adj
     law's observable signature; port pin test 2's corpus twin).
Dedup by content hash, CAP_PER_DIR=40 (r3f758_globals_census law).
Exit: 0 ran with findings; 1 negative; 2 harness error.
"""
import os, struct, sys, zipfile, collections
from collections import deque
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_sav_scan import build_anchors, find_base
import r1_income_law as IL

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAY = os.path.join(ROOT, "work", "ascend_payload.bin")
D = 0x82BB0
DS_PLANITEM, DS_RESEARCH = 0x73E45, 0x7478B
DS_ROWBASE, ROWSTRIDE = 0x12E16, 0x1EE
DS_STARTAB, STRIDE = 0x13BC5, 96
DS_NCIV, DS_NLANES, DS_MATRIX = 0x16145, 0x177D3, 0x45BEB
DS_TURN = 0x12E10
REQS = {26: 0, 27: 43, 28: 9, 29: 37, 30: 61}
ARM_A, ARM_B = (26, 27), (28, 29, 30)
CAP_PER_DIR = 40


def candidates():
    dirs = []
    r1 = os.path.join(ROOT, "work", "r1")
    for name in sorted(os.listdir(r1)):
        d = os.path.join(r1, name, "save")
        if os.path.isdir(d):
            dirs.append((os.path.join(r1, name), d))
    pc = os.path.join(r1, "playcap")
    if os.path.isdir(pc):
        for name in sorted(os.listdir(pc)):
            d = os.path.join(pc, name, "save")
            if os.path.isdir(d):
                dirs.append((os.path.join(pc, name), d))
    return dirs


def owned_mask(mem, base, req):
    return struct.unpack_from("<I", mem, base + DS_RESEARCH + req * 0x4B)[0] >> 24


def bfs_adj(mem, base, n):
    nl = struct.unpack_from("<H", mem, base + DS_NLANES)[0]
    star_ptr0 = base + DS_STARTAB - 0x88
    adj = [set() for _ in range(n)]
    for k in range(min(nl, 148)):
        rec = base + DS_POOL_OFF + 0x27 * k
        pa = struct.unpack_from("<I", mem, rec)[0]
        pb = struct.unpack_from("<I", mem, rec + 4)[0]
        ia, ib = pa - star_ptr0, pb - star_ptr0
        if ia % STRIDE or ib % STRIDE:
            continue
        ia, ib = ia // STRIDE, ib // STRIDE
        if 0 <= ia < n and 0 <= ib < n:
            adj[ia].add(ib)
            adj[ib].add(ia)
    return adj


DS_POOL_OFF = 0x16147


def hops(adj, s):
    dist = [-1] * len(adj)
    dist[s] = 0
    q = deque([s])
    while q:
        u = q.popleft()
        for v in adj[u]:
            if dist[v] < 0:
                dist[v] = dist[u] + 1
                q.append(v)
    return dist


def main():
    import time
    budget = float(os.environ.get("CENSUS_BUDGET_S", "1500"))
    t0 = time.time()
    pay = open(PAY, "rb").read()
    anch = build_anchors(pay)
    seen = set()
    nsaves = 0
    # counters
    t1_viol = collections.Counter()      # (item, owner) presence w/o research
    t2 = {"hi": [0, 0], "lo": [0, 0]}    # [with_item, total] arm A idle
    t2b = {"hi": [0, 0], "lo": [0, 0]}   # arm B idle, research-conditioned
    t5 = [0, 0]                          # adj-only band: [with, total]
    t4_zero59 = collections.Counter()    # divisor-zero census
    ring_lt2 = 0
    n_ai = 0
    item_hist = collections.Counter()    # (owner_class, item) -> planet-saves
    per_save_lineage = collections.Counter()

    for run, savedir in candidates():
        if time.time() - t0 > budget:
            print("BUDGET-STOP (partial corpus)", file=sys.stderr)
            break
        run_base = None
        n_in_dir = 0
        for sp in sorted(glob_files(savedir)):
            if n_in_dir >= CAP_PER_DIR:
                break
            try:
                mem = zipfile.ZipFile(sp).read("Memory")
            except Exception:
                continue
            h = hash(mem)
            if h in seen:
                continue
            seen.add(h)
            if run_base is None:
                v, _ = find_base(mem, anch)
                if not v or v.most_common(1)[0][1] < 5:
                    continue
                run_base = v.most_common(1)[0][0]
            base = run_base + D
            turn = struct.unpack_from("<I", mem, base + DS_TURN)[0]
            if turn > 20000 or not (turn > 0):
                v, _ = find_base(mem, anch)
                if not v or v.most_common(1)[0][1] < 5:
                    continue
                run_base = v.most_common(1)[0][0]
                base = run_base + D
                turn = struct.unpack_from("<I", mem, base + DS_TURN)[0]
                if not (turn > 0):
                    continue
            nstar = struct.unpack_from("<H", mem, base + DS_NCIV)[0]
            if not (0 < nstar <= 100):
                continue
            n_in_dir += 1
            nsaves += 1
            if nsaves % 50 == 0:
                print(f"progress: saves={nsaves} ai={n_ai} "
                      f"elapsed={time.time()-t0:.0f}s", file=sys.stderr)
            per_save_lineage[os.path.basename(run)] += 1
            # race -> home star
            nrow = min(struct.unpack_from("<H", mem, base + DS_TURN + 0xD88)[0], 20)
            star_ptr0 = base + DS_STARTAB - 0x88
            homes = {}
            for r in range(nrow):
                p = struct.unpack_from("<I", mem, base + DS_ROWBASE + ROWSTRIDE * r + 7)[0]
                off = p - star_ptr0
                if off >= 0 and off % STRIDE == 0 and off // STRIDE < nstar:
                    homes[r] = off // STRIDE
            adj = bfs_adj(mem, base, nstar)
            hopcache = {s: hops(adj, s) for s in homes.values()}
            mat = mem[base + DS_MATRIX: base + DS_MATRIX + 100 * 100]
            # req owned masks
            own = {it: owned_mask(mem, base, REQS[it]) for it in REQS}
            # req-byte sanity (P1 law)
            for it, rq in REQS.items():
                if mem[base + DS_PLANITEM + it * 0x28] != rq:
                    print(f"REQ-BYTE MISMATCH {sp} item {it}", file=sys.stderr)
                    return 2
            for rec in IL.find_records(mem):
                rb = rec if isinstance(rec, int) else rec[0]
                owner = mem[rb + 0x57]
                if owner == 0xFF:
                    continue
                cnt = struct.unpack_from("<H", mem, rb + 0x1a)[0]
                arrp = struct.unpack_from("<I", mem, rb + 0x10)[0] + 0x88
                if not (0 < cnt <= 200 and 0 < arrp < len(mem) - cnt * 4):
                    continue
                items = [mem[arrp + i * 4 + 1] for i in range(cnt)]
                cells = [struct.unpack_from("<I", mem, arrp + i * 4)[0] >> 16
                         for i in range(cnt)]
                surf = struct.unpack_from("<H", mem, rb + 0x18)[0]
                for it in items:
                    if it in REQS:
                        item_hist[(0 if owner == 0 else 1, it)] += 1
                        # T1 research necessity (AI only — vendor arms fn)
                        if owner != 0:
                            if not (own[it] >> owner) & 1:
                                t1_viol[(it, owner)] += 1
                if owner == 0:
                    continue
                n_ai += 1
                ind = struct.unpack_from("<H", mem, rb + 0x44)[0]
                res = struct.unpack_from("<H", mem, rb + 0x46)[0]
                d59 = mem[rb + 0x59]
                d58 = mem[rb + 0x58]
                t4_zero59["d59_zero" if d59 == 0 else "d59_pos"] += 1
                t4_zero59["d58_zero" if d58 == 0 else "d58_pos"] += 1
                ring_empty = 10 - sum(1 for c in cells if c >= surf)
                if ring_empty < 2:
                    ring_lt2 += 1
                star = struct.unpack_from("<I", mem, rb + 0xa)[0] >> 16
                home = homes.get(owner, -1)
                if star >= nstar or home < 0:
                    continue
                v = mat[home * 100 + star]
                adjv = 2 * (3 - v) if v < 3 else 0
                qA = (ind + res) // max(1, d59)
                qB = (ind + res) // max(1, d58)
                qbyte = mem[rb + 0x54]
                idle = qbyte == 0xFF  # income-law: +0x54 selected-item byte, 0xFF = no queue
                hasA = any(i in ARM_A for i in items)
                hasB = any(i in ARM_B for i in items)
                if idle and ring_empty >= 2:
                    # arm A (req 0 owned by all — verified P2 0x0f)
                    bucket = "hi" if qA > 18 - adjv else "lo"
                    t2[bucket][1] += 1
                    t2[bucket][0] += 1 if hasA else 0
                    # adj-only band
                    if qA > 18 - adjv and qA <= 18 and adjv > 0:
                        t5[1] += 1
                        t5[0] += 1 if hasA else 0
                    # arm B conditioned on owning >=1 arm-B research
                    if any((own[it] >> owner) & 1 for it in ARM_B):
                        bucket = "hi" if qB > 22 - adjv else "lo"
                        t2b[bucket][1] += 1
                        t2b[bucket][0] += 1 if hasB else 0
    print(f"saves={nsaves} lineages={len(per_save_lineage)} ai_planet_snapshots={n_ai}")
    print("item_hist (owner_cls,item)->planet-saves:",
          {f"{k[0]}:{k[1]}": v for k, v in sorted(item_hist.items()) if isinstance(k, tuple)})
    print("T1 research-necessity violations:", dict(t1_viol) or "NONE")
    print(f"T2 armA idle+ring>=2: q>18-adj {t2['hi'][0]}/{t2['hi'][1]}  "
          f"q<=18-adj {t2['lo'][0]}/{t2['lo'][1]}")
    print(f"T3 armB idle+ring>=2 (research-conditioned): q>22-adj {t2b['hi'][0]}/{t2b['hi'][1]}  "
          f"q<=22-adj {t2b['lo'][0]}/{t2b['lo'][1]}")
    print(f"T5 adj-only band (18-adj<q<=18, adj>0): {t5[0]}/{t5[1]}")
    print("T4 divisor census:", dict(t4_zero59), "ring<2 snapshots:", ring_lt2)
    return 0


def glob_files(d):
    import glob as g
    return sorted(g.glob(os.path.join(d, "*.sav")), key=os.path.getmtime)


if __name__ == "__main__":
    sys.exit(main())
