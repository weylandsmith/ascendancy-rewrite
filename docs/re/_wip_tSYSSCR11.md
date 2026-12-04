# tSYSSCR-11 WIP — OQ-016 residue (1): known-tech mask field census

Assignment: STATE.md NEXT ACTION tSYSSCR-11 item (1) — census the known-tech
mask field across the banked corpus and decide whether the port's known-tech
seeding needs the field.

## F0 — THE OFFSET DISCREPANCY FOUND BEFORE PROBING (docs conflict)
Three different offsets are banked for "the per-row per-race owned mask":
  A. income-law.md S-T326 / research.md 6c / tPF8: `ds:0x7478e + 0x4b*i`
  B. debugflags.md (cheat body 0x47828 verbatim): `byte[0x74743 + i*0x4b] |= 1<<player`
  C. record law (research.md S6 table): record base = address of the count u16
     = ds:0x74744, name at base+2 => row i = 0x74746 + 0x4b*i, and the legality
     predicate 0x46d3c reads `dword[rec+0x47]>>24` = rec+0x4b = **0x74791 + 0x4b*i**;
     the writer 0x46f55..0x46f64 sets BOTH +0x4a and +0x4b (0x74790/0x74791 + 0x4b*i).
A - B = 0x4b exactly (one stride apart). C is 3 bytes from A.
=> The census must PIN the offset by measurement, not pick one from the docs.
   t326's "mask semantics CORROBORATED-NOT-PROVEN (10 prereq-closure
   violations / 110 in-play edges)" is exactly the symptom an off-by-N offset
   would produce, so the 10 violations are a clue, not just noise.

## F1 — OFFSET DISCREPANCY RESOLVED BY DISASM (zero capture, work/t91_code_disasm.txt)
The three banked spellings are THE SAME BYTE. Arithmetic (verified):
  cheat body 0x47828 (debugflags.md verbatim): loop 0x47853..0x47870 reads
  `mov ch,BYTE[eax+0x7478e]` (eax=0x4b*i) then `add eax,0x4b` and writes
  `BYTE[eax+0x74743]` == 0x74743+0x4b*(i+1) == **0x7478e + 0x4b*i**. The two
  spellings differ by exactly one stride because the write is post-increment.
  Legality predicate 0x46d3c (0x46d73 `mov eax,DWORD[esi+0x4b*i+0x47];
  sar eax,0x18`) with esi=0x74744 reads byte 0x74744+0x47+3 = **0x7478e + 0x4b*i**.
  => A == B == C == rec+0x4a. t326's offset was RIGHT; the "three offsets"
  scare was a post-increment artefact. No census ambiguity.
SECOND MASK BYTE rec+0x4b (0x7478f + 0x4b*i): written ONLY together with
  rec+0x4a (0x46c4d+0x46c5d research completion; 0x46f55/0x46f5d+0x46f64
  free-tech grant; 0x4785f cheat). READERS: rec+0x4a is read by EVERY
  ownership consumer — 0x46d3c legality, 0x3f54b, 0x3fa99, 0x3fb9b, 0x40049
  (AI picker skip-owned), 0x481ba, 0x4841d, 0x4a4a9, 0x4dcff (all
  `mov r32,DWORD[eax+0x7478b]; sar 0x18` = byte 0x7478e). rec+0x4b has EXACTLY
  ONE reader in the whole image: 0x4843d `mov eax,DWORD[eax+0x7478c]; sar
  0x18; test (1<<race)` inside the research-window paint fn (sets esi=3 =
  the "completed" node art state at 0x48452; the sibling test at 0x4841d on
  rec+0x4a is the other node state). => rec+0x4b = "shown as completed in the
  tree" MIRROR, rec+0x4a = THE OWNED MASK. Census must confirm A==B2
  everywhere (they are only ever written as a pair) — if any save has
  B2 != A, the mirror diverges and that is a finding.

