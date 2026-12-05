# _wip_tPUSH4 — 2026-12-04 (D42 push gate: public main pushed after tSYSSCR-23 landed)

STEERING: D42 (user order): "push public main to HEAD as soon as tSYSSCR-23
lands ... 65 local commits are unpushed since e090de4; user is playtesting
stale builds." tSYSSCR-23 landed at HEAD d343961f this session's start
(tree clean, gate green from the prior iteration), so this iteration = tPUSH.

## P0 SITTING CHECK
- work/r1/playcap/live-timeline.jsonl growing (10.536 GB, mtime now) = the
  REVIVED rig (pid 2836775 per D42) recording idle-at-title, NOT a new
  sitting: ring banked save-bank-20261204 parses parsed=20/20 max_turn=1086
  (scripts/t368_ring_turn.py) — identical turn to the 2026-11-26 sitting.
  No r1_t85g_sitting.py re-run owed.

## P1 GATE 0 (pre-export, HEAD d343961f)
- bash scripts/gate.sh -> /tmp/tPUSH4_gate_head.log "ALL CHECKS PASS
  (milestone=6)" GATE_EXIT=0; ledger_audit OK; ledger_index_check OK
  (20 rows, open=[OQ-016, OQ-019]).

## P2 EXPORT #1 + THE VERIFY LEG CAUGHT A REAL RED (guard-census class, 4th occurrence)
- Export: GITHUB_USER=weylandsmith bash scripts/publish_public.sh
  /tmp/pubpush-tpush3 -> "OK: vendor-free history, 9600-ish objects, 9.6M
  .git, tree intact"; identity uniform weylandsmith@users.noreply.github.com
  (git log --all --format=%ae | sort -u = 1 value); vendor-object gate 0;
  keep-list intact. 914 commits.
- DATA-LESS SUITE ON THE EXPORT (the tPUSH law — gate.sh runs WITH data, so
  only the export run can catch this class): cmake Debug + build -j4 exit 0,
  run_tests = 767 tests, 381 skipped, 2 FAILED:
    pip_glyph_shipicon_rec0_tsysscr9j   (test_shippip_tsysscr9j.cpp:71)
    flag_rec_t17_raceflag_domain_tsysscr9j (:105)
  Both bodies load extracted/ascend01/data/{shipicon,raceflag}.shp with NO
  REQUIRE_DATA() — added by tSYSSCR-9j AFTER the tPUSH guard pass (2026-11-29),
  exactly the drift class scripts/tGUARD_census.py warns about (census reports
  74 unguarded files; per the banked law only the MEASURED failures get
  guards — blanket guarding would skip ~300 data-less-passing tests).

## P3 FIX + RE-EXPORT (commit 2933b7f8)
- FIX: REQUIRE_DATA() as first statement in exactly the 2 measured-failing
  bodies (rewrite/tests/test_shippip_tsysscr9j.cpp). Working repo with-data
  suite after fix: 767/0/0.
- Re-export /tmp/pubpush-tpush4: "OK: vendor-free history, 10480 objects,
  9.9M .git, tree intact"; identity uniform; 915 commits (tip 2933b7f8 ->
  export a7f3861).
- EXPORT VERIFY: cmake Debug + build exit 0; DATA-LESS run_tests
  767 tests / 383 skipped / 0 failed. TOTAL IDENTICAL with-data vs data-less
  (767 == 767; 383 skips = the guarded subset) — the guard-integrity check.

## P4 PUSH (ls-remote-READ lease, per the D42 law)
- Lease sha READ from git ls-remote (never memory): remote tip
  e090de4f7616054c88bf07875264afc165b82af5 — matches the tPUSH (2026-11-29)
  post-push record; remote never moved.
- set-url origin https://github.com/weylandsmith/ascendancy-rewrite.git
  BEFORE fetch (t389 trap: the export's origin is the working repo);
  fetch OK; merge-base(origin/main, HEAD) == e090de4 -> FAST_FORWARD_OK
  (no divergence this round — the privacy rewrite predates e090de4);
  foreign commits on remote = 0; tree deletions vs remote = 0.
- git push --force-with-lease=main:e090de4f... origin main ->
  "e090de4..a7f3861  main -> main" PUSH_EXIT=0 (69 commits shipped).
- POST-PUSH ls-remote origin main == a7f38613abfd0ef2eea7a67a2b54240b3b7378ff
  == export tip: LS_REMOTE_MATCHES.
- Askpass /tmp/tpush4_askpass.sh (token from ~/.config/gh-pub-token, token
  never in argv/url/config) DELETED, verified absent.

## P5 FRESH-CLONE VERIFY (from GitHub, not the export dir)
- git clone https://github.com/weylandsmith/ascendancy-rewrite.git
  /tmp/tpush4_clone: tip a7f3861 (matches), 915 commits, vendor paths in
  git ls-files = 0, tree diff vs export = empty (diff -rq clean).
- Stranger simulation on the clone: cmake Debug + build exit 0, run_tests
  767 tests / 383 skipped / 0 failed, exit 0. A fresh clone of public main
  builds and passes today.

## LEDGER
- NO OQ row closed (strict-close: a push ships no measurement;
  open=[OQ-016, OQ-019] unchanged). The guard fix ships code (2 test guards)
  but moves no ledger row.
