# _wip_tPUSH5 — 2026-12-07 (D43 push gate: public main pushed after tPLN2-6 landed)

STEERING: D43 (user order 2026-12-07): after tPLN2-6 lands, the VERY NEXT row
is the push row. tPLN2-6 landed at 84c5e1ad this morning, so this iteration =
tPUSH5. Procedure per the banked tPUSH4 law (docs/re/_wip_tPUSH4.md).

## P0 SITTING CHECK
- work/r1/playcap/live-timeline.jsonl mtime 2026-12-06 21:04 (10.93 GB),
  HEAD commit 84c5e1ad 2026-12-07 08:39. The ring is OLDER than the last
  commit => the rig is recording, not a new sitting that postdates the last
  sitting analysis. No r1_t85g_sitting.py re-run owed. [MEASURED: stat +
  git log]
- Tree clean at session start (git status --porcelain empty).

## P1 LEASE READ (never from memory)
- `git ls-remote https://weylandsmith@github.com/weylandsmith/ascendancy-rewrite.git
   refs/heads/main` -> a7f38613abfd0ef2eea7a67a2b54240b3b7378ff.
- Matches the tPUSH4 post-push record: remote never moved since 2026-12-04.
- Local tip that produced a7f3861 was 2933b7f8; `git rev-list --count
  2933b7f8..HEAD` = 37 commits to ship (D43 batch: system x6, planet x6,
  research x3, + warning fixes + commit-message law + tPLN2-6 Automate).

## P2 GATE 0 (pre-export)
- `bash scripts/gate.sh` -> "ALL CHECKS PASS (milestone=6)" GATE_EXIT=0
  (/tmp/tPUSH5_gate_head.log); `python3 scripts/ledger_audit.py` ->
  "rows=20 open=['OQ-016','OQ-019'] closed=18 / LEDGER AUDIT OK".

## P3 EXPORT #1 + THE VERIFY LEG CAUGHT A NEW CLASS (guard-census family,
##    5th occurrence overall, 1st of the MISORDERED-GUARD kind)
- Export: GITHUB_USER=weylandsmith bash scripts/publish_public.sh
  /tmp/pubpush-tpush5 -> "OK: vendor-free history, 10959 objects, 11M .git,
  tree intact" EXPORT_EXIT=0. Identity uniform
  weylandsmith@users.noreply.github.com / "Weyland Smith" (git log --all
  --format=%ae|%an | sort -u = 1 value each). 952 commits, tip
  f0ee81e. Vendor paths in `git ls-files` = 0. Keep-list intact
  (rewrite/src/game/campaign.cpp, docs/re (324 files), LICENSE, NOTICE,
  README.md).
- DATA-LESS SUITE ON THE EXPORT (the tPUSH law — gate.sh runs WITH data, so
  only the export can catch this class): cmake Debug + build -j4 exit 0, then
  `./run_tests` ABORTED (exit 134, SIGABRT) with the output truncated —
  stdout is block-buffered so the last name printed is NOT necessarily the
  aborter; re-running under `stdbuf -o0` named it.
- CULPRIT: rewrite/tests/test_bgstars_tsys2bg.cpp::bgstars_law_tsys2bg. The
  guard WAS present but placed on the line AFTER
  `ag::Campaign camp = makeCampaignForDemolish(202);` — and that shim
  (test_campaign.cpp:78) builds tables() from the vendor corpus and aborts
  without it. A guard after the call that dies is not a guard.
  [MEASURED: stdbuf -o0 run names bgstars_law_tsys2bg; the file's second test
  bgstars_cull_law_tsys2bg then aborted too once the first was fixed.]
