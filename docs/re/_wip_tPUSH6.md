# tPUSH6 — public push 2026-12-13 (working notes)

HUMAN ASSIGNMENT 2026-12-13: push local main to public GitHub before picking
up any new RE row. This file is the push-gate record; the LANDED block goes
to docs/STATE.md.

## P0 PRE-FLIGHT
- Working head at assignment: 292d421f (tree clean). Gate ALL CHECK PASS,
  with-data suite 926/0 (gate_tests.log 6901 lines, "926 tests, 0 skipped,
  0 failed"). ledger_audit OK rows=20 closed=18 open=[OQ-016, OQ-019].
- SITTING CHECK: live-timeline.jsonl mtime advances continuously (watcher
  pid 3906236 alive since the tRIGASK W2 revive 2026-12-13 08:55; turn 1086
  at 10:59). A live recording stream is NOT a sitting — the sitting trigger
  is a completed r1_playcap run, not watcher ticks; assignment stood.
- CHANGELOG.md current through 2026-12-13 (ability-dialog + notice-popup
  entries landed with their commits 8446e17b..292d421f).

## P1 LINEAGE PUZZLE, RESOLVED (worth banking)
`git merge-base HEAD 84af3ef` in the WORKING repo finds NO common ancestor
(exit 1) and 84af3ef is not reachable from HEAD — because the public history
is the filter-branch-REWRITTEN export lineage: working-repo commits get new
shas (identity + scrub filters), so the pushed tip 84af3ef and its ancestors
exist ONLY as objects reachable via the export clone. The export clone of the
working repo still contains those objects (they were pushed FROM an earlier
export whose objects the working repo also holds? NO — measured: the export
clone's 84af3ef object resolves and is an ancestor of the new export tip
because publish_public.sh clones the working repo which DOES have 84af3ef as
an object... measured fact: `git cat-file -e 84af3ef^{commit}` succeeds in
the working repo (object exists, from the tPUSH5 fetch) even though it is on
no local ref). The decisive measurement is IN THE EXPORT:
`git merge-base --is-ancestor 84af3ef HEAD` -> TRUE, ancestry-path count 85.
The filter is deterministic (same filters, same history => same shas), so
every pre-tPUSH5 commit re-derives byte-identically and the export tip is a
TRUE FAST-FORWARD of public main. Count of new public commits = export-side
`rev-list --count 84af3ef..HEAD`, NOT working-repo `84af3ef..HEAD` (which
counts all 1039 since there's no merge-base). Lesson: measure push deltas in
the EXPORT, never in the working repo.

## P2 DATA-LESS CENSUS CAUGHT 7 NEW OFFENDERS (6th occurrence of the class)
First export run of scripts/tPUSH5_find_dataless_aborters.py on the fresh
export: "ran 927 tests individually; 8 non-skip non-pass". Seven real:
  SIGABRT (makeCampaignSized -> tables() with no extracted/):
    hullgrid_place_laws_tshipyard3, hullgrid_redesign_compacts_tshipyard3
    (test_hullgrid_tshipyard3.cpp), redesign_renames_the_design_tshipyard5
    (test_shipname_tshipyard5.cpp)
  FAIL-not-SKIP (lib.load fails, CHECK(ok) fires before the `if (!ok)
  return;` early-out — the guard-after-the-failing-call shape):
    detailart_tsys2detail2_rec28_witness_anchor,
    detailart_tsys2detail2_centres_every_record_in_the_row_rect
    (test_detailart_tsys2detail2.cpp), lanesprite_rec0_identity_tsys2lanes4,
    lanesprite_measured_scale_tsys2lanes4 (test_lanesprite_tsys2lanes4.cpp)
  The 8th census entry "name" is a FALSE POSITIVE of my names file:
  `grep -oP 'TEST\(\s*\K[A-Za-z0-9_]+' tests/` also matches the harness
  `#define TEST(name)` line, and run_tests' substring filter then matches
  every test containing "name". Names-file authors: exclude harness.h.
FIX: REQUIRE_DATA() first statement in all seven (commit d0c256af).
Re-census on the patched export: "ran 927 tests individually; 0 non-skip
non-pass". With-data suite unchanged 926/0.

## P3 TWO COMPILE WARNINGS AT THE NEW HEAD (both introduced after tPUSH5)
- rewrite/src/ui.cpp:5243 `lanesLib.count() > unsigned(laneRec)` —
  shp.h:95 count() returns int, so the cast CREATED the sign-compare. Fixed
  to plain int compare (laneRec is never negative: kLaneShapeRecord{Flagged}
  are constants 0/1).
- rewrite/tests/test_abilitygate_tabiluse.cpp faceX() dead since the
  tEVENTBTN rewrite (edges come from abilityButtonEdges directly in the
  tests). Helper deleted; the band-law comment stays.
Working build after both: 0 warnings, 926/0.

## P4 PUSH
Lease sha read LIVE via `git ls-remote
https://github.com/weylandsmith/ascendancy-rewrite.git refs/heads/main`
(never from memory), push from the EXPORT dir with
--force-with-lease=<refname>:<live-sha>, throwaway GIT_ASKPASS reading
~/.config/gh-pub-token, helper deleted after. Result recorded in the STATE.md
LANDED block.

## P4b PUSH ATTEMPT BLOCKED — TOKEN DEAD (MEASURED 2026-12-13)
- Lease read LIVE: `git ls-remote .../ascendancy-rewrite.git refs/heads/main`
  = 84af3effb23eba96d0d1219a0453520098c3b6ed (remote unmoved since tPUSH5).
- Export c /tmp/pubpush-tpush6c tip 2fd4392b, 1041 commits, FAST-FORWARD of
  the public tip VERIFIED IN THE EXPORT (merge-base --is-ancestor 84af3ef
  HEAD = true; 87 commits ahead), 0 vendor paths in ls-files, identity
  uniform Weyland Smith <weylandsmith@users.noreply.github.com>, build 0
  warnings, data-less suite 926 tests / 471 skipped / 0 FAILED exit 0.
- ASKPASS MECHANICS PROVEN WORKING (dbg probe logged both prompts):
  Username + Password both supplied from ~/.config/gh-pub-token. GitHub
  answers "Invalid username or token. Password authentication is not
  supported" for username=weylandsmith AND username=x-access-token.
- ROOT CAUSE MEASURED: the token itself is REJECTED —
  `curl -H "Authorization: Bearer <token>" api.github.com/rate_limit` ->
  HTTP 401 {"message":"Bad credentials"} while the unauthenticated control
  returns 200. The fine-grained PAT (github_pat_1..., file dated Nov 12)
  EXPIRED after tPUSH5 (2026-12-07 push worked with this same file).
- SSH FALLBACK DEAD: port 22 to github.com AND 443 to ssh.github.com both
  time out from this box.
- USER ACTION REQUIRED: mint a new fine-grained PAT (contents:write on
  weylandsmith/ascendancy-rewrite), replace ~/.config/gh-pub-token (mode
  600). Then the push is ONE COMMAND from /tmp/pubpush-tpush6c (if /tmp was
  cleared, re-run `GITHUB_USER=weylandsmith bash scripts/publish_public.sh
  <fresh-dir>` from local main — the export is deterministic, tip re-derives):
    GIT_ASKPASS=<helper> git push --force-with-lease=refs/heads/main:84af3ef... origin main
  with the lease sha RE-READ LIVE first.
- ASKPASS HELPER PITFALL (banked): a helper that answers the USERNAME prompt
  with the token makes GitHub report the same "Invalid username or token"
  401 as a dead token — disambiguate with the api.github.com/rate_limit
  probe (401 Bad credentials = token dead; 200 = token live, look elsewhere).
