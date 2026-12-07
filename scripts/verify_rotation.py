#!/usr/bin/env python3
"""verify_rotation.py — proves a STATE.md/LANDED-ARCHIVE.md split lost nothing.

INVARIANT (multiset conservation, rotation-count independent): every LANDED
block that existed in the pre-rotation STATE.md copy must still exist,
byte-identical (modulo trailing newlines), in EITHER docs/STATE.md OR
docs/LANDED-ARCHIVE.md — exactly once across the two files. Blocks newly added
to STATE.md after the copy are allowed and are not counted as losses.

Why multiset and not positional: after more than one rotation the archive
contains blocks from several rotations, so "re-assemble the pre-copy by
concatenating STATE.md blocks then archive blocks" is simply the wrong model
(it was the first version of this tool's bug — it compared pre-copy block 10
against an archive block that had a marker line absorbed into its tail, and
reported a count mismatch of 191 vs 11).

Also checks: no block appears in BOTH files, and no block appears twice.

Usage: python3 scripts/verify_rotation.py <pre-rotate-STATE.md> [state] [archive]
Exit 0 = VERIFIED ROTATION OK.
"""
import collections
import re
import sys

START = re.compile(r"^(?:#{2,4} )?LANDED\b")
DATE = re.compile(r"20\d\d-\d\d-\d\d")


def blocks(path):
    lines = open(path, encoding="utf-8").read().split("\n")
    st = [i for i, l in enumerate(lines) if START.match(l) and DATE.search(l[:110])]
    out = []
    for k, s in enumerate(st):
        e = st[k + 1] if k + 1 < len(st) else len(lines)
        out.append("\n".join(lines[s:e]).rstrip("\n"))
    return out, [s + 1 for s in st]


def main():
    pre = sys.argv[1] if len(sys.argv) > 1 else "/tmp/STATE.md.pre-rotate"
    state = sys.argv[2] if len(sys.argv) > 2 else "docs/STATE.md"
    arc = sys.argv[3] if len(sys.argv) > 3 else "docs/LANDED-ARCHIVE.md"

    ob, _ = blocks(pre)
    nb, nlines = blocks(state)
    ab, _ = blocks(arc)
    print(f"pre-rotation blocks : {len(ob)}  ({pre})")
    print(f"STATE.md blocks     : {len(nb)}  ({state})")
    print(f"archive blocks      : {len(ab)}  ({arc})")

    bad = 0
    pre_c = collections.Counter(ob)
    now_c = collections.Counter(nb + ab)

    lost = (pre_c - now_c)
    if lost:
        bad += 1
        print(f"FAIL: {sum(lost.values())} pre-rotation block(s) are GONE:")
        for b in list(lost)[:3]:
            print(f"  LOST: {b[:120]!r}")
    both = set(nb) & set(ab)
    if both:
        bad += 1
        print(f"FAIL: {len(both)} block(s) present in BOTH files "
              f"(a move must remove): {list(both)[0][:100]!r}")
    dupes = {b: c for b, c in now_c.items() if c > 1}
    if dupes:
        bad += 1
        print(f"FAIL: {len(dupes)} block(s) duplicated across the two files: "
              f"{list(dupes)[0][:100]!r}")
    # verbatim check: a moved block must not have anything glued onto its tail
    # (the marker-absorption bug class). Compare against the archive's blocks
    # only for those pre-blocks that are no longer in STATE.md.
    state_set = set(nb)
    moved = [b for b in ob if b not in state_set]
    arc_set = set(ab)
    not_verbatim = [b for b in moved if b not in arc_set]
    if not_verbatim:
        bad += 1
        print(f"FAIL: {len(not_verbatim)} moved block(s) are in the archive but "
              f"NOT byte-verbatim (something was glued onto them): "
              f"{not_verbatim[0][:100]!r}")
    if nb:
        print(f"kept in STATE.md    : lines {nlines[0]}..{nlines[-1]} "
              f"(newest first: {nb[0].splitlines()[0][:60]!r})")
    print(f"moved+verbatim      : {len(moved)}/{len(moved)} checked against archive")
    if bad == 0:
        print("VERIFIED ROTATION OK")
        return 0
    print(f"VERIFY ROTATION FAIL ({bad})")
    return 1


if __name__ == "__main__":
    sys.exit(main())
