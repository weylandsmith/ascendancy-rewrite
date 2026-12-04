# tSYSSCR-20 — OWNER->SPECNUM ROSTER-SHUFFLE LAW (spawned by tSYSSCR-19)

Assignment: pin the shuffle law + its seed source offline, then port.
Candidate laws to falsify: L1 Fisher-Yates; L2 pick-with-replacement; L3
shuffle-all-21-take-first-N.

## F1 — THE WRITER IS FOUND (disasm, no Ghidra spin): L2 PICK-WITH-REPLACEMENT.
The roster loop lives in fn 0x22ce4 (the same fn that draws home stars at
0x22eba), TAIL BLOCK 0x22f6c..0x22ff6 (body banked below):

  22f6c  bx = WORD [STATE+0xd88]          ; race/row COUNT
  22f73  ecx = 0                          ; row index r
  22f7e  eax = STATE+6                    ; row base for stride writes
  22f86  (r loop) if r == 0:              ; 22f89 test eax,eax / jne 0x22fba
  22f8d     bl = BYTE [esp+0x10]          ; = PLAYER SPECIES (arg, see F2)
  22fba  (r>=1) draw: call 0x7824f (rng); idiv 21 -> bl = REMAINDER (0..20)
  22fcf  collision scan: for i in 0..r-1: if bl == BYTE[STATE+0x1ee*i+7]
             -> edi=-1 -> 22ff4 jne 0x22fba RE-DRAW (same iteration, r++ not
             yet executed)
  22ff2  edi==0 (no collision) -> 0x3e6bc(eax=&STATE[6+0x1ee*r], bl)
  22fa6    callee 0x3e6bc: [ecx]=bl (STATE row+6 = owner index... NO: writes
             bl at STATE+6+0x1ee*r = row+0) ; if [ecx+1] != bl: [ecx+1]=bl +
             call 0x44290(eax=row+1)
  22fa5  ecx++ ; loop while cx < count

  LAW (exact): owner 0 gets the PLAYER species directly (NO draw consumed);
  owners r = 1..N-1 each draw rng()%21 INDEPENDENTLY until the value differs
  from ALL previously assigned rows (pick-with-replacement, retries consume
  draws). NOT Fisher-Yates (L1 refuted by construction — no swap array, no
  shrinking modulus); not shuffle-all-21 (L3 refuted — one draw per accepted
  row plus retries).
  MEASURABLE SIGNATURE: the accepted sequence is a sequence of independent
  U{0..20} draws filtered for distinctness. Probability checks vs the 28
  measured maps are possible; the STRONGER test is the rng-stream replay (F3).

  THE WRITER CHAIN (new-game path): 0x52a44 -> 0x52cb6 call 0x226e4(eax=
  0x12e10, edx = WORD[ebp+0xb3]>>16 = player species) -> 0x226e4: 0x22878
  (rng-seeded? name-pool init), 0x22728 (star-name grid), 0x234a4, 0x22ce4
  (0x22ce4: star-owner clear loops, home-star draw loop 0x22eba rng%T, then
  THE ROSTER LOOP 0x22f6c). After 0x226e4 returns: 0x52cc6 ds:0x7458e = 0 and
  0x52ccc mov BYTE ds:0x12e17, dl (dl=0) — the NEW-GAME path FORCES row0
  spec = 0 (Minions) AFTER the roster loop; explains corpus owner0==0 28/28
  while 0x3e6bc would have written pspec there. THE CALLER AT 0x52cb6 passes
  edx = WORD[ebp+0xb3]>>16 (player species from the setup dialog).
  NOTE 0x44290 is called on CHANGE of row+1 (spec byte) — species-side init
  (NOT yet read; check whether it copies the raceNN.dip parameter set).

  RNG LAW (0x7824f, verbatim): state = [ds:0x9730] (static u32);
  state = state*0x41c64e6d + 0x3039; return (state >> 16) & 0x7fff.
  Getter 0x78249 returns &0x9730 (the ONLY ref of 0x9730 in the code seg —
  seeders go through setter 0x78273: callers 0x213fc, 0x21490, 0x35800,
  0x54f0d, 0x59aa9).

