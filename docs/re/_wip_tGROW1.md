# _wip tGROW-1 (2026-11-30) — vendor pop-growth witness on a FRESH campaign

Assignment (STATE.md): the tBUILD-LOCK closure a28bc31 replayed OUR counter
law; the VENDOR-side witness was never run. Measure on the vendor: fresh
campaign, PLAYER-owned home world, growth counter +0x4e + pop +0x42 every
turn ~30 turns. DECIDE: pop steps every 2-4 turns at pros 1 -> our
storedProsFor is WRONG (fix + re-run tBUILD-LOCK replay + pins); steps
~50 turns at word 1 -> measured numbers into this doc, THEN queue the
KEEP-vs-SOFTEN ruling. No ruling-page item until this runs.

## Harness
- Capture: scripts/r1_adcapture.sh BOOT=900 DISPNO=93 -> work/r1/r1ad-20261130-020233
  (scratch copy work/r1/game, headless Xvfb :93, autosave=10 41-60, TL-bounded;
  golden tour 318,293 -> 600,440; campaign ENTERED t=124 by grid-hash law).
- Driver: scripts/r1_step2_drive.sh MAX_ADV=30 (End-Turn (511,67) acquired try 3;
  every press verified by the u16 turn counter — no unverified in-game clicks).
- Census: scripts/tGROW1_census.py (NEW): per checkpoint reads name,
  owner(+0x57), pop(+0x42), stored PROS word(+0x48), counter(+0x4e),
  cap(+0x4a), used(+0x4c), pending(+0x54) via IL.find_records + pointer-law
  base; CURRENT PLAYER byte read at ds:0x7458e + H (income-law S6b) instead
  of assuming owner 0; per-ck counter trajectory marks frozen boundaries.

## WITNESS #1 (checkpoints 1..10, turns 0..3, run 020233)
- word census: player-owned n=10 ALL word(+0x48)==1; AI-owned n=40 words {1,2}.
- PLAYER HOME: own0 "Vernunft I", pop 2 at every checkpoint t0..t3, word 1,
  counter trajectory 0,1,2,-,3,- (accrues +1/turn, freezes on non-accrual
  boundaries — S6c live), cap 26, used 1.
- counter-delta histogram over ALL owned planets (dt_ck, delta):
  {(1,1):3, (1,2):6, (1,3):6} — +1 = player word-1; +2 = AI word-1 + alien
  boost (S6b); +3 = AI word-2 + boost. NO planet accrues >=4/turn.
- No pop step yet (window far too short for threshold 50 at word 1).

## Interpretation so far (PRELIMINARY — pending the 30-turn run)
Word 1 on the player home with pop 2 is the SAME value the 298/298 corpus
census measured (income-law/_wip_tBUILDLOCK P1). The live fresh-campaign
witness reproduces it: +1/turn, counter 0->3 over 3 turns, pop flat — i.e.
the vendor home world does NOT step pop every 2-4 turns. If the 30-turn run
shows the wrap landing near turn ~48-50 (50 accrual turns at word 1), the
vendor law is CONFIRMED LIVE end-to-end and the KEEP-vs-SOFTEN ruling goes
to the user with these numbers.

## Run-1 post-mortem (r1ad-20261130-020233, driver r1_step2_drive MAX_ADV=30)
- step2 STALLED at turn 3 after 1 advance: its no-advance window is 2x10 s and
  it never drains popups. The screenshot at the stall was a CLEAN map with the
  counter showing 4 — presses were landing LATE (newest slots read turn 4 after
  the driver exited). Not a softlock: the turn did advance.
- Run-1 evidence (10 ck, t0..3) is REAL and banked above; the fresh-campaign
  word-1 witness is already reproduced. What run 1 lacks is the long horizon.
- TL math: r1ad BOOT seconds are consumed ~1:1 by campaign entry (~124 s) +
  ~30-50 s per verified advance. Reaching turn ~55 needs BOOT >= 2400 and a
  driver budget that outlasts it.

## Run-2 chain (scripts/tGROW1_run.sh 2400 55) — laws encoded
- r1_adcapture.sh BOOT=2400 DISPNO=93, then scripts/tGROW1_drive.py (NEW):
  per turn = drain popups (verbatim t250 OK-target law, DISPLAY-parameterised)
  -> xsend click (511,67) -> poll NEWEST autosave u16 turn (0x254e10+H) up to
  50 s; 3 consecutive no-advance strikes = STOP-AND-LOOK exit 1 (t285 law);
  35-min driver budget (ends BEFORE the capture's TL so the census reads a live
  ring). Census tGROW1_census.py re-run at the end -> tGROW1_census_final.txt.
