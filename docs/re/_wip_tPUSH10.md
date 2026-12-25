# tPUSH10 — public push c941259..3bfeb53 + playtest-11 ruling sheet (2026-12-25)

User-queued verbatim: "queue up a push to github after tP10-FONTS". This
iteration is the push (procedure = tPUSH9 legs, docs/re/_wip_tPUSH9.md +
_wip_tPUSH6.md P4). No rewrite/src code changed; no OQ row closed (publish +
handoff iteration — honest negative).

## F1 TOKEN PROBE LIVE
`curl -H "Authorization: Bearer ~/.config/gh-pub-token"
api.github.com/rate_limit` -> HTTP 200, core 5000/5000 remaining. (The
tPUSH6-era token died and was replaced 2026-12-13; the probe is still the
first step of every push.)

## F2 GATE GREEN BEFORE PUSH
`bash scripts/gate.sh` -> "ALL CHECKS PASS (milestone=6)", GATE_EXIT=0, on
local main 2f11b71f. Suite 1137/0 (matches tP10-FONTS landing).

## F3 CHANGELOG AUDIT — COMPLETE, no additions needed
All rewrite/src commits since the tPUSH9 tip 88640e2b carry player-facing
CHANGELOG lines (git log 88640e2b..HEAD -- rewrite/src = 9 commits; 8 carry
lines; the 9th, 5dd6aabf "New-game start now applies the debug fleet/build
witness hooks", touches only --dbg-* test hooks in main.cpp — no player-visible
effect, no line required per the CHANGELOG DUTY rule; precedent tPUSH9 F3
test-only fix). The 2026-12-25 heading carries the fonts line (verified it
reads player-first: "the game drew the small 8-pixel face where the original
draws its 11-pixel face"), the status-row left/right rule, and the component
rail. Pushed diff CHANGELOG.md = +57 lines vs c941259.

## F4 EXPORT + PUSH
`GITHUB_USER=weylandsmith bash scripts/publish_public.sh /tmp/pubpush-tpush10`
-> "OK: vendor-free history, 14186 objects, 17M .git, tree intact."
- ls-files vendor-pattern anchored at ^ = 0 hits (trap re-confirmed: an
  unanchored `(^|/)game/` grep matches rewrite/src/game/ — 26 false hits).
- identity census: 1196 commits, ONE identity "Weyland Smith
  <weylandsmith@users.noreply.github.com>".
- FAST-FORWARD PROVEN BEFORE PUSH: `git merge-base --is-ancestor
  c941259a6c7ce6747c5a940c0f572b244c8f4460 HEAD` in the export OK, where
  c941259a was read LIVE via `git ls-remote` before the export.
- Release build IN THE EXPORT: cmake -DCMAKE_BUILD_TYPE=Release + make -j:
  MAKE_EXIT=0, ZERO warning lines (the tPUSH8/9 Release-oracle class: clean).
  run_tests: 1137 tests, 561 skipped, 0 FAILED.
- PUSH: lease re-read live at push time (same c941259a), throwaway
  GIT_ASKPASS helper mode 700 (Username->weylandsmith, Password->token file),
  `git push --force-with-lease=refs/heads/main:$LEASE ...
  refs/heads/main:refs/heads/main` -> "c941259..3bfeb53 main -> main",
  helper deleted immediately after, token never in any log or on disk in the
  export.

## F5 FRESH-CLONE VERIFICATION AT THE PUSHED TIP
git clone from the live URL -> TIP=3bfeb53fa2397488f563d2d3ec8f78e185d9bcc8;
vendor-pattern ls-files count 0; single Weyland Smith identity; Release build
MAKE_EXIT=0, 0 warnings; run_tests 1137 tests / 561 skipped / 0 FAILED.

## F6 RULING PAGE — PLAYTEST-11 READY SHEET
scripts/tPUSH10_ruling_page.py (NEW, committed) regenerated
work/r1/d1page/index.html (old sheet preserved as index-d19r.html); live on
http://192.168.8.11:8613/ GET-verified with --noproxy (title string
"playtest 11 build is pushed (2026-12-25)" served). HEADLINE ASK per the
tP10-FONTS landing: "Popup text size — does it match the original now?" with
the named unwitnessed sites (system-view header, status detail pane, ability
buttons) listed in the free-text hint; second row = playtest-11 feedback.
NOTHING pre-checked (tP9 discipline). POST round-trip verified against a
SCRATCH DECISIONS on port 8619 (D11_PAGE_ROOT/D11_DECISIONS_FILE/D11_PAGE_PORT
env), scratch killed, port verified closed (HTTP 000), real docs/DECISIONS.md
git-clean throughout.

## F7 TRAPS BANKED
- server.py takes its port from the D11_PAGE_PORT ENV, NOT argv (passing 8619
  as argv made it bind the default port and the scratch POST got
  connection-refused).
- NEVER `pkill -f server.py` from a shell whose own command line contains
  "server.py" — it self-matches and SIGTERMS the shell (hit once; the scratch
  server survived the pkill and had to be killed by PID). Kill scratch servers
  by recorded PID.

## F8 LEDGER
No OQ row closed (publish/handoff iteration). P10-FONTS stays open for the
unwitnessed small-font sites (sys header, sys hover, cosmos readout, status
detail, ability buttons, ship-name edit, load list, intro wells) — the ruling
page now puts the per-surface witness question to the user.
