# _wip_tSYSSCR13 — OQ-016 tail: (A) per-cell terrain/nuke WIRING SIZE-UP, (B) home-placement verification vs banked saves

Status: IN PROGRESS (session tSYSSCR-13). No playcap change since last
iteration (10,512,108,087 B / 2026-11-26 00:30:25 byte-exact) — assignment
stands, no steering.

## Inputs read so far
- STATE NEXT ACTION (tSYSSCR-13 block).
- income-law.md T39 a-e (build-completion branches + nuke BLOCKED),
  T271 scoping decision (2026-11-02) — the prior size-up of this same seam.
- BLOCKED.md nuke entry: CITED-DEAD (tADJ-BRANCH header fix); do NOT re-walk.
- REFUTED-ROUTES: R11 terrain row (retracted t35 — the row IS the generation
  row), R-tPF1c (home placement refutation context only).
- rewrite: pendingCell (campaign.h:98-102, :394-395, :421-426;
  campaign.cpp:1243-1353 completion tail, :1699-1706 order-time store),
  cellActiveNeighbour (campaign.cpp:760, :826).

## Findings

### A0 — INPUTS ESTABLISHED (item A)
- Vendor per-cell completion law = income-law.md T39b (FUN_00038f68 branch
  chain, decompile-cited): non-rock -> word2|=1; item 36 Terraforming ->
  word2:=0, byte1:=0xFF, byte0:=1 (cell BECOMES CLASS 1, slot freed, nothing
  built); item 35 Automation -> word2|=2; item 37 LGB -> capBase+=10 once;
  generic flag&8 -> byte3:=0, word2 |= (id==0x1b?0x23:0xf)<<8 (per-slot
  shield byte, NO mapped consumer — T271 S4 decision: not wired, dead state).
- T39a rock-consume branch (pending lands on a cell that TURNED rocky ->
  AND 0xF7 + byte1:=0xFF, builds nothing): T271 S6 proved mid-game rock has
  NO writer other than item-36 completion itself (which SETS class 1, never
  rock) — structurally unreachable even with 36 wired.
- NUKE (Phase Bomb gizmo 70): CITED-DEAD (BLOCKED.md header fix tADJ-BRANCH;
  REFUTED static sweep T39e; zero device events corpus-wide). Size-up
  verdict: NO portable slice, default stays NOT modelled. Out of scope.
- REFUTED-ROUTES t271 reopen condition (a): "a human build-order UI ships in
  the rewrite (then wire the T39b branch table verbatim)". PORT NOW HAS ONE:
  ui.cpp:1378/:1463/:1487 orderProject(planetStar, item[, cell-hit]) — the
  t406 PROJECT SET + tPLACE-1 cell-click path. (a) IS SATISFIED -> the
  item-36 mutation branch is RE-OPENED and is the cited slice to size.
- Port completion tail (campaign.cpp:1243-1353): dig-38 rock-consume WIRED,
  LGB WIRED, normal activation WIRED; item 36 currently falls through to
  NORMAL ACTIVATION (builds as a plain item) — DIVERGENCE from vendor law.
  item 35: port models Automation UPOP via governor==35 (campaign.h:483,
  OQ-024 governor law); the slot-flag word2|=2 consumer is the FUN_0x394d8
  0x39545 x3 days leg — statuslist.cpp:74 named seam "needs the +0x52
  slot-word equality state" — port NOW HAS pendingCell (+0x52 analog,
  tPLACE-1), so that seam is newly portable too.
- UI veto for 36 already cited in port: planetview.cpp:317 (0x38554:
  requires byte0==0 barren AND non-rock) — order-side law present; the
  COMPLETION-side mutation is the missing half.

### B0 — HOME-PLACEMENT VERIFICATION (item B) MEASURED
- VENDOR RE-CENSUS (scripts/r295_home_draw.py re-run, work/r1/tSYSSCR13_
  home_draw.out): 46 lineage row-sets, P1 distinct 46/46, P2 exact-equal
  own-byte turn<=2 30/30, P3 index hist n=67 over 50 slots chi2=36.5
  (df 49, crit@.01 74.92) — NOT rejected. The t295 uniform-rejection
  home-STAR law holds on the corpus again (no drift).
- NEW MEASUREMENT (scripts/tSYSSCR13_homeorbit.py, work/r1/tSYSSCR13_
  homeorbit.out): HOME-PLANET ORBIT at turn<=2 (pre-colonisation; mine[0]
  IS the home planet — race owns exactly 1 planet at home star in 29/30
  rows, 1 violation r1deep-20261005-233706 race1 nmine=2 listed not hidden):
  observed orbit hist {1:12, 2:6, 3:6, 4:4, 5:1} vs expected under
  k = rng % nplanets (0x239af static law, t295 docstring) {1:14.28, 2:6.28,
  3:4.78, 4:2.45, 5:1.2}; chi2=1.7 df=4 crit@.01=13.28 -> UNIFORM-OVER-
  NPLANETS NOT REJECTED (n=29). The all-turns P4 skew ({1:93,...}) is
  colonisation confound (mine[0] = lowest owned orbit) — the early-only
  cut removes it; that is why this census existed.
