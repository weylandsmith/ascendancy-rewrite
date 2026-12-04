# tSYSSCR-21 — PORT THE ROSTER-SHUFFLE LAW (spawned by tSYSSCR-20)

Assignment (STATE.md): port the vendor roster law (fn 0x22ce4 tail 0x22f6c,
docs/re/income-law.md S-TSYSSCR20) into the rewrite: owner 0 = player species
NO DRAW; owners r=1..N-1 draw rng()%21 (FUN_0007824f LCG form) rejection-
sampled against rows 0..r-1, retries consume draws. Seed = port's own cfg.seed
on an ISOLATED stream (rosterLcg_, t295 precedent); vendor seed source is the
DOS clock with load-reseed — parity IMPOSSIBLE (tSYSSCR-20 F4/F5), portable
object = LAW + DISTRIBUTION.

## W1 — BLAST RADIUS ACTUALIZED (supersedes _wip_tSYSSCR20.md F7 where noted)
F7 listed: campaign.cpp:220-225 specOf build, ui/speciesmenu.cpp
speciesSpecnumOfOwner, tests asserting ascending order, gate-3l identity.
ADDITIONAL site found this iteration (F7 missed it):
- rewrite/src/main.cpp buildCampaign:304-316 loads the AI dip files
  raceNN.dip + abilities in ASCENDING specnum order (skipping the player)
  and hands them to the Campaign ctor, which indexes them aiDip_[owner-1]
  (campaign.h:1038, ownerName campaign.h:311) and abilities[i] -> ability_
  [i+1] (campaign.cpp:340-347). If ONLY specOf shuffles, the dip params
  (attitude, dialogue, displayName) and the ability byte desync from the
  owner's SPEC — the vendor keys every per-owner parameter off row+1
  (specnum) via the 0x44290 load hook (S-TSYSSCR20 F2a), so the port must
  order the dip/ability vectors BY THE ROSTER too.
- Therefore: a SHARED law function (single implementation, campaign.h free
  fn) called by BOTH campaign.cpp ctor and main.cpp buildCampaign, so UI,
  dip order and home tables can never diverge.
