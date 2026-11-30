# _wip tBUILD-LOCK (D34) — no second structure after the first factory completes

Task: STATE NEXT ACTION tBUILD-LOCK. Diagnose end-to-end, fix ROOT, pin:
factory complete -> SECOND structure orderable same session. Budget <=3
CONT cycles.

## Static chain audit (done before any witness) — the order path in the port

Tile click -> popup (ui.cpp:1310+) -> Build arms cell (planetCellArmed) ->
PLBUILD row pick (ui.cpp:1161-1208) -> placementBlock + projectOrderable +
orderProject. Empty-cell popup shows Build ONLY if some item passes
popupButtonIds' buildable lambda (ui.cpp:1349-1381): freePop>=upop AND
requiresAvailable AND placementBlock(cell). PLANLIST (projectOptionsFor,
planetview.cpp:94-127) same legs, cell -1 unarmed.

planitem.txt rows (work/planitem_file_rows.json): Factory UPOP 1, cost 30.
usedPopFor (campaign.h:411) sums ACTIVE items (excl. 23, excl. flags&0x40).
Completion (campaign.cpp:1145-1210): pending->items push, drawItemCell or
fallback, pendingItem=-1, buildAcc=0.

## HYPOTHESIS TREE (ranked)

H1 FREE-POP STARVATION (most likely at mechanism). After Factory (UPOP 1)
   completes, freePop = pop - usedPopFor drops by 1. On a small-pop colony
   (pop 2-4 at colonise := 2, income-law S6e) freePop -> 0..1. The popup
   loop 0x3d550 skips item 5 (Colony Base, the ONLY UPOP-0-ish item) and
   every other item needs upop>=1 -> NO Build button. PLANLIST likewise
   empties. Growth is the only unlock: counter += storedProsFor, wrap at 50
   (campaign.cpp:1071-1082). storedProsFor = max(1, channelAcc.pros -
   pop>>2) >= 1 ALWAYS -> growth cannot stall outright, but at pros-word 1
   a pop step takes ~50 turns. If the user waited a few turns, this reads
   EXACTLY as "it won't let me build any more".
   VENDOR CONTRADICTION CANDIDATE: is the vendor's growth rate really
   ~50/1-per-pop-step? DAT_000066e4==50 is cited [verified disasm], but the
   counter INCREMENT law (stored PROS word) may be mis-modelled: if the
   vendor adds the raw PROS accumulator (pre-pop-deduction) or adds it per
   pop unit, typical worlds step pop every 2-4 turns and the lock never
   appears. NEEDS: corpus witness pop(n)->pop(n+1) transition counter values
   on PLAYER planets (scripts/r1_pros_growth.py exists — check whether it
   covered player-owned planets and what its verdict was), or a live/headless
   head-to-head.

H2 COMPLETION FLAG / SLOT-STATE DESYNC: vendor slot word+2 bit0 ACTIVE is set
   on completion; port tracks active implicitly. Suspected by the assignment
   ("armed cell never freed"). Static reading says NO: planetCellArmed is
   cleared unconditionally at ui.cpp:1205-1207 on the pick leg, and the
   completion path doesn't touch UI state. Low prior.

H3 ADJACENCY OVER-FIRE: port placementBlock 0x385b7 refuses a cell with no
   ACTIVE surface neighbour. If the factory's own cell was assigned to a
   NON-adjacent cell (fallback lowest-free path), neighbours of the CB might
   all be inactive... but CB itself is active, so its neighbours pass. The
   factory tile is buildable while the factory is PENDING only if
   placementBlock ran at order time against a then-active neighbour. Low
   prior but must be witnessed once.

H4 MONOTONICITY GUARD OVER-FIRE (assignment suspect b): no guard exists in
   code under that name; tPF-6a shipped as the F6 direction law (item 23
   not exempt). Witness covers it implicitly.

## Witness plan (budget <=3 CONT cycles)
W1 (cheap, static-corpus): re-run/extend the pop-growth corpus check for
   PLAYER-owned planets — does the vendor's pop actually step every turn or
   two on an early home world? If vendor pop steps fast -> H1 confirmed as
   OUR MODEL bug (growth too slow or usedPopFor over-counts) -> fix law.
W2 (headless scripted walkthrough): scripted game, complete factory via
   advance, then enumerate projectOptionsFor + popup ids on the same tile
   set; print freePop/upop verdicts per item. This names the failing leg
   directly.

