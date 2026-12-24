#!/usr/bin/env python3
"""rotate_landed.py — STATE.md control-file rotation (steering 2026-12-07).

Moves LANDED blocks older than the KEEP most recent out of docs/STATE.md into
docs/LANDED-ARCHIVE.md, verbatim, newest-first. MOVE, never rewrite: the
script proves the move is lossless by re-assembling the original file from
(pre-region + archive + kept) and comparing bytes BEFORE it writes anything.

Block-start law (measured 2026-12-07, docs/re/_wip_tROTATE1.md W1): a block
starts at a line matching ^(#{2,4} )?LANDED\\b that carries a 2026-MM-DD date
within its first 110 chars. The date test is load-bearing: 8 lines begin with
the word "LANDED" but are wrapped paragraph continuations, not block starts.
Counting by heading level alone is wrong two ways (109 "## LANDED" + 88 bare
"LANDED " lines, minus those 8 continuations = 190 starts).

Usage: python3 scripts/rotate_landed.py [--keep 10] [--dry-run]
"""
import argparse
import re
import sys

STATE = "docs/STATE.md"
ARCHIVE = "docs/LANDED-ARCHIVE.md"
START = re.compile(r"^(?:#{2,4} )?LANDED\b")
DATE = re.compile(r"20\d\d-\d\d-\d\d")
NEXT_HDR = re.compile(r"^#+ *NEXT ACTION")

HEADER = """# LANDED ARCHIVE — finished-work history for the Ascendancy closeout loop

Append-only record of iteration LANDED blocks moved out of docs/STATE.md.
STATE.md keeps only the KEEP most recent blocks so the control file a fresh
session reads stays small; everything older lives HERE, newest-first.

GREP HERE for finished work: `grep -n 'LANDED tNAME' docs/LANDED-ARCHIVE.md`.
Blocks are verbatim copies of what was in STATE.md at rotation time — nothing
is edited, renumbered, or summarised. Rotation law: docs/TASK_CONTRACT.txt
step (c); size guard: scripts/gate.sh (STATE.md over 250 KB fails the gate).

Rotations performed (newest first):
"""