## F1b — ORDERING NOTE (why 5 same-roster runs can have different grids):
the new-game path 0x52a44.. calls 0x238e8 (star/map GENESIS, consumes rng) at
0x52a67 BEFORE 0x226e4 (roster) at 0x52cb6 — IF both consume one rng stream
from one seed, roster and grid are fully coupled: identical roster => identical
grid. The tSYSSCR-19 measurement (5 runs same roster [0,2,4,3,12,13,19],
DIFFERENT star-name grids) REFUTES single-seed coupling -> either the seed is
re-set between mapgen and roster (0x226e4's first call 0x22878 draws rng for
the name pool: 100-draw loop 0x228e9..0x2292c — check if 0x22878 SEEDS), or
mapgen uses a separate seed source. RESOLVE via the seed sites.

## F2 — LAW FULLY PINNED (disasm, cited below) + SEED SOURCE FOUND.
F2a THE ROSTER LOOP (fn 0x22ce4 tail, entered 0x22e11 when the home-star loop
exhausts) — VERBATIM READ, THIS IS THE LAW:
  0x22f6c bx = WORD[STATE+0xd88] (race count N); ecx = r = 0; [esp] = STATE+6
  0x22f86 r == 0 -> bl = BYTE[esp+0x10] = THE PLAYER SPECIES (call arg), NO DRAW
  0x22fba r >= 1 -> call rng 0x7824f; idiv 21 -> bl = rng()%21  (domain 21,
          NOT 20 — the player's own spec is in the domain and is excluded by
          the collision scan, not by a shrunk modulus)
  0x22fd8..0x22feb scan i = 0..r-1: if bl == BYTE[STATE+0x1ee*i+7] -> edi=-1
  0x22ff4 collision -> jmp 0x22fba REDRAW (r++ has NOT happened: retries
          consume draws and re-test the same owner)
  0x22ff6 accept -> 0x3e6bc(eax = STATE+6+0x1ee*r): [row+0] = dl = r (OWNER
          INDEX — explains the tSYSSCR-19 62/62 row+0==r measurement) and,
          iff [row+1] != bl, [row+1] = bl (SPECNUM) + call 0x44290(row+1)
          (specnum-arg 0x21f0-format init = the raceNN parameter load hook).
  LAW = L2 PICK-WITH-REPLACEMENT. L1 Fisher-Yates REFUTED BY CONSTRUCTION
  (no swap array, modulus stays 21 for every owner); L3 shuffle-all-21 REFUTED
  (one draw per accepted row + retries, no separate shuffle pass).
  HONEST CAVEAT: L1 and L2 are DISTRIBUTIONALLY IDENTICAL (rejection-sampling a
  uniform draw over the complement = uniform over the complement), so NO corpus
  statistic can separate them — the disasm is the SOLE evidence for L2; what the
  corpus decides is that the roster is a RANDOM PERMUTATION at all (tSYSSCR-19:
  23 distinct maps / 28 runs, ascending order 0/28).
F2b RNG LAW (0x7824f verbatim): state @ds:0x9730 (0x78249 getter, sole ref of
  0x9730); state = state*0x41c64e6d + 0x3039; OUTPUT = (state>>16) & 0x7fff.
  Setter 0x78273 (edx=value). Seeders: 0x213fc (NEW GAME: preceded by
  0x7821c -> 0x7b5c0 DOS int 21h AH=2A date + AH=2C time + tick nudge
  (+1 when ticks>=500, 0x7b683 day-number+seconds combine) = CLOCK-SEEDED,
  ~1-second granularity — the tSYSSCR-19 "coarse seed space" IS THE CLOCK);
  0x21490 (SCENARIO path: ebx = value read from the scenario dialog 0x77ece
  record -> SAVED SEED, reproducible); 0x35800/0x54f0d seed 0 (0x35800:
  xor eax,eax then 0x78273 with edx=0? — NOTE 0x78273 takes edx, eax=0 is the
  getter arg; both sites pass edx from context: 0x35800 edx UNSET by the
  shown prologue (xor eax,eax only) — VERIFY before citing as seed-0);
  0x59aa9 = 0x7821c clock seed again (save/load path).
