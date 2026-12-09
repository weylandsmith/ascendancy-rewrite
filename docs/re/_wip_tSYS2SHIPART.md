# tSYS2-SHIPART — D44 item 8 REPEAT: orbital "ship" slot still shows Orbital
# Missile Base art. REPRODUCE-FIRST (the law is closed at tPLN2-3).

## S0 — step (1) of the assignment: DID THE FIX SHIP? YES (negative result, banked)
- `git status --porcelain` empty at 2026-12-09T02:05 (tree clean).
- `git merge-base --is-ancestor df35762e HEAD` -> TRUE. df35762e "Orbital ship
  slots now draw the race's own ship art, not the build icon" dated 2026-12-06,
  and CHANGELOG.md carries its line under 2026-12-06 ("Orbital ship slots now
  draw the race's own ship art, not the build icon").
- So the publish tree (scripts/publish_public.sh = fresh clone + history
  filter; excludes game/ extracted/ work/ docs/assets scratchpad) contains the
  fix. NOTE: publish excludes `extracted/`, and every shape lib loads from
  `dataRoot + "/extracted/ascend01/data/..."` (ui.cpp:332..655) — so the
  shipped build needs the user to supply the extracted data dir; the user DOES
  see planitem art (the missile base), so the libs are present and loadable in
  their tree. Not a missing-asset defect.
=> Step (1) is a NEGATIVE. Moving to step (2): the KEY, not the law.

## S1 — THE DEFECT CANDIDATE FOUND BY READING THE THREE CALL SITES (unverified)
Vendor table `WORD[ds:0x6fd60 + 2*i]` (tPF-4 P6, 60/60 banked saves, registry
name join shp.md S2) holds, for i = 0..20, shape-lib ids 14..34 SEQUENTIAL:
    i 0..6  -> SMSHIP19, SMSHIP02, SMSHIP11, SMSHIP00, SMSHIP09, smship05, smship06
    i 7..13 -> DKSHIP19, DKSHIP02, DKSHIP11, DKSHIP00, DKSHIP09, DKSHIP05, DKSHIP06
    i 14..20 -> gizmos, planets, planitem, restree, raceflag, racering, smhome
The i=14..20 tail is the tell: a table indexed by SPECIES (0..20) would hand
species 14..20 their ship art from gizmos.shp / restree.shp, and species 7..13
a DKSHIP file that does not exist in ascend01.cob. It cannot be a 21-species
table. It is 7 smship slots (i 0..6) + 7 dkship slots (i 7..13) + the global
libs starting at 0x6fd80 — and 0x6fd80 is INDEPENDENTLY MEASURED = 30 =
'data\planitem.shp' (tPF-4 P6), which is exactly i=16 in the sequential
reading (0x6fd60 + 2*16 = 0x6fd80). So the region is a run of adjacent lib-id
words and the SHIP sub-table is 7 deep: indexed by a 0..6 SLOT, not a 0..20
species id.
Docs disagree on the index NAME (all cite the same address):
  docs/re/_wip_tSYS2DETAIL.md:98   "0x14d0f dx = WORD[0x6fd60 + 2*owner]"
  docs/re/_wip_tSYS2HOVER.md:255   "art rec = WORD[0x6fd60+2*owner]"
  docs/re/_wip_tPF4.md:107         "WORD[ds:0x6fd60 + 2r], r = specnum"
  docs/re/_wip_tPLN2-3.md:56       "lib := WORD[([ship+0x54] sar 16)*2 + 0x6fd60]"
The port inherited BOTH readings: ui.cpp:5367 (system-view ship row) indexes
`smshipLibs[owner]` with an `owner < 7` guard, while ui.cpp:3845 (orbital slot)
and ui.cpp:4032 (planet project list) index `smshipLibs[specnum]` where
specnum = camp.speciesRoster()[owner] in 0..20, guarded `spec < 7` (ui.cpp:3823
shipLibOk). With specnum >= 7 the guard fails, the ship arm is skipped, and the
draw falls through to the ITEM arm -> planitem record 23 = ORBITAL MISSILE BASE
ICON. That is verbatim the reported symptom.
SECOND ORDER: kShipShapeFile = (19,2,11,0,9,5,6) is the MEASURED CONTENTS of the
vendor's 7 slots in the banked saves (tPF-4 P6). If the slot index is the OWNER
index, those seven values ARE the banked saves' race roster, and the correct
port law is `smship{ roster[owner] }.shp` — the port instead hardcodes the
roster as a permutation and indexes it by specnum, a double indirection.
WITNESS-COINCIDENCE EXPLANATION for why tPLN2-3's witness passed: the banked
saves' player ships all had [ship+0x54]>>16 == 0 (tPLN2-3 T4, 169/169) and the
table slot 0 resolves to smship19, and t434b measured the player's row art as
byte-identical to smship19.shp. A player at slot 0 whose species is 19 draws
smship19 under BOTH readings — a single-roster witness cannot distinguish them.

## S2 — MEASURED ARBITRATION (scripts/tSYS2SHIPART_owner_arbiter.py, 2026-12-09)

THE TEST. Two laws make different predictions whenever the game's roster is
not the identity permutation, so banked saves from DIFFERENT lineages decide
it. Per save: read the roster rows (ds:0x12e16 = STATE+6, stride 0x1ee,
[row+0] == owner index r as the row-validity law, [row+1] = specnum 0..20;
writer 0x3e6bc, docs/re/income-law.md S-TSYSSCR21) and the slot table
WORD[ds:0x6fd60 + 2i] i=0..20 resolved to registry names (ctx ds:0x9f10c +
0x7d0 + id*0x32, shp.md S2). Pointer law: ds-relative D -> member 0x242000+D+H,
H from the 639/479/640/480 + "DATA" signature at ds:0x48518.
  TEST-A (OWNER law)    name(TABLE[r]) == smship{roster[r]} for every owner r
  TEST-B (SPECNUM law)  name(TABLE[s]) == smship{s} for every spec s in roster

RESULT — 642 saves decoded across work/r1/bank-*, TWO distinct rosters (two
game lineages; the table is unanimous WITHIN each lineage):
  roster [19, 2, 11, 0, 9]  (622 saves) table slots 0..4 =
      smship19.shp smship02.shp smship11.shp smship00.shp smship09.shp
  roster [20, 4, 18, 0, 9]  ( 20 saves) table slots 0..4 =
      smship20.shp smship04.shp smship18.shp smship00.shp smship09.shp
  TEST-A: yes 10 no 0   TEST-B: yes 0 no 10
=> OWNER-INDEX LAW CONFIRMED, SPECNUM-INDEX LAW REFUTED. The slot table IS the
game's roster in OWNER order: the loader loads each race's ship lib in owner
order, so slot i holds smship{roster[i]}.shp. The second lineage is the proof:
its slot 0 is smship20, not smship19 — the content MOVES with the roster, so it
cannot be a species-indexed constant table.
  MEASUREMENT PITFALL (banked, cost one false negative): the registry names are
  Windows paths ("data\smship19.shp"). os.path.basename does NOT split
  backslashes on Linux, so the first run scored TEST-A 0/10 — an artifact, not a
  result. Split on BOTH separators. The earlier scripts/tPF4_jt_and_registry.py
  has the same class of bug AND a live NameError (`base` undefined at line 112 —
  it cannot run at all as committed; its 60/60 numbers came from an earlier
  working copy).

## S3 — WHY THE PORT SHOWS THE MISSILE-BASE ICON (the defect, now causal)

The port baked the BANKED CORPUS'S ROSTER into a constant:
  rewrite/src/ui/planetview.h:472  constexpr int kShipShapeFile[7] = {19,2,11,0,9,5,6}
and loads smshipLibs[i] = smship{kShipShapeFile[i]}.shp (ui.cpp:572-581). Under
the measured law the correct load is smshipLibs[i] = smship{roster[i]}.shp —
the port is one indirection deep, and then indexes that double-indirected array
by the WRONG KEY at two of its three ship sites:
  ui.cpp:5367  smshipLibs[owner]        <- OWNER: right key, wrong array
  ui.cpp:3845  smshipLibs[shipSpec]     <- SPECNUM: wrong key (orbital slot)
  ui.cpp:4032  smshipLibs[rowSpec]      <- SPECNUM: wrong key (planet build list)
  ui.cpp:3823  shipLibOk(spec): spec < 7 AND lib loads  <- the guard that turns
                                          the wrong key into the REPORTED BUG
THE FAILURE IS ARITHMETIC, NOT ROSTER-LUCK: the player is owner 0, so the
orbital arm looks up smshipLibs[roster[0]]. For the banked corpus's own roster
roster[0] = 19, so the lookup is smshipLibs[19] on a 7-element array — the
`spec < 7` guard fails, the ship arm is SKIPPED, and the draw falls through to
the item arm: planitem record 23 = the ORBITAL MISSILE BASE icon. Exactly D44
item 8. 14 of the 21 species have specnum >= 7, so most new games draw the
missile base in every orbital ship slot; only roster positions whose specnum is
0..6 draw anything at all, and they draw the WRONG race's hull.
WHY tPLN2-3'S WITNESS PASSED (the witness-coincidence, now explained rather
than assumed): its corpus was the single lineage whose roster is
[19,2,11,0,9,5,6]. Its T4 measurement "[ship+0x54]>>16 == 0 for all 169" is the
OWNER field (scripts/r1_slot.py:153 names it `owner`), and slot 0 of that
lineage holds smship19 — so owner-index and specnum-index draw the same file
there and the corpus could not distinguish the two laws. A single-lineage
witness cannot arbitrate an index law whose two candidate keys coincide in that
lineage. THE GENERALISATION WAS THE ERROR, NOT THE MEASUREMENT.

