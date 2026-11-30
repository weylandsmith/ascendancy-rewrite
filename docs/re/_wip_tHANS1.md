# _wip_tHANS1 — Hanshak discovered-from-start (D35 user law)

USER LAW (D35 verbatim, DECISIONS.md): "they're available to be talked
to - they've been discovered... When the player plays as the Hanshaks,
they can see all the AI opponents from the beginning."

ASSIGNMENT (STATE.md tHANS-1):
 (1) corpus re-read: ability-4 pairs' state bytes in the 200-save corpus
 (2) LIVE scratch session vs/with Hanshaks: diplomacy chooser at t1
 (3) both NEGATIVE -> cite + queue user ruling; POSITIVE -> derive the
     state writer and port it. Budget <=2.

## S0 — Standing facts carried in (cited)
- SA_KnowRaces = ability 4 = HANSHAKS (docs/re/species.md L16: row 4,
  "Telepathic Diplomats", power power-class).
- ABILITY-byte code consumers: MEASURED NEGATIVE across three whole-image
  sweeps (191,438 instr; dispatcher 0x43b10 keyed row+0x19d-5 cases 5..0xf
  only) — docs/re/diplomacy.md §22. help.txt L1803 "talk to all other
  races from the start" = TEXT+DATA only in the image (tFIRSTCONTACT).
- Banked residues this task chases: (a) .dip/scenario DATA side — 0x4460f
  writes row+0x19d, init writer 0x3e69c stores 0; check the scenario seed
  path running AFTER for ability-4 races; (b) dipState seed in fresh
  saves; (c) NO LIVE HANSHAK SESSION EVER RUN.
- Save-record algebra (scripts/r207_opinion_census.py, verified over 20
  saves): Memory member; P0 law via r1_slot.anchors_cached; row0=+0x12E16
  stride 494; nraces = u32[+0x13B96]>>16; ability byte row+0x19d; states
  byte row+0x1C0+2*a; att word row+0x1B2+2*a. State enum: 0=UNKNOWN,
  1=CONTACT (t180 contact writer 0x45f0f), 2=WAR (t85b), 3=ALLIANCE (t189b).

## S1 — corpus census (ability-4 pairs) [VERIFIED, scripts/tHANS1_corpus_census.py]
662 saves scanned (bank-* + playcap). ability_byte_distribution =
{0:642, 2:642, 4:20, 11:642, 18:20, 19:642, 20:20}: the ONLY 20 saves
containing an ability-4 race are the tutorial session
work/r1/bank-t273-tutorial645 (t=645, nr=3 — Fludentri(20)/Hanshaks(4)/
Chronomyst(18)). early_saves(t<=10)=0 — NO fresh-campaign save in the
corpus holds a Hanshak, so the "scenario seed for ability-4" question is
NOT decidable from the corpus (honest negative, not a refutation).
Tutorial detail (t645): Hanshak row v1 states=[1,0,1] — CONTACTED with
both races at t645 (att 469/469 vs START_ATTITUDE 440 drift). NOT evidence
of pre-discovery (t645 is far past first-contact), but consistent with the
user law. race bytes: row+0 word holds 65283/65286 (=0xFF03/0xFF06 high-
byte-shifted variants; race idx via >>16 gives 3/6 == ability 4/18 owners
= Kambucha/Chronomyst idx — the save's player is idx0 Fludentri per
psCand=0 candidate at 0x7458e; candidate unvalidated, REPORT only).
CORPUS VERDICT: INCONCLUSIVE (no fresh Hanshak save exists). Step (2)
live session is the deciding measurement.

