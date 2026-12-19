# tPUSH7 — public push for playtest-8 (2026-12-19)

Assignment: USER RULING 2026-12-19 (DECISIONS.md "ADJ playtest-8 =
will-playtest | notes: Please queue a push to github as the next action
for the loop, so I can execute the playtest."). The push is the loop's
next action by the user's own words; tSHIPYARD-5 (save writer, D40
commission) stays queued behind it, tLAUNCH-0ARGS (D47 zero-switch
launch ruling, recorded 9e4d363a) behind that.

## F1 — THE tPUSH6 TOKEN BLOCKER IS GONE (MEASURED, not assumed)

tPUSH6 P4b measured the fine-grained PAT dead (api.github.com
rate_limit -> 401 "Bad credentials", both username forms rejected on
push; SSH ports 22/443 both timing out). Re-probed today BEFORE any push:
  * `curl -H "Authorization: Bearer $(cat ~/.config/gh-pub-token)"
    https://api.github.com/rate_limit` -> HTTP 200, core limit 5000
    (the tPUSH6 disambiguation probe: 200 = token live).
  * `git ls-remote https://github.com/weylandsmith/ascendancy-rewrite.git
    refs/heads/main` (GIT_ASKPASS helper answering Username with
    `x-access-token`, token from ~/.config/gh-pub-token mode 600) ->
    returned the live tip. The file mtime (Dec 13 13:33) post-dates the
    tPUSH6 measurement — the user replaced the token that day; tPUSH6's
    "USER ACTION REQUIRED" is satisfied.
  * Corroboration that pushes have worked since: the remote tip
    16f5fda ("Fleet rows now provably clip art per row") is ONE COMMIT
    past the tPUSH6 landing commit 019a88b in the export lineage — a
    later session already pushed successfully with the new token.

## F2 — EXPORT AT HEAD 9e4d363a IS A TRUE FAST-FORWARD (measured IN the
## export, per the tPUSH6 P1 law: measure push deltas in the EXPORT, never
## in the working repo)

  * `bash scripts/publish_public.sh /tmp/pubpush-tpush7` (GITHUB_USER=
    weylandsmith) exit 0: "OK: vendor-free history, 13144 objects, 15M
    .git, tree intact." All script gates passed (vendor-path object scan
    0, blob-scan non-vacuous >1 MB with positive control, ISP-pattern
    scrub clean, keep-list present).
  * export tip 2e756ec, 1115 commits; identity uniform
    Weyland Smith <weylandsmith@users.noreply.github.com> (git log
    --format='%an <%ae>' | sort -u = 1 line); `git ls-files | grep -cE
    '^(game|extracted|work|archive/user-saves|docs/assets|scratchpad)/'`
    = 0.
  * LIVE remote tip read at push time: 16f5fdabffc8b9e667584d0735724abc
    3cf72067. `git merge-base --is-ancestor 16f5fda HEAD` TRUE inside the
    export -> push is a clean fast-forward; delta = 72 public commits
    (`rev-list --count 16f5fda..HEAD` measured export-side).

