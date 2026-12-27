#!/usr/bin/env python3
"""Input-surface completeness audit: vendor input edges vs port coverage.

WHY THIS EXISTS (2026-12-14, user ruling D46 / docs/re/_wip_t631COLONIZE.md)

The colonize defect was NOT an evidence failure. The disassembly was correct
and correctly cited: 0x41cf9 really does store the owner, 0x41d5e really does
set pop:=2, 0x41d7b really does pick the Colony Base. Those are the SETTLEMENT
RESOLVER -- what happens once a colonization is carried out (how an AI
transport settles). The port implemented a resolver as if it were a TRIGGER,
so any colonizer-carrying ship that arrived auto-claimed the star. No player
action was required, which is not the game.

The general shape of that bug: we inventory EFFECTS well and TRIGGERS badly.
Triggers are the layer we have repeatedly filled by inference ("the vendor's
click road is unreachable-by-capture" -- d665f08f), and an inferred trigger
that nobody flagged silently becomes a game rule. Mutation-tested pins did not
catch it: mutation proves the code does what its author intended, not that the
author was right.

This audit makes the trigger layer COUNTABLE instead of anecdotal. windows.txt
is a complete inventory of the vendor's input edges: every interactive window
record carries SENDMESSAGE/SENDPARAM1, and the static string table carries the
button labels. For each vendor input edge we ask a deliberately dumb question:
does the port mention this window name or this message number anywhere? A
vendor input edge with zero port mentions is an action the player CANNOT
perform -- exactly the class of bug that reaches the user.

ZERO MENTIONS IS NOT A BUG VERDICT. It is a triage queue: either the port
implements that edge under a different name, or the edge is deliberately
unimplemented (recorded in WAIVED below with a reason), or the action is
genuinely missing. Every line printed must be in one of those three buckets,
and the gate fails when the unaccounted count RISES.

USAGE
  scripts/input_surface_audit.py            # summary + unaccounted list
  scripts/input_surface_audit.py --json     # machine-readable
  scripts/input_surface_audit.py --baseline # print the baseline number

EXIT CODES
  0  unaccounted count <= baseline
  1  unaccounted count > baseline  (a new input edge went unimplemented)
"""
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WINDOWS_TXT = os.path.join(ROOT, "work/r1/game/windows.txt")
STATIC_TXT = os.path.join(ROOT, "work/r1/game/static.txt")
SRC = os.path.join(ROOT, "rewrite/src")
BASELINE_FILE = os.path.join(ROOT, "docs/re/input_surface_baseline.json")

# Input edges the port deliberately does NOT implement. Each entry MUST carry a
# reason naming the decision/queue row that put it out of scope. Never waive an
# edge because a grep missed it -- a missed grep is exactly the bug this hunts.
WAIVED = {}

# Message numbers are NOT globally unique (50/51/52/53 are dial/pan on the
# galaxy screen and something else on another window), so message-number
# coverage is reported per WINDOW, never as a global set.
WIN_FIELD_RE = re.compile(r"^(TYPE|NAME|PARENT|SENDMESSAGE|SENDPARAM1|STATE)\s+(.*)$")


def parse_windows(path):
    """windows.txt -> list of {name,type,parent,msg,p1}. Records start at TYPE."""
    recs = []
    cur = {}

    def flush():
        if cur.get("name"):
            recs.append(dict(cur))

    with open(path, "r", errors="replace") as fh:
        for raw in fh:
            line = raw.rstrip("\r\n")
            m = WIN_FIELD_RE.match(line.strip())
            if not m:
                # A blank line closes a record.
                if not line.strip() and cur.get("name"):
                    flush()
                    cur = {}
                continue
            key, val = m.group(1), m.group(2).strip()
            if key == "TYPE":
                flush()
                cur = {"type": val}
            elif key == "NAME":
                cur["name"] = val
            elif key == "PARENT":
                cur["parent"] = val
            elif key == "SENDMESSAGE":
                cur["msg"] = val
            elif key == "SENDPARAM1":
                cur["p1"] = val
    flush()
    return [r for r in recs if r.get("name")]


def src_blob():
    """All port UI+game source concatenated, for dumb mention lookup."""
    out = []
    for dirpath, _dirs, files in os.walk(SRC):
        for fn in files:
            if fn.endswith((".cpp", ".h")):
                p = os.path.join(dirpath, fn)
                try:
                    with open(p, "r", errors="replace") as fh:
                        out.append(fh.read())
                except OSError:
                    pass
    return "\n".join(out)


