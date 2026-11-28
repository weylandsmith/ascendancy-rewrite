#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tAIag_war_corpus.py — tAI-AGGRESSION war-half: VENDOR war timing from the
existing playcap corpus (ZERO capture).

Question (docs/STATE.md NEXT ACTION tAI-AGGRESSION, war half): the post-
tAI-LAUNCH port declares war on the player at t143/185/250/299 with no
grievance it can name. Is early no-grievance war faithful vendor chooser
behaviour, or a second unmodelled port channel?

This script measures the VENDOR side of that comparison from the banked
timeline: per session, the EARLIEST turn at which any relation cell holds 2
(WAR), whether that 2 was present at session ENTRY (i.e. inherited from a
pre-existing war rather than newly declared), the ATTITUDE on the cell at the
1->2 transition, and the unattended ATTITUDE DRIFT rate at state-1 cells
(the channel the port would have to share to be faithful).

Streaming law (t251 OOM) + t256b slicing law: never json.loads a line's whole
payload blindly; the relation object sits at line offset ~28800 after the
~28 KB ship_raw window, rows are compact JSON, so bracket-depth matching on
'"states"'/'"atts"' from offset 600 is unambiguous. Trust law (t255): dedup
(file, file_mtime_ns), split sessions on mtime gap > 600 s, stale-echo
watermark PER SESSION. Helper code is taken from scripts/r256b_relmatrix.py
(cited, already proven over this same file).
"""
import sys
from collections import defaultdict

JSONL = sys.argv[1] if len(sys.argv) > 1 else "work/r1/playcap/live-timeline.jsonl"


def get_int(s, key, frm=0):
    i = s.find(key, frm)
    if i < 0:
        return None
    i += len(key)
    while i < len(s) and s[i] in ": ":
        i += 1
    j = s.find(",", i)
    j2 = s.find("}", i)
    if j < 0 or (0 <= j2 < j):
        j = j2
    try:
        return int(s[i:j].strip())
    except ValueError:
        return None


def get_file(head):
    i = head.find('"file": "')
    if i < 0:
        i = head.find('"file":"')
        if i < 0:
            return None
        i += len('"file":"')
        return head[i:head.find('"', i)]
    i += len('"file": "')
    return head[i:head.find('"', i)]


def get_matrix(s, key):
    i = s.find(key)
    if i < 0:
        return None
    i = s.index("[", i)
    depth = 0
    out = []
    cur = None
    num = ""
    for c in s[i:]:
        if c == "[":
            depth += 1
            if depth == 1:
                out = []
            elif depth == 2:
                cur = []
                out.append(cur)
        elif c == "]":
            if num.strip() and cur is not None:
                cur.append(int(num.strip()))
                num = ""
            depth -= 1
            if depth == 0:
                return out
        elif c == ",":
            if num.strip() and cur is not None:
                cur.append(int(num.strip()))
                num = ""
        elif c in "-0123456789":
            num += c
    return None


def main():
    seen = set()
    rows = []
    with open(JSONL, "r", errors="replace") as f:
        while True:
            line = f.readline()
            if not line:
                break
            fn = get_file(line[:200])
            if fn is None:
                continue
            mt = get_int(line[-260:], '"file_mtime_ns": ')
            if mt is None:
                mt = get_int(line[-260:], '"file_mtime_ns":')
            turn = get_int(line[:200], '"turn": ')
            if turn is None:
                turn = get_int(line[:200], '"turn":')
            if mt is None or turn is None:
                continue
            key = (fn, mt)
            if key in seen:
                continue
            ri = line.find('"states": [[', 600)
            if ri < 0:
                ri = line.find('"states":[[', 600)
            if ri < 0:
                seen.add(key)
                continue
            states = get_matrix(line[ri:], '"states"')
            if states is None:
                seen.add(key)
                continue
            seen.add(key)
            atts = get_matrix(line[ri:], '"atts"')
            rows.append((mt, fn, turn, len(states), states, atts))
    rows.sort()
    print(f"unique_rows_with_relation={len(rows)}")
    if not rows:
        return 0

    sessions = []
    prev = None
    for r in rows:
        if prev is not None and (r[0] - prev[0]) / 1e9 > 600:
            sessions.append([])
        if not sessions:
            sessions.append([])
        sessions[-1].append(r)
        prev = r
    print(f"sessions={len(sessions)}")

    print("\n--- per session: earliest WAR(2) cell, entry-vs-declared, turn ---")
    war_entry = 0        # sessions whose first trusted row already holds a 2
    war_declared = []    # (turn, i, j, att_before, att_after) 1->2 transitions
    n_vals = set()
    drift_steps = defaultdict(list)   # (i,j) -> [(turn, datt)] at state-1 cells
    for si, sess in enumerate(sessions):
        watermark = 0
        prev_row = None
        first = None
        for (mt, fn, turn, n, states, atts) in sess:
            if turn < watermark:
                continue
            watermark = max(watermark, turn)
            if not (2 <= n <= 40) or len(states) != n or atts is None or len(atts) != n:
                continue
            n_vals.add(n)
            if first is None:
                first = (turn, states, atts)
                held2 = [(i, j) for i in range(n) for j in range(n)
                         if i != j and states[i][j] == 2]
                if held2:
                    war_entry += 1
                    print(f"  sess{si} n={n} t{turn}: WAR PRESENT AT ENTRY "
                          f"cells={held2[:4]} atts="
                          f"{[atts[i][j] for i, j in held2[:4]]}")
            if prev_row is not None:
                pn, pstates, patts = prev_row
                if pn == n:
                    for i in range(n):
                        for j in range(n):
                            if i == j:
                                continue
                            old, new = pstates[i][j], states[i][j]
                            if old != new:
                                if new == 2:
                                    war_declared.append(
                                        (turn, i, j, patts[i][j], atts[i][j], si))
                            elif old == 1 and new == 1:
                                d = atts[i][j] - patts[i][j]
                                if d:
                                    drift_steps[(i, j)].append((turn, d))
            prev_row = (n, states, atts)

    print(f"\nsessions entering already-at-war = {war_entry}")
    print(f"1->2 (PEACE->WAR) transitions found = {len(war_declared)}")
    for t in sorted(war_declared)[:40]:
        party = "PLAYER-PARTY" if (t[1] == 0 or t[2] == 0) else "AI-AI"
        print(f"  t{t[0]} {t[1]}->{t[2]} [{party}] att {t[3]} -> {t[4]} sess={t[5]}")
    if war_declared:
        turns = sorted(t[0] for t in war_declared)
        print(f"first war transition turn={turns[0]}  median={turns[len(turns)//2]}")

    print("\n--- unattended ATTITUDE drift at state-1 cells ---")
    if not drift_steps:
        print("  (no state-1 -> state-1 attitude changes in trusted rows)")
    tot_pos = tot_neg = 0
    all_d = []
    for (i, j), lst in sorted(drift_steps.items()):
        pos = sum(1 for _, d in lst if d > 0)
        neg = sum(1 for _, d in lst if d < 0)
        tot_pos += pos
        tot_neg += neg
        all_d += [d for _, d in lst]
        if len(lst) <= 6 or (i, j) in ((0, 1), (1, 0)):
            print(f"  ({i},{j}) n={len(lst)} +{pos}/-{neg} "
                  f"steps={[d for _, d in lst][:8]}")
    if all_d:
        print(f"  TOTAL n={len(all_d)} +{tot_pos}/-{tot_neg} "
              f"|d| min={min(abs(d) for d in all_d)} max={max(abs(d) for d in all_d)} "
              f"mean={sum(abs(d) for d in all_d)/len(all_d):.2f}")
    print(f"n_values_seen={sorted(n_vals)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
