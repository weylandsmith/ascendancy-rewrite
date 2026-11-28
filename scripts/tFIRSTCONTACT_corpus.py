"""tFIRSTCONTACT corpus probe: which banked playcap sessions had which races,
and did any state/attitude cell involving the Hanshak (or any race) differ from
the fresh-game pattern. Streams the 10 GB timeline (never json.loads the whole
line; compact-JSON bracket match per r256b law)."""
import sys, re

JSONL = "work/r1/playcap/live-timeline.jsonl"
NAMES_RE = re.compile(rb"[A-Za-z' ]+")

def get_matrix(s, key, frm=0):
    i = s.find(f'"{key}"', frm)
    if i < 0:
        return None
    i = s.find("[", i)
    if i < 0:
        return None
    depth = 0
    for j in range(i, len(s)):
        c = s[j]
        if c == "[":
            depth += 1
        elif c == "]":
            depth -= 1
            if depth == 0:
                try:
                    import json
                    return json.loads(s[i:j + 1])
                except Exception:
                    return None
    return None

sessions = {}   # fn -> {mtime_ns: (turn, names, states)}
count_lines = 0
with open(JSONL, "r", errors="replace") as f:
    while True:
        line = f.readline()
        if not line:
            break
        count_lines += 1
        fi = line.find('"file"')
        if fi < 0:
            continue
        fn = line[fi + 8: line.find(",", fi)]
        mt = re.search(r'"file_mtime_ns":\s*(\d+)', line[-300:])
        if not mt:
            continue
        ri = line.find('"states": [[', 600)
        if ri < 0:
            continue
        nm = re.search(r'"names":\s*(\[[^\]]*\])', line)
        if not nm:
            continue
        states = get_matrix(line[ri:], "states")
        if states is None:
            continue
        turn = re.search(r'"turn":\s*(\d+)', line[:250])
        sessions.setdefault(fn, {})[int(mt.group(1))] = (
            int(turn.group(1)) if turn else -1, nm.group(1), states)

print("lines", count_lines, "sessions_with_relation", len(sessions))
import collections
roster_census = collections.Counter()
hanshak_sessions = []
for fn, d in sessions.items():
    # names stable within a session; take the first
    names = next(iter(d.values()))[1]
    roster_census[names] += 1
    if "Hanshak" in names:
        hanshak_sessions.append(fn)
print("distinct rosters:")
for names, c in roster_census.most_common(12):
    print(f"  {c:4d}  {names[:110]}")
print("hanshak sessions:", hanshak_sessions)

# For Hanshak sessions: track state cells involving the Hanshak row/col over turns.
for fn in hanshak_sessions:
    d = sessions[fn]
    names = next(iter(d.values()))[1]
    import ast
    nl = ast.literal_eval(names)
    hi = [i for i, s in enumerate(nl) if "Hanshak" in s]
    print("== session", fn, "n=", len(nl), "hanshak idx", hi)
    prev = None
    for mt in sorted(d):
        turn, _, states = d[mt]
        row = [states[i][j] for i in range(len(states)) for j in range(len(states))]
        if row != prev:
            hs = {f"{i}->{j}": states[i][j]
                  for i in range(len(states)) for j in range(len(states))
                  if i in hi or j in hi}
            print(f"  t={turn:5d} hanshak cells {hs} all_states {sorted(set(map(str, row)))}")
            prev = row