F2c THE tSYSSCR-19 "SEED CONTRADICTION" IS DISSOLVED (inference corrected,
  no new measurement needed): 0x226e4 runs the name-pool shuffle 0x22878
  (100 pool picks) and the grid prep 0x22728 BEFORE the roster loop, and the
  MAPGEN 0x238e8 runs AFTER 0x226e4 (call order 0x2142e->0x21438,
  0x214b0->0x214ba, and 0x52a67(mapgen)->...->0x52cb6(roster) in the new-game
  UI path). The roster is therefore EARLIER in the single stream than the
  star-map draws: same seed => same roster, while the grid additionally
  depends on the size/density params consumed downstream — SAME ROSTER WITH
  DIFFERENT GRIDS IS EXPECTED UNDER ONE CLOCK-SEEDED STREAM, it never
  implied a separate stream. (The converse, same-grid => same-roster, is the
  testable prediction: F3 measurement.)
F2d THE SEED-INVARIANT TEST (decides the seed-source question from SAVED
STATE ALONE — no replay needed, no replay-then-port shortcut):
  LCG: state' = A*state + C (A=0x41c64e6d ODD, C=0x3039); out=(state>>16)&0x7fff.
  For two runs with states s,t: out(s)=out(t) for K CONSECUTIVE draws iff
  (s-t)*A^k = 0 mod 2^16 for k=0..K-1; A odd => holds iff (s-t) = 0 mod 2^16.
  THE ROSTER IS A FUNCTION OF THE OUTPUT STREAM ONLY =>
  PREDICTION P1: two runs share a roster (K~81 accepted+rejected draws, all
  five same-roster runs) IFF their rng STATE WORDS at any comparable point are
  CONGRUENT MOD 2^16 (low 16 bits equal), whatever the number of draws
  consumed in between (the invariant is draw-count-independent because A is
  odd). P1 CONFIRMED => the seed is a clock seed whose LOW 16 BITS REPEAT
  EVERY ~1 SECOND (0x7821c = DOS date+time+hundredths combined, 0x7b683:
  seed = f(day, hh, mm, ss, 1/100s)) — five runs started within the same
  second-of-day-modulo window share the roster while the HIGH bits (date/
  second-count) differ, and the mapgen grid (which consumes the stream AFTER
  the roster AND depends on the size/density PARAMS) still differs. That is
  the tSYSSCR-19 "separate seed source" observation DISSOLVED: ONE stream,
  clock-seeded, low-16-bit aliasing.
  P1 REFUTED (same rosters, low-16 differing) => the state is RE-SEEDED
  between the roster draws and the save-capture point by a run-varying value
  (the 0x7821c call sites 0x59aa9/0x213fc reseed from the clock at game
  entry) and the roster-vs-grid coupling question needs the draw-order walk.
  RNG STATE ADDRESS: pointer fn 0x78249 returns 0x9730 = DATA-SEGMENT offset
  (same space as 0x7458e/0x88f90); guest linear = B + 0x82bb0 + 0x9730
  (pointer law), save member offset = linear - 0x88? NO — per tSYSSCR-19 the
  read path is mem[B + 0x82bb0 + ds_off] (r1_slot anchors); verify the state
  word EVOLVES across consecutive saves of one lineage (proves identity).
