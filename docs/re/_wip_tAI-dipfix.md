# _wip_tAI-dipfix — PORT THE CITED MOOD-DRIFT LAW FUN_0003ef2c (2026-11-28)

Assignment: docs/STATE.md NEXT ACTION tAI-DIPFIX. Law source: docs/re/diplomacy.md §23
(complete, cited instruction-by-instruction). Pure engine build: code + pins +
mutations + final witness. ZERO capture.

## DESIGN (from §23.3/§23.5, five legs)
1. CADENCE: drift step applies only when turn % 10 == 0 (0x3ef35).
2. RAW BLEND: theta = 2*PI*(turn mod BIO_PERIOD)/BIO_PERIOD;
   blend = SX*sin(th) + SH*sin(th/2) + ST*sin(2th). NO |coeff| normalisation.
3. ROUND BIAS + CLAMP in vendor ORDER (0x3f004..0x3f061):
   d = blend + (blend<0 ? -0.5 : +0.5); d = min(d, +bioMaxPositive);
   d = max(d, bioMaxNegative). NO m*2 doubling anywhere.
4. GOV TERM AFTER THE CLAMP (0x3f086..0x3f0b3): gov==2 -> d-2; gov==0 -> d+2;
   else d+1. (Order read off the section addresses: clamp 3f004..3f061 precedes
   gov 3f086; §23.3's write-back adds "the blend+bias".)
5. CONTACT-TIME SEED: attitude := START_ATTITUDE at the 0->1 contact
   transition (visibilityPhase, §20.3 measured: att := issuer START on 0->1,
   34/34), NOT at game start (remove campaign.cpp:290 seed loop). Drift writes
   apply only to CONTACTED cells (vendor loop skips state byte == 0).

## SHAPE
- New free fn `int dipDriftStep(const DipValues&, int govByte, int turn)` in
  diplomacy.{h,cpp} = the cited FUN_0003ef2c per-cell step (legs 1-4).
- decideDipAction gains `bool contacted` param: threshold eval unchanged; the
  st->attitude WRITE becomes `st->attitude += dipDriftStep(v, gov, turn)` iff
  cadence fires && contacted; the old fold-every-turn + m*2 is GONE.
- govByte: new param (pins need the {0,1,2} ladder; kAttackDipGovByte==1 is the
  measured value the campaign passes).
- campaign.cpp:290 seed loop removed; visibilityPhase sets
  dipState_[e-1].attitude = START_ATTITUDE on first contact.

## TEST IMPACT SURVEY (pre-edit grep)
- test_diplomacy.cpp:121 dip_mood_oscillates_within_envelope — pins the OLD
  normalised model; rewrite to raw-blend envelope + cadence pins.
- test_diplomacy.cpp:147 dip_policy_war_on_low_attitude — turn 200 (%10==0),
  synthetic att 0 < DW 290; still DeclareWar (threshold eval reads cumulative
  att; contact=true).
- test_diplomacy.cpp ~205 chooser-law test: hasOscillation=false, turn 5 —
  no drift; signature + contacted/gov args need updating.
- test_invasion_war_t207.cpp:86-97 T2: turn 1 (no cadence) then turn 2 (no
  cadence) — drift never writes; CHECKs actually become cleaner.
- test_peace_start_txt1.cpp:143: turn 5, no oscillation keys -> no drift.
- campaign.cpp:1927 call site + tests/test_ailaunch_tAIl.cpp unaffected if
  params defaulted at the campaign wiring.

## RUN LOG
(append as work proceeds)

### 2026-11-28 iteration — PORT APPLIED + MECHANISM VERIFIED, suite integration
### INCOMPLETE, reverted to green (blocked on one design consequence)

CODE APPLIED THIS ITERATION (then reverted for gate-green; exact shape below
so the re-run is mechanical, not exploratory):
- diplomacy.h: AttitudeModel loses coeffAbsSum_; gains
  `double driftDelta(int turn, int govByte = kAttackDipGovByte) const`.
  decideDipAction gains `bool contacted = true, int govByte = kAttackDipGovByte`.
- diplomacy.cpp mood(): RAW blend, theta = 2*PI*(turn % bioPeriod)/bioPeriod
  (idiv-remainder leg 0x3ef4e..63), NO normalisation.
- diplomacy.cpp driftDelta(): 0 off turn%10; d = blend + (blend<0?-0.5:+0.5);
  clamp to [bioMaxNegative, bioMaxPositive]; d += gov==2?-2:gov==0?+2:+1.
- decideDipAction: `if (!contacted) return DipAction::None;` THEN
  `st->attitude += lround(mood.driftDelta(turn, govByte));` then the UNCHANGED
  threshold block; the old fold-every-turn + m*2 lines are deleted.
- campaign.cpp ctor: t1 seed loop (old :290) REMOVED.
- campaign.{h,cpp}: new private helper `seedContactAttitude(int ai)` setting
  dipState_[ai].attitude = aiDip_[ai].values.startAttitude, called at ALL
  THREE contact writers: firstContactPhase leg A (0x45f13 site), leg B
  (0x461a8 site), visibilityPhase receive leg. (Integration bug caught by the
  tFIRSTCONTACT P6 pin: arrival-based contact sets contacted_ OUTSIDE
  visibilityPhase — seeding only there left cells evaluated at att 0 < DW ->
  instant war. All-three-sites is the correct §20.3 reading.)
- campaign.cpp diplomacyPhase: passes
  `contacted_[kPlayer*Nowner_ + (i+1)] != 0` and `cfg_.govByte`.

MECHANISM VERIFIED via /tmp/probe_t204.cpp (linked libascend_core, t204
fixture shape, war forced from t2): t0 att=0 (inert), t1 att=340 (contact
seed), t2 320, t3 300 (attack channel intact), t4 256 atWar (clamp->DW path
intact), t5-t9 256 flat (NO every-turn drift), t10 258 (+2 = the gov==1
drift tick, matches §23.4 FLUDENTRI +1.00/tick scale), t11/t12 flat. The
five legs all fire as cited.

SUITE STATE WITH PORT APPLIED: 653 tests, 6 failed (was 650/0/0... actually
653/0/0 baseline). Failure map for the re-run:
1. campaign_visibility_law_oq026_t195 (test_campaign.cpp:764-773): fixture's
   AI is NEVER in contact (5-star chain s0..s4, no shared lane) so the
   alliance-on-turn-1 leg is inert under the cited law. FIX: make contact
   real (stage owners so a lane joins P and A, or advance until contactSeen)
   BEFORE expecting the alliance; the lane-share pins then follow.
2. diponattack_combat_phase_t204 (:166 t0 att==340 -> 0; :206 256 -> 258
   because the post-peace loop crosses turn 10). FIX: assert 0 at t0, 340
   after first advance, and re-key the 256-pins to turn<10 or expect 258.
3. invasion_combat_phase_clamp_t207 (:187/190): same shape — t0 340->0; the
   -20 lands on the SEEDED cell only after contact (probe shows contact at
   t1 in the sibling fixture; verify per-fixture).
4. invasion_capture_war_e2e_t208 (:218/237/238): same; E2 cascade values
   shift by the contact-seed timing + any t%10 tick crossed.
5. repelled_invasion_burns_and_clamps_tD34 (:189): same arithmetic shift.
6. ship_expansion_survives_gates (test_ships.cpp:143): THE REAL BLOCKER,
   below.

BLOCKER (design consequence, needs naming before the re-run can close):
with the cited law at gov==1 the headless --campaign galaxy is PEACEFUL
(§23.5) and seed 2024 — the gate 3l campaign (gate.sh ~:547, budget 1600)
AND the ship expansion guard (2400) — no longer RESOLVES to any Victory
inside the window (it previously resolved Extinct t1436 BECAUSE of the
divergence channel: AI decl war -> total war -> conquest cascade). Vendor
corpus says this is faithful (16/16 player-party wars, zero AI-initiated;
the vendor's own headless-equivalent would idle too — the corpus sessions
all have a HUMAN provoking). Consequence set the next iteration must
adjudicate: (a) widen windows cannot be the answer if resolution becomes
player-only; (b) gate 3l needs a victory-producing headless shape — the
candidates are --autoplay (exists, gate 3m-ish UI leg uses it: `--campaign 3
--autoplay --seed 9`) or a scripted player-hostility prefix; (c) PLAYTHROUGH
re-record follows whichever wins; (d) the expansion guard's PURPOSE is
anti-infinite-stall, so under a peaceful galaxy "no victory" is NOT a stall
signal — the guard needs re-aiming (e.g. autoplay, or assert finite
expansion facts instead of Victory). Do NOT solve this by weakening the
ported law.

HONEST NEGATIVE: no OQ row moved (OPEN-QUESTIONS open=[016,019] unchanged —
no row covers the drift writer; §23 owns it). Port code reverted to keep the
gate green; the law + probe + failure map above make the re-run build-time,
not research-time.

### 2026-11-29 iteration (tAI-DIPFIX-R2) — RE-APPLY + ADJUDICATE plan
Re-applying the port VERBATIM per the RUN LOG above (no re-derivation).
ADJUDICATION DECISION (made before code, per the RUN LOG blocker):
DOCTRINE (one rule, applied at both affected sites): "headless VICTORY
requires player hostility; idle-bot scenarios assert anti-stall FACTS, never
Victory." Basis: §23.4 corpus census — 16/16 player-party wars, ZERO
AI-initiated in trusted rows; the vendor's own unprovoked game idles (the
corpus sessions all have a human provoking). Therefore:
- gate 3l (headless seed-2024 VICTORY leg): add `--player-war-at N` to the
  headless campaign runner (scripted player-hostility prefix — the ONE
  corpus-faithful victory shape; --autoplay CANNOT work: 1600t x 250ms =
  400s wall > the 240s timeout, measured arithmetic).
