# tROTATE-1 — STATE.md control-file rotation (steering 2026-12-07)

Steering order (USER, 2026-12-07) for the session after the tPUSH-D43 push row:
STEP 0 verify the push landed; STEP 1 rotate STATE.md; STEP 2 restore the real
queue into NEXT ACTION. This file is the working account. Zero game/ changes,
zero capture, offline file work only.

## W0 — STEP 0: THE D43 PUSH LANDED (measured, 2026-12-07)

The steering note suspected tPUSH-D43/D43 had died mid-flight because
`git ls-remote ... refs/heads/main` returns `84af3effb23eba96d0d1219a0453520098c3b6ed`
while local HEAD is `17ad2c70c3e05395aaa03ecfc385af58303f6117`. **That
comparison is the wrong test and the alarm is a false positive.**

MEASURED (this session, live):
- `git fetch https://github.com/weylandsmith/ascendancy-rewrite.git main` ->
  FETCH_HEAD `84af3eff...`, **954 commits**, tree
  `f92f0620788bd5d6a68df03bb476ad3e94c8ab49`.
- The last export `/tmp/pubpush-tpush5c` tip is **also** `84af3eff...` with the
  **same tree** `f92f0620...` and the same 954 commits.
- Remote tip commit subject == local `ad7e3c42` subject ("Adds a per-test runner
  that finds every test which dies without the game data").

WHY THE SHAS CANNOT MATCH BY CONSTRUCTION: `scripts/publish_public.sh` runs
`git filter-branch` three times (index-filter strips vendor paths, tree-filter
scrubs the ISP tokens, msg-filter scrubs commit messages) and rewrites
author/committer identity to `Weyland Smith <weylandsmith@users.noreply.github.com>`.
Every rewritten commit gets a new SHA, so public main's SHA is a commit in a
DIFFERENT history from the private repo. The correct equivalence test is
**tree equality + commit count + subject match**, never SHA equality against
local HEAD. (STATE.md's tPUSH5 block already recorded the post-push equality as
"ls-remote == export tip", which is the right comparison — the steering note
compared it against local HEAD instead.)

LOCAL HEAD IS ONE COMMIT AHEAD BY DESIGN: `17ad2c70` touches only
`docs/STATE.md` + `docs/re/_wip_tPUSH5.md` (285 insertions) — the push row's own
bookkeeping, written AFTER the export was cut. Same pattern as tPUSH4 (which
pushed 69 commits and left its own LANDED docs behind). Nothing to push.

**STEP 0 RESULT: no push owed. Proceeded to STEP 1 (rotation).**

## W1 — the measured shape of docs/STATE.md (before touching it)

- 925,029 chars / 13,539 lines. Header+ledger+in-hand = bytes 0..16,643
  (lines 1-234, includes the `## LEDGER` fast index at 19-196 which the
  rotation MUST NOT touch — `scripts/ledger_index_check.py` parses it).
- `## NEXT ACTION (exactly one)` at line 235.
- LANDED block starts: **190** by `(## |### |#### )?LANDED ` + a date in the
  first 110 chars. Naive counting is wrong two ways: 109 lines start `## LANDED`
  and 88 start bare `LANDED ` (the bare form is the dominant one!), and 8 lines
  that merely BEGIN with the word "LANDED" are wrapped paragraph continuations
  (3266, 3269, 3305, 9011, 9024, 9064, 9168, 10437) not block starts — they were
  excluded by the date test, which is what makes 109+88-8 = 189 != 190 (one
  start carries 3-4 hashes). Any future rotation must classify with the
  date test, not by heading level.
- The pile the steering describes is real but its size is mostly the LANDED
  blocks, not the NEXT prose: bytes from the first LANDED block (line 295) to
  EOF = **904,183** of the 925,029; the region between the NEXT header and the
  first LANDED block is only 4,203 bytes (one live NEXT row + one
  "--- preserved queue (do not lose" tail at line 271). So (b) the LANDED pile
  is the whole problem and (a) the nested-queue pile is now small — one nesting
  level, because tPUSH5 collapsed the old queue.
- Blocks are newest-first by position with some interleaving (e.g. line 877
  `LANDED by 2026-12-06` sits among 12-05 blocks), so the rotation keeps the
  **10 most recent by position**, which is the file's own convention, and moves
  the remainder in file order (already newest-first).

## W2 — consumers of STATE.md (checked before the move)

- `scripts/loop_one_task.sh:71` — the scheduler extractor
  `awk '/^#+ *NEXT ACTION/{f=1;next} f&&NF{print;exit}'`: reads only the first
  non-blank line after the header, so it is immune as long as the header and its
  live NEXT row survive intact.
- `scripts/gate.sh` — line 99 (`-s` existence), line 114 (`milestone:` key).
  Neither reads LANDED blocks.
- `scripts/ledger_index_check.py` — parses only the `ledger:` block (two-space
  keys, four-space `- "OQ-` entries). Untouched by this move.
- No script parses LANDED blocks at all (grep `LANDED` in scripts/ hits only two
  prose comments: gate.sh:800, r1_idle_probe.py:373). So moving them breaks
  nothing mechanical; only humans grep them, hence the pointer line.

## W3 — the rotation executed (2026-12-07)

Tooling (new, both hand-authored):
- `scripts/rotate_landed.py --keep 10 [--dry-run]` — moves LANDED blocks older
  than the 10 most recent from STATE.md into docs/LANDED-ARCHIVE.md. Safety
  properties, each enforced in code:
  * block-start law = `^(#{2,4} )?LANDED\b` AND a `2026-MM-DD` date in the
    first 110 chars (the date test is load-bearing — 8 lines begin with the
    word "LANDED" as wrapped paragraph continuations, not block starts);
  * lossless partition proof BEFORE any write (pre + all blocks == original
    bytes);
  * verbatim proof after assembly (every moved block appears byte-identical in
    the new archive, every kept block in the new STATE.md); refuses to write
    otherwise;
  * newest-first guard: refuses to rotate if the newest block by date is not
    in the kept top-N (catches a session that appended its LANDED block at the
    BOTTOM — the rotation keeps the top N because STATE.md's own order is
    newest-first, so a bottom-append would archive fresh work);
  * archive insertion point is the "Rotations performed (newest first):"
    marker, so rotation #2's blocks land ABOVE rotation #1's body (tested on a
    throwaway copy: 12 blocks -> 10 kept + 2 archived, archive 180 -> 182,
    markers stacked newest-first).