## F3 — MEASUREMENT RESULT: THE CORPUS REPLAY TEST IS STRUCTURALLY IMPOSSIBLE
## (honest negative), AND THE LAW STANDS ON THE DISASM ALONE.
(1) rng state word located: the DWORD AT ds:0x9730 (getter 0x78249 returns the
ADDRESS; sole ref of 0x9730 in the code segment; setter 0x78273 writes through
it — single global state). IDENTITY PROVEN (scripts/tSYSSCR20b_rngtraj.py):
24/28 lineages' save-to-save state progression = exact LCG advance s'=
A*s+C (A=0x41c64e6d C=0x3039) within <=40 draws; the 9 I1-violating lineages
in the first pass (pointer-slot misread) + 4 advance-inconsistent lineages
ALL coincide with sessions that LOADED a save mid-capture — see (3).
(2) BACKWARD SIGNATURE SCAN (scripts/tSYSSCR20d_deepscan.py, depth 20000):
for each lineage, walk the LCG BACKWARD from the earliest-save state and run
the roster acceptance automaton in reverse (accept R[N-1]..R[1], rejections
must lie in the already-assigned prefix set). MATCHES 4/28 at depths
{15932, 558+559, 14886, 2314+14904} — FALSE-POSITIVE FLOOR at N=5 rosters is
21*20*19*18*17^-1 per start-depth = 8.6e-6 x 20000 depths x 28 runs = 4.8
EXPECTED BY CHANCE. OBSERVED 4 AT SCATTERED DEPTHS == PURE NOISE. THE FIVE
7-OWNER RUNS (FP floor 2.3e-9 x 20000 = 4.6e-5) DID NOT MATCH AT ALL.
(3) WHY THE CORPUS CANNOT WITNESS THE ROSTER DRAWS (the decisive structural
finding, disasm-cited): THE RNG IS RE-SEEDED FROM THE CLOCK ON GAME LOAD —
0x59aa2..0x59aa9: `xor eax,eax; call 0x7821c; call 0x78273` (0x7821c = DOS
int 21h AH=2A date + AH=2C time -> 0x7b683 day/second combine; 0x78273 =
state setter) on the load path (guarded by [ecx+0x48aa] load-flag; 0x35800 =
the OTHER setter site, edx=0 seed-zero on a dialog path). Every banked r1ad/
r1deep lineage was captured by LOADING a save-state session, so the state at
ds:0x9730 in save 41.sav is a CLOCK-AT-LOAD seed advanced by post-load play,
NOT the setup stream — the roster draws (which happened in the pre-load new-
game setup at 0x22f6c) are UNREACHABLE by backward walk from any saved state.
This ALSO explains the 4 advance-inconsistent lineages (load-reseed inside
the capture window) and the tSYSSCR-19 "coarse seed space": five runs started
in the same clock second share the setup seed => same roster; the measured
low-16 values (33f5/daeb/d4c9/c571) are POST-LOAD seeds and correctly share
nothing with each other. THE tSYSSCR-19 "separate seed source" observation is
DISSOLVED: ONE stream, clock-seeded at new game (0x213fc <- 0x7821c), clock-
RESEEDED at every load (0x59aa9), dialog-seed path 0x21490 (scenario loads
carry their own seed value ebx from the scenario record).
(4) THE LAW therefore rests on the DISASM ALONE (F2a — cited instruction for
every step; the corpus can neither confirm nor refute a single-run stream
fact once the load-reseed is known). Distributional note: L2 pick-with-
replacement over 21 with rejection == uniform over the complement, so L1
(Fisher-Yates) is DISTRIBUTIONALLY IDENTICAL — no corpus statistic separates
them, ever; the disasm is the sole discriminator and it says L2 (modulus
stays 21 at every owner, no swap array, retry loop at 0x22fba).
(5) CONSEQUENCE FOR FIDELITY: vendor same-seed parity is UNREACHABLE for the
port BY CONSTRUCTION (seed = wall-clock second at new-game, reseeded at every
load — not reproducible from any saved state). The portable part is the LAW:
roster = owner0=player (no draw), owners 1..N-1 = rng()%21 rejection-sampled
against assigned rows — a RANDOM DISTINCT SUBSET+ORDER of the 21 specs, not
the port's ascending first-N-1. Porting the law on the port's own seeded
stream = the t295/tSYSSCR-16 precedent (draw law ports, stream position +
seed source named non-port).

