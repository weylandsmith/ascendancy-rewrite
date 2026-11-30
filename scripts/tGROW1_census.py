#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tGROW-1: VENDOR pop-growth witness on a FRESH vendor campaign.

Question (STATE.md tGROW-1): on the PLAYER's home world with no PROS
structures, what is the vendor's stored PROS word (+0x48) and how often
does pop (+0x42) step? If it steps every 2-4 turns, our storedProsFor
(pop>>2 deduction, 50-wrap, campaign.cpp:1071-1082 region) is WRONG.
If it steps ~50 turns at word 1, the vendor law is confirmed live and
the KEEP-vs-SOFTEN ruling can be queued with measured numbers.

Input: an r1ad run dir with ck/ckNNN.sav checkpoints + turns.log (the
golden-adaptive harness). Per checkpoint reads every owned planet:
name, owner(+0x57), pop(+0x42), stored PROS word(+0x48), growth
counter(+0x4e), cap(+0x4a), used(+0x4c), pending(+0x54). The CURRENT
PLAYER index is read from ds:0x7458e (income-law S6b; guest-phys ->
member via +H per the pointer law) rather than assuming owner 0.

Outputs (stdout, small):
  1. per-checkpoint turn line
  2. PLAYER-owned planet time series (pop/word/counter)
  3. pop-step events with turn deltas
  4. word-1 census (player vs AI) and counter-delta histogram
Exit: 0 = player-home series witnessed >= 10 checkpoints; 1 = negative;
2 = harness error.
"""
import glob, os, os.path, struct as st, sys, zipfile, collections

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from r1_sav_scan import build_anchors, find_base   # noqa: E402
import r1_income_law as IL                          # noqa: E402

CURRENT_PLAYER_PHYS = 0x7458E   # ds:0x7458e (income-law S6b)
NAME_AT = 0x24


def main():
    if len(sys.argv) < 2:
        print("usage: tGROW1_census.py <r1ad-run-dir>")
        return 2
    run = sys.argv[1]
    cks = sorted(glob.glob(os.path.join(run, "ck", "ck*.sav")))
    if not cks:
        print(f"NEGATIVE: no checkpoints in {run}/ck")
        return 1
    pay = open(IL.PAY, "rb").read()
    anch = build_anchors(pay)

    # turns.log: "<save> turn N" lines in checkpoint order (inner-harness law)
    turn_by_ck = {}
    tl = os.path.join(run, "turns.log")
    if os.path.exists(tl):
        seq = []
        for line in open(tl):
            parts = line.split()
            if len(parts) >= 3 and parts[1] == "turn":
                seq.append(int(parts[2]))
        for f, t in zip(cks, seq):
            turn_by_ck[os.path.basename(f)] = t

    series = collections.defaultdict(list)   # (owner, name) -> [(turn, pop, word, ctr, cap, used, pend)]
    word_census = collections.Counter()      # (is_player, word) -> n
    cdelta = collections.Counter()           # counter delta per turn-delta
    n_ck = 0
    prev = None
    steps = []
    for f in cks:
        try:
            m = zipfile.ZipFile(f).read("Memory")
        except Exception:
            continue                          # torn slot: skip (validity guard era aside)
        v, _ = find_base(m, anch)
        if not v:
            continue
        H = v.most_common(1)[0][0] - 0x1BF450
        turn = turn_by_ck.get(os.path.basename(f))
        if turn is None:
            try:
                turn = st.unpack_from("<H", m, 0x254E10 + H)[0]
            except Exception:
                turn = None
        try:
            cur_player = m[CURRENT_PLAYER_PHYS + H]
        except Exception:
            cur_player = None
        snap = {}
        for rec in IL.find_records(m):
            rb = rec[0]
            own = m[rb + 0x57]
            if own == 0xFF:
                continue
            name = m[rb + NAME_AT:m.index(b"\x00", rb + NAME_AT)].decode("cp437", "replace")
            pop = st.unpack_from("<H", m, rb + 0x42)[0]
            word = st.unpack_from("<H", m, rb + 0x48)[0]
            ctr = st.unpack_from("<H", m, rb + 0x4e)[0]
            cap = st.unpack_from("<H", m, rb + 0x4a)[0]
            used = st.unpack_from("<H", m, rb + 0x4c)[0]
            pend = m[rb + 0x54]
            snap[(own, name)] = (pop, word, ctr, cap, used, pend)
            word_census[(own == cur_player, word)] += 1
        n_ck += 1
        if prev is not None and turn is not None and prev[0] is not None:
            dt = turn - prev[0]
            for k, (pop, word, ctr, cap, used, pend) in snap.items():
                if k in prev[1]:
                    ppop, pword, pctr = prev[1][k][0], prev[1][k][1], prev[1][k][2]
                    if ctr != pctr:
                        cdelta[(dt, min(ctr - pctr, 9) if ctr >= pctr else -1)] += 1
                    if pop > ppop:
                        steps.append((k, turn, ppop, pop, pword, dt))
        prev = (turn, snap)
        # keep the series for player-owned planets only
        if cur_player is not None:
            for k, v2 in snap.items():
                if k[0] == cur_player:
                    series[k].append((turn,) + v2)

    print(f"checkpoints parsed: {n_ck}")
    print("word census (is_player_home, +0x48 word) -> n:",
          dict(sorted(word_census.items())))
    print("\n== pop-step events (owner,name -> turn pop_old->pop_new, word, dt_ck) ==")
    for k, turn, a, b, w, dt in steps:
        print(f"  {k}: t{turn} {a}->{b} word={w} dt={dt}")
    if not steps:
        print("  (none in window)")

    print("\n== PLAYER-owned series ==")
    maxlen = 0
    for k, s in sorted(series.items(), key=lambda kv: -len(kv[1])):
        maxlen = max(maxlen, len(s))
        pops = "".join(str(x[1]) for x in s)
        print(f"  own{k[0]} {k[1][:16]:16s} n={len(s):3d} turns {s[0][0]}..{s[-1][0]} "
              f"pop={pops[:60]}{'...' if len(pops) > 60 else ''} "
              f"word(set)={sorted({x[2] for x in s})} "
              f"ctr(last3)={[x[3] for x in s[-3:]]} cap={s[-1][4]} used={s[-1][5]}")
    print("\ncounter-delta histogram (dt, delta)->n:",
          dict(sorted(cdelta.items())))
    # PLAYER-HOME freeze discipline: full counter trajectory per checkpoint.
    # S6c claims non-accrual turns FREEZE the counter; cadence = 50/(accrual
    # turns per 50) so frozen boundaries must be counted, not assumed.
    print("\n== player-home counter trajectory (ctr per ck; '-' = frozen) ==")
    for k, s in sorted(series.items(), key=lambda kv: -len(kv[1])):
        if not s:
            continue
        traj = []
        frozen = 0
        for i, row in enumerate(s):
            if i and row[3] == s[i - 1][3]:
                traj.append("-")
                frozen += 1
            else:
                traj.append(str(row[3]))
        print(f"  own{k[0]} {k[1][:16]:16s} {' '.join(traj)[:110]} frozen={frozen}/{len(s) - 1}")
    if maxlen >= 10:
        print("VERDICT: player-home growth series WITNESSED.")
        return 0
    print("NEGATIVE: no player-home series >= 10 checkpoints.")
    return 1


if __name__ == "__main__":
    sys.exit(main())