- PREFIX PROPERTY (needed for the ctor's aiCount clamp): the rejection law
  draws owners 1,2,...,N-1 IN ORDER from one stream, so roster(k owners) is
  a PREFIX of roster(k' owners) for k<k' (same seed/player). main.cpp may
  load aiWant dips; a ctor that clamps aiCount recomputes a prefix — dip i
  still belongs to owner i+1.

## W2 — DESIGN (implemented this iteration)
1. campaign.h: free fn
     std::vector<int> speciesRosterDraw(uint32_t seed, int ownerCount,
                                        int playerSpecies);
   = vendor law verbatim: row0 = playerSpecies (NO draw); r=1..N-1: advance
   LCG (s'=s*0x41C64E6D+0x3039, out=(s>>16)&0x7fff, same form as worldNext),
   v = out % 21 (MODULUS 21 incl. player spec — the vendor excludes the
   player by the collision scan vs row 0, NOT by a shrunk modulus; the
   32768%21 remainder bias is FAITHFUL — the vendor idiv-21 has it too);
   collision vs rows 0..r-1 -> redraw; accept -> row r. playerSpecies==-1
   (human): row 0 = -1 collides with nothing, AI draws span 0..20 (vendor
   always plays a species; no capture exists for a species-less game —
   documented default).
   Stream salt rosterLcg_ = seed ^ 0x5205u (isolated-stream precedent:
   homeLcg_ ^0x295, colonLcg_ ^0xc012; salt value is a named non-port — the
   vendor stream position is clock-seeded and unwitnessable).
2. Campaign member specOf_ + accessor speciesOfOwner(owner) / speciesRoster();
   ctor builds specOf_ via speciesRosterDraw(cfg.seed, aiCount+1,
   playerSpecies) REPLACING the ascending loop (campaign.cpp:220-225).
3. main.cpp buildCampaign: compute the roster FIRST, load raceNN.dip +
   abilities IN ROSTER ORDER (owner 1..N), so aiDip_[o-1] == dip of spec
   specOf_[o]. Contract: ctor dip/ability vectors are OWNER-ORDERED (doc
   updated: caller passes them roster-ordered, spec-order callers must
   reorder — production main.cpp is the reference caller).
4. ui/speciesmenu.cpp speciesSpecnumOfOwner: delegate to
   camp.speciesRoster() (single source of truth; the roster param stays for
   name lookup + null-roster callers).
5. TESTS asserting ascending order get re-keyed to camp.speciesOfOwner(o):
   test_homeplanets_tpld1 homeplanet_ai_species_table_tpld1 (T1/T2 keyed by
   the owner's ACTUAL spec), test_speciesmenu_t409 flagSpecnum==owner.
   Audit test_speciesportrait_t441 (spec[0]==playerSpecies — law-invariant),
   test_newgame_t393/t401, test_species.cpp.
6. NEW PINS (test_roster_tsysscr21.cpp): owner0==player always; AI specs
   DISTINCT and != player; domain 0..20; determinism per seed; prefix
   property (k vs k+1 owners same seed); COVERAGE across seeds (all 20
   non-player specs appear as some AI owner across a seed sweep — the
   distributional claim that ascending gets WRONG: ascending always yields
   the same subset); player-spec-exclusion across seeds; roster==ascending
   is rare (anti-ascending pin).

## W3 — GATE/TEST RISK (measure, don't assume)
- gate 3l headless smoke (--seed 2024 --player-war-at 50 --campaign 1600,
  asserts '^VICTORY ' within 240 s): AI identities/abilities/dips SHUFFLE,
  so campaign dynamics change. MUST re-run; if seed 2024 no longer resolves
  finite, that is a finding (tAI-AGGRESSION audit territory), report honestly
  — never fabricate.
- test_control_t291 + diplomacy/aipolicy tests keyed to owner identity may
  move; triage per the law (the law is the authority; ascending-order pins
  are exactly what F7 says to audit).
- gate-3l worldLcg_ trajectories: byte-identical by stream isolation
  (rosterLcg_ separate; worldLcg_/homeLcg_/colonLcg_ draw sequences
  untouched — home TABLE values per owner change with the roster, the DRAW
  stream does not).

## W4 — LANDED (this iteration)
Implemented per W2 exactly: speciesRosterDraw free fn in campaign.cpp (law
verbatim, salt inside), specOf_ member + accessors, main.cpp dip/ability
load in ROSTER ORDER (prefix property makes the aiWant clamp safe),
speciesSpecnumOfOwner delegates. Tests: 6 new pins
(test_roster_tsysscr21.cpp P1-P8), 4 fixture re-keys
(homeplanets_tpld1 re-keyed by speciesOfOwner; t409 flagSpecnum re-keyed;
tplace1 red/green 11->33; tbl1 buildlock 2024->33 — all re-measured via
rewrite/tests/probe_tsysscr21.cpp / probe_tsysscr21b.cpp sweeps under the
new terrain; the re-keys move the WITNESS, not the law).
SUITE: 766/0 (760 + 6 new pins).

## W5 — DISCOVERED WHILE PORTING (worth recording)
1. F7's blast-radius list was INCOMPLETE: main.cpp dip/ability load order
   is part of the roster contract (the vendor keys per-owner params off
   row+1 via the 0x44290 hook). Caught before wiring by tracing aiDip_
   indexing (campaign.h aiDip_[owner-1]).
2. The roster port perturbs worldLcg_ terrain geography INDIRECTLY: home
   TABLE values (T1 size idx) depend on which spec holds each owner, so
   cell-draw consumption shifts and every later star's terrain moves. Any
   terrain-geometry fixture keyed to a seed is a casualty class (3 found,
   all re-keyed by measurement, none weakened).
3. The t409 flagSpecnum==owner pin was an ascending-order ASSUMPTION
   masquerading as a law pin; re-keyed to flagSpecnum == speciesOfOwner
   (the actual UI law).
4. P5 coverage pin (all 20 non-player specs across 400 seeds) is the
   distributional discriminator vs the old ascending stand-in (which could
   only ever emit {0..5}\{player}).