## F4 — DEEP SCAN 400k (work/tSYSSCR20d_deep400k.out): NOISE FLOOR CONFIRMED,
## THE 7-OWNER RUNS ARE THE DECISIVE NEGATIVE.
Depth 400000: 21/28 lineages "match" — but the N=5 false-positive floor is
1/(17*18*19*20) = 8.6e-6 per start-depth x 400k = 3.4 EXPECTED HITS PER RUN,
so 21/23 five-owner matches are exactly chance. THE FIVE 7-OWNER RUNS (roster
[0,2,4,3,12,13,19]; FP floor 1/(15*16*17*18*19*20) = 4.3e-8 x 400k = 0.017 per
run, 0.085 over the group) MATCH ZERO — a real negative: the saved rng states
do NOT carry the setup stream. EXPLANATION (disasm-cited, F3(3)): the game's
load path RE-SEEDS the rng FROM THE CLOCK (0x59aa2..0x59aa9 `xor eax,eax;
call 0x7821c; call 0x78273`, load-flag-gated at [ecx+0x48aa]) — every banked
lineage's save-41 state is a load-instant clock seed advanced by post-load
play; the setup-draw stream was destroyed at load. THE 4 advance-inconsistent
lineages in tSYSSCR20b T1 = sessions whose load happened INSIDE the capture
window — the same mechanism, witnessed from the other side.
NEW-GAME SEED PATH (both entries, disasm): 0x213fc (fn [0x14bb0..0x2a424],
game-start entry): 0x7821c CLOCK seed -> 0x78273 SET, then NO scenario ->
0x2142e 0x226e4 (name pool + ROSTER) -> 0x21438 0x238e8 (mapgen); scenario
path 0x21442 reads the scenario record (dialog 0x998), seeds ebx FROM THE
SCENARIO FILE (0x2148e/0x21490), then the same roster+mapgen chain. The
0x52a44 new-game-UI path runs mapgen 0x238e8 THEN roster 0x226e4 with NO seed
call in [0x52900..0x52d40] (inherits the stream from the entry that seeded).
=> same-second new games share the roster (the five same-roster runs); the
grid still differs when the size/density params differ. The tSYSSCR-19
"separate seed source" reading is SUPERSEDED by F3(3)/F4.
WITNESS STATUS: the roster draw stream is UNWITNESSABLE from banked saves
(load-reseed). A LIVE witness (fresh DOSBox new-game capture, read ds:0x9730
at save-41, back-scan depth ~1k-3k) is queued — rig-gated (D41). The LAW
stands on the disasm: loop 0x22f6c is unambiguous instruction-by-instruction
(F2a), owner0==player spec measured 28/28 (tSYSSCR-19), row+0==owner-index
writer 0x3e6bc explains the measured 62/62, random-permutation-per-run
measured 28/28. PORT DECISION: port the LAW (draw law = portable; seed source
= wall clock = named non-port; same-seed vendor parity impossible for ANY
port), blast radius = per-owner identity (home T1/T2, ability_, aiDip_) —
queued tSYSSCR-21 with the pin inventory below.
## F5 — ROW-0 / ARGUMENT SUBTLETY (honest open detail, arbitrated by corpus).
Argument walk of the setup chain (0x52a44 UI path): 0x52cb6 calls 0x226e4
(eax=STATE, ebx=WORD[ebp+0xb7]>>16, edx=WORD[ebp+0xb5]>>16); inside 0x226e4
the ebx arg is saved to edi (0x226e8) but ebx is CLOBBERED at 0x22711 by the
0x22728 loop-count return (cx=9, the star-name-grid loop bound) before the
0x22ce4 roster call — so the bx stored at 0x22ced into [esp+0x10] (the row-0
value fed by 0x22f8d) is statically ambiguous (9 vs caller-ebx). THE CORPUS
ARBITRATES (28/28 runs, tSYSSCR19_rowbase.out): AI rows NEVER hold spec 0
(~140 draws, P ~ 8e-4 if 0 were eligible) and AI rows DO hold spec 9 in 5/28
runs ([0,6,14,9,7], [0,18,9,7,20], [0,19,9,13,2], [0,4,10,13,9],
[0,3,14,9,2]) — so DURING the collision
scan row 0 held the PLAYER SPECIES (0 in all corpus runs), not 9; and the
caller overwrite 0x52ccc (mov BYTE ds:0x12e17,dl — dl = player species per
0x52cc6 ds:0x7458e=dl) forces row 0 to the player AFTER the loop, consistent
either way. Also consistent: 0x22d05 stores dx into WORD[STATE+0xd88] = the
race-COUNT word (t441-measured 5..7) => edx arg = count on the path that ran.
OPEN (queued, does NOT affect the port): the exact mechanism by which the
player species is in row 0 DURING the loop (register-reachability of the
0x22728 cx return / 0x234a4 ecx preservation). PORT LAW (empirically
arbitrated, disasm-cited loop): owner 0 = player species, excluded from the
AI draw pool; owners 1..N-1 = rng()%21 rejection-sampled against ALL
previously assigned rows.
## F6 — SEED-SOURCE LAW (cited): NEW GAME seeds the rng FROM THE CLOCK
(0x213fc <- 0x7821c: DOS int 21h AH=2A date + AH=2C time -> 0x7b683 combine);
LOAD RE-SEEDS FROM THE CLOCK (0x59aa4/0x59aa9, load-flag gated [ecx+0x48aa]);
scenario path carries its own seed value (0x2148e/0x21490, ebx from the
scenario record). Consequence: vendor same-seed roster parity is IMPOSSIBLE
for any port (wall-clock seed, destroyed at every load); the portable object
is the LAW + DISTRIBUTION (uniform ordered distinct subset of the 20
non-player specs). The port's ascending first-N-1 roster is distributionally
WRONG (always the same subset); the law port draws a random subset per game
on the port's own seeded stream (t295/tSYSSCR-16 precedent: law ports, seed
source named non-port).
## F7 — PORT BLAST RADIUS (for tSYSSCR-21, enumerated this iteration):
rewrite/src/game/campaign.cpp:216-221 specOf build (ascending) -> rejection
draw on an ISOLATED stream (rosterLcg_, t295 precedent; worldLcg_ untouched
keeps gate 3l byte-identity); rewrite/src/ui/speciesmenu.cpp
speciesSpecnumOfOwner (UI mirror of the same map — MUST agree with the
campaign's roster or species flags/names desync) + its roster source in
main.cpp buildCampaign; tests asserting ascending order:
test_homeplanets_tpld1.cpp (P-block "owner i+1 = specnum i"),
test_speciesportrait_t441.cpp, test_speciesmenu_t409.cpp, test_newgame_t393/
t401, test_species.cpp — audit each; gate 3l campaign trajectories (isolated
stream keeps them, but per-owner IDENTITY changes -> any trajectory golden
with species names changes). Pin set for the law: owner0==player always;
AI specs distinct + != player; distribution over seeds covers all 20 specs
(chi-square or coverage bound); determinism per seed.

## BANKED DISASM (verbatim, work/r331_disasm.txt)
0x22f6c..0x22ff6 roster loop; 0x3e6bc writer; 0x7824f/0x78249/0x78273 rng;
0x52a44..0x52ccc new-game caller. See F1/F1b for the reading.