- `scripts/verify_rotation.py <pre-copy>` — independent re-check: re-splits
  both files, re-assembles pre-order (kept + archived), compares block by
  block, and detects duplicates across the two files. Exit 0 = lossless.

MEASURED RESULT (the actual rotation, pre-copy /tmp/STATE.md.pre-rotate):
  blocks total 190 = 10 kept (STATE.md lines 304..702, newest tPUSH5
  2026-12-07) + 180 archived (newest tSYS2-BG 2026-12-06).
  STATE.md 925,029 -> 51,778 bytes (-94.4%). Archive 0 -> 878,805 bytes.
  verify_rotation.py: VERIFY ROTATION OK (block-by-byte identical, no dupes).
  Scheduler extractor unchanged and still correct:
  `awk '/^#+ *NEXT ACTION/{f=1;next} f&&NF{print;exit}'` -> "NEXT
  tWARN-PUSH5 ...", field 2 = `tWARN-PUSH5`.

NEXT ACTION region rewritten (STEP 2 of the steer): the live task row is
untouched content-wise (tWARN-PUSH5 stays the assignment — a user-reported
public-build defect outranks census work), the nested "--- preserved queue (do
not lose" pile is DELETED and replaced by a FLAT `## QUEUE` section with the
three surviving rows (SEAM G3, tSYS2-BG BG-2/BG-3, OQ-PLNSCR seams) plus a
CLOSED-DO-NOT-RE-RUN line for tADJ-AI-ONSET; tADJ-AI-ONSET confirmed absent
from docs/REFUTED-ROUTES.md (grep count 0) so it is kept as a queue-header
warning, not a refuted route. Ledger untouched: open=[OQ-016,OQ-019],
closed=18 (LEDGER AUDIT OK) — a control-file rotation measures nothing, so no
OQ row moves (strict-close).