- ship_expansion_survives_gates (test_ships.cpp): re-aim to anti-stall FACTS
  (expansion happened, ships launched, engine advanced every turn) instead of
  Victory — its purpose per its own comment is anti-infinite-stall, and under
  a peaceful galaxy 'no victory' is NOT a stall signal.
PLAYTHROUGH re-record follows honestly (idle-bot runs may end unresolved;
report, never fabricate).
PINS for the five legs (new file test_dipdrift_taidf.cpp) so the §23.4
mutation class (cadence 10->1, bias sign flip, gov term removal,
contact-seed->t1-seed) is CAUGHT at unit level:
 L1 driftDelta==0 for all turn%10!=0; L2 raw blend NOT normalised (race00
    coefficients reach |blend|>1); L3 round-bias sign (blend +0.5 -> +1,
    -0.5 -> -1, i.e. d=blend+sign*0.5 then frndint); L4 gov ladder
    {0,1,2} -> +2/+1/-2 AFTER the clamp (clamp then gov, per 0x3f004 vs
    0x3f086); L5 decideDipAction(contacted=false) returns None AND leaves
    attitude untouched; L6 cumulative +2 at t10 exact (t204 fixture pin).

MEASURED SUITE MAP with port applied (run_tests at port HEAD): 672 tests,
14 FAILED — exactly the 6 adjudicated sites, nothing else:
 test_campaign.cpp:770-779 (alliance leg, no contact in fixture)
 test_diponattack_t204.cpp:166 (340->0 pre-contact), :206 (256->258 = the
   +2 drift tick at t10, RUN LOG probe value)
 test_invasion_war_t207.cpp:187/190 (pre-contact 0; combat runs BEFORE
   visibilityPhase so the t1 -20 lands on the unseeded cell and the contact
   seed then OVERWRITES it), :218/237/238 (same shape)
 test_capture_law_tD34.cpp:189 (same)
 test_ships.cpp:147 (the BLOCKER — no victory in peaceful galaxy)
