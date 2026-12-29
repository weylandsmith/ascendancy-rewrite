# BLOCKED.md — machine block register + runbook (slimmed 2026-11-03)

Full decision history + every superseded block (t44..t277: the OQ-021 threshold
saga incl. the t75 fabrication post-mortems, the t258/t259 play-gate and dead-
process addenda, the t273 tutorial-hijack hold, the t187 player-ask list,
t48/t49/t51/t52/t55/t57/t70/t82/t89a/t186):
archive/state-v2-full/2026-11-03/BLOCKED.md (md5 2e7c0940e11e839390abb7c9ebf4c1a6).
THE USER-FACING ASK SURFACE IS docs/DECISIONS.md — read that to see what needs a
human. This file is what the loop itself cannot close, plus the safety runbook.
CORRECTION tADJ-BRANCH-2 (2026-11-30): the sentence above is TRUE for authoring
and FALSE for ANSWERING. The user answers asks on the ruling page
(work/r1/d1page/index.html served at :8613; a submit appends `USER:` lines to
DECISIONS.md), not by editing markdown — so an ask that lives only in prose is
an ask nobody sees, and the loop's `grep "^USER:"` wake-check can never fire.
LAW: when you queue an ask in DECISIONS.md, ADD ITS ROW TO THE PAGE in the same
iteration (scripts/tADJ_ruling_page.py; the live server serves index.html fresh
per request, so no restart is needed), and verify with
`grep -o 'name=q[0-9]' work/r1/d1page/index.html`.

## Standing decision (NOT re-openable)
Option C hybrid, B-priority, chosen by the user 2026-10-04: data-first work plus
R1 runtime capture via dosbox-x save states, no cadence limit (abolished
2026-10-05). Rationale + the refuted A/B fork: archive/ralph-v1/BLOCKED.md.

## Current blocks (research the loop cannot close alone)

### tAI-DIPFIX-R2 victory-consequence adjudication (2026-11-28, loop-internal,
### default named — proceed under the default)
With the cited drift law ported at measured gov==1, an UNATTENDED headless
galaxy is peaceful (diplomacy.md §23.5; vendor corpus 16/16 player-party
wars), so seed-2024 reaches NO Victory inside gate 3l's 1600t / test_ships'
2400t windows — the previous Extinct t1436 resolve WAS the ported-away
divergence cascade. BLOCK: choosing the replacement witness shape is a
product-test decision, not measurement. BEST DEFAULT to proceed under:
re-aim both Victory-in-window guards at expansion FACTS (owned-star growth +
launch counts stay finite/nonzero, which is the guard's stated anti-stall
purpose) rather than manufacturing a victory; keep one autoplay leg if
--autoplay proves it resolves. Full map: docs/re/_wip_tAI-dipfix.md RUN LOG.

### OQ-005 — .shp dims-field location, 80 records (CLOSED t367 — this block is
### the disposition's HOME, not a live ask; tADJ-BRANCH 2026-11-30 header fix)
ROW STATUS: CLOSED 2026-11-09 t367 by the D1 USER RULING (OPEN-QUESTIONS.md:25
status cell; STATE.md ledger). The "user ruling on the shipped DECISION SHEET"
language below is PRE-RULING history — do NOT re-queue sheet work or a D1 ask.
What remains in force from this block: the decode default, the skip-and-warn
tooling rule, and the R2 blind-sweep ban.
Grammar/blit/runtime-table laws CLOSED with citations (shp.md S9/S12/S14/S16/
S17); W3 sanctioned route EXECUTED negative (all 75 decoder sites read dims
ONLY from the record-start header; cache load = verbatim copy). Residual: 80
records / 31 files whose in-record dims location is unknown (.tmp/1starmap
cached heads non-verbatim, so file-space inference unsound there). Decomposed
t278 (shp.md S24.2): 25 zero-byte ladder slots (batch-rulable) + 12 cos_star
k40..k51 (addressable-but-blit-refused per t200 selector law) + 4 invalid-dims
+ 2 t197 dims-gate demotions (mouse k5, sg64expl k0) + 3cfgnew k12 (vendor EOF
truncation). Closure class = human-verifiable drawn frame (R13 forbids self-
grading) OR user ruling on the shipped DECISION SHEET:
work/r1/shp_png/decision-sheet.md (88 rows; t347 REBUILD adds a cited
DISPOSITION per C-row — 40 no-ask + 1 junk-certain + 3 adjudicable — asserted by
the generator). PITFALL (t347 amendment): scripts/r1_t182_pngdump.py still
REWRITES index.txt on every run, but scripts/r1_t278_decision_sheet.py now
writes index.txt too (pointer header + the identical sheet bytes), so recovery
is "re-run the generator", not hand-editing. Hand-author only in
decision-sheet.md (and even there, prefer editing the generator's tables so the
next rebuild keeps the text). Blind sweeps FORBIDDEN (R2). Default in force: decode per
S16 V/A law (dims at rec / rec+0x10); residual class skip-and-warn in tooling,
never game-visible (rewrite renders its own vector art; codec = validation
asset). Details: docs/DECISIONS.md D1.

