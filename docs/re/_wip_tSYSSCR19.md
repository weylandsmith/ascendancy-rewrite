# tSYSSCR-19 — ROW-BASE SKEW AUDIT + ROSTER-ORDER MEASUREMENT (spawned by tSYSSCR-18)

Assignment: resolve the vendor table-index base at 0x23ae7 BEFORE re-keying the
tPL-D1 join; audit every 0x12e10 row-field read for the 6-byte skew class;
prove the port's exposure. MEASURE FIRST, change nothing in the port until the
corrected join is measured.

## F0 — THE CRUX RESOLVED (disasm, no Ghidra spin): THE JOIN NEVER BROKE.
## THE TWO BASES ARE ONE STRUCTURE; THE INDEX BYTE IS ROW+0x01 == SPECNUM.
work/r331_disasm.txt fn 0x238e8..0x23dfc (scenario-init; ALL FOUR callers
0x21438/0x214ba/0x24f9d/0x52a67 pass eax = THE IMMEDIATE 0x12e10):
  0x238f4  [esp+0x110] := eax = 0x12e10 = THE STATE BASE (not the row base).
  Anchor cross-checks inside the fn: 0x2395c [base+0xd86] sar16 = race-row
  COUNT word [STATE+0xd88] (t441); 0x23d90 [base+0x3333] sar16 = star count T
  (t295 S4); 0x238fb base+0xdb5 = 0x13bc5 star-table base (aicode.md:51),
  stride 0x60 via 0x23d6e/0x23d71.
  0x23a47 imul eax,ecx,0x1ee; 0x23a54 add edx,[esp+0x110] -> [esp+0xe4] =
  STATE + 0x1ee*owner. THE INDEX SITE 0x23aeb `mov dl,[eax+0x7]` feeds the two
  home tables (esp+0 = 0x88f90 SIZE, esp+0x54 = 0x88fe4 ROW): the vendor
  indexes with BYTE [STATE + 0x1ee*r + 7].
