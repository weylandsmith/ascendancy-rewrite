#!/usr/bin/env python3
"""tADJ-AI-ONSET: onset analysis for the arm-A threshold 18 (fn 0x3f758).

W4.1 showed the STEADY-STATE corpus cannot discriminate arm A (divisor
+0x59 self-limits q_A below the band; q>18-adj bucket EMPTY 0/0) while arm B
separates 100% vs 1.6%. The discriminating measurement is ONSET: within a
lineage (saves sorted by mtime), the FIRST save where item 26/27 (arm A) or
28/29/30 (arm B) appears on an AI planet while the planet already existed at
the previous save.

DECISION-STATE SEMANTICS (named assumption, tested via O3): the queue array
holds the item WHILE building (pending-entry semantics, income-law), so the
k-snapshot carries the decision-state divisor (+0x59 counts arm items and
increments at completion, not queue time). qbyte(+0x54) at onset separates
channels: 0xFF = selector ran on an idle planet (arm/scorer start), == some
other item id = build completed behind a queued queue.

Laws reused VERBATIM from tADJAI_corpus_census.py (cited there):
  q_A=(IND+RES)/max(1,BYTE[rb+0x59]) > 18-adj ; q_B=(IND+RES)/max(1,BYTE[rb
  +0x58]) > 22-adj ; adj = v<3 ? 2*(3-v) : 0, v = matrix[home*100+star]
  (ds:0x45beb == BFS hops, tADJAI_lanetable 5000/5000); ring-empty>=2
  pre-gate; research owned-bit filter.

OUTPUTS:
  O1 onset counts per item (clean = planet existed at k-1; new_planet).
  O2 ONSET RATE among ELIGIBLE snapshots (arm item ABSENT at that snapshot,
     ring>=2; arm B additionally research-conditioned), bucketed q > T-adj vs
     <=, for decision state k AND k-1. Arm B = control (steady state 60x).
  O3 qbyte(+0x54) histogram at onset snapshots (channel separation).
Exit 0 ran with findings, 1 negative, 2 harness error.
"""
import os, struct, sys, zipfile, time, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_sav_scan import build_anchors, find_base
import r1_income_law as IL
from tADJAI_corpus_census import (PAY, D, DS_ROWBASE, ROWSTRIDE, DS_STARTAB,
                                  STRIDE, DS_NCIV, DS_MATRIX, DS_TURN,
                                  REQS, ARM_A, ARM_B, CAP_PER_DIR,
                                  owned_mask, bfs_adj, hops, glob_files,
                                  candidates)

ARMS = {"A": dict(items=ARM_A, T=18, qkey="qA", cond=lambda f: True),
        "B": dict(items=ARM_B, T=22, qkey="qB", cond=lambda f: f["ownB"])}


def snapshot(mem, base):
    """Per-AI-planet snapshot dict keyed by planet record base, or None."""
    turn = struct.unpack_from("<I", mem, base + DS_TURN)[0]
    if not (0 < turn <= 20000):
        return None
    nstar = struct.unpack_from("<H", mem, base + DS_NCIV)[0]
    if not (0 < nstar <= 100):
        return None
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
    own = {it: owned_mask(mem, base, REQS[it]) for it in REQS}
    snap = {}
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
        if owner == 0:
            continue
        ind = struct.unpack_from("<H", mem, rb + 0x44)[0]
        res = struct.unpack_from("<H", mem, rb + 0x46)[0]
        d59 = mem[rb + 0x59]
        d58 = mem[rb + 0x58]
        ring_empty = 10 - sum(1 for c in cells if c >= surf)
        star = struct.unpack_from("<I", mem, rb + 0xa)[0] >> 16
        home = homes.get(owner, -1)
        v = mat[home * 100 + star] if (star < nstar and home >= 0) else 9
        snap[rb] = dict(
            owner=owner, star=star, turn=turn,
            adjv=2 * (3 - v) if v < 3 else 0,
            qA=(ind + res) // max(1, d59),
            qB=(ind + res) // max(1, d58),
            qbyte=mem[rb + 0x54], ring=ring_empty,
            ownB=any((own[it] >> owner) & 1 for it in ARM_B),
            items=frozenset(i for i in items if i in REQS),
            allitems=frozenset(i for i in items if i != 0xFF),
        )
    return snap