### Nuke law (Phase Bomb gizmo 70) — CITED-DEAD (tADJ-BRANCH 2026-11-30 header
### fix; was "capture-gated" with a LIVE one-run route — that route is retired)
Static died: device effects are DATA-DISPATCHED (no in-code caller; same shape
as event-24 dispatch 0x4402a); every CMP-imm70 site resolves to ASCII parsing
(0x796ad/0x7a49a), the AI 70-turn reject (0x3f6eb), message ids, or data
(income-law.md T39e). 13 scripted AI runs never built one;
r1_destruction_census.py finds ZERO device-destruction events corpus-wide.
Default: not modelled in rewrite combat (documented abstraction, ships.md) — no
silent stub; OQ-016 names it.
SUPERSEDED CLOSING ROUTE (do NOT run): the pre-t326 "one R1 run forcing a Phase
Bomb launch, identify the dispatch entry by the first FF mid-record slot-byte
write" plan. It was budget-vacuumed and refuted: t326 preflight found the tech
leg VACUOUS (races 0+2 already own row13 at t=1086; income-law.md S-T326),
t326b resolved the 0x4d..0x51 family to TABLE INDEXING + msg-0x51 and ruled the
launch road UNREACHABLE-BY-CAPTURE cited, "4-launch forced capture is VACUOUS
— DROP" (ships.md S49-t326b =>, _wip_t326b S8.4); t331's mode-1 arming
correction was then executed as capture t332 and banked ZERO at all eight chain
legs (ships.md S51); t322/t323/t332 pin BatModeWnd (STATE 1 16) as having no
in-session activator. t339 closed the last named edge statically: no poster of
msg 0x1c01 to slot 61 exists (ships.md S58). RESIDUE STATUS: cited-dead class
(EIGHT named legs, DECISIONS.md D3 OQ-016 entry). MOVEMENT NOW = USER RULING
(accept-cited-dead on OQ-016 — the D3/OQ-016 ask in DECISIONS.md), not capture.

