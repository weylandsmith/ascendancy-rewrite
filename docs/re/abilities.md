# Species special abilities — roster, effects, and wired semantics

Closes the audit finding "SA_* tokens parsed but unwired".
Roster source: docs/re/species.md (history.txt + raceNN.dip headers).
Effect source: `extracted/ascend00/help.txt` blocks `help abilNN`
(L1713-2511, [verified] 21 blocks, gate 3m via scripts/ability_probe.py).
Code: rewrite/src/game/species.{h,cpp} (roster, charge split, effect notes),
rewrite/src/game/campaign.cpp `abilityPhase()` + hook sites.

## §1 Roster reconciliation [verified]

Three sources agree on specnum order 0..20:
- raceNN.dip header tokens `SA_<Name>` (20 of 21 files);
- help.txt `// SA_<T>` + `help abilNN` blocks (all 21; indices contiguous,
  tokens and titles unique — probe-asserted);
- history.txt blurb names (docs/re/species.md mapping).

**race02.dip is the exception**: its header is `Diplomacy text for Orfa.`
with NO token [verified raw bytes]; its ability resolves to SA_BuildOnBlack
via help-abil02 title "Orfa" + position agreement (loadAbilities cross-check;
unit test species_roster_three_source). Header display names are NOT
identity-checked on tokened headers — the two sources disagree on spelling
("KAMBUCHA" in race03.dip vs "Kambuchka" in the help title), so the token is
the identity.

## §2 Effect mapping (vendor text -> wired behaviour)