def main():
    budget = float(os.environ.get("CENSUS_BUDGET_S", "1400"))
    t0 = time.time()
    pay = open(PAY, "rb").read()
    anch = build_anchors(pay)

    onset = collections.Counter()          # item -> clean onsets
    onset_new = collections.Counter()      # item -> onsets on new planets
    # rate[arm][state][bucket] = [onsets, eligible_snapshots]
    rate = {a: {st: {"hi": [0, 0], "lo": [0, 0]} for st in ("k", "k1")}
            for a in ARMS}
    # idle-only numerator split (qbyte==0xFF at decision snapshot)
    onset_idle = collections.Counter()     # (arm, bucket) onsets w/ qbyte 0xFF
    qbyte_onset = {it: collections.Counter() for it in REQS}
    ring_lt2 = collections.Counter()       # arm -> onsets with ring<2 at k
    any_change = collections.Counter()     # transitions w/ ANY item change (activity probe)
    turn_moves = 0                         # save-transitions where turn advanced
    ndirs = nsaves = 0

    for run, savedir in candidates():
        if time.time() - t0 > budget:
            print("BUDGET-STOP (partial corpus)", file=sys.stderr)
            break
        snaps, prev_h, run_base, n_in_dir = [], None, None, 0
        for sp in glob_files(savedir):
            if n_in_dir >= CAP_PER_DIR:
                break
            try:
                mem = zipfile.ZipFile(sp).read("Memory")
            except Exception:
                continue
            h = hash(mem)
            if h == prev_h:
                continue
            if run_base is None:
                v, _ = find_base(mem, anch)
                if not v or v.most_common(1)[0][1] < 5:
                    continue
                run_base = v.most_common(1)[0][0]
            s = snapshot(mem, run_base + D)
            if s is None:
                v, _ = find_base(mem, anch)
                if not v or v.most_common(1)[0][1] < 5:
                    continue
                run_base = v.most_common(1)[0][0]
                s = snapshot(mem, run_base + D)
                if s is None:
                    continue
            prev_h = h
            snaps.append(s)
            n_in_dir += 1
        ndirs += 1
        nsaves += len(snaps)
        if time.time() - t0 > budget:
            break

        def eligible(f, arm):
            a = ARMS[arm]
            return f["ring"] >= 2 and a["cond"](f) and not (f["items"] & set(a["items"]))

        def bucket(f, arm):
            a = ARMS[arm]
            return "hi" if f[a["qkey"]] > a["T"] - f["adjv"] else "lo"

        for k in range(len(snaps)):
            cur = snaps[k]
            prv = snaps[k - 1] if k > 0 else None
            for pk, cf in cur.items():
                for arm, a in ARMS.items():
                    if eligible(cf, arm):
                        rate[arm]["k"][bucket(cf, arm)][1] += 1
                if prv is None:
                    continue  # k=0: no predecessor, onsets undefined
                if pk not in prv:
                    for it in cf["items"]:
                        onset_new[it] += 1
                    continue  # new planet: onset attribution, not arm onset
                pf = prv[pk]
                if pf["allitems"] != cf["allitems"]:
                    any_change[(pk, "changed")] += 1
                for arm, a in ARMS.items():
                    fired = [it for it in a["items"]
                             if it in cf["items"] and it not in pf["items"]]
                    for it in fired:
                        onset[it] += 1
                        qbyte_onset[it][cf["qbyte"]] += 1
                        if cf["ring"] < 2:
                            ring_lt2[arm] += 1
                        if eligible(cf, arm):
                            b = bucket(cf, arm)
                            rate[arm]["k"][b][0] += 1
                            if cf["qbyte"] == 0xFF:
                                onset_idle[(arm, b)] += 1
                        if eligible(pf, arm):
                            rate[arm]["k1"][bucket(pf, arm)][0] += 1
            if prv is not None and cur:
                if next(iter(cur.values()))["turn"] != next(iter(prv.values()))["turn"]:
                    turn_moves += 1
                for pk, pf in prv.items():
                    if pk in cur:
                        continue
                    # vanished planet: still a valid k-1 denominator snapshot
                    for arm in ARMS:
                        if eligible(pf, arm):
                            rate[arm]["k1"][bucket(pf, arm)][1] += 1

    print(f"dirs={ndirs} saves={nsaves}")
    print("O1 onsets (clean = planet existed at previous save; new_planet = "
          "first sighting of the planet already carrying the item):")
    for it in (26, 27, 28, 29, 30):
        print(f"  item {it}: clean={onset[it]} new_planet={onset_new[it]}")
    print("O2 ONSET RATE among eligible snapshots (item ABSENT, ring>=2"
          + "; arm B research-conditioned), decision state k (pending-entry) and k-1:")
    for arm in ("A", "B"):
        T = ARMS[arm]["T"]
        for st in ("k", "k1"):
            hi, lo = rate[arm][st]["hi"], rate[arm][st]["lo"]
            hr = hi[0] / hi[1] * 100 if hi[1] else 0.0
            lr = lo[0] / lo[1] * 100 if lo[1] else 0.0
            ratio = f"  ratio {hr/lr:.1f}x" if lr > 0 and hi[0] else ""
            print(f"  arm {arm} @{st}: onset|q>{T}-adj {hi[0]}/{hi[1]} ({hr:.2f}%)  "
                  f"onset|q<={T}-adj {lo[0]}/{lo[1]} ({lr:.2f}%){ratio}")
    print("O3 qbyte(+0x54) at onset (k) histograms (0xFF=idle selector start; "
          "other values = completion-behind-queue or pending-id semantics):")
    for it in (26, 27, 28, 29, 30):
        print(f"  item {it}: {dict(qbyte_onset[it].most_common(8))}")
    print("idle-only (qbyte==0xFF) onset numerators:", dict(onset_idle))
    print("onsets with ring<2 at k (pre-gate would have blocked arm):", dict(ring_lt2))
    print(f"ACTIVITY: turn-advancing save-transitions={turn_moves} "
          f"planet item-set CHANGES={sum(any_change.values())} "
          f"(if 0 with turn_moves>0, the corpus never observes build completion)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