- PORT DELTA NAMED (not fixed this iteration): the port's home planet is
  ALWAYS orbit I (galaxy_.stars[s].planets[0] — campaign.cpp:1219/:1319,
  ui.cpp:879), while the vendor draws the home orbit uniform over
  1..nplanets (measured above). Port delta = cosmetic NAME of the home
  planet ("X I" vs "X k"); the port's PlanetState is per-STAR (planets_
  indexed by star), so no sim channel reads the orbit index. NAMED DELTA:
  "home orbit index uniform 1..nplanets at setup (0x239af); port uses
  orbit I" — size: one homeNext()%n draw + planets_ naming; no gameplay
  effect until a per-planet model exists. Home STAR placement itself: port
  law = t295 uniform rejection (campaign.cpp pickHomeStars, isolated
  homeLcg_) — matches the vendor DISTRIBUTION measured above; exact ks
  equality per seed is NOT expected (stream interleave UNMEASURED, t295
  documented) so the verification axis is distributional: distinct-by-
  construction (port: taken[] rejection, same law), and the vendor
  uniformity is not rejected. NO port-side delta on the star axis.

### A2 — VERDICT + WIRED SLICE (item A outcome)
- SIZE-UP VERDICT: the terrain/nuke seam decomposes as: (i) item-36
  Terraforming completion mutation — TRIVIAL PORTABLE CITED SLICE, WIRED
  THIS ITERATION (see A3); (ii) item-35 Automation slot-flag word2|=2 +
  FUN_0x394d8 0x39545 x3-days consumer — needs per-SLOT word state the port
  does not model (items are a vector, not a slot array; the x3 leg keys on
  slot-word == +0x52, i.e. "the pending item's own slot"); SIZE: a slot-word
  model (parallel vector<int> slotFlags_) + statuslist days leg; NOT wired
  (deferred, named); (iii) generic flag&8 per-slot shield byte — T271 S4
  decision STANDS (no mapped consumer: bombard is fire-and-forget t207,
  emergency chain reads +0x59 count); (iv) T39a mid-game rock-consume —
  NOT portable (T271 S6: no mid-game rock writer once 36 mutates to class 1,
  never rock); (v) NUKE gizmo 70 — CITED-DEAD, no route (BLOCKED.md).
- A3 WIRED (t271 reopen condition (a) satisfied — human build-order UI
  shipped t406/tPLACE-1): T39b item-36 branch in buildPhase completion tail
  (campaign.cpp, after the dig-38 arm): cell = ordered +0x52 else picker;
  items.pop_back() (byte1:=0xFF slot freed — nothing built, item consumes
  itself); cellClasses[cell] = 1 iff cell was barren (byte0:=1). Picker leg:
  drawItemCell tfDraw — item 36 legal set = EMPTY BARREN SURFACE cells
  (class 0, checker 0x38554 cited in planetview.cpp) + rule-G adjacency
  (0x385f6/0x385ff exemptions are items 5/35 only, NOT 36). Degenerate
  no-legal-cell: build consumed, nothing mutated (slot 0xffff no-op, t42
  FUN_00038718 precedent) — documented default.
- PINS test_terraform_tsysscr13.cpp x3 (suite 741->744/0): P1 ordered-cell
  completion mutates the barren cell to class 1 + item consumed + itemCells
  stays 1:1; P2 cell-less order -> picker lands on a BARREN cell (exactly
  one barren->1 transition, no collateral) — catches the picker-leg mutant;
  P3 wiring text-pin (branch condition + pop_back-before-class-write order +
  tfDraw leg). MUTATION scripts/tSYSSCR13_mutate.py: 5/5 CAUGHT, AFTER-
  RESTORE suite GREEN (M1 branch dropped 3 FAILs; M2 consume dropped 3; M3
  wrong-class 2; M4 picker-leg dropped 2; M5 ordered-leg dropped 1;
  work/r1/tSYSSCR13_mutate.out, restore md5-verified 6af052b1).
  Campaign-hygiene note (skill rules 8/9 honoured): the first foreground
  launch hit the tool timeout mid-run; pgrep proved it alive, waited it out,
  file never touched mid-run; re-run backgrounded with notify.

### B1 — ITEM (B) VERDICT
Home-STAR placement: port law == vendor law (t295 uniform rejection,
distinct-by-construction; vendor census re-run chi2 36.5 < 74.92 NOT
rejected, distinct 46/46, own-byte 30/30). Home-ORBIT: MEASURED uniform
over 1..nplanets at turn<=2 (chi2 1.7, df 4, crit 13.28, n=29) — port delta
NAMED (port home = orbit I always; cosmetic naming only under the per-star
PlanetState model; no sim channel reads orbit). NO code change this
iteration: the orbit delta has zero gameplay surface; wiring it means
naming the home planet "X <roman(k>)" where k = homeNext()%nplanets —
queued as a candidate next action alongside item-35 slot-words.

### A1 — DELTA TABLE (vendor law -> port state -> delta)
(T39b branch table, FUN_0x38f68 completion chain, cited income-law T39b)
| vendor branch | port state | delta |
| non-rock activate word2|=1 | wired (items.push_back + itemCells) | none |
| dig 38 rock-consume + free-tech | wired campaign.cpp:1256-1271 | none |
| 36 Terraforming cell->class1, slot freed | NOT wired (builds as item) | WIRE (trivially portable: 6-line branch + class write) |
| 35 Automation word2|=2 | governor==35 UPOP modeled; slot FLAG unmodeled; x3-days leg named seam | SIZE ONLY this iteration (needs slot-word state beyond pendingCell: word2|=2 persists on the SLOT, consumer 0x39545 compares slot word vs +0x52) |
| 37 LGB capBase+=10 once | wired campaign.cpp:1300 | none |
| generic flag&8 shield byte | NOT wired (T271 S4: no consumer, dead state) | keep NOT wired (decision stands) |
| T39a mid-game rock-consume | not wired | NOT portable (no mid-game rock writer exists — T271 S6) |
| Nuke gizmo 70 | not modelled | CITED-DEAD, no route |
