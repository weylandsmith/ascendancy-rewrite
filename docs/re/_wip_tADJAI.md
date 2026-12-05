# tADJ-AI-BUILD — port fn 0x3f758 AI per-planet orbital build chooser (WIP)

## W0 — FULL FUNCTION READ (work/r331_disasm.txt lines ~51576..51975, this iteration)
fn 0x3f758(eax=row, edx=planet->ebp). CORRECTS the W1b paraphrase in
_wip_tSYSSCR23.md on the GATE DIRECTION:
 - 0x3f766: avail22 = 0x3958c(planet, 0x16) & 0xffff; if != 0xffff (item 22
   SHIPYARD available-or-already-queued) -> JUMP 0x3f80b (the orbital/shipping
   arms). If 0xffff (NOT available) -> 0x3f782: queue-item-22 sub-branch:
     gate 0x3f788: IND=[planet+0x44]; if IND<4 require [planet+0x1c]-[planet+0x20]
       >= 5 (0x3f791/0x3f795 sub; spare-capacity leg); else fall through.
     gate 0x3f7a0: turn ds:0x12e10 <= 0xaa(170) requires ds:0x13bc1>>24 == 2
       (scenario/phase gate); else skip.
     gate 0x3f7b9..0x3f7e9: research gate — table [ds:0x741b5*5*16 - *5 +
       0x7478b] dword sar16, bit (1<<BYTE[row]): item-22 research row owned by
       this race.
     queue 0x38818(planet, 22, ebx=0); ret 2 if queued, else fall to 0x3f80b.
 - 0x3f80b SHIP BRANCH (runs when 22 available/queued):
   0x3f80b call 0x39a9c(planet) (planet-special gate); if nonzero:
     player-and-dbg gate 0x3f81a (owner==ds:0x7458e AND ds:0x10ba4==-1 -> skip);
     0x38818(planet,0x17,0) availability probe (result kept in esi, 0xffff ->
     skip); call 0x40de0(planet,row) -> ecx (0 -> assert 0x2a428); call
     0x40358(row,ecx) hull-class chooser (SHIP_PATIENCE +0x1b0 gate inside);
     0x39760(planet, si=item22availword, ebx=class) -> ret 1.
   0x3f88e: EMPTY-SLOT GATE WORD[planet+0x1e] > 2 (+0x1e = empty-slot count
   per income-law.md S6 recalc table, NOT pop — pop is +0x42; else ret 0 via
   0x3f9aa->0x3fc40). Then THREE sub-branches:
     a) owner%2==0 (0x3f8a7 idiv 2, rem!=0 skips): IND>20 (0x3f8b8), rng()%100
        < 3 (0x3f8bd/0x3f8ce), 0x3830c(planet,0x19) avail, 0x3958c != 0xffff
        -> QUEUE 0x38818(planet,0x19=25,0) ret 1.
     b) owner%2!=0 (0x3f91c): IND>25 (0x3f946), rng()%100 < 2, checks
        0x3830c/0x3958c item 0x18=24 -> QUEUE 24 ret 1.
     c) fallthrough 0x3f9aa: pop>2 -> THE ORBITAL ARMS (below); pop<=2 ret 0.
 - ITEM LISTS 0x3f9b9..0x3f9ce: [esp+0x10..12] = ds:0x67b4 u16 low byte +
   payload 0x89360 2 bytes + 0x89362 byte = {26,27,0} ARM-A LIST;
   [esp+0xc..0xe] = payload 0x89360.. = {28,29,30} ARM-B LIST (W6 confirmed).
 - LANE-DISTANCE ADJ 0x3f9cf..0x3fa28 (INDEX MATH VERIFIED THIS ITER):
     d   = sar16([planet+0xa])            ; star index (dword +0xa HIGH word)
     si  = sar16([starrec(d)+0xa + 96*d]) ; starrec stride 96, field +0xa
     idx = si*100 + sar16([[row+7]+2])    ; row+7 = star ptr; sar16([ptr+2]) =
                                           the OWNER'S HOME STAR index
     v   = BYTE[0x45beb + idx]            ; data-seg lane matrix
     adj = (v>=3) ? 0 : 2*(3-v)           ; stored [esp+0]
 - ARM A 0x3fa2b..0x3fb32: d59 = BYTE[planet+0x59] (store-1-if-zero 0x3fa36);
   q = (IND+RES)/d59 (signed idiv); T = sar16([row+0x1a8]) = WORD[row+0x1aa]
   (=18 const) - adj; q <= T -> ARM B. Else: FILTER loop 0x3fa73 over list3
   {26,27,0}: keep item iff RESEARCH-ROW OWNED — research id = BYTE[planitem
   +5] (0x73e45+id*0x28), row dword [0x7478b+id*0x4b] sar16 bit (1<<race).
   NOTE: this is the OWNED-bit test (tSYSSCR-11 byte +0x4a family), NOT the
   requiresAvailable shape. Then 0x3fab6: if kept-count>0: scan kept for
   0x3958c==0xffff (UNQUEUED); first unqueued -> QUEUE 0x38818(planet,item,0)
   ret 1; IF ALL KEPT ARE QUEUED -> 0x3fb03 rng()%count -> QUEUE that item
   ANYWAY (0x38818 tolerates queued) ret 1. kept==0 -> ARM B.
 - ARM B 0x3fb33..0x3fc40: SAME SHAPE with BYTE[planet+0x58], T =
   WORD[row+0x1ac](=22) - adj, list {28,29,30}, kept-scan cap 3, same
   random-pick-when-all-queued leg 0x3fc0b. Neither arm queues -> ret 0.
 SEMANTIC CORRECTION vs _wip_tSYSSCR23 W1b: the arms do NOT run when the
 shipyard is NOT available — 0x3f77c `jne 0x3f80b` means the arms run when
 item 22 IS available/queued; when it is NOT, the function's job is to QUEUE
 item 22 (subject to the three gates above).