- Decisive numbers to extract at the end: accrual cadence (player +1/turn vs
  AI +2/turn alien boost), whether the player-home wrap lands near turn ~50
  and an AI home wrap near ~25 (2/turn), and the word(+0x48) census.

## Decision frame (D35 ruling 2026-11-28, verbatim in docs/DECISIONS.md)
"NO KEEP/SOFTEN ruling is asked of the user until the vendor-side growth
witness runs (row tGROW-1). If vendor pop steps fast -> our storedProsFor
model (pop>>2 deduction / 50-wrap) is the bug; fix the law, the lock
dissolves, no ruling needed." So the ONLY two landing shapes are:
  (A) vendor player-home pop steps every 2-4 turns -> storedProsFor WRONG
      (fix campaign.cpp:858-880 + incomeAndGrow, re-run tBUILD-LOCK replay,
      pins) — NO user ask.
  (B) vendor player-home wraps at word-1 x ~50 accrual-turns (~t50) while
      AI homes wrap ~2x faster (alien +1 boost) -> vendor law CONFIRMED
      LIVE; numbers into this doc + income-law.md; THEN queue KEEP-vs-SOFTEN.

## Run-2 progress (r1ad-20261130-022410; driver crash-fix: PIL lives ONLY in
## ~/tools/revenv — system python3 has none; wrapper repointed 02:29)
- Driver healthy: turn 7->13 by 02:30:56 (~1 turn/12 s with popup drain).
- NOTE the census's per-ck series needs ck/ checkpoints; the inner r1ad
  harness checkpoints every tick independently of the driver.


## RUN-2 WITNESS (r1ad-20261130-022410, turn 55) — DECISION SHAPE (B):
## THE VENDOR PLAYER HOME DOES STEP ~50 TURNS AT WORD 1. PORT FAITHFUL.
Fresh campaign (golden tour, random map, home "Crell III"), driven turn 0->55
with per-turn popup drain + turn-verified presses (tGROW1_drive.py; 55/55
advances, zero stalls). Screen witness tGROW1_witness_t55.png: day counter
reads 00055, clean map, no popup.

RAM census at the newest autosave (turn 55, current-player byte ds:0x7458e==0):
  own name        pop word(+0x48) ctr(+0x4e) cap used
  0   Crell III    3     1          5        27   1     <- PLAYER HOME
  1   Verithil I   4     2         42        19   3
  2   Crimea II    4     2         42        21   3
  3   Gasball II   4     2         42        20   3
  4   Unterwelt I  4     2         42        22   3
[verified: read via IL.find_records + pointer law, this iteration]

READ (cadence +0x4e += word (+1 if owner != current player AND word < 4),
wrap at 50 — S6b law, now live-confirmed end-to-end):
- PLAYER HOME: word 1 (no structures, pop 3 < 4 -> pop>>2 == 0, grant floor 1
  — identical to our storedProsFor output for the same state). +1/turn was
  witnessed DIRECTLY in run 1 (counter 0->3 over turns 0..3, freezes marked).
  At t55 counter == 5 => the 50-wrap landed at ~turn 50 [inferred from the
  direct +1/turn cadence; the ring only retains t54..55 so the wrap turn
  itself is out of window]. pop stepped EXACTLY ONCE in 55 turns.
- AI HOMES: word 2, +3/turn (2+boost 1) or +2 (1+boost) per run-1 histogram;
  pop stepped TWICE by t55 (2->3->4), counter 42 mid-climb. The player-vs-AI
  asymmetry the port encodes as `o != kPlayer && pros < 4`
  (campaign.cpp:1075) is REAL and live-witnessed.
- ANSWER TO THE D35 QUESTION ("would it make sense for the original not to
  let the player build after the first one?"): the vendor behaves exactly
  like our port — home pop 2, CB UPOP1 + Factory UPOP1 -> used == pop ->
  nothing orderable until the ~t50 step (and the AI, at +2..3/turn, reaches
  pop 4 by the same day). Whether to KEEP that or SOFTEN it is now the
  user's call with these numbers (docs/DECISIONS.md D39). No port bug found;
  NO code change lands this iteration.
- HONEST LIMIT: one campaign, one species (random), player home only; the
  wrap TURN is inferred (+1/turn x counter), not directly observed; the
  298/298 corpus word-1 census + this live run agree, so the residual risk
  is cadence-window precision, not the law.