## WITNESS (static replay harness rewrite/tests/probe_tbuildlock.cpp, seed 2024,
## vendor data files; run 2026-11-27) — H1 CONFIRMED, H2/H3 REFUTED
- Home star 42: surf 23, pop 2, capBase 10, items {Colony Base cell 12}.
- Factory ordered on armed cell 16 (adjacent CB neighbour, legal). Builds
  t=1..29 (IND 1/turn, cost 30). Pre-completion every turn: popup ids
  "54 51" (Build present), planlist 5 rows (Factory Agriplot Laboratory
  Outpost Transport Tubes).
- t=30 COMPLETION: used 1->2, freePop 0. From then on FOREVER (witnessed to
  t=39, counter law bounds it at ~t=50): popup ids = "51" only (the
  single-button "OK" path), planlist rows 0, all four cheap items pop SHORT.
  THE USER'S EXACT SYMPTOM, END TO END.
- H2 REFUTED: armed-cell bookkeeping is clean (order lands, pick/cell cleared,
  popup re-arms fine — the popup simply has no buildable item).
- H3 REFUTED: placementBlock returns None for Factory/Agriplot/Lab on the
  armed cell at every turn; only Shipyard refuses (ring-vs-surface, correct).
- THE REAL ROOT IS THE GROWTH LEG: pop stayed 2 for 40 turns. Our
  storedProsFor = max(1, channelAcc.pros - pop>>2); with no PROS structures
  channelAcc.pros == 0 -> word 1 -> counter +1/turn -> wrap 50 = ~50 turns
  per pop point on the player's HOME world. The D34 player never gets a
  second pop, so the second structure is unreachable in a human timeframe.
  Vendor ground truth from the corpus (income-law S8, VERIFIED measured):
  "per-turn deltas EXACTLY +3 (PROS=3 planets) and +1 (PROS=1 planet)", and
  Millitrin grew 3->4 with counter 44->48->48->0 (+3/turn). The +3 planets
  are PROS-word 3. QUESTION THE FIX HINGES ON: what is the vendor's +0x48
  WORD on a HOME planet with no PROS structures — 1 (then the vendor ALSO
  locks ~50 turns and the port is faithful, lock = vendor economy the user
  misreads) or >=2/3 (then our channelAcc/word model under-counts the base
  PROS and THAT is the bug)? The S14 pow law max(1,round((acc+1)^0.85))
  predicts acc=0 -> word 1; a word of 3 needs acc ~26 — implausible for a
  base world, so measure +0x48 on home planets in the banked saves.

## Next probes (ordered)
P1 CORPUS (free): read +0x42 pop, +0x48 PROS word, +0x4e counter, +0x4c used
   for PLAYER-owned home planets across banked r1deep/r1 saves; correlate
   pop-step cadence. Pointer law + record layout per savegame.md /
   income-law.md (planet rec stride; PLANETALLOC header law).
P2 only if P1 inconclusive: headless vendor sitting, 30 turns, player home
   planet, read +0x42/+0x48/+0x4e each turn (r1_ui_walk pattern).

## Fix candidates (post-P1)
F-A if vendor base world grows fast: repair the PROS word/acc law in
   storedProsFor/channelAccFor (base terrain fertility term? the ^0.85 pow
   applies to a LARGER acc? pop>>2 sign?).