## W1 — LANE-TABLE SUB-PROBLEM CLOSED: RUNTIME-COMPUTED, NO DUMP NEEDED
scripts/tADJAI_lanetable.py (banked saves save-bank-20261204/41.sav +
playcap/save/41.sav, pointer law B+0x82bb0+X):
  C1 star-index field sar16(dword[starrec(d)+2]) == d: 100/100.
  C2 ds:0x45beb 100x100 grid == BFS hop-distance over the lane pool
     (0x16147 stride 39, rec[0]/rec[4] star obj ptrs, count u16 0x177D3):
     5000/5000 CELLS EXACT both saves (self=0, lane pair=1, unreachable 0xFF,
     n=50 stars, 58 lanes). THE TABLE IS THE BFS GRID — confirms ships.md L2
     producer chain (FUN_0002351c zero+BFS-fill); the t52 "tension" was the
     wrong-base window (already closed ships.md L2). NO static dump exists or
     is needed: THE PORT COMPUTES BFS OVER ITS OWN Galaxy::lanes.
  C3 home-star index = sar16(dword[row base 0x12e16+0x1ee*r + 7] -> starrec
     +2): resolves 8/8 rows (homes stars 25/27/18/2 for rows 0-3 in the
     banked game) and the resolved star's own +2 index field agrees.
  C4 arm-A item-0 (Factory, REQUIRES 255) inertness: mooted by W0 — the arm-A
     filter loop CAPS AT INDEX 2 (0x3fa76 cmp eax,0x2), so only items 26/27
     are ever filtered; slot 3 of the list is NEVER READ. Inert by loop bound,
     not by garbage research (W1b "REQUIRES-255 inert" conclusion stands,
     mechanism corrected).
LAW FOR THE PORT: adj(homeStar, star) = v<3 ? 2*(3-v) : 0 where v = BFS hops
(0 == same star -> adj 6 -> threshold 12 at home; 1 -> 14; 2 -> 16; >=3 or
unreachable -> 18/22 unchanged). BOTH arms subtract the SAME adj ([esp],
0x3fa5e arm A / 0x3fb66 arm B read it).

