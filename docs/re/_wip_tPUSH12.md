# tPUSH12 — public push of the ship-command set + pre-flight bug catch (2026-12-29)

User-queued verbatim (STATE.md NEXT tPUSH12): "It looks like the queue is
getting a bit into the weeds with some details. If all the playability fixes
have landed, can we queue up a push?" Iteration scope: publish + handoff only.
No OQ row closes on a push iteration — honest negative recorded at F7.

## F1 TOKEN PROBE LIVE (first step per tPUSH6 P4b)
`curl -H "Authorization: Bearer <file contents>" api.github.com/rate_limit`
-> HTTP 200, core 5000/5000 remaining. Token live; push proceeds.
(Token file ~/.config/gh-pub-token, mode 600, never in argv or logs.)

## F2 LIVE REMOTE TIP + NON-FAST-FORWARD RE-VERIFIED INDEPENDENTLY
`git ls-remote https://github.com/weylandsmith/ascendancy-rewrite.git
refs/heads/main` -> 7d36a095a124dcc3bce8d0b9a7b255efc1fd0c02 — the user's own
GitHub web-UI edit "Revise game acquisition note in README" (author
weylandsmith <wsmith@[ISP-DOMAIN].com>, committer GitHub).
Measured THIS iteration (not inherited from the requesting turn):
- `git merge-base --is-ancestor 7d36a09 HEAD` -> exit 1: NOT an ancestor, so a
  plain push is rejected and a blind force would rewrite history.
- The fetched remote commit's tree is 69ac845e; its ONLY file delta vs its own
  parent 5535b4c9 (the tPUSH11 export tip) is `M README.md`.
- README blob is BYTE-IDENTICAL on both sides: `git rev-parse 7d36a09:README.md`
  == `git rev-parse HEAD:README.md` == 35bf04a0224244ac079d4e5935715f5cdc764669
  (md5 22c16d172d07268c66fb720b8f42cd23 both sides). The user's web edit is
  ALREADY in local main as 69ceefbe "Revise game acquisition note in README"
  (same subject, same blob, different sha because the export rewrites identity).
- `git diff --name-status 7d36a09 HEAD` has ZERO D rows -> no remote-only file
  would be lost by the force.
=> PUSH IS A NON-FAST-FORWARD WITH ZERO CONTENT LOSS. It must go out as
   --force-with-lease=refs/heads/main:<sha read live at push time>.
   Do NOT cherry-pick 7d36a09 a second time (its content is already present).

## F3 GATE GREEN BEFORE EXPORT
`bash scripts/gate.sh` -> "[gate] ALL CHECKS PASS (milestone=6)", GATE_EXIT=0,
on local main 7d7e66af (tree clean at iteration start). Input-surface audit:
DEAD AFFORDANCES 0 (baseline 0), UNACCOUNTED 0 (baseline 0).

## F4 PRE-FLIGHT BUILD OF THE EXPORT FOUND A REAL SHIPPED BUG (fixed here)
The export's Release build was NOT warning-clean: 2 x -Wdangling-else at
ui.cpp:8807 and ui.cpp:8814 (introduced by 53fb01b7, the system-pane control
button commit, inside the tGIZMO-TARGETMODE leader-line drawer). This is not
cosmetic — C++'s dangling-else rule binds the `else if` to the INNER
`if (match)` inside the range-for body, so the chain only ever ran the kind==2
(ship) arm. Minimal repro (/tmp/dangling_repro.cpp, g++ -std=c++17 -Wall):
with kind==1 (hovered a PLANET) and a matching index, the tip stays "unset" —
the planet arm is dead code and no leader line is drawn.
EFFECT OF THE BUG ON SHIPPED BEHAVIOUR: the leader line drawn from the armed
ship to the hovered target appeared for enemy SHIPS only; hovering a PLANET
(kind 1) or a LANE MOUTH (kind 3) drew nothing, even though the accept/refuse
verdict was computed. That contradicts the CHANGELOG claim shipped 2026-12-27
("a leader line is drawn from your ship to whatever is under the cursor").
FIX: explicit braces around each range-for arm (brace-only change, no logic
edit), plus the sweep for the same shape elsewhere in rewrite/src -> ZERO
further candidates (pattern: brace-less `for`/`if` header whose body is a
braced `if`, followed by `else`).
WHY THIS MATTERS FOR THE PUSH: previous pushes (tPUSH9/tPUSH10/tPUSH11) each
recorded "Release build, ZERO warning lines". Shipping two warnings would have
been a silent regression against that bar AND would have shipped a feature
whose headline claim is false on two of its three target kinds.