F-B if vendor word == 1 on base worlds: the vendor economy genuinely
   starves; the port is faithful and NO code change closes tBUILD-LOCK —
   instead record the vendor law with the corpus numbers and note the
   player-facing consequence (the vendor's own UI likewise shows OK-only).
   Strict-close then needs the corpus witness, not a "plausible default".

## P1 CORPUS RESULT (scripts/_probe_tbuildlock_pending.py, 15 r1deep/r1 runs,
## 2026-11-27) — PORT FAITHFUL; THE LOCK IS THE VENDOR ECONOMY
- Owner byte law CORRECTED mid-probe: record+0x57 (savegame.md:123), NOT
  +0x12 (the +0x12 read in r1_pros_growth.py:70 is the IND channel word —
  its `== 0xFF` filter is vacuous; flagged, not re-run there).
- +0x4c PENDING LAW MEASURED: over ALL 280 banked samples with
  pending(+0x54) != 0xff, used(+0x4c) == activeU + UPOP(pending) 280/280
  (the exclusive alternative used==activeU scores 0/280). The checker leg-B
  addback (+UPOP(pending)) therefore nets the ORDER budget to pop-ACTIVE-used
  — EXACTLY the port expression (planetview.cpp:99-101 comment). [verified]
- 240 of the 280 show used == pop WITH a pending order (AI homes queueing
  Factory/Agriplot at pop 2): the vendor itself runs its colonies at
  FREE-POP ZERO during a build. A second order while used==pop is the
  vendor's own 0x388e2/0x388f7 reject shape. [verified]
- PLAYER-home growth census: +0x48 word == 1 on 298/298 player-owned samples
  (pop 2); AI homes also 1 with the +1 alien bonus -> +2/turn. LIVE pop
  transitions: 4/4 AI home planets pop 3->4 counter 48->0 between turns
  40-41 (r1deep-20261007-224831 Hannibal III/Albireo I/Phoebe I/Vernunft I)
  == exactly the +2/turn cadence. NO player-home transition by turn 42 in
  ANY banked run: the vendor's player home (word 1, no bonus, threshold 50)
  steps pop 2->3 at ~turn 50. [verified]
- Replay (probe, seed 2024): lock from factory completion (t=30) to pop step
  (t=50), popup ids "51" (OK-only, the vendor single-button shape) and empty
  planlist throughout; the moment pop hits 3 the list returns 5 rows and
  orderProject succeeds. The port reproduces the vendor law end to end.
- VERDICT: NO port defect found in any leg (fill law, order gate, completion,
  growth cadence all match cited measurements). The D34 complaint is the
  VENDOR'S OWN early-game starvation: home pop 2, CB UPOP 1, Factory UPOP 1
  -> free 0 until the ~50-turn growth step. Whether to keep it or deviate is
  a USER ruling (queued); strict-close of the vendor-law question is done
  HERE with the citations above.

## D36 ANNOTATION — THE STARVATION STORY IS FALSIFIED FOR THE USER'S CASE
## (tLISTLABEL-1, 2026-11-28; steering D36 item 2, docs/DECISIONS.md D36)
The VERDICT above ("the lock is the vendor's own early-game starvation, port
faithful") does NOT explain the user's day-50 report, and must not be quoted as
if it did. D36 verbatim: "after 50 days, it shows a free population, but when I
pull up the build list, it shows 'no free population' next to every option."

Starvation requires freePop == 0. The user's own observation is freePop > 0.
So the starvation mechanism is REFUTED for that frame by the user's evidence.
Scope of what this doc actually established, restated precisely:
  * ESTABLISHED (280/280 +0x4c pending law, 298/298 player word-1, the t=30..50
    replay): the growth CADENCE and the ORDER-gATE arithmetic are port-faithful,
    and a home world with pop 2 / Factory UPOP 1 genuinely has free 0 until the
    ~50-turn step. That is a real vendor phenomenon and tGROW-1 still owes the
    vendor-side growth witness before the KEEP-vs-SOFTEN ruling.
  * NOT established, and now known false as an explanation of D36: that the
    user's locked list was caused by freePop == 0.
The actual cause (docs/re/_wip_tLISTLABEL.md L1, reproduced by pin
queue_busy_fails_every_listed_row_via_the_queue_leg_only_tLISTLABEL1): the paint
site labelled rows from the ORDER gate, whose only reachable failure for an
already-listed row is the queue-empty leg 0x388e2 — so a QUEUE-BUSY planet
labelled every row "(no free population)". The indicator still reading
"Factory" is the same state seen from the other panel, and it was CORRECT:
the build had not completed (pin indicator_key_matches_the_queue_key_and_completion_clears
— the status row's key IS the queue's star, and completion clears pendingItem).
Net: one display defect (the label), not a second lock mechanism. The
starvation question and this defect are INDEPENDENT; a player with plenty of
free pop hit the label bug the moment anything was queued.

## tGROW-1 CLOSED THE PROVISIONAL FLAG'S VENDOR-HALF (2026-11-30)
The vendor-side growth witness D35 demanded RAN (docs/re/_wip_tGROW1.md +
income-law.md tGROW-1 section): fresh vendor campaign to day 55 — player home
word 1, +1/turn, pop stepped ONCE (~day 50); AI homes +2..3/turn, pop 4.
Shape (B): the vendor genuinely starves the player home ~50 turns; our
storedProsFor/50-wrap are FAITHFUL. KEEP-vs-SOFTEN queued as D39. (The D36
falsifier above stands: the user's day-50 locked LIST with visible free pop
was the label defect, a separate bug already fixed.)
