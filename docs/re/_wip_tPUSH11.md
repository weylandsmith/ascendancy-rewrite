# tPUSH11 — public push 3bfeb53..HEAD + playtest-12 ready sheet (2026-12-25)

User-queued verbatim (STATE.md NEXT tPUSH11): "queue another github push
after the escape fix". The escape fix LANDED same day (LANDED block
tP10-ESCPLANET). Procedure = tPUSH10 legs (docs/re/_wip_tPUSH10.md +
_wip_tPUSH6.md P4). No new rewrite/src code this iteration; publish +
handoff (honest negative for the OQ ledger).

## F1 TOKEN PROBE LIVE (first step per tPUSH6 P4b)
`curl -H "Authorization: Bearer ~/.con...oken" api.github.com/rate_limit`
-> HTTP 200, core 5000/5000 remaining. Token live; push proceeds.

## F2 LIVE REMOTE TIP
`git ls-remote https://github.com/weylandsmith/ascendancy-rewrite.git
refs/heads/main` -> 3bfeb53fa2397488f563d2d3ec8f78e185d9bcc8 (unmoved since
tPUSH10 landed — tPUSH10 pushed exactly this sha).

## F3 GATE GREEN BEFORE EXPORT
`bash scripts/gate.sh` -> "[gate] ALL CHECKS PASS (milestone=6)",
GATE_EXIT=0, on local main b6907a96 (tree clean before this iteration's
docs commits). Input-surface audit: DEAD AFFORDANCES 0, UNACCOUNTED 0.

## F4 CHANGELOG AUDIT — rewrite/src commits since the tPUSH10 public tip
working-repo range 2f11b71f..HEAD (= tPUSH10 export source tip..HEAD) holds
TWO rewrite/src commits, both with player-facing CHANGELOG lines under the
2026-12-25 heading (verified in CHANGELOG.md):
- b6907a96 "Escape now leaves the planet screen when nothing is open;
  popups still close one at a time" -> line present.
- 27aaac6b "Ships now arrive at the mouth of the lane they travelled, not
  on the sun" -> line present.
The three other commits in range are docs-only queue/landing commits — no
line required per CHANGELOG DUTY. NOTE 2f11b71f is the tPUSH10 SOURCE tip;
the public tip 3bfeb53 is its export twin, so the export-side delta is
measured in the EXPORT (tPUSH6 P1 law), never working-repo-vs-public-sha.

## F5 EXPORT + PUSH (2026-12-25)
`GITHUB_USER=weylandsmith bash scripts/publish_public.sh /tmp/pubpush-tpush11`
-> "OK: vendor-free history, 14249 objects, 18M .git, tree intact."
- Export tip 5535b4c9a7d499a7203ccd3d9bdc01891d060c3f.
- FAST-FORWARD PROVEN BEFORE PUSH: merge-base --is-ancestor 3bfeb53 HEAD =
  TRUE in the export; export-side delta rev-list --count = 6 commits.
- Vendor gate: anchored ls-files '^game|^extracted|^work|^archive/user-saves
  ^docs/assets|^scratchpad' = 0 hits (the unanchored '(^|/)game/' grep hits
  26 rewrite/src/game/ files — known trap, re-confirmed).
  rev-list --objects --all anchored = 0.
- Identity census: 1202 commits, ONE identity "Weyland Smith
  <weylandsmith@users.noreply.github.com>".
- Keep-list: main.cpp, rewrite/CMakeLists.txt, CHANGELOG.md, LICENSE, NOTICE,
  README.md, docs/STATE.md, docs/re/income-law.md, publish_public.sh all
  present at HEAD.
- Release build IN THE EXPORT: cmake Release + make -j MAKE_EXIT=0, ZERO
  warning lines. run_tests (data-less): 1139 tests, 562 skipped, 0 FAILED.
- PUSH: lease re-read live at push time (3bfeb53...), throwaway GIT_ASKPASS
  mode 700 (Username->weylandsmith, Password->token file),
  git push --force-with-lease=refs/heads/main:$LEASE ... ->
  "3bfeb53..5535b4c  main -> main" PUSH_EXIT=0; helper deleted immediately,
  verified gone; token never in argv/logs.

## F6 FRESH-CLONE VERIFICATION AT THE PUSHED TIP
git clone live URL -> TIP=5535b4c9a7d499a7203ccd3d9bdc01891d060c3f (matches
pushed sha); anchored vendor ls-files count 0; single Weyland Smith identity;
Release build MAKE_EXIT=0, 0 warnings; run_tests 1139 tests / 562 skipped /
0 FAILED (data-less tree — the REQUIRE_DATA guards hold at this tip).

## F6b RULING PAGE — PLAYTEST-12 READY SHEET
scripts/tPUSH11_ruling_page.py (NEW, committed) regenerated
work/r1/d1page/index.html (previous sheet preserved as index-d19r.html); the
live server on :8613 GET-verified with --noproxy (title "playtest 12 build is
pushed (2026-12-25)" served). HEADLINE ASK per the assignment: planet-screen
Escape BOTH WAYS (two radio rows: Escape-with-popup-open closes only the
popup; idle Escape leaves the planet screen). Second row: arrival position at
the lane mouth (tP10-SHIPORDER-F port). Third: playtest-12 feedback free-text.
NOTHING pre-checked (tP9 discipline). POST round-trip verified against a
SCRATCH DECISIONS on port 8619 (D11_PAGE_ROOT/D11_DECISIONS_FILE/D11_PAGE_PORT
env — port from ENV not argv, tPUSH10 F7), scratch killed BY PID and port
verified closed (HTTP 000), real docs/DECISIONS.md git-clean throughout.

## F7 LEDGER — HONEST NEGATIVE
No OQ row closed this iteration (publish + handoff). Rows touched: none
status-changed. The push carries the tP10-ESCPLANET and tP10-SHIPORDER-F
ports to the public tip; their ledger status was set by their own landing
iterations and is unchanged here.