## F2 — THE TWO MASK BYTES ARE NOT A MIRROR: +0x4b IS "RESEARCHED", +0x4a IS "KNOWN"
Writer census over the whole image (work/t91_code_disasm.txt, every store to
the 0x7478e/0x7478f byte pair; grep `imul ..,0x4b` = 16 sites + `+0x4b]`/
`+0x4a]` operand grep):
  WRITERS OF BOTH (+0x4a AND +0x4b): 0x46c4d/0x46c5d (research COMPLETION in
    FUN_00046aec: `or BYTE[edi+0x4b*i+0x4a],dl` then `or ...+0x4b],dl`, dl =
    1<<race, target row = DAT_00076492[race], target word cleared to 0xffff at
    0x46c67) and 0x46f55/0x46f5d+0x46f64 (the FREE-TECH grant FUN_00046e84).
  WRITER OF +0x4a ONLY: 0x4785f cheat body (single byte store, post-increment —
    see F1) and **0x43f30/0x43f3c SPECIES-ABILITY STEAL-RESEARCH**
    (`mov bh,[edi+0x7478e]; or bh,al; mov [edi+0x7478e],bh` — gate 0x43f26
    `cmp edx,2 / jl` = the "known by at least TWO other races" rule, holder
    count loop 0x43eff..0x43f24 counts races whose +0x4a bit is set).
  READERS: +0x4a = every ownership consumer (legality 0x46d73, AI picker
    skip-owned 0x4004f, gift/gizmo gates 0x3f54b/0x3fa99/0x3fb9b/0x4a4a9/
    0x4dcff, tree paint 0x481ba + 0x4841d, steal-counter 0x43f12).
    +0x4b has EXACTLY ONE reader: 0x4843d inside the research-window node paint.
READER SEMANTICS (research-window node paint 0x481a1..0x484c9, row =
[esp+0x128], selected row word [win+0x9db]):
  slot [esp+0x120]: 0 default; **20** if +0x4a bit set (0x481ce); else for the
    STUDIED row (== [esp+0x134]) the progress frame
    clamp(acc[race]*18/cost + 2, -17, +17) (0x481f3..0x48240; acc =
    WORD[0x764a0+2*race], cost = rec+0x3e).
  glyph index esi: 1 default; 0 if studied-row && NOT owned (0x4842e);
    **3 if +0x4b bit set** (0x48452); 2 if row == selected [win+0x9db]
    (0x4846b, overrides 3). Drawn via 0x1fe20/0x1fc34 with shape id 0x250c.
=> LAW: rec+0x4a = KNOWN (any source: research completion, free grant, STEAL,
   cheat); rec+0x4b = RESEARCHED-BY-THIS-RACE (completion or grant only — the
   steal path and the cheat deliberately leave it CLEAR). The research window
   therefore draws a stolen tech with the glyph-1 (default/available-looking)
   art while every gameplay gate treats it as owned.
   FALSIFIABLE PREDICTION for the census: saves containing a stolen tech show
   +0x4a bit SET and +0x4b bit CLEAR for that (row, race). If Q2 shows zero
   mismatches corpus-wide, the steal path never fired in the corpus (AI ability
   never triggered) and the two bytes are empirically identical.

## F3 — CENSUS RESULTS (scripts/tSYSSCR11_maskcensus.py, 4478 saves decoded,
## 5 unreadable/23 no-anchor; + tSYSSCR11b/c/d/e/h on 255-317-save samples)
Q1 count word == 66 in 4478/4478; variant rows 66..99 mask bytes ZERO in
   4478/4478 (widens research.md 6c from 27x13 slots to the whole corpus).
Q3 MONOTONICITY: 0 bit re-clears across 317 multi-save runs (A never unset).
Q4 BOOT LAW: 872 saves at turn<=1 -> mask ALL ZERO for every race (widens
   tPF8's 72-save boot census to 872; the port's zero-seed is measured-correct).
   Q6 sanity: race bit usage r0..r4 nonzero across buckets (maxes r0=58
   r1=23 r2=24 r3=13 r4=11 in the t450-499/1000-1049 buckets), r5..r7 ZERO
   in every bucket of the 4478-save corpus — consistent with <=5-race games;
   the 8-race scan window costs nothing and cross-validates the 0x4b stride
   (r5..r7 bytes never light spuriously).