def split_blocks(text):
    """-> (pre, blocks) where blocks are verbatim slices, file order."""
    lines = text.split("\n")
    starts = [
        i
        for i, ln in enumerate(lines)
        if START.match(ln) and DATE.search(ln[:110])
    ]  # 0-based indices for slicing; printed as +1 to match grep -n
    if not starts:
        sys.exit("rotate_landed: found no LANDED blocks — refusing to rewrite")
    pre = "\n".join(lines[: starts[0]])
    blocks = []
    for k, s in enumerate(starts):
        e = starts[k + 1] if k + 1 < len(starts) else len(lines)
        blocks.append("\n".join(lines[s:e]))
    # lossless partition proof: pre + every block == original, byte for byte
    rebuilt = "\n".join([pre] + blocks)
    if rebuilt != text:
        sys.exit("rotate_landed: partition is NOT lossless — refusing to write")
    return pre, blocks, starts


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--keep", type=int, default=10)
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--note", default="tROTATE-1",
                    help="task id named in the archive rotation marker")
    ap.add_argument("--date", default="2026-12-07")
    args = ap.parse_args()

    text = open(STATE, encoding="utf-8").read()
    pre, blocks, starts = split_blocks(text)
    total = len(blocks)
    if total <= args.keep:
        print(f"nothing to rotate: {total} blocks <= keep={args.keep}")
        return

    # STATE.md's own convention is NEWEST-FIRST (verified 2026-12-07: the first
    # block is tPUSH5 2026-12-07; 8 of 189 date-order violations are all in the
    # tail, from blocks appended out of order). So the KEEP most recent are the
    # FIRST keep blocks in file order. Do NOT sort by date: sorting would
    # reorder the 8 tail stragglers, and this is a move, not a rewrite.
    # CONSEQUENCE (write-side law, docs/TASK_CONTRACT.txt step (c)): a new
    # LANDED block goes at the TOP of the block region. A session that appends
    # at the bottom would have its fresh block archived by the next rotation,
    # so guard against it rather than trust it.
    dates = [DATE.search(b).group(0) for b in blocks]
    newest = max(dates)
    if newest not in dates[: args.keep]:
        sys.exit(
            "rotate_landed: the newest block by date (%s) is NOT in the top "
            "%d blocks — the block region is not newest-first, so rotating "
            "would archive fresh work. A block was appended at the BOTTOM; "
            "move it to the top of the LANDED region first." % (newest, args.keep)
        )
    keep = blocks[: args.keep]
    move = blocks[args.keep :]

    # archive: newest-first (same order they sat in STATE.md), verbatim
    moved_text = "\n".join(move)
    if not moved_text.endswith("\n"):
        moved_text += "\n"

    existing = ""
    try:
        existing = open(ARCHIVE, encoding="utf-8").read()
    except FileNotFoundError:
        existing = HEADER

    # Newest-first invariant + VERBATIM guarantee. The archive is: a header
    # whose "Rotations performed (newest first):" list holds one marker line
    # per rotation, then ALL moved blocks contiguous, newest-first. Markers
    # MUST live in the header, never between blocks: block splitting starts a
    # block at a LANDED line, so a marker line placed between two blocks gets
    # absorbed into the PRECEDING block's text and that block is no longer
    # byte-identical to what left STATE.md (measured on rotation #2: the old
    # marker glued itself onto the tail of the last moved block and
    # verify_rotation.py failed block 10 — content preserved, verbatim broken).
    MARKER_HEAD = "Rotations performed (newest first):\n"
    marker = (f"{args.date} ({args.note}): moved {len(move)} LANDED blocks out "
              f"of STATE.md (kept the {args.keep} most recent in place).\n")
    head, sep, body = existing.partition(MARKER_HEAD)
    if not sep:
        sys.exit(f"rotate_landed: archive has no {MARKER_HEAD!r} marker — "
                 "refusing to guess where new blocks belong")
    # header keeps its marker list (lines up to the first block start); the new
    # marker is inserted at the TOP of that list, then ALL blocks follow.
    body_lines = body.split("\n")
    first_block = next((i for i, l in enumerate(body_lines)
                        if START.match(l) and DATE.search(l[:110])), None)
    if first_block is None:
        marker_list = body_lines + [marker.rstrip("\n")]
        old_blocks = ""
    else:
        # NEWEST FIRST (the header promises it). Measured 2026-12-07
        # (tABIL-USE): appending here put rotation #2's marker BELOW rotation
        # #1's, i.e. oldest-first, contradicting MARKER_HEAD. Insert at the TOP
        # of the marker list instead; markers live only in the header so this
        # cannot touch a block's bytes (verify_rotation checks blocks only).
        insert_at = 0
        while insert_at < first_block and body_lines[insert_at].strip() == "":
            insert_at += 1
        marker_list = (body_lines[:insert_at] + [marker.rstrip("\n")]
                       + body_lines[insert_at:first_block])
        old_blocks = "\n".join(body_lines[first_block:]).lstrip("\n")
    blocks_blob = "\n".join(move).rstrip("\n") + "\n"
    if old_blocks:
        blocks_blob += "\n" + old_blocks
    new_archive = head + sep + "\n".join(marker_list) + "\n\n" + blocks_blob

    pointer = (
        "\n---\n"
        "# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,\n"
        "# not in STATE.md. This file keeps only the "
        f"{args.keep} most recent LANDED blocks (rotation law:\n"
        "# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).\n"
    )
    # IDEMPOTENT POINTER (measured 2026-12-24: 43 copies of this banner had
    # accumulated across rotations). pre is EVERYTHING before the first LANDED
    # block, so it already carries every previous run's banner; the old code
    # appended a fresh one each run. Strip all existing banners from pre and
    # write exactly ONE back.
    old_pointer_re = re.compile(
        r"\n---\n# Finished-work history lives in docs/LANDED-ARCHIVE\.md;"
        r"[^\n]*\n(?:#[^\n]*\n)+")
    n_pointers = len(old_pointer_re.findall(pre))
    if n_pointers:
        pre = old_pointer_re.sub("", pre)
        print(f"pointer: collapsed {n_pointers} existing banner(s) to one")
    new_state = pre.rstrip("\n") + "\n" + pointer + "\n" + "\n".join(keep)

    # ---- lossless proof BEFORE writing: every moved block must appear
    # verbatim in the new archive, and the kept blocks verbatim in STATE.md.
    for b in move:
        probe = b.rstrip("\n")
        if probe not in new_archive:
            sys.exit("rotate_landed: a moved block is not verbatim in the "
                     "archive — refusing to write")
    for b in keep:
        if b.rstrip("\n") not in new_state:
            sys.exit("rotate_landed: a kept block is not verbatim in STATE.md")

    print(f"blocks total   : {total}")
    print(f"keeping (newest {args.keep}, top of file): start lines "
          f"{starts[0] + 1}..{starts[args.keep - 1] + 1}")
    print(f"moving         : {len(move)}  start lines "
          f"{starts[args.keep] + 1}..{starts[-1] + 1}")
    print(f"STATE.md bytes : {len(text)} -> {len(new_state)}")
    print(f"archive bytes  : {len(existing)} -> {len(new_archive)}")
    print(f"block census   : archive {len(move)} + state {len(keep)} "
          f"= {len(move) + len(keep)} (was {total})")
    if args.dry_run:
        print("DRY RUN — nothing written")
        return

    open(ARCHIVE, "w", encoding="utf-8").write(new_archive)
    open(STATE, "w", encoding="utf-8").write(new_state)
    print("WROTE", ARCHIVE, STATE)


if __name__ == "__main__":
    main()