## W2 — FULL ARM CONTROL-FLOW RE-READ CORRECTIONS (this iteration)
MATRIX INDEX CORRECTION: the star self-index field is star-record +2 HIGH
WORD (ds 0x13bc7 = base 0x13bc5 + 2; W0's "+0xa" for the STAR side was wrong
— the PLANET field is +0xa, the STAR field is +2); measured C1 100/100.
Matrix symmetric (r1_t190 sym_viol 0) so index order is immaterial.
(a) ARM A FILTER LOOP CAP IS 2 (0x3fa76 cmp eax,2): arm A reads ONLY list
    slots 0..1 = items {26,27}. The third list byte (0 at [esp+0x12]) is
    NEVER READ — W1b's "inert third slot" is stronger than stated.
    ARM B cap 3 (0x3fb7e cmp eax,3) reads {28,29,30} fully.
(b) QUEUE-22 BRANCH RETURNS ALWAYS (1 queued / 2 queue-failed, 0x3f7f9..
    0x3f806) — caller treats BOTH as selector-return (cmp 1 je 0x3f74c /
    cmp 2 je 0x3f74c). Arms run when item 22 IS PRESENT (jne 0x3f80b) OR
    when the queue-22 branch's gates fail (every gate failure jumps to
    0x3f80b).
(c) PRE-ARM GATE 0x3f9aa: WORD[planet+0x1e] (EMPTY ORBITAL RING
    SLOTS per recalc S6: empty slot with index >= +0x18 surfaceCells) must
    be >= 2 for the arms (0x3f9b0 cmp 2 / 0x3f9b3 jl 0x3fc40 — CORRECTED
    same-session: earlier W0 note said >2; >2 is BRANCH a's gate at
    0x3f894 jle). Branches a (item 25 Orbital Cloaker, owner%2==0,
    IND>20, rng%100<3) and b (item 24 Orbital Docks, IND>25,
    rng%100<2) sit BEFORE the arms, consume the turn when they fire, and are
    NOT ported (ai-dossier S12 standing: none gates launches; their
    per-turn rng%100 draws would shift every downstream stream draw — named
    divergence).
(d) ARM QUEUE LEGS: first kept item NOT in slots (0x3958c==0xffff) queues;
    if ALL kept are already in slots, rng()%keptCount queues one ANYWAY
    (0x3fb03/0x3fc10 — the ONLY rng draws in the arms). kept==0 -> next arm.
(e) RESEARCH FILTER = owned-bit on research row planitem[+5]: dword
    [0x7478b+req*0x4b] sar16 bit (1<<race) = tSYSSCR-11 byte-A (KNOWN) test
    -> port requiresAvailable(reqByte, tree, ownedTech[owner]). Item reqs
    (planitem.txt rows, verified this iteration): 26 req0, 27 req43, 28 req9,
    29 req37, 30 req61; flag column 3 (=bits 0x1|0x2; shield-side bit 0x8
    per the port's threat counters — NOTE planitem FLAG column value 3 rows
    26/27 vs 2 rows 28/29/30: the port's threat counters use flags&8/flags&4
    from the RUNTIME flags word, whose bit meanings income-law S4 measured —
    do not confuse the file FLAG column with the runtime flags word).
(f) 0x3f80b BRANCH 2 = AI SHIP-ITEM (0x17) placement via 0x38818 + design
    chooser 0x40de0/0x40358 + 0x39760 — the port models ship production in
    expansionPhase (fleet launches, ships.md S5), NOT as a planet-queued
    item-23; branch 2 stays unported (named divergence, ai-dossier S12).