Guard added to scripts/gate.sh section 3b: STATE.md > 256,000 bytes -> gate
FAILS naming rotate_landed.py; AND docs/LANDED-ARCHIVE.md missing/empty -> gate
FAILS (the rotation's one unrecoverable failure mode is deleting instead of
moving). TASK_CONTRACT.txt step (c) now carries the rotation law: LANDED blocks
append to the TOP of the block region, archive gets everything past the 10
most recent, queue stays flat, superseded queue text is deleted not nested.

STEP 0 RESULT (push verification — the steering note's alarm was a false
positive): remote main 84af3ef != local HEAD 17ad2c70 BY CONSTRUCTION, because
publish_public.sh filter-branch-rewrites every commit (vendor strip + privacy
scrub + identity rewrite), so public SHAs can never equal private SHAs. The
correct test is TREE EQUALITY: fetched FETCH_HEAD tree f92f0620788bd5d6a68df03bb476ad3e94c8ab49
== /tmp/pubpush-tpush5c tip tree f92f0620..., both 954 commits, remote tip
subject == local ad7e3c42 subject. Local HEAD is one docs-only commit ahead
(the push row's own bookkeeping, written after the export was cut — same
pattern as tPUSH4). NO PUSH WAS OWED. Law banked here: never compare
ls-remote SHA against local HEAD for this repo.

## W4 — three bugs in my own rotation tooling, all caught by its own checks

The rotation tooling was wrong three times before it was right, and each catch
is worth keeping because the same mistake re-appears the next time someone
rotates a control file:

(3a) KEEP-SIDE INVERSION (caught by `--dry-run` before any write). First draft
did `move = blocks[:N]; keep = blocks[N:]`, i.e. it archived the 10 NEWEST
blocks and kept the 10 OLDEST. STATE.md's block region is NEWEST-FIRST (block 1
was tPUSH5 2026-12-07), so the kept set is the TOP N. The dry run printed
"keeping: start lines 13234.." which is 2026-11-04 work — that is how the bug
was visible without executing it. The script now refuses to sort by date:
8 of 189 blocks are out of date order in the tail (appended out of order
historically), and sorting would REORDER them, which is a rewrite, not a move.

(3b) MARKER ABSORPTION (caught by the verifier on the second rotation — a TRUE
positive). The first archive layout interleaved a "ROTATION <date>: moved N
blocks" marker line between each rotation's block group. Block splitting starts
a block at any line matching ^(#{2,4} )?LANDED\b carrying a date, so every
non-block line between two blocks belongs to the PRECEDING block: rotation #1's
marker got absorbed into the tail of rotation #0's last moved block. No content
was lost, but the verbatim guarantee broke (verify reported "block 10 differs"
with a 3-line diff that was exactly the marker). FIX: all marker lines live in
the archive HEADER, above the first block, and the header text now says so.
docs/LANDED-ARCHIVE.md was rebuilt byte-verbatim from /tmp/STATE.md.pre-rotate
with scripts/rebuild_archive.py; re-checked: 181 blocks, 0 containing marker
text, conservation OK.

(3c) THE VERIFIER'S MODEL WAS WRONG (also caught by running it twice). v1
assumed exactly one rotation and tried to re-assemble the pre-copy by
concatenating STATE.md blocks then archive blocks — after rotation #2 that is
meaningless (it reported 191 archive+state blocks vs 11 pre-copy blocks and
"FAIL: block count changed"). The rotation-count-independent invariant is
MULTISET CONSERVATION: every pre-copy block survives byte-identically in
exactly ONE of the two files, nothing in both, nothing duplicated, plus a
separate verbatim check for moved blocks (the 3b bug class). v2 prints
VERIFIED ROTATION OK: 190 pre-copy blocks, 10 in STATE.md, 181 in the archive,
181/181 moved blocks byte-verbatim.

LESSON (general, for any file-rewriting tool written here): a "move text
between files" tool must (i) dry-run print WHICH side it is keeping before it
writes, (ii) never insert its own bookkeeping lines inside the region it later
re-parses, and (iii) verify with an invariant that stays true after the tool
runs twice, because it will run again.