Charged abilities fire on the MEASURED cadence law (t100): a per-owner
counter counts up from 0 and the body runs on the turn it equals
abilityChargeTurns() exactly (first activation turn == cad), then resets.
THE PLAYER ROW IS EXCLUDED FROM THAT AUTO-FIRE AND FIRES FROM ITS DIALOG
(tRES23, docs/re/ability-fire-tres23.md F2/F5/F6/F7/F8): the turn tail 0x3e7cf/
0x3e7db/0x3e7df increments row+0x19e for EVERY ability row INCLUDING the
player's, but the body call 0x3eb3c skips the player row unless the autoplay
toggle dword [0x10ba4] == -1 (measured 0 in 317/317 banked saves,
scripts/tRES21_eventflag.py); at EXACT equality 0x3e803 the player instead
gets ring event TOPIC 24 (0x3e807 `call 0x55a60` edx=0x18 = help.txt
2982..2991 "Your species has amassed enough energy to use its special
ability.", ONE button OK msg 0, no goto). THE HUMAN FIRE PATH is the
ABILITYWIN dialog confirm leg (handler 0x37b6c — class-record slot file
0x8893c; msg 50 + param1 1 -> 0x37cad `edx=1, call 0x43b50`; the query leg
0x37bab probes with edx=0 and rebuilds the "%d day%s" line only on the
not-ready branch 0x37bc5). THE GATE IS THE BODY'S OWN 0x43b7c (`cad >
counter` returns 0 touching NOTHING); a ready fire runs the effect switch
and stores counter := 0 via 0x441c9 -> 0x4400a EVEN WHEN THE BODY NO-OPS,
and the confirm leg IGNORES the verdict — it swaps the panel to the abresNN
result block either way (0x37cad sprintf "abres%02d" + 0x33f40; 14 result
blocks = the charged indices {5..14,16,17,19,20}). Port:
Campaign::fireAbilityFor + the topic-24 notice + the dialog fire/swap in
ui.cpp; pins tests/test_abilityfire_tres23.cpp x10, mutation 6/6
(scripts/tRES23_mutate.py). One-shot flags clear at every turn boundary in
abilityPhase(). Every token's one-line note lives in species.cpp `kNotes`
(probe asserts 21/21 cite `[help.txt L`).

| ability | help.txt | wired effect |
|---|---|---|
| SA_SuperMarines | L1723 "planetary invasions will always succeed" | invasion always captures, capped ONE per owner per turn and charged the Ship hull cost 20 (planitem.txt row, ships.md §1). Both constraints are documented consequences: the text guarantees an attempt, not N attempts; an invasion costs ships or the Minions take a star per border per turn (measured: extinction-of-all on 8/8 seeds, PLAYTHROUGH Control runs destroyed). |
| SA_DoubleHull | L1743 "double-strength hulls" | halves incoming SA_SapAlienPower hits (15->8; the only damage channel the model has — see below). |
| SA_BuildOnBlack | L1763 "build on black planet squares" | **FILED NO-OP**: the sim has no planetary grid/buildable-slot model; "black square" has no referent. Roster-visible, no state to change. |
| SA_KnowHomeWorlds | L1783 "see all alien home stars" | **WIRED t195 (OQ-026 CLOSED)**: owner bits OR into every ALIEN HOME star's select/lane-follow twin (obj +0x16/+0x17 analogs `starLaneVis_`/`starSelVis_`) at scenario init — campaign.cpp `seedVisibility()`, pinned `campaign_visibility_law_oq026_t195` (case 5). Consumer law: ships.md S23 L9 (star-click FUN_00028e70 gates select on +0x17 & viewer, lane-follow on +0x16; stars are always DRAWN). [documented model: the vendor's internal consumer of the ability flag is unmapped — help.txt is the effect law and the mask layer is the only consumer surface proven to exist.] |
| SA_KnowRaces | L1803 "talk to all other races from the start" | **FILED NO-OP**: dialogue is never gated by contact in the sim. |
| SA_HealShips | L1824 "repair all damage to your ships" | clears own fleetDamage (the power pool). |
| SA_ForcePeace | L1870 "force all aliens to make peace" | ends ALL of the user's wars (war table symmetric bits) — DIVERGENCE banked t280 (aicode.md §6.3 amendment E2): the vendor body floors att[x->self] at each x's own PROPOSE_PEACE+20, arming x's chooser to propose later; peace arrives via the chooser chain, not same-turn. Rewrite cannot carry the floor (no player->AI attitudes). |
| SA_DoublePower | L1917 "double the power of all your ships" | attackScore x2 for the owner, this combat only (L1945 "for the rest of this turn"). |
| SA_RepelAlienShips | L1965 "warp alien ships out of your colonies' stars" | removes in-transit enemy ships whose TARGET is a user-owned star. |
| SA_SapAlienPower | L2012 "wipe out the power of all alien ships in systems you occupy" | +15 fleetDamage to each at-war owner of a star adjacent to a user star (8 vs DoubleHull). fleetDamage subtracts from attackScore and regens 5/turn (documented defaults). |
| SA_Cornucopia | L2059 "turn your least populated colony into a rich world" | CITED BODY LAW t281 (0x43de4): owned planet MIN pop (+0x42, skip terrainRow/+0x16==10 — the zero-barren weight row, NOT homeworld: measured r1_t281_w16_census.py), repaint every SURFACE cell (bound +0x18) with raw class {0,1} to a uniform {2,3,4}; income arrives via the T35 class-cell bonuses. Old richPros+=2 stand-in DELETED t281. |
| SA_BumpShipsInLanes | L2106 "bump all ships in star lanes backward to their stars of origin" | clears ALL in-transit fleets (model has no idle in-lane ships, so return-to-origin == removal; L2134 vendor result text says the same). |
| SA_StealResearch | L2154 "steal any technology known by at least two other races" | acquires every tech held by >=2 other owners (exact holder-count rule from the text); if the stolen row was the race's own research target, the target is cleared to re-pick (cited body law 0x43eec target-reset leg, added t256). |
| SA_ShieldPlanets | L2201 "all your colonies invincible for one day" | own stars skip capture this combat (one-shot). |
| SA_MoreMaxPop | L2248 "increase the maximum population of all your colonies" | CITED BODY 0x4402a (t280, aicode.md §6.3 amendment E1): every owned planet's PRE-CLAMP cap seed word +0x55 += 2 then recalc 0x38ba4 — wired as capBase += 2 (the old +25 post-clamp bonus was wrong operand AND magnitude; field deleted). |
| SA_KnowStarLanes | L2295 "see all star lanes" | **WIRED t195 (OQ-026 CLOSED)**: owner bit ORs into EVERY lane mask (`laneVis_`, rec+0x20 analog) at scenario init — campaign.cpp `seedVisibility()`, pinned `campaign_visibility_law_oq026_t195` (case 4, both the player-species route and the race-token route). Consumer law: cosmos list builder FUN_00028fc0 withholds any lane with `rec+0x20 & viewer_mask == 0` (never drawn, never clickable; ships.md S23 L9). Passive (cadence word 0, L6 zero-set {0..4,15,18,21}) — effect applies once at init and is sticky (OR-only law, S23 L5). NOT a sim-side expansion cheat: the AI colonisation-target gate stays as measured (campaign.cpp expansionPhase comment). |
| SA_BlockStarLanes | L2314 "block all star lanes entering your colonized systems" | launches and invasions into blocked stars forbidden this turn (one-shot). |
| SA_CauseWar | L2361 "alien species to strongly dislike any species at war with you" | t256 wiring RETIRED t280: the corrected body law 0x440b5 (aicode.md §6.3 amendment E3) ceilings att[x->k] (third party x toward enemy k) at x's OWN DECLARE_WAR — every cell is AI->AI, state the rewrite does not carry, so the case ANNOUNCES ONLY under every owner. Retired pin species_cause_war_hatred_ceiling_t256 -> species_cause_war_two_party_boundary_t280 (control differential). |
| SA_FastLaneTravel | L2409 "move quickly through star lanes" | +1 launch hop in driveHopsFor before the [1..3] clamp (hop scale itself OQ-019). |
| SA_FreeResearch | L2429 "immediately achieve any discovery you are pursuing" | the QUEUED tech completes instantly (L2457 "complete in one day"); NOTHING happens with an empty queue — the cited body law 0x4414e gates on target != 0xffff (t256 removed the uncited "cheapest available" fallback leg) — YET AN EMPTY-QUEUE PRESS STILL CONSUMES THE WHOLE CHARGE (0x44165 `je 0x4400a` lands on the reset that the edx==1 leg pre-stored 0 into at 0x441c9; tRES23 F5). FOR A HUMAN PLAYER THIS IS A DIALOG ACTION, NOT AN AUTO-FIRE: Use^Ability (help.txt msg 1) -> ABILITYWIN handler 0x37cad -> the body, then the panel swaps to the abres19 result block "Done.  Your research will be complete in one day." (help.txt 2449..2463, ONE button OK msg 0). Pinned species_free_research_completes_only_the_queued_row_t256 + tres23_* x10 (docs/re/ability-fire-tres23.md). |
| SA_IndustryBoost | L2476 "boost the progress on all your colonies' projects" | every owned planet WITH a pending project gains +100 on its build accumulator (cited body law 0x4418e `WORD [p+0x50] += 100` behind the [p+0x54]!=0xff pending gate, income-law.md S8; t256 replaced the wrong-operand ind_+=20 default — ind_ is the ship-launch budget). Pinned species_industry_boost_is_per_planet_accumulator_t256 (control differential). |

## §3 Numeric defaults and RNG discipline

- **Charge period: MEASURED per-ability cadence table** (t100, OQ-020
  CLOSED; docs/re/aicode.md §6.4). WORD[0x6780+2*ability] embedded in
  ascend.exe (live playcap/save/60.sav == restored FILE 0x89330, zero
  writers image-wide): cad = {5:60, 6:100, 7:62, 8:77, 9:90, 10:150, 11:70,
  12:63, 13:66, 14:72, 16:92, 17:100, 19:89, 20:68}, zero exactly at
  {0..4,15,18,21} == the passives. Semantics (campaign.cpp abilityPhase):
  counter counts UP from 0 (original row+0x19e) for EVERY row including the
  player's (0x3e7cf/0x3e7db/0x3e7df, gated only by the has-ability bit); an
  AI row fires iff counter == cad EXACTLY and resets to 0 on fire (exit T1
  0x4400a). THE PLAYER ROW NEVER AUTO-FIRES (0x3eb2c autoplay gate, toggle
  [0x10ba4] measured 0 in 317/317 banked saves) — it gets the topic-24
  readiness notice at exact equality and fires manually, where the gate is
  the body's `cad > counter -> return 0` (0x43b7c), i.e. AT-OR-AFTER cadence,
  and the reset happens on any accepted fire (tRES23, ability-fire-tres23.md F2/F6).
  The earlier 30-turn "a month" default is FALSIFIED per-ability. Verify
  tool: scripts/r1_t100_cad_verify.py (C++ table == FILE leg == LIVE save
  leg).
- **Turn order**: abilityPhase runs FIRST in advance() so ForcePeace shields
  the user from that turn's combat and BlockStarLanes gates that turn's
  launches. One-shot flags cleared here.
- **RNG DISCIPLINE (hard rule)**: campaign dynamics draw exactly two
  mt19937 values per evaluated border pair (atk noise, then def noise).
  Ability branches must not add or skip draws. An earlier cut drew def noise
  only on the non-SuperMarines branch; seed 2024 matched HEAD through t40 yet
  diverged by t195 purely from stream drift (self-caught via head-vs-work
  diff bisection). The def draw is now unconditional.
- fleetDamage is a per-owner abstraction of "ship power" (no per-ship hull
  bookkeeping exists — OQ-019); regen 5/turn, SapAlienPower +15, floor 0.
  A generic per-capture damage channel was tried and REJECTED: it starved
  non-healing empires into death spirals and turned 8/8 PLAYTHROUGH seeds
  Extinct (self-caught by the victory-distribution sweep).

## §4 Player species selection

`--species N` (0..20) grants owner 0 the specnum-N ability; the AI slot that
species would occupy is skipped (six AI = first six specnums excluding the
player's). Default -1 = human (player.dip carries no SA_ token [verified]).
traceLine() carries `SA_<Token>` when set. Slot-assignment policy of the
original is runtime-blocked (documented default).

## §5 Verification

- gate 3m: ability_probe.py (21 blocks/14+7 split/race02 title match/kNotes
  21 cited/4 filed no-ops) + a 65-turn smoke asserting SA_HealShips fired
  (cad 60, t100).
- unit tests rewrite/tests/test_species.cpp: roster three-source,
  bad-dir rejection, charge split + MEASURED cadence table pin (t100),
  every-token-noted, firing schedule (t60 count-up law), ForcePeace ends
  war, ShieldPlanets one-shot,
  BlockStarLanes flag, MoreMaxPop/Cornucopia, StealResearch bounds,
  player-species selection + no self-duplicate, silence without abilities,
  victory reachable with abilities, determinism with abilities.
- 70/70 total tests green; seeds {1,42,2024} Control, {3,7,13,99,555}
  Extinct — both victory files still exercised (PLAYTHROUGH regenerated).