Q5 strict-AND prereq closure (CORRECT parse parts[3:]; my first pass used
   parts[2:] and counted the COST column as a prereq — fixed in 11d, the
   t326 "10 violations" number was on the t326 parse): FULL-CENSUS 31,130
   violations / 377,169 checks (8.25%), 15 distinct (row,pre,race) triples,
   rows [30,39,46,49,50,55,56,58,62,64], races 0 and 2 — the rows
   are exactly deep-tree rows reachable WITHOUT the missing prereq only via
   a NON-prereq-checked writer: the free-tech grant FUN_00046e84 (aicode.md
   t203 S1: "grants bypass the prereq chain") and StealResearch 0x43eec.
   The mask is therefore the LEGALITY INPUT (0x46d3c ANDs prereqs at commit)
   and violations are ACQUISITION-PATH ARTEFACTS, not mask misidentification.
   The port reproduces both writers prereq-free (campaign.cpp:2305 steal,
   :2404 grant) — no port change implied.

## F4 — THE SECOND MASK BYTE rec+0x4b IS A "NEW/UNSEEN" FLAG, NOT A MIRROR
MEASURED (tSYSSCR11b 54 saves / 11d 317 games / 11h 255 saves): B(rec+0x4b)
is a strict SUBSET of A(rec+0x4a) — B-only bits ZERO in every sample (11b:
both 2424 / only-A 2193 / only-B 0; 11h: only-B 0) — with the LOCAL race (ds:0x7458e==0 in 317/317
saves) A=11115 vs B=12, and AI races B==A EXACTLY (r2 4711/4711, r3
3142/3142, r1 4866/4886 — the 20 r1 exceptions are ALL inside the
StealResearch gate set holders>=2, tSYSSCR11h). 6/317 saves carry race-0
B=2 (bank-t261-* lines; 11f witnessed one of them at onset: t1136 row 58
'Snooping' A+B co-set with prev target==58 then target->0xffff — the
completion signature 0x46c4d/0x46c5d).
WRITER CENSUS (complete; whole-image grep of +0x4a/+0x4b/0x7478e/0x7478f/
0x74743/0x74744 forms): SET both = 0x46c4d/0x46c5d (research completion,
target word -> 0xffff 0x46c67) and 0x46f5f/0x46f64 (free-tech grant).
SET A ONLY = StealResearch 0x43f3c (gate 0x43f26 holders>=2) and the
debug-gated bodies 0x4785f/0x478f7 (gate `cmp DWORD ds:0x10ba0,0; je skip` —
flag MEASURED 0 in 266/277 ordinary saves + 6/7 playcap, 0xffffffff only in
the 33 bank-t261/dbg debug saves, data-segment law read; the H-map-law read
is garbage 0xcccccccc — banked pitfall).
CLEAR: A-clear 0x47964 (debug-gated, all rows, local race); **B-CLEAR
0x47749..0x47759 NOT GATED**: research-window proc (fn spans 0x41e34..0x47eb0
per tRS-B1) message arm `cmp dx,2 / jb 0x47e44 / jbe 0x47721` (dx in [2,8])
-> loop over count word ds:0x74744 clearing bit (1<<ds:0x7458e) of EVERY
row's B byte (read [eax+0x7478f], and ~(1<<race), write [eax+0x7478f] via
the post-increment 0x74744+0x4b*(i+1) identity). LOCAL RACE ONLY.
READER CENSUS: A = every gameplay gate (legality 0x46d3c 0x46d73; AI picker
0x4004f; gizmo/gift gates 0x3f54b/0x3fa99/0x3fb9b/0x4a4a9/0x4dcff; steal
counter 0x43f12; tree paint fill 0x481ba -> [esp+0x120]=20). B = EXACTLY ONE
reader: node paint 0x4843d `mov eax,[eax+0x7478c]; sar 0x18` -> frame index
esi=3 at 0x48452 (esi: 1 default, 0 studied-and-unowned 0x4842e, 3 if B bit,
2 selected override 0x4846b; shape id 0x250c).
=> LAW: A = KNOWN (research completion + free grant + steal + cheat);
   B = ACQUIRED-BUT-NOT-YET-SEEN: set at completion/grant, wiped for the
   LOCAL race whenever the research window proc handles msg 2 or 3 (arm
   0x47d7f -> clear-all-B loop 0x47749..0x4776a -> invalidate + RET) — the
   classic "NEW technology" badge; AI races never clear (window unopened).
   The population asymmetry (local B~0, AI B==A, exceptions exactly the
   steal set) is the measurement.