def dead_affordances():
    """Declared UI-command constants that NOTHING ever emits or dispatches.

    This is the colonize-bug detector (D46, docs/re/_wip_t631COLONIZE.md):
    kPbCreateColony is DECLARED in rewrite/src/ui/planetwin.h, has a LABEL in
    planetwin.cpp's label switch (`case kPbCreateColony: return "Create
    Colony";`), and is EMITTED by no code path -- the player can never press
    it, and the port papered the gap over by auto-claiming colonies on
    arrival. A constant wired to player-visible text that no code path ever
    produces is a DEAD AFFORDANCE: invisible to grep and to label-only tests.

    Classification per mention line (comments stripped):
      DECL  an enum declaration line   `kPbCreateColony = 52,`
      LABEL a label line               `case kPbX: return "Create Colony";`
      USE   anything else -- emitted, dispatched, compared, handled.
    DEAD = zero USE lines.
    """
    name_re = re.compile(r"\b(k(?:Pb|Btn|Abil|Button)[A-Za-z0-9]+)\b")
    kinds = {}

    def add(name, kind, where):
        kinds.setdefault(name, {"DECL": [], "LABEL": [], "USE": []})[kind].append(where)

    for dirpath, _d, files in os.walk(SRC):
        for fn in files:
            if not fn.endswith((".cpp", ".h")):
                continue
            p = os.path.join(dirpath, fn)
            with open(p, "r", errors="replace") as fh:
                for ln, line in enumerate(fh, 1):
                    code = line.split("//")[0]
                    for name in set(name_re.findall(code)):
                        where = "%s:%d" % (fn, ln)
                        if re.search(name + r"\s*=\s*[-\dxX]+", code):
                            add(name, "DECL", where)
                        elif re.search(r"\bcase\b.*" + name, code) or (
                                re.search(r'return\s+"', code) and name in code):
                            add(name, "LABEL", where)
                        else:
                            add(name, "USE", where)
    return {n: k for n, k in sorted(kinds.items()) if not k["USE"]}


# ---- table-dispatched controls (the tP10-PANECTRLS blind spot) -------------
# dead_affordances() above only sees kPb*/kBtn*/kAbil*/kButton* CONSTANTS with a
# label line. The state-16 system console is dispatched differently: windows.txt
# rows are tabled in one array (kSysCtl) and the click switch has a catch-all
# `default:` printf, so a control can exist in the table, be PAINTED, and be
# handled by NOTHING while the constant detector reports DEAD AFFORDANCES: 0.
# Measured 2026-12-27: Pass(807)/Auto(808)/Repeat(809)/OtherItems(805) all fall
# into the default arm (docs/re/_wip_tP10PANECTRLS.md F1-F3) and none was
# counted. Rule: a table row whose enumerator's ONLY appearances are the enum
# declaration, the table row itself, and PAINT code has no handler = DEAD.
PAINT_MARKERS = ("blitface", "blitshape", "shapeframe", "sysctlshaperecord",
                 "klibs[", "drawface", "paintface")


def _enum_entries(text):
    """{enum_name: [entry, ...]} for `enum class NAME : int { ... };` blocks."""
    out = {}
    for m in re.finditer(r"enum\s+class\s+(\w+)\s*:\s*int\s*\{([^}]*)\}", text,
                         re.S):
        body = m.group(2)
        body = re.sub(r"//[^\n]*", "", body)
        names = []
        for part in body.split(","):
            part = part.strip()
            if not part:
                continue
            name = part.split("=")[0].strip()
            if re.fullmatch(r"\w+", name):
                names.append(name)
        out[m.group(1)] = names
    return out