## S4 — PORT FIX (owner-keyed, roster-loaded)

1. ui.cpp ship-lib load: smshipLibs[i] = smship{roster[i]}.shp for i in
   0..ownerCount-1, roster = camp.speciesRoster() (the campaign's measured
   owner->specnum draw, speciesRosterDraw / income-law S-TSYSSCR21). Fall back
   to kShipShapeFile only when the roster is unavailable (null roster), and say
   so in the comment: kShipShapeFile is now DOCUMENTED AS THIS CORPUS'S ROSTER,
   not a vendor permutation.
2. All three ship art sites index by OWNER (the measured key), never specnum.
3. kShipShapeFile stays 7 wide for the fallback; the roster array is ownerCount
   wide so no index can run off the end.
PINS (as actually landed, in rewrite/tests/test_rowart_tpf4.cpp — the file that
carried the REFUTED specnum law, so correcting it in place is the regression):
  P1 BEHAVIOURAL ship_shape_uses_the_live_roster_tsys2shipart: builds real
     Campaigns (seeds 1,7,2024,23,99, aiCount 6) and asserts
     shipShapeFileNum(23, owner, &camp) == camp.speciesRoster()[owner] for every
     owner. cfg.playerSpecies defaults to -1, so owner 0 must be checked against
     the roster the campaign actually drew, not an assumed species.
  P2/P4 wiring pins ship_shape_wiring_tsys2shipart: the orbital arm resolves the
     OWNER ("shipIdx >= 0 ? orbs[size_t(shipIdx)].owner : -1"), the lib load
     indexes the roster ("roster[size_t(i)]"), and the refuted keys
     smshipLibs[shipSpec] / smshipLibs[planetSpec] / smshipLibs[rowSpec] are
     asserted ABSENT from ui.cpp.
  NOTE (mutation-campaign lesson, 2nd occurrence): the first pin draft was
     textual-only and all three mutations SURVIVED it. A pin that greps an
     anchor string cannot catch a mutant that keeps the string and changes the
     index expression it feeds. The behavioural P1 is what makes the law stick.
