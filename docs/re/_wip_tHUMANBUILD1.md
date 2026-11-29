# tHUMANBUILD-1 — NO AUTO-BUILD FOR THE HUMAN PLAYER (D37 item 1)

User law verbatim (playtest 4 on b597ba8): "I queue up a structure and a
technology on the first turn, click continuous advance, it stops the counter
on day 30 ... with an event popup, I can't build anything more yet because
there's no free population, I continuous advance again, then it stops the
counter with another event for free population when one becomes available.
Then I manually select the next project - it shouldn't auto-build for the
human player."

## S1 — ROOT CAUSE CONFIRMED AT THE CODE SITE (2026-11-29, verified before edit)

rewrite/src/game/campaign.cpp:29-30 `kBuildOrder[] = {{Factory,2},{Laboratory,1},
{Agriplot,2},{Shipyard,1}}` — OUR documented-default stand-in pick policy.
campaign.cpp:1481-1498: inside the selector region of the per-planet build
loop, `int pick = -1; if (!aiPick) { for (const BuildStep& step : kBuildOrder)
{...} }` — the stand-in runs for the HUMAN player (aiPick == (o != kPlayer),
campaign.cpp:1306). That is exactly the "automatically queued up more
structures ... built three more while continuous advance ran" symptom.

Our OWN cited law already forbids it (steer-cited, re-verified present):
- docs/re/planets-ui.md:772 and docs/re/income-law.md S-T341/S-T342: the
  vendor selector caller FUN_0003ea54 gates the LOCAL race's planets on
  planet-record +0x5a != 0 (all owned human planets read 0) — the selector
  NEVER runs on human planets.
- Corpus witness t342: 144,302 pending owner-0 rows over 3,324 saves, ZERO
  complete-then-requeue transitions (AI positive control fires 180).
- retractions.md:78 records the retraction of the earlier "human auto-reserve"
  lead (owner-1 misattribution).

So the human branch is a double violation (RE law + user law).

## S2 — AUDIT OF THE OTHER kBuildOrder SITES (steer: campaign.cpp:1145, :1822)

- campaign.cpp:1145 — COMMENT ONLY ("The rewrite keeps kBuildOrder as the
  pick policy under the SAME queue law [documented default, now
  witness-backed at corpus scale]"). No code path. Verdict: stale comment
  after this fix -> rewrite to state the no-auto-pick law.
- campaign.cpp:1819 (steer said :1822) — COMMENT ONLY, inside the tD34
  invasion-module producer; the sentence explains why a Shipyard gate was
  dropped ("some empires never complete a Shipyard under the kBuildOrder
  default"). Refers to AI empires only; the producer code (campaign.cpp:1826
  -1838) has no kBuildOrder dependency. Verdict: no human pick path; keep
  (AI-only truth).
- kBuildOrder itself: used ONLY at campaign.cpp:1483 (the human branch). The
  AI channel is t201 emergency chain + need-class scorer + tAI-LAUNCH
  shipyard branch, none of which read kBuildOrder. After removing the human
  branch, kBuildOrder has ZERO consumers -> delete the struct + table (dead
  stand-in; keeping it invites re-wiring).
- UI side: ui.cpp:2582 only READS pendingItemFor for display; the human order
  path is Campaign::orderProject (campaign.cpp:1634, fn 0x38840 cmd0 gates)
  — unchanged.
- campaign.cpp:1361 (AI shipyard channel) sets pendingItem inside the
  aiPick-gated region (branch opened campaign.cpp:1335 `if (aiPick)`) —
  AI-only, keep.

## S3 — FIX

campaign.cpp: replace the `if (!aiPick) { for kBuildOrder ... }` human branch
with `if (!aiPick) continue;`-equivalent semantics: pick stays -1 for the
human player, i.e. the human planet never arms pendingItem from the selector.
The vendor shape is stronger than "pick nothing": the selector is never even
ENTERED on human planets (+0x5a gate). But our loop's pre-selector legs
(queue tick, growth, demolish channels) model growth/notice state the
tEVENTS-1 notices depend on, so we keep running the per-planet body and
gate ONLY the pick, with the +0x5a law cited as why the pick is empty.
AI branch (t201/t202b/tAI-LAUNCH) untouched.

## S4 — PIN (test_humanbuild_thb1.cpp)

- H1: fresh campaign, human home planet, advance 200 turns with NO human
  clicks -> ps.pendingItemFor(home) == -1 every turn AND human planet item
  count grows by 0.
- H2: same run -> at least one AI planet gains items (no regression on the
  AI channel; the AI selector still fires).
- H3: orderProject on the human planet still arms pendingItem (the manual
  path works — user law "Then I manually select the next project").
- H4: after H3, completion + re-arm: the human queue does NOT re-fill after
  the ordered item completes (200 further turns, pendingItem back to -1,
  no new items beyond the ordered one).

## S5 — FIXTURE RE-KEYS (tests that relied on human auto-queue)

- test_listlabel_tll1.cpp:319, test_econres_t274.cpp:206,
  test_secondstructure_tbl1.cpp:138 — all comments flag kBuildOrder as a
  documented default; bodies may rely on human planets gaining items. Re-key
  per run log below.

## RUN LOG (2026-11-29, single session, landed)

- Code: kBuildOrder + BuildStep deleted (campaign.cpp:21-30 old -> deletion
  note); human pick branch -> `if (!aiPick) continue;` (campaign.cpp ~1491);
  buildPhase header comment + tD34 comment updated. AI branch untouched.
- Pins: tests/test_humanbuild_thb1.cpp added (H1-H4 as above), registered in
  rewrite/CMakeLists.txt. Observed witness: "thb1 H2: AI-armed turns 200/200;
  human home items 1 -> 1, pending stayed -1".
- Fixture re-keys: test_econres_t274.cpp player assertion -> pendingItem < 0
  (the T56/S-T341-342 LAW, not a weakened pin); test_listlabel_tll1.cpp P6
  auto-queue pin RETIRED per its own instruction (successor named);
  test_campaign/test_species/test_ships/test_researchview_t408 economy loops
  now drive tests/human_clicks.h (Factory -> Laboratory clicks via
  orderProject — the user's own reported opening).
- MUTATION SWEEP scripts/thb1_mutate.sh: M1 skip-inverted CAUGHT, M2
  human-re-arms-every-turn CAUGHT (163 fails), M3 aiPick-flip CAUGHT,
  M4 0x388e2-removed CAUGHT (3), M5 0x38922-removed CAUGHT (3), M6
  completion-requeues CAUGHT (22). 6/6. restore md5 verified
  d5769af4c9821b4943e5361b924063a1. TRAP BANKED: the sweep restores SOURCE
  but the build dir keeps the last mutant BINARY — rebuild before
  re-recording/re-running anything (cost one confusing PLAYTHROUGH re-run).
- PLAYTHROUGH re-recorded honestly (record_playthrough.sh): seed 2024
  Extinct t604->t405, seed 23 t497->t1224, seed 13 t536->t654, all FINITE;
  runs D/E/F green. Passive-player consequence banked in income-law.md
  S-THB1. SECOND TRAP: an orphan Xvfb :77 from a killed run makes
  record_playthrough.sh exit rc=1 SILENTLY (its `Xvfb :77 &` dies on the
  lock, `kill $APP` path aborts under set -eu); pkill -x Xvfb before
  re-recording.
- Suite: 669 tests, 0 failed (668 -> 669: thb1 adds 2, listlabel retires 1).
- NOT touched (sequenced next per steer): halt-on-event latched advance
  (item 2), popup text layout (item 4), grey-tile census (item 3).
