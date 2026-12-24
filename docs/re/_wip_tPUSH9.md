# tPUSH9 — PLAYTEST-10 PUBLIC PUSH (2026-12-24)

User steering (2026-12-23, verbatim): "I think we're getting close to a good
checkpoint for another playtest. Can you guide the loop to queue another push
to github soon?" This iteration IS the push. Procedure = the proven
tPUSH6/tPUSH8 legs (docs/LANDED-ARCHIVE.md LANDED tPUSH8).

## F1 TOKEN PROBE (STEP 0) — LIVE
`curl -H "Authorization: Bearer $(cat ~/.config/gh-pub-token)"
https://api.github.com/rate_limit` -> HTTP 200, core 5000/5000 remaining.
Probe-first is the law: fine-grained PATs expire (file refreshed 2026-12-13).

## F2 PRE-PUSH ORACLE (Release build of the export) CAUGHT ONE WARNING
The export build MUST be `-DCMAKE_BUILD_TYPE=Release` (tPUSH8 F2: -O2 enables
checks a default-type build never enables). First export build:
`rewrite/tests/test_planetlayout_tq11planetpos.cpp:182` —
`variable 'sawAllCounts' set but not used [-Wunused-but-set-variable]`.
Root cause: the P2 loop filled sawAllCounts[6] and no CHECK ever read it; the
assertion that actually guards the test is `CHECK(sawMulti)`. Fix = delete the
dead flag (semantics of the checked assertion unchanged; 2 lines removed, 1
changed). Rebuild: 0 warnings. Suite 1111 tests, 554 skipped, 0 failed BEFORE
and AFTER. Local commit aba04624, re-exported tip c941259.
NOTE the CMake root is `rewrite/` (CMakeLists.txt lives there), NOT the repo
root — `cmake -S rewrite -B build` from the root, or build inside
`<export>/rewrite/build`. A root-level `cmake ..` fails "does not appear to
contain CMakeLists.txt" (hit this once here).

## F3 CHANGELOG COVERAGE — COMPLETE, NO ADDITIONS NEEDED
18 rewrite/src commits since the last push 2681c9e1; every one has a
player-facing CHANGELOG.md line under 2026-12-20 / -12-21 / -12-22 / -12-23
(checked keyword-wise per subject; the 2026-12-23 section already covers the
ship-position, planet-height, and planet-table work). The one fix this
iteration (test-only dead flag) ships no player-visible behaviour, so per the
CHANGELOG duty rule it gets NO line.

## F4 EXPORT + PUSH LEGS (all verified, none skipped)
- export: `rm -rf /tmp/pubpush-tpush9 && GITHUB_USER=weylandsmith
  bash scripts/publish_public.sh /tmp/pubpush-tpush9` -> "OK: vendor-free
  history, 13908 objects, 17M .git, tree intact."
- export hygiene: identity ONE line (Weyland Smith
  <weylandsmith@users.noreply.github.com>); vendor paths
  `git ls-files | grep -E '^game/|\.cob$|^extracted/'` = 0; .SAV/.sav = 0.
  (Trap: a loose grep on `game/` matches `rewrite/src/game/` — 26 false hits;
  anchor the pattern at ^.)
- fast-forward PROVEN before push: `git merge-base --is-ancestor
  262b399e... HEAD` in the export -> true.
- build+test IN THE EXPORT: Release, 0 warnings, 1111/554 skipped/0 failed.
- push with the lease read LIVE at push time:
  `LEASE=$(git ls-remote https://github.com/weylandsmith/ascendancy-rewrite.git
  refs/heads/main | cut -f1)` (262b399e...), throwaway GIT_ASKPASS helper
  mode 700 (Username prompt -> weylandsmith, Password prompt -> the token
  file), `git push --force-with-lease=refs/heads/main:"$LEASE" ...
  refs/heads/main:refs/heads/main` -> `262b399..c941259  main -> main`,
  helper deleted immediately, token value never in any file/log.

## F5 FRESH-CLONE VERIFICATION (the leg that proves what a visitor gets)
`git clone --depth 1` of the public repo: tip `c941259`, vendor files 0,
token-string grep 0 hits, Release build EXIT 0 with 0 warnings, `./run_tests`
= "1111 tests, 554 skipped, 0 failed".

## F6 RULING PAGE — PLAYTEST-10 READY NOTE (STEP 7)
scripts/tP10_ruling_page.py -> work/r1/d1page/index.html (previous sheet
preserved index-d19r.html), served live on :8613 (title GET-verified:
"Ascendancy — playtest 10 build is pushed (2026-12-24)"). One row, nothing
pre-checked: the playtest-10 feedback ask, plus the six things worth
exercising (ships in transit at recorded positions incl. the day-1253 Atropos
case, planet layout table, ship-completion popup, music cycling, research
hover ETA, zero-switch launch + scripts/setup_data.sh). POST round-trip
VERIFIED on a SCRATCH DECISIONS file on port 8619 ("Ruling recorded..." +
"USER: ADJ playtest-10 = will-playtest"); the scratch server was killed and
port 8619 confirmed closed; the real docs/DECISIONS.md untouched (git clean).
NETWORK TRAP (bank): this host routes curl through an HTTP proxy
(172.29.254.13:3128), so a LAN URL like http://192.168.8.11:8613/ returns
"HTTP 000 / operation timed out" THROUGH THE PROXY while the server is
healthy — verify LAN pages with `curl --noproxy <host>` (localhost needs no
bypass). 127.0.0.1:8613 = HTTP 200 was the tell.

## F7 LEDGER
No OQ row closed (publish + handoff iteration; honest negative). OQ-SYSSCR
stays open on its named seams; tQ11-YAWTRIG-STATIC stays the next queue head.