IDENTITY: STATE+7 == 0x12e17 == documented-row-base(0x12e16)+0x01. So the
vendor index byte IS the byte tSYSSCR-18 called "the ability byte" (row+0x01
== dword[row+0x19a]>>24 == row+0x19d) AND it IS the byte tpld1 reads as
"specnum" (X(0x12e10+r*0x1ee)[0x07] — the SAME physical address). The
tSYSSCR-18 worry dissolves TWO ways:
  (1) NO COLLISION: the home STAR POINTER is the DWORD at STATE+0xd
      (0x22edd `mov [eax+0xd],edx`; r270's 0x12e1d law = row+7 dword); the
      table index is the BYTE at STATE+7 = row+0x01 — different addresses.
      MEASURED r7_eq_19d 0/150 (row+7-at-0x12e16 is the pointer low byte,
      never the ability byte).
  (2) SPECNUM == ABILITY INDEX is a STATIC BIJECTION: raceNN.dip header token
      == kTokens[N] 20/21 (Orfa header tokenless; its ability 2 == specnum 2
      per tSYSSCR-18 live measurement). Species i HAS ability i; the byte has
      ONE identity (specnum) with two readable names.

## F1 — MEASURED (scripts/tSYSSCR19_rowbase.py, 28 fresh lineages, 150 rows,
## work/tSYSSCR19_rowbase.out):
  - byte[STATE+0x1ee*r+7] == byte[0x12e16+0x1ee*r+1] 150/150 (same address —
    the audit's tautology check, confirms both scripts read the vendor byte).
  - row+0x01 == row+0x19d == dword[row+0x19a]>>24: 149/150 (ONE exception
    r1ad-20261011-102543 row2: +1=5 (Fludentri) vs +0x19d=16 — a mid-game
    divergence between the load-time copy (0x4460f stores [row+1]->+0x19d) and
    the live byte; honest outlier, the HOME-TABLE join still keyed +1 and HIT).
  - THE HOME-TABLE JOIN (the thing tSYSSCR-18 feared was broken): home planet
    size-class == T1[k] AND terrain row == T2[k] for k = byte[STATE+0x1ee*r+7]
    over ALL owned-home rows in non-template lineages: T1 90/90, T2 90/90.
    THE tPL-D1 JOIN IS CORRECT AS-KEYED; NO RE-KEYING NEEDED.
  - row+0 == owner index r: 62/62 (sampled 12 lineages) — writer found in the
    same setup fn: 0x22f08 `mov [eax+0x6],dl` (dl = race loop index, eax =
    STATE+0x1ee*r) — STATE+6 = row+0. Cross-validates the base identity.

## F2 — THE REAL FINDING: THE VENDOR'S OWNER->SPECNUM ROSTER IS A PER-RUN
## RANDOM PERMUTATION; THE PORT'S ASCENDING ORDER IS WRONG 28/28.
Measured owner->spec maps (row+1 byte, owners 0..N-1) across 28 fresh
lineages: [0,7,5,16,14], [0,17,16,14,8], [0,2,4,3,12,13,19], [0,20,14,12,8],
[0,19,9,13,2], ... Owner 0 == player species (pspec=0 Minions in 28/28 corpus
runs); owners 1..N are a RANDOM PERMUTATION of N distinct non-player specnums.
port_order_ok 0 / port_order_bad 28 against the port's documented assumption
(campaign.cpp:206-211 specOf[o] = first specnums not the player's, ascending).
The tPL-D1 home-size/row LAW (T1/T2 keyed by specnum) holds in every run —
the port honours it per-spec — but WHICH owner holds WHICH spec diverges from
the vendor on essentially every run. BLAST RADIUS (named, NOT yet changed):
port AI home size/row + per-AI ability identity + dip parameter set per owner
slot. FIX REQUIRES the vendor shuffle law (scenario-init RNG draw order) —
any invented shuffle is approximation, forbidden by the deliverable standard.
SHUFFLE WRITER NOT YET PINNED: candidates in the new-game setup chain
0x2142e call 0x226e4 (eax=0x12e10) -> 0x22878 -> 0x22728(edx=9, rng call
0x7824f at 0x227d7) -> 0x234a4 -> 0x22ce4; the row+0 owner-index write at
0x22f08 sits in this chain (fn containing 0x22e3b..0x22f11; the rng%T star
pick 0x22eba is inside 0x22ce4). QUEUED.
SEED-SOURCE PROBE (follow-up this session): 23 distinct maps over 28 runs;
FIVE runs share map [0,2,4,3,12,13,19] while their STAR GRIDS differ (name
grid md5 989157d5 x3 / 473c33a8 / cfc71548 — the star-name grid is mapgen
output) -> THE ROSTER DRAW DOES NOT SIMPLY CONTINUE THE MAPGEN STREAM (a
shared roster with divergent grids is impossible under a shared post-mapgen
stream position). Roster seed source = separate/independent (rng 0x7824f seed
init site = next probe); the five same-map runs bound a COARSE seed space.

## F3 — TRIAGE TABLE (grep 0x12e10 scripts/, 82 hits; rule: the STATE base
## 0x12e10 is CORRECT for STATE-level fields (turn +0, count +0xd88, T +0x3333,
## star table +0xdb5, home ptr +0xd, spec byte +7, colour +8); it is SIX BYTES
## LOW ONLY for offsets calibrated to the DOCUMENTED ROW base 0x12e16 (aicode
## 8.2), i.e. +0x19d-style row-internal fields):
  CORRECT (STATE-based offsets, no skew): r1_slot.py:92, r1_t246/247/248/249*,
    r261, r270_homeplace (0x12e1d = STATE+0xd home ptr), r295_home_draw,
    r284_vreplay, r297/r298_order_session, r334/r335/r335b/r360 (turn gate),
    r3f758, r259, tSYSSCR17_colonycensus/land2 (0x12e1d ptr), tpld1_race_join
    (row[0x07] = STATE+7 = THE vendor index byte — correct value; comment now
    clarified), tpld1_spec_home (same), tname1_homename_census:46 (same),
    t441_race_table_census (STATE-based spec +7 / colour +8 / ptr +0xd — all
    three match the vendor reads above; the "STATE = DS+0x12e10" naming is
    CONSISTENT, not a bug), r1_t190_lane_pool (0x12fb3+0x12 = STATE-based
    reads, verified against row-internal law).
  CORRECT (row-based 0x12e16 offsets): r1_t105_statics (WORD row+0x42),
    r1_t85_relation (row+1/row base), r207_* (0x12fb3 = row0+0x19d),
    r1_t99_maint_census (abs form 0x12E16+off), t425b_race_probe,
    tSYSSCR9m_t18 (0x12e18 = row+2 colour, documented as such).
  GENUINELY SKEWED (the tSYSSCR-17 bug class — row-internal offset applied at
  the STATE base): scripts/tSYSSCR17_argmax_test.py:97 (+0x19d at 0x12e10 =
  row+0x197) — ALREADY SUPERSEDED by tSYSSCR-18 (endstate script reads
  0x12e16); SUPERSEDED banner added to the script header this iteration.
  tSYSSCR18_traitbase.py documents the bug correctly. NO other +0x19d-style
  read at the STATE base survives in scripts/ (grep-audited).
  DOCS: the only doc claim built on the skewed read was the tSYSSCR-17 trait
  claim, already SUPERSEDED-bannered by tSYSSCR-18. The tPL-D1 "row+7"
  spelling in income-law.md is STATE-based and CORRECT — clarified in place.

## F4 — PORT EXPOSURE: grep rewrite/src 0x12e10/0x12e16/0x12fb3: main.cpp:240/
## 763 (comments, play-state base — correct), campaign.h:343 + abilitylaw.h:10
## + ui.cpp:1705 + planetview.h:126 (comments citing 0x12e16 row base —
## correct), shipsim.h:241/474 (comments citing 0x12fb3 = row0+0x19d —
## correct), diplomacy.cpp:168 (0x12e10 turn-cadence comment — correct). The
## port models rows structurally (ability_/aiDip_ vectors); ZERO raw-address
## row reads. EXPOSURE = the specOf roster-order assumption ONLY (F2), now
## cited as a named non-port in campaign.cpp.

## F5 — VERDICT: the tSYSSCR-18 spin-off question is CLOSED NEGATIVE — there
## was no join bug (90/90 re-measured); the skew class had exactly ONE prior
## casualty (already fixed) and the tpld1 "wrong base" was a naming hazard
## whose VALUES were always the vendor's own bytes. NEW QUEUED WORK: the
## vendor roster-shuffle law (F2), which the port currently does not model.