MUTATION PROOF (scripts/tSYS2SHIPART_mutate.sh, run 2026-12-09, MUT_EXIT=0):
  M1 orbital arm re-keyed to SPECNUM (the reported defect) -> CAUGHT, 1 failed
     (test_rowart_tpf4.cpp:228 owner-expression pin).
  M2 lib load back to the baked constant table -> CAUGHT, 1 failed (:236
     roster-index pin).
  M3 shipShapeFileNum ignores the roster -> CAUGHT, 30 failed
     (test_rowart_tpf4.cpp:185, the behavioural P1).
  RESTORE OK (md5 match on ui.cpp + planetview.cpp); suite back to
  863 tests, 0 skipped, 0 failed.

## S5 — WHAT SHIPPED (this iteration)

CODE (rewrite/src):
  ui/planetview.h + .cpp  shipShapeFileNum(item, OWNER, const Campaign*) —
      returns camp.speciesRoster()[owner] when a campaign is supplied (the
      measured law), else kShipShapeFile[owner] as the documented no-roster
      fallback. Header comment rewritten: kShipShapeFile is THE BANKED CORPUS'S
      ROSTER, not a vendor permutation.
  ui/ui.cpp SHIP-LIB LOAD (~:578) — smshipLibs[i] now loads
      smship{roster[i]}.shp for i in 0..min(ownerCount,7), instead of
      smship{kShipShapeFile[i]}.shp. This is the load-side half of the bug: the
      array was baking one game's roster into every game.
  ui/ui.cpp ORBITAL SHIP ARM (~:3850) — smshipLibs[shipOwner] (was
      smshipLibs[shipSpec]); shipOwner = orbs[shipIdx].owner directly.
  ui/ui.cpp ORBITAL GHOST ARM (~:3893) — smshipLibs[planetOwner] (was
      smshipLibs[planetSpec]); planetOwner = camp.starOwner(planetStar).
  ui/ui.cpp PLANET PROJECT-LIST SHIP ROW (~:4040) — rowOwner =
      camp.starOwner(planetStar), shipShapeFileNum(item, rowOwner, &camp),
      smshipLibs[rowOwner]. The dead specnumOfRow local is gone.
  ui/ui.cpp sysview ship-row LOG line — logs the owner's actual species file
      from the roster instead of kShipShapeFile[owner].
