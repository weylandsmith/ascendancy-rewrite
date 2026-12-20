# tPUSH8 — public push for playtest-9 + ruling-page batch (2026-12-19)

Assignment: docs/STATE.md NEXT ACTION (2026-12-19). Two player-visible features
landed since the last public push — the save WRITER (tSHIPYARD-5-SAVE, working
commit e809290d) and the zero-switch launch (tLAUNCH-0ARGS, working commit
55db6629) — are exactly what the 2026-12-19 ruling told the playtester was
MISSING from push 7 (DECISIONS.md APPLIED block: "the SAVE WRITER and the
zero-switch launch are NOT in this push ... expect the save screen's row-click
to still refuse"). A playtest ask against 83771ca is therefore meaningless
until these ship. Steps: (1) publish main, (2) rebuild the ruling page with
three rows (playtest-9 feedback ask, OQ-019+OQ-016 in plain wording per the
user's own instruction, D47 launch-layout confirmation).

## F1 — THE PUSH TOKEN IS LIVE (MEASURED before touching anything)

  * `curl -H "Authorization: Bearer *** ~/.config/gh-pub-token)`
    https://api.github.com/rate_limit` -> **HTTP 200** (the tPUSH7
    disambiguation probe: 200 = token live, 401 = dead token).
  * `GIT_ASKPASS=<helper> git ls-remote
    https://github.com/weylandsmith/ascendancy-rewrite.git refs/heads/main`
    -> `83771cabfce943d5834caff31394dc48a3f94006 refs/heads/main`, exit 0.
    The helper answers the USERNAME prompt with `x-access-token` and the
    PASSWORD prompt with the token file (tPUSH6 P4b pitfall: answering the
    username prompt with the token itself yields the same 401 as a dead token).
  * Remote tip 83771ca is the tPUSH7 export tip; working HEAD 55db6629 is 3
    commits past the tPUSH7 working head 1a131c48
    (`git rev-list --count 1a131c48..HEAD` = 3: 6373de6a push docs, e809290d
    save writer, 55db6629 zero-switch launch), and `git merge-base
    --is-ancestor 1a131c48 HEAD` = TRUE, so the export lineage should again be
    a clean fast-forward. Delta measured EXPORT-side before pushing (tPUSH6 P1
    law: measure push deltas in the export, never in the working repo).

## F2 — FIRST EXPORT CLEAN; THE FROM-SCRATCH BUILD CAUGHT TWO WARNING CLASSES
## (tPUSH7 F3 LESSON REPEATS: the export build is the ONLY warning oracle)

  * `GITHUB_USER=weylandsmith bash scripts/publish_public.sh /tmp/pubpush-tpush8`
    exit 0 ("OK: vendor-free history, 13217 objects, tree intact", log
    /tmp/tpush8_export.log). Export tip 870cde8; `merge-base --is-ancestor
    83771ca 870cde8` TRUE in the export -> fast-forward, delta 3.
  * WARNING ORACLE NOTE: tPUSH7's "0 warnings" build was the DEFAULT build
    type; this iteration built `-DCMAKE_BUILD_TYPE=Release` (the superset —
    -O2 enables -Wmaybe-uninitialized which the default build does not) and
    found 35 warning lines where the default build finds 23. BOTH classes
    were real:
      - 23 x -Wmisleading-indentation in rewrite/src/game/camsave.cpp (NEW
        with the tSHIPYARD-5 save writer, working commit e809290d): the reader
        lines `if (!in.u32(u)) return false; c.cfg_.seed = u;` read as if the
        store were guarded. FIX (working commit 10e88e2a): split each onto two
        lines at the SAME indent — semantics unchanged, working-repo suite
        1068/0 before and after.
      - 12 x -Wmaybe-uninitialized in tests/test_hoverselect_tpf10.cpp:124
        (predates push7 — `git merge-base --is-ancestor 4b72b31 83771ca` TRUE;
        invisible until someone builds Release): ringMean only writes out[] on
        success and CHECK doesn't short-circuit the later reads. FIX: zero-init
        the four triples. Same commit 10e88e2a + CHANGELOG line.
  * BANK: the pre-push build must be `-DCMAKE_BUILD_TYPE=Release` (or
    -Wall's O2 superset), not the default type — tPUSH7's clean bill was
    measured under the weaker oracle.

## F3 — DATA-LESS SUITE: 5 NEW ABORTERS (tPUSH7 P2 class, 8th occurrence)

  * `./build/run_tests` on the fresh data-less export SIGABRTed mid-run
    (rc 134). Census scripts/tPUSH5_find_dataless_aborters.py over all 1068
    names: "ran 1068 tests individually; 5 non-skip non-pass" — ALL FIVE are
    the camsave_*_tshipyard5 tests added with the save writer: their fixture
    `saveTables()` std::abort()s when extracted/ascend00 is absent and the
    TESTs lacked REQUIRE_DATA(). FIX (working commit fe833659): REQUIRE_DATA()
    as first statement in all five (the tPUSH7 fix shape).
  * VERIFIED IN THE EXPORT (the only place the data-less condition exists):
    after the fix, `./rewrite/build/run_tests` exit 0 — "1068 tests, 537
    skipped, 0 failed"; targeted `run_tests camsave` -> "5 tests, 5 skipped".
    With data present (working repo): "5 tests, 0 skipped, 0 failed" — the
    guard cannot masquerade as a pass.
  * LESSON (re-banked, it is now 2 iterations running): any NEW test file that
    loads vendor tables needs REQUIRE_DATA() in EVERY TEST whose path touches
    the fixture, and the check only bites in the export build — gate.sh runs
    WITH data and never sees it.

## F4 — PUSH LANDED (MEASURED, lease read LIVE)

Final export at working head fe833659 = /tmp/pubpush-tpush8c tip 262b399
("A clone without the game data skips the save round-trip tests"); export
gates all pass ("OK: vendor-free history, 13226 objects, 15M .git, tree
intact"), identity ONE line (Weyland Smith <weylandsmith@users.noreply.
github.com>), vendor paths in ls-files = 0.
Lease read LIVE immediately before pushing:
  git ls-remote ... refs/heads/main -> 83771cabfce943d5834caff31394dc48a3f94006
  merge-base --is-ancestor 83771ca HEAD -> TRUE (fast-forward, delta 5)
  GIT_ASKPASS=<throwaway helper> git push --force-with-lease=refs/heads/main:
      83771ca... -> "83771ca..262b399  HEAD -> main", exit 0. Helper deleted
  after (tPUSH6 P4 mechanics: helper answers USERNAME with x-access-token,
  PASSWORD with the token file).
EXPORT VERIFICATION at the final tip (Release build = the superset oracle,
see F2): from-scratch cmake -DCMAKE_BUILD_TYPE=Release BUILD_EXIT=0
WARNINGS=0; data-less suite `./rewrite/build/run_tests` SUITE_EXIT=0
"1068 tests, 537 skipped, 0 failed".
POST-PUSH VERIFICATION (fresh clone /tmp/tpush8-clone, the playtester's exact
entry point): tip 262b399 == pushed sha; vendor-path count 0; identity one
line; ZERO hits for the ISP/identity scrub patterns outside .git; README
build (`cmake -S rewrite -B build` + build -j) EXIT 0 ZERO warnings;
run_tests exit 0 "1068 tests, 537 skipped, 0 failed". A visitor cloning right
now gets a clean build and a green suite with no vendor data present.

## F5 — RULING PAGE REBUILT (three rows, nothing pre-checked)

scripts/tP9_ruling_page.py writes work/r1/d1page/index.html (previous sheet
preserved as index-d18r.html); the already-running server on :8613 serves it
with no restart (verified: GET / returns the new title + all three row
headings + the clone snippet). Rows: (1) playtest-9 feedback ask against
262b399 with the zero-option run instructions (data dir + Alt-S saves — the
two features the 2026-12-19 sheet said were missing ARE now shipped);
(2) OQ-019 + OQ-016 in the user-approved plain wording (per-ship hull+gizmo
designs vs one-shared-fleet; last per-turn economy numbers needing a live
DOSBox capture); (3) D47 confirmation ./savegames/ vs launch-folder. POST
round-trip VERIFIED against a SCRATCH DECISIONS file (D11_DECISIONS_FILE
=/tmp/tp9_decisions_test.md on port 8619: "Ruling recorded" + correct USER:
lines written; scratch file deleted) — the real docs/DECISIONS.md was NOT
touched by the self-test. grep 'checked' over the served page = 1 hit, the
JS selector only: nothing pre-checked (tADJ discipline held).

## F6 — RIG STATUS OBSERVED (not acted on — one task per iteration)

scripts/r1_game_health.py 2026-12-19 19:05: "UNHEALTHY | G:DEATH(pid
3906220 gone...); F:FEED-STALE(newest slot 51.sav 382136s old)" — the rig
TL-expired ~2026-12-15 (same documented cause as every prior death,
r1_playcap_vnc.sh TL guard). D42 (DECISIONS.md 2026-12-04) makes revival a
STANDING user order executable without a fresh ask: bank ring -> confirm no
human VNC client -> TERM recorded pid -> r1_playcap_vnc.sh start -> health
check must show the NEW expiry. The BLOCKED.md "STAY DOWN" default text is
superseded by D42.