def dead_table_controls():
    """Table-dispatched controls with a paint site and NO handler arm.

    Returns {name: {"table": where, "reason": str}}. A row counts as HANDLED
    when its enumerator appears in a `case Enum::X:` label or in any non-paint
    statement (a real `if (ctl == Enum::X)` branch counts).
    """
    files = []
    for dirpath, _d, fns in os.walk(SRC):
        for fn in fns:
            if fn.endswith((".cpp", ".h")):
                p = os.path.join(dirpath, fn)
                try:
                    with open(p, "r", errors="replace") as fh:
                        files.append((p, fh.read()))
                except OSError:
                    pass
    # 1. enums across the tree (the kSysCtl table lives in sysview.cpp while
    # its enum lives in sysview.h — same-file matching would find nothing)
    enums = {}
    for p, t in files:
        decl = re.sub(r"//[^\n]*", "", t)
        for en, names in _enum_entries(t).items():
            enums.setdefault(en, (p, names, decl))
    # 2. tables: const <Type> <name>[<N>] = { "Name", ... };  rows in array
    # order (array index == enum value is the port's convention, stated at
    # sysview.h's enum: "None = -1 so the enum VALUE equals the ARRAY INDEX")
    dead = {}
    for p, text in files:
        code = re.sub(r"//[^\n]*", "", text)
        for m in re.finditer(
                r"const\s+(\w+)\s+(\w+)\s*\[\s*\w+\s*\]\s*=\s*\{(.*?)\n\};",
                code, re.S):
            tbl_type, table_name = m.group(1), m.group(2)
            rows = re.findall(r"\{\s*\"([^\"]+)\"", m.group(3))
            if len(rows) < 2:
                continue
            # Enum identity: the enum's NAME must be a PREFIX of the table's
            # struct type (SysCtlControl -> SysCtl). A row-count fallback is
            # NOT used: measured, it mispaired menulaw.cpp's NewgameControl[3]
            # with an unrelated 3-entry enum (PlanetLayoutSet) and reported
            # three FALSE dead controls. No unique prefix match -> SKIP.
            cands = [e for e in enums if tbl_type.startswith(e)]
            if len(cands) != 1:
                continue
            enum = cands[0]
            _epp, enames, edecl = enums[enum]
            # drop the sentinel entry (e.g. `None = -1`) that has no table row
            entries = [n for n in enames
                       if not re.search(r"\b" + re.escape(n) + r"\s*=\s*-1",
                                        edecl)]
            if len(entries) != len(rows):
                continue
            for row_name, entry in zip(rows, entries):
                qual = "%s::%s" % (enum, entry)
                handled, appears = False, []
                for p2, t2 in files:
                    lines = t2.splitlines()
                    for ln, line in enumerate(lines):
                        c = re.sub(r"//[^\n]*", "", line)
                        if qual not in c:
                            continue
                        # a blit call wraps: judge PAINT-only over a 3-line
                        # window (measured: kSysCtl[int(SysCtl::OtherItems)]
                        # / .shapeFrame spans two lines, so a 1-line test
                        # called that paint reference a handler)
                        win = " ".join(re.sub(r"//[^\n]*", "", x)
                                       for x in lines[ln:ln + 3]).lower()
                        if "case " + qual in c:
                            handled = True
                        elif any(k in win for k in PAINT_MARKERS):
                            pass                      # paint only
                        elif re.search(r"\benum\s+class\b", c):
                            pass                      # the enum declaration
                        else:
                            handled = True
                        appears.append("%s:%d" % (os.path.basename(p2), ln))
                if not handled:
                    dead[row_name] = {
                        "table": "%s (%s[%d])" % (os.path.basename(p),
                                                  m.group(1), len(rows)),
                        "reason": "enumerator %s has no handler arm — table + "
                                  "paint only (catch-all default arm)" % qual,
                        "sites": appears[:6],
                    }
    return dead