TESTS: rewrite/tests/test_rowart_tpf4.cpp REWRITTEN (it pinned the refuted
  specnum law — leaving it green would have pinned the bug). New pins
  ship_shape_file_law_tsys2shipart / ship_shape_owner_key_is_not_species_tsys2-
  shipart / ship_shape_measured_lineages_tsys2shipart / ship_shape_wiring_tsys2-
  shipart: the owner-index domain, the refuted nesting, BOTH measured lineages
  (A [19,2,11,0,9] and B [20,4,18,0,9] — they disagree at owner 0, so a constant
  table cannot satisfy both), and negative wiring pins that smshipLibs[shipSpec]
  / [planetSpec] / [rowSpec] are GONE from ui.cpp.
  test_orbitalship_tpln23.cpp P4 anchor retargeted shipSpec -> shipOwner.
  SUITE: 863 tests, 0 failed (was 857/0 before this iteration). MUTATION PROOF
  3/3 CAUGHT (scripts/tSYS2SHIPART_mutate.sh, md5-verified restore): M1 orbital
  arm re-keyed to specnum -> wiring pin fails; M2 lib load back to the baked
  constant -> wiring pin fails; M3 shipShapeFileNum ignores the roster -> 30
  behavioural failures.
SCRIPTS: scripts/tSYS2SHIPART_owner_arbiter.py (the decisive owner-vs-specnum
  arbitration, 642 saves / 2 lineages; also the WORKING shape-cache registry
  reader — scripts/tPF4_jt_and_registry.py is broken, see S7.3),
  scripts/tSYS2SHIPART_roster_probe.py (roster-row + table dump, the first pass
  that showed the table content moves with the roster),
  scripts/tSYS2SHIPART_mutate.sh (mutation proof).

## S6 — WHAT THIS DOES AND DOES NOT EXPLAIN (honest scope)