- WHY THE DRIFT ALARM MISSED BOTH (MEASURED, not assumed): loading
  scripts/tGUARD_census.py and running its regexes against the ORIGINAL
  test_bgstars_tsys2bg.cpp gives DATA_SIG match = False, LOADER_SIG match =
  True. DATA_SIG only matches kRepo / extracted/ / data_available / a media
  extension; this file reaches the vendor corpus PURELY through the
  makeCampaignForDemolish() shim (test_campaign.cpp:78 -> tables()), so
  `if not DATA_SIG.search(src): continue` classified the whole FILE as
  non-data-reading and BOTH the old first-line check and the new order check
  skipped it. Per-test state in that original file: bgstars_law_tsys2bg
  guard-on-first-line=True (but placed AFTER the loader call -> inert),
  bgstars_cull_law_tsys2bg guard_anywhere=False (no guard at all).
  The census is also INFORMATIONAL — grep finds no tGUARD reference in
  gate.sh — so even a correct report cannot stop a regression; the export's
  data-less suite run is the only enforcement, which is why that leg exists.
- FIX (commit 0dbf7dc3): guard moved to the first statement of
  bgstars_law_tsys2bg, with the reason in a comment.
- HARNESS FIX (same commit): tGUARD_census.py gains `misordered_guards()` —
  TEST bodies that DO guard but not before their first data-loading call
  (LOADER_SIG: makeCampaign*/tables()/load[A-Z]*/DipFile/.load(/.loadFromFile().
  POSITIVE CONTROL MEASURED: run against the UNFIXED export copy it prints
  "MISORDERED GUARD test_bgstars_tsys2bg.cpp::bgstars_law_tsys2bg (line 32):
  REQUIRE_DATA() runs AFTER makeCampaignForDemolish("; against the fixed tree
  it reports 0 misordered. The 80-file unguarded backlog is unchanged
  (informational, per the banked law that only MEASURED failures get guards).
- SUITE WITH DATA (working repo, after the fix): 838 tests, 0 skipped, 0
  failed, exit 0.
- SECOND PASS HARNESSED (so this stops being one-export-per-offender):
  scripts/tPUSH5_find_dataless_aborters.py runs EVERY test name in its own
  process via the runner's t295 substring filter (838 names harvested by
  `grep -hoP '^TEST\(\K\w+'`), so a crash isolates to one name instead of
  truncating the suite. CENSUS RESULT (export /tmp/pubpush-tpush5b, 838
  names): 2 offenders —
    (1) bgstars_cull_law_tsys2bg rc=-6 SIGABRT — REAL: the file's SECOND test
        has NO guard at all and dies in makeCampaignForDemolish(). Why the
        census never listed the file: DATA_SIG matches kRepo/extracted//media
        extensions only, and this file reaches the corpus PURELY through the
        makeCampaignForDemolish shim, so it was classified non-data-reading
        and was invisible to BOTH the old check and the new order check.
        FIXED (guard added) + census classifier widened: DATA_READING =
        DATA_SIG|LOADER_SIG (80 -> 81 data-reading files; the newly-listed one
        is test_speciesportrait_t441.cpp, whose tests pass data-less and
        which stays in the informational backlog — per the banked law only
        MEASURED failures get guards).
    (2) scroll_clamp_wired_painter_tRS_SC rc=1 — FALSE POSITIVE of the census
        harness, NOT a clone defect: that pin greps "src/ui/ui.cpp" by
        RELATIVE path and gate.sh runs run_tests from the REPO ROOT; the
        census ran it from build/, so the file could not open. Harness fixed
        to default cwd=build/.. (argv[3] override), re-verified: 0 offenders.
  FINAL CENSUS ON THE SHIPPED EXPORT (/tmp/pubpush-tpush5c, repo-root cwd):
  "ran 838 tests individually; 0 non-skip non-pass".
- FIX COMMITS: 0dbf7dc3 (bgstars_law guard + misordered_guards()),
  ad7e3c42 (bgstars_cull guard + DATA_READING classifier + the per-test
  census runner). Working repo with-data suite after both: 838 tests,
  0 skipped, 0 failed, exit 0.

## P3b EXPORT #2/#3
- Export #2 /tmp/pubpush-tpush5b (after fix 1): OK, 10966 objects, 953
  commits, tip c5d0c65; data-less run still aborted (bgstars_cull_law) —
  caught FAST because the per-test census ran in one pass.
- Export #3 /tmp/pubpush-tpush5c (after both fixes): OK 10974 objects, 11M
  .git, 954 commits, tip 84af3ef. Identity uniform
  weylandsmith@users.noreply.github.com / "Weyland Smith" (1 value each).
  Vendor paths in git ls-files = 0. Keep-list intact. DATA-LESS SUITE
  (build -j4 exit 0, ./run_tests from the clone root): 838 tests, 434
  skipped, 0 FAILED, exit 0 — total identical to the with-data run (838 ==
  838; 434 skips = the guarded subset). Build warnings on the clone: 5
  (-Wsign-compare x4 in test_abandon_tpln2.cpp, -Wunused-variable
  'usedBefore' in test_automate_tpln26.cpp) — both files ship in THIS batch
  (f0ee81e); queued as the next warning-clean-up row, NOT a gate failure
  (gate.sh is green with them).

## P4 PUSH (ls-remote-READ lease, per the D42 law)
- Lease sha READ from git ls-remote (never memory): remote tip
  a7f38613abfd0ef2eea7a67a2b54240b3b7378ff — identical to the tPUSH4 post-push
  record; the remote never moved since 2026-12-04.
- set-url origin https://github.com/weylandsmith/ascendancy-rewrite.git
  BEFORE fetch (t389 trap: the export's origin is the working repo clone).
- fetch: FETCH_HEAD == the lease == merge-base(HEAD, remote) => FAST_FORWARD,
  foreign commits on remote = 0, tree deletions vs remote = 0 (95 added, 39
  modified).
- `git push --force-with-lease=main:a7f3861... origin main` ->
  "a7f3861..84af3ef  main -> main" PUSH_EXIT=0. 39 COMMITS SHIPPED (the D43
  batch: system screen x6, planet screen x6, research x3, the orbital-arms AI
  port, compile-warning fixes, the human-readable commit-message law, the
  data-less-test fixes).
- Credential: throwaway GIT_ASKPASS helper /tmp/tpush5_askpass.sh reading
  ~/.config/gh-pub-token (mode 600) — the token never appeared in argv, the
  URL, or git config. Helper DELETED, verified absent (ls: No such file).
- POST-PUSH `git ls-remote origin refs/heads/main` ==
  84af3effb23eba96d0d1219a0453520098c3b6ed == export tip: LS_REMOTE_MATCHES.

## P5 FRESH-CLONE VERIFY (from GitHub, not the export dir)
- `git clone https://github.com/weylandsmith/ascendancy-rewrite.git
  /tmp/tpush5_clone`: tip 84af3ef (matches), 954 commits, vendor paths in
  git ls-files = 0, `diff -rq` vs the export tree = EMPTY.
- Stranger simulation on the clone: cmake Debug + build -j4 exit 0;
  ./run_tests 838 tests / 434 skipped / 0 failed, exit 0. A fresh clone of
  public main builds and passes today, with no vendor data present.
- Both fix commits are IN the pushed history (c5d0c65, ad7e3c42) and the
  shipped scripts/tGUARD_census.py + tPUSH5_find_dataless_aborters.py are the
  fixed copies.

## P6 FINAL GATE / LEDGER
- bash scripts/gate.sh -> "ALL CHECKS PASS (milestone=6)" GATE_EXIT=0.
- python3 scripts/ledger_audit.py -> rows=20 open=['OQ-016','OQ-019']
  closed=18, LEDGER AUDIT OK.

## LEDGER
- NO OQ row closed (strict-close: a push ships code, it measures nothing).
  open=[OQ-016, OQ-019] unchanged; the D43 group rows (OQ-SYSSCR, OQ-PLNSCR,
  OQ-RESEARCH) stay OPEN on their named seams exactly as before the push.