CORRECTION to research.md S13/tPF8 note ("owned rows get ring frame 3 ...
SAME owned-mask field ... at 0x4841d"): 0x4841d reads A and its effect is
esi=0 for the STUDIED-and-unowned row (fill 20 at 0x481ba is the owned
effect); the frame-3 write 0x48452 keys on B (dword 0x7478c top byte), a
DIFFERENT byte. Frame 3 = NEW, not owned.
PORT DELTA (named, NOT landed this iteration): the port's TechNodeState
{Owned,Study,Available,Blocked} (researchview.h:81) has no NEW state; the
vendor draws frame 3 for acquired-unseen rows and wipes the flag on research-
window msg [2,8]. Display-only (no gameplay gate reads B); needs a capture
witness of frame-3 pixels before the port changes (tPF8 witness method).
## F5 — ATTRIBUTION OF THE race-0 A-ONLY POPULATION = THE msg-2 B-CLEAR (MEASURED)
11h tested the GRANT-side hypothesis (A\B subset of the StealResearch gate
set holders>=2): AI side PASSES (r1's 20 A-only bits all inside the gate set;
r2/r3 zero A-only), race-0 FAILS (3853 A-only bits with holders<2, e.g.
dbg-t327v/47.sav t1086 race0 A=45 B=0 dbg-flag 0x0 — debug bodies inert).
=> race 0's A-only bits are NOT grant-side; they are the CLEAR side: the ONLY
B-clearing writer in the image is the research-window msg arm at
0x47d7f (`cmp dx,2; jb 0x47e44; jbe 0x47721` -> dx==2 OR dx==3 enters
0x47721), UNGATED by ds:0x10ba0,
local race (ds:0x7458e) only, ALL rows (loop bound count word ds:0x74744).
Corroboration: (i) AI races B==A EXACTLY (window never opens for them);
(ii) 11f onset witness bank-t261-final-1150 t1136 race0 row 58 'Snooping':
A AND B co-set at the acquisition save with target word ALREADY 0xffff and
progress 0->0 = the FREE-TECH GRANT signature (0x46f5f/0x46f64 writes both,
touches no target word) — so human acquisitions DO set B, and B=0 elsewhere
means a clear ran between acquisition and snapshot; (iii) 6/317 saves carry
race-0 B=2 (freshly acquired, window not since opened). The 11f event split
(360 A-only onsets vs 177 A+B onsets in per-turn banks) is exactly "acquired
then window-opened" vs "acquired since last window visit" inside one
inter-save interval.
NAMED SEAM (not needed for this row): WHICH framework message dx==2 is
(window open? activate? paint-pre?) — static says the arm clears; the
message identity is capture-class, and it only affects WHEN the NEW badge
disappears, not any gameplay state.

## PORT DECISION (the assigned question, final)
The port's known-tech SEEDING needs NOTHING from the field beyond what it
has: boot mask all-zero measured 872/872 turn<=1 saves (Q4, widens tPF8);
ownedTech[o][t] models byte A (the byte every gate reads); the prereq-free
grant + steal writers are already reproduced prereq-free (campaign.cpp:2305
steal holders>=2 gate == 0x43f26 `cmp edx,2/jl`; :2404 grant). NO PORT CHANGE
for seeding. The A/B split names a DISPLAY seam (NEW badge frame 3 keyed on
B, cleared by the window msg arm) — capture-gated for the pixel witness, and
it CORRECTS the banked S13/tPF8 note that frame 3 keys on the owned byte.


1. Disasm: 0x46d3c legality read + 0x47828 cheat body write + 0x46f4f grant
   write — exact addressing of the mask byte(s). [done/below]
2. Save-side anchor: locate the restree table in a save by the row-0 NAME
   string (space-substituted) so the row base is measured, not assumed.
3. Census script scripts/tSYSSCR11_maskcensus.py over the banked corpus:
   per save: count word, per-row candidate bytes +0x40..+0x4c, per-bit
   prereq-closure violation count per candidate offset, monotonicity within a
   run (0->1 only), variant rows 66..105 stay zero, bits set vs players present.
   Decisive metric: the offset with ZERO prereq violations across all saves.
4. Port decision: does ownedTech seeding need the field? (port seeds ZERO
   known techs per tPF8; ownedTech[o][t] bool is already the mask analogue).