## F3 — THE DATA-LESS SUITE CAUGHT ONE NEW ABORTER (7th occurrence of the
## tPUSH6 P2 class); fresh build caught one new warning (P3 class)

  * `./build/run_tests` on the fresh data-less export ABORTED (SIGABRT)
    after `invasion_combat_phase_clamp_t207` SKIP — one process death
    hides the rest, so the per-test census ran:
    `scripts/tPUSH5_find_dataless_aborters.py build names-file` ->
    "ran 1058 tests individually; 1 non-skip non-pass: rc=-6
    create_colony_popup_id_set_t631".
  * ROOT CAUSE (working repo rewrite/tests/test_create_colony_t631.cpp:401):
    the test's PURE popup-id checks need no data, but its tail builds a
    Campaign via fixture()/itemIdFor() -> tables() -> std::abort() at
    :86/:95/:98 on a clone without extracted/. Every sibling TEST in the
    file already carries REQUIRE_DATA() as its first statement; this one
    was added without it. FIX: REQUIRE_DATA() as the first statement
    (the tPUSH6 fix shape). The with-data suite still runs it fully
    (1058 tests, 0 skipped, 0 failed in the working repo).
  * FRESH-BUILD WARNING (the P3 class): `planetPopupShipFleet`
    (ui.cpp decl :262, writes :2977/:2981 from commit 98567218) —
    -Wunused-but-set-variable; both write sites store -1 and NOTHING
    ever reads it (grep: 3 hits total, all writes + the decl). The gate's
    INCREMENTAL build hid it (gate.sh builds into rewrite/build per-file;
    the .o predates the export; only a from-scratch configure+build
    recompiles ui.cpp). FIX: dead variable removed, the "transit records
    have no popup" note kept at both sites. Working-repo rebuild: 0
    warnings ("Building CXX" count confirms ui.cpp + the test file
    actually recompiled).
  * LESSON (bank): gate.sh's incremental build CANNOT see warnings in
    files it did not recompile this run; the export's from-scratch build
    is the only warning-clean oracle. Run it before every push, not just
    the suite.

## F4 — PUSH LANDED (MEASURED, lease read LIVE)

Re-export at the FIXED head (1a131c48 working / 83771ca export,
/tmp/pubpush-tpush7b): script gates all pass ("OK: vendor-free history,
13153 objects, 15M .git, tree intact"), identity ONE line
(Weyland Smith <weylandsmith@users.noreply.github.com>), vendor paths in
ls-files = 0, from-scratch build 0 warnings, data-less census
"ran 1058 tests individually; 0 non-skip non-pass", full data-less suite
exit 0 "1058 tests, 532 skipped, 0 failed".
Lease read LIVE immediately before pushing:
  git ls-remote https://github.com/weylandsmith/ascendancy-rewrite.git
  refs/heads/main  -> 16f5fdabffc8b9e667584d0735724abc3cf72067
  merge-base --is-ancestor 16f5fda HEAD -> TRUE (fast-forward, delta 73)
  GIT_ASKPASS=<throwaway helper> git push
      --force-with-lease=refs/heads/main:16f5fda... origin main
  -> "16f5fdab..83771cab  HEAD -> main", exit 0. Helper deleted after
  (tPUSH6 P4 mechanics; the helper answers the USERNAME prompt with
  `x-access-token` — answering it with the token itself produces the same
  401 as a dead token, tPUSH6 P4b pitfall).
POST-PUSH VERIFICATION (fresh clone, the playtester's exact entry point):
  ls-remote tip == 83771cabfce943d5834caff31394dc48a3f94006 (pushed sha);
  fresh `git clone` -> tip 83771ca, vendor-path count 0, identity one
  line, ZERO hits for the ISP/identity scrub patterns outside .git,
  cmake configure + full build EXIT 0 with ZERO warnings,
  ./build/run_tests exit 0 "1058 tests, 532 skipped, 0 failed".
  So a visitor cloning right now gets a clean build and a green suite with
  no vendor data present (the 532 skips are the supply-your-own law,
  t375/t376 — a data-less run can never masquerade as a full pass).

## F5 — WHAT THE PLAYTESTER GETS (for the LANDED block / user note)

72 commits land on public main: the ship-design screen while building
(t631-SHIPINPROG family), fleet-list row-band + scroll fixes, the FOV
zoom law, pump-speed keys, research-window keys, event-popup Escape,
the Alt-chord documentation, the zero-switch-launch ruling text. NOT in
this push (queued after): the D40 save WRITER and the D47 zero-switch
launch — so a fresh clone still runs with
`./build/ascendancy --data <dir-with-.cob-and-extracted/> --ui` and
saving still refuses with the named reason. CHANGELOG.md is current
through 2026-12-18 + this push's hygiene line.