## F5 CHANGELOG AUDIT — export-side delta, per-commit
Range b6907a96..HEAD (tPUSH11 source tip -> HEAD) holds 28 rewrite/src commits
measured by `git show --format= <sha> -- CHANGELOG.md` per commit (NOT
`git log -- path`, which re-shows the same diff for every commit — measured
false-positive trap, an early pass of this audit reported 28/28 OK because of
it). Result: 25 carry verbatim-added player lines present in HEAD;
694d8566's added sentence was later AMENDED by 4276f349 ("The Intelligence
button lights up the same way on the Species screen"), so HEAD holds the newer
true text — no stale claim ships. THREE rewrite/src commits add no CHANGELOG
line, each justified:
- 8df95316 "Confirms grey race-filter buttons mark an unplayed race" — a
  measurement commit; its rewrite/src change is a comment block in
  mapchrome.h only (verified: the diff is 23 added comment lines, no code).
- 53fb01b7 "The five system-pane control buttons identified; four are dead in
  the port" — identification + dead-affordance scaffolding; the shipped
  behaviour for those buttons ships later in fdf52450 (Repeat) and 03f1b054
  (Other^Items), both of which carry lines.
- 2d47f6ff "The four ship-pane buttons are gizmo category filters" — the
  shipped W/S/I/Z filter tabs carry their own line in b5c45a56.
No CHANGELOG addition needed for the shipped set; the dangling-else fix in THIS
commit adds one line (the leader line now reaches planets and lane mouths).

## F6 EXPORT + PUSH
`GITHUB_USER=weylandsmith bash scripts/publish_public.sh /tmp/pubpush-tpush12`
-> "OK: vendor-free history, 15089 objects, 18M .git, tree intact." EXPORT_EXIT=0
- Export tip (pre-fix) ded3c6d9b68169d106f76abecb8036f1c78a1cff.
- Vendor gate: `git rev-list --objects --all` anchored vendor-path grep = 0
  hits, and the script's own unanchored pattern = 0 hits.
- Identity census: 1263 commits, ONE identity "Weyland Smith
  <weylandsmith@users.noreply.github.com>".
- Keep-list present at HEAD: rewrite/src/game/campaign.cpp, docs/re, LICENSE,
  NOTICE, README.md, docs/STATE.md, scripts/publish_public.sh, CHANGELOG.md.
- Export README blob == remote tip README blob (35bf04a0) — F2's no-loss
  property holds on the EXPORT side too, which is the side that gets pushed.
- Release build IN THE EXPORT (pre-fix): cmake Release + build exit 0, but
  2 warning lines -> see F4; the export is rebuilt from fixed main.

## F7 LEDGER — HONEST NEGATIVE
No OQ row moves on this iteration. The two named gaps in the assignment stand
and are unchanged by a push: (a) no in-game button fires a lane gizmo (the
hover presentation landed; the msg-0x323 commit leg is unmeasured); (b) Pass
and Auto stay BLOCKED under D46 (OQ-PANECTRL: round-actor advance DS 0x7458e
has 2 writers, one with zero call edges -> TRIGGER: UNKNOWN). The dangling-else
fix is a DEFECT FIX to already-shipped presentation, not evidence for an open
row, so nothing closes.