def main():
    as_json = "--json" in sys.argv
    want_baseline = "--baseline" in sys.argv
    bump = "--bump" in sys.argv
    if not os.path.exists(WINDOWS_TXT):
        print("SKIP: %s missing (vendor extracts are gitignored)" % WINDOWS_TXT)
        return 0

    recs = parse_windows(WINDOWS_TXT)
    blob = src_blob()
    blob_l = blob.lower()

    # A child record (PLSQBUT0..5, HELPBUTTON0..4, ABILBUTTON1) is handled by
    # index inside its parent's handler, so its own name never appears in the
    # port. Credit coverage THROUGH the parent, reported separately so the
    # number stays honest: "via parent" means the parent's handler exists, NOT
    # that this specific child's behaviour was verified. parent=NONE means NO
    # parent (windows.txt convention) and must never match the English word.
    # Index RANGE citations in port source ("RACE_1..RACE_7 rows") credit the
    # whole range: expand NAME_1..NAME_7 notations found in the blob.
    range_credit = set()
    for m in re.finditer(r"([A-Z][A-Z0-9]*_)(\d+)\.\.\1(\d+)", blob):
        pre, lo, hi = m.group(1), int(m.group(2)), int(m.group(3))
        for k in range(lo, hi + 1):
            range_credit.add("%s%d" % (pre, k))

    covered, via_parent, waived, unaccounted = [], [], [], []
    for r in recs:
        name = r["name"]
        parent = r.get("parent", "")
        if name.lower() in blob_l or name in range_credit:
            covered.append(r)
        elif parent and parent.upper() != "NONE" and parent.lower() in blob_l:
            via_parent.append(r)
        elif name in WAIVED:
            waived.append(r)
        else:
            unaccounted.append(r)

    dead = dead_affordances()
    dead_tbl = dead_table_controls()

    baseline = {"unaccounted": 0, "dead": 0, "dead_table": 0}
    if os.path.exists(BASELINE_FILE):
        with open(BASELINE_FILE) as fh:
            baseline.update(json.load(fh))

    if bump:
        with open(BASELINE_FILE, "w") as fh:
            json.dump({"unaccounted": len(unaccounted), "dead": len(dead),
                       "dead_table": len(dead_tbl),
                       "dead_names": sorted(dead),
                       "dead_table_names": sorted(dead_tbl),
                       "unaccounted_names": sorted(r["name"] for r in unaccounted)},
                      fh, indent=2, sort_keys=True)
        print("baseline written: unaccounted=%d dead=%d dead_table=%d"
              % (len(unaccounted), len(dead), len(dead_tbl)))
        return 0

    if want_baseline:
        print(baseline.get("unaccounted", 0), baseline.get("dead", 0))
        return 0

    print("input-surface audit: %d vendor window records" % len(recs))
    print("  mentioned by name   : %d" % len(covered))
    print("  via parent handler  : %d  (parent handler exists; child behaviour"
          " NOT individually verified)" % len(via_parent))
    print("  waived (reasoned)   : %d" % len(waived))
    print("  UNACCOUNTED         : %d  (baseline %s)" % (len(unaccounted),
                                                         baseline.get("unaccounted")))
    print("  DEAD AFFORDANCES    : %d  (baseline %s)" % (len(dead),
                                                         baseline.get("dead")))
    for name, k in sorted(dead.items()):
        where = (k["DECL"] or k["LABEL"])[:1]
        print("      DEAD %-22s declared/labelled at %s, emitted by NOTHING"
              % (name, ", ".join(where)))
    print("  DEAD TABLE CONTROLS : %d  (baseline %s)" % (len(dead_tbl),
                                                         baseline.get("dead_table", 0)))
    for name, k in sorted(dead_tbl.items()):
        print("      DEAD %-22s %s" % (name, k["reason"]))
    if unaccounted:
        print("\nUnaccounted input edges -- each must become COVERED, WAIVED with a")
        print("reason naming the decision that scoped it out, or an implemented action:")
        for r in sorted(unaccounted, key=lambda x: x["name"]):
            print("  %-16s type=%-3s parent=%-14s msg=%s p1=%s" % (
                r["name"], r.get("type", "?"), r.get("parent", "-"),
                r.get("msg", "-"), r.get("p1", "-")))

    if as_json:
        print(json.dumps({
            "records": len(recs),
            "mentioned": len(covered),
            "via_parent": len(via_parent),
            "waived": len(waived),
            "unaccounted": len(unaccounted),
            "dead": len(dead),
            "dead_table": len(dead_tbl),
            "dead_table_names": sorted(dead_tbl),
            "baseline": baseline,
            "names": sorted(r["name"] for r in unaccounted),
        }, indent=2))

    rc = 0
    if len(unaccounted) > int(baseline.get("unaccounted", 0)):
        print("\nFAIL: %d new unaccounted input edge(s) vs baseline %d."
              % (len(unaccounted) - int(baseline.get("unaccounted", 0)),
                 baseline.get("unaccounted", 0)))
        rc = 1
    if len(dead) > int(baseline.get("dead", 0)):
        print("\nFAIL: %d new DEAD AFFORDANCE(S) vs baseline %d -- a UI command the"
              " player can never press (the colonize-bug class, D46)."
              % (len(dead) - int(baseline.get("dead", 0)), baseline.get("dead", 0)))
        rc = 1
    if len(dead_tbl) > int(baseline.get("dead_table", 0)):
        print("\nFAIL: %d new DEAD TABLE CONTROL(S) vs baseline %d -- a tabled"
              " control with a paint site and no handler arm (the tP10-PANECTRLS"
              " blind spot: Pass/Auto/Repeat/OtherItems painted, clicked, and"
              " swallowed by a catch-all default)."
              % (len(dead_tbl) - int(baseline.get("dead_table", 0)),
                 baseline.get("dead_table", 0)))
        rc = 1
    return rc


if __name__ == "__main__":
    sys.exit(main())