PORT SHAPE (campaign.cpp buildPhase, immediately after the tAI-LAUNCH
shipyard branch, before the t202 demolish channel — vendor fn 0x3f758 runs
whole before the cap/demolish path): aiOrbitalBuildPick(owner, star) =
  gate: emptyOrbital = 10 - (items with cell >= surfaceCells) > 2;
  adj = laneAdjustForHops(BFS hops homeStarFor(owner) -> star over
        galaxy_.lanes, unreachable 255);
  armA: q=(IND+RES)/max(1,shieldThreatFor) > 18-adj, kept {Orbital Shield,
        Orbital Mega Shield} (cap 2) filtered requiresAvailable, first
        absent else rng()%kept; armB same with max(1,orbitalThreatFor),
        22-adj, {Orbital Missile Base, SR Whopper, LR Whopper} (cap 3).
        kept empty -> next arm; neither fires -> -1 (selector continues).
  Queue via pendingItem/buildAcc=0/pendingCell=-1 (t43 picker law, same
  shape as the tAI-LAUNCH shipyard channel). Thresholds named constants
  kOrbitalShieldThreshold=18 / kOrbitalWeaponThreshold=22 (corpus-constant
  5444/5444, tSYSSCR23 W4 — no new state fields).

## W3 — PORT + PINS + MUTATION CAMPAIGN (this iteration, LANDED)
PORT LANDED: Campaign::aiOrbitalBuildPick(owner, star) + laneHopsFromHome
(campaign.cpp, after orbitalThreatFor) + selector wiring right after the
tAI-LAUNCH shipyard channel (0x3f162 twin: pick>=0 -> pendingItem, consume
turn). Header surface: orbitalLaneAdjustForHops (static law), laneHopsFrom-
Home, aiOrbitalBuildPick PUBLIC, storedIndForTest/storedResForTest +
setTechRowOnlyForTest pin surfaces. Ring gate handles BOTH itemCells modes
(parallel + positional fallback, same dual mode as channelAccFor T40).
PINS: rewrite/tests/test_orbitalbuild_tadjai.cpp 6 tests, suite 773/0:
 1 lane-adjust law 0/1/2/3/9/-1 -> 6/4/2/0/0/0 + BFS home/neighbours/sym.
 2 ADJ FIRES THROUGH THRESHOLD: home adj 6 fires arm A at measured q=13
   (13>12, would FAIL unadjusted 18); hops-2 adj 2 fires at q=17 (17>16);
   hops>=3 control q<=18 does NOT fire.
 3 research filter: zero techs -> kept 0 both arms -> -1; row 0 only ->
   keeps {26}, 27 (req 43) filtered; all-kept-queued rng leg deterministic
   single-candidate returns 26 ANYWAY.
 4 ring gate >=2: 9/10 ring occupied -> -1 despite firing quotient; 8 free
   -> fires (pins the jl-not-jle correction W2(c)).
 5 source pins (thresholds 18/22, adj law, gate, lists, cap 2/3, wiring).
 6 ARM-B BAND + FALL-THROUGH: shT=2/orbT=1 fixtures at hops>=3 — q 19..22
   fires NEITHER arm (kills T_B=18 mutant); q 24..36 fires B -> queues 28
   via rng leg; hops-2 no-shield fixture: arm A kept-empty (tech row 9) ->
   falls through to arm B (0x3fab6 jg continues, does not exit) -> 28.
MUTATION 7/7 CAUGHT (scripts/r_tadjai_mutate.py, checkpoint-committed,
restore md5-verified each mutant, suite summary verdict per rule 1b):
  M1 T_A 18->22 CAUGHT 5 fails (fires-through pins 2+3)
  M2 T_B 22->18 CAUGHT 2 fails (arm-B band sA fixture + source pin)
  M3 adj 2*(3-h)->2*(2-h) CAUGHT 9 fails (law pin + fires-through)
  M4 ring gate >=2->>=1 CAUGHT 2 fails (ring-gate pin + source pin)
  M5 arm-A cap 2->3 CAUGHT BY SOURCE PIN ONLY — behavioural blindness
     documented: item 0 (req 255) would be kept AFTER 26 in list order, so
     first-absent still returns 26; the all-queued rng leg is
     non-deterministic with 2 kept. The cap-3 leak is only observable via
     the rng draw — source pin is the correct catcher (skill rule 6).
  M6 wiring call removed CAUGHT by source pin (rule 12 corollary).
  M7 threat divisors swapped CAUGHT 1 fail (arm-B band sF fixture: with
     shT=0/orbT=1 the swap makes arm A divide by 1 -> fires A-kept-empty
     then B divides by 2 -> q<=20 -> no queue).