PHASE-ORDER FACT (campaign advance(): firstContact -> combat -> expansion ->
visibility -> diplomacy): an attack BEFORE first contact charges an unseeded
cell whose value the contact seed then overwrites. Fixtures must establish
contact BEFORE the attack legs (RUN LOG instruction, now mechanically:
advance once, THEN setWarForTest).
C2 CONTACT STAGING: setStarOwnerForTest(1,1) after c2 ctor -> lane0 joins
s0(P)/s1(A) -> contact at advance 1 -> alliance fires t1 (proposeAlliance
override 100). Lane-share pins re-read at run, law comments kept.

STATUS mid-iteration (2026-11-29): PORT APPLIED (verbatim shape), ALL 5
fixture sites re-keyed (contact-before-attack ordering; t195 stages real
contact via setStarOwnerForTest(1,1)), NEW pins test_dipdrift_taidf.cpp L1-L6
(cadence, raw-blend, bias+clamp order, gov ladder, contact-inert, cumulative
+2@t10), dip_mood envelope re-pinned to the RAW peak 3.0 (distinguishing vs
the retired normalised model). SUITE 678/0/0.
ADJUDICATION EXECUTED (doctrine above): gate 3l keeps the VICTORY leg and
gains --player-war-at (scripted player-hostility prefix, MEASURED: seed 2024
resolves Extinct t405 with the prefix at t50; WITHOUT the flag the run idles
peaceful past 1600 exactly as §23.5 predicts — the corpus-faithful shape).
ship_expansion_survives_gates re-aimed to anti-stall FACTS (fleet non-empty +
some AI gains a star; frozen galaxy stays red). WITNESS (600t, seeds 2/13,
headless): ZERO declared-war events both seeds; AI EXPANDS 1 -> 5/3/2/11/4/3
(seed 2) and 1 -> 7/5/5/3/5/5 (seed 13) — launches work, no war before
hostility. /tmp/wit_{2,13}.log.