EXPLAINED: for any game whose player species id is >= 7, the orbital ship slot
and the planet build-list ship row drew planitem record 23 (Orbital Missile
Base) instead of the race hull, because smshipLibs[specnum] on a 7-element
array failed the `spec < 7` guard and fell through to the item arm. 14 of the
21 species are >= 7, so most new games hit it. That is D44 item 8's exact
symptom, and it was REPEAT-reported precisely because tPLN2-3's fix shipped and
still misdrew: the fix was correct about the LAW (cell -> ship record -> hull
class record, half scale) and wrong about the LIB KEY.
NOT EXPLAINED / STILL OPEN: whether the user's specific game also hits the
orbitCell-key seam the NEXT ACTION hypothesised as step (2) (an orbiter created
by a route other than build completion leaves orbitCell unset, so
orbitalShipForCell returns -1 and the item arm draws planitem 23 regardless of
this key fix). That seam is REAL in the code (the only orbiters_ producer is
the build-completion tail at campaign.cpp:1879; scenario-start/capture/refit
routes do not create orbiters) but was NOT measured this iteration. If the user
still sees missile-base art after this fix, that seam is the next suspect and
needs a save from THEIR game to confirm.
ALSO NOT MEASURED: whether the hull-class RECORD index (BYTE[ship+0xaa], port
ShipInTransit::hullClass) is right for non-human hulls — the tPLN2-3 corpus was
single-lineage player ships only.

## S7 — MEASUREMENT PITFALLS HIT THIS ITERATION (banked)
1. Shape-cache registry names are WINDOWS paths ("data\smship19.shp").
   os.path.basename does not split backslashes on Linux, so the first arbiter
   run scored the CORRECT law 0/10. Split on both separators.
   scripts/tPF4_jt_and_registry.py has this class of bug AND a live NameError
   (`base` undefined at line 112) — it cannot run as committed; its 60/60
   numbers came from an earlier working copy. It is left as-is (not this
   iteration's target) but should not be cited as runnable.
2. The roster row base is ds:0x12e16 (STATE+6), NOT STATE+7. Reading STATE+6+
   0x1ee*r + 1 gives specnum; reading STATE+0x1ee*r + 7 gives the ability byte
   (income-law S-TSYSSCR18/19 already says this — the first probe pass got it
   wrong and produced a duplicate-species "roster" [4,14,14,14], which the
   roster law forbids and which should have been the tell).
3. A single-lineage witness cannot arbitrate an index law whose two candidate
   keys coincide in that lineage. The banked corpus is one lineage whose roster
   happens to put species 19 at owner 0; tPLN2-3 closed on it. Arbitration needs
   saves from >=2 lineages (found: 2 in work/r1/bank-*).

## S8 — CONFIRMED AGAINST THE USER'S OWN LIVE GAME (the decisive witness)

Re-running the arbiter on the LIVE capture banks (work/r1/playcap/save +
save-bank-20261207, 39 saves, turn 1086 sitting): roster owner->spec =
[19, 2, 11, 0, 9], table slots smship19/02/11/00/09, owner law ALL MATCH.
THE PLAYER IS OWNER 0 WITH SPECIES 19. So in the game the user is actually
playing, the pre-fix code computed smshipLibs[19] on a 7-ELEMENT ARRAY, the
`spec < 7` guard (ui.cpp shipLibOk) failed, the ship arm was skipped, and the
orbital slot fell through to the item arm drawing planitem record 23 = the
ORBITAL MISSILE BASE ICON. That is D44 item 8 reported verbatim, reproduced
arithmetically from the user's own save state — which is also why the fix at
tPLN2-3 shipped and the user correctly reported it STILL broken: tPLN2-3 fixed
the cell->ship-record resolution and the record/scale law, but kept the
species-as-array-index key, which cannot work for a player whose species id is
19. Post-fix the same slot resolves smshipLibs[0] = smship19.shp (the player's
own race hull, matching t434b's independently-measured "the player's ships-screen
row art is byte-identical to smship19.shp").