AFTER-RESTORE suite green (gate.sh GATE_EXIT below).
ADOPTED FOREIGN EDITS (this session, found dirty at gate time, timestamps
04:17 — a CONCURRENT SESSION (resumed 20261022) which then COMMITTED THEM
ITSELF (f92c7840 "fix three compile warnings" + 92007777): (1) campaign.cpp
tPLACE-1 witness printf `static_cast<int>(s)` format fix; (2)
test_humanbuild_thb1.cpp H4 baseline CHECK (items.size()==items0+1). This
session verified both green (773/0 suite + GATE_EXIT=0) and left them in
place; mutation-campaign snapshot drift explained (edits landed AFTER M7
restore; all 7 restores md5-verified at restore time).

## W4 — tADJ-AI-CORPUS: corpus validation of the ported arms (this iteration)
W4.0 PRIMITIVES VERIFIED on save-bank-20261204/41.sav (scripts/tADJAI_corpus_probe.py):
 P1 planitem req bytes BYTE[0x73e45+item*0x28] = {26:0,27:43,28:9,29:37,30:61}
    == planitem.txt 5/5. P2 research owned bytes readable (req0 0x0f, req9
    0x0f, req37 0x01, req43/61 0x00 in the banked late save). P3 nstar=50,
    nrow=4, homes 25/27/18/2 (matches tADJAI_lanetable C3); owners {0:80,
    1:11, 2:13} planets. P4 star idx sar16([rb+0xa]) 0/104 out-of-range.
 P5 arm presence (owner,item)->planets: player {26:27,28:18,29:8}; owner1
    {26:13,28:5}; owner2 {26:4,28:7}. Item 27/29/30 absent bank-wide
    (req 43/37/61 techs: req37 owned by bit0 only, req43/61 nobody — the
    research filter ALONE explains 27/30 absence; 29 needs q_B>22-adj AND
    the rng/queue path).

W4.2 REWRITE-SIDE CENSUS (this iteration): build-complete witness gained an
"owner %d" suffix (campaign.cpp, needle prefix "build complete star"
unchanged — tPLACE1/tPROJNONE greppers unaffected). Seeded headless
campaigns (--campaign 1200, --player-war-at 50; scripts run via
/tmp/tadjai_camp_census.sh, logs /tmp/tadjai_camp_s*.log):
  seed 11  (victory t1051, 974 builds): AI builds item22 x31 (owners 1-6),
           item26 x6 (owners 1,2,3,4,6), item28 x6 (owners 1,2,6)
  seed 2024(victory t769,  576 builds): 22 x22, 26 x6 (1,2,3,5,6), 28 x2 (5)
  seed 7  (no vic t1200,  800 builds): 22 x36, 26 x4 (1,4,6), 28 x4 (1,6)
  seed 99  (victory t306,   93 builds): 22 x3 only (short game, arms never
           reached threshold — consistent: 93 builds/6 AIs, yards just landed)
  items 27/29/30 NEVER built by any AI in any seed: req rows 43/37/61 are
  deep-tree techs the port's AI research never reaches in 1200t — SAME
  qualitative shape as the vendor corpus (W4.1 below).
  QUALITATIVE MATCH vs vendor banked save: vendor AI {26:13,28:5}(o1)
  {26:4,28:7}(o2), 27/30 absent bank-wide, 29 player-only (req37 ownedbyte
  0x01 = race bit0 = player). Rewrite reproduces: arm A (26) dominant, arm B
  (28) present, 27/29/30 gated out by research ownership. QUANTITATIVE
  presence-rate split vs thresholds is W4.1 (corpus census running).

W4.1 VENDOR-CORPUS CENSUS (scripts/tADJAI_corpus_census.py, ZERO CAPTURE):
2969 unique saves / 235 lineages / 66037 AI planet-snapshots (idle = queue
byte +0x54==0xFF; ring>=2 held on 66037/66037 — ring<2 NEVER occurs on an AI
planet snapshot, the gate is never the limiter).
 T1 RESEARCH-FILTER NECESSITY: item 27 present without owned req-43 row,
    29 without req-37, 30 without req-61: ZERO violations in 66037 AI
    snapshots. The W0/W2(e) owned-bit filter law holds corpus-wide.
    COROLLARY (availability law): AI item_hist = {26: 46165, 28: 33068} and
    27/29/30 ZERO — the AI races never own req rows 43/37/61 (ownedbyte
    masks: req37 0x01 = race-bit-0 only, req43/61 0x00), so the vendor arm
    lists EFFECTIVELY REDUCE to {26} and {28} for AI owners. Player side
    shows 26:73266 27:924 28:48844 29:21552 30:616 (UI buys, not the arms).
 T3 ARM-B THRESHOLD — QUANTITATIVE MATCH: among idle, ring>=2, research-
    conditioned AI snapshots, presence of any of {28,29,30} vs q_B =
    (IND+RES)/max(1,BYTE[+0x58]) > 22-adj: ABOVE 10776/10776 (100.0%),
    BELOW 44/2751 (1.6%) — a 60x separation at the ported threshold.
    Mechanism of the clean signature: divisor +0x58 COUNTS arm-B items
    themselves (flags&4, income-law S4), so any planet above threshold
    without an arm-B item gets one the same idle turn (selector runs only
    when queue empty); the 1.6% below-band presence is legacy builds whose
    q dropped after construction. This is the equilibrium fingerprint the
    port's law predicts.
 T2 ARM-A — EQUILIBRIUM SELF-LIMITING, current-state stats UNINFORMATIVE:
    q_A > 18-adj bucket EMPTY (0/0) while below-band presence is 8126/13546
    (60%). Divisor +0x59 counts shield-side items (flags&8) which include
    26/27 themselves + scorer-channel shields, so mature AI planets sit at
    shield counts 2-3 with compressed IND+RES ~8-14 — q_A never exceeds
    12-18 in steady state. Presence below threshold = legacy builds (built
    when q was high early game) + the need-class scorer channel (income-law
    S9 can also buy defense items; the arms are not the sole supplier).
    HONEST NEGATIVE: the corpus CURRENT STATE cannot discriminate the arm-A
    threshold 18; that leg rests on the cited disasm (0x3fa58/0x3fa66) +
    the mutation-verified pins (W3), not on this census. A threshold-SWEEP
    reanalysis (per-snapshot TSV dump + separation curve T=10..30, arm B
    pinned first) is the follow-up that could sharpen it.
 T4 DIVISOR CENSUS: BYTE[+0x58]==0 on 41466/66037 (63%) AI snapshots
    (store-1-if-zero clamp 0x3fb3e is the live path most of the time);
    BYTE[+0x59]>0 on 56583/66037 (86%) — shields are near-universal,
    consistent with the T2 equilibrium reading.
 REWRITE-SIDE MATCH (W4.2 above): same qualitative shape — 26 dominant, 28
 present, 27/29/30 never (AI research never reaches req 43/37/61 in 1200t).
 VERDICT: ported arms VALIDATED against corpus to the level the corpus can
 see: filter law 66037/66037, arm-B threshold law 100-vs-1.6% separation,
 arm-A threshold leg NOT corpus-discriminable (self-limiting divisor);
 no mismatch localised. OQ-016 build-order sub-law: evidence ADDED, row
 stays OPEN (S1/S5 capture-gated; strict-close).

## W5 — tADJ-AI-ONSET: onset analysis for the arm-A threshold (this iteration)
SITTING CHECK FIRST: save-bank-20261204 unchanged (dir mtime 2026-12-04
21:03), no USER: line after D42 — timeline growth is the idle rig watcher;
r1_t85g_sitting re-run performed (no new sitting events; ring max 1335
transient slots, bank max_turn 1086 unchanged). Assignment stands.
METHOD (scripts/tADJAI_onset.py, reuses tADJAI_corpus_census save-walk +
arm operands + tADJAI_lanetable BFS matrix verbatim):
 - per lineage dir, saves sorted by mtime (real capture cadence); per-save
   AI planet snapshot dict {planet: (owner, ind, res, d59, d58, qbyte,
   ring_empty, star, has26, has28, own9)}.
 - ONSET(item) at save k: planet present in k and k-1 (kills the new-colony
   artefact), item absent at k-1, present at k. Decision snapshot = k
   (pending-entry semantics: the queue array holds the item WHILE building —
   if instead onsets show qbyte busy at k, lag slack k-1/k-2 reported).
 - TEST: onset rate among idle(qbyte==0xFF)+ring>=2 snapshots bucketed
   q > T-adj vs <= (arm A T=18 items{26,27}; arm B T=22 items{28,29,30}
   research-conditioned owned(req9/37/61)). Arm B = built-in control (steady
   state separates 60x per W4.1 T3).
 - PENDING-SLOT PROBE: qbyte value at onset vs the onset item (tests
   "+0x54 = pending item id" — if true, arm-channel starts are directly
   identifiable vs scorer-channel buys).
 - ring<2-at-decision counted (expect ~0 per W4.1 T4).
 W5.0 PILOT STRUCTURAL FINDING (scripts/tADJAI_onset.py pilot, 57 dirs /
 784 saves): adjacent-save item-set diffs found ZERO arm onsets because the
 57 alphabetically-first dirs are IDLE-RIG/FROZEN captures — turn static
 1086 or 0, IND=1 RES=0 new-game state (e.g. c3-*, dbg-* dirs). The
 turn-advancing lineages (r1deep-20261007-224831 t35-42, r1ad-20261011-*)
 ALSO showed zero item-set changes across their ~8-turn windows: builds take
 10-60 turns, so an ONSET (item absent->present) is only observable across a
 window LONGER than one build time, or across the 20-save ring when saves
 span >1 build. DIAGNOSTIC RUNNING: scripts/tADJAI_onset_profile.py over the
 WHOLE corpus (682 dirs) counts per-dir turn-transitions + ANY item-add
 events + ARM-item(26-30) adds — tells whether the corpus contains ANY
 adjacent-save build-completion event at all. If arm-adds total 0 corpus-
 wide, the onset route is corpus-blocked (honest negative: capture cadence
 never spans a build completion for arm items) and the arm-A threshold leg
 stays on disasm 0x3fa58/0x3fa66 + W3 mutation pins.
 W5.1 ONSET PROFILE RESULT (scripts/tADJAI_onset_profile.py, FULL CORPUS PASS
 budget 1200s, exit 0, no budget stop; artifact work/r1/tadjai-onset-
 profile.out): 232 dirs with >=2 distinct saves, 68 adjacent-save TURN
 transitions total, 543 any-item adds, 134 ARM(26..30) adds — but the arm
 adds are CONCENTRATED in 2 dirs whose transitions are scenario SWAPS not
 builds: t288-probe-rel-a0-20261103-104942 (66 arm-adds over 2 transitions,
 turn STAYS 1255) and tTITLE-w-20261130-061828 (65 arm-adds on ONE
 1086->1254 jump = a different scenario loaded into the same dir). The only
 genuine build-shaped events are 3 single adds (t288-probe-rel/dbg 110123/
 104330: 1 each over 1255->1086 = also a reload) and t298-order-20261104-
 174236 (1 arm-add, 1087->1089). => CORPUS-BLOCKED, CONFIRMED: no dir in the
 save bank holds a turn-advancing lineage LONG ENOUGH to span an arm-item
 build completion (longest clean runs r1deep/r1ad = 7-8 turn transitions,
 arm items need 10-60 turns). The onset route CANNOT discriminate the arm-A
 threshold 18 from this corpus; the leg stays on cited disasm 0x3fa58/
 0x3fa66 + the W3 mutation pins. OQ-016 S1/S5 stay capture-gated (strict-
 close). HONEST NEGATIVE BANKED — tADJ-AI-ONSET CLOSED-AS-NEGATIVE (the
 route, not the OQ row).