## S3 — WRITER FOUND: FUN_00022ce4 (scenario init), final ability loop
[VERIFIED ghidra decompile + save arithmetic]. Loop over race rows, key =
struct +0x1a3 == DS row+0x19d (ability byte; struct/DS skew +6, same 0x1ee
stride). Branch cVar3==4 (KnowRaces) — NO player gate (unlike the ability-3
branch's v==DAT_0007458e): for every other race:
  row(self) DS+0x1b2+2*other (att[other->self]) := self's +0x1d5
      (START_ATTITUDE of the HANSHAK row)
  row(self) DS+0x1c0+other (state[other->self]) := 1
  row(other) DS+0x1b2+2*self (att[self->other]) := other's +0x1d5
  row(other) DS+0x1c0+self (state[self->other]) := 1
SAVE VERIFICATION ck001 (t=0, ab [0,15,13,19,4], Hanshak=v4):
  row v4 atts=[440,440,440,440,-] == Hanshak START_ATTITUDE 440 (race04.dip)
  row v0 att[->v4]=340 == v0 +0x1d5; v1 440; v2 310; v3 320 — each row's OWN
  START_ATTITUDE, EXACTLY the t180 contact-transition seeding law applied at
  scenario init. States 1 both directions. 4/4 campaigns consistent (S2b).
  (row+0x1db read raw = -4/-3/-5/-1/-1 is the NEXT-field overlap artifact of
  reading float pairs as shorts; +0x1d5 is the START_ATTITUDE word.)
PORT MAPPING: contacted_ (row 0 carries relation state, campaign.cpp:1902)
gets the bidirectional 1s at construction; dipState_[ai].attitude (the AI's
own row projected on the player pair) gets seedContactAttitude(ai) — the
vendor's "own START_ATTITUDE" law. Player-side cell (att[h->p] in row p) has
NO port home (dipState_ is AI->player; banked residue). Consequences that
fall out of EXISTING gates: playerKnows(Hanshak) true at t1 (campaign.h:255
reads contacted_); diplomacy chooser + drift run for the pair from t1
(vendor drift skips only state-0 cells 0x3f0d4 — faithful); first ARRIVAL by
the Hanshak does NOT fire event04 (state!=0 gate 1945/2001 == vendor EP_FINDRACE
0->1-only law §18).
PIN STATUS: know_races_does_not_precontact_tFIRSTCONTACT
(test_firstcontact_tFIRSTCONTACT.cpp:256) asserts the REFUTED law — invert.

## S2b — LAW CONFIRMED across 4 independent fresh campaigns (ZERO capture,
## reusing tGROW-1 + October checkpoint banks). Aggregate over all saves
with t<=12 (226 saves, scripts inline census of bank-*/**/*.sav +
r1ad-*/ck/*.sav):
  campaigns WITH an ability-4 race: r1ad-20261006-125117 (nr=7, Hanshak
  idx2), -131350 (nr=7 idx2), -20261130-020233 (nr=5), -20261130-022410
  (nr=5 idx4). 19 samples, t=0..3: EVERY pair touching the ability-4 race
  holds state 1 (12/12, 12/12, 8/8, 8/8 — 100%), EVERY other pair state 0
  (other_nonzero=0 in all 226 early saves incl. 207 no-ability-4).
  State already 1 at t=0 ck001 (before any ship moves) => SCENARIO-INIT
  SEED, not contact.
VENDOR LAW (tHANS-1, measured): at scenario init, for every race pair
touching a race with diplo ability byte == 4 (SA_KnowRaces / HANSHAKS),
relation state := 1 (CONTACT) in BOTH directions; all other pairs 0.
=> D35 user law is VENDOR LAW. The tFIRSTCONTACT §22 "MEASURED NEGATIVE
for any code consumer" stands only for the ABILITY-DISPATCHER consumers
(0x43b10); the scenario-init SEEDER was missed by those sweeps and is
proven by save state. The pin know_races_does_not_precontact_tFIRSTCONTACT
is FALSIFIED (asserts the seed does NOT happen; the vendor does it in 4/4
campaigns) and must be retired/inverted with the port change.
## S2 — POSITIVE MEASUREMENT from tGROW-1's existing checkpoint bank
work/r1/r1ad-20261130-022410/ck/ck001.sav (VENDOR game, fresh campaign,
t=0, nr=5, abilities [0,15,13,19,4] — v4 = HANSHAKS AI, player = v0):
  states matrix (row=victim v, col=actor a, row+0x1C0+a law r207):
    v0 [0,0,0,0,1]  v1 [0,0,0,0,1]  v2 [0,0,0,0,1]  v3 [0,0,0,0,1]
    v4 [1,1,1,1,0]
=> EVERY pair involving the ability-4 race holds state 1 (CONTACT, t187
enum) at t=0, BOTH directions; every other pair 0. ck002 (t=55) matrix is
IDENTICAL — zero contact events fired in 55 turns, so the 1s are a
scenario-init SEED, not contact. => VENDOR LAW: ability-4 pairs are
DISCOVERED from the start. D35 user law MATCHES vendor law (no conflict;
D34's "DEVIATION" framing is superseded — implementing this is FAITHFUL).
tFIRSTCONTACT's "know_races_does_not_precontact" pin is FALSIFIED by this
save (the sweeps missed the seeder; §22 MEASURED NEGATIVE must be amended).
Writer derivation in progress (row+0x1c0 = 0x12fd6+494*v per §18 latch
address identity).

## S1c — static: .dip loader FUN_00044290 decompiled [VERIFIED ghidra]
Loader parses the DIPVALUES ladder into row+0x1c9..0x1e5 (declare-war
..bio-sine floats), then TAIL: `*(u8*)(row+0x19d) = *(u8*)(param_1+1)` —
the ability byte is copied from the race-row header byte +1 (the SA_ token
id), and `*(u32*)(row+0x19e) = 0` zeroes the following dword. NO state
(+0x1c0) write anywhere in the loader: the DATA side seeds NO discovery
state. Scenario-seed hypothesis for row+0x1c0 via the .dip path: REFUTED
at this writer. Next candidate: the SA-body dispatcher 0x3eb22 (aicode.md
:1153 — race==ds:0x7458e branch, event 24 only for the player race).

## S1b — static: race04.dip DATA [VERIFIED]
race04.dip DIPVALUES: DECLARE_WAR 150 ACCEPT_PEACE 200 PROPOSE_PEACE 350
BREAK_ALLIANCE 470 ACCEPT_ALLIANCE 600 PROPOSE_ALLIANCE 750
START_ATTITUDE 440 SHIP_PATIENCE 50 NEG_PLAYER_TURNS 50. ACTIONS include
DA_Discover ("The %m extend warm greetings to the %y.") +
DA_DiscoverAskHelp — an action family the chooser can use when a pair
DISCOVERS. No per-race ability field in the .dip (ability comes from the
SA_ token in the header via raceneg loader 0x44290 -> 0x4460f writes
row+0x19d, aicode.md:931).