MUTATION SWEEP (scripts/tAIdf2_mutate.sh, 5/5 CAUGHT, restore md5-verified:
dip 6943b085..., camp 249fce61...):
 M1 cadence 10->1            CAUGHT (209 failed)
 M2 round-bias sign flip     CAUGHT (13)
 M3 gov term removed         CAUGHT (5)
 M4 contact seed removed     CAUGHT (33)
 M5 contact gate removed     CAUGHT (3)
SWEEP-SCRIPT TRAP FOUND (banked): the verdict case pattern `*"0 failed"`
matches "10 failed"/"30 failed" as SUFFIXES — first sweep reported M2/M4
NOT-CAUGHT at 10/30 failures. Pattern is now `*", 0 failed"`. Any older
mutate script using the old pattern must be re-read before trusting its
verdicts (tAIl_mutate.sh has the SAME pattern — its historical verdicts
survive only because their counts happened to be <10 or BUILD-FAIL).

FINAL (2026-11-29, tAI-DIPFIX-R2 LANDED):
- SUITE 678/0/0 (672 + 6 new dipdrift pins). GATE_EXIT=0, LEDGER AUDIT OK,
  LEDGER INDEX OK. OPEN-QUESTIONS UNCHANGED open=[016,019] — HONEST NEGATIVE:
  no OQ row covers the drift writer; the law owns §23, so nothing closes.
- WITNESS AT HEAD (port applied, restored binary): seed 2024 --player-war-at
  50 -> Extinct t405; seed 23 -> Extinct t1224; seed 13 -> Extinct t654 (all
  FINITE). IDLE (no flag): seed 2024 no victory past 1600 (peaceful, §23.5
  prediction confirmed live); seeds 2/13 600t: ZERO declared-war events, AI
  EXPANDS 1 -> 5/3/2/11/4/3 and 1 -> 7/5/5/3/5/5 (/tmp/wit_{2,13}.log).
  Launches INTACT (tAI-DIPFIX step 5 condition satisfied — no re-queue).
- PLAYTHROUGH.md RE-RECORDED honestly with the hostility prefix on runs A/B/C
  (Extinct t405/t1224/t654; D/E unchanged).
- gate.sh 3l + record_playthrough.sh carry --player-war-at 50 with the
  adjudication comment; ship_expansion_survives_gates asserts anti-stall FACTS.
- SWEEP-SCRIPT BUGS FOUND + FIXED IN SCRIPT (both were false verdicts, caught
  by post-sweep suite failure + source grep): (1) verdict pattern `*"0 failed"`
  suffix-matches "10 failed"/"30 failed"; (2) M5 restore line `cp "$DIP"
  "$BAKD"` overwrote the backup WITH THE MUTANT before restoring, so the
  md5-verify compared mutant-to-mutant and the mutant SHIPPED into the tree —
  caught only because the post-sweep run_tests run went red on the contact pin.
  LAW: after ANY mutation sweep, rebuild + run the suite + grep the anchors
  before believing the sweep's own restore line.