### Production capture rig is UP — revived 2026-12-22 under the standing D42
### order (replaces the tADJ-BRANCH-2 "STAY DOWN" default; evidence
### docs/re/_wip_tRIGREVIVE2.md; tRIG-1 re-revival 2026-12-22: TL expiry
### 2026-12-21 19:22 hit, health G:DEATH, runbook re-run verbatim -> HEALTHY
### pid 1037496 TL expiry 2026-12-24 01:25; ring banked
### work/r1/playcap/save-bank-20261222 before start)
STATUS 2026-12-19 19:22: HEALTHY — game pid 832745, TL expiry
**2026-12-21 19:22:21**, watcher 832760, ring banking at the 10 s cadence,
exactly ONE dosbox-x in /proc (cmdline carries `work/r1/vnc/session.conf`),
Xvfb :9 + x11vnc :5910 adopted (they survive dosbox deaths by the t85 design).
The game sits at its TITLE MENU and is NOT driven by the loop; the recorded
campaign (turn 1086, 26 systems, 30 ships) resumes via "Return to Current
Game" (318,333). Ring banked before revival:
`work/r1/playcap/save-bank-20261219/` (20 slots, `cp -a` so mtimes survive —
the dedup key is (slot, mtime_ns)).
STANDING ORDER (DECISIONS.md D42, 2026-12-04, verbatim: "if the loop is unable
to stand the vendor rig up itself, let's get that going so the loop can keep
working"): the loop MAY restart this rig per the runbook WITHOUT a fresh ask —
bank ring -> confirm no human VNC client (`ss -tn state established` over
:59[0-9][0-9] shows nothing) -> TERM the recorded pid (basename census, never
`pkill -f`) -> `r1_playcap_vnc.sh start` -> `r1_game_health.py` MUST print
HEALTHY with a NEW expiry before any unattended leg. Capture SITTINGS remain
user-invited events; an idle game at the title is harmless. TL expiry is the
recurring cause of death (172,800 s = 48 h, r1_playcap_vnc.sh:47): re-run this
runbook whenever health says `G:DEATH(... zero harness dosbox-x in /proc)` and
the feed age is a multiple of ~48 h — do NOT open a crash investigation.
NEW PITFALL FOUND AT REVIVAL (fixed 2026-12-19, tRIGREVIVE-2): the watcher's
startup dedup read the WHOLE `live-timeline.jsonl` (11.2 GB / 242 k rows =
159 s at 99.8 % CPU) before reading its first ring slot, against a 200 s ring
window — 41 s of margin, and it crosses zero after ~1 week of capture
(~400 MB/day), losing the earliest slots SILENTLY. Now bounded to a 32 MB tail
window (`PLAYCAP_DEDUP_TAIL_BYTES`): 0.46 s, ring coverage proven, failure
direction flipped from unrecoverable slot-loss to a survivable duplicate row.
SECOND PITFALL (same iteration): `r1_playcap_vnc.sh start` only (re)launches the
watcher inside its `if ! alive dosbox` branch, so a watcher that dies under a
LIVE game leaves health reporting `W:NOWATCHER` with a healthy game — use
`scripts/r1_playcap_watch_relaunch.sh`. And the `pkill -f` trap above recurses:
a kill loop that substring-matches `/proc/<pid>/cmdline` for
`r1_playcap_watch.py` matches the MATCHER'S OWN cmdline and SIGTERMS the
executing shell. Match `basename(argv[0])` and exclude `os.getpid()`.

### OQ-CARGO AI landing-site chooser (BLOCKED-static, default in force)
Chain CLOSED except the picker (income-law.md S13.5): cargo placement = EVENT 4
with +0xae from EVENT 8's FUN_0003a880 converter, legality re-gated FUN_0003830c
(rule G). Missing: who picks the AI's landing COORDS. get_xrefs_to(0x3aa0a)=0,
byte scan '0a aa 03 00'=0, operand scan=0 — handler reached ONLY via a
data-resident table (t44, 2 rounds, stopped per no-spiral rule). Closing needs
a whole-image DATA scan for table-shaped dword runs + call-shape validation —
beyond a bounded recipe. Default: rewrite places arrival CBs by the uniform
non-rock picker draw (campaign.cpp seedColonyBaseColony; consistent with
rule-G-exempt CB + 26% barren + ranks 4/40).

### Per-ship build/redesign path (BOUNDARY by decision, t209/t210/t256c law)
The rewrite models fleets as aggregate vectors; the vendor's per-ship order
states (kind 1..5, Invasion-Module carriers in 480 ships, per-ship gizmo
inventory) are observable in the ORIGINAL and NONE is representable without a
per-ship sim (t256c census, 62,762 trusted rows). AI dossier row 16 relabelled
GAP->BOUNDARY PERMANENTLY. This is a BUILD decision, not an RE unknown:
docs/DECISIONS.md D3.

### Scripted-move capture (t48/t49 route) — DEAD (tOQ19-AUDIT 2026-11-27; was mislabelled "LIVE" and re-queued a route retired at t439)
STANDING CORRECTION: this block's "LIVE, t298 owns the next launch" header is
what made STATE.md queue tOQ19-1 (run scripts/r297_order_session.py) AFTER
REFUTED-ROUTES.md:465-467 had budget-spent the scripted-mouse class and t439
item (vii) had said "r297_order_session.py is NOT available ... must not run
it". The header was stale; the refutations were not. Full audit + all four
citations: docs/re/_wip_tOQ19-audit.md A1-A6. Do NOT re-queue any scripted-move
session for OQ-019: t319/t320 pump, t322 mouse, t323 activation, t324 class
table are each binding, and DECISIONS.md D7 defers the row to USER ruling
(D2 + accept cited-dead; t329 S4 draft stays DO-NOT-APPLY).
Historical: the corpus CANNOT supply flight (t49: 484 saves, zero state-4, zero
movement, zero item-23 landings; t58 scripted-fresh null too), and st4 is a
DWELL state invisible at 10 s ring cadence (t265 law). The route that closes
OQ-019's sugar-cube residue is ONE scripted session: click own ship, click
lane-adjacent destination, End-Turn x2, read per-autosave coords from the ring.
Capability proven end-to-end t297 (drive plumbing clean; session died at its
own picker bug — owner==0 filter, fixed). The live choreography authority is
docs/re/_wip_t297.md S1 (msg-4 router re-read) + ships.md S24/S25; the driver
is scripts/r297_order_session.py (venv python!). GATE: End Turn ONCE before
picking (owner-0 fleet has no kind-4 ship at t=1086; slot 8 lands at t=1087).
Do NOT re-run corpus mining for this — t49/t58/t265 closed that class three
times.

## Sentinel park log (t349+; one line per parked iteration — checks per STATE.md NEXT)
- 2026-11-09 t349: parked, no trigger. Sitting check NEGATIVE (400 KB tail-seek,
  16 lines, newest turn 1086; ring rotation only — newest save 51.sav
  2026-11-09T04:52:29.856 ns, game pid 1555 HEALTHY, TL expiry 2026-11-11 01:07).
- 2026-11-20 t438: final-verify iteration, gate/audits/suite all green
  (466/0). GAME DEAD since feed stop ~2026-11-12 06:45 (GAME_DEAD.txt
  11:31:10; pid 107664 gone; TL expiry 2026-11-11 01:07 is the leading
  cause per t277 — NO crash investigation). Ring banked by this iteration:
  work/r1/bank-t438-ring-2200 (20 slots, 43M, newest 60.sav Nov 14 12:33).
  Relaunch queued as t439 (recovery SOP per this file's t277 block). Best
  default proceeded under: local-commit-only delivery (git remote -v empty).
  No D1/D2/D3 ruling: DECISIONS.md mtime 03:31 (pre-t348-commit), no USER:/RULING
  markers, post-commit find -newermt shows only capture/loop artifacts.
  decision-sheet.md 03:40 = t347 generator output, not an annotation. NEXT stays
  the WAIT-TRIGGER sentinel verbatim; no research task invented (t178).
- 2026-11-09 t350: parked, no trigger. Sitting check NEGATIVE (400 KB tail-SEEK,
  16 lines, newest 54.sav, turn field 1086 on 16/16 records == corpus floor;
  timeline 8,808,297,699 B, growth = ring rotation only). Production :9 HEALTHY
  (pid 1555 up 03:53, TL expiry 2026-11-11 01:07, watcher 1575, saves at
  05:00:30). No ruling: DECISIONS.md 03:31 / decision-sheet.md 03:40 both pre-date
  the t349 commit 04:56:55, `grep -i USER:` in DECISIONS.md = zero hits, and the
  post-commit find -newermt sweep (22 files) is only docs/re/* regeneration
  timestamps + work/r1/loop + dosbox.log — no hand-edited file anywhere. NEXT
  stays the WAIT-TRIGGER sentinel verbatim; +0x0a hunt not re-opened (t348(1)-(3)
  binding); no research task invented (t178).
- 2026-11-09 t351: parked, no trigger. Sitting check NEGATIVE (400 KB tail-SEEK,
  16 lines parsed, turn field 1086 on 16/16 records == corpus floor; timeline
  8,809,340,543 B, newest ring saves 59.sav 05:07:10 / 60.sav 05:04:00 — growth
  = ring rotation only). Production :9 HEALTHY (GAME_HEALTH_LIVE: game pid 1555
  up 04:00, TL expiry 2026-11-11 01:07:10, watcher 1575, ring 46.sav age 4s).
  No ruling: DECISIONS.md mtime 03:31:41 and decision-sheet.md 03:40:49 both
  pre-date the t350 commit 05:03:50; grep -i 'USER:' DECISIONS.md = 0 hits;
  per the t350 guardrail the post-commit find sweep (STATE.md/BLOCKED.md = t350's
  own writes, docs/re/* + attribution.tsv + loop logs = gate regeneration) is
  interpreted ONLY via `git status --porcelain` = EMPTY, so no hand edit exists.
  NEXT stays the WAIT-TRIGGER sentinel verbatim; +0x0a hunt not re-opened
  (t348(1)-(3) binding); no research task invented (t178).
- 2026-11-09 t352: parked, no trigger. Sitting check NEGATIVE (400 KB tail-SEEK,
  17 records parsed with json, turn field 1086 on 17/17 == corpus floor; timeline
  8,810,407,088 B, newest tail record file=60.sav; ring saves rotating at the
  10 s cadence — 60.sav mtime 05:14:00). Production :9 HEALTHY (game pid 1555,
  TL expiry 2026-11-11 01:07:10, watcher 1575, ring age 5s). No ruling:
  DECISIONS.md mtime 03:31:41 and decision-sheet.md 03:40:49 both pre-date the
  t351 commit 05:10:33; grep USER:/ANSWER:/RULING/RULED over DECISIONS.md hits
  only the author's own ask-text (lines 13/80/85/94), decision-sheet hits are the
  generator's disposition column; post-commit sweep = gate-regenerated docs/re/*
  only and `git status --porcelain` EMPTY per the t350 guardrail — no hand edit.
  NEXT stays the WAIT-TRIGGER sentinel verbatim; +0x0a hunt not re-opened
  (t348(1)-(3) binding); no research task invented (t178).

- 2026-11-09 t353: parked, no trigger. Sitting check NEGATIVE (400 KB tail-SEEK,
  16 records parsed with json, turn==day==1086 on 16/16 == corpus floor; timeline
  8,811,378,829 B, newest tail record field file=58.sav; on-disk ring 58/59/60.sav
  05:20:21/:31/:41 = 10 s rotation, not play). Production :9 HEALTHY: dosbox-x pid
  1555 up 04:13:36 (-time-limit 172800, TL expiry 2026-11-11 01:07), watcher pid
  1575 r1_playcap_watch.py --no-exit, health 'ring 45.sav age 0s'. PATH NOTE: the
  health file is work/r1/loop/GAME_HEALTH_LIVE.txt, NOT work/r1/GAME_HEALTH_LIVE.txt
  (t351/t352 LANDED blocks cite the latter path; the file there does not exist).
  No ruling: DECISIONS.md mtime 03:31:41 and decision-sheet.md mtime 03:40:49 both
  pre-date the t352 commit 5af066b 05:17:00; grep -i -E 'USER:|ANSWER:|RULING|RULED|
  user replied' DECISIONS.md = 4 hits, all the author's own ask-text (D1 header L13,
  'if undecided' L58, status lines L80/85/94); the 59 sheet hits are the t347
  generator's own disposition column. git status --porcelain EMPTY (t350 guardrail);
  post-commit find -newermt sweep = gate-regenerated docs/re/{gizmos,economy,modules,
  fnt,text}.md only. NEXT stays the WAIT-TRIGGER sentinel verbatim; no research task
  invented (t178); +0x0a hunt not re-opened (REFUTED t348(1)-(3)); game/ untouched.
- 2026-11-09 t354: PATH FACT banked (the only deliverable this iteration — see
  the t354 LANDED block in STATE.md for the full account). Short form: the
  decision sheet lives at work/r1/shp_png/decision-sheet.md and has NEVER
  existed at docs/decision-sheet.md (t354 stat: no such file; git ls-files =
  zero hits under docs/). Prior sentinel scripts t348-t353 are untracked and
  gone, so what they actually watched is unrecoverable — their park lines
  report sheet mtime 03:40:49 which matches the REAL file, but trigger
  fidelity is UNVERIFIABLE. (STATE.md NEXT has always named the real path
  work/r1/shp_png/decision-sheet.md — do NOT assume the old sentinels
  watched docs/; t354 briefly did and was wrong.) t354 sentinel (work/r1/sentinel_t354.sh,
  untracked — logic restated here so it survives): watches the REAL path,
  trigger = mtime > 03:40:49 baseline OR git-diff-vs-HEAD OR any
  *ruling*/*reply* file in git status --porcelain; 60 s poll, 45 min cap.
  LESSON: stat a watched path at authoring time — a sentinel on a missing
  file reads 'no change' forever, silently. CORRECTION after the run: the
  STATE.md NEXT text always named the RIGHT path (work/r1/shp_png/...); the
  phantom docs/ path was t354's own misreading of the park lines, which cite
  the sheet by bare filename. The t354 sentinel therefore watched the real
  file and its negative IS valid ruling evidence.
- 2026-11-09 t354: parked, no trigger. Sitting check NEGATIVE (400 KB
  tail-SEEK, 16 records parsed with json, turn field 1086 on 16/16 == corpus
  floor; timeline 8,819,223,860 B, growth = ring rotation only — tail field
  files 53/54/55.sav are ring slots, not play). Production :9 HEALTHY:
  dosbox-x pid 1555 up 04:22+ (-time-limit 172800, TL expiry 2026-11-11
  01:07:10), watcher 1575, health 'ring 47.sav age 4s' (health readout path
  confirmed: work/r1/loop/GAME_HEALTH_LIVE.txt). Ruling check via the t354
  sentinel (45 min, 60 s poll, watched the REAL sheet path
  work/r1/shp_png/decision-sheet.md + *ruling*/*reply* files + git diff vs
  HEAD): TIMEOUT, no trigger; re-confirmed after exit — sheet mtime still
  03:40:49.800 (t347 generator output), git status = own docs/BLOCKED.md
  edit only. No row moved strict-close; ledger stays 16/3 (OQ-005/016/019
  all user-gated). NEXT stays the WAIT-TRIGGER sentinel verbatim; +0x0a hunt
  not re-opened (t348(1)-(3) binding); no research task invented (t178);
  game/ untouched.
- 2026-11-09 t355: parked, no trigger. Sitting check NEGATIVE (400 KB
  tail-SEEK, 16 records, turn 1086 on 16/16, newest tail file=50.sav; timeline
  8,820,053,395 B — growth vs t354 baseline is ring rotation only). Ruling
  check NEGATIVE pre-launch (DECISIONS.md 03:31:41.300 + sheet 03:40:49.800
  unchanged, porcelain empty, no *ruling*/*reply*, grep USER: = 0). Ran the
  t355 poller (sentinel_t355.sh, 60 s poll, 45 min cap, launched via
  terminal(background=true) — nohup is rejected by the tool harness): TIMEOUT,
  no trigger; post-exit re-confirm mtime unchanged, pid 1555 alive. Production
  :9 HEALTHY (pid 1555 up 05:12+, TL expiry 2026-11-11 01:07:10, watcher 1575).
  No row moved strict-close; ledger stays 16/3. NEXT stays the WAIT-TRIGGER
  sentinel verbatim.
- 2026-11-09 t356: parked, no trigger (EIGHTH consecutive park). Sitting check
  NEGATIVE (400 KB tail-SEEK, 16 records, turn 1086 on 16/16, newest tail
  files 44/45/46.sav; timeline 8,827,874,725 B — +7.8 MB vs t355 baseline is
  ring rotation only). Ruling check NEGATIVE pre-launch (DECISIONS.md
  03:31:41.300 + sheet 03:40:49.800 unchanged, porcelain empty, no
  *ruling*/*reply*, grep USER: = 0 on both docs). Ran the t356 poller
  (sentinel_t356.sh, 60 s poll, 45 min cap, terminal(background=true,
  notify=true), session proc_9913cfae18a0): TIMEOUT:no ruling after 45min;
  post-exit re-confirm both mtimes unchanged, porcelain showed only the
  session's own _wip_t356.md. Production :9 HEALTHY (pid 1555 up 06:54:39,
  watcher 1575, TL expiry 2026-11-11 01:07:10, ring 56.sav age 4s). No row
  moved strict-close; ledger stays 16/3. NEXT stays the WAIT-TRIGGER sentinel.
- 2026-11-10 t368: parked, no trigger. BRANCH 1 (sitting) NEGATIVE on the LIVE
  RING, not the feed: the timeline watcher (pid 1575) DIED ~2026-11-09 17:26
  (GAME_HEALTH_LIVE.txt 'UNHEALTHY | W:NOWATCHER(feed not banking)', feed mtime
  17:26 with ZERO bytes growth vs baseline) while the game kept autosaving — so
  the tail-seek law was BLIND for ~14 h. New primitive scripts/t368_ring_turn.py (moved from work/r1/ at t373)
  (read-only; unzips each ring .sav, cached-anchor base, r1_slot turn scalar):
  20/20 slots turn=1086 at 07:2x AND again at 08:0x (turn monotonic => no play
  crossed a turn boundary in the dead window). BRANCH 2 (ruling) NEGATIVE
  pre-launch, mid-poll, post-exit: DECISIONS.md mtime 2026-11-10 06:23:41.040 ==
  baseline exactly, git diff empty, porcelain = only this session's own files,
  no *ruling*/*reply* (three vendored dosbox-x clock_reply.h hits are tracked
  macOS headers, cannot fire the porcelain-based grep). Poller
  sentinel_t368.sh (proc_6d442daa5692, pid 102048) exit 0
  'TIMEOUT:no ruling after 45min'. BRANCH 3 taken: this line. Production :9
  ALIVE (pid 1555 etime 1-06:50, TL expiry 2026-11-11 01:07:10) but WATCHER
  STAYS DOWN — relaunch deliberately NOT done (F6: not the task; two-writer
  law; harness/user call). Ledger 17/2 unchanged, strict-close honest negative.
  NEXT = same sentinel (RING-FIRST), TAG FIXED: 'NEXT WAIT-USER-RULING t369 —'
  (field 2 must match WAIT* — see WIP F8: written 'NEXT t368 —', the scheduler's
  field-2 tag read as a QUEUE TASK and TRIGGER C armed this very session,
  loop.log:289885 'queue drain (t366 -> t368)' — the t243 self-arm class reborn
  via 'rewrite verbatim' keeping words but incrementing the number; validated
  with the scheduler's exact awk => never arms; wake routes dirty/LOOPSTEER/
  FORCE_RUN/IDLE_GATE=1 are tag-independent, none lost). work/r1/
  sentinel_t369.sh pre-staged (copy, baselines unchanged).
## R1 runbook (mandatory safety invariants — a run without them is a bug)
Route: scripts/r1_savestate.sh (+ r1_sav_scan.py per-run base B; NEVER hard-code
B; member = physical + H, H=136 for dfsg 2025.02.01, re-derive per build — the
off-by-H class cost t286 a whole thread). Deep capture: r1_deepcapture.sh.
Scratch debugger sessions: docs/re/dosbox-debugger.md operating rules.
Enforced statically by gate 3n/3n3.
- dosbox NEVER mounts pristine game/ — scratch copy under work/r1/ only.
- ONE dosbox-x per ring dir (two-writer law t266: a second writer corrupts
  evidence AND freezes the game). Scratch ALWAYS gets its own ring dir.
- HEADLESS: output=x11 under Xvfb for anything needing vblank autosave (the
  host-clock autosave is checked at vblank — dummy video = no saves);
  nosound=true; stdin=/dev/null. Background shells need DISPLAY=:9 injected
  explicitly (xsend fails SILENTLY otherwise; xsend arg1 = WINDOW TITLE, not
  display — t290).
- TL: launch TL=172800 (r1_playcap_vnc.sh default; NEVER 28800 — the runaway
  guard killed 18 of 33 logged sessions at 28810-28820 s with exactly 2880
  autosaves, and dosbox-x emits NO farewell line, so poll /proc, t277). Before
  any unattended leg > ~40 h: bank ring -> confirm no human VNC client -> TERM
  the recorded pid -> start -> health check shows the new expiry (SOP:
  docs/re/selfplay.md t277). A dead session with ~2880 saves per 8 h of life
  died of TL expiry; do NOT open a crash investigation for it.
- KILL BY RECORDED PID ONLY. `pkill -f` / `pgrep -f` match the searching
  shell's OWN command line (killed this project's shell twice); `pkill -x
  dosbox-x` does not discriminate INSTANCES (froze production once, t267) — the
  pre-t267 advice "kill ONLY pkill -x dosbox-x" is RETRACTED. Structured
  matching instead: parse `ps -eo pid=,args=` in Python, compare
  basename(argv[0]) == 'dosbox-x'. SIGKILL a softlocked dosbox (SIGTERM pops
  its own quit-confirm with (Yes) as the DEFAULT — a stray Enter kills it).
- NEVER loadstate a bank to resume work (input-dead-on-load, t261: the softlock
  class lives INSIDE the save; loadstate GUI path itself works, t260).
  Production resumes via title 'Return to Current Game' (318,333) — and the
  live state lives in the RING, not RESUME.GAM (t259 law).
- CADENCE LAW (19 runs): autosave period CONSTANT 10 s; turn advance NEVER
  automatic (14 idle runs hold turn constant); each NEXTTURN click landing ON
  THE STRATEGIC MAP advances exactly +1 (modal views SWALLOW clicks). Schedule
  by TIME, verify by TURN number; a turn straddles 1-3 slots, slots rotate
  41..60 cyclically. Ring holds ~200 s — bank before restarts + every ~30 turns.
- DRIVE-CLASS LAW (t285, docs/re/driver-selfharm-t285.md): detect the title menu
  FROM THE SCREEN before any click (orange-frac gate, assert_on_map); 2
  consecutive no-advance presses = STOP-AND-LOOK; NEVER Escape at the bare map
  (it exits the campaign to title while the ring keeps autosaving — RAM guards
  go blind). All three implemented in r1_t261_drive.py, verified 64 clean turns.
- OOM LAW: live-timeline.jsonl ~6.4 GB — read ONLY via r1_stream.py, a <=400 KB
  tail-scan, or r214_triage.py. json.loads over the file OOM-killed a whole tmux
  scope at 13.4 GB RSS (t251).
- TIMELINE-MINING LAW (t214): event COUNTS come only from
  r1_stream.observations(trust=True) — the capture dir accumulates watcher
  instances (4 live at t214, 12 historically), raw counts are writer-
  multiplicity garbage (4.26x overall, ~12x locally). Run r214_triage.py before
  mining any fresh sitting. t273 adds: owner INDEX byte +0x56 (NOT handle
  u16+0x54), and stale-echo pairs mint phantom deltas — per-segment trust only.
- WRITER CENSUS (t215): presence != writerhood — count /proc/<pid>/fd symlinks
  resolving to the capture file. Retiring orphans is a supervised decision.
- NO-SITTING CORROBORATION (t215/t216): also check the save axis (find ...
  -name '*.sav' -o -name '*.gam' with %T@ sorted desc); name the newest save by
  full ns, never wall-minute (10 s error bar).
- exit codes: 0 = base derived / formulas upgraded; 1 = normal negative, record
  ONE line, no in-turn retry; 2 = harness bug, fix it.

## Closed-as-dead capture routes (full trail: docs/REFUTED-ROUTES.md)
- external ptrace tracer: dosbox-x makes itself untraceable (ATTACH/SEIZE EPERM
  within 2 s) — dead on this box. SUPERSEDED for watchpoint work by the
  debugger build (docs/re/dosbox-debugger.md); do NOT re-probe ptrace.
- dfsg dosbox-x debugger: no command set at all (t272, every route measured).
  Superseded by the master build — verify the NEW binary, don't re-litigate.
- static absolute-base schemes: four refuted, fifth forbidden — the runtime
  pointer law (OQ-011 CLOSED) is the answer.
- title-menu glyph readouts (t57): the only density readout is glyph-rendered
  (R13), no needle exists — closed to default stars=50, do not re-probe.

- 2026-11-21 tNG-B c3 TRAP (harness, not a blocker): scripts/tNGB_b3_anchor.py
  with NO argument runs its DEFAULT input /tmp/tNGB_density/rung0.png, which
  goes STALE across cycles — it read RED (species 76.0 < 87.0) against the
  pre-default-fix capture while the fresh spec0.png read GREEN (88.8 @(0,0)).
  ALWAYS pass the current capture path explicitly. Proceeding default: the
  anchor verdicts quoted in STATE.md are fresh-capture-only. ALSO resolved
  this cycle (not a trap, a re-scope): the tNG-B gate line "starfield spin
  AXES correct per dial" cannot apply to the New Game screen (no dials —
  wheels only; kNewgameControls is 3 wheel zones). The dial law is t416/t425
  (closed for the GALAXY MAP; the user's axis complaint was the map dial);
  the spin-axes leg rides tGM-B ("starfield control buttons behavior").

- 2026-11-21 tNG-U TRAP (harness): PIL Image.crop box is (l,t,r,b) with r,b
  EXCLUSIVE — crop((1,1,642,482)) is 641x481, NOT the numpy law
  im[1:481,1:641] (640x480). The browser-shot crop in
  scripts/tNGU_composite.py is (1,1,641,481); any new side-by-side must use
  that or trip the size assert (which exists precisely to catch this).
  Related: t441's "ours (W,H) n=" dims come ONLY from --log dimscheck lines
  (app log); a composite built without the log arg truthfully prints
  "None n=0" — verdicts unaffected, but pass the log for a gradeable strip.

## PITFALL tNGS3 (2026-11-22; CORRECTED tADJ-BRANCH 2026-11-30): the bundled
## x11vnc is DEAD **WITHOUT ITS LIB PATH**, not dead full-stop.
  work/r1/localdeb/root/usr/bin/x11vnc fails at bare exec:
  "error while loading shared libraries: libvncserver.so.1" (verbatim in
  each dbg-*/x11vnc.out). MEASURED 2026-11-30: the libs SHIP alongside it at
  work/r1/localdeb/root/usr/lib/x86_64-linux-gnu/{libvncserver.so.1,
  libvncclient.so.1}; `LD_LIBRARY_PATH=<that dir> .../x11vnc -version` prints
  "x11vnc: 0.9.17 lastmod: 2025-04-11" RC=0. scripts/r1_playcap_vnc.sh:158
  exports exactly that path, which is why production playcap always worked.
  No system x11vnc exists (dpkg: neither `x11vnc` nor `libvncserver1`).
  Consequence of the bare-exec failure IN A HAND-LAUNCH (scratch session that
  skips the playcap script): every scripts/r287_vncinput.py move/click/key is
  a SILENT NO-OP (connect fails or never lands) and captured frames stay
  byte-identical — diff _raw shots before blaming the game. Runbook: either go
  through r1_playcap_vnc.sh, or export the lib dir yourself. Prefer anyway:
  xsend warp-clicks via the debugger session's send(["click", x, y]) channel
  (t292 law; works on a fresh private Xvfb with no stale hover; this is what
  tTITLE-WITNESS used). r287_vncinput.py now honours RFB_PORT env (default
  5910, the production port, unchanged for existing callers).
## PITFALL tNGS3: NEVER `pkill -x Xvfb -u <user>` — it matches production
  Xvfb :9 as well as scratch displays. Kill by DISPLAY-specific pid
  (pgrep -f "Xvfb :97") instead. An -u kill on 2026-11-22 took production
  down mid-iteration (recovered via r1_playcap_vnc.sh start). THE --older
  VARIANT IS EQUALLY DEAD: `pkill -x Xvfb -u $USER --older 3600` (tPL-V1f,
  2026-11-24) was meant for stale witness Xvfbs and STILL killed production
  :9 (dosbox 1470999 gone 00:01:33, t277 golden farewell; recovered via the
  t439 pattern, new pid 1623906). Age is not an identifier — production has
  been up LONGER than any scratch display. There is no safe predicate
  variant of this command; PID only.

## 2026-12-08 tSYS2-HOVER — CONCURRENT HERMES SESSION CLOBBERS docs/STATE.md
MEASURED: while this iteration wrote STATE.md (14:42-14:44), a SECOND live
hermes session (pgrep: `hermes chat --query-file work/r1/loop/prompt-581.txt`
pid 3443027 started 09:43 AND a resumed session pid 3432356) committed
0177b322 (14:38) and 07cc2fdb (14:46) and rewrote docs/STATE.md at 14:47:59
from ITS OWN pre-rotation view — destroying this session's NEXT-ACTION
rewrite and LANDED block, and re-introducing a LANDED block my rotation had
already archived (the archive then held the block twice; deduped by hand,
verify_rotation.py OK after removal).
DEFAULT TO PROCEED UNDER: (1) write STATE.md and COMMIT IN THE SAME BREATH,
then verify `git show HEAD:docs/STATE.md | grep <your LANDED id>` — if gone,
re-apply and re-commit; (2) verify_rotation.py against a pre-rotation copy
catches the double-move; the fix is deleting the byte-identical duplicate
from docs/LANDED-ARCHIVE.md (archive is append-only but a duplicate is
provably lossless to remove — diff the two copies first). ROOT FIX (not this
iteration's task): the loop harness must not run two sessions on this repo
concurrently — one prompt-581 run was still alive 5.5 h after start while
another session was launched; whoever owns the harness should serialize
launches or lock docs/STATE.md.

## 2026-12-13 tPUSH6 — PUBLIC PUSH BLOCKED: THE GITHUB TOKEN IS DEAD
MEASURED: the push gate ran end-to-end green (export /tmp/pubpush-tpush6c
tip 2fd4392b fast-forwards public main 84af3ef by 87 commits; vendor-free,
identity-uniform, 0-warning build, data-less suite 926/471-skip/0-fail) and
the push itself died on auth. The fine-grained PAT at ~/.config/gh-pub-token
(Nov 12 file, github_pat_1...) returns HTTP 401 "Bad credentials" against
api.github.com/rate_limit while the unauthenticated control returns 200 —
the token EXPIRED (it worked for the tPUSH5 push on 2026-12-07). SSH is no
fallback: port 22 to github.com and 443 to ssh.github.com both time out from
this box. The askpass plumbing is proven good (probe logged both Username
and Password prompts served from the file; both GitHub usernames tried —
weylandsmith and x-access-token — get the same 401).
DEFAULT TO PROCEED UNDER: everything the push was going to ship is committed
on local main and re-exportable deterministically; the next iteration with a
fresh token (contents:write on weylandsmith/ascendancy-rewrite, replace the
file mode 600) completes the push in one command per docs/re/_wip_tPUSH6.md
P4b — re-read the lease sha live first. Do NOT re-run the whole gate from
scratch: export + verify legs are recorded in _wip_tPUSH6.md and only need
re-running if local main moves past the recorded head.

## PITFALL tNOTATION-1 (2026-12-21, tP9MUSICCYCLE-2): work/ascend_restored.bin
## carries data immediates in TWO notations — a census that maps both through
## `linear = 0x242000 + ds_off` is wrong by 0x82bb0 and silently reads BSS zero.
MECHANISM: scripts/r1_restore_sites.py rewrites a loader-RELOCATED data-segment
immediate into payload-file-offset notation (`rv - P0`, payload 0x82bb0 <-> DS 0)
and leaves an unrelocated one as its link-time DS offset. The value alone cannot
tell the two apart, because DS offsets legitimately exceed 0x82bb0 (the core
pump's tick counter is DS 0xa2044). Proof pair, same address DS 0x6a54, same
function, both renderings in the same image:
    0x54c1e  restored `mov si,[0x6a54]`    runtime `mov si,[0x248a54]`   (KEPT)
    0x54c5a  restored `mov ax, [0x89604]`  runtime `mov ax, [0x248a54]`  (rewritten)
    0x54c81  restored `mov [0x89604],si`   runtime `mov [0x248a54],si`   (rewritten)
COST PAID: the whole of tP9-MUSICCYCLE's first pass — "the pump's last-tune word
is 0 in 1304/1304 saves" and "DS 0x6a54 has no absolute store anywhere" are one
and the same artifact (0x242000+0x89604 = 0x2cb604, a BSS hole). Corrected in
docs/re/audio.md S8 and docs/re/_wip_tP9MUSICCYCLE.md F9.
RULE: decode data immediates from the SAVE's runtime code bytes — a relocated
site reads >= 0x242000 (DS = v - 0x242000), an unrelocated one reads < 0x82bb0
(DS = v). Witness tool: scripts/tP9MUSIC2_runtime_disasm.py (disassembles the
pump from a save); writer-census template scripts/tP9MUSIC2_writer_census.py
(both notations, absolute + base-relative).
FAILURE SIGNATURE to grep your own conclusions for: "field X reads 0 in N/N
saves AND no absolute-address writer for X exists". Both halves of that pair are
the same bug until a runtime-byte decode says otherwise.
SUSPECT SCRIPTS (read the restored image for data immediates; their conclusions
stand only if their targets were never rewritten — re-check any that reports the
signature above): scripts/r1_t108_disp32_audit.py, r1_t86_write_census.py,
r1_t107_writers_full.py, r1_t106_writers.py, r1_0x54_writer_sweep.py.
AUDITED 2026-12-21 (tNOTATION-1-AUDIT, docs/re/_wip_tNOTATION1AUDIT.md): the
five are adjudicated and every banked claim they carry SURVIVES, but for a
reason that was not known then — a [base+disp] displacement is a record FIELD
offset, which the loader never relocates, so this pitfall cannot touch it. Only
r1_t108_disp32_audit.py (absolute disp32) is exposed here, and its two surviving
claims re-derived from runtime bytes hold (ds:0x7458e has exactly 2 store sites,
0x21aa0/0x52cc6; all 277 sites for that field are KEPT-notation so the scan
could not have missed one). One claim NOT made by those scripts WAS wrong and is
retracted: "Writer of 0x895c2: ZERO direct writers" (docs/re/_wip_t434.md) —
0x895c2 is payload notation for DS 0x6a12, whose writer is 0x51db7.
TWO FURTHER DEFECTS FOUND BY THAT AUDIT, both stricter than this pitfall:
  (a) THE RESTORED IMAGE CANNOT BE DISASSEMBLED. A linear capstone walk of
      work/ascend_restored.bin over [0x14bb0,0x82bb0) lands on 4592 absolute-form
      sites and MISSES known-real ones (0x47dcd `mov cl,[0x7458e]`, 0x54c1e
      `mov si,[0x6a54]`) because r1_restore_sites.py rewrites every differing
      ALIGNED u32 including ones inside instruction bodies (53 such sites). So
      ANY census that disassembles the image is unreliable for ANY absolute-disp
      question, not only relocated immediates. Sound method: decode from the
      save, then read the image u32 at the site the runtime decode names.
  (b) r1_t106/t107 GENERATE SIB FORMS WITH scale=00/index=100 ONLY, so they can
      emit [base+disp] but never [base+index+disp] — they missed 9 of 27 writers
      to +0x1c0, and the 9 missed were the relation-MATRIX cell writes
      themselves (0x4562f, 0x45641, ...). Independent authority for
      "[reg+DISP] has no writer": scripts/tNOTATION1_writes.py (decodes the
      save's runtime code bytes, enumerates no opcodes, reports [esp+disp] stack
      slots separately). Also scripts/tNOTATION1_map.py (whole-span notation
      census + --reloc-list hazard set), tNOTATION1_sitetab.py (per-site
      KEPT/RELOCATED table -> work/tNOTATION1_sites.tsv), tNOTATION1_field.py
      (per-DS-field writer census + value across all saves).
BOUND ON THE BLAST RADIUS (measured, 4726 absolute sites, save 55.sav): 4224
KEPT / 449 RELOCATED / 53 anomaly, and EVERY relocated site has a true DS <
0x82bb0 (range 0x17f..0x9c54). The bug therefore only HIDES sites, it never
invents them: a census of a HIGH DS field (>= 0x82bb0) cannot pick up a low
field's relocated sites. High-DS zero-readings (0x9f100, 0xa200c, 0xa2044) are
safe from false positives; the false-NEGATIVE direction is the one to fear.
SECOND INSTANCE, SAME BUG, SAME DAY: handler 0x26f60's race-theme index byte is
DS 0x6775 (runtime 0x248775), NOT the DS 0x89325 the restored image shows; with
the corrected byte the handler matches the observed race11 tune 120/120, where
the wrong byte had predicted a tune no save holds.

- 2026-12-29 tALTCHORD-X TRAP (harness, not a blocker): run rotate_landed.py
  ONLY AFTER the LANDED block text is final. verify_rotation.py compares the
  pre-rotation copy against STATE+archive BYTE-VERBATIM, so editing the newest
  block after rotating makes the verifier report that block as "moved but not
  byte-verbatim" (it was in STATE at copy time, and it is not in the archive).
  The rotation itself is fine — the moved block sits verbatim in
  docs/LANDED-ARCHIVE.md — but the FAIL is indistinguishable from a real
  glue/corruption failure without re-deriving which block actually moved.
  Recovery used here: rebuild a pre-rotation copy from the CURRENT STATE blocks
  plus the one archive block rotation reported moving, then re-run the verifier
  (VERIFIED ROTATION OK, 1/1 verbatim). Cheaper: finish prose, then rotate.
