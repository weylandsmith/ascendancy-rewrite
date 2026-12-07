#!/usr/bin/env python3
"""rebuild_archive.py — one-shot repair used by tROTATE-1 (2026-12-07).

Why this exists: rotate_landed.py's FIRST version inserted each rotation's
marker line between block groups, and block splitting starts a block at a
LANDED line — so the previous rotation's marker got absorbed into the tail of
the last moved block, breaking that block's verbatim guarantee (content was
preserved, byte-identity was not). The script now keeps ALL markers in the
header; this tool rebuilds docs/LANDED-ARCHIVE.md from the saved pre-rotation
STATE.md copy so every archived block is byte-identical to what left STATE.md.

Deterministic: archive = header + marker lines + blocks from the pre-copy,
newest-first, minus the KEEP most recent (which stay in STATE.md), plus any
block that was inserted into STATE.md after the copy (matched by exact text).

Usage: python3 scripts/rebuild_archive.py <pre-rotate-STATE.md> [--keep 10]
                                          [--dry-run]
"""
import argparse
import re
import sys

START = re.compile(r"^(?:#{2,4} )?LANDED\b")
DATE = re.compile(r"20\d\d-\d\d-\d\d")
MARKER_HEAD = "Rotations performed (newest first):\n"
HEADER = """# LANDED ARCHIVE — finished-work history for the Ascendancy closeout loop

Append-only record of iteration LANDED blocks moved out of docs/STATE.md.
STATE.md keeps only the KEEP most recent blocks so the control file a fresh
session reads stays small; everything older lives HERE, newest-first.

GREP HERE for finished work: `grep -n 'LANDED tNAME' docs/LANDED-ARCHIVE.md`.
Blocks are verbatim copies of what was in STATE.md at rotation time — nothing
is edited, renumbered, or summarised. Rotation law: docs/TASK_CONTRACT.txt
step (c); size guard: scripts/gate.sh (STATE.md over 250 KB fails the gate).
Marker lines below are the ONLY non-block text; they live in this header so
they can never be absorbed into a block's text.

"""


def blocks_with_pre(text):
    lines = text.split("\n")
    st = [i for i, l in enumerate(lines) if START.match(l) and DATE.search(l[:110])]
    out = []
    for k, s in enumerate(st):
        e = st[k + 1] if k + 1 < len(st) else len(lines)
        out.append("\n".join(lines[s:e]).rstrip("\n"))
    pre = "\n".join(lines[: st[0]]) if st else text
    return out, pre


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("pre")
    ap.add_argument("--keep", type=int, default=10)
    ap.add_argument("--state", default="docs/STATE.md")
    ap.add_argument("--archive", default="docs/LANDED-ARCHIVE.md")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    pre_blocks, _ = blocks_with_pre(open(args.pre, encoding="utf-8").read())
    state_blocks, _ = blocks_with_pre(open(args.state, encoding="utf-8").read())

    # Blocks in STATE.md that are NOT from the pre-copy = new work landed after
    # the copy. Those stay in STATE.md (they are the newest).
    pre_set = set(pre_blocks)
    new_in_state = [b for b in state_blocks if b not in pre_set]
    kept_from_pre = [b for b in state_blocks if b in pre_set]

    # Everything from the pre-copy that is no longer in STATE.md must be in the
    # archive, in pre-copy order (newest-first).
    kept_set = set(state_blocks)
    to_archive = [b for b in pre_blocks if b not in kept_set]

    print(f"pre-copy blocks        : {len(pre_blocks)}")
    print(f"STATE.md blocks now    : {len(state_blocks)} "
          f"(of which {len(new_in_state)} new since the copy, "
          f"{len(kept_from_pre)} from the copy)")
    print(f"must be in the archive : {len(to_archive)}")
    if len(kept_from_pre) > args.keep:
        sys.exit(f"STATE.md holds {len(kept_from_pre)} copied blocks > keep="
                 f"{args.keep} — rotate first, this tool does not move blocks")

    marker = ("2026-12-07 (tROTATE-1): moved "
              f"{len(to_archive)} LANDED blocks out of STATE.md into this "
              "archive, rebuilt byte-verbatim after the first pass absorbed a "
              f"marker line into a block tail (rotate_landed.py fixed the same "
              f"day). Kept the {args.keep} most recent in STATE.md.\n")
    blob = "\n\n".join(to_archive).rstrip("\n") + "\n"
    out = HEADER + marker + "\n" + blob
    print(f"archive bytes          : {len(out)}")

    # conservation proof: every pre-copy block is verbatim somewhere after
    after = set(blocks_with_pre(out)[0]) | set(state_blocks)
    missing = [b for b in pre_blocks if b not in after]
    if missing:
        sys.exit(f"FAIL: {len(missing)} pre-copy blocks would not survive; "
                 f"first: {missing[0][:90]!r}")
    print("conservation           : every pre-copy block survives verbatim OK")
    if args.dry_run:
        print("DRY RUN — nothing written")
        return
    open(args.archive, "w", encoding="utf-8").write(out)
    print("WROTE", args.archive)


if __name__ == "__main__":
    main()
