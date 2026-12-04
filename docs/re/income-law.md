# Colony income + growth law (OQ-016 halves)

THIS FILE IS HAND-MAINTAINED. docs/re/economy.md is REGENERATED wholesale
by scripts/gizmo_probe.py on every gate run (gate.sh:146) — hand-written
addenda placed there are silently destroyed (confirmed: commit dc9fb13's
87-line loss, and two mid-turn reverts on 2026-10-07). All reverse-
engineered income/growth law therefore lives here; economy.md §1-3 is the
item grammar + grids only (also probe-owned, kept current).

## 6. Colony income recomputation law — FUN_00038ba4 (OQ-016 income half, t18)

Static law [verified, work/ascend_restored.bin disassembly 0x38ba4..0x38f65;
the Ghidra decompiler mangles several slot offsets, so every claim below cites
raw instructions]. Callers: FUN_00037d80 (build/dismantle), FUN_00038840
(governor/slot ops), FUN_00038f68 (per-planet turn tick), FUN_0003a174,
FUN_0003aa0a (system event dispatch).

Planet record stride 123, base = planet-NAME - 0x24 (OQ-014 anchor law).
Slot array pointer = u32[rec+0x10] READ RAW (@0x38c8b `MOV ESI,[EBX+0x10]`,
loop @0x38c7d bounds `u16[rec+0x1a]` = cap; member = ESI+EDX, EDX += 4 —
no -0x88 rebasing, an earlier draft of this section was WRONG). Slot dword:
byte0 terrain class, byte1 itemIdx (0xff = empty), u16 flags @+2 (bit0 ACTIVE).
Item record stride 0x28 at Ghidra 0x73e40 (`IMUL EAX,0x28; ADD 0x73e40`
@0x38c97/0x38c9a): byte0 IND, +1 RES, +2 PROS, +3 MPOP, +4 UPOP, u16@6 flags.

Accounting loop, per slot i in [0, cap):
  empty (item 0xff) @0x38c4d:  i >= u16[rec+0x18]  -> c1e++            (+0x1e)
                               else cls&8           -> nothing
                               else c0++ (cls==0 additionally c20++)   (+0x1c/+0x20)
  ACTIVE (u16 bit0) @0x38cbe..0x38d1f:
       IND  += s8 item.IND  (+1 extra if slot cls==2) @0x38cc4/0x38cce
       PROS += s8 item.PROS (+1 extra if slot cls==3) @0x38cde/0x38cf2
       RES  += s8 item.RES  (+1 extra if slot cls==4) @0x38d07/0x38d17
       item flags&4 -> c24++ (byte +0x58) and NOTHING ELSE for that slot
         (@0x38d23 tests [item+6]&4, jumps past the MPOP block);
       else { if item flags&8 -> c59++ (byte +0x59) @0x38be5; c4a += MPOP }
  INACTIVE with item @0x38c07: skip item 23 (Ship), skip slot flag&2, skip
       item flags&0x40, else c18 += UPOP                                (+0x4c)

Post-loop @0x38d3f/0x38d7a/0x38db5 (slot finder FUN_0003958c = first slot
whose byte1 == k, returns 0xffff if none): if that slot's u16 flag bit0 is set,
  k=12 Hyperpower Plant -> IND  += IND>>1
  k=13 Fertilization    -> PROS += PROS>>1
  k=14 Internet         -> RES  += RES>>1
Governor byte @+0x54 (0xff = none) @0x38df0: value 0x21 -> PROS += IND>>2;
value 0x22 -> RES += IND>>2; value 0x23 -> c18 += (DAT_000743b9>>16).

Compression @0x38e2d..0x38e89 (both channels, ONLY if accumulator != 0;
V==0 skips the block and stores 0): `FILD dword (V+1)` ; `FSTP qword` ; CALL
0x78a90 = pow (stack args base=V+1 at [ESP'+4], exp=0x3FEB333333333333 at
[ESP'+0xc], verified by manual ESP walk; callee 0x78954 = MSVC pow core) ;
CALL 0x76e08 ; `FISTP` back. 0x76e08 is NOT round-half: it sets control word
high byte to 0x1f -> RC=11 = FRNDINT TOWARD ZERO (@0x76e11). Banked:
V = trunc((V+1)^0.85) double. Live check: acc1->1, acc2->2, acc3->2
(trunc 4^0.85 = 2.9970) — all acc>=1 records fit; the earlier
"round((V+1)^0.85)" draft was WRONG (banker's/round would give acc3->3). Prosperity then loses upkeep:
  PROS -= (i16[rec+0x42] SAR 2)  @0x38e8d (arithmetic shift = floor-div 4),
  floored at 0 @0x38eac. Industry and Research are NOT reduced by +0x42.
Research is LINEAR (no pow) — no compression block exists on that channel.

Tail clamps @0x38f01..0x38f58: c4a = clamp(0..100) into +0x4a;
u = max(0, min(u16[+0x42], c4a)) back into +0x42; c18 = clamp(0..u) into +0x4c.
Stores @0x38eb4..0x38efe: +0x1c=c0 +0x20=c20 +0x1e=c1e +0x44=IND +0x46=RES
+0x48=PROS +0x4a=c4a +0x4c=c18 +0x58=c24 +0x59=c59.

POP GROWTH (same tick path, FUN_00038f68, t18): counter word +0x4e accumulates
`+ i16[+0x12]` (per-turn growth from slot ops) and gains +1 for non-owner when
i16[+0x12] < 4; once `u16[+0x4e] >= DAT_000066e4` (Ghidra 0x66e4 = raw word
0x0700 — value NOT yet interpreted; the region is pointer-fixup territory) the
counter resets to 0, u16[+0x42] += 1, plus +1 more if the first ACTIVE slot's
bit0 is set, then capped to +0x4a. `DAT_000066e4` semantics = OPEN below.

LIVE VERIFICATION STATUS (battery scripts/r1_income_fit.py, 139 owned records
across every R1 capture's last slot): accumulator structure reproduces the
empty-slot census family exactly (u16[+0x1e]==10 on 153/153 records — the
cap-cells reservation; u16[+0x1c]==cells on 115/153). It does NOT reproduce
+0x44/+0x48: 52/139 records match, and the dominant residual is exactly
acc=(0,0) vs stored=(1,1) on facility-free owned planets (79 records), plus
one non-monotone point (INDpre 3 -> stored 2). That pattern is NOT producible
by any monotone post-transform of the accumulators, so at least one term is
missing from the loop model — candidates in priority order: (a) ~~species-record
per-planet-type IND/PROS modifiers (species table DAT_00013bc4 stride 0x60
holds nonzero small bytes at +0x15..+0x17 that no code site in the recalc
reads — readers not yet censused)~~ [t205 REFUTED as a species table: the
+0x15..+0x17 bytes are fields of the per-STAR table 0x13bc5 stride 0x60
(docs/re/_wip_t205.md W1..W3), and 0x13bc4 is a scalar global with zero
strided references image-wide; as a CANDIDATE (star-type per-planet modifier)
the shape survives, as "species table" it is dead], (b) captured slots are load-time stale
values (recalc does not run on load, so early-game values bake a pre-pow
base), (c) an accumulator initialised outside 0x38ba4 (all eight accumulators
are zeroed at entry @0x38bb5..0x38bd0, which argues against (c)).
HONEST STATUS: loop structure banked [verified]; curve and base OPEN.

Rewrite status: campaign.cpp currently charges gizmo/facility IND as file
values with no pow compression and no governor channel; DO NOT upgrade to
round((V+1)^0.85) until the base term resolves — a pow-only upgrade would
regress colony output against captured originals (stored values sit ABOVE
the pow curve at V=0..1: stored 1 where pow gives 1, stored 2 where pow gives
2/1 ambiguously). Blocked-on-decision entry: docs/BLOCKED.md OQ-016-base.

## t19. Residue closure — fresh-colony IND/PROS seeds are scenario
grants, NOT recalc terms [verified 2026-10-07]

w16-write census of planet +0x48 (search_byte_patterns `66 89 4? 48`
mask `FF FF F0 FF`): exactly 0x37f3d (error-wipe), 0x38edf (recalc
store), 0x3a62d (FUN_0003a558 new-planet init copying a 1:1 stack
template into rec fields 0x42,0x44,0x46,0x48,0x4a,0x4c,0x4e,0x50,0x52,
0x54,0x55 — assembly context 0x3a609..0x3a664). Colonization walk in
FUN_00025d30 does read-modify-write v=[rec+0x44]; [rec+0x44]=v+1 on
BOTH linked home records (stride-0x60 table, @0x25d30 decompile tail
loop); ship-completion `INC word ptr [ESI+0x44]` @0x21b85 (FUN_00021ad8)
is a third IND grant. The recalc zeroes facility-free channels (JZ-skip
@0x38e31/0x38e62 keeps the accumulator at 0; stores @0x38ecf/0x38edf
write 0). Captured stored 1/1 arises from EVENT ORDERING:
recalc-at-creation (FUN_00037d80 tail) runs first, then
colonization/completion grants add +1, and no further recalc touches the
planet until a facility changes. Consistent with every grant-side miss.

CONSEQUENCE: the recalc law above (S6/t18) is COMPLETE. The t18-bank
closing paragraph ("curve and base OPEN", acc=(0,0) vs stored=(1,1) 79
records, species-modifier candidates a/b/c) is SUPERSEDED by t19/t20 —
the 52/139 fit was an artifact of scoring grants as if recalc-owned.
[That superseded paragraph existed only inside the probe-regenerated
file; no manual edit is needed to retire it.]

## 6b. Growth law (OQ-016 growth half, t20) — partial, measured

Threshold constant [verified]: DAT_000066e4 = **50** — read at
pointer-law address B+0x82BB0+0x66e4 in 23 captures (always 50); Ghidra
data addr 0x000066e4. Growth counter = i16 planet rec +0x4e.

Accumulation site FUN_00038f68 @0x392f4..0x393ff [verified disasm]:
gate `upkeep(+0x42) < [rec+0x4a]` (else counter reset @0x393f9);
`counter += stored PROS (+0x48)`; `+1 if owner(rec+0x57) != current
player ([0x7458e]) AND PROS < 4`; threshold `CMP counter, DAT_000066e4;
JL -> skip`. On threshold: upkeep +0x42 += 1, +1 more if the FIRST
itemIdx==12 slot is ACTIVE (FUN_0003958c + bit-test
@0x393c8..0x393e4), clamp to +0x4a; counter := 0; pop-raise event
FUN_00055a60(0x7a35c, EDX=0xf) fires for human-owned planets (@0x39396).

LIVE confirmation [captured r1deep-20261005-230146 41..60.sav]:
counters move on PROS-earning turns only (5 planets, +2/turn at
PROS=2); wrap 18->4 = reset-at-threshold then same-turn re-accrual.
ANOMALY OPEN: that 41->42 wrap implies accumulation 36 on the wrap turn
(stored PROS 2 + unknown 34). Pop is NOT an f32 in rec 0x58..0x74
(whole-image +1.0 f32-delta scan on a no-threshold turn: ZERO hits) —
pop storage lives elsewhere in the heap or is int-scaled. NEXT:
whole-image diff anchored on a threshold-hit transition.

Battery scripts/r1_income_channels.py exit 0: IND 138/139 PROS 138/139
RES 136/139 (single miss r1deep-20261005-230146 base 0x26e86a:
accI=3 accP=2 stored 2/1 — grant-interaction edge, banked not hidden).
Model: stored = acc==0 ? grant : max(0, trunc((dbl(acc,f)+1)^0.85) -
(|upkeep|>>2)); dbl(v,f)=v+(v>>1) when first slot 12/13 ACTIVE.

Rewrite upgrade UNBLOCKED for income channels (charge compressed stored
value per colony); growth-model upgrade waits on the accumulation-36
anomaly and pop storage.

## 6c. Growth-counter semantics refined (t23) — accumulation-36 RESOLVED AS ARTIFACT

Raw byte census (ascend_restored.bin, mask 66 89|01|29|21|81|c7|ff mod=1
disp=0x4e/0x50): ONLY writers of +0x4e = 0x37f35 (FUN_00037d80 verbatim
pair-copy site), 0x39315/0x3932b (accrual), 0x3a645 (FUN_0003a558 setup
copy), 0x393f9 (reset 0). ONLY writers of +0x50 = 0x37f31 (same pair
copy), 0x39084 (INC when IND<4 & alien-owned), 0x3909f (accumulate
`[+0x50] += IND + cap(FUN_000394d8)`), 0x3a64d (setup copy), 0x3929a
(reset 0 on governor-1f path), 0x3ad74 (event +200, see below).

=> TWO PARALLEL COUNTERS: +0x4e accumulates STORED PROS (+1 alien boost,
threshold DAT_000066e4=50 -> upkeep+1 (+1 active-CLONING (CORRECTED t27:
flag-bit 0x393d4..0x393e4), reset); +0x50 accumulates IND + growth-cap
gate value (FUN_000394d8: item-table word DAT_00073e48+itemIdx*0x14,
x3 when itemIdx==0x23 AND slot==[+0x52]; -1 sentinel). Gate at 0x390a8:
if cap > [+0x50] -> skip growth (0x392a2: governor 0x1f + IND%10==0 ->
redistribute IND/10 to all records table DAT_00012dda+0x1ee*i, a UPOP
fed event). Live 60-turn series confirms: non-accrual turns FREEZE both
counters; accrual turns move them together; +0x52 = slot index counter.

The t20 "accumulation 36" was measured on turn-transition 41->42 of
r1deep-20261005-230146 where BOTH counters dropped by the SAME 14 --
impossible for accrual, consistent with a WRITER event between the two
captures; the capture starts at 41 so the writing event is out of
window. Deltas across planets differ per-planet (Corpuscle +2, Synthos
-3) -- the counters are NOT the same quantity, confirmed.

Event handler FUN_0003aa0a planet-event switch [verified decompile]:
event 20 (0x14): upkeep +0x42 += 2; event 23: [+0x50] += 200 then
FUN_00038f68; event 24 (0x18): upkeep := cap[+0x4a]; event 48 (0x30):
FUN_00038f68 (per-planet growth pass); event 50: [+0x55] += 1 then
FUN_00038ba4 (income recalc). Colonization sets upkeep := 2 verbatim
(@0x3b0c8 region).

REWRITE IMPLICATION: growth default upgrades to: counter += stored PROS
(alien +1 if PROS<4); at >=50: upkeep += 1 (+1 if first-slot-12 active),
clamp to cap, reset counter. The +0x50 IND-side gate stays open ONLY for
the UPOP-unit pop storage question; pop is NOT in the planet record
(bytes 0x00-0x7a verified) -- next probe: star-record stride-0x1ee table
DAT_00012e10/0x12dda UPOP candidates.

## 6d. Pop storage: static routes exhausted; decisive probe = R1 threshold chase (t24)

NEGATIVES [verified this turn]: (a) no FPU opcode (D8-DF) anywhere in the
image touches [reg+disp8=0x67] or disp32=0x67 — zero raw-census hits;
(t108 SCOPE ANNOTATION: the FPU-only claim HOLDS under whole-span
function-start decode — zero FPU mnemonics reference +0x67 in any
addressing form, and the 8 raw u32 0x67 byte-runs in the code span are all
branch displacements/imm32, zero disp operands. NON-FPU stores at +0x67 DO
exist (15 boundary-verified image-wide) — they are planet-recalc/template/
design-table/UI-local slots per docs/re/census-audit.md S6, and nothing
about them touches pop storage. Do not re-open this row on the strength of
the +0x67 write census.)
(b) stride-96 star records never hold a planet pointer (target-scan m41
and m42); (c) player stride-0x1ee block (S+0x12dda, base law re-verified
via threshold constant S+0x66e4=0x32) changed only bytes +0x36/+0x1da
(0x09->0x02, AI-state shaped) across 41->42 — no float moved; (d) 'PLPOP'
occurs in the image only as the window-table name byte @0x84b4b
(windows.txt:1587 TYPE 29 custom-draw widget) — not a data field name.

CENSUS [verified]: max +0x4e EVER captured across ALL 32 r1*/runs = **18**
(r1deep-20261005-230146 41.sav) < threshold 50. NO capture contains a
growth-threshold hit; the pop storage question cannot be answered from
existing windows — it requires an R1 run long enough that +0x4e crosses
50 (at stored PROS ~1-2/turn: >=25 turns per colony growth, AI colonies
accrue the +1 alien boost every turn; a 120+ turn headless run should hit
many). NEXT ACTION queued: threshold-chase capture.

HYPOTHESIS (labelled [inferred], supported by cited facts, NOT adopted):
pop IS the +0x42 counter itself (UPOP units): colonization sets +0x42 :=
2 verbatim (event 50-area write @0x3b0c8); growth threshold event does
+0x42 += 1; event 20 += 2; event 24 := cap; recalc charges (|+0x42|>>2)
off PROS (pop consumes prosperity) — the 'upkeep' reading and a pop
reading are the same word under both readings. Corroborates MPOP/UPOP
item fields being pop-maintenance terms (economy.md header line).
DECISIVE TEST: threshold-chase capture — if at a hit turn +0x42 increments
while UI pop display increments, pop == +0x42 closes the item; rewrite
growth model then replaces the logistic default with counter semantics.

## 6e. POP == upkeep counter +0x42 (OQ-016 pop storage CLOSED, t24 capture)

DECISIVE capture r1deep-20261007-224831 (chase schedule: New Game 75s,
setup 150s, End Turn 511:67 every 15s; save ring read by MTIME, numeric
slot names wrap). Slots 45->46 (one End-Turn interval):
  Hannibal III  4e 48->0  42 3->4   (AI, owner 2)
  Albireo I     4e 48->0  42 3->4   (AI, owner 4)
  Phoebe I      4e 48->0  42 3->4   (AI, owner 3)
  Vernunft I    4e 48->0  42 3->4   (AI, owner 1)
  Millitrin II  4e 40->41 42 2->2   (player, PROS 1)
+0x4a unchanged (18/20/25/22) — the growth path does NOT write cap.
Law [verified live + disasm]: pop = word +0x42 in UPOP units; growth tick:
gate pop<cap(+0x4a) else counter(+0x4e):=0; counter += STORED PROS (+0x48,
post-compression post-upkeep value); +1 more iff owner != current-turn
player ([0x7458e]) AND stored PROS < 4 (the alien-freeloader term: the
observed 4 AI wraps need 3/turn at pop-2 growth, player term 1/turn);
counter >= 50 -> pop += 1 (+1 more if FIRST slot itemIdx 15 CLONING PLANT
 [CORRECTED t27 by raw disasm 0x393ad `MOV EDX,0xf` + FUN_0003958c
 signature regparm2(itemIdx); the earlier "12 Hyperpower" reading was a
 wrong literal — S6's 12/13/14 doubling triple is unaffected]
ACTIVE — NOT observed at this wrap, banked disasm-only, cap-clamped),
counter := 0. Colonization SETS pop := 2 verbatim; event 20 += 2, event
24 := cap. help.txt L2556 '%s has %d free population' consistent with
free = pop - working. RESIDUE (open): per-planet +0x4a cap seed source
(scenario template table; measured mid-game spread 13..28, NOT derivable
from slot census: cap==c1c 0/151, cap~c1e±3 14/151); MPOP/UPOP runtime
column byte (0xff sentinel at item+5, byte4=1 for most items — the +0x4a/
+0x4c accumulators unused by rewrite). REWRITE UPGRADE: campaign.h/.cpp
pop=+0x42 analog, growthCounter=+0x4e, threshold 50, alien+1 term,
colonization :=2.

Runtime item-table dump note: byte5 = 0xff sentinel / small values
(Factory b3=0 b4=1; Habitat b3=3 PROS=2 — byte3 feeds nothing the rewrite
uses; §6 column map stands for IND/RES/PROS which BATTERY-verified).

## 6f. Pop-cap (+0x4a) source analysis (t24b) — seed is world-gen, not recalc

Setup loader FUN_0003a558 @0x3a611..0x3a66c copies word fields 0x42..0x52
VERBATIM from the caller's build struct ([ESP+0x42]->[+0x42], etc. — raw
disasm; recalc does not seed it). Cross-run census across all captures
(61 planet names): cap(+0x4a) stable per planet name 56/61. The 5
exceptions are per-RUN map-RNG variance, NOT accumulation: Hannibal III
shows 22 in 13 runs and 18 in exactly the two runs whose map start
differed (r1deep-20261007-222504/224831 both 18); Ignatius I 15/22 and
Sophia I 28/31 split exactly along the two r1ad setup variants;
Philadelphia I 26/27 splits 224916 vs 230146. Default-option runs share
a deterministic map seed (same caps), option/dud variants re-roll names
->caps independently. MPOP accumulation on top of the seed therefore
remains [inferred] (planitem MPOP values exist: Factory 0, Agriplot 0,
Habitat 3, Metroplex 2, Colony Base 2 — planitem.txt lines 57-73) but is
NOT established by these diffs; recalc's +0x4a addend in FUN_00038ba4 is
the orbital/ability accumulation path banked in S6, no per-item MPOP add
site found there. Mid-game observed spread 13..28
with 0..2 built items => seed itself is 13..25ish per planet.
CONCLUSION [inferred, strongly supported]: +0x4a seed = per-planet value
produced by WORLD GENERATION (OQ-012(a) family / mapgen), carried through
the build struct; MPOP adds per active facility. REWRITE MAPPING:
popCapCap per-planet seed from mapgen when OQ-012 law lands; interim the
rewrite default 25 sits inside the measured envelope [documented default,
flagged, not silent].

## 6g. Build-order / expansion-cadence: capture census NEGATIVE (t25)

Slot-array census ([rec+0x10], cap words at +0x1a; slot = {byte0 terrain
class, byte1 itemIdx, word+2 flags, word+4 sub}) across BOTH long runs —
r1deep-20261005-230146 (t41..t60) and the chase run r1deep-20261007-
224831 (t41..t60): built-item sets are STATIC for every owned planet
across all 40 turn-slots (Corpuscle I {4,5 active; 2,1 inactive},
Tonsberg IV {1,5}, Philadelphia I {5}, others {}). Population(+0x42) and
upkeep counters DID tick (S6e) while items never changed => growth/
income laws are item-build-independent, and NO build event exists in any
of the 32 captures. Build ORDER (policy) and cadence (turns-per-item)
are therefore NOT measurable from existing windows.
FUN_00021ad8 decompile confirms it is NOT the planet-item completion
path: it allocates a ship object (FUN_00024834), stores it into two
owner fleets ([+0x2c+slot*4] and param_2[+0xb]), and increments fleet
count words — the +0x44 INC is ship-count bookkeeping, not income.
Decisive route queued (NOT retried blindly): one click-run scripted to
BUY an item (planet screen -> buy; planitem COST column = resource-turns
per extracted planitem.txt) with slot cadence 10 s, then measure
(slot flags word+2 transition + cost drawdown) per purchase.

## 6h. planitem table index law (t25, verified)
extracted/ascend00/planitem.txt parsed name+data-line pairs -> EXACTLY
39 items, index order = runtime itemIdx: 0 Factory 1 Agriplot 2
Laboratory 3 Habitat 4 Metroplex 5 Colony Base 6 Industrial Megafacility
7 Artificial Hydroponifer 8 Research Campus 9 Logic Factory 10
Engineering Retreat 11 Surface Cloaker 12 Hyperpower Plant 13
Fertilization Plant 14 Internet 15 Cloning Plant 16 Observation Inst
17 Tractor Beam 18 Surface Shield 19 Surface Mega Shield 20 Outpost 21
Transport Tubes 22 Shipyard 23 Ship 24 Orbital Docks 25 Orbital Cloaker
26 Orbital Shield 27 Orbital Mega Shield 28 Orbital Missile Base 29
Short Range Orbital Whopper 30 Long Range Orbital Whopper 31 Alien
Hospitality 32 Interstellar Trucking 33 Endless Party 34 Scientist
Takeover 35 Automation 36 Terraforming 37 Lush Growth Bomb 38 Xeno
Arch Dig. Matches live slot byte1 values {1,2,2,4,4,5} and the
12/13/14 doubling + 0x23 x3 cap rules. Columns: IND RES PROS MPOP UPOP
COST RESEARCH-REQ FLAG (header line 3).

## 4. Planitem AVAILABILITY + item-table law (RECONSTRUCTED t25)

Original economy.md S4 was destroyed by the gizmo_probe regeneration
(see STATE.md banner); every line below is re-verified against the
restored image this turn. Primary source: FUN_0003830c decompile (full
text this turn) + OQ-014 closure ledger (OPEN-QUESTIONS.md).

ITEM TABLE (FUN_00037fc0 loader): stride 0x28 — byte0 IND, +1 RES, +2 PROS,
+3 MPOP, +4 UPOP, +5 REQUIRES, u16 +6 FLAGS, u16 +8 COST, name30 +10.
Pointer-law index: item N at phys B + 0x82BB0 + 0x73E40 + N*0x28 (naive
B+X is 0x88 off). 39 rows, byte-exact 39/39 vs extracted/ascend00/
planitem.txt in 2 captures (ledger OQ-014); index order = S6h above.

AVAILABILITY (FUN_0003830c, __regparm3(planetRec, itemIdx) -> -1 allowed /
0 refused), verified predicates in decompile order:
 1. owner gate: byte +0x57 == 0xFF (unowned) refuses everything except
    itemIdx 5 (Colony Base) and itemIdx 0xFF (demolition, unaff_BX path).
 2. RESEARCH gate [re-verified verbatim this turn]: req = byte +5 of item
    table (DAT_00073e45 stride 0x28); allowed iff req==0xFF, else
    req < DAT_00074744 (==66 restree rows) AND owned-race bit set:
    *(u32*)(req*0x4b + 0x7478b) >> 0x18 & (1 << (owner & 0x1f)).
    254 (Interstellar Trucking) fails BOTH arms -> permanently DEAD item.
 3. POP gate [re-verified verbatim]: free = u16(+0x42) - u16(+0x4c), plus
    byte +3 of the GOVERNOR item row (DAT_00073e41 + gov*0x28) when +0x54
    != 0xFF; allowed iff sign-extended UPOP (byte +4 of item row,
    DAT_00073e41[i]*10>>0x18) <= free.
 4. PLACEMENT gates (slot cell unaff_BX < u16 +0x1a cap). Item indices
    below are DECIMAL; the decompile literals 0x1f/0x23/0x24/0x26 = 31/35/
    36/38 per the S6h index law:
    - FLAG bit0 (DAT_00073e46 stride 0x14) item-specific cell ban; race
      exception when DAT_00012fb3[owner*0x1ee] == 2 (player-block state
      byte, semantics [unverified]).
    - occupied cell (byte0 != 0) refuses unless itemIdx==0xFF (demolish)
      or FLAG bit2 set.
    - XOR law [re-verified verbatim], only for itemIdx < 31:
      (cellIdx < u16 +0x18 terrain cells) != (itemIdx <
      PTR_DAT_00073e3c == 22) refuses — surface items need terrain,
      orbital items (22..30, count 9) need the ring; indices 31..38
      (Alien Hospitality .. Xeno Arch Dig) exempt.
    - cell FLAG bit3 (unbuildable terrain) allowed ONLY for itemIdx 38
      (Xeno Archeological Dig) — matches planhelp/gizhelp alien-dig text.
    - itemIdx 36 (Terraforming) requires a fully empty slot
      (byte0==0 && byte1==0xFF).
    - itemIdx 35 (Automation) requires slot word+2 bit0 SET (active),
      slot byte1 != 23 (not a Ship), and word+2 bit2 CLEAR.
    - itemIdx 23 (Ship): when the research/pop gate PASSED
      (iVar8 == -1 && bVar7 == 0x17), iVar8 is REPLACED by FUN_00039a9c's
      return (shipyard-legality path) — ship build legality lives there.
    Outer ownership gate also exempts itemIdx 5: an UNOWNED planet
    accepts only Colony Base (colonisation entry, matches S6e :=2 seed).
    - adjacency: new item on terrain cell with slot word+2 bit0 CLEAR runs
      FUN_0003965c/0x395c4 four neighbour probes; any ACTIVE neighbour
      (word+2 bit1) refuses.
 5. Research-gate overrides [re-verified verbatim]: itemIdx 5 (Colony
    Base) ALWAYS passes the research/pop gate (`if (bVar7==5) iVar8=-1`
    after the branch chain); itemIdx 23 (Ship) with research-gate still
    refusing gets its legality from FUN_00039a9c (shipyard path) whose
    return reassigns iVar8.
Rewrite mapping ALIVE in code today: economy.h requiresAvailable() ==
gate 2 verbatim; buildPhase gate+surface-cap == XOR law; MPOP gates
demolition, UPOP gates start (0x38840 caller). Citations repointed here
from the destroyed economy.md §4.

## 7. Planet build-command law FUN_00038840 (t26, decompile banked)

__regparm3(planetRec, cellIdx, cmd) with item index passed implicitly in
BL (caller-side load; decompiler shows unaff_BL). cmd values:

 0 = ADD/BUY item into cell. Gates (all [verified verbatim]):
    slot byte1 == 0xFF (empty) AND BL < 39 AND
    UPOP(BL) <= u16(+0x42) pop - u16(+0x4c) used-pop AND
    surface/orbital XOR: (itemIdx < PTR_DAT_00073e3c==22) ==
      (cellIdx >= terrainCells u16+0x18).
    On accept: slot byte1 = item, word+2 = 1 — ACTIVE IMMEDIATELY, then
    FUN_00038ba4 recalc is called in every exit path (LAB_00038b92 and
    each branch). No timer, no progress counter anywhere in the handler:
    build cadence = resource-budget-limited, not time-limited
    [inferred from handler shape + recalc-per-write; a buy-click run
    would upgrade this to measured].
 1 = DEMOLISH cell. Allowed iff slot occupied AND
    ( MPOP(slot item) <= u16(+0x4a) cap - u16(+0x42) pop
      OR slot word+2 bit0 == 0 (inactive) )   [verified verbatim].
    Effect: byte1=0xFF, word+2=0; if cell was the +0x52 selected cell,
    +0x52 := 0xFFFF and +0x54 := 0xFF; recalc.
 3 = SELECT/SET special ability: +0x52 := cell (when item FLAG bit2
    clear), +0x54 := item idx (so +0x54 is the SELECTED-ABILITY field —
    the S6 "governor" naming is retired; recalc values 0x21/0x22/0x23 =
    items 33/34/35 Endless Party / Scientist Takeover / Automation).
 2 = swap selection: same path as 3 after re-running FUN_0003830c
    legality (skip when item FLAG bit2 set); if previous +0x52 slot held
    item 23 (Ship): FUN_000396cc + FUN_00049d2c (ship-order cancel),
    then if old +0x52 slot inactive its byte1 is cleared to 0xFF.
 >3 = error: recalc, return 0.

 Slot FIELD MAP UPGRADED [verified verbatim]: for FLAG bit2/4 items
 (specials): byte3 = 0 AND word+2 |= (FUN_00039b6c result << 8) — so
 WORD+2 UPPER BYTE = ability charge/ammo count (FUN_00039b6c supplies
 initial count). word+2 bit0 = active flag (queue writes 1). A writer
 that CLEARS bit0 (pop-overflow deactivation?) is NOT yet located —
 queued census `and 0xfe` / `mov word[..],0` on slot arrays.
 COST (u16 item+8) is NOT deducted in this handler -> see S8: the
 industry accumulator +0x50 pays it over turns in FUN_00038f68.

## 8. BUILD-QUEUE LAW: builds are industry-time, not free (t27) — CORRECTS S7

S7's "no build timer exists" is REFUTED by the full FUN_00038f68
decompile + live per-turn deltas. The timer is a per-planet INDUSTRY
accumulator, not a turn counter.

 COST IS ITEM-TABLE FIELD +8 [verified by offset arithmetic]: readers
 write `word [EAX*0x8 + 0x73e48]` with EAX = idx*5 -> byte offset
 0x73e40 + 8 + 0x28*idx = item[idx].COST. The earlier reading of
 DAT_00073e48 as a separate "stride-8 growth-cap table" was WRONG
 (0x73e40 is the item-table base). FUN_000394d8 therefore RETURNS THE
 COST of the item in cell [+0x52], with item 23 (Ship) costing the
 ship-design value (FUN_000396cc/FUN_0004a41c) and TRIPLED when the
 queried cell == +0x52 (0x39545..0x39550 IMUL EAX,3).

 ACCUMULATOR LAW @0x3907b..0x390ac (raw disasm authoritative — the
 decompiler mangles these field offsets, showing +0x11/+0x14):
   if (owner != DAT_0007458e && DAT_00013bc4 == 2 && IND([+0x44]) < 4)
       [+0x50] += 1;                      # AI catch-up boost
   [+0x50] += IND([+0x44]);
   cap = FUN_000394d8(rec, [+0x52]);      # = COST of pending item
   if (cap > [+0x50]) JA 0x392a2;         # not paid yet -> no completion
 On payment (fall-through) the pending item's slot is activated
 (word+2 |= 1; if the cell carries the unbuildable bit3 it is cleared
 and byte1 := 0xFF with FUN_00046e84), item-specific completion effects
 run (item 23 Ship -> pop -= DAT_000741dc when ship flag byte+0x58==1;
 item 36 Terraforming -> word+2 := 0, byte1 := 0xFF, byte0 := 1;
 item 35 Automation -> word+2 |= 2; item 37 -> [+0x55] += 10 once),
 then [+0x52] := 0xFFFF and the selected-item byte := 0xFF.

 LIVE MEASUREMENT (chase capture r1deep-20261007-224831, mtime-ordered
 ring, 20 slots covering ~10 in-game turns): every owned planet's +0x50
 rose by EXACTLY IND each turn — IND=1 planets 4,5,6,7,7,8,9,10,11
 (duplicated values are same-turn slots, clicks drive turns), and the
 planet with IND=0-equivalent selection (+0x52=0xFFFF, Millitrin II)
 held +0x50 at 0 throughout. No build completed in-window because the
 pending COST was never reached (item arrays static, S6g). Inactive
 items (word+2 == 0) are common in shipped RAM (Corpuscle I holds two:
 items 1 and 2 both inactive) = builds awaiting payment.

 AI BUILD POLICY [verified verbatim] @0x3f528..0x3f672: loop 39 item
 rows; skip unless (research gate as S4) AND (cap(+0x4a) - used(+0x4c)
 >= UPOP(item)); among survivors it rejects any item whose
 COST(item) / IND(planet) >= 70 (0x3f6e9 IDIV EBX=IND, 0x3f6eb
 CMP EAX,0x46 JGE reject). So the AI never starts a build that would
 take 70+ turns on that planet.

 GROWTH LAW CONFIRMED INDEPENDENTLY of the queue (same function):
 [+0x4e] += PROS(+0x48) (+1 if owner != DAT_0007458e && PROS < 4);
 measured per-turn deltas EXACTLY +3 (PROS=3 planets) and +1 (PROS=1
 planet) across 10 turns; at [+0x4e] >= DAT_000066e4(50): pop(+0x42) +=
 1 (+1 more if the first slot with itemIdx 12 is ACTIVE), clamp to
 +0x4a, [+0x4e] := 0. Threshold hit observed live: 44 -> 48 -> 48 -> 0
 with pop 3 -> 4 (Millitrin, gated at cap, held 40..42 and never
 grew). When pop >= cap the else-path FORCES [+0x4e] := 0 every turn
 (LAB_000393f9) — growth never even accrues at cap.

## 9. AI BUILD SELECTOR LAW CLOSED (t28) — FUN_0003f130 + FUN_0003fc4c + FUN_0003fec4

Full region 0x3f130..0x3f757 disassembled from work/ascend_restored.bin
(capstone; functions_full.tsv entries 3f130 size 973, 3fc4c size 631,
3fec4 size 350). The evaluator region t27 queued is COMPLETE:

 ENTRY (0x3f130, EAX=empire ctx, EDX=planet rec; caller 0x3eade inside the
 per-planet AI turn loop):
   [+0x44]==0 -> return (no industry channel: no build, no queue) @0x3f146.
   FUN_0003f758(ctx,planet) == 1 -> return @0x3f162. 0x3f758 is the
   SPECIAL-PROJECT gate: when planet has NO Shipyard slot (0x3958c(22)==
   0xffff) and (IND<4 or empty(+0x1c)-(+0x20) >= 5) and turn-gate
   (DAT_00012e10 <= 0xAA or race-mask byte) -> BUY Shipyard (0x38818 cmd0,
   item 22) and return 1 (consumed the turn); otherwise (FUN_00039a9c) ship
   production via item 23 + FUN_00040de0 (design). Ship items therefore run
   through 0x3f758 BEFORE the generic evaluator.

 OVER-CAP EMERGENCY (0x3f178): if used(+0x4c) >= cap(+0x4a): scan cells
 < +0x18, skip empty and item 5 (Colony Base); pick cell whose item has the
 LARGEST UPOP AMONG MPOP==0 ITEMS — CORRECTED t202 (raw disasm
 work/ai_selector_disasm.txt + docs/re/_wip_t202.md S1/S5; the pre-t202
 "largest MPOP (gate >0)" text had the byte identities inverted): @0x3f1bb
 `cmp byte[item+3],0; jne next` SKIPS every item with MPOP != 0, and @0x3f1c1
 `mov ebx,[ebx+1]; sar ebx,0x18` reads byte+4 = UPOP as the SCORING operand;
 cmp ebx,best jle next (STRICT >, best init 0 @0x3f17c -> UPOP==0 never wins,
 ties keep the FIRST cell). FUN_00038840 cmd=1 DEMOLISH it
 @0x3f1e9; if still used>=pop after demolish -> return; free-pop recheck
 @0x3f1fb. No candidate -> assert 0x2a424 + recalc 0x3a4e0 + RETURN (0x3f20b;
 not modelled in the rewrite — honest negative). Else branch: used(+0x4c) >=
 pop(+0x42) -> return @0x3f220;
   FUN_0003f758==2 -> return @0x3f226.
 +0x4c ITSELF (t202b): model M4 = UPOP sum over ALL slotted items skipping
 item 23 / item flags&0x40 / slot flags&2, exact 2760/2900 corpus records
 (scripts/r202d_usedpop_models.py) — supersedes the inactive-only line above
 as the whole story (the INACTIVE-term reading predicts 0/1 where mature
 planets read 51/61).

 TRANSPORT-TUBES PRIORITY (0x3f2c8): race-research mask (research runtime
 array 0x7478b stride 75 — see layout note below) bit(owner) set -> if no
 slot holds item 21 (Transport Tubes): DEMOLISH whatever occupies the
 +0x1c-counter... actual code: FUN_00038840 cmd1 on the item-21 slot then
 FUN_0003830c(23) legality; when legal place via FUN_00038718; when
 slot-less BUY (0x38818(0,21)) @0x3f344.

 MIN-REQUIRES DEMOLISH SWEEP (0x3f354, entered when free pop exists but the
 over-cap path didn't fire; gated by PRE-TRIAGE 0x3f252 — banked t202,
 docs/re/_wip_t202.md S2/S13 FINAL: triage RUNS iff empty-non-rock(+0x1c)<2
 OR (empty-non-rock == empty-barren(+0x20) AND ability byte != 2 ==
 SA_BuildOnBlack); healthy planets NEVER triage): among occupied cells < +0x18 pick the item
 with MPOP (item dword+0 SAR 24 @0x3f3bd) STRICTLY LESS than cap-pop AND
 the smallest byte+5 (REQUIRES column, ecx sentinel 0x1869f never binds —
 t202 reason-correction: 0xFF=255 < 99999, so a 0xFF-requires item
 PARTICIPATES and wins whenever it is the first minimal candidate; NO
 item-5 skip in the sweep — a Colony Base CAN be swept)
 -> DEMOLISH cmd1 @0x3f403; free-pop recheck @0x3f414 else return. (The
 byte+5 min makes research-prereq items the first to go.)

 RANDOM-CELL FALLBACK (0x3f47d): FUN_00038818(0xffff) = FUN_0003875c
 random-legal-empty-cell picker (FUN_0003830c legality over empty slots,
 rng FUN_0x7824f uniform over count). If NO legal cell: if empty(+0x1c)>0
 BUY TRANSPORT TUBES item 21 @0x3f4b3 (tubes create cell capacity ->
 Outpost item 20 path parallel) and return; else return.

 EVALUATOR (0x3f4d3, after cmd1 on current +0x52 target then FUN_0003fc4c):
  FUN_0003fc4c(ctx,planet) returns a forced PENDING ITEM or -1 (full body
  banked in work/ai_selector_disasm.txt): emergency item law — item 22
  Shipyard / 25 Orbital Cloaker chain (0x3fc63 item 22 buy when byte+0x66
  bit1 set), item 18 Surface Shield chain when IND>=4 && PROS>0 &&
  (+0x1c)-(+0x20)>=3 && threat byte+0x59<6, item 19 Surface Mega Shield
  (0x13) when (DAT_00012e10 - [+0x67]) / period > threat (period 200/225/
  300/400 by threat class 0/1/>=4 lookup @0x45beb stride law), item 11
  Surface Cloaker when owner odd && IND>=20 && rng%100<5, else a 5-entry
  template list @RUNTIME 0x67b8 filtered by FUN_0003830c legality; return
  -1 = none forced.
  FUN_0003fec4(planet) returns the NEED CLASS (0..3) — @0x3fec4 verbatim:
    cap(+0x4a)-pop < 2 && pop-used(+0x4c) < 2 -> 3 (pop-crunch);
    PROS(+0x48) < 2 -> 2; IND(+0x44) < 2 -> 1; IND>=4 && PROS>=2: research
    threshold DAT_000066e4/PROS <= 15 && cap-pop>=3 && pop-used!=1 -> 2
    (keep prosperity); else Internet/Hyperpower slot comparison law:
    RES(+0x46) vs IND(+0x44): (Internet slot ? RES>>1 : 0) vs
    (Hyperpower slot ? IND>>1 : 0) -> 1 if RES-side bigger else 0;
    otherwise default 0.
  CLASS->SCORE STUBS (jump table image 0x3f120, RELOCATED live target
  verified: live jmp imm = 0x1fe570 = P0+0x3f120 exactly; restored image
  bytes 0x3f120 = c3f50300 d5f50300 aff50300 9af50300):
    class 0 -> 0x3f5c3 score = item IND    (skip item if IND==0; movsx
            cx,[eax] @0x3f5ca)
    class 1 -> 0x3f5d5 score = item RES    (skip if RES==0;  [eax+1] @0x3f5dd)
    class 2 -> 0x3f5af score = item PROS   (skip if PROS==0; [eax+2] @0x3f5b7)
    class 3 -> 0x3f59a score = item MPOP   (skip if byte+3==0; dword [eax]
            SAR 24 test @0x3f59c, score movsx [eax+3] @0x3f5a3)
   Every stub falls through to 0x3f60a which OVERWRITES word+1 with the
   FULL SUM IND+RES+PROS+MPOP and writes entry byte0 = item idx (5-byte
   candidate entries; word+3 carries the stub primary for the d66 roll).
  CANDIDATE GATE (loop 0x3f528..0x3f592): SURFACE rows 0..21 ONLY
  (word[0x73e3c]==22 bound @0x3f52f; row 5 Colony Base skipped @0x3f52d;
  orbital 22..30 + specials 31..38 NEVER enter this evaluator — they run
  through the 0x3f758 special gate): research-owned (byte+5 == 0xFF
  sentinel OR mask bit, above) AND UPOP(byte+4) <= popCap(word+0x4a) -
  word[+0x4c]. FIELD NOTE: +0x4c sums UPOP of INACTIVE slots only (S6
  recalc: ACTIVE slots never add to c18) = the PENDING queue's pop draw;
  cmd0 buy legality instead uses pop(word+0x42) - [ +0x4c ] >= UPOP(new)
  (0x388f7..0x38922 verbatim) — a purchase with pop already <= pending
  draw FAILS the turn quietly (no queue written).
  PICK LAW (0x3f672..0x3f733): roll = rng % 100 @0x3f67a (FUN_0x7824f =
  LCG seed*0x41C64E6D+0x3039, value (seed>>16)&0x7FFF — full disasm banked).
   For each recorded candidate IN TABLE ORDER:
     if item NOT already occupying a slot (FUN_0x3958c == 0xffff):
        if COST(item) / IND(+0x44) >= 70 -> REJECT and STOP scanning
        (0x3f733, the t27 70-law; rejection ABORTS the whole pick, not the
        row); else PICK IT IMMEDIATELY (absent item wins on first pass —
        scores are NOT compared for absent items).
     if item PRESENT: score = (roll > 0x41) ? entry.word+3 : entry.word+1
        (d66 tie-break: 35% use the stub-primary, else full sum); keep
        running max; tie -> earlier row wins (strict >).
   Selected -> FUN_0x38818(0xffff-cell... actual: 0x3f747 FUN_0x38818
   (dl=selected item, EAX=planet)) = random-legal-cell BUY.

 RESEARCH GATE INPUT (selector + FUN_0003830c checker, same read law):
  dword = [0x7478b + 75 * item.REQUIRES(byte+5)]; gate = (dword >> 24) &
  (1 << owner(+0x57)) (raw 0x3f548..0x3f56e and 0x38378..0x383ad — the
  S4 law's runtime materialisation). MEASURED t28: that byte (restree
  runtime record tail offset +74; 0x7478b = row0-head 0x74744 + 71, stride
  75, row0 = 'Orbital Structures' [verified]) == 0 for ALL 66 rows across
  26 slots x 13 captures — no owner ever held a research-gated item
  buildable in any captured game (all captured items are req-255 rows plus
  colonization-placed Colony Base). Rewrite gates with ownedTech per S4
  (equivalent iff the tail byte mirrors ownership [unverified mapping]);
  captures never exercise the difference.

 LIVE CONFIRMATION OF THE PICK LAW (r1deep-20261007-224831, mtime-ordered
 ring, t35..t42): all four AI planets (Hannibal III, Albireo I, Phoebe I,
 Vernunft I) hold pending +0x54 = 0 = FACTORY with +0x50 = 7..11 rising
 +IND(=1)/turn: Factory is row 0 (first absent row passing research (req
 255) + free-pop (cap-pop 25..80 >= UPOP 1) + 70-gate (30/1 = 30 < 70) —
 exactly the immediate-pick law); player Millitrin II carries +0x52 =
 0xFFFF/+0x54 = 0xFF (no queue: human selects by UI, never auto-queued)
 while its +0x50 stays 0 (@0x39005 +0x54==0xFF -> skip accumulator, raw
 disasm — refines S8: the +IND tick requires a pending item).

## 10. POP-CAP (+0x4a) SEED LAW CLOSED (t29) — world-gen 0x37d80..0x37fa8

Recalc head reads the SEED word +0x55 raw: `MOV AX,[EBX+0x55]` @0x38bd4
into c4a; item loop adds MPOP (skip item flags&4, AND skip Colony Base —
see rule note below); tail clamps 0..100 into +0x4a. LEDGER (t31 FULL
CORPUS RERUN — 298 save slots x every planet = 46132 samples, all 13
r1deep worlds + fresh run): with ACTIVE := slot word+2==1 and CB EXCLUDED,
  `+0x4a == clamp(0,100, [rec+0x55] + sum MPOP(active items, skip flags&4,
     skip item row 5 Colony Base))`
holds 44376/46132 = 96.19%, residual ONLY +2 (1756 samples, no other
value ever); with CB INCLUDED the residual splits 988 +2 / 988 -2 —
reproducing t29's original 38772/40318 = 96.17% signature EXACTLY (a
mid-turn t31 "retraction" was itself wrong: it tested grid-derived
nb//3+5 against +0x55 instead of this recalc equation; un-retracted).
The +2 = event modifier @0x4404b..0x44058 (scan over planets at 0x2b057
stride 0x7b matching owner byte[+0x57] vs event empire @EBP: +2 to +0x55
then recalc; mismatch lists show s=0, +0x4a==+0x55+2 on 2-5 named
planets/world).
RULE DERIVATION (t29, re-confirmed t31 full corpus): with Colony Base
INCLUDED the ledger shows paired ±2 residuals (988/988); excluding CB
removes every NEGATIVE residual (failures become purely +2, the known
event shift) — CB's MPOP=2 is therefore excluded from the cap sum.
[verified data; inferred conclusion.] Runtime
planitem MPOP column (identical in all 13 captures at B+0x82BB0+0x73e40,
i*0x28+3): Habitat(+2), Metroplex(+2), Colony Base(+2, excluded),
Habitat-class rows 3(+3),4(+2),5(+2); rows 17/28/29/30 carry flags&4
(Tractor Beam, Orbital Cloaker/Shield/Mega-Shield class) — measured, not
inferred. The +2 residual class itself = OPEN residue (candidate: uncensus-
able register-offset write to +0x4a; every direct word-writer is accounted).

WORLD-GEN SEED (FUNC at 0x37d80, single caller 0x23b49 scenario init):
  cell loop 0x37e41..0x37eec over word[+0x1a] cells (ORBITAL RING cells,
  index >= word[+0x18], are forced class 1 @0x37f0e..0x37f19 — no rng):
    rng = 0x7824f returns 0..32767 (LCG *0x41C64E6D +0x3039, `SHR 0x10;
    AND 0x7FFF` @0x78269 — CORRECTED t29b: an earlier draft said 0..99).
    Surface cell is BARREN (class 0) iff rng < scaled(w0), where the four
    weights w0..w3 = row [EBX=0x744f4 + 4*word[+0x16]] scaled as
    (w*32768 - w)/100 (`SHL 0xF; SUB; DIV 100` @0x37e51..0x37ea4);
    non-barren cells increment the count ecx @0x37ebb and take their class
    from the CUMULATIVE chain @0x37eb7..0x37ee0:
      rng < w0+w1 -> class 2;  < +w2 -> class 3;  < +w3 -> class 4;  else 1
    so the row's INTENDED shares are barren w0%, c2 w1%, c3 w2%, c4 w3%,
    c1 the remainder.
  ROCK event @0x37f4d: rng%7==0 (idiv 7, test edx @0x37f5c) -> class|=8 on
    rng%(surface-cells) slot; planet flag +0x66 |= 2.
  SEED WORD @0x37f84..0x37f9e: `MOV EBX,3; MOV EAX,ECX; CDQ; IDIV EBX;
    ADD EAX,5; MOV WORD [ESI+0x55],AX; MOV WORD [ESI+0x4A],AX` —
    capBase = NONBARRENCOUNT/3 + 5, and +0x4a initialised to the SAME value.
  word[+0x16] = the scenario-template weight-row index, clamped <11 else 2
    (@0x37e2e..0x37e39).
    *** t281 MEASURED (scripts/r1_t281_w16_census.py): the field PERSISTS in
    saves uniform over 0..10 (owned and unowned records alike, two lineages) —
    it is the operand SA_Cornucopia 0x43de4 skips on (==10). t29b's histogram
    non-prediction STANDS (persistence != generation drove it); rewrite stores
    it as PlanetState.terrainRow. ***
  MEASURED RUNTIME TABLES (identical in all 13 captures, GVA B+0x82BB0+off):
    0x744a8 per-size surface-cell counts (5 rows x 15): row sums
      size0=7 size1=11 size2=23 size3=45 size4=73; live +0x18 matches
      EXACTLY (Almaviva III s0:7, Mukwonago I s3:45, Almaviva I s4:73).
    0x744f4 preset weight rows (11 x 4): [100,0,0,0] [50,2,2,2]
      [20,3,5,3] [0,3,20,3] [40,10,2,2] [20,20,2,2] [40,2,2,10] [20,3,3,20]
      [40,10,10,10] [20,15,15,15] [0,33,34,33].
  Range cross-check: observed capBase per size class exactly
    {5..7} {5..8} {5..12} {5..20} {5..29} == min 5, max ncells/3+5.

  OPEN RESIDUE t29b (row->histogram mapping REFUTED, first-save battery,
  13 runs, ~70k surface cells binned by the SAVE's +0x16):
    observed barren%% per row p0..p10: 51 25 22 15 29 23 25 25 25 20 14
    chain-law intended        : 100 50 80 100 60 80 60 80 60 80 100
    (p0 predicts ALL-barren and p3/p10 NONE, yet p0 shows 51%% barren and
    p3/p10 15/14%%; no monotone reading of the table fits). Therefore the
    weight row actually used at generation is NOT the +0x16 row read at
    save time (either +0x16 is rewritten after generation or the scenario
    passes a row the save does not record). Seed LAW +0x55=nb/3+5 itself
    is unaffected (38772/40318 verified above); per-planet terrain SHAPE
    and the barren law's effective source stay OPEN.
  Terrain mutation: surface base classes change ONLY via the banked
    item-36 Terraforming completion law (slot word2=0/byte1=0xFF/byte0=1)
    and the |8 rock event; consecutive-save diffs on 40k samples show the
    remaining 'changes' coincide 1:1 with the slot-array pointer moving
    (extraction aliasing), not gameplay writes.
EVENT MODIFIERS of the seed word (all cite +0x55 writers, full-code census):
  +10 once per planet: governor byte == 0x25 (= item 37 Lush Growth Bomb,
    planitem.txt row 37 '0 0 0 0 1 200 62 1 255') && !(+0x66&1)
    @0x39212..0x39229 (sets +0x66|=1). Same law as the t27-banked
    "item37 +0x55 += 10 once" completion effect, now at its exact site.
  +2: scan 0x4402a (planet base 0x2b057 stride 123 = 0x7b) adds 2 to EVERY
    owned planet's +0x55 then recalcs; no in-code caller found (data/vtable
    driven — event dispatch), effect = same-law shift.
    *** t280 CALLER IDENTITY CLOSED: the caller IS the special-ability
    dispatcher — jump-table case al=9 (ability 14 SA_MoreMaxPop) of
    `jmp cs:[eax*4+0x2ef60]` @0x441d8 (restored FILE 0x43b10 entry 9 =
    0x4402a; aicode.md §6.3 t280 amendment E1). Not vtable-driven; it was
    simply undocumented in §6.3. Rewrite wired verbatim (capBase += 2). ***
  event 24 sets pop:=cap; event 48 documented S6d — unchanged.
CROSS-VALIDATION vs earlier sections: supersedes S6e RESIDUE and S6f
"inferred world-gen seed" with the measured law above; S6 tail-clamp law
unchanged. REWRITE UPGRADE: PlanetState gains capBase (+0x55 analog)
seeded at construction from MEASURED tables {7,11,23,45,73} + uniform
preset draw with barren%% = w0; popCapCap = clamp(0,100, capBase +
sum active mpop) recomputed every tick where recalc runs; fixed 25 default
DELETED. Residue (stays open): scenario-template source of word[+0x16]
itself (data-file lift), per-cell terrain/nuke grid, +/-2 event-order edge.

  T30 CALL-SITE + FIXITY FINDINGS (OQ-016 residue, free-data capture):
  a) World-gen call-site law [verified disasm]: scenario-init loop
     0x23a20..0x23d22 iterates stars; per star TWO rng draws — `call
     0x7824f; IDIV 5` @0x23a86..0x23a95 (size-class feed; 0x37d80 clamps
     [ESI+0x14] to 4 @0x37dc4) and `call 0x7824f; IDIV 11`
     @0x23a97..0x23a9c; EDX (r2%11) is DESTROYED (`XOR EDX,EDX` @0x23ae7)
     — the row that reaches +0x16 instead comes from the tables: TWO
     21-dword static tables copied @0x23ac4..0x23ae9 (restored file
     0x88f90 -> esp[0..20]; 0x88fe4 -> esp[0x54..]) IN THE SPECIAL MODE
     ([ESP+0x108]==0 && [ESP+0xf8]==[ESP+0x114] @0x23aaa..0x23ac2), and
     `MOV DL,[EAX+7]; MOV EBX,[ESP+EDX*4]; MOV EDX,[ESP+EDX*4+0x54]`
     @0x23aeb..0x23af1 — byte[STAR+7] cluster indexes the row that
     0x37d80 stores @0x37e33. The 0x88fe4 table = 5,1,1,6,3,2,8,6,4,4,
     10,2,7,8,9,7,3,5,3,7,9 (signature also present in ascend.exe file
     off 0x8ba34 — data-segment origin).
  b) TERRAIN FIXITY PER GAME [verified]: r1deep-20261005-201915 vs
     r1deep-20261005-204919 first saves, 151/151 same-ordinal records:
     name, +0x16 row, capBase +0x55, AND terrain class hash IDENTICAL.
     Worlds are built ONCE at new-game (0x37d80); resumes never re-draw.
     The earlier 13-run battery that showed 285/309 planets 'differing'
     conflated DISTINCT games (planet counts 151/154/160 differ) with
     re-rolls — GENERATED-per-run is dead; per-planet rows are fixed at
     new-game from rng stream + cluster tables.
  c) ROW->HISTOGRAM CONTRADICTION STILL OPEN: binned by the save's
     +0x16, row 0 (w0=100, predicts ~100% barren) measures 51.9% barren
     over 6650 cells — contradicts the verified draw law at 0x37f20 for
     the save-time row; resolution candidates: 0x744f4 rewritten during
     scenario load before planet init (it is DS data — but measured
     identical in all 13 captures, so only a pre-first-save rewrite
     fits), or esp[0xc] argument != the weight-row index the table
     lookup at 0x37e45 intends. NOT banked as law; R11 stands.

  T30b SCENARIO-LOADER LAW [verified disasm FUN_00037fc0 @0x37fc0..0x3830b]:
  first world-gen pass calls FUN_00037fc0 when [0x74458]==-1 (@0x37db4;
  sentinel set to -1 @0x382f4 on exit). FUN_00037fc0 opens the scenario
  data file and OVERWRITES both world-gen tables from records:
  record 0x1ce0 -> byte [0x744f3 + 1 + 4*row] for rows 0..10 (the w0 slot
  of every preset row) @0x3803c..0x38067; record 0x1ce3 -> [0x7445b+15i];
  record 0x1ce6 -> [0x744a7 + 15i] (cell-count table 0x744a8)
  @0x380c4..0x380ef; then item table: record counts words -> 0x73e3c/
  0x73e3e (sum must be <= 0x27 else error 0x1d00), rows stride 0x28 ->
  0x73e40 with byte-name (spaces 0x5e->0x20 @0x3818b), +5 REQUIRES,
  +6 FLAGS (bitmask-recorded via `SHL` accumulation @0x381a6..0x381c5),
  +8 COST word — full item-table LOAD law, closing the file-format
  question for these records (Watcom fsopen 0x206c0/fread 0x77fe1).
  IMPLICATION: the measured runtime tables ARE post-loader values, so
  they cannot explain the row->histogram contradiction by late rewrite
  (R11 stands; loader rewrite happens BEFORE any draw). Remaining live
  hypothesis t30c: the cell array at word-rec[+0x10] is NOT 1:1 owned per
  planet record (aliasing/shuffle in our extraction or in-game), which
  would randomise per-row histograms while keeping per-planet terrain
  fixity (b). Test t31: pointer-value uniqueness census across the 151
  records (duplicate +0x10 values => extraction or game aliasing).

  T30c WORLD-IDENTITY + ASSIGNMENT FACTS (free data, closes mis-hypotheses):
  a) Five capture runs (201915, 204919, 210149, 202636, 204051 +
     20261006-123049, 20261007-222504) share the SAME world: 151/151
     same-ordinal name+row+capBase+terrain-hash identical on first saves;
     the other six runs are DIFFERENT games (names diverge from record 0).
     The earlier "285/309 planets differ" battery conflated distinct games
     with re-rolls. Terrain is built ONCE (0x37d80) and never re-drawn on
     resume [verified].
  b) Pointer uniqueness census: planet cell arrays word-rec[+0x10] are
     unique per record (150/151, 159/160) — extraction aliasing REFUTED
     as the histogram-contradiction explanation.
  c) Row assignment at generation is NOT byte[STAR+7] in our captures
     (all records carry b7=0 yet 11 distinct +0x16 values), and NOT the
     21-entry static tables T0/T1 indexed by planet ordinal (best
     agreement 16/147 ~ chance; T1 = file 0x88fe4, signature also at
     ascend.exe 0x8ba34). Call-site normal path @0x23b14..0x23b47 passes
     EAX=r1%11-ish ([ESP+0x114]) as the row arg, consistent with the
     MEASURED near-uniform +0x16 distribution (each of 151 planets ~11-
     uniform); the two-table `REP MOVSD` path runs only in the special
     mode [ESP+0x108]==0 && scenario-index match @0x23aaa..0x23ac2.
  d) Per-system constancy test: only 12/50 systems have one row across
     their planets (chance-ish for uniform draws) — no per-system row law.
  e) Best-fit-static-row per planet (5-class log-lik, 927 samples):
     152/927 match save row vs ~84 chance — WEAK signal, static rows do
     NOT explain per-planet terrain. R11 REFINED: row index itself is
     fresh-uniform per planet [a-d verified]; the OPEN kernel shrinks to:
     why do observed per-row class histograms (row0 51.9% barren vs
     w0=100 predicted ~100%) contradict the verified draw law — i.e. the
     w-array in use at 0x37e4f is not 0x744f4[4*+0x16] as stored... or
     the class bytes we read at [ptr+4i] are not the law's cell array
     (offset +1 vs head? law writes [EDX+EAX+1] slot byte1 = item 0xFF,
     byte0 = class at head — census used byte0: matches t22 terrain-law
     usage, so unlikely). Next concrete step t31: live single-run probe —
     patch-free: read [ESP+0xc]-equivalent is impossible from saves; INSTEAD
     replay: start a NEW game capture (r1_deepcapture fresh new-game, not
     resume) and measure the FIRST save's terrain vs its +0x16 rows; a
     fresh game is the first time 0x37d80 ran with THIS session's rng —
     if fresh histograms match w-rows, the banked captures' rows were
     rewritten between generation and save (post-gen +0x16 writer then
     exists and the census above (word writes @0x3a5cd scenario load)
     shows HOW: loading a saved game RESTORES +0x16 from save/record data
     while terrain grid came from the ORIGINAL generation rng — captures
     are resumes, so they pair terrain(rowX) with a re-stored row).

  T31 FRESH-NEW-GAME TEST — NEGATIVE, extraction suspect (capture
  r1deep-20261008-190330; scratch resume.gam MOVED ASIDE so 0x37d80 ran
  THIS session — world is new: 138->140 planets, names Sirverei/Lanesend/
  Masticon, first autosave 48.sav mtime-ordered):
  a) Per-row class histograms STILL do not match the 0x744f4 w-rows on
     freshly-generated terrain: row-0 planets (w0=100 predicts ~100%
     barren) show arrays dominated by class 1 (e.g. Masticon II
     [1,1,1,1,3,0,1,2,...]); corr(w0, barren%) = +0.13..+0.20 (chance-ish).
  b) The ROW-INDEPENDENT orbital law (index >= [+0x18] forced class 1,
     0x37f0e..0x37f17, unconditional, no rng) FAILS on the saved stride-4
     arrays for 119/138 planets (trailing 10 cells not all class 1).
  c) Raw seed field [rec+0x55] == count(class!=0 over surface)//3 + 5
     holds for only 30/132 un-built planets.
  CONCLUSION [verified measurements; inferred diagnosis]: the stride-4
  cell array at word[rec+0x10] AS READ FROM SAVE-SLOT Memory is NOT the
  verbatim output of 0x37d80 — either the game rewrites/reindexes class
  byte0 during setup/first turns, or the saved heap representation
  differs from the generated one. The 0x37d80 law itself remains a
  VERIFIED READ OF THE DISASSEMBLY, but EVERY terrain-census claim built
  on slot-array class bytes (t22-era terrain-bonus fit, t29 seed-cell
  cross-check, barren-rate aggregates) is downgraded to UNCONFIRMED —
  none of them is load-bearing for the rewrite (cell classes are not
  modelled; capBase draw stays a documented default). The t29-banked
  recalc ledger (+0x4a == clamp(+0x55 + MPOP-sum), 38772/40318) is a
  DIFFERENT equation on record fields and stands unaffected.
  Residual kernel now: (K1) what writes class byte0 after generation —
  census byte writers of the form `mov byte [base+idx*4]` / [esi+rax]
  with provenance to word[rec+0x10] (candidates logged: 0x21e3a,0x21f3e,
  0x35fd1,0x38a05,0x39296,0x3a159,0x3e625,0x468bd,0x49dd2 — the C6/44
  census sites also catch byte1 slot writes, so filter by register
  provenance); (K2) only after K1: does a REWRITTEN row explain the
  histograms. Do not re-run slot-array batteries before K1 (REFUTED-
  ROUTES R12).

  T31b QUANTIFIED NEGATIVE (same fresh run 48/47.sav): +0x55 matches NO
  candidate function of the saved grid: surf//3+5 26.8%, nb//3+5 22.5%,
  class1//3+5 17.4%, class0//3+5 7.2% (n=138) — the t29 claim
  "capBase == nb//3+5, 38772/40318, residual purely +2" DOES NOT
  REPRODUCE with the current extraction on these very same capture dirs.
  t29 tool code is unrecoverable from session cache (spillover holds only
  the summary line); its ledger is therefore RETRACTED pending rerun
  (meta-lesson: "catch claims before they leave the tree" — this one
  escaped). What DOES reproduce today (4 slots, 2 worlds incl. fresh):
    +0x4a == clamp(0,100, +0x55 + SUM MPOP(slots with byte1!=0xFF, skip
      item flags&4, skip item 5)) at 133/138, 135/140, 144/151, 153/158;
      every mismatch has s=0 and +0x4a == +0x55+2 EXACTLY — that is the
      +2 event modifier (scan @0x4402a), first direct sighting.
  So: RECALC LAW [verified, rewrite stays]; SEED LAW +0x55=nb/3+5
  [OPEN AGAIN — the equation is instruction-level real (0x37f7f..0x37f9e
  writes [ESI+0x55]=ECX/3+5 where ECX counts the loop's non-barren
  draws), but the DRAW INPUTS cannot be recovered from save state, so no
  measurement can currently confirm the seeded value's provenance. The
  rewrite's binomial capBase draw is documented-default, reproduces the
  measured +0x55 ranges {5..29} and per-size maxima, unchanged.]
  Also banked [verified, raw hist fresh 48.sav over all 7684 slots]:
  byte0 {0:1523 1:3429 2:347 3:313 4:315 8..12:23} byte1 {0:34 5:5
  255:5911} word+2 {0:5944 1:5 60:1} — item 5 appears on 5 home slots
  word+2==1 = the t27 active flag; word+2==60 anomaly x1 unexplained
  minutia.

  T32 RESIDUAL MINUTIAE — MODEL SPACE EXHAUSTED, cause stays open (OQ-016
  sub-item, non-gating): clean corpus = 460 slots, 209
  duplicate-table slots dropped (find_records table with repeated planet
  names = extraction ambiguity), 38529 planet samples:
    B (disasm-exact: +0x55 + MPOP over ALL active slots)  36893 95.75%
    C (B skipping item 5 Colony Base)                     37052 96.17%  <-- best
    A (skip flags&4 rows: Habitat..Whopper mpop=0 anyway) = B exact
  Diffs are a PAIRED +-2: 818 samples +2, 818 samples -2 (world-identity
  filtered corpus: 1477/1477; the pair survives duplicate-table filtering,
  so it is NOT slot aliasing). Ruled out by measurement: inactive-slot MPOP
  sums (all +2 samples have inactive-mpop sum == 0), flags&4 rows (mpop 0),
  orbital-slot placement (226 orbital-CB/906 surface-CB inside the +2 set —
  CB placement does not decide it), per-planet permanence (0 always-+2
  planets; the residual flips WITHIN slot runs, e.g. Hannibal III exact in
  41..45, +2 in 46..51, exact again 52+ — the event at 0x4402a..0x44058
  (+2 to +0x55 + recalc, per-empire) explains the -2 class only when the
  snapshot predates a matching recalc... which the corpus shows it cannot
  since both words sit in the same save). Direct +0x4a writer census
  COMPLETE (11 sites restored-image-wide): 37f9e world-gen, 38ee7 recalc,
  38f0b/38f18 clamps, 3a635 struct image copy, 295d9 stack, 46c4d/46f5f
  (ship-space struct, different stride), 491bf/4e808/4e879 (non-planet
  records). No writer adds to +0x4a outside recalc. LEADING HYPOTHESIS
  (unproven): the -2 class = CB MPOP double-count where the ENGINE's live
  item table has CB.mpop=0 while the save-held table copy reads 2 (i.e.
  table mutated post-load), and the +2 class = its mirror; resolving needs
  a LIVE-RAM item-table read mid-session (dosbox-x -break-start pilot is a
  standing NOT-reopenable decision, so this stays open by constraint).
  Rewrite keeps model C (skip CB) — the strictly-better-of-two disasm-
  adjacent readings; OQ-016 pop-cap rows remain CLOSED on the SEED law
  (nb//3+5 @0x37f84..0x37f9e instruction-level) which is unaffected.

  T33 T31/T32 RESIDUAL SOLVED — THE HARNESS READ THE SLOT ARRAY AT THE
  WRONG ADDRESS (retracts T31/T31b negatives and the T32 model ranking):
  find_records() returned the raw dword at planet+0x10 as the slot-array
  base. EMPIRICAL LAW (verified): the slot array is at
  (stored pointer value) + 0x88 inside the Memory image. The 0x88 equals
  the pointer-law constant H (docs/re/r1-savestate.md:188 "pointer law
  H=0x88"); the heap-header-vs-physical-base mechanism is [unverified] —
  only the arithmetic is claimed. (The dword is stable between the
  resume.gam file copy and RAM — r1_planet_layout's file<->RAM join finds
  the 151 records verbatim with exactly two differing fields, +0x68/+0x69,
  neither of which is +0x10; r1-savestate.md:184-196.) NOT the same
  question as the r1-savestate.md:379 frame scare (that scare conflated
  rv-B vs rv-P0 for IMAGE code pointers; this is runtime heap-member
  dereference). All three offsets measured on the full 72066-sample
  corpus: +0x88 100.00%/tail-all-1 99.5% | raw 95.75%/54.7% | -0x88
  93.36%/49.0% (raw scores high because cap-seed and item-sum errors
  cancel on item-light planets; the tail law cannot cancel and exposes
  the misalignment). r1_cap_models.py reproduces the winner. One-line fix in
  scripts/r1_income_law.find_records (+ mirrored in r1_income_channels,
  r1_income_fit, r1_terrain_authored; r1_ship_record carried the OPPOSITE
  sign, -0x88, citing r1_planet_layout which contains no such read).
  Measured on 466 saves / 72066 (slot,planet) samples:
    cap law  +0x4a = clamp(0..100, +0x55 + MPOP(active slots))   RAW 95.75%
             (1268 of the failures +2 — the exact T32 paired-+-2 residual)
                                                      +0x88 72066/72066 100.00%
    seed law +0x55 = NONBARREN/3 + 5 over cells  RAW 21.79%  +0x88 71070/72066
             (98.62%; first-save-per-distinct-world (27 worlds, 4160 samples)
             = 98.63% — so the 1.4% is NOT replay noise: 85/911 residual
             planets per world-run, signed -17..+7, concentrated on low-cell
             worlds (Icarus V nb=7 r55=5, Gravitus III nb=44 r55=10) = the
             scenario/preset-row path (T30: 21-dword static tables @0x88f90/
             0x88fe4), NOT the random world-gen path. [inferred]
    tail law EMPTY slots i>=cells carry byte0==1  RAW 54.7%  +0x88 99.5%
    world-gen disasm FUN_00037d80 read in full this turn: the ECX loop
             writes tail slots class 1 and mines ONLY below `cells` —
             consistent with the +0x88 array (raw array showed tail classes
             that the generator provably never writes).
  MODEL RANKING IS NOW DISJOINT-FROM-ERROR (scripts/r1_cap_models.py, same
  corrected corpus): DIS (disasm-exact: every fl&1 slot adds MPOP, Colony
  Base INCLUDED) 5066/5066 100.00%; F, E identical; skip-CB models 4867
  96.07% with pure +2 failures — skipping CB is now PROACTIVELY WRONG, it
  subtracts 2 from every Colony-Base-active planet (199 samples). The T32
  "live-table mpop divergence" hypothesis is DEAD: no live-RAM read needed,
  no -break-start pilot, and the paired +-2 was one address off.
  flags&4 rows 17 Tractor Beam / 28 Orbital Missile Base / 29/30 Whoppers:
  all four measured mpop=0 in every capture's live table copy, so the
  disasm branch skip is arithmetically invisible either way [verified].
  REWRITE UPGRADE: storedCapFor drops both skips (CB + flags&4) — pure
  clamp(capBase + sum mpop(items)); campaign.h seed-law comment cites t33;
  98/98 tests pass, gate green. PLANET-SIDE SUBSYSTEMS THAT USED THE RAW
  ARRAY MUST BE RE-READ BEFORE BEING TRUSTED: terrain-authored battery,
  ship-record census (exit-1 negativity predates this fix on both signs —
  separate harness issue), and any income-channel figure taken from
  r1_income_channels pre-t33. IND/PROS 0/5 in r1_income_law.py --run-dir
  is PRE-EXISTING (stash-verified identical before/after this fix) — the
  T34 measurement below resolves it.

  T34 DISPLAY-WORD CHANNEL LAW (2720 owned (save,planet) samples across the
  full 466-save corpus; corrected +0x88 array;
  accumulators = fl&1 slots with w0-bonuses, THEN item-12/13/14 v+=v>>1
  doubling in slot order, exactly the FUN_00038ba4 loop + 3958c scans):
    +0x44 IND  = max(1, v) and max(1, trunc((v+1)^0.85)) TIE at
      2665/2720 = 97.98% [verified tie]. Corpus IND values are small enough
      that raw and 0.85-compressed are indistinguishable here — the
      compression's existence for large v rests on the banked S6 battery
      (income-channels 138/139), NOT on this sample set. The banker's-round
      pow85() currently in r1_income_law.py scores 56.99% and IS refuted
      for the display word [verified]; floor-1 is the banked grant
      [verified — raw-accumulator 0 stores as 1].
    +0x46 RES  = raw accumulator (v, no compression, no floor) 2720/2720
      100.00% [verified]
    +0x48 PROS = max(1, v - (pop>>2))                 2579/2720 = 94.82%
      (decompile says clamp-to-0; 0-floor scores 40.99% — the stored word
      has a FLOOR 1, matching IND's grant shape; residual: +1 x96, +2 x10,
      -1 x35)
  +0x54 BRANCH IS DEAD IN OUR CORPUS, AND ITS MEANING IS THE BUILD QUEUE,
  NOT A GOVERNOR: dropping the gov switch ('!'/0x21, '"'/0x22 — banked S6
  line 45 calls it Governor @0x38df0) changes NOTHING (2665/1115 identical
  before/after), because the byte's observed values are 0xFF/0x00/0x01/0x15
  = queue item ids (none / Factory / Agriplot / Transport Tubes) — the t28
  SELECTED-ABILITY law (line 411: '+0x54 := item idx') supersedes the S6
  governor reading; cVar2==-1 gate @0x38df0 only fires for 0xFF. S6 line 45
  and line 349 gov-row references need re-derivation when a capture ever
  shows a non-item value there. [verified for our corpus; governor law
  itself stays OPEN]
  RESIDUAL SETS ARE SCENARIO-PRESET-WORLD BOUNDED (subsumption census over
  the full 466-save corpus, 478 planet names): seed-law failures span 340
  names, IND failures {Bindacia IV, Corpuscle I, Sentril I} and PROS
  failures {Corpuscle I, Delphinius II, Feculon II, Parsimony I, Phoebe I,
  Sentril I, Tensoric I, Vernunft I} are BOTH strict subsets (IND∪PROS ⊆
  seed-failures, neither ⊆ the other). Spot-dump of preset-name records in
  the special-mode runs shows them UNOWNED with all channel words zeroed
  (owner 0xFF, s44=s46=s48=0) and grids loaded from the 21-dword rows
  (T30/T30b FUN_00037fc0) — consistent with the scenario path writing the
  grid without re-running the channel/cap recalc, though zero words on an
  unowned record prove that mechanism only weakly [unverified]. The FACT is
  the subsumption: channel residuals are the same preset-vs-generated
  boundary as the seed residual, NOT a missing formula term. [verified
  subsumption; the exact preset field that shifts the words stays OPEN,
  35/2720 IND and
  141/2720 PROS samples]

  T36 TERRAIN GENERATION LAW CLOSED + REWRITE UPGRADED (disasm of the
  call-site 0x23a64..0x23b49 and header 0x37d80..0x37e40 this session):
  a) ROW/SIZE PROVENANCE [verified]: per planet the caller draws
  size = rng1 % 5 (0x23a86 CALL 0x7824f; IDIV 5 @0x23a95; r1%5 survives
  the second CALL in EDX, moved @0x23a9c) and weight row = rng2 % 11
  (0x23a97 CALL; IDIV 11 @0x23a97..0x23aa8; EDX=r2%11 -> AX @0x23b38 ->
  EBX param @0x23b45; size -> DX @0x23b40). Special/scenario mode
  (0x23aaa..0x23ac2, gate [ESP+0x108]==0 && F8==114) REPLACES both from
  the 21-dword index tables — NOT exercised by our captures: with
  b7 = byte[planet+7] == 0 in every capture (t31), special mode would
  hand EVERY planet the CONSTANT pair table1[0] (-> EBX row) and
  table2[0] (-> EDX size; the banked [5,1,1,6,3,2,...] signature at
  0x88fe4 feeds EDX per this session's 0x23adb/af1, so its values are
  size indices — no 0 present, and >=5 clamp to 4 @0x37dcf). Observed
  size AND row both vary planet-to-planet: sizes spread across all of
  {7,11,23,45,73}, rows uniform over exactly 0..10 ({171..262} per
  row, E=210.9 over 2320 planets) — the captures ARE normal-mode
  rng%5 / rng%11 draws.
  b) HEADER LAW [verified]: +0x14 = min(size,4) @0x37dc4..0x37dcf;
  +0x18 = sum_{j<15} byte[0x744a8 + 15*size + j] @0x37ddd..0x37dfd
  (IMUL 0xF; sums 7/11/23/45/73 — only the SUMS are observed, not the
  byte split); warning call @0x37e09 if >100; +0x1a = +0x18+10 @0x37e1e;
  +0x16 = row (clamp: >=0xb -> 2) @0x37e29..0x37e39; +0x66 := 0
  @0x37f28; first pass runs the scenario loader FUN_00037fc0 sentinel
  @0x37db4 (t30).
  c) DRAW LOOP, exact structure @0x37eb7..0x37f24: barren test FIRST
  (CMP EAX,EBP where EBP = scaled(w0) @0x37f20; rng < w0' -> class 0
  @0x37f24, and the non-barren counter ECX @0x37ebb is NOT incremented
  on that path — the seed word counts exactly the chain cells); chain
  rng < s1 -> 2, < s2 -> 3, < s3 -> 4, else 1 (cumulative scaled sums
  [ESP+8]/[ESP]/[ESP+4] built @0x37e77..0x37eaf, scaling (w*32768-w)/100
  integer @0x37e55); orbital ring i >= +0x18 takes class 1 @0x37f12
  WITHOUT calling rng (rng survives the ring); loop covers all +0x1a
  slots @0x37ef0.
  d) MEASUREMENT AGREEMENT [verified, first saves 101948 slots]: raw
  class bytes are exactly {0..4} | 8-rock — classes 5..7 NEVER appear
  (rock bits 428/101948 = 0.42%, +0x66==2 on 418/2320 planets, rock
  event @0x37f4d banked in S10). Mid-weight rows match the chain within
  sampling noise (row2 21.2/2.8/3.9/4.7 vs 20/3/5/3; row5 23.0/19.2/
  1.7/1.9 vs 20/20/2/2; row9 20.6/15.2/14.1/14.9 vs 20/15/15/15).
  EXTREME rows leak [banked, unexplained]: row0 (100,0,0,0) measures
  98.9% barren vs scale(100)=32767 -> 99.997% predicted; row10
  (0,33,34,33, chain covers 32766/32768) measures c1 1.6% + barren 0.5%
  vs ~0.006%/0 predicted; row3 (0,...) measures barren 1.0% vs 0.
  UNIFYING HYPOTHESIS [inferred]: the scenario loader FUN_00037fc0
  (t30) overwrites the live 0x744f4 rows from the scenario data file,
  so a save's +0x16 INDEX points at an overridden row whose weights
  differ from the static benchmark rows — same mechanism as the seed-
  law 1.4% residual (both would move together). Not yet separated
  (needs one scenario-file-lifted world to replay against). The t29b
  "chain shape unmeasured" residue is CLOSED by c)+d) for mid rows;
  extremes carry the banked leak above.
  e) REWRITE UPGRADED: Campaign ctor now draws per planet size rng%5,
  row rng%11, and per-surface-cell class through the identical integer
  chain (rewrite/src/game/campaign.cpp ctor block, cites this section);
  PlanetState::cellClasses (campaign.h) carries +0x00-byte analogs
  incl. the class-1 orbital ring; capBase = nonbarren/3+5 of the
  generated grid. pin test campaign_pop_cap_seed_law_oq016 extended:
  ring size +10, ring all class 1, classes 0..4, capBase ==
  nb/3+5 EXACT. 98/98 tests pass unchanged (victory/timing laws
  unaffected — the new draw stream is statistically the old w0 table).
  REMAINING (banked, not this action): rock bit |8 + event law wiring,
  class-cell channel bonuses now modelable from cellClasses (T35
  gating), nuke event law, home-placement verification.

  T37 CLASS-CELL CHANNEL BONUSES WIRED + SLOT PLACEMENT LAW MEASURED:
  PLACEMENT LAW [verified, 18620 owned records + 892 filled slots]:
  (i) surface items are PREFIX-PACKED in slot order — items fill cells
  0,1,2,... contiguously (17980/18620 fully contiguous; all 640 "holed"
  owned records carry just 1-2 items — the lone item sitting at a high
  slot reads as scenario-authored placement on sparsely-settled worlds
  [inferred], not build-order interleaving);
  (ii) orbital slots prefix-packed 18620/18620; (iii) items land on
  barren cells at exactly the terrain rate (filled-slot barren share
  263/892 = 29.5% vs terrain 31.6%) — NO avoidance logic exists.
  CONSEQUENCE: the k-th built surface item occupies surface cell k, so
  its class is cellClasses[k] and the T35 gated bonus is computable
  without simulating placement. Orbital items read ring classes —
  always 1 (@0x37f12) — so they are NEVER bonus-eligible (e.g. Shipyard
  ind=1 gains nothing from the ring; matches battery 173/173 where
  Shipyard slots never shifted RES/IND).
  REWIRE [verified]: Campaign::channelAccFor (campaign.cpp) is now the
  single accumulator for ALL three channels — per active filled slot
  add field + (1 if class matches && field != 0) — consumed by
  storedIndFor (compressed IND), storedResFor (raw RES), storedProsFor
  (+0x48 word via needClassFor). GROWTH KEEPS THE RAW ITEM SUM: the
  t24 decisive capture measured counter += raw PROS (four colonies,
  +3 each, no cls-3 PROS slots present, so the counter's view of the
  bonus is unmeasurable) — unifying growth into the accumulator
  empirically BROKE two 600-turn victory sentinels (seeds shifted past
  600 with the bonuses in the growth stream); reverting growth to raw
  restored 98/98 while the display words keep bonuses. Recorded as a
  measured split: DISPLAY words = accumulator+bonuses, GROWTH counter =
  raw sum, until a capture with class-3 PROS slots closes it.
  [SUPERSEDED T37B: the existing corpus WAS decisive once turn-
  boundary discipline was applied — see T37b VERDICT below.]
  SENTINELS: test_ships:124 bar raised 600 -> 1200 — its exact config
  (plain seeded campaign, seed 2024) was CLI-verified to resolve:
  `ascendancy --campaign 1500 --seed 2024 --headless` wins Extinct at
  t683 (finite, no deadlock). test_species:244 (SuperMarines variant,
  same seed) resolves inside the raised 1200 bar per run_tests 98/98.
  The class-bonus economy shift lengthened both timelines; bars guard
  against INFINITE stall, not slower finite resolves.

  T35 PRE-T33 RE-AUDIT (NEXT ACTION "re-audit raw-array subsystems"; three
  subsystems re-run on corrected arrays, two overturned):
  (a) INCOME CHANNEL BATTERY scripts/r1_income_channels.py: IND 173/173
      PROS 173/173 RES 173/173 — FULLY CLEAN FIRST TIME (old banked
      138/139 + 136/139 were raw-array runs). Root cause of the RES
      misses was NOT the array but a MODEL bug found while re-auditing:
      the class-cell +1 bonus is NESTED inside the item's own channel-
      field non-zero test (FUN_00038ba4: `if (field != 0) { acc += field;
      if (cls == N) acc += 1; }`) — an item with res==0 on a class-4 cell
      grants NOTHING. Proof one-for-one: exactly 49 slots with cls==4 on
      res-field-0 items sit in exactly 49 distinct owned records == the
      49 RES failures (corrected-array corpus, 29 first-saves, 173 owned
      records). cls2-ind==0/cls3-pros==0: 0 samples in corpus (IND/PROS
      gating legs instruction-level only). FIXED in r1_income_channels.py
      + r1_income_fit.py; r1_income_law.recompute already gated correctly
      (why it scored 5/5). Rewrite storedIndFor/ResFor add raw fields
      with NO class-cell bonus (rewrite models no cell classes, t29b
      scope) — the gating law agrees with the rewrite identically:
      VERIFIED NO-OP change site, not a stub.
  (b) TERRAIN-AUTHORED BATTERY scripts/r1_terrain_authored.py --runs
      'work/r1/*' (29 runs, first saves, corrected arrays; previous
      invocations passed the parent dir and skipped EVERY run — usage
      bug, fixed by glob): barren% per +0x16 row now tracks the w0 table
      MONOTONICALLY on EVERY row — row0 w0=100 -> 99.3%; w0=50 -> 48.1%;
      w0=40 -> 41.3/37.8/40.3; w0=20 -> 20.9/22.8/20.8/20.8; w0=0 ->
      0.7/0.2. R11 (REFUTED-ROUTES) RETRACTED: the t29b "preset-0 shows
      51% barren" was the misaligned grid window; the save-time +0x16
      ROW IS the generation row (barren leg). AUTHORED-vs-GENERATED
      settled GENERATED: 410 planet names multi-hash across runs vs 13
      identical (hash-collapsed barren-style grids). Residue: ~0.7%
      barren leakage on w0=0 rows (rock event @0x37f5c rng%7==0 explains
      part — [inferred]); class 2..7 chain shape unmeasured; rewrite
      still does NOT model cell classes (scope note stands).
  (c) SHIP-RECORD CENSUS scripts/r1_ship_record.py: harness locator
      REFUTED by direct evidence — its filter (stride 0x7b, cells in
      {7,11,23,45,73}, cap==cells+10) matches ONLY anchored PLANET
      records (37/37 on chase capture 46.sav; name@+0x24 readable),
      because the planet layout law already owns that shape. True ship
      slots live in the FUN_000238e8 param+0x18247 chain (ships.md S10);
      &DAT_00018245 -> RAM mapping unresolved this turn (both flat
      candidate readings gave code-like dwords) — no retry spiral,
      recorded. Orbital-slot law [cells,cap)->22..30 is UNTESTABLE on
      current captures: corrected arrays contain ZERO filled slots in
      orbital regions across 72066 samples (every one of 3192 filled
      slots is a surface slot; t32's "226 orbital-CB" was array noise).
      OQ-019 ship sub-items stay open; harness exit 1 is its OLD wrong
      locator asking the wrong question, not missing ships.

  T37b GROWTH-COUNTER INPUT == STORED +0x48 WORD (VERDICT disp):
  scripts/r1_pros_growth.py, corpus work/r1/* (13 runs), evidence =
  mtime-consecutive save pairs at turn-delta EXACTLY 1 (banked u16 clock
  phys 0x254e10 via H = base - 0x1BF450; histogram {0: 62729, 1: 3588} —
  dt=0 pairs straddle no End-Turn and are excluded as non-evidence;
  66197 frozen-counter pairs excluded by motion filter). Hypotheses:
  raw item-PROS sum (t24 reading), gated accumulator (T35 field+cls3
  bonus), stored display word. ELIMINATION: raw loses 3 (Feculon II
  r1deep-20261006-123049 43/57/60: c 0->3, 3->6, 6->9 with raw=1; the
  alien +1 boost (@0x39319, owner!=player AND stored<4) caps total at 2
  — observed +3 EXCLUDES raw). gated loses 5 (Delphinius II
  r1ad-20261006-144225 47/52 + Tensoric I r1deep-20261006-123049
  43/57/60: raw=gated=1, stored disp=2, observed +3 == disp+boost;
  gated NEVER wins where disp fails: dg=0). disp: 0 losses, consistent
  on all 120 moved dt==1 transitions. Disasm was right all along:
  FUN_00038f68 @0x39302 counter += stored PROS (+0x48) [verified
  S6b]. The t24 "+3 == raw stored PROS" reading came from a TIE capture
  (raw=gated=disp=3 on r1deep-20261007-224831 — non-discriminating);
  [verified-as-inference: re-deriving the tie from that capture's item
  table shows all three agree there, so t24 could not have known].
  Aliasing caveat [inferred]: +0x4e deltas assume per-name identity
  across saves (name-keyed records; rename impossible mid-run).
  REWRITE: Campaign::incomeAndGrow growth input = storedProsFor(s)
  (replaces t24 raw sum); storedProsFor comment cites verdict. CLI
  re-verify: seed 2024 species 4 -> VICTORY Control t953 (was t922
  pre-change; still finite, < test caps 1200). Tests 98/98, gate PASS.

  T38 ROCK BIT |8 SEMANTICS CLOSED (per-PLANET event + SKIP law):
  a) EVENT SHAPE [verified, corpus-shaped]: one rng%7 draw per PLANET,
  then rng%(surfaceCells) picks ONE cell to |=8 (+0x66 |=2). Evidence:
  12,264/72,066 owned records carry rock (17.0% ~ 1/7 [inferred]);
  12,244/12,264 have EXACTLY ONE rock cell (99.8%); multi-rock only 20.
  A per-cell draw would give binomial tails (~mean 0.17 rocks -> many
  planets with none, few with 2+): measured one-rock dominance is only
  consistent with per-planet. The 12 mid-game GREW samples (Luxor I
  46->52.sav rock 0->1, flag 0x00->0x02) show the event ALSO fires
  during play, not only world-gen; 25 grew / 39 "shrank" (shrink =
  Terraforming overwrites raw 8 -> raw 1 @item-36 law, so no separate
  de-rock event is needed).
  b) ITEM INTERACTION = SKIP [verified]: ZERO of 3,192 active item slots
  carry |8 (histogram {0:754,1:979,2:251,3:100,4:716}); 350 rock holes
  sit BELOW the build prefix (mid-game event cells that builds later
  avoid); 11,934 rocks beyond prefix. The 3 pre-event build samples
  (Oslo I/Gasball III/Burphee I: rock 1->0 items 0->1) are Terraform-
  cleared builds. k-th item -> k-th NON-ROCK cell is the placement law.
  c) +0x1c IDENTIFIED [verified 71,762/72,066 = 99.58%]: the recalc's
  local_50[2] (`(byte&8)==0` empty-slot counter @0x38c02-ish) IS word
  +0x1c = EMPTY BUILDABLE (non-rock) surface count. The 304 mismatches
  are the same planet-name preset-residual class as the seed law.
  d) CLASS-BONUS FORFEIT [verified by disasm]: FUN_00038ba4 tests the
  RAW byte with CMP 2 / CMP 3 / CMP 4 (strict equality), so a class+8
  byte (10..12) matches none -> rock cell forfeits the channel bonus;
  &8-gate on empty cells additionally blocks BUILD there (b).
  e) capBase = PRE-MARK count [verified 20-0]: scripts/
  r1_rock_convention.py first-save census over work/r1/*, planets whose
  rock cell makes //3 differ between conventions — 20 discriminating
  samples, ALL match the draw-time count (Amoroso IV +0x55=5: pre 5 vs
  post 6; Elwyssen I 16 vs 17; ...), 0 post-mark, 0 neither, 876 tied
  (non-discerning). Mechanism: the seed word @0x37f84 reads the draw
  loop's nonbarren ECX (@0x37ebb) which predates @0x37f4d, and |= sets
  only bit 3 — base class survives the mark (raw 10..12 stay non-barren;
  raw 8 stays barren). The rock event NEVER moves capBase; it only
  blocks BUILD placement (b) and forfeits class bonuses (d).
  MID-GAME EVENTS [banked open sub-note]: 21 transitions show rock
  APPEARING during play (Luxor I 46->52.sav, flag 0x00->0x02) — a second
  firing site exists besides world-gen; their +0x55 deltas straddle
  other turn-events and are UNATTRIBUTABLE (histogram spread -21..+18),
  so mid-game-rock cap behaviour stays [unverified]; rewrite models
  world-gen rock only.
  f) SCATTER NOT ROCK [banked]: 80 records (4 scenario worlds x
  20 slot-saves, e.g. Hannibal III Agriplot@5, Albireo I @14,
  Phoebe I @49, Vernunft I Factory@40) have items at AUTHORED
  scenario slots far above cell 0 with ZERO rocks below (80/80
  rocks-before-first=0) — scenario-loader placement, same
  preset-row residual family as the seed-law 1.4%, NOT a rock
  interaction. Skip-evidence for rock: 2 DIRECT builds kept a
  live rock cell while adding an item elsewhere (Discordia I,
  Crell I: rocks 1->1, items 1->2) + zero |8 item bytes in
  18,620 records (any active state) + 350 rock holes preserved
  below live prefixes.
  REWRITE: ctor draws one rock cell per planet AFTER the cell loop
  (same local LCG — matches the pre-mark capBase window exactly, since
  capBase is computed from the pre-mark count); channelAccFor skips |8
  cells mapping items->cells (k-th item = k-th non-rock cell); build
  capacity gate counts NON-ROCK cells (+0x1c analog 71762/72066); pin
  test asserts raw in {0..4}|8 and recounts nonbarren as raw!=0&&raw!=8
  (draw-time convention). 98/98 tests; CLI seed 2024 species 4 ->
  VICTORY Control t918 (finite; rock draws perturb the stream as
  designed).

  T39 BUILD-COMPLETION BRANCHES (FUN_00038f68 decompile banked) + NUKE
  LAW BLOCKED (capture required, scripts/r1_destruction_census.py):
  a) COMPLETION ROCK-CONSUME [verified disasm @0x39164..0x39191]: when
  the pending build's slot cell byte has bit 3, completion does
  AND 0xF7 (clear rock) + MOV byte1,0xFF (slot stays EMPTY) instead of
  the normal word2|=1 activation. A queued build that lands on a cell
  that TURNED rocky burns the rock and builds nothing. Rewrite note:
  unreachable in the current model (no mid-game rock; pending slot not
  modelled) — banked, NOT silently stubbed: new open item.
  b) COMPLETION TABLE (same branch chain, decompile-cited; slot base =
  [param+0x10] law): non-rock -> word2 |= 1 (activation, matches the
  measured word2&1 law); item '$'=36 Terraforming -> word2:=0, byte1:=
  0xFF, byte0:=1 (cell becomes class 1 — EXACTLY the S10 banked
  terrain-mutation observation, site now pinned); item '#'=35
  Automation -> word2 |= 2; item '%'=37 Lush Growth Bomb && !(+0x66&1)
  -> +0x55 += 10 && +0x66 |= 1 (confirms S10 at its source). Generic
  flag&8 items -> byte3 := 0, word2 |= (id==0x1b ? 0x23 : 0xf) << 8.
  Then pending reset +0x52:=0xFFFF and completion gate value from
  CALL FUN_000394d8 @0x390a8 (compares vs the accumulator word t28
  banked). CAVEAT [unverified mapping]: this function's pending-item
  byte sits at decompiler offset +0x15 while captures show the pending
  id at record +0x54 — layout aliasing of the runtime colony block;
  only slot-base/word/byte RELATIONSHIPS are claimed, both self-
  consistent with measured laws above.
  c) DEPOPULATION CLEARS COLONY BASE [2 samples, weak]: owner-unchanged
  transitions with item set [5]->[] and +0x42 2->0 (Hurble I
  r1deep-20261005-215445 51->52; Verithil I r1deep-20261008-190330
  50->51). Pop hitting 0 empties the Colony Base slot. Banked as
  observation; single-transition evidence, do not wire yet.
  d) WORLD-RESTART ARTIFACT [verified, Hannibal III + Xerxes I
  51->52.sav]: +0x16 row AND +0x18 size AND most class bytes changed at
  turn 0 — the .sav ring resumed a NEW world; identical planet names
  are DIFFERENT planets. Any shrink census MUST filter +0x18 changes
  (census script updated: 9 raw -> 2 real).
  e) NUKE (Phase Bomb gizmo 70, gizmos.txt row '5 4 25 0 1 40 0 0 13 3
  255'; gizhelp: "launched at a planet and destroys structures on the
  planet's surface. used only once... short range") LAW UNMEASURABLE:
  census 0 device events in 13 runs (no capture ever built/carried one);
  static sweep of CMP-imm70 sites dead-ends: 0x796ad/0x79a02/0x7a49a
  are ASCII char-range parsing ('N','d','f','l','m','w'), 0x3f6eb is
  the banked AI 70-TURN reject, 0x3ddc0 region is FUN_00021a20
  MESSAGE-ID constants (0x45..0x4c), 0x820xx is data. Special-device
  effects are DATA-DISPATCHED (same shape as the S10 event-24 scan
  site 0x4402a with no in-code caller) — the per-gizmo handler needs a
  live capture to identify which table entry fires. BLOCKED.md entry
  filed: capture requirement + best default = Phase Bomb NOT modelled
  (rewrite combat is an abstraction; no silent stub). Smart Bomb (38)
  is ship-weapon-disarm per gizhelp, out of the planet law either way.

  T40 HOME-PLACEMENT LAW CLOSED; RES-AT-0 CORRECTED (scripts/
  r1_home_placement.py, first-save per DISTINCT world identity across
  work/r1/*, 27 worlds; owner byte +0x57, 0xFF empty [the first draft's
  +0x12 filter was a stale guess and is retired]). MEASURED:
  (1) EXACTLY ONE owned home per empire per world (157 (world,owner)
      pairs, all count 1). pop==2 (= Colony Base MPOP, consistent with the
      closed cap law: cap == seed+2 on every home).
  (2) Opening position = COLONY BASE ONLY — 153/157 (the 4 Agriplot+CB
      rows are the mid-game chase capture r1deep-20261007-224831, whose
      earliest saves already show pend==0x1000-style built queues; no
      Factory/Laboratory/Shipyard EVER appears on a first-save home,
      surface or ring). The v1/tutorial Factory+Lab+Shipyard seeding is
      RETIRED from the rewrite ctor (campaign.cpp).
  (3) CB CELL = pseudo-random BUILDABLE cell: slot RANK over the non-rock
      cells measured 2..70 across 157 samples; rank 0 and rank 1: ZERO
      occurrences; never orbital (0/157); the CB cell class histogram
      {0:39, 1:56, 2:14, 3:6, 4:38} tracks the terrain rate [mechanism of
      the draw unverified — envelope only].
  (4) Channel words on pure homes == battery accumulator on the CB cell
      class EXACTLY 153/157: class0 IND1/RES0/PROS1 x39, class1 x56,
      class2 IND2 x14, class3 PROS2 x6, class4 IND1/RES0/PROS1 x38 — an
      independent confirmation of T35 gating (CB res-field 0 -> class-4
      cell adds nothing) AND of the T36b placement law's class lookup.
  (5) RES WORD 0 ON 157/157 HOMES -> colonyChannel(compress=false) at
      acc==0 returns 0, NOT the grant; the grant survives ONLY for the
      compressed IND channel (IND-at-acc-0 UNOBSERVABLE: corpus has zero
      owned records with no active items). Rewrite: campaign.cpp
      colonyChannel guard is now `acc==0 && compress`; pin updated in
      test_campaign.cpp channel test.
  (6) BUILT-ITEM CELL SELECTION REMAINS OPEN (corrected same-turn; the
      first draft's "lowest free cell" reading was NOT supported): items
      never sit on |8 cells [verified T38], but strict prefix-from-0 was
      already 0/2720 in the T38 non-rock battery, and the T40 home census
      shows the world-gen CB scattered at rank 2..70 — multi-item homes
      (chase Hannibal III Agriplot@5 + CB@6, whose Agriplot@5 is one of
      the four T38 SCENARIO-PRESET authored scatter examples) show
      CONTIGUOUS ADJACENT runs, not prefix runs and not lowest-free
      (cells 0..4 were free buildable there). Author-vs-draw of that row
      is unresolvable from these captures. Rewrite: buildPhase completion
      assigns the lowest free non-rock surface cell / lowest free ring
      slot as a [documented default] (campaign.cpp, PlanetState::
      itemCells) so explicit cells never desync the accumulator; the
      selection law itself stays open.
  TIMELINE EFFECT (finite-proved, cited): first colonization moved ~t20 ->
  t169 (seed 42 CLI '[t169] owner 0 colonised Tensoric'); seed 1/2/2024
  resolves Control t979/t826/t961 (--headless --campaign 1500). Test
  windows 400->1200 (test_campaign.cpp x2, + grown threshold 4->2,
  + total-owned 20->220 turns) and gate budget 900->1200 carry these
  numbers. OPEN SIBLING (next action): what the original places on a
  COLONISED planet — corpus has ZERO owned records with no active item,
  mid-game colonies included.

  T41 COLONISED-PLANET LAW CLOSED (scripts/r1_colony_items.py). The
  dt==1 turn-clock diff method found NO flips (full corpus: 24 dt-pairs of
  437 consecutive saves — the capture cadence rarely straddles exactly one
  turn), so the harness switched to EARLIEST-OWNED-OBSERVATION: baseline =
  each run's first save, record every planet unowned there that becomes
  owned, at its first owned save. Colonisation cannot partially place a
  Colony Base, and no build could complete within the same save window, so
  the earliest observation equals the arrival state (a >1-item observation
  would have flagged otherwise; none occurred). MEASURED:
  (1) Every in-run colonisation arrives with EXACTLY ONE active Colony
      Base — 2 same-world observations (r1deep-20261008-190330 first-
      baseline world), both CB-only. Corroborating census: 2720/2720
      owned (owner != 0xFF) records across the FULL corpus (all saves,
      all worlds) hold an active Colony Base — there is NO owned planet
      without one anywhere, so "colonisation = ownership flip only" is
      REFUTED corpus-wide.
  (2) pop := 2 at arrival (the S6e seed law; colonisation walk FUN_00025d30
      does the +1 IND grants on the home pair, banked t19/t20, NOT a new
      item on the colony — the CB itself enters through the itemIdx-5
      ownership-gate-exempt legality path, banked §4/S9, which is why the
      slot word0 active bit is set at once).
  (3) cap == seed + 2 EXACT on arrivals (closed recalc law + CB MPOP 2;
      seed word +0x55 unchanged by colonisation).
  (4) Arriving-CB cell rank over buildable cells: observed ranks 4 and 40
      (n=2), never rank 0 (consistent with the t40 home envelope [2..70]).
      Cell-selection MECHANISM stays [unverified] — same draw envelope as
      homes, ONE world-generation LCG stream for both in the rewrite.
  Rewrite: Campaign::seedColonyBaseColony (campaign.cpp) — expansionPhase
  arrival now sets pop :=2 + CB on a drawn buildable cell instead of the
  pop-only default; worldLcg_ became a member (worldNext()) so terrain,
  home draw, and colony draw share ONE stream WITHOUT touching rng_
  (REFUTED-ROUTES RNG discipline). Pin
  campaign_colonised_plan_gets_colony_base_t41 (test_campaign.cpp): after
  300 turns every owned star carries a Colony Base.
  TIMELINE (finite-proved by CLI, --campaign 1500 --headless): seed 2024
  Control t729, seed 42 Extinct t557 — productive-from-arrival colonies
  ACCELERATE play vs t40 (t976/t1414); PLAYTHROUGH.md regenerated after
  this landing (gate greps VICTORY strings only).

## 12. CB-CELL PICKER LAW CLOSED (t42) — FUN_0003875c + FUN_0003830c raw disasm

The t40/t41 "mechanism [unverified]" envelope is CLOSED by raw listing of the
picker chain (Ghidra disassemble_function on the restored image; the
decompiler FLATTENS the __regparm edge setup — only the listing shows EDX =
item id and EBX = explicit slot at the call sites):

 1. HOME SEED FUN_000238e8 @0x23ca2..0x23cb2: world-gen loop, on the
    per-empire home planet: owner byte := empire (0x23ca7), pop +0x42 := 2
    (0x23cac), then MOV EBX,0xffff / MOV EDX,0x5 / CALL 0x38818 — the
    PICKER path, NO explicit slot. Second site FUN_00041d5c..0x41d7b:
    pop := 2, owner := event byte [EDI], +0x67 := DAT_00012e10, then
    EBX := 0xffff / EDX := 5 / CALL 0x38818 (picker, no explicit slot).
 2. PICKER WRAPPER FUN_00038818 (20 instr): EAX=planet, DL=item, EBX=slot-or
    -1; calls FUN_0003875c then FUN_00038718 (guard: slot byte1==0xFF, then
    FUN_00038840 ECX=0 picker-cell / ECX=2 explicit-cell; the ECX=2 path
    RE-RUNS FUN_0003830c @0x38a6a and refuses on 0, so a picked cell is
    gated by the checker twice; the activator writes byte1:=item, word2:=1).
 3. PICKER FUN_0003875c (59 instr, listing banked): for slot k in
    [0, word[+0x1a]) with byte1==0xFF and FUN_0003830c(planet,k,item)!=0,
    COLLECT k into a 100-entry list; if count>0: CALL FUN_0007824f (ONE LCG
    draw), IDIV count, list[remainder] -> UNIFORM AMONG LEGAL EMPTY
    CELLS. Not first-empty. 0xffff if none.
 4. CHECKER FUN_0003830c slot-legality chain (325 instr listing): legal iff
    EDI!=0 && EBP!=0; EDI := -1 at entry and EVERY rule only SETS it
    (SETC/SETNZ + XOR-xor patterns read carefully). For item 5 (Colony Base,
    RAM flags word +6 == 0x0001 — dump scripts in §12 evidence):
      rule A @0x38446  item flags bit0 -> EDI := -1 (CB always legal here);
      rule B @0x38493  cell class != 0 -> EDI := -1; class==0 stays legal
                       unless item 0xff or flags bit1 — the barren path
                       FALLS THROUGH to rule C and is NOT zeroed for item 5;
      rule C @0x384db  illegal iff (slot<+0x18) != (item < PTR_DAT_00073e3c
                       =22): CB (5<22) legal ONLY on surface, orbital illegal;
      rule D @0x38519  illegal iff rock XOR (item==0x26) — CB illegal on rock;
      rule E 0x38554 / rule F 0x38576 gated to items 36/35 — N/A;
      rule G @0x385b7  adjacency, SKIPPED for item 5/35 (0x385f6 CMP DL,5
                       JZ end). NET: CB legal on EVERY non-rock surface cell,
                       barren INCLUDED.
 5. CENSUS (scripts/r1_cb_rank_final.py per-world rows, r1_cb_picker_law.py
    battery, r1_cell_choice_census.py Q1-Q3): 72 turn<=1 home CBs, ranks over
    the A-set (non-rock, barren-included) span 2..69 with KS D=0.085 (crit
    0.192 alpha .01) and z=+0.49 -> UNIFORM CONFIRMED; 19/72 (26%) on barren
    ~ terrain barren share (rule-B reading confirmed; the t40 nonbarren-only
    rank space was a filter artefact — raw dump Stavern I turn 0 shows CB
    ALONE on a class-0 cell, every other slot empty). ZERO CBs on rock in
    2810 corpus CB cells (all saves) — rule D holds absolutely.
    Residual: rank<2 never observed (0/72; uniform expectation ~2.4,
    p~0.09) — NO code counterpart exists in the chain, treated as sampling,
    NOT pinned.
 6. HARNESS LAWS LEARNED (turn clock!): member index = GUEST-PHYS + (base -
    0x1BF450) (r1_pros_growth.turn_of). A hard-coded "+136" H and a
    member[phys] read BOTH silently mis-map mid-run runs whose base differs —
    the t42 "rank 0/1 observed" mid-population reading was exactly this
    artefact and was retracted before landing. Population selection MUST
    filter turn<=1 on each save file, not on a corpus-first dedupe (luring
    mid-game worlds with matching identities inflated 72 -> 162).
 7. COLONY-ARRIVAL CELLS: the event handler FUN_0003aa0a @0x3b0bd..0x3b0d1
    runs the activator FUN_00038840 mode 0 with the CARGO SLOT record word
    +0xae (legality gated at @0x3afed via FUN_0003830c); the upstream
    cargo-slot chooser is NOT recovered [open]. FUN_00041d64 (picker + pop:=2)
    is the site consistent with the t41 arrival observations (ranks 4, 40).
 Rewrite: Campaign::drawCbCell = ONE worldLcg_ draw % nb over non-rock cells
 (homes ctor + seedColonyBaseColony); t40 barren-exclusion + rank>=2 floor
 REPLACED. Pins campaign_home_placement_law_t40 (non-rock, barren allowed) +
 campaign_cb_cell_uniform_t42 (every non-rock cell reachable, none of the
 rock, barren share band). Timelines: 2024 Control t762, 13 Extinct t324,
 42 Extinct t561 (PLAYTHROUGH.md regenerated).

## 13. BUILT-ITEM CELL LAW CLOSED (t43) — picker-ignores-slot + rule G adjacency

Two static findings upgrade the t40(6) "cell selection OPEN" default:

 1. THE PICKER IGNORES THE CALLER'S SLOT. Listing of FUN_0003875c (59
    instr): item is stashed at 0x38769 (MOV [ESP+0xd0],DL) BEFORE EDX is
    clobbered at 0x38770; pushed EBX/ECX are never re-read (no stack reads
    of their slots in the listing); the wrapper FUN_00038818 forwards the
    PICKED value into the activator, not the caller's EBX. All 19 xrefs to
    FUN_00038818 were enumerated; the 16 build/completion sites in
    FUN_0003f130/FUN_0003f758/FUN_0003fc4c pass EBX=0 (XOR EBX,EBX at
    0x3f7f2/0x3fc6a/0x3fd1c...) — under this law those zeros are inert:
    EVERY placement including Factory/Lab/rock-item 0x26 completions is the
    uniform random draw over checker-legal empty cells. This is the second
    independent refutation of prefix-from-0 (first: measurement 0/2720).
 2. RULE G ADJACENCY (checker FUN_0003830c @0x385b7..0x386fe): for surface
    slots, EXEMPT item 5 (0x385f9) and item 0x23 (0x38602): if target
    word2 bit0 -> exit (legal, irrelevant for empty picks); else row =
    FUN_0003965c(planet,slot) ((row<<16)|(col+rowStart[row])), four
    FUN_000395c4 probes (row-1,x),(row+1,x),(row,x-1),(row,x+1); ANY probe
    landing on a word2-bit0 slot jumps to the exit WITHOUT zeroing EDI =>
    LEGAL; no probe active => XOR EDI,EDI => ILLEGAL. BUILT ITEMS REQUIRE
    AN ACTIVE NEIGHBOUR.
 3. GRID GEOMETRY (decompile FUN_0003965c/FUN_000395c4): continuous-x hex
    offset layout via planet-type (byte +0x14) row tables. IMAGE copies of
    DAT_0007445c/0x744a8 are STALE CODE BYTES in our restored bin AND the
    static RAM region reads ZERO in save dumps; the RUNTIME tables live at
    (terrain weight rows 0x744f4-copy - 76) widths / - 152 starts, located
    per save by the 44-byte kRows fingerprint — verified IDENTICAL across
    484 saves, row sums == live +0x18 (7/11/23/45/73 1:1 with type 0..4):
      starts t0 [0,0,0,0,4,4,5]      widths t0 [0,0,0,0,2,3,2]
      starts t1 [0,0,0,4,3,4,5,6]    widths t1 [0,0,0,1,3,3,3,1]
      starts t2 [0,0,3,2,3,3,4,5,7]  widths t2 [0,0,1,4,4,5,4,4,1]
      starts t3 [0,2,1,1,2,2,3,4,5,7] widths t3 [0,2,5,6,6,7,6,6,5,2]
      starts t4 [1,0,0,0,1,1,2,3,4,5,7] widths t4 [3,6,7,8,8,9,8,8,7,6,3]
    (trailing rows 0). HARNESS LAW: any DAT table measured from saves MUST
    be located by content fingerprint, never by VA+H (t42 turn-clock lesson
    generalised; first t43 run "REFUTED 4 violations" was exactly the
    zeroed-table artifact, caught before landing).
 4. MEASUREMENT (scripts/r1_built_cell_law.py; geometry fixed via (3)):
    213 worlds; item census {0:107, 1(Factory):362, 5(CB):2810, 21:3};
    ACTIVE non-CB items with ZERO active neighbours in the FINAL save = 0;
    4/4 zero->later-active transitional rows resolved as geometry artifact
    (re-zero transitional = 0). RULE G CONFIRMED on the observable item mix
    (Factory dominates; rarer items unpopulated in captures [unverified
    beyond the code reading]).
 5. NOT RECOVERED (stays open, sub-item): the cargo-slot chooser upstream
    of word +0xae for the transport-cargo path @0x3b0bd (the checker gate
    @0x3afed re-runs FUN_0003830c on the chosen slot, so rule G binds the
    cargo pick too, wherever it comes from).
 Rewrite: buildPhase completion surface assignment = drawItemCell (ONE
 worldNext() over empty non-rock rule-G-legal cells; degenerate no-legal-
 cell fallback = lowest free non-rock, documented), homes/colonies keep
 drawCbCell; static cellActiveNeighbour + sizeClassFor bank the geometry
 (pin campaign_built_cell_rule_g_t43: symmetry all 5 types, neighbour
 degree 1..4, draw spread + adjacency). Timelines shift (new worldLcg_
 consumption): 2024 Control t777, 42 Extinct t583, 13 Control t593
 (seed 13 FLIPPED Extinct->Control — chain adjacency changes where
 production lands; PLAYTHROUGH.md regenerated).

## 13.5 CARGO-SLOT CHAIN (t44, PARTIAL close — chooser law pinned, AI choice open)

The +0xae writer search (search_instructions "xae", 31 hits, all in
FUN_0003aa0a/FUN_0003a7b0 ship/event code) resolves the t43 open sub-item
into a CHAIN, not a chooser function:

 - The planet/command object fields are a triple: +0xab pending item byte
   ('05' Colony Base, '17' automation, 0xff none), +0xac CHOSEN slot,
   +0xae CARGO slot, +0xb0 follow-up slot, +0xb2.. 39-entry candidate
   queue (stride 5, event 0x34 fills via FUN_0003830c legality per item).
 - EVENT 8 (handler FUN_0003aa0a param_2 < 9 branch @0x3ac14): +0xac :=
   FUN_0003a880(coords from the event payload). FUN_0003a880 (45 instr) is
   a PURE COORDINATE->SLOT CONVERTER — no RNG:
     orbital-direct (13 < X < 153, 119 < Y < 469):
       slot = surfaceCells + 5*((X-13)/70) + (Y-119)/70   (ring slots)
     else fallback: (row<<16|col) = FUN_0003a820(X,Y) [linear coord decode:
       ((Y*15)*2 + X*15*? ...) / -0x484 family], then slot =
       FUN_000395c4(current-planet, row, col).
   Post-validation @0x3ac23..0x3aca5: if owner != player AND item != 5 AND
   slot != -1, the slot survives only when the cell byte == 0x17 (the
   '17'-automation interaction), else +0xac := 0xffff.
 - EVENT 4 (colonisation @0x3af4c..0x3af6d): +0xae := +0xac; NOTHING
   happens unless +0xae < 0xffff; legality re-runs FUN_0003830c @0x3afed;
   item '05' branch = owner := transport byte [ship+0x56], pop := 2,
   +0x67 := DAT_00012e10 (turn), FUN_00038840 explicit-slot activator
   @0x3b0d6 — exactly the t41-observed arrival state.
 - Player provenance: coords = mouse click (UI event payload). AI
   provenance: every AI arrival MUST carry a valid +0xac, so the AI
   dispatches EVENT 8 with landing coordinates picked in the AI ship-
   control code — NOT recovered (the chooser is not in the placement
   chain; hypothesis space = FUN_0003xxxx AI family, needs the dispatch
   site of event type 8/4 first).

 Rewrite impact: NONE. Placement in the original is an explicit slot gated
 by the SAME checker (rule G binds cargo picks), and Colony Base is rule-G
 EXEMPT, so the rewrite's uniform non-rock draw for arrival CBs is
 observation-consistent (barren share + ranks 4/40). AI landing-site law
 -> docs/BLOCKED.md (default: picker draw).

## 14. SELECTED-ABILITY ("GOVERNOR") BRANCH CLOSED (t45) — FUN_00038ba4 @0x38df0..0x38e29

Field identity (writer census scripts/r1_0x54_writer_sweep.py, exhaustive
over the restored image for every memory-writing encoding at [reg+0x54]:
88/89/8a/8b/c6/c7/80-group/86/87/8f + SIB counting — 23 writes, 130 reads/
cmps, 61 SIB-form): the ONLY value-writing writer in planet-record context
is the cell ACTIVATOR @0x38b26 (activates slot byte1 AND stores the same
item id into planet +0x54; the CMP DL,0x23 skip at @0x38af3 covers the
SLOT store, not the planet byte), plus six immediate :=0xFF clearers
(0x21f3e, 0x37f93, 0x38a1f, 0x39296, 0x3a159, 0x49dd2 — queue-complete /
demolish / new-record paths). The 0x6xxxx-0x70xxx cluster (imm 0/1 stores
+ dword readers with *0x10 scaling) is a DIFFERENT structure (no function
body contains them; values 0/1 never appear in the +0x54 corpus histogram).
XCHG/POP writes at +0x54: zero. So +0x54 = selected/activated item id,
0xFF when none — the S8 queue reading and the S6e "governor" reading are
THE SAME FIELD; a governor value 33/34/35 arises only when the player/AI
cell-SELECTS a special item (§413 mode 3 writes +0x54 := item idx).

CORPUS (scripts/r1_governor_census.py, 484 saves, 2810 owned records via
the t33-corrected walk): values 0xFF x2418, 0x01 x282, 0x00 x107, 0x15 x3
— trigger values 33/34/35 NEVER occur (0/2810). The branch is inert on ALL
measured state (consistent with T34's 2720-sample battery), which is why
earlier captures could not close it from the POSITIVE side.
CORPUS CORRECTION t342 (2026-11-08, scripts/r342_queue_census.py + inline
re-run of the t45 walk): "NEVER occur" held for the OCT-5/6 capture corpus
(0/1838 owned records — early-turn states, governor never set) but the
PRODUCTION campaign (work/r1/playcap t1086, bank-t1254) is RIFE with them:
320 owner-0 values {34:180, 35:140} at t1086 alone (histogram printed in
S-T342). The branch is NOT inert on production state; its closure stands on
the static pin + operand resolution, not on corpus vacuity. The production
rows match the mode-3 UI law: item 34 rows carry acc==0, cell==0xffff,
never in a slot; item 35 rows accumulate +IND/turn (Mukwonago I 45->60->75,
IND 15) and complete to slot word2 |= 2 (Pulveran I word2 0x3 verbatim). Closure route:
the static branch is now pinned verbatim AND its every operand resolved —
that is the measurement (code + corpus + runtime config).

BRANCH LAW (raw disasm, accumulator identity cross-verified by the three
doubler blocks immediately above: item 12 Hyperpower doubles [ESP+0x28] at
@0x38d6a = IND, item 13 Fertilization [ESP+0x10] @0x38da5 = PROS, item 14
Internet [ESP+0x20] @0x38de0 = RES; matches T35 gating):
  @0x38df0 CMP byte [rec+0x54],0xFF -> skip when empty-queue
  @0x38df6 EAX = [ESP+0x28] >> 2    ; IND accumulator AFTER doubling
  0x38e00 DL==0x21 (33 Endless Party)         -> [ESP+0x10] += EAX  (PROS)
  0x38e0b DL==0x22 (34 Scientist Takeover)    -> [ESP+0x20] += EAX  (RES)
  0x38e16 DL==0x23 (35 Automation)            -> [ESP+0x18] += dword [0x743b9]>>0x18
The 0x743b9 operand is ITEM-TABLE DATA, not an immediate: row 35 base =
0x73e40 + 35*0x28 = 0x743b8, dword = row bytes +1..+4 = (res,pros,mpop,
UPOP), SAR 0x18 lands on UPOP(35) — RUNTIME-MEASURED 1 in 32/32 saves
(item-table dump via pointer law; row 35 name verified 'Automation').
Downstream order is exact: PROS bonus joins the accumulator BEFORE the
pow-compression block (@0x38e62 trunc((v+1)^0.85)); RES is raw so word =
dbl(acc) + bonus; the Automation bonus lands in the +0x4c used-pop word
(then chain-clamped 0..100 / 0..pop / 0..+0x42 at @0x38f01..0x38f5c).
Bonus is NOT itself re-doubled (branch sits after all three doublers).

Rewrite: PlanetState::governor (+0x54 analog, default -1 = measured corpus
state); storedProsFor adds rawIndAccFor>>2 when governor==33, storedResFor
adds it raw when governor==34, usedPopFor adds UPOP(35) when governor==35
(consumers needClassFor + selector gates routed through usedPopFor). Pin
campaign_governor_law_t45: corpus-default inertness + per-branch exact
deltas on a synthetic 3-Factory home (CB acc 1 alone cannot light the
branch — measured corollary: the original needs IND acc >= 4 for ANY
visible governor effect). Timelines UNCHANGED (branch inert by default):
2024 Control t777 / 42 Extinct t583 / 13 Control t593 re-verified.


## T54 — WORLD-GEN DRIVER FUN_000238e8 DECOMPILE (OQ-016 increment; T36d mechanism FOUND)

Decompiled the t42-era entry FUN_000238e8 (the home-seed / galaxy-fill
driver; call-site region T36 banked as 0x23a64..0x23b49). Verbatim content:

1. SIZE DRAW [verified, refines t36 wording]: `iVar6 = FUN_0007824f();
   iVar6 = iVar6 % 5 + 1;` then a clamp `if (5 < iVar6) = 5` — size is
   rng%5 **+ 1** (1..5); the clamp is dead code under the banked rng range
   law (0..32767). t36's "size = rng%5" understated by one; the *observed*
   grid-size histogram was already 1..5, this is the code-side confirmation.
2. PRESET-ROW OVERRIDE MECHANISM EXISTS [verified copy sites]: inside the
   per-planet loop, when `puVar7[0x3e] == puVar7[0x45]` (generation counter
   equals a fixed control field; the pointer-compare half of the guard is
   always-true) the code copies 21 dwords from `DAT_00088f90` and 21 from
   `DAT_00088fe4` into the per-planet buffer. Static contents (restored
   image, read this turn): table A = 21 u32 in 2..4 (class-weight shape);
   table B = 21 u32 in 1..10. This is a code-visible index-conditional
   preset injection during generation — the structural home of T36d's
   scenario-row-override hypothesis. Attribution of WHICH worlds receive
   it stays OPEN (field 0x45 semantics unverified).
   Runtime check: both 40-byte static patterns appear EXACTLY ONCE in the
   mut-run save RAM (0x248468 / 0x2484bc) — the image copy; no mutated
   second copy (tables not rewritten at runtime in that session).
3. Record/layout facts confirmed verbatim in-driver: planet records stride
   0x7b (123) walked by `puVar7[0x42] += 0x7b`; scenario/entry table stride
   0x1ee with count at `+0xd86 >> 0x10` (sibling-match scan); race records
   stride 0x60; per-race short table DAT_00006392 (per-star orbital input);
   colonize branch sets owner byte from +0x41 and `+0x42 := 2` then
   FUN_00038818 (matches t41/t42 colonise-:=2 law, now seen AT SOURCE).
4. Driver guards (error-stub FUN_0002a428 again): per-type sum `>>16 > 20000`
   and total `DAT_00027281[i]>>16 > 499` — generation caps 500 stars/type
   [verified comparison constants; semantics of the 27281 array = running
   star counts [inferred]].

T36d extreme-row leak: mechanism found (2), attribution open. Scenario-entry
table RAM join attempt timed out with naive chain scan — harness recipe
(bounded regex-DP, never O(n^2) per-byte chains) recorded BLOCKED t54.
OQ-016 stays open (residues: leak attribution; +0x45 semantics; the
turnloop.md §3 logistic text is STALE — pop law closed t24, counter
semantics implemented; text fix queued next turn with the code-comment).


### T54b probe (round-2 of the T54 lead, budget spent) — preset tables are IMAGE constants, not file-loaded

- Signature grep of the ENTIRE extracted corpus (all files, exact 32-byte
  patterns of both tables): ZERO hits. Within the restored image: exactly
  one hit each (0x88f90, 0x88fe4). Within t53 session RAM: one copy each
  (image-mapped). [verified negative] The 21+21-dword preset blocks ship
  compiled into the EXE — no .txt/.dat scenario row feeds them; the
  scenario-row-override HYPOTHESIS as stated (file-driven per-world rows)
  is REFUTED for these two tables. Any per-world selection happens in code
  via the guard field, not in data.
- Raw asm around the draw sites corroborates banked T36 verbatim:
  0x23a86 CALL rng; 0x23a8d MOV EBX,0x5; IDIV — then 0x23a97 CALL rng;
  0x23aa0 MOV ECX,0xb; 0x23aa8 IDIV — two back-to-back draws, %5 then %11
  (size, row per T36). CMP [ESP+0x108],0 / JL follows the row draw (the
  found-index branch of the scenario-entry scan).
- T36d attribution (WHICH worlds get the preset copy) now reduces purely to
  the guard-field semantics at the copy branch (stack-relative slots
  ambiguous in Ghidra output; decompiler showed [0x3e]==[0x45] with the
  pointer half always-true). Static route EXHAUSTED per budget; ride t51
  step-2 session (correlate generated grids vs a fresh scenario draw there).


## T55 — PRESET-COPY GUARD LAW RESOLVED FROM RAW ASM (income-law T54b follow-up)

Byte-scan found the two table-address immediates at 0x23acc/0x23adc
(single occurrences), which sat MID-INSTRUCTION (Ghidra: no instruction at
address — R7 pattern again); the enclosing window 0x23ab2..0x23af5 reads
verbatim:

    0x23a97 CALL rng            ; second per-planet draw
    0x23a9c MOV EBX,EDX / ...   ; (first draw: %5 size, T54)
    0x23aa0 MOV ECX,0xb         ; 11
    0x23aa8 IDIV ECX            ; row = rng % 11   (T36 row law AT SOURCE)
    0x23aaa CMP [ESP+0x108],0   ; found-index >= 0 ?
    0x23ab2 JL  0x23af5         ;   no -> skip preset
    0x23ab4 MOV EAX,[ESP+0xf8]  ; presetSlot = rng % size  (0x23a97 draw)
    0x23abb CMP EAX,[ESP+0x114] ; == current planet index within group ?
    0x23ac2 JNZ 0x23af5         ;   no -> skip preset
    0x23ac4 MOV ECX,0x15 / MOV ESI,0x88f90 / MOVSD.REP  ; copy 21 dwords -> buffer[0]
    0x23ad2 MOV ECX,0x15 / LEA EDI,[ESP+0x54] / MOV ESI,0x88fe4 / MOVSD.REP
                                                     ; copy 21 dwords -> buffer[84]

GUARD LAW [verified raw-asm]: the preset copy fires for the ONE planet whose
within-group index equals a fresh uniform draw `rng % size` (and only if the
scenario-entry match succeeded, [0x108] >= 0). Per-planet probability 1/size
size in 1..5 [inferred uniformity of the mod draw]; ~one preset world per
race group, not a per-row class law.

Consequence for T36d [inferred]: the extreme-row leak cannot be a systematic
row-class bias from these tables (their guard is index-uniform). Whether the
copied weights still perturb that ONE world's terrain draw downstream is
separate: post-copy loop @0x23aeb..0x23af1 reads dwords via `[ESP+EDX*4]`
(table A base) and `[ESP+EDX*4+0x54]` (= table B window EXACTLY at copy
offset 84) — banked raw, downstream semantics open. The scenario-row-
override hypothesis for the leak class as a WHOLE stays open pending the
in-flight fresh-campaign capture (r1ad-20261011-102543), whose guard-field
correlation (step-2 driver) is the planned closure probe.


## T55 RUN RESULTS (r1ad-20261011-102543, 7 checkpoints, campaign entered t114)

END-TURN CLICK: geometry (511,67) is HISTORICALLY WORKED
(r1ad-20261006-131350 click.log: three clicks at 511,67 -> turns 0->1->2),
but today 3 clicks (both candidates + one diagnostic) advanced nothing —
synthetic-click flakiness law re-confirmed (same class as the 2026-10-05k
'run1 landed, run2 warped' note). Not a geometry refutation; driver stays
BLOCKED-eligible, see BLOCKED t55 line. Idle checkpoints were still
collected and analyzed below.

FRESH-CAMPAIGN TURNO-0 SNAPSHOT (ck007, H=0x88, grid member 0x26d103):
- 4 owned home worlds, owners 0x01..0x04 (distinct empires): Phoebe I,
  Atropos I, Fletcher I, Gravitus II. pop=2 on ALL FOUR (t41 colonise/home
  pop := 2, re-confirmed on a FIFTH independent campaign).
- cap == seed + 2 EXACT on all 4 (26/24, 16/14, 26/24, 31/29) — t41's
  cap law holds fresh, not just mid-game.
- Slot array read at STORED-PTR + 0x88 (t33 banked law): every owned world
  carries EXACTLY ONE active item 5 (Colony Base) — 4/4. The naive +0 read
  shows 3/4 (misaligned artifact, disclosed not banked).
- Channel words fresh-owned: IND-stored 1, RES-stored 0, PROS-stored 1
  ([1,0,1] on all four). This is EXACTLY the acc=(0,0)->stored=(1,1) idle-
  home pattern income-law S6 already logs as an OPEN recalc residual — on a
  genuinely fresh campaign (not a loaded save), which weighs against
  residual candidate (b) 'captured slots are load-time stale' and toward
  candidate (a) a term outside FUN_00038ba4 (species modifiers) — stated as
  [inferred] preference, residual stays open, no closure claimed.

SCENARIO-ROW ATTRIBUTION (T36d follow-up): probed the driver's record
stores @0x23b10/0x23b22 on the fresh snapshot — rec+0x0c carries the world
group index (31 distinct), rec+0x0e correlates PERFECTLY with surface cells
(0..4 vs cells 7/11/23/45/73) => type class, NOT the scenario row (the
t55 draft word 'row index' is CORRECTED here pre-bank). The rng%11 row is
consumed at generation and never stored. CONSEQUENCE: preset/row
attribution is NOT recoverable from save-state correlation (no stored key);
only a campaign-LCG replay replaying draw order per world could attribute
the one preset world per group. That build is deferred (BLOCKED t55);
T36d closes as 'mechanism + guard law banked; per-world attribution
unrecoverable from data, replay-only' — leak NUMBERS stay banked either way.


## T56 — PER-TURN BRACKET PARSE (r1ad-20261011-110013, turns 0..8, 19 ck): income-APPLICATION facts

Campaign entered t≈114 grid-hash; End-Turn (511,67) ACQUIRED try 3, then
6 clean advances (driver r1_step2_drive.sh; parser r1_turn_delta.py; FULL
151-record window — the player home sits at record 89, a 78-window parse
misses it, corrected mid-turn before any conclusion).

1. GROWTH TICK AT TURN RESOLUTION [verified 40/40 records-turns]: growth
   counter (+0x4e) delta per End Turn == stored PROS (+0x48) on the PLAYER
   world exactly, == stored PROS + 1 on EVERY AI world (PROS=1 throughout:
   player +1/turn, AI +2/turn). This is the t24 law (counter += stored
   PROS; +1 iff owner != current-turn player AND PROS < 4) measured fresh
   at one-turn resolution — recalc evidently runs once per End Turn with
   the session player as turn-owner [inferred]. No wraps (counter max 16
   of threshold 50); pop constant 2 (caps 16..31). rewrite growthPhase
   matches (no code change).
2. CHANNEL WORDS ARE RATES, NOT STOCKPILES [verified]: stored IND/RES/PROS
   (+0x44/+0x46/+0x48) UNCHANGED turn-to-turn on all 5 idle-bracket worlds
   across 8 turns. Per-turn income does NOT accumulate into the planet
   record; accumulation is the per-queue build accumulator (t28 law
   @0x39005) and empire-side stockpile. The rewrite's global ind_[]
   vector + per-queue buildAcc is the structurally matching model.
3. AI OPENING BUILD QUEUES [verified]: at the FIRST End Turn all 4 AI
   homes flipped word +0x52 0xFFFF -> a CELL INDEX (observed 49, 1, 52, 10)
   with byte +0x54 := 0x01 (Agriplot) and word +0x53 := 0; the PLAYER home
   stayed 0xFFFF (manual control has no queue). WORD +0x52 IS A SLOT/CELL
   INDEX, NOT AN ITEM ID [verified]: full-corpus census 35 runs x 1444
   owned records gives idle 0xFFFF 1032, values 0..59 including 63
   out-of-table (>38 = item count) — impossible for item ids, exactly the
   cell-rank space; matches the banked S10 field map (+0x52 selected/
   pending cell, +0x54 activated item index written @0x38b26, completions
   clear +0x52 := 0xFFFF t39). An earlier same-turn reading of these flips
   as "item ids 0x31/0x34" was WRONG and is corrected here. FRESH-RUN AI
   OPENING ITEM = AGRIPLOT 4/4 (one run — thin population, noted).
   EXACT CORRELATION [verified]: empty->pending co-occurred with c1c
   (empty-buildable count) 72->71 (43->42) on exactly those 4 records and
   nowhere else — queue-time cell selection reserves the cell, consistent
   with the T43 picker + t44 EVENT-4 +0xae placement chain [inferred
   semantics; reservation-vs-completion timing not separated by this
   cadence — autosave granularity].
4. END-TURN GEOMETRY CLOSED: (511,67) confirmed working (advance on try 3
   after two inert; then every 25 s click advanced exactly one turn, 6/6)
   — geometry law banked, flakiness law stands; BLOCKED t55 recipe CLOSED.


## T56b — CONSECUTIVE-CHECKPOINT OFFSET CENSUS (20 pairs, run 110013) + BASE-DRIFT HAZARD

Offsets that changed between CONSECUTIVE checkpoints (owned records):
+0x00/+0x01/+0x02/+0x08..+0x0b name/coordinate region (new colonies being
named — consistent with fresh settlements claiming rows); +0x42 pop; +0x4c
word 1->2 (n=4); +0x4e growth counter (0->2 x4, 2->4 x4); +0x50 word +1 x3;
+0x52 word 0xFFFF -> {0x0a, 0x34, 0x31, 0x1e-ish} x4 with +0x53->0 and
+0x54 byte 0xFF->0x01 simultaneously x4.

PENDING-COMPLETION CADENCE [weak, n=4]: the simultaneous triple (word+0x52
leaves 0xFFFF, +0x53:=0, byte+0x54:=0x01) is the pending-item firing
signature; word+0x50 incrementing by 1 alongside suggests word+0x50 counts
turns since/for queue events. NOT yet law: n=4, item identities unresolved
(see hazard below), and the completion-gate FUN_000394d8 (S9) already
cites the authoritative mechanism. Logged as corroborating observation.

BASE-DRIFT HAZARD (harness law): within ONE dosbox session the heap base
MOVES. Re-reading ck019 of run 110013 via the name-anchored absolute base
returned owner 0xFF on worlds the per-pair census had owned, and a garbage
item-table (runtime table +0x0a name fields = pointers into the flat image,
NOT inline text; item_table() inline-text reading failed names_ok — the
t45 name-pointer law applies here too). Consequences:
(a) census-style laws must use PER-PAIR aligned reads (this census), never
    a single absolute base across a session's checkpoints;
(b) item identity resolution is MOOT for this run's +0x52 values: T56(3)
    established +0x52 is a CELL INDEX (values 0..59 > item count 39); the
    activated item is byte +0x54 (=0x01 Agriplot 4/4), read directly.


## T57b — OQ-020 ability SUPPLY law closed verbatim (FUN_00039b6c); decrement period capture-gated

FUN_00039b6c (out params EBX / param_3 / param_4) per special-ability item,
decompile verbatim:
  28 Orbital Missile Base         EBX=45  p3=7  p4=1
  29 ShortRangeOrbitalWhopper     EBX=45  p3=7  p4=3
  30 LongRangeOrbitalWhopper      EBX=90  p3=8  p4=3
  17 Tractor Beam                 EBX=200 p3=0  p4=2
  all other items: no writes.
Item identity + FLAG&4 membership runtime-verified against the item-table
battery (r1mut run, names_ok green): 17/28/29/30 are exactly the flags&4
rows among measured items.

WHICH OUT REACHES THE SLOT [verified raw asm, context 0x38fc8..0x39003 —
decompiler stack-slot attribution is not trustworthy here]: caller computes
LEA ECX,[ESP+0x24] pre-push (= post-call [ESP1+0x28]); the zero-test
(CMP dword [ESP+0x28],0 @0x38fe7) and the value read (MOV EAX,[ESP+0x28]
@0x38ff2) both address that SAME slot = the callee's param_3 out. So the
slot writer consumes ONLY p3:
  @0x38fee MOV byte[EDI+3],0        (slot byte3 := 0)
  @0x38ffa SHL EAX,8 / OR word[EDI+2]  (word+2 UPPER BYTE |= p3)
p3 in {7,8}: Missile Base + both Whopper classes; Tractor Beam p3=0 means
the gate SKIPS this write entirely. EBX (45/45/90/200) and p4 (1/3/3/2)
land at adjacent caller slots ([ESP1+0x30], [ESP1+0x2c]); consumers not
located this turn — semantics [unverified], deliberately unnamed.

SCOPE OF THE WRITE: the OR loop sits in FUN_00038f68's unconditional slot
walk (every active flag&4 slot, every invocation of that per-planet turn
function — t39 banked it as the per-planet completion/recalc body), i.e. a
TOP-UP at OR semantics, not a store-once. Any decrement law therefore lives
in another loop and cannot be OR-ed into this closure.

CORRECTION (same-turn draft, retracted before banking): draft labelled EBX
"charge", gave item 29 EBX=90, and p4=3 for item 28. Actual: 29 is 45 (only
30 is 90); the slot-counter value is p3 (7/8/0), not EBX; p4(item 28)=1.

REMAINING OQ-020 HALF (decrement period = "charge days"): UNMEASURED,
capture-gated. scripts/r1_ability_charge.py censored word+2 hi and
consecutive-pair decrements across the FULL corpus: ZERO flag&4 slot
observations — consistent with the T49 zero-ship structural law (idle corpus
builds only Agriplot/Colony Base). Closing needs a write-verified built
campaign holding an Orbital Missile Base across >7 turns. rewrite has no
ability-item code path in campaign mode — no default to upgrade until the
period is measured; OQ-020 stays OPEN.


## T57c — OQ-020 USE-PATH located (FUN_00039c10); counter location + per-use write pinned; amass formula stays open

FUN_00039c10 (EAX = ability-object, EDX/param_2 = query-vs-use flag) calls the
banked supply routine FUN_00039b6c then:
- RANGE GATE [verified asm 0x39cae..0x39d40]: callee EBX-out (45/45/90/200)
  x32 (SHL 5) compared (sqrt via FUN_00076da0) against distance from object
  position ([obj+0x9e] f32[3]) to the target — the EBX parameter's consumer is
  located at last: RANGE, not ammo. (45*32=1440 > map extent ~880: range-
  unbounded in practice for Missile Base/Whoppers [inferred].)
- CHARGE READ [verified 0x39d55..0x39d64]: remaining counter = slot word+2
  UPPER BYTE (word [slot+2] SAR 8), gated by the callee p4-out (1/3/3/2)
  being non-zero. p3-out (7/8/0) initialises the usable flag (0x39d44..
  0x39d7f OR-into [obj+0x73]).
- USE (param_2==1 only) [verified tail 0x39ec4..0x39eeb]: if counter > 0:
  slot byte3 := 0 and word+2 |= (counter-1) << 8; separately a parallel
  countdown dword at ability-object +0x70 is decremented when positive
  (decompile tail). param_2==0 callers (order issuer FUN_00041e34 @0x427d1,
  one UI path) are pure queries — no write.
- Callers passing use=1: 0x16e1d (UI event handler region, after event
  dispatch FUN_00049f28), 0x25579, 0x16eee; plus FUN_00039c10's own tail
  feeds result byte [obj+0x73] bit0 back to callers (@0x427d6 TEST).

OR-SEMANTICS HAZARD [flagged, NOT resolved]: both writers to word+2 hi are
OR (top-up @0x38ff2..0x38fff and per-use @0x39eeb). OR-ing (c-1) over c is a no-op
whenever bits(c-1) subset bits(c) (7->6 leaves 7). So the per-turn top-up OR
in FUN_00038f68 restores FULL counter every turn (6|7==7), and the per-use
write may be a bit-MASK idiom, not an arithmetic decrement. Whether the
counter is monotone ammo, a bitmask, or a once-per-turn usable flag is NOT
decidable statically at this granularity and the corpus has ZERO flag&4
slots (T49) to observe. OQ-020 STAYS OPEN; the "%d day%s" amass-wait number
is most plausibly the +0x70 countdown or EBX-derived (45/90/200), formula
unmeasured — do NOT wire any of this into rewrite.

STATE NOTE: OQ-006 was already CLOSED (2026-10-07 rate chain); a stale NEXT
line pointing at it was corrected this turn.


## T58 — DEEP FRESH-CAMPAIGN RUN (r1ad-20261011-132306, turns 0..52, 113 ck): scale leg + live queue completion + growth wraps

1. SHIP/SCALE LEG NULL AT 52 TURNS [verified, direct per-ck census]: over
   all 113 checkpoints of this run, ship-array slots (heap span
   B+0x82bb0+0x3a095 stride 0x162, count word B+0x82bb0+0x43483 = 5): 565
   slot observations, ZERO state-4, ZERO owner != 0xFFFF, ZERO position
   changes. Orbit rings hold ZERO active item-23 at ck001/040/080/113.
   A 52-turn fresh campaign produced no ship production, launches, or
   landings. Consequence: with the T49 idle-corpus null and now the
   scripted-fresh null, NO save-observable route remains that contains
   flight — scale closure needs original-hardware/manual-gameplay capture
   (user-level); BLOCKED t49/t55 escalated to that wording.

2. LIVE BUILD-QUEUE SEQUENCES (first direct observation of the t28 law
   cycling): per-planet byte +0x54 (pending item; 0xFF idle) over the run:
   3 of 4 AI homes queued Agriplot (id 1) at first End Turn and held it;
   Tonklinus I queued Transport Tubes (id 21, COST 10) and COMPLETED it
   (~obs 20-21) then immediately re-queued Agriplot — selector -> queue ->
   acc -> complete -> re-queue chain observed end to end for the first time.
   AI opening picks are CHEAP-FIRST (10-IND Tubes once, 30-IND Agriplot
   otherwise), consistent with the banked need-class/COST-ratio selector
   (t28), NOT uniform-random; population 4 openings, thin, recorded not
   law. Player home (Rhovid II) NEVER queued (0xFF whole run, manual).

3. GROWTH WRAPS + POP GROWTH [verified base-relative]: player counter
   (+0x4e) climbed 0->49 by ~t45, WRAPPED EXACTLY once (49->0) at the pop
   2->3 event; AI worlds show 8 counter-drop observations each coinciding
   with their pop steps (final pops 4/4/4/4, caps 14..26). Threshold-50 +
   wrap + pop+1 (t24 law) confirmed at depth; rewrite growthPhase unchanged.
   Player-vs-AI rate ratio held ~1:2 across the whole run (ck deltas 4 vs 8,
   16 vs 32, 22 vs 44), re-confirming the alien term at 10x the t56 sample.

4. HARNESS NOTE: an ad-hoc turn read at index 0x1BF450+H returned constant 7
   across ck001..ck113 while turns.log/spin.log show 0->52: that address is
   NOT the turn counter (the banked T42 law is phys + base - 0x1BF450 for a
   KNOWN phys; I plugged the wrong VA). For ck-timeline work use turns.log /
   spin.log (inner/driver-maintained, authoritative here); all banked numbers
   in items 2-3 are base-relative base-offset fields, unaffected.

## T71 (2026-10-11): recalc RESIDUAL CLOSED — t55b's open term was a MODEL ARTIFACT [measured]

Test: scripts/r1_income_law.py recompute() (byte-exact FUN_00038ba4 chain
incl. t33 slot-array +0x88 correction and t34 grant-floored display words
ind=max(1,trunc((IND+1)^.85)), pros=max(1,PROS-(upk>>2))) against stored
+0x44/+0x46/+0x48 on EVERY captured run:

  r1ad-20261011-132306 (52-turn fresh campaign): ck001, ck020, ck060,
    ck100 — IND 5/5 RES 5/5 PROS 5/5 at EVERY timeline point (before and
    after the observed Transport-Tubes completion ~obs20).
  r1mut-20261011-092253 (.gam-RESTORED slots): 5/5 x 4 slots.
  r1ad-20261011-110013, r1ad-20261011-180908: 5/5.

CONSEQUENCES:
1. The t55b "acc=(0,0) vs stored=(1,1) OPEN recalc residual" and the S6
   52/139 battery score are REFUTED as evidence of a missing term: they
   came from harness-era issues (pre-t33 raw slot reads / stale model),
   not from the original. Candidates (a) species modifiers and (c)
   outside-0x38ba4 accumulator init: NO SUPPORT on any capture.
2. (b) load-time staleness also REFUTED for observable values: .gam-
   restored slots reproduce the formula exactly.
3. LAW (banked): stored channel words ARE the byte-exact recalc outputs
   including grant floors; no out-of-function term exists in any capture.
   Code site unchanged: rewrite/src/game/campaign.cpp channel law already
   implements this chain (t33/t34/t45 upgrades); pin campaign_channel_
   law_oq016.
HARNESS FIX this turn: load_slots --slot now searches ck/ AND save/
(the old first-subdir binding made --slot ckNNN always "no readable
slot" in checkpoint runs — masked late-timeline verification for two
turns).

## t81 growth-law live revalidation + +0x4a/+0x55 naming (2026-10-12)

FULL 20-SLOT TIMELINE (r1deep-20261005-230146) adjudication of the growth
pass FUN_00038f68 (decompiled this turn, work/coswnd_decomp/38f68.c):
model per slot-step, per owned planet: n in {0,1} turns elapsed;
rate = stored PROS(+0x48) + 1 if owner != DAT_0007458e AND PROS < 4;
acc = growth(+0x4e) + n*rate; while acc >= DAT_000066e4: acc -= threshold,
pop(+0x42) += 1 (clamped to cap +0x4a); if upkeep(+0x42) >= cap: acc := 0.
Result: 90/90 owned-planet transitions agree, ZERO violations (model n
bins: 35 one-turn + 55 no-turn steps; slot0 excluded — banked seed
residue). Slot alignment note: DAT_00012e10 reads 0 in every r1deep slot
(auto-save during setup phase), so n is fitted per-transition, not read.

Global values, live via pointer law member P0+0x82bb0+X, 20/20 slot votes:
  DAT_000066e4 = 50  (growth threshold; rewrite campaign.cpp:701 [verified
                      value] re-confirmed — note the payload-FILE file
                      offset 0x82bb0+X is NOT a valid pre-relocation read;
                      a bad read there returned 100 mid-turn and was
                      discarded, not banked)
  DAT_0007458e = 0   (home-race id used by the alien-bonus compare;
                      player == 0 consistent with rewrite kPlayer)

FIELD NAMING (OQ-003 residue; disasm + live):
  +0x4a = POPULATION CAP. Clamp targets in FUN_00038f68 @0x393f0 (pop
    clamped down to it) and recalc clamp(0,100,...) @0x38f03..@0x38f18;
    equation stored = clamp(0,100, seed(+0x55) + sum MPOP_f32(active
    slots, skip slot-flags bit1, skip item-table-flag bit6)) re-measured
    this turn on all 5 owned records: EXACT for all EXCEPT a uniform
    +2 residue on every owned planet — which is the banked event-50
    population bonus (L622-623: same run, recorded '+0x4a == +0x55+2 on
    2-5 named planets'). No unexplained residual.
  +0x55 = NATURAL POPULATION SEED (float-MPOP base population). File-side
    RESUME.GAM values 5..26 per planet; event 37 adds +10 once (banked
    L456), growth recalc head reads it @0x38bd4.
  +0x0a = still UNMAPPED (file-side two value bands ~17.5k/~50.2k,
    live value churns on UNOWNED records too — pointer-like seed field
    repaired at load; not read by income recalc).
    T348 UPDATE [verified]: the load repair is ONE stamp per record of the
    owner's PER-RACE RUNTIME CONSTANT (watchpoint run wp-lin-0x26D061-
    20261109-042523 fired '00 -> 06' mid-boot == low byte of owner0's
    constant 17414; rec0 V constant across all 20 idle saves). Constant is
    run-random, rewritten during TURN processing (idle = no churn), not read
    by income/pop code; DS+V string-pointer reading REFUTED (owner-
    inconsistent). Writer EIP unnamed (fire was a reader, file 0x6e40c).

No rewrite behaviour change: campaign.cpp growth block already implements
exactly this law (threshold 50, alien +1 at PROS<4, cap clamp, upkeep-
reset); this turn UPGRADES its evidence to full-timeline 90/90 + live
global votes (scripts/r1_t81_mpop.py for the +0x4a equation).

## T106 — THE +0x55 SEED RESIDUAL: PRESET ATTRIBUTION REFUTED; RESIDUAL IS POST-GENERATION EVENT DRIFT (tools r1_t106_deviation.py / r1_t106_drift.py / r1_t106_alias.py / r1_t106_srcscan.py / r1_t106_writers.py / r1_t106_hdrdiff.py)

The S10/T33 attribution "residual = scenario/preset-row worlds via
FUN_00037fc0 [inferred]" is now TESTED AND REFUTED, and the residual gets a
named mechanism class. Measurements (all on banked corpora; no new capture):

1. RUN-LOCAL, NOT NAME-LOCAL (r1_t106_deviation, r1deep corpus, 15 runs x
   first save, 2320 samples, 43 deviating = 1.85%): 7 of 15 runs have ZERO
   deviating planets; 424 distinct names, only 41 ever deviate, and NO name
   deviates in every save where it appears (top: 2/13). Deviation is FLAT
   across +0x16 rows (0.58-3.00%) and size classes (1.17-2.76%). All 43 sit on
   UNOWNED (0xFF) planets; 0/93 owned. An authored per-world preset cannot
   switch on/off between runs for the same name. NB record names are NOT
   unique keys — "Aglarond I" occurs twice in one save with different grids.
2. FROZEN FOR THE RUN (r1_t106_drift, r1deep-20261005-233706, 20 saves): all
   15 deviating planets keep ONE surface fingerprint and constant d across the
   whole capture — rules out mid-capture terrain writers AND extraction
   aliasing for this set. d ranges -17..+7 within one run, clustering by star
   system with per-planet values (not a uniform per-system offset).
3. ALIASING REFUTED (r1_t106_alias, all 46 non-inject banked runs): shared
   array pointers explain 6/322 seed failures; 316 sit on unique arrays.
4. DATA-TEMPLATE JOIN NEGATIVE (r1_t106_srcscan v2; v1 was invalid — it
   searched the stride-4 compressed class sequence which exists nowhere
   contiguously, every hit a -1 artifact, disclosed before use): contiguous
   slot blocks m[arr..arr+4*cells] of 29 deviating vs 72 control planets,
   searched across Memory, ascend_restored.bin, and the 471-file extracted
   corpus: DEV external-hit 3/29 vs CTRL 12/72 — no signal. With T54b (preset
   blocks are EXE constants) the file-loaded-grid route is dead.
5. HEADER INDISTINGUISHABLE (r1_t106_hdrdiff + significance recount): a +0x6b
   "discriminator" (105 in 1/204 dev, 0/8078 ctrl) is a single-event artifact;
   every structural field (+0x0c group, +0x0e class, +0x14/16/18/1a, +0x57,
   +0x66/68/69) has identical DEV/CTRL value sets. No in-record marker of a
   second construction path.
6. WRITER CENSUS COMPLETE (see S-T106-TOOL below): exactly FOUR word writers
   touch +0x55 — 0x37f9a (seed nb/3+5), 0x39224 (item-37 +10), 0x44054 (owner-
   scan +2: 0x4402a base 0x2b057 stride 123, count hi16 ds:0x3a091, cmp
   [ebp+0], cx=[edx+0x55]+2, store, call 0x38ba4 recalc), and 0x3a664 — the
   498-byte planet-record CONSTRUCTOR copy (FUN 0x3a558; fields at identical
   offsets +0x00..+0x67 incl. +0x10 array pointer and the 30-byte name via rep
   movsd ECX=7; callers 0x258dd (loop over WORD [eax+0x27283], the star-count
   field) and 0x26044). None of the four can set an arbitrary per-planet value;
   0x3a664 copies what the parameter block holds, and the parameter block for a
   generated world is filled by 0x37d80.

CONCLUSION [inferred from 1-6, no direct observation of the drift write]:
the residual set is planet records whose +0x55 (and grid) pair was fixed before
the capture window by a modifier applied between generation and save 41 — the
owner-scan +2 (0x44054) explains the small positive residuals directly, and the
banked first saves are mid-campaign states (41..56.sav), so generation-scoped
laws were being audited after 40+ turns. The residual is NOT per-world
scenario data: it does not follow names, rows, sizes, or files. The OQ-016
scenario-template-preset-source item therefore CLOSES as a REFUTATION of its
premise (the cited measurement being 1-5 + T54b), with the residual's exact
write-site (which event dispatch invokes 0x4402a / who perturbs the rest) a
capture-class question like the remaining OQ-016 open set.

## S-T106-TOOL — r1_t86_write_census.py FALSE-NEGATIVE BUG FIXED (affects every prior census)

Two bugs made the banked census tool blind to 16-bit WORD writes entirely:
(a) encodings() looped `for pfx in (b"", b"\x66")` but never prepended pfx, and
(b) dis_at() decoded only the window at addr & ~0xF, and objdump desyncs from a
mid-instruction base (the R7 pattern, self-inflicted) — the seed store 0x37f9a
(`66 89 46 55`) was a verified-rejected site under the old tool.
Corrected counts: +0x55 candidates=39 verified=12 (4 word writers above + 8
byte-add sites in data regions); +0x42 candidates=51 verified=28 (incl.
0x23cac mov WORD [ebp+0x42],0x2 colonise, 0x3b0a6/7, 0x37f49, 0x38f28/f39
growth reset, 0x391b4, 0x393b5/f5). Priors banked from the BROKEN tool's
byte-only output remain valid as far as they go (they claimed byte writers, not
completeness), but any future "no writer exists" argument MUST re-run the fixed
tool or r1_t106_writers.py (boundary-checked variant, adds C6 imm8 form).

## T271 — PER-CELL TERRAIN/NUKE WIRING SCOPING CLOSED AS DECISION (OQ-016 residue, 2026-11-02)

Task asked to decide the cell-model shape, then wire the remaining per-cell
completion branches or file a REFUTED row. DECISION: keep the slot-indexed
model; DO NOT wire the T39b item-36/35 branches; REFUTED-ROUTES t271 filed.
Full working notes docs/re/_wip_t271.md S0..S5; keepers
scripts/r271_cellreach.py / r271b_tfdrill.py / r271c_pendctx.py (all RC=0;
outputs work/r1/t271_{cellreach,tfdrill,pendctx}.out).

1. MEASURED REACHABILITY (1074 saves x 66 run dirs, STATE locator law):
   ACTIVE item census has NO 35 and NO 36 — item 35 (Automation) appears in
   ZERO slots anywhere; item 36 (Terraforming) 78 slot-obs, ACTIVE 0. Drill:
   every 36-obs is a PLAYER (owner 0) mid-progress queue on the production
   lineage (t1131 Smorgasbord II/Hope I/Unterwelt I/Crell I; t1255 Sirverei
   III/Unterwelt I), +0x54 == 36, slot word2 bit0 CLEAR, +0x50 low word
   32..48 of COST 50, turn frozen (idle game) — the 10 s ring never spanned
   a completion. ZERO T39b terrain-mutation witnesses corpus-wide.
   Crell II slot62 cls=9 item=38 = pending dig ON a rock cell — rule-D
   consistency re-confirmed at the pending layer.
2. NEW LAW OBSERVED: a pending build RESERVES ITS SLOT — activator-path
   shape: byte1 := item id, word2 bit0 CLEAR (explicit-cell human queue; the
   t44 cargo chain's +0xac/+0xae pair is the same reservation idea). This
   refines the t202b note "the autosave ring never catches pending != 0xFF":
   pending IS observable in idle-turn production captures (turn held -> the
   ring rotates within one turn). +0x4c M4 law untouched (counts slotted
   UPOP; re-attribution of the 140-row M3 residual to pending-UPOP is a
   plausible follow-up census, NOT done here — no closed row re-opened).
3. STATIC UNREACHABILITY of 35/36 in the original's own doctrine [verified
   disasm, work/ai_selector_disasm.txt read verbatim this session]: scorer
   loop 0x3f528..0x3f592 excludes CB (cmp bl,5) AND every row >=
   [0x73e3c]==22 (mov ax,[0x73e3c]; cmp ebx,eax; jge skip) while the loop
   walks 0..0x26; emergency chain FUN_0003fc4c buys only {38,18,19,11} +
   template {12,13,14,15,37} (ai-dossier.md S10). So 35/36 are human-UI-only
   items; the rewrite has no build UI (kBuildOrder documented stand-in).
   [word[0x73e3c] census over saves reads {0: 1074} — the KNOWN t43 static-
   region dump artifact; live 22 measured 4/4 full captures, OQ-014 CLOSED.]
4. PER-SLOT SHIELD BYTE (byte3 := 0 then |= 0xf/0x23<<8 at shield
   completion, T39b generic branch): writes ARE reachable (18 Surface Shield
   1519, 26 Orbital Shield 2743, 27 Orbital Mega Shield 231 active obs;
   19 Surface Mega Shield ZERO — chain-C never fired in captures) but the
   CONSUMER is unmapped — t207
   proved bombard is a fire-and-forget price with no per-ship gunnery
   channel, and the emergency chain reads the +0x59 COUNT, not charges.
   Storing the byte without a consumer = dead state; documented gap,
   OQ-019 family, NOT wired.
5. NUKE (Phase Bomb gizmo 70): unchanged — BLOCKED.md capture-gated entry
   (zero device events in 13 runs; static dead-ends T39e). Re-affirmed: no
   new capture class exists, so no new route this iteration.
6. MID-GAME ROCK-CONSUME (T39a) stays unreachable BY CONSTRUCTION: t29b
   closed the only mid-game terrain mutation routes (item-36 completion +
   world-gen rock event); with 36 unwired-by-decision there is no rock
   writer that can hit a pending build's cell.
7. SHAPE: slot-indexed (cellClasses + itemCells + class-byte rock bit) is
   KEPT — the original's slot array IS a flat member member-array (STATE
   'PLANET SYSTEM OBJECT'), and rule G is the only spatial law; the pinned
   hex-geometry helpers (sizeClassFor/cellActiveNeighbour, t43) serve it
   fully. A 2-D occupancy grid would add no cited law.
8. BANKED FOR A FUTURE TASK (doctrine gap, not per-cell): the AI's orbital
   shipyard-tail template {28,29,30,0,26} (imm 0x89360 inside FUN_0003f758,
   pool 0x67b0) — rewrite's gate models orbitalThreatFor but the template
   tail is NOT-modelled (_wip_t202.md :266, no ship model); corpus AI orbital
   items ARE live (22:1621, 26:2743, 28:2281 active), so the AI DOES buy
   them via that tail.


## T274 — ECONOMY/RESEARCH E2E TEST PIN (2026-11-02): 4 campaign-level regression catchers + 2 banked sim divergences

Deliverable: rewrite/tests/test_econres_t274.cpp (registered in rewrite/CMakeLists.txt;
suite 150 tests, 0 failed). Multi-turn fixtures = seeded seeded campaigns via the
test_campaign loader (the queue row's "watcher JSON scalars" instruction could not be
followed literally: the watcher schema has NO per-planet economy fields — verified
scripts/r1_playcap_watch.py keys are turn/score/selector/rank/ships/ship_raw/relation/
planets_mine only; per-planet law checks therefore run against the sim with vendor-truth
constants cited from this doc — honest-negative on the fixture route, banked here).

Pins (each cited):
1. e2e_income_channel_rates_t274 — channel words are RATES (T56 fact 2): unchanged
   turn-to-turn on every planet with no completion; per-turn buildAcc delta == word IND
   while pending (FUN_00038f68 0x39005/0x3907b); completion turn: acc reset 0,
   built +1, and (acc_prev + ind) >= COST (0x390a3 gate shape).
2. e2e_growth_counter_law_t274 — full counter law per planet per turn (S6c/S6e + T56):
   pop>=cap -> counter:=0 (@0x393f9); else counter += stored-PROS-word +1 iff AI && word<4
   (@0x39319); counter>=50 -> pop += 1 (+1 per built Cloning Plant, t27 item-15 law),
   clamp cap, counter:=0. Conquered planets (owner changed) skip re-seed noise.
3. e2e_build_queue_opening_t274 — t0 nothing queued anywhere; t1 every AI home queued
   (T56(3) opening flip, selector gate IND>0 @0x3f146); opening pick uniform across
   homes; EXACT cadence pin firstTurn==16 for seed 7 (Factory COST 30, home word IND 2:
   tick 15 lands acc on 30 exactly).
4. e2e_research_tier_chain_t274 — 106 rows loaded / queued row always main (<66),
   unowned, prereqs satisfied (FUN_00046d3c legality = tree_->available); variants
   NEVER owned across 240 turns (OQ-013); completion == queued row, one per owner per
   turn max; cumulative injected RES >= runtimeCost(row) at completion (research.md §7
   cost law + RES-stockpile-dump law), stockpile zeroed at completion.

MUTATION-VERIFIED (the task's stated target "catch a regression if buildPhase/research
wiring changes" — proven by 3 single-token mutations of campaign.cpp, each REVERTED):
  * completion gate `>=` -> `>`: e2e_build_queue_opening FAILS (t16 -> t17).
  * growth `+1` boost leg DELETED: e2e_growth_counter FAILS (474 assertion fails).
  * research available(includeVariants=false) -> true: e2e_research_tier_chain FAILS
    (queued variant row caught by q<66; 1270 fails).
  * NOTE (honest negative): the IND-tick mutation class (buildAcc += storedIndFor ->
    += 1) was NOT tried in isolation; pins 1/3 both read the tick, so coverage is
    inferred from pin 3's exact-cadence catch, not measured per-mutation.

BANKED SIM DIVERGENCES (rewrite vs vendor witness; NOT fixed this task, NOT refuted):
  D1 PLAYER QUEUE: T56(3) [verified] the player home stays +0x52=0xFFFF at End Turn
    (manual control; FUN_0003f130 is the AI selector). The rewrite auto-queues
    kBuildOrder for owner 0 — a DOCUMENTED DEFAULT in campaign.cpp buildPhase.
    Rewiring would re-trajectory every seeded pin + PLAYTHROUGH.md; deferred with the
    test comment pointing here.
  D2 AI OPENING ITEM: T56(3) fresh-run witness (n=4, ONE run, thin): opening byte
    +0x54 == 0x01 Agriplot 4/4. The rewrite's need-class scorer (FUN_0003fec4 model)
    opens Factory on 6/6 homes seed 7. The scorer's OPENING-turn column weights are the
    likely gap (need-class roll d66/d35 vs a fresh-world planet); adjudicate only with
    fresh-run selector-session witnesses (drive class — HELD per t273). Test pins
    uniformity + cadence, NOT the Agriplot name.


## t294 — word[+0x16] TEMPLATE SOURCE CLOSED: the 0x744f4 weight rows are FILE-LOADED (planitem.txt), not EXE constants

OQ-016 residue (3) asked whether the 11 terrain weight rows behind
word[+0x16] are a file table or hardcoded constants. ANSWER: FILE TABLE —
the values ship as ASCII decimal text in planitem.txt and the EXE carries NO
initialised copy. Scope note: STATE.md's t294 blurb called word[+0x16] "the
ship-design word"; wrong domain — +0x16 here is the PLANET terrain-row index
(planet stride 0x7b; the ship/lane +0x16 in ships.md:1192 is the visibility
mask, a different field).

1) LOADER LAW [verified raw-asm this session, objdump -D -b binary -m i386
   -M intel over work/ascend_payload.bin]. FUN_00037fc0 (scenario loader,
   opens planitem.txt — the name immediate 0x1cd0 lands on the Watcom string
   pool "planitem.txt" at payload 0x84880, the banked pool-relative law).
   After the lone '#' line the scanner reads plain "%d" integers in order:
     scalar            -> DS:0x66e4  @0x3802c  (vendor value 50: the POP
                          GROWTH counter wrap — S6c's "counter >= 50" constant
                          now has its value SOURCE, not just its consumer)
     11 rows x 4 w     -> 0x744f4 row-major  (record id 0x1ce0; loop
                          0x3801e..0x38067: inner INC-then-store
                          "MOV BYTE [EDX+0x744f3],AL" @0x3805f with
                          EDX=4*row+n, n=1..4 INCLUSIVE -> all four w-slots
                          land verbatim; outer CMP EDI,0xB)
     grid B 5 x 15     -> 0x7445c+15i (record 0x1ce3, 0x38070..0x380a9,
                          base 0x7445b; same INC-first law; DS:0x74458 dword
                          is the T30b "loaded" sentinel — live mid-campaign
                          reads 255,255,255,255, semantics NOT re-derived)
     grid C 5 x 15     -> 0x744a8+15i (record 0x1ce6, 0x380ad..0x380ed)
   This UPGRADES T30b's draft ("[0x744f3 + 1 + 4*row]" — correct, but it read
   as w0-only; the loop fills all 44 bytes) and supersedes nothing else.

2) EXE-CONSTANT HYPOTHESIS DEAD TWO WAYS [verified]: (a) payload is 0x8cc83
   bytes and obj1 data maps at payload 0x82bb0 <-> data-addr 0, so the file
   initialises data addresses only up to ~0xa0d3; 0x744f4 >> that, so the
   table is uninitialised data (BSS) in the image — reading payload
   0x82bb0+0x744f4 is past EOF. (b) IMAGE-WIDE SIB-aware store census (all
   88/C6/89/C7 forms incl. 66-prefix, mod=10 disp32, SIB decoded) with
   disp32 in [0x744f0,0x74520): EXACTLY ONE hit — the loader store @0x3805f.
   No memcpy, no second writer. Boundary note so nobody re-refutes the row
   from T54b: T54b's "preset blocks are EXE constants" verdict covers the
   OTHER pair (21-dword tables 0x88f90/0x88fe4, image-mapped, zero file
   hits); those feed the SPECIAL scenario mode @0x23aaa..0x23ac2, not the
   0x744f4 rows. Why earlier file hunts missed these values: they are ASCII
   TEXT in the file, so packed-byte signature search is blind BY
   CONSTRUCTION (t54b method and this session's first sweep alike).

3) VALUE EQUALITY, three corpora [verified]: planitem.txt (scratch copy
   work/r1/game/planitem.txt, md5 7e77b10c84c563fa91d56a0f9353a03f; the
   rewrite's extracted/ascend00 copy is byte-identical) block after '#':
   scalar 50 @file 0x1c7, weight block 0x1d1..0x269. Parsed 11 rows ==
   the banked runtime census (S10, 13 captures) EXACTLY == LIVE PRODUCTION
   RAM read this session from playcap 58/59/60.sav (B=0x1bf4d8, member
   index B+0x82bb0+0x744f4, 44/44 bytes on all three saves, pointer law).
   Grid C file rows sum 7/11/23/45/73 == live +0x18 census (OQ-014) ==
   live 0x744a8 read the same pass. The per-byte split campaign.cpp:147
   called "not observed" is now OBSERVED (file text + live RAM).

4) THE INDEX ITSELF stays an rng DRAW (no contradiction): per planet
   row = second scenario-init draw rng%11 (0x23a97/IDIV 11, T54b verbatim),
   clamped >=11 -> 2 @0x37e39, stored @0x37e33. The file supplies row
   CONTENTS; the draw picks WHICH row (retracted-R11 stands: save-time
   +0x16 IS the generation row).

5) REWRITE UPGRADE t294: economy.{h,cpp} gain TerrainTables{weights[11][4],
   surfaceBySize[5], popGrowth} + loadTerrainTables() (strict: u8 store law,
   grid-C row sums 1..100) + vendorTerrainTables() (the measured values);
   CampaignConfig.terrain feeds world-gen (campaign.cpp kRows/kSurfaceBySize
   are now cfg reads, campaign.cpp growth wrap uses cfg_.terrain.popGrowth);
   main.cpp loads planitem.txt and injects. Pin file tests/test_terrain_t294.cpp (5 cases:
 terrain_tables_match_measured_runtime_0x744f4;
 terrain_weights_are_consumed_not_hardcoded incl. all-barren-table
 differential + capBase==5 seed law; terrain_surface_grid_is_consumed;
 terrain_pop_growth_scalar_is_consumed; terrain_loader_rejects_out_of_range;
 via exported shim makeCampaignWithTerrain, t291 pattern). MUTATION-VERIFIED: with world-gen reverted to compiled
   constants the three consumption legs fail (96 failed), restored -> 175/0.
   Stock behaviour UNCHANGED (file values == old constants; seeded pins and
   PLAYTHROUGH.md trajectories do not move).

## S-T295 — HOME-STAR DRAW LAW (OQ-016 residue 2 CLOSED, 2026-11-04)
Per race r = 0..races-1 IN RACE ORDER: loop { ONE rng draw (FUN_0007824f LCG
form state*0x41C64E6D+0x3039, out (state>>16)&0x7fff); k = draw % T } until
star k unclaimed (byte[entry+0x14]==0, gate 0x22ee0), then store row_r+0xd =
entry(k) (0x22edd) and mark entry+0x14 := 0x80|(1<<r). UNIFORM rejection
sampling over all T stars; distinct by construction; NO spread geometry.
Evidence: full body disasm FUN_00022ce4 0x22eb4..0x22f55 (work/t295_22ce4.txt;
linear sweeps desync, function-aligned disasm found the +0xd store) + census
scripts/r295_home_draw.py (KEEPER): exact-equal marker 30/30 at turn<=2,
distinct 36/36 lineages, index chi2=31.0 (df=49, crit@.01=74.92). The old
rewrite max-min BFS spread was a documented MISMATCH, now replaced. Stream
interleave vs world-gen UNMEASURED -> rewrite uses isolated homeLcg_
(seed^0x295); closed law = distribution, not stream position. Details:
docs/re/_wip_t295.md S1-S6.

## S-T325 — SHIELD-SLOT BYTE +3 CENSUS + WITNESS NEGATIVE (OQ-016 residue 4, 2026-11-07)
Production ring52.sav (B=0x1bf4d8, turn 1086, untouched — post-run ps verified
Xvfb :9 pid 1461 + production dosbox-x pid 136359 only), full slot census over
ALL records x cap slots (scripts inline, reproducible via
scripts/r325_shield_scan.py shape):
  item 18  word2=0x1   byte+3=0   : 30 slots
  item 26  word2=0x0   byte+3=0   :  1 slot  (the Gridsor I PENDING row)
  item 26  word2=0xf01 byte+3=15  : 43 slots
LAW [verified census]: slot byte +3 is NEVER a per-turn shield progress value
in production state — 44 pending-class observations all read 0; completed rows
read a constant 15 (0xf) alongside word2=0xf01. [inferred] If a per-slot shield
progress law exists it lives outside slot dword +3; any future witness must
watch the whole slot dword / the build-queue struct, not byte +3 (the t325
assignment premise is contradicted for every slot class present).
WITNESS: 4 launches (t329 handoff budget), ZERO reached the shield-completion
turn — att1 stale shape (no drain), att2+att4 BREAK-lottery channel death at
title (t286 law 2 class), att3 killed by two instrument bugs of mine (rgb:- is
headerless raw RGB so the PPM parse always failed; and root-vs-window-rel click
coords — window origin (80,100) confirmed HERE too via content bbox
(80,100)-(716,576)). ABSENCE-ONLY negative: does NOT prove the completion
writer leaves +3 untouched. Residue 4 stays OPEN, instrumentation-class.
REUSABLE ASSETS banked in scripts/r325_shield_session.py: early-arm-at-title
BPLM shape (survived campaign load, ZERO boot fires — t286b blind-free-heap
baseline re-confirmed 3/3); deterministic scratch-heap member address
0x25eb7c resolved IDENTICAL 3/3 sessions; fixed popup drain (ppm:- P6 parse +
root->window-rel (80,100); detector verified offline vs the real attempt-3
Corncob I popup: (406,442) vs expected (408,442)).

S-T326 (2026-11-07, OFFLINE CENSUS — the Phase Bomb residue 1 preflight; zero
capture, production :9 untouched, tool scripts/r326_precensus.py exit 0).
NOTE: economy.md is GENERATED by scripts/gizmo_probe.py (BLOCKED trap) — the
nuke findings bank HERE, not there.
1. KNOWN-TECH MASK FIELD LOCATED (reusable law; from cheat body 0x47828
   verbatim, docs/re/debugflags.md): tech row i per-race owned-mask byte at
   ds:0x7478e + 0x4b*i (save member = B+0x82bb0+that), bit (1<<race); count
   word ds:0x74744 == 66 in play (OQ-013). research.md S6c's "who-researched-
   what lives elsewhere and is still unmapped" is now MAPPED.
2. MEASURED (ring newest 45/52.sav t=1086): row13 Molecular^Explosives (the
   Phase Bomb ResReq, gizmos.txt) mask = 0x05 -> RACES 0 AND 2 ALREADY OWN
   it. The forced-capture recipe's research leg is VACUOUS in the corpus
   save. Prereq-closure 110 in-play edges / 10 violations, all deep-tree rows
   whose chains pass skipped rows (e.g. tech 50 <- 33) => gate is NOT
   strict-AND on this mask reading; mask semantics CORROBORATED-NOT-PROVEN —
   do not wire into the rewrite on this datum alone.
3. cidx-70 (Phase^Bomb, gizmos.txt file order after '#', 76 names) carriage:
   ZERO carriers in 30 ship rows (owner-0 kinds {3:3, 5:8}) — witness-class
   datum, same family as t329's magnetron census.
4. Shipyard(22) ACTIVE slots 30, ALL owner-0, ALL class=1 (ORBITAL); 2
   pending Shipyard builds (Cambria II acc135 / IV acc112). Recipe's "build
   at a Shipyard" is UI-satisfiable; its "surface" framing was sloppy.
5. MODE-1 ARMING MESSAGE CENSUS (whole work/t91_code_disasm.txt):
   `mov edx,0x4d` sole site 0x15454 = ASSERT REPORTER call 0x2a428 (ebx=0x122)
   not a post; 0x4e/0x4f/0x51 zero senders; 0x50 = the three known non-post
   sites (t321 S5). windows.txt SENDMESSAGE census: no value in 77..81.
   msg->mode map re-read verbatim: cmp dx,0x50 @0x1b7cd; below -> 0x1af4e,
   equal -> 0x1b5ba (publish, no mode set), above -> 0x1b7dd mode1.
   BUT see _wip_t326 S5: a second family WRITES 0x4c/0x4d/0x4e as stack
   VALUES (0x17c63/0x17c72/0x17c81 dispatch on BYTE[[edi]+1] in {0x1c,0x1d,
   0x1e}, consumed as an INDEX at 0x17cf8; sibling 0x16147 mov ebx,0x51 after
   clearing [ebp+0xb1]) — semantics unwalked, launch road NOT yet closed.
6. DISPOSITION: residue 1 stays OPEN strict-close (no witness; the census is
   preflight, and the S5 sender family is an unresolved hole). The 4-launch
   forced-capture is GATED behind the zero-capture walk of fn(0x17c54) +
   fn(0x16147) — run it first; only a revive hypothesis justifies launches.

## S-T340 — SHIELD-COMPLETION WRITERS CLOSED (OQ-016 residue 4 CLOSED, 2026-11-08)
ONE-launch witness work/r1/t340-shieldc-20261108-014705 (rc=0, 413 s, tool
scripts/r340_shield_complete_session.py = r325 FIXED chain verbatim + 15 s
whole-array ring sampling). Gridsor I pending item 26 Orbital^Shield acc=30 @
turn 1086, stored IND=6, COST 60. MEASURED LAW (turns.jsonl per-turn diff of
ALL 83 slot dwords + queue words):
1. WHILE PENDING the sole per-turn mover in the whole slot array is the acc
   word (+0x50) += stored IND (+0x44): 30/36/42/48/54 at t1086..1090; every
   slot dword frozen. (Existing acc law 0x39005/0x3907b re-confirmed live.)
2. AT THE COMPLETION BOUNDARY (turn 1091: acc 54+6=60 >= COST 60) exactly the
   completion handler moves the slot: FUN_00038f68 0x3928b
   `or WORD PTR [ebx+eax*4+0x2],dx` with edx=0x0f00 (0x3925b mov edx,0xf;
   0x39260 cmp ch,0x1b -> item 27 gets 0x2300 instead; 0x39288 shl edx,0x8)
   => word2 0x0000 -> 0x0f01 OBSERVED verbatim (slot76 raw 0x00001a01 ->
   0x0f011a01): byte2 01 = built/active (t271 word2-bit0 law), byte3 0x0f=15
   = ONE-TIME completion marker. Preceded by 0x3927a byte3:=0 (silent, writes
   0 over 0); gate into the marker block: slot-record FLAG word bit 0x8
   0x3924c SKIPS the marker block when bit 8 of the gate word is CLEAR
   (je target = 0x39290, the queue-reset tail) => marker requires bit 8 SET;
   gate word layout idx*40 + DS:0x73e46 (code computes 5*idx then *8). AND
   slot >= cells (0x39256 cmp ax,[esi+0x18], jb 0x39290 skips marker —
   surface slots take the reset WITHOUT the 0x0f00 marker [static]).
   RUNTIME VERIFIED: item 26 gate word @DS:0x74256 = 0x8 (bit8 SET; DS base
   linear B+0x82bb0=0x242088, turn-law self-check DS+0x12e10=1093) in
   ring-final — marker path exactly as observed; item 27 word also 0x8;
   item 43 = 0x305 (bit8 clear); item 0 = 0x0.
3. QUEUE RESET tail (fire EIP 0x39290 = first insn after the store):
   +0x52:=0xffff, +0x54 byte:=0xff, +0x50 acc:=0 — observed at t1091
   (acc=0, item word=0). acc then resumes +6/turn t1092 6, t1093 12.
4. WRITER IDENTITY: BPLM 0x25EAF4 fired EXACTLY ONCE whole-session
   (00->0F) at EIP-linear 0x1f86e0 -> file 0x39290 = eip-(B-H) with
   B=0x1bf4d8, H=0x88;
   inside FUN_00038f68 (0x38f68..0x394d8, functions_full.tsv); fire regs
   esi=0x270c66 = Gridsor I record linear VERIFIED vs ring-final
   (physical 0x270cee-0x88), eax=0x4c=76=slot, edx=0xf00. Static store census
   scripts/r340_slot_writers.py: FOUR slot-array *4 stores in the fn —
   0x39164 (dig free, byte1:=ff), 0x391ce (dig word2:=0), 0x3920d (word2 |=2),
   0x3928b (completion |= dx) — the shield completion used 0x3928b.
5. NEW OBSERVATION (named, NOT decoded — candidate residue (6)): at the SAME
   boundary slot43 byte1 0xff->0x00 and ring-final shows queue +0x52=43,
   +0x54=0: item 0 FACTORY auto-RESERVED (t271 reservation pattern) on the
   HUMAN planet at completion with no UI click. Selector-caller law 0x3ead6
   says the AI selector runs queue-empty-only; whether it (or a
   completion-tail auto-queue) reserves Factory on player planets is
   UNMEASURED — the buildPhase comment's "no auto selector on player
   planets" claim needs a witness before it can stand against this.
6. t325 CENSUS EXPLAINED: byte+3==0 on all 44 pending rows (marker written
   only at completion) and constant 15 on 43 completed rows (one-time 0x0f
   marker) — byte+3 was NEVER a progress counter; residue-(4) premise dead,
   row CLOSED. t325's four zero-fire launches were an INSTRUMENT bug
   (pre-fix headerless popup detector), not the game: this session's drain
   closed 23 popups (7 drain calls) of the exact class that stalled t325
   (S1/_wip_t340).
MEMDUMPBIN pitfall banked: `MEMDUMPBIN 0000:<8hex-linear> len file` ->
"Invalid memory dump arguments" on this build (seg:off form wants different
syntax); EXEC EV reads work fine. Rewrite: buildPhase (campaign.cpp:1012)
models acc+=IND/completion/reset correctly (t340 CONFIRMS); comment now
cites 0x3928b/0x39290 + this witness; no code delta (rewrite keeps no
word2 slot-state model; none required by the channel law).

## S-T341 — FACTORY AUTO-RESOLVE RESIDUE CLOSED AS A MISATTRIBUTION
## (candidate OQ-016 residue-(6); zero capture; 2026-11-08)
Ground truth = t340 run ring-final (work/r1/t340-shieldc-20261108-014705),
re-read offline via IL.find_records + scripts/r341_dis.py /
r341_queue_writers.py / r341_writer_paths.py (all exit 0;
work/r341_queue_writers.out). FINDINGS:
1. OWNER CORRECTION (decisive): Gridsor I owner byte [base+0x57]==NAME+0x33
   (t248 owner law, selfplay.md) = 1 (AI race) in ALL 20 ring saves — NOT
   the human (ds:0x7458e=0, ds:0x10ba4=0). Named-pool owner census
   {0:80,1:11,2:13,255:41}; owner-0 count 80 == t248 PROOF 2 t1086 EXACT.
   The t340 S-T340 clause-5 "auto-reserved on the HUMAN planet" is VOID;
   the observed re-queue is the AI selector doing its banked job.
2. TURN-TAIL ORDER (fn 0x24f24 verbatim 0x2503c..0x250a5): loop A calls
   FUN_00038f68 per planet BEFORE loop B calls FUN_0003e6e0 per race row
   (local row skipped in-loop, called after at 0x250a5) — completion-reset
   then AI re-queue in one boundary, exactly as t340 measured.
3. LOCAL-RACE GATE (0x3eabf..0x3eacd verbatim): the selector FUN_0003f130
   runs on a LOCAL-race planet iff [p+0x5a]!=0; all 104 owned planets read
   [p+0x5a]=0 MEASURED -> human planets are NEVER selector-fed in this
   capture class. 13 owner-0 empty-queue planets at t1086 stayed empty at
   t1093 (13/13 over 7 turns). *** LAW: the vendor never auto-queues a
   build for the human player; player build order is UI-driven. *** The rewrite comment at
   rewrite/src/game/campaign.cpp buildPhase now cites this witness (no code
   delta — the documented default stands MEASURED, upgrade class).
4. WRITER CENSUS CLOSED: the ONLY in-image store of the planet queue pair
   (+0x52 WORD cell / +0x54 BYTE item) is fn 0x38840 0x38af5..0x38b26
   (cmd1/cmd2 arm), reached by the 0x38818->0x3875c->0x38718->0x38753 chain
   (17 direct callers + UI fn 0x3aa0a at 0x3ae99) and the selector legs
   0x3f1f6/0x3f2ff/0x3f403/0x3f4c7; resets at 0x37f8d/0x3a153/0x39290; the
   0x3a596.. block is the record COPY ctor, not a queue op. Slot43 byte1
   ff->0x00 == writer store byte1:=item(0) verbatim (0x38b1b, item!=0x23).
5. PICK CONSISTENCY: item 0 flag 0x0 COST 30 (gate word DS:0x73e46),
   Gridsor I IND=6 (ratio 5 < 70 no abort), item 0 ABSENT from its 76-slot
   array -> absent-item-first-pass in table order (t28 pick law 0x3f6a7)
   picks Factory DETERMINISTICALLY; cell 43 = random-legal-cell picker
   (rng). AI empty-queue non-fires (Shlupp II/III, Sarsaparilla I, Feculon
   I, all pop==cap, IND 6-7) are t28 over-cap-path consistent, not counter-
   examples.
6. EVENT-15 (completion tail producer 0x3939b): consumer arm {0,1,2,15} =
   EVENTWIN refresh ONLY (aicode.md S7.1 banked t102) — cannot queue builds.

## S-T342 — RESIDUE-(5) "HUMAN BUILD-ORDER MINUTIAE" DISPOSITIONED
## PLAYER-INPUT CLASS (corpus census, zero capture, 2026-11-08)

Instrument scripts/r342_queue_census.py (exit 0; work/r342_census_pinned.out
= the assignment corpus: production work/r1/playcap t1086 + bank-t1254 t1254
+ t340 ring-final t1086..1093; playcap/caps EMPTY — honest negative).
Heap-record law t33 + owner byte +0x57 (t248) + queue pair +0x52/+0x54 +
acc +0x50 + gate flags DS+0x73e40+0x28*idx (+6 flags, +8 COST, S8 verbatim).

1. MEASURED: 4891 owner-0 PENDING queue rows across 60 saves. Item
   histogram {0:299, 1:100, 6:1679, 7:180, 8:448, 21:20, 23:40, 26:60,
   27:240, 28:59, 30:180, 33:40, 34:880, 35:266, 36:360, 38:40} — every id
   a real item-table entry; [p+0x5a]==0 in 4891/4891; netplay ds:0x10ba4==0
   and local ds:0x7458e==0 in 60/60. => the t341 selector gate
   (0x3eabf..0x3eacd) statically excludes FUN_0003f130 from EVERY observed
   pending human row.
2. TRANSITIONS (turn-sorted adjacent saves, per-planet): owner-0 PROGRESS
   247, DRAIN 8, FRESH-QUEUE/SAME-ITEM-REQUEUE/NEW-ITEM 0,
   complete-then-requeue 0. POSITIVE CONTROL on the same instrument (AI
   rows): 3 boundary re-queues fire — Gridsor I t1090->1091 (item 26 acc
   54+IND6 >= COST 60 -> item 0 queued), Arcturus I (item 8 154+11>=160 ->
   item 20), Sarsaparilla III (item 20 114+6>=120 -> item 8). The vendor
   signature EXISTS in the data and NEVER appears on owner-0 planets.
   All 8 owner-0 DRAINs are completions with slot word2 bit0 SET next save
   (item 35 -> word2 0x3 = Automation |=2 verbatim) and queue 0xffff/0xff
   next save: human completion drains to EMPTY and waits for a click.
3. EVERY apparent anomaly collapses to a banked law (no residue-(7)):
   (a) cell==0xffff rows are flag-bit1 items {31,32,33,34,37} (t341 S1
   writer law: bit1 SET keeps 0xffff); (b) cell>=cells rows are ORBIT slots
   (cap=cells+10; t340 marker-skip law) — items 23/26/27/28/30 only;
   (c) acc>COST rows are ONLY governor values 33/34/35 (COST word==1;
   acc keeps +IND/turn while the governor sits in +0x54 — Mukwonago I
   45->60->75 at IND 15; t45 branch law 0x38e00/0x38e0b/0x38e16 fires each
   recalc, income-law S14) plus the bank-t1254 frozen ship rows (item 23
   COST = ship-design value per S8, slot word2 bit0 CLEAR, all 20 saves the
   SAME turn t1254).
4. UI-COMMAND LEG (writer identification for every class): fn 0x3aa0a
   (planet-window command fn; window record ds:0x43508) calls the sole
   queue writer 0x38840 at 0x3b0d1 (colonize: owner:=, pop:=2 — t248 law),
   0x3d887 (ship-design via 0x396cc), 0x3b349/0x3b411/0x3b482/0x3c9fc/
   0x3ca44/0x3daa9 (queue-edit arms); fn 0x3a174 at 0x3a3f0/0x3a455
   (demolish/rebuild, slot byte 0x12/0x13 + active-bit gates); 0x3ae99
   (via 0x38818) is gated on ds:0x10ba0 (nougat debug flag) — debug-only.
   Governor values 33/34/35 are written by the mode-3 cell-SELECT path
   (S14: "§413 mode 3 writes +0x54 := item idx"). No non-UI writer of a
   pending human row exists in-image (t341 writer census).

DISPOSITION: residue-(5) is PLAYER-INPUT CLASS — every pending owner-0 row
in the corpus is explainable as (a) an ordinary UI construction order,
(b) a governor selection, or (c) a frozen ship build; the vendor-selector
signature is measurably absent (0/247+8 transitions, positive control 3/3).
FULL-CORPUS PASS (--all, same tool, exit 0, work/r342_census_all.out):
3324 saves, 144,302 owner-0 pending rows, [p+0x5a]==0 144302/144302,
netplay==0 3324/3324, owner-0 PROGRESS 3955 / DRAIN 138 /
complete-then-requeue 0 vs AI control 180 re-queues; the only flagged rows
beyond the three law-classes are the t27 ship-design-cost class (364 rows,
all item 23). NO counterexample anywhere.
No missing vendor law for human build order; nothing for the rewrite to
change (buildPhase comment upgraded to cite this corpus witness). Row
movement per D3 = user adjudication (the row's residue list is exhausted:
(1) cited-dead x8 legs, (2)(3)(4) CLOSED, (6) CLOSED as misattribution).


## S-T345 — SLOT MARKER BYTE: UNION LAW CLOSED MEASUREMENT-WISE (OQ-016 residue-4 follow-through, 2026-11-09)
Working detail docs/re/_wip_t345.md S0-S10; keeper tools scripts/r345_gate_word_census.py
(exit 0, work/r345_gate_census.out) + scripts/r345_marker_census.py (exit 0,
work/r345_marker_census.out). Zero captures — offline corpus + disasm only.
THE LAW (slot word2 = (MARKER << 8) | ACTIVE-bit; every writer/consumer cited):
1. GATE POPULATION MEASURED: runtime item-table FLAGS word (+6, pointer law
   B+0x82BB0+0x73E40+idx*0x28) has bit 0x8 SET EXACTLY on items {18,19,26,27}
   and bit 0x4 exactly on {17,28,29,30} — 48/48 saves, every row single-valued.
   Static bytes at Ghidra 0x73e40 are code-shaped garbage (t74 law firsthand).
   Item 23 (Ship) flags=0x0000 -> ship completions NEVER take the completion
   marker. The rewrite's shieldThreatFor flags&8 / orbitalThreatFor flags&4
   item sets are now RUNTIME-verified (were file-file cited).
2. WRITER CENSUS EXHAUSTIVE: `*1+0x3` form = 1 site (0x3927a, completion);
   `*4+0x2` form = 27 sites, all classified. Completion marker writer 0x3928b
   (15 / 35 for item 27) gated gate-bit8 AND cell >= +0x18; SETTER fn 0x39760
   (pair of getter 0x396cc) writes word2 = (word2&0xff) | (ship_idx << 8),
   orbital-only (assert 0x40f cell >= +0x18), callers 0x3987c (ship-assign:
   finds free orbital cell, byte1:=0x17, word2:=1, then stamps), 0x3b860,
   0x3f87b. Clears: 0x391ce/0x21f37 word2:=0; 0x3ca2c bit0-only (marker kept).
3. CONSUMER: getter 0x396cc resolves marker -> ship record 0x3a095+marker*0x162
   (asserts marker < 0x6b, rec+0x54 hi16 != -1). ALL 25 call sites gate slot
   byte1 == 0x17 -> THE GETTER NEVER RUNS ON SHIELD SLOTS; the constants 15/35
   are functionally INERT one-time completion markers (t340 reading HOLDS).
4. CORPUS CIRCLE: item-23 slot rows carry 17 DISTINCT byte3 values (per-ship
   index, NOT constant); 360/360 ACTIVE ship rows resolve to a ship record with
   owner == planet owner, +0x59 == planet record ptr (guest-phys, +0x88 law),
   +0x58 == 3. Shield contrast 60 saves: item 18 1800 rows byte3 ALWAYS 0
   (surface skip); item 26 2932 marker15 + 108 marker0-uncompleted; item 27 180
   marker35 + 240 marker0; zero dangling. (Count-correlation honest note:
   4 run lineages — "rec15/35 always valid" is 4 independent data points.)
5. REWRITE DISPOSITION (the t345 question): measurement is SUFFICIENT, code
   site is NOT — the rewrite carries no per-ship build-slot state (fleet_
   launch abstraction), so the marker union has nowhere to live until the
   OQ-019 per-ship model lands. NO code delta this iteration (pre-authorised:
   insufficient -> bank, change no code). residue-(4) stays CLOSED as a law
   question; OQ-016 row movement remains D3 user adjudication.

## tPL-D1 HOME-PLANET-BY-RACE TABLE LAW (D26; CLOSED MEASURED 2026-11-24)

Working log docs/re/_wip_tPLD1.md P1-P5; tools scripts/tpld1_homecap_census.py
+ tpld1_race_join.py + tpld1_spec_home.py (outputs work/r1/tpld1_*.out).

LAW (fixed TABLE, not RNG-at-seed) [MEASURED 85/85 homes, 26 independent
fresh lineages (r1ad-*/r1deep-*), earliest in-game save each, template saves
excluded by the t270 name set]:
  T1 = payload 0x88f90, 21 u32 = (4,4,3,4,3,4,3,3,4,3,3,3,4,4,4,3,4,3,2,3,3)
       == HOME planet SIZE-CLASS index into surfaceBySize {7,11,23,45,73},
       keyed by SPECNUM: T1[spec]==home size idx 85/85 (Chamachies spec19 ->
       3 -> 45 cells 6/6; Minions spec0 -> 4 -> 73 17/17; Chronomyst spec18
       -> 2 -> 23 2/2).
  T2 = payload 0x88fe4, 21 u32 = (5,1,1,6,3,2,8,6,4,4,10,2,7,8,9,7,3,5,3,7,9)
       == HOME planet terrain weight row (+0x16): T2[spec]==home +0x16 85/85.
  NON-HOME planets span the full rng distribution (barren share 47.2% vs
  home 36.0%; sizes 0..73) — the table path is HOME-ONLY. Home nb, barren
  pattern and CB cell stay rng (nb varies run-to-run within the row shares).
  No special HOME capBase seed: cap55==nb/3+5 on 144/144 home worlds (P1).

KEYING CORRECTION to t30 (supersedes its read of the index operand, t30's
table VALUES and copy sites stand): t30 read `MOV DL,[EAX+7]` @0x23aeb as
byte[STAR+7] cluster. Star record idx is the u32 @base+4 (t270 [verified]),
so byte+7 is 0 for every star — a star-keyed read could not produce the
per-SPEC constancy measured here (race-row functional scan: the ONLY
home-size-functional row bytes are +0x07==specnum, +0x1a3==specnum copy,
+0x1cd==NEG_PLAYER_TURNS). EAX is the race row; the tables are specnum-keyed.
The t30 "special mode" gate ([ESP+0x108]==0 && scenario-index match
@0x23aaa..0x23ac2) is NOT resolved; the shipped-scenario measurement IS the
table path in 26/26 fresh games [verified], so the gate presumably holds for
the shipped scenario (normal new-game) [inferred].

D26 DISPOSITION: both complaint halves explained — "wrong art" and "wrong
max population" are one bug: the port drew home size class rng%5, giving
Chamachies homes of 7/11/73 cells instead of the vendor's constant 45; the
different nb then shifts capBase = nb/3+5 (45 cells -> 16-17 typical vs the
rng sizes' 5-29). PORT: campaign.cpp terrain loop consumes kHomeSizeIdx/
kHomeTerrainRow for every species-owned home (pickHomeStars moved above the
loop; owner->specnum = the documented default roster mapping shared with
main.cpp/speciesmenu.cpp). Human player (-1) keeps the rng path — documented
DEFAULT, no vendor capture of a species-less game exists. Pins
tests/test_homeplanets_tpld1.cpp x4 (table verbatim + Chamachies 45/row-7 +
capBase law on homes across 5 seeds + AI-species table + human rng
anti-vacuity); mutant M-D1 (T1[19] 3->0) CAUGHT by 6 checks. test_species
cornucopia skip-leg fixture updated: an AI home can no longer rng-roll row
10, so the premise is forced directly (terrainRow=10 on both campaigns'
owner-1 home; the skip leg itself unchanged and still mutation-meaningful).

## tRS-V2w RESEARCH APPLY + FRELOADER LAW (2026-11-25; disasm work/tRSV2w_46aec.asm)

FUN_00046aec (turn call site 0x25028 mov eax,0x74744 / 0x2502f call; the
t91-banked site) is the per-turn RESEARCH ACCUMULATOR WRITER — the field
identity 0x74744+0x1d5c == 0x764a0 (t91) makes its target the same word
the S9 disk-fill law reads (docs/re/research.md S9(e)).

  BUCKET REBUILD (0x46b01..0x46b88): per-race RES bucket is rebuilt from
  ZERO each turn (0x46b0d clears the race array; 0x46b24 rebuild loop) =
  sum of word[planet+0x46] over that race's planets (0x46b80/0x46b84),
  plus +1 PER PLANET iff owner != current-turn player ([0x7458e]) AND
  byte[0x13bc4] == 2 AND that planet's RES word < 15 (0x46b5b..0x46b77 —
  the gate reads word[+0x46] BEFORE the sum, so a RES-0 planet passes).
  Live byte == 1 in 20/20 playcap saves (combat.md S278) => the freeloader
  term is DEAD in the shipped scenario; wired in the port behind cfg_.govByte.

  APPLY (0x46bcd..0x46c1b): if bucket == 0 -> je 0x46c02 adds NOTHING;
  else progress word[0x764a0 + 2*row] += TRUNC((bucket+1)^0.85) — the
  immediates 0x3feb3333:0x33333333 pushed at 0x46bdc/0x46be5 ARE the double
  0.85, pow 0x78a90, frndint-CHOP helper 0x76e08, fistp 0x46bfe. Same
  (v+1)^0.85 floor shape as the IND display law (T34 above); the bucket is
  CONSUMED either way. Completion cmp progress >= word[rec+0x3e] (the
  OQ-013 runtime cost) -> owned mask bytes +0x4a/+0x4b |= 1<<race, target
  word 0x76492[race] := 0xffff, progress := 0, event 0x55a60 iff human
  (0x46c7e). Target == 0xffff -> progress := 0 EVERY turn (0x46b90).

  CONSEQUENCE for the tRS-V2p "player income defect": NOT a defect. The
  shipped-scenario home world's RES channel is 0 (T34: +0x46 = raw
  accumulator, no grant; Colony Base RES file field 0), the freeloader is
  gov-gated off, so the player's research bucket reads 0 until a RES-field
  item (Laboratory) completes — MEASURED --dbg-res headless seed 5: bucket
  0 add 0 prog 0 for t1..t117, bucket 1 from t118 (kBuildOrder Factory,
  Factory, Laboratory on the IND-grant chain). The port's REAL delta was
  the RAW add (techProgress += res[o], pre-fix campaign.cpp:1514): it
  over-accrued for every bucket >= 2 (raw 4 vs law 3; raw 15 vs law 10).

  REWRITE UPGRADE: campaign.cpp researchProgressAdd() + resFreeloaderAdd()
  (pure, cited headers), researchPhase applies researchProgressAdd(res[o]),
  incomeAndGrow carries the gov-gated freeloader; instrument --dbg-res
  (main.cpp both build paths + Begin rebuild). Pins tests/
  test_resapply_trsv2w.cpp x4, mutation-verified M1 pow->raw / M2 +0.5
  round / M3 < -> <= / M4 zero-gate removal ALL CAUGHT, restored md5
  975edeae2b5e7c5a5c3b37d2b08495b5 (md5sum -c OK), suite 538/538. Gate campaign seed 2024 remains
  FINITE (Extinct t303 re-captured into docs/PLAYTHROUGH.md). SEAM
  TRSV2w-A: the port KEEPS progress across a re-queue; vendor zeroes it
  whenever the target word reads 0xffff (0x46b90 leg unmodelled).

## tBUILD-LOCK FREE-POP STARVATION LAW (D34; CLOSED MEASURED 2026-11-27)

User symptom: "it won't let me build any more structures after [the
factory]". MEASURED END TO END — the lock is the vendor's own free-pop
economy on the pop-2 home world, reproduced identically by the port; NO
port defect exists in any leg.

- +0x4c PENDING LAW MEASURED (scripts/_probe_tbuildlock_pending.py, 15
  r1deep/r1 runs): over ALL 280 banked samples with pending(+0x54) != 0xff,
  used(+0x4c) == ACTIVE-UPOP-sum + UPOP(pending) — 280/280; the exclusive
  alternative used==ACTIVE-UPOP scores 0/280. The checker leg-B addback
  (0x383b3) therefore nets the ORDER budget pop - used(+0x4c) to
  pop - ACTIVE-used: EXACTLY the port expression (planetview.cpp:99-101).
  240/280 show used == pop WITH a pending order (AI homes queueing
  Factory/Agriplot at pop 2): the vendor runs colonies at FREE-POP ZERO
  during a build; a concurrent second order is the vendor's own 0x388e2/
  0x388f7 silent-reject shape. [verified]
- LOCK SHAPE (replay probe rewrite/tests/probe_tbuildlock.cpp, seed 2024,
  vendor data): home pop 2, CB UPOP 1 + Factory UPOP 1 == pop from
  completion (t=30) onward: projectOptionsFor(-1) EMPTY, popup ids "51"
  only (the vendor single-button "OK" path, planetwin.cpp 0x3d684), every
  orderProject rejects. REQUIRES and placement are LEGAL throughout — the
  refusal is the pop leg alone (pin buildlock_is_pop_leg_not_requires_tbl1).
- UNLOCK CADENCE MEASURED: player-home +0x48 word == 1 on 298/298 banked
  player-owned samples; growth counter += word (+1 more for NON-player owner
  when word<4 — the corpus transitions below), wrap DAT_000066e4=50. LIVE
  pop transitions 4/4 (r1deep-20261007-224831, Hannibal III/Albireo I/
  Phoebe I/Vernunft I): pop 3->4 counter 48->0 between turns 40-41 == the
  +2 AI cadence exactly. No player-home step exists by turn 42 in ANY banked
  run; word-1 cadence => pop 2->3 at ~turn 50 (replay: t=50). The moment
  free-pop >= 1 the list re-arms (5 rows) and the second structure orders
  and BUILDS (pin second_structure_growth_law_tbl1; suite 635->637,
  MUTATION 3/3 CAUGHT: M1 order-gate leg removed 3 fails, M2 fill-list leg
  removed 35 fails, M3 growth accrual removed 571 fails).
- MITIGATION IS THE VENDOR'S OWN: Agriplot first (PROS 2 -> display word 3)
  pulls the pop step to t=37 (replay); the AI homes queue Agriplot at pop 2
  for exactly this (pend==1 census 180/280).
- OWNER-BYTE PITFALL BANKED: the planet-record owner byte is name+0x33 ==
  record+0x57 (savegame.md:123), NOT +0x12; scripts/r1_pros_growth.py:70
  filters on +0x12==0xFF which is vacuous (+0x12 is inside the channel-word
  region). Census here used +0x57.
- CODE SITE: no delta — the port already implements this law (orderProject
  0x388f7 gate, projectOptionsFor leg B, growth pass campaign.cpp:1071-1084).
  The port's kBuildOrder auto-queue for owner 0 was DELETED tHUMANBUILD-1
  (2026-11-29, D37 item 1 — see S-THB1 below); the human queue arms ONLY via
  orderProject. UX question (whether to keep the vendor's ~50-turn
  starvation) is a USER ruling, queued in DECISIONS.md — NOT a strict-close
  item.

## S-THB1 — HUMAN AUTO-BUILD STAND-IN REMOVED (tHUMANBUILD-1, 2026-11-29)

D37 playtest 4 user law verbatim: "Then I manually select the next project -
it shouldn't auto-build for the human player." The port's kBuildOrder table
(campaign.cpp:29 old) ran the human branch of the selector region
(`if (!aiPick)`), auto-queuing Factory x2 / Laboratory / Agriplot x2 /
Shipyard with no click — a double violation of the S-T341/S-T342 law above
AND of the user law. LANDED: `if (!aiPick) continue;` at the pick site
(vendor shape: FUN_0003ea54's +0x5a gate means the selector is never even
entered on human planets; our loop keeps running the pre-selector
growth/notice legs since the tEVENTS notices depend on them, but the PICK is
empty by law). kBuildOrder deleted (zero consumers after the change — the AI
channel is t201 emergency + need-class scorer + tAI-LAUNCH shipyard branch).
PINS test_humanbuild_thb1.cpp (H1 no-click 200t: pendingItem -1 every turn,
items +0; H2 AI positive control armed 200/200 turns, AI items gained;
H3 orderProject arms + 0x388e2 concurrent-order rejects; H4 completion then
200t no re-arm). MUTATION 6/6 CAUGHT (scripts/thb1_mutate.sh; skip inverted,
human re-arms every idle turn, aiPick identity flipped, 0x388e2 removed,
0x38922 removed, completion re-queues), restore md5 d5769af4c9821b4943e5361
b924063a1 verified. Fixtures needing a player economy now PLAY THE CLICKS
via tests/human_clicks.h (Factory -> Laboratory through orderProject —
test-side policy standing in for a live player, NOT engine law):
test_campaign t495 / test_species / test_ships / test_researchview t408.
TRAJECTORY CONSEQUENCE (honest): the headless bot is now a PASSIVE player —
seed 2024 Extinct t604 -> t405, seed 23 t497 -> t1224, seed 13 t536 -> t654
(PLAYTHROUGH.md regenerated 2026-11-29; all FINITE). The gate 3l '^VICTORY '
grep still passes; there is no headless Control exemplar (pre-existing
tAI-LAUNCH finding, unchanged — a passive player cannot flood 34/50).

## tGROW-1 LIVE VENDOR GROWTH WITNESS (2026-11-30) — S6b cadence CONFIRMED
## END-TO-END ON THE PLAYER HOME; storedProsFor faithful; KEEP-vs-SOFTEN =
## user ruling D39

D35 provisional flag said the a28bc31 build-lock closure replayed OUR law and
never witnessed the VENDOR's player-home cadence. Witnessed now (full detail
docs/re/_wip_tGROW1.md):

- Fresh vendor campaign (r1ad-20261130-022410, golden-tour entry, random map,
  player home "Crell III"), driven turn 0->55 with per-turn popup drain and
  turn-verified End-Turn presses (scripts/tGROW1_drive.py; 55 advances, 0
  stalls; screen witness artifacts/tGROW1_witness_t55.png day 00055).
- RAM at t55 (pointer law; current-player byte ds:0x7458e == 0):
  PLAYER HOME Crell III pop(+0x42)=3, stored PROS word(+0x48)=1,
  growth counter(+0x4e)=5, cap 27, used 1.
  AI homes (own 1..4): pop 4, word 2, counter 42, used 3.
- Run-1 (r1ad-20261130-020233, turns 0..3, 10 checkpoints,
  scripts/tGROW1_census.py): player-home counter trajectory 0,1,2,-,3,-
  == +1/turn accrual with S6c freeze boundaries; counter-delta histogram
  over all owned planets {(1,1):3,(1,2):6,(1,3):6} — no planet accrues >=4.
- CONSEQUENCE (the D35 question answered at measurement): the vendor player
  home steps pop EXACTLY ONCE in 55 turns (2->3 at ~turn 50: +1/turn x 50
  threshold, counter 5 at t55 closes the window; the wrap turn itself is
  outside the 20-slot ring, honestly inferred from the DIRECTLY witnessed
  +1/turn cadence). AI homes, +2..+3/turn (alien boost, S6b), reached pop 4.
  The vendor's own early-game starvation is REAL, not our modelling error:
  storedProsFor (grant floor 1, pop>>2 deduction) and the 50-wrap reproduce
  the live vendor numbers on the exact state D34/D36 complained about.
- The player-vs-AI asymmetry is live-confirmed: `o != kPlayer && pros < 4`
  (campaign.cpp incomeAndGrow) matches the +1 boost leg at 0x3933b.
- NO code change. Whether to keep the vendor starvation in the rewrite is
  USER RULING D39 (docs/DECISIONS.md); tBUILD-LOCK closure a28bc31 is no
  longer provisional in its VENDOR-LAW half.

## tSYSSCR-13 TERRAFORMING COMPLETION WIRED + HOME-ORBIT MEASURED (2026-12-04)

(A) T39b ITEM-36 BRANCH WIRED (t271 reopen condition (a) satisfied). The
human build-order UI shipped (t406 PROJECT SET + tPLACE-1 cell click ->
ui.cpp orderProject), which is exactly the reopen condition REFUTED-ROUTES
t271 set for wiring the T39b completion branch table. Wired slice (port
campaign.cpp buildPhase completion tail + drawItemCell): item 36
Terraforming completion per T39b — slot byte1 := 0xFF (slot freed, NOTHING
built; same consume shape as dig-38 0x39164) and byte0 := 1 (barren cell
BECOMES class 1). Cell = ordered +0x52 (tPLACE-1) else the picker; picker
leg for item 36 = checker 0x38554 legality (EMPTY BARREN SURFACE cells,
class 0; rule-G adjacency APPLIES — the 0x385f6/0x385ff exemptions are items
5/35 only). Degenerate no-legal-cell: build consumed, nothing mutated (slot
0xffff write no-ops, FUN_00038718 t42 precedent) [documented default].
NOT wired (size-up verdicts, this session): item-35 Automation word2|=2 +
FUN_0x394d8 0x39545 x3-days consumer needs per-SLOT word state (port items
are a vector, not the vendor slot array; the x3 leg keys slot-word == +0x52)
— named, deferred; generic flag&8 shield byte: T271 S4 no-consumer decision
stands; T39a mid-game rock-consume: NOT portable (T271 S6 — with 36 mutating
to class 1 there is still no mid-game ROCK writer). Pins
tests/test_terraform_tsysscr13.cpp x3 (ordered-cell mutation + consumed +
1:1 itemCells; picker barren-only with exactly-one barren->1 transition;
wiring text-pin). Mutation scripts/tSYSSCR13_mutate.py M1 branch-dropped /
M2 consume-dropped / M3 wrong-class / M4 picker-leg / M5 ordered-leg.

(B) HOME-PLANET ORBIT LAW MEASURED (scripts/tSYSSCR13_homeorbit.py,
work/r1/tSYSSCR13_homeorbit.out): at turn<=2 (pre-colonisation, so the
race's ONLY owned planet at its home star IS the home planet; 29/30 rows,
1 violation listed r1deep-20261005-233706 race1 nmine=2), the home-planet
orbit index is UNIFORM over 1..nplanets — observed {1:12,2:6,3:6,4:4,5:1}
vs uniform-over-nplanets expectation {14.28,6.28,4.78,2.45,1.2}, chi2=1.7
df=4 crit@.01=13.28 NOT REJECTED. This MEASURES the 0x239af k = rng %
nplanets static reading (t295 docstring) that the all-turns P4 histogram
({1:93,...}) had masked via the mine[0]-is-lowest-owned-ORBIT colonisation
confound. Home-STAR census re-run clean: distinct 46/46, own-byte exact
30/30 at turn<=2, index chi2=36.5 < 74.92 (work/r1/tSYSSCR13_home_draw.out).
PORT DELTA NAMED NOT LANDED: the port's home planet is always orbit I
(planets_[0]); the orbit index carries zero sim surface under the per-star
PlanetState model (naming-only) — queued candidate, no gameplay effect.
[SUPERSEDED tSYSSCR-16: delta LANDED — see S-TSYSSCR16 below.]

## tSYSSCR-14 — AUTOMATION x3 COST LAW CLOSED + WIRED (2026-12-04)

S8's sentence "FUN_000394d8 ... item 23 (Ship) costing the ship-design value
(FUN_000396cc/FUN_0a41c) and TRIPLED when the queried cell == +0x52"
CONFLATED two separate branches of the resolver. CORRECTED (verbatim bytes,
work/r331_disasm.txt 0x394d8..0x39556, work/ascend_restored.bin file offset
0x394d8 == VA, verified byte-for-byte this session):

  0x394d8 FUN_000394d8(eax = planet record, edx = slot index)
    0x394e4 eax := 0xffff (default return)
    0x394e9 if (slot == 0xffff) -> 0x39553 return 0xffff   [free slot]
    0x394f4 bl := BYTE[[rec+0x10] + slot*4 + 1]            [ITEM ID AT SLOT]
    0x394f8 if (bl == 0xff) -> 0x39553 return 0xffff
    0x394fd if (bl == 0x17) SHIP BRANCH: FUN_000396cc(rec,slot) -> rec;
            [rec+0x58]==2 -> ax := WORD[rec+0x77] (0x39516)
            else FUN_000396cc + FUN_0004a41c (design cost); jmp 0x39545
    0x3952c else ax := WORD[itemIdx*0x14 + 0x73e48]        [TABLE COST u16]
    0x39545 cmp bl, 0x23          <-- 35 = AUTOMATION, NOT Ship (0x17)
    0x39548 jne 0x39553
    0x3954a cmp si, WORD[ecx+0x52]      (edx arg == pending-slot word)
    0x3954e jne 0x39553
    0x39550 imul eax, eax, 3            <-- x3
    0x39553 return
So: item 23 Ship gets the DESIGN cost and is NEVER tripled (the 0x17 branch
jumps into 0x39545 where cmp bl,0x23 fails). Item 35 AUTOMATION gets the
TABLE COST TRIPLED. Item index 35 == Automation is cited by the vendor help
mapping (extracted/ascend00/planhelp.txt:797 "#Automation" -> "help
plitem35", neighbours #Endless^Party->plitem33 / #Scientist^Takeover->
plitem34 / #Terraforming->plitem36) and by the planitem.txt row order
(row 35 "Automation 0 0 0 0 1 1 51 0 255" -> COST 1). Vendor Automation
build therefore costs 3 INDUSTRY / 3 INDUSTRY-DAYS where the raw table says 1.

CALL-SITE CENSUS IS EXHAUSTIVE (`grep -c "call 0x394d8" work/r331_disasm.txt`
== 6): 0x390a3 completion gate (bl := [rec+0x54] pending item, edx :=
[rec+0x52]); 0x39573 FUN_00039558 days helper (bl := [rec+0x54], dx :=
[rec+0x52]); 0x3bf78 and 0x3c669 planet-window paint (ebx preloaded 0xff,
edx = hovered slot, BOTH gated on hovered == [rec+0x52]); 0x3dd8b status-list
row (al := byte1 of the PENDING slot, edx := [rec+0x52]); 0x3e08f the "No
progress is being made" line (0x3e06d skips unless that slot's word2 == 0, so
bl stays 0xff and the x3 leg cannot fire). EVERY site passes edx == [rec+0x52]
=> the `cmp si,[ecx+0x52]` equality is SATISFIED BY CONSTRUCTION everywhere:
the resolver only ever prices the PENDING slot. The statuslist.cpp seam note
"needs the +0x52 slot-word equality state" was a MISLABEL — +0x52 is the
planet-record pending-slot word (port analog pendingCell, shipped tPLACE-1),
not a per-slot word, and no per-slot word vector is needed.

word2 |= 2 (0x3920d, the item-35 COMPLETION write) HAS NO CONSUMER: all 27
slot-word2 accesses in the image read bit0 (`xor ah,ah; and al,1` at 0x38679
0x3869e 0x38d5a 0x38d95 0x38dd0 0x39ae5 0x4ad87 0x509ab), the upper byte
(charge count) at 0x396f2/0x397fa, or the whole word != 0 at 0x3e06d; writers
are 0x21f37/0x391ce (=0), 0x3895e (=1), 0x389aa (|=count<<8), 0x3920d (|=2),
0x3928b (|=shield<<8), 0x3ca2c (and 0xfe), 0x35cd6 (byte=dl). NO bit1 test
exists -> the Automation word2|=2 is DEAD STATE, same class as the T271 S4
shield byte. The tSYSSCR-13 "item-35 needs per-SLOT word state" deferral is
RETIRED by these two censuses: the live Automation law is the x3 COST leg,
keyed on the pending item id, which the port already models.

AI NEVER SEES THE x3: the selector FUN_0003f130 candidate rows are surface
0..21 ([0x73e3c]==22 bound, 0x3f535) plus the named special legs 0x3f7eb
(item 22), 0x3f837 (23 Ship), 0x3f909 (25), 0x3f997 (24); item 35 is never
AI-ordered, and the selector's 70-day abort test 0x3f6eb reads the RAW table
word (0x3f6d8 mov dx,[itemIdx*8+0x73e48]) — never 0x394d8. The x3 is a
human-order-only pricing law.

PORT WIRING (tSYSSCR-14, game::buildCostWord(tableCost,item) = item==35 ?
3*cost : cost, one definition = mutation anchor): the completion gate
buildPhase `ps.buildAcc >= buildCostWord(pend->cost, ps.pendingItem)` (vendor
0x390a3 compares the ACCUMULATOR against the resolver RESULT, so the x3 is
BEHAVIOURAL: 3 turns at IND 1, not display-only) + the three days readouts
(planetview statusDays <- vendor 0x5080d->0x39558; ui.cpp status-list row <-
0x3dd8b; indpopups PlInd KEY-1 <- 0x3dd17 body; projbox projectBoxDays <-
0x3cfa6->0x39558). NOT wired: ship-launch cost legs (item 23 = the 0x17
design branch) and the AI selector 70-day abort (raw table word). SEAM
TPLB2-A CLOSED on the x3 half (the 0x17 ship-design half stays out of scope:
the port never queues item 23 as a planet project). Pins
tests/test_automation_tsysscr14.cpp x4 (law fn value table incl the NOT-x3
ids 23/36/38/34; completion-gate turn count; the three display seams against
a LITERAL 3*COST expectation with a discriminating-fixture guard; wiring
text-pins). Mutation scripts/tSYSSCR14_mutate.py (M1 law passthrough, M2 x3
every item, M3 wrong id 36, M4 gate wiring dropped, M5-M8 each display-site
wiring dropped).

## S-TSYSSCR16 — HOME-ORBIT DRAW LAW CITED + WIRED (tSYSSCR-13(B) delta CLOSED, 2026-12-04)

The tSYSSCR-13(B) delta ("port home planet always orbit I vs vendor uniform
1..nplanets") is CLOSED AS A PORT (branch (a): the draw ORDER turned out to be
citable from the banked disasm — no new capture needed). Function
0x238e6..0x23dfc (work/r331_disasm.txt lines 17080..17420), per STAR RECORD
(outer loop 0x23d89, bound [state+0x3333]>>16 = star count, stride 0x60):

  0x23da4 call 0x7824f; idiv 5; inc edx; clamp<=5   -> nplanets (EVERY record)
  0x23955..0x23973 race-row scan (stride 0x1ee): `cmp ecx,[eax+0xd]` = the
          t295 home-pointer join; match -> [esp+0x108] = race index
  0x239ad `test ecx,ecx / jl 0x239c9`               -> THE K-DRAW IS GATED:
          a star that is NOT a race's home consumes NO draw
  0x239af call 0x7824f; sar edx,0x1f; idiv esi(=n); mov [esp+0xf8],edx
          -> k = rng % nplanets (0-based home-orbit index)
  0x23a86/0x23a97 per-planet size rng%5 / row rng%11 (the S10 draws)
  0x23aaa..0x23af1 THE CONSUMER OF k: `cmp [esp+0xf8], orbit-index / jne skip`,
          on match copies 21 dwords from 0x88f90 + 21 from 0x88fe4 and indexes
          BOTH by `mov dl,[race_row+7]` = SPECNUM -> the tPL-D1 home size/row
          tables. So k selects WHICH ORBIT RECORD of the home star is the home
          world — this site is the tPL-D1 tables' consumer (previously the
          tables were measured statistically 85/85 but their consumer site was
          uncited).

CONSEQUENCE: the vendor's home world is NAMED "X <roman(k+1)>", k uniform over
the star's planets (measured chi2 1.7 < 13.28, n=29, tSYSSCR-13(B)); the port
was always "X I". PORT WIRED (tSYSSCR-16): Campaign::pickHomeOrbits() draws
homeNext() % nplanets(homeStar) per owner on the isolated homeLcg_ stream
right after pickHomeStars (t295 precedent: the DRAW LAW ports — one draw per
home star, modulus = that star's planet count, uniform remainder — the
vendor's stream POSITION across the setup chain stays UNMEASURED, named
non-port); accessor homeOrbitFor(owner) + colonisedOrbit(star) (home orbit on
an owner's home star, else record 0). Display consumers switched from
planets[0]/front() to colonisedOrbit: free-pop event name + Laboratory notice
(campaign.cpp), status-list row key (statuslist.cpp), system-view row
(sysview.cpp), notice goto-planet name (ui.cpp). NAMED NON-PORT REMAINING: the
COLONISED-star orbit index (non-home stars keep record 0 — the vendor
colonisation path draws no orbit index anywhere in 0x238e6..0x23dfc; the
0x239af draw is home-gated, cited above). Pins tests/test_homeorbit_tsysscr16
x4 (domain+spread over 200 seeds — kills the always-orbit-I default;
determinism per seed + cross-seed variation; naming roman(k+1) + status/sysview
row keys agree with colonisedOrbit; wiring text-pins). Mutation
scripts/tSYSSCR16_mutate.py (M1 draw dropped->0, M2 wrong modulus (star count
-> domain violations), M3 accessor pinned 0, M4 statuslist wiring, M5 sysview
wiring M6 notice-goto wiring, M7 both campaign event-name sites).

## S-TSYSSCR17 — COLONISED-ORBIT INDEX LAW CITED: TERRAIN-ARGMAX, NOT A DRAW
(tSYSSCR-16 residual CLOSED AS A LAW; port delta DEFERRED — see PORT below,
2026-12-04)
**TWO CLAIMS IN THIS SECTION ARE SUPERSEDED BY S-TSYSSCR18 (read that one
first): (a) the FUN_0039b28 score reading "class>=2 -> +2, else +1 iff trait"
MISREAD 0x39b3a — the +1 leg is BARREN-ONLY and class-1 scores +1
unconditionally; (b) "trait byte +0x19d == 0 for EVERY owning race" was read
at the WRONG ROW BASE (0x12e10 = the turn counter); at the documented base
0x12e16 the byte is the ability number 0..20 and == 2 (SA_BuildOnBlack) for
the colonising AI in 838 save-star pairs, so the barren leg is LIVE. The
argmax/tie-break/threshold mechanism, the "no draw" conclusion, the branch
refutations (a)(b)(c), and the 58.4% record-0 cost all STAND (S-TSYSSCR18
re-measured them: T1 99.1% overall / 100% per AI race, T2 34.7% -> 67.4%).**

The tSYSSCR-16 named non-port ("colonised non-home stars keep record 0, the
vendor colonisation path draws no orbit index") is now REPLACED by a cited
mechanism: the vendor draws NOTHING — it picks the target planet record at
LAUNCH time by argmax of a terrain score. Cited chain (work/r331_disasm.txt,
banked disasm, no Ghidra spin):

  ARRIVAL (does NOT choose the orbit): 0x41ce3 reads the target planet record
    pointer straight out of the transport record `[transport+0x5e]`, aborts if
    `[planet+0x57] != 0xff` (already owned), then on transport type 3
    (0x41cf9): 0x41d2f call 0x49768(planet,0) planet-count, 0x41d57 call
    0x496e4 (remove from star list), `mov al,[edi]` carrier owner ->
    0x41d64 `mov [ecx+0x57],al` OWNER ASSIGNMENT (record+0x57 == name+0x33,
    the owner-byte pitfall in S6g), pop := 2 at 0x41d5e (`WORD[ecx+0x42]=2`,
    == the t41/t42 ported settlement law), CB picker 0x38818 at 0x41d7b.
  TARGET CHOSEN AT LAUNCH: transport+0x5e is written at 0x40228 from the
    return of FUN_004105c (sole call site 0x4021b).
  FUN_004105c 0x4105c..0x411fe: guard 0x4107c..0x410c5 — if ANY other race
    with relation byte `[state+0x1c0 + r*stride]==3` (ALLIANCE) owns the star
    (`[esi+0x14]` bit r) return 1 = do not colonise an ally's system. Loop
    0x410e3..0x41116 over the star's planet list `[esi+0x46 + i*4]`,
    count `[esi+0x5a]`: candidate iff `[planet+0x57]==0xff` (unowned) AND
    `FUN_0039b28(planet, ebp)` STRICTLY > best (`0x4110d jbe` skips equals ->
    FIRST/lowest-index argmax wins ties). Threshold WORD[esp+0xc] = 30
    (0x41118), halved to 15 by `shr` at 0x411df on the branch taken when the
    owner does NOT already own the star (owner-bit test 0x4112f); accept iff
    best > threshold else return 0 = no target (0x411ec jbe).
  FUN_0039b28 0x39b28..0x39b69 (THE SCORE): walk the planet slot array
    `[rec+0x10]`, count WORD `[rec+0x18]`, per slot dword byte0 = TERRAIN
    CLASS (S6g slot shape): `class >= 2 -> +2`; else `+1 only if ebp != 0`.
    ebp comes from 0x410d1 `setne al` on `[race_row+0x19d] != 2` then `dec`
    -> ebp = -1 (leg live) iff trait byte +0x19d == 2, else 0 (leg dead).

MEASURED (scripts/tSYSSCR17_argmax_endstate.py, 1147 saves = last save of
every banked run + both r1ad checkpoint chains; end-state validation because
the score reads ONLY static terrain bytes):
  * trait byte +0x19d == 0 for EVERY owning race (races 0..4) in every save
    analysed -> the +1 leg is DEAD for all observed races: score = 2 x (cells
    with class >= 2), i.e. a pure rich-terrain count.
  * T1 (owner holds EXACTLY ONE planet at a NON-home star = first
    colonisation; candidate set = own + still-unowned): the owned planet IS
    the argmax with lowest-index tie-break in 4144/4182 = 99.1%. The 38
    strict mismatches are ONE HUMAN decision (race 0) replayed across saves
    41..60 of the bank-play-20261111 lineage dirs (star Zoroaster, scores
    orbit0=4 vs orbit1=10 — 42.sav appears in 7 lineage dirs): a human
    overrode the AI chooser, NOT a law violation. AI races (1..4): ZERO
    strict T1 mismatches (mismatch counter keyed by (run-family, star, race):
    every entry has race 0).
  * T2 (owner holds m>=2 planets): owner set == greedy top-m under the same
    tie-break in 892/2568 = 34.7% — the SINGLE-colonisation law does not
    explain multi-planet end states (arrival contention aborts a pre-picked
    target at 0x41ce6 when claimed first, conquest re-assigns, humans pick
    by hand). Honest negative banked: multi-planet SEQUENCE needs per-turn
    captures the corpus does not contain.
  * T3 (port cost): orbit 0 IS the argmax in only 2441/4182 = 58.4% of the
    singleton cases -> the port's `colonisedOrbit()==0` default names the
    wrong planet in ~42% of colonised non-home stars.

CENSUS (branch discrimination from the assignment): scripts/
tSYSSCR17_colonycensus.py (5141 saves) + tSYSSCR17_land2.py (delta census).
Branch (a) always-orbit-0 REFUTED (58.4%); branch (b) lowest-vacant REFUTED
(gapped owned sets exist: (1,3) x1692, (0,2) x900 in the pass-1 census);
branch (c) uniform DRAW REFUTED (no draw site exists anywhere on the
0x4021b/0x4105c path — the chooser is a deterministic argmax); branch (d)
colonies-fill-every-orbit is the SHAPE the corpus shows (61.4% of non-home
owned stars hold MULTIPLE planets, np hist 1..5 all populated) but the
LANDING ORDER is the argmax, not a fill rule. The delta census could NOT
observe landings: all 872 255->owner transitions in the corpus sit on a run's
FIRST save transition (turn 0 -> 1086/1254/1255 — captures are short), so no
mid-game landing event exists to time (honest negative; the pass-2 orbit
histogram is a materialisation artefact and must NOT be cited as a law).

PORT: NOT WIRED THIS ITERATION, named non-port REFINED (not left vague): the
argmax needs per-ORBIT terrain class counts; the port models ONE PlanetState
per star (campaign.h `planets_[star]`, cellClasses seeded per STAR by the
t36/capBase draw loop at campaign.cpp ~:235-265), so the other orbits of a
star have no terrain to score. Wiring = giving PlanetState per-orbit cell
classes (a mapgen change touching the tPL-D1 size/row + capBase seeding
chain), which is a task of its own. `colonisedOrbit()` keeps returning 0 and
its comment now cites THIS section; the display consequence (wrong planet
name for ~42% of colonised non-home stars) is quantified above, so the cost
of the abstraction is measured rather than assumed.


## S-TSYSSCR18 — COLONISED-ORBIT LAW CORRECTED + WIRED (2026-12-04)
[SUPERSEDES parts of S-TSYSSCR17 above: the FUN_0039b28 score reading and the
"trait byte +0x19d == 0 for every race" census. Both were wrong; the argmax
CONCLUSION survives, strengthened. Working log: _wip_tSYSSCR17.md F4-F7.]

### THE SCORE, READ AGAIN OFF THE DISASSEMBLY (0x39b28..0x39b69, verbatim)
    0x39b5d mov cl,[edx]        ; slot dword byte0 = terrain class, ZERO-EXT
    0x39b5f cmp ecx,0x2
    0x39b62 jl  0x39b3a         ; class < 2 -> the small leg
    0x39b64 add eax,0x2         ; class >= 2 -> +2   (rock class|8 >= 2 too!)
    0x39b3a test cl,cl / 0x39b3c je 0x39b41
    0x39b3e inc eax             ; class == 1 -> +1 UNCONDITIONALLY
    0x39b41 test ebp,ebp / je 0x39b46
    0x39b45 inc eax             ; class == 0 (BARREN) -> +1 iff trait live
S-TSYSSCR17 banked "class>=2 -> +2, else +1 iff trait" and MISSED the
`test cl,cl` gate at 0x39b3a: the trait leg is BARREN-ONLY, and a class-1 cell
scores +1 whatever the race. Because the read at 0x39b5d is zero-extended, a
ROCK cell (class|8 >= 2) scores +2 like any rich cell — contrast FUN_00038ba4,
which uses strict CMP 2/3/4 and forfeits its channel bonus on a |8 byte
(T38): different functions, different comparisons, both cited.
score(planet) = 2*#{byte0>=2} + 1*#{byte0==1} + (trait ? 1*#{byte0==0} : 0)

### THE TRAIT-BYTE CENSUS WAS A ROW-BASE BUG (6 bytes low)
S-TSYSSCR17 read +0x19d at base 0x12e10 and got 0 for every race, concluding
"the +1 leg is dead for all observed races". 0x12e10 is the TURN COUNTER
(r1_slot.py:92). The documented race-row base is 0x12e16:
  * aicode.md 8.2 "esi = 0x12e16 + ds:0x7458e * 0x1ee (LOCAL race row)";
  * diplomacy.md:667 MEASURED 20/20 playcap saves: scale-2 disp [eax*2 +
    0x12fb3] with eax = 247*a IS diplo-row(a)+0x19d  =>  base = 0x12e16;
  * r270_homeplace.py:129 home-star pointer 0x12e1d + r*0x1ee == row+7, same base.
IDENTITY CHECK (scripts/tSYSSCR18_traitbase.py, 1147 saves, 4881 race rows):
aicode.md's dword[row+0x19a]>>24 == row+0x19d holds 4881/4881 at 0x12e16. The
byte is the SPECIAL-ABILITY NUMBER 0..20 (SpeciesAbility): histogram
{0:1100, 1:6, 2:987, 3:21, 4:39, 5:100, 6:10, 7:84, 8:8, 9:148, 10:33,
11:944, 12:25, 13:162, 14:14, 15:9, 16:100, 17:8, 18:28, 19:1021, 20:34}.
+0x19d == 2 IS SA_BuildOnBlack (species.h BuildOnBlack == 2), and the leg it
gates scores BARREN cells — the ability name and the score leg agree, which is
the semantic lock. THE LEG IS LIVE: owners colonising non-home stars carry
ability 2 in 838 save-star pairs (owner 1), 19/0/20 for the player's observed
races (leg dead), 11/10/13 for the other AI races (leg dead).

### MEASURED WITH BOTH FIXES (scripts/tSYSSCR17_argmax_endstate.py T17_LAW=2,
### 1147 saves / 4182 singleton colonisations, work/tSYSSCR18_argmax_law2_traitfix.out)
T1 argmax match BY COLONISER ABILITY: ability 11 2973/2973, ability 2
(BUILD-ON-BLACK, leg live) 838/838, ability 10 27/27, ability 13 27/27 = 100.0%
for EVERY AI RACE (0 strict misses); ability 19 (human) 300/327, ability 0
(human) 7/17; TOTAL 4145/4182 = 99.1%. All 37 strict misses are human race 0
(the bank-play Zoroaster family plus 10 SuperMarines picks) = player choice.
T2 MULTI-PLANET greedy top-m SET match 1730/2568 = 67.4% vs 892/2568 = 34.7%
under the stale law — the fix nearly DOUBLES explanatory power, so
S-TSYSSCR17's "multi-planet sequence not derivable offline" was an artefact of
the WRONG SCORER, not of the capture corpus.
T3 port-default orbit-0 == argmax 2442/4182 = 58.4% (UNCHANGED by the law fix:
the rich-cell term dominates the ORDERING), so the record-0 abstraction's
~42% naming cost stands and is now wired away.
DISCRIMINATOR (scripts/tSYSSCR18_lawdelta.py): the stale and corrected laws
disagree on the ARGMAX in only 3 of 4182 cases (99.9% agreement; 2 favour the
corrected law) — the corpus is INSENSITIVE to the score correction, so the
correction rests on the DISASSEMBLY (primary source), not on corpus fit; it
does change score VALUES (23 distinct values under the stale law vs 60
corrected), which is what the 30/15 threshold leg consumes.
TIE STRUCTURE (tSYSSCR18_tiedbg.py, 580 singleton-owned non-home stars):
argmax ties 3.4% under the stale law, 20.7% under the corrected law — the
LOWEST-INDEX tie-break (0x4110d `jbe` skips equals) is LOAD-BEARING (1 in 5
stars needs it); the port's tie-break must be lowest-index, not arbitrary.

### PORT (WIRED THIS ITERATION; the named non-port is now stream POSITION only)
VENDOR SHAPE (banked disasm 0x23a2a..0x23af1): the size%5 (0x23a86) and row%11
(0x23a97) draws run PER PLANET RECORD inside the star sub-loop (sub-loop index
esp+0x114 counted against ebx = nplanets), and the HOME record's size/row are
OVERWRITTEN from the spec tables 0x88f90/0x88fe4 at 0x23ab4..0x23af1 WITHOUT
consuming draws. The port's worldLcg_ loop models ONE PlanetState per star, so
per-record terrain exists ONLY for the argmax and is drawn on a NEW ISOLATED
stream colonLcg_ (seed cfg.seed ^ 0xc012, same FUN_0007824f form; t295
precedent): the DRAW LAW is ported, the stream POSITION is the named non-port,
and worldLcg_/rng_ positions are untouched so every existing trajectory
(gate 3l) stays byte-identical.
  Campaign::seedColonisationOrbits() (campaign.cpp, after seedVisibility —
    needs homeStar_ and the final ability_): per NON-HOME star, per planet
    record: size = colonNext()%5, row = colonNext()%11, one class draw per
    surface cell through the SAME 0x37d80 chain + the rock rng%7 (0x37f4d),
    counted into OrbitTerrain{rich= #{cls>=2}, temperate= #{cls==1},
    barren= #{cls==0}} with the RAW class (rock class|8 counts rich). Home
    stars are SKIPPED (their display record is the drawn homeOrbit_, law
    0x239af / S-TSYSSCR16).
  Campaign::colonTerrainScore(classes|OrbitTerrain, traitLive) — the 0x39b28
    legs verbatim (static, pinned).
  Campaign::colonArgmaxOrbit(terrain, traitLive) — 0x410e3..0x41116: strict
    '>' wins, ties keep the lowest index.
  Campaign::colonisedOrbit(star) — home star -> drawn homeOrbit_ (unchanged);
    else the argmax over the star's records with traitLive = (the coloniser's
    ability == SA_BuildOnBlack), LATCHED on the star's first owned observation
    (the vendor fixes the target at LAUNCH, 0x40228 -> transport+0x5e, and the
    arrival handler only consumes it, so CONQUEST DOES NOT RE-PICK).
  NOT PORTED, deliberately: the 30/15 score THRESHOLD (0x41118 mov 0x1e;
  0x4112f owner-bit test -> 0x411a3 relation==2 branch -> 0x411df shr -> 15;
  accept iff best > threshold at 0x411e8/0x411ed) and the alliance guard
  (0x4107c..0x410c5). They decide WHETHER to colonise; colonisedOrbit() only
  says WHERE. The port's expansion phase owns the whether.
DISPLAY: the five tSYSSCR-16 consumer sites (event15/event01 names,
statuslist row key, sysview row, ui notice-goto) already routed through
colonisedOrbit(), so the argmax reaches every name site with no consumer edit;
the tSYSSCR-16 P3 "non-home star keeps record 0" pin is superseded and kept as
a domain fence (it was vacuous — fresh campaigns own no non-home stars).
PINS: rewrite/tests/test_colonorbit_tsysscr18.cpp P1 score law table (incl.
rock-on-class-1 == +2 and the barren trait gate), P2 argmax/tie table, P3
per-record terrain domain + argmax spread (kills a record-0-only build), P4
agreement with the law table + latch stability, P5 conquest keeps the latched
orbit, P6 wiring text-pins (isolated stream: the seed body must NOT call
worldNext), P7 behavioural display names the argmax record not record 0.

## S-TSYSSCR19 — ROW-BASE SKEW AUDIT CLOSED + ROSTER-ORDER FINDING (2026-12-04)

Spawned by tSYSSCR-18 (the trait-census base bug). Working log
docs/re/_wip_tSYSSCR19.md F0-F5; tool scripts/tSYSSCR19_rowbase.py, output
work/tSYSSCR19_rowbase.out (28 fresh lineages, 150 race rows).

LAW 1 (disasm, work/r331_disasm.txt fn 0x238e8..0x23dfc scenario-init): the
scenario-init base [esp+0x110] is THE STATE BASE 0x12e10 (anchors inside the
fn: count word [base+0xd88] 0x2395c, star count [base+0x3333] 0x23d90, star
table base+0xdb5==0x13bc5 0x238fb; all four callers 0x21438/0x214ba/0x24f9d/
0x52a67 pass the 0x12e10 immediate). The home-table index 0x23aeb
`mov dl,[eax+0x7]` with eax = STATE+0x1ee*owner indexes the 0x88f90/0x88fe4
tables with STATE+7 == the DOCUMENTED race-row base 0x12e16's row+0x01 (aicode
8.2). ONE byte, three names: specnum == ability index (row+0x01 == dword
[row+0x19a]>>24 == row+0x19d, bijection raceNN.dip header token == kTokens[N]
20/21 + Orfa no-token/ability-2). The tSYSSCR-18 collision worry (index byte
vs home-pointer dword) DISSOLVES: the home STAR POINTER is the DWORD at
STATE+0xd (0x22edd `mov [eax+0xd],edx`; r270's 0x12e1d law) — a DIFFERENT
address from the index BYTE at STATE+7 (measured row+7-at-0x12e16 == ability
byte 0/150: it is the pointer's low byte).

MEASURED (tSYSSCR19_rowbase.py): byte[STATE+0x1ee*r+7] == byte[0x12e16+r*
0x1ee+1] 150/150 (same address); row+0x01 == row+0x19d == dword[row+0x19a]>>24
149/150 (ONE exception r1ad-20261011-102543 row2 +1=5(Fludentri) vs +0x19d=16,
stable across all that run's saves — a mid-game divergence between the
0x4460f load-time copy and the live byte; the home-table join still keyed +1
and HIT); THE tPL-D1 HOME-TABLE JOIN RE-MEASURED CORRECT AS-KEYED: home size
== T1[k] AND terrain row == T2[k] for k = byte[STATE+0x1ee*r+7], T1 90/90,
T2 90/90 (non-template lineages, all owned-home rows). row+0 == owner index
62/62 (writer 0x22f08 `mov [eax+0x6],dl` in the same setup chain). NO RE-KEY
OF THE tPL-D1 JOIN IS NEEDED — the tSYSSCR-18 spin-off question CLOSES
NEGATIVE (the tpld1 "wrong base" was a naming hazard whose VALUES were always
the vendor's own bytes; clarified in tpld1_race_join.py header).

TRIAGE (82 grep hits scripts/): the STATE base 0x12e10 is CORRECT for
STATE-level fields (turn +0, count +0xd88, T +0x3333, star table +0xdb5, home
ptr +0xd, spec byte +7, colour +8); SIX BYTES LOW only for row-INTERNAL
offsets (+0x19d-style) taken at the STATE base. Exactly ONE prior casualty —
tSYSSCR17_argmax_test.py:97 (already superseded by tSYSSCR-18; banner added to
the script this iteration). No other skewed read survives in scripts/. Docs:
the only doc claim built on a skewed read was the tSYSSCR-17 trait claim,
already SUPERSEDED-bannered.

LAW 2 (THE REAL FINDING, MEASURED 28/28): THE VENDOR'S OWNER->SPECNUM ROSTER
IS A PER-RUN RANDOM PERMUTATION. Owner 0 == player species (pspec byte
ds:0x7458e == spec byte row0+1 in 28/28); owners 1..N hold a RANDOM
PERMUTATION of N distinct non-player specnums ([0,7,5,16,14], [0,2,4,3,12,13,
19], ...). The port's ascending specOf (campaign.cpp:206-211, main.cpp,
speciesmenu.cpp "first specnums not the player's") matches the vendor in 0/28
lineages. The tPL-D1 per-spec LAWS still hold for whichever owner holds the
spec (T1/T2 90/90 keyed by the MEASURED byte); the divergence is owner->
identity assignment ONLY (which AI gets which home size/row/ability/dip set).
NAMED NON-PORT in campaign.cpp (comment-only delta this iteration, zero
behaviour change): the shuffle's RNG law is UNPINNED (candidates in the
new-game setup chain 0x2142e->0x226e4->0x22878->0x22728 (rng call 0x7824f at
0x227d7) ->0x234a4->0x22ce4 (FUN_00022ce4 body ALREADY DISASSEMBLED in
work/t295_22ce4.txt — t295 banked 0x22eb4..0x22f55, the rng%T star-pick loop;
row+0 owner-index write 0x22f08 sits in this chain); inventing a shuffle would
be approximation. SEED-SOURCE PROBE (tSYSSCR-19 follow-up): 23 distinct maps
over 28 runs; FIVE runs share map [0,2,4,3,12,13,19] with DIFFERENT star-name
grid md5s (989157d5 x3 / 473c33a8 / cfc71548) -> the roster draw does NOT
simply continue the mapgen stream (shared roster + divergent grids impossible
on a shared post-mapgen position); seed source separate/coarse (0x7824f seed
init = next probe, QUEUED tSYSSCR-20). PORT EXPOSURE: zero raw
row-address reads in rewrite/src (grep 0x12e10/0x12e16/0x12fb3 = comments
only, all correct); the structural ability_/aiDip_ vectors key off specOf, so
the roster order is the ONLY exposure and it is now cited.

## S-TSYSSCR20 — ROSTER SHUFFLE LAW PINNED (disasm) + SEED SOURCE = CLOCK (2026-12-04)

tSYSSCR-19 queued the shuffle law. Working log docs/re/_wip_tSYSSCR20.md
F1-F7; tools scripts/tSYSSCR20b_rngtraj.py, tSYSSCR20d_deepscan.py, output
work/tSYSSCR20d_deep400k.out.

LAW (disasm, work/r331_disasm.txt, fn 0x22ce4 tail — the roster loop):
0x22f6c bx=[STATE+0xd88] race count, ecx=r=0; r==0 -> bl = [esp+0x10] = the
PLAYER SPECIES arg, NO DRAW (0x22f86/0x22f8d); r>=1 -> call rng 0x7824f,
idiv 21, bl = rng()%21 (0x22fba..0x22fcd); collision scan 0x22fd8..0x22feb
against rows 0..r-1 byte +7, HIT -> redraw the SAME owner (0x22ff4 ->
0x22fba); accept -> 0x3e6bc(eax=STATE+6+0x1ee*r): [row+0]=r (owner index —
THE writer behind the tSYSSCR-19 row+0==r 62/62 measurement) and iff [row+1]
!= bl then [row+1]=bl (specnum) + call 0x44290 (raceNN param-load hook).
LAW = PICK-WITH-REPLACEMENT over the FULL 21-domain with rejection against
assigned rows (L1 Fisher-Yates REFUTED by construction — modulus stays 21,
no swap array; note L1/L2 are distributionally IDENTICAL, so only the disasm
discriminates; L3 shuffle-all-take-N REFUTED — retry loop, no swap pass).
RNG (0x7824f verbatim): state DWORD at ds:0x9730 (getter 0x78249, sole ref;
setter 0x78273); s' = s*0x41c64e6d + 0x3039; out = (s>>16)&0x7fff. LCG law
CONFIRMED EMPIRICALLY on saved state: 24/28 lineages' save-to-save ds:0x9730
progression is an exact LCG advance within <=40 draws (tSYSSCR20b).
CORPUS ARBITRATION of the row-0 arg (0x22ced bx statically ambiguous after
the 0x22728 cx-clobber at 0x22711): AI rows NEVER hold spec 0 (~140 draws,
p~8e-4 if eligible) and DO hold spec 9 in 5/28 -> row 0 held the PLAYER
species during the scan (corpus player spec 0 in 28/28); caller 0x52ccc
(mov BYTE ds:0x12e17, dl) re-forces row0=player after the loop.

SEED SOURCE (cited): NEW GAME seeds FROM THE CLOCK — 0x213fc calls 0x7821c
(DOS int 21h AH=2A date + AH=2C time, combined at 0x7b683) then 0x78273
(state setter); scenario path 0x21490 seeds from the scenario record value;
GAME LOAD RE-SEEDS FROM THE CLOCK 0x59aa4/0x59aa9 (load-flag gated
[ecx+0x48aa]). CONSEQUENCES: (1) five runs sharing roster [0,2,4,3,12,13,19]
= same-second starts (coarse clock seed), and the tSYSSCR-19 "same roster +
different grids => separate seed source" reading is SUPERSEDED — one stream:
roster draws happen in 0x226e4 BEFORE mapgen 0x238e8 on the 0x2142e/0x21438
entry, and grids further depend on size/density params; (2) the roster draw
stream is UNWITNESSABLE from banked saves (every r1ad/r1deep capture LOADED
a save, destroying the setup stream — backward LCG scans from saved states
hit only noise: 21/28 "matches" at depth 400k vs a 3.4-per-run false-
positive floor at N=5, and the five 7-owner runs — FP floor 0.017/run —
match ZERO, a real negative; tSYSSCR20d_deep400k.out); (3) SAME-SEED VENDOR
PARITY IS IMPOSSIBLE FOR ANY PORT — the portable object is the LAW +
DISTRIBUTION (uniform ordered distinct subset of the 20 non-player specs).

PORT STATUS: ascending specOf stays as the named stand-in (comment updated
campaign.cpp:206+); porting the draw law on an isolated stream (rosterLcg_,
t295 precedent) is QUEUED tSYSSCR-21 with the blast radius inventoried
(_wip_tSYSSCR20.md F7: campaign.cpp specOf, speciesmenu.cpp
speciesSpecnumOfOwner mirror, tests test_homeplanets_tpld1 /
test_speciesportrait_t441 / test_speciesmenu_t409 / test_newgame_t393/t401 /
test_species, gate 3l identity holds via the isolated stream but per-owner
identity changes).

## S-TSYSSCR21 — ROSTER LAW PORTED (rejection draw wired; ascending stand-in retired, 2026-12-04)

PORT OF THE S-TSYSSCR20 LAW (no new RE; the law citation lives in
S-TSYSSCR20): rewrite/src/game/campaign.cpp speciesRosterDraw(seed, N, ps) =
vendor fn 0x22ce4 tail 0x22f6c VERBATIM — row0 = playerSpecies NO DRAW
(0x22f8d); owners r=1..N-1: s'=s*0x41C64E6D+0x3039, out=(s>>16)&0x7fff,
v=out%21 (0x22fba idiv 21 — modulus STAYS 21 incl. the player spec; the
idiv bias 32768%21=8 is faithful), collision scan vs rows 0..r-1 (0x22fd8),
collision -> redraw same owner (0x22ff4). Isolated stream state :=
seed ^ kRosterStreamSalt (0x5205, t295 precedent salt family; the vendor
stream is clock-seeded and unwitnessable — S-TSYSSCR20 replay negative).

WIRING (the F7 blast radius, executed):
- campaign.cpp ctor: specOf_ = speciesRosterDraw(cfg.seed, aiCount+1,
  playerSpecies) REPLACES the ascending loop; accessor speciesOfOwner()/
  speciesRoster() (campaign.h). worldLcg_/homeLcg_/colonLcg_ untouched —
  the roster draws consume NOTHING from them (gate-3l terrain trajectories
  byte-identical; verified: seed-2024 home star 42 cells 11 row 7 unchanged
  for the PLAYER home, probe_tsysscr21).
- main.cpp buildCampaign: dip files + abilities load IN ROSTER ORDER
  (owner i+1 -> ai[i], mirroring the vendor 0x44290 param-load hook keyed
  on row+1=specnum). F7 MISSED THIS SITE (it named the UI mirror only):
  ascending dip order would desync dip params/abilities from the owner's
  spec. PREFIX PROPERTY (law corollary, pinned P4): owners draw in order
  from one stream, so the aiWant-clamp loading fewer dips stays consistent.
- ui/speciesmenu.cpp speciesSpecnumOfOwner: DELEGATES to
  camp.speciesRoster() (single source of truth; the old ascending mirror
  desynced flags/names).
- TESTS RE-KEYED (ascending assumption casualties, all law-preserving):
  test_homeplanets_tpld1 AI-table pin reads T1/T2[speciesOfOwner(o)];
  test_speciesmenu_t409 flagSpecnum == camp->speciesOfOwner(owner);
  test_placecell_tplace1 red/green legs seed 11 -> 33 (the roster shuffle
  changes AI home TABLE values -> worldLcg_ cell-draw consumption shifts ->
  player-home frontier classes move; MEASURED sweep probe_tsysscr21: seed
  33 frontier {0,1,2,3} covers both legs + barren control; blue leg seed
  2024 frontier {0,4} still holds); test_secondstructure_tbl1 buildlock
  seed 2024 -> 33 (probe_tsysscr21b: factory done t30, growth t50 in the
  40..60 window, CB-neighbour free cell exists; seed 2024 lost the free
  neighbour under the new terrain). PINS x6 test_roster_tsysscr21.cpp:
  P1 owner0==player; P2 AI distinct/!=player/domain; P3 determinism;
  P4 PREFIX property; P5 COVERAGE all 20 non-player specs across 400 seeds
  (the ascending stand-in could never produce this — same subset always);
  P6 anti-ascending (roster != ascending on >half of 400 seeds; corpus
  measured 0/28 ascending); P7 campaign/UI wiring equality; P8 main.cpp
  dip-order source pin. SUITE 767/0 (was 760/0 + 7 new pins incl. the P3b
  stream golden). MUTATION 7/7 CAUGHT (scripts/tSYSSCR21_mutate.py +
  tSYSSCR21_mutname.py naming pass; AFTER-RESTORE md5-green, suite 767/0):
  M1 modulus 21->20 (P2/P5/P3b), M2 rejection removed (P2/P3b), M3 row-0
  consumes a draw (P1 tail-equality + P3b golden), M4 collision scan
  off-by-one (P2/P3b), M5 UI mirror re-ascending (roster_campaign_wiring +
  roster_dip_order_wiring + species_menu_membership_t409), M6 main.cpp dip
  loop ascending (roster_dip_order_wiring source pin), M7 salt off-by-one
  (P3b golden). SKILL TRAP REPLAY (mutation-campaign 8b): the first sweep
  launch RACED the still-running gate on the shared build tree (gate log
  said PASS but the process lived); killed mid-M2 left the MUTANT ON DISK —
  recovered by md5-diff vs /tmp/t21_snap snapshot + copy-back, re-swept
  serially to 7/7. Prevention re-learned: pgrep -f matches your own shell —
  check the gate via its process record, not pgrep.

CORPUS CROSS-CHECK (free witness, tSYSSCR-20 corpus): the 28 banked vendor
maps were 23 DISTINCT permutations, ascending 0/28; the port's distribution
(P5/P6) matches that SHAPE (never-ascending, full support). Per-run parity
is impossible by construction (clock seed, S-TSYSSCR20) — correctly NOT
attempted.

RESIDUAL (named, not blocking): the port's roster stream SALT (0x5205) and
stream POSITION are named non-ports (vendor = clock-seeded, roster draws
inside 0x226e4 before mapgen; the port draws AFTER mapgen on a separate
stream — the t295 precedent). The vendor human player always plays a
SPECIES; the port's playerSpecies==-1 sentinel keeps row0=-1 and lets AI
draw the full 0..20 (documented default, no vendor capture exists).

## S-TSYSSCR22 — SPECNUM-CHANGE PARAM-LOAD HOOK 0x44290 READ IN FULL; SETUP-ONLY; PORT COVERAGE COMPLETE (2026-12-04, zero capture)

THE LAST UNREAD CALLEE of the roster-writer chain (spawned tSYSSCR-20 F1).
work/r331_disasm.txt 57191..57427 (fn 0x44290..0x44631 ret); sole caller 0x3e6d7
inside writer 0x3e6bc (the tSYSSCR-20 roster-draw writer, sole call site 0x22fa6).

HOOK CONTRACT (write set CENSUSED exhaustively over the fn body — mechanical
regex sweep, 14 record fields + 2 tail + 3 globals, nothing else):
(1) build filename from pool format 0x21f0 with al=[row+1] (RACE%02d.DIP — pool
    decoded t13, diplomacy.md S8; the ONLY push of 0x21f0 in the image), open
    0x206c0 (fail -> error box 0x55@0x21fd, continues);
(2) parse the DIPVALUES ladder POSITIONALLY through 0x77fe1 into
    row+0x1c9/1cb/1cd/1cf/1d1/1d3 (DECLARE_WAR..PROPOSE_ALLIANCE, six strictly-
    ascending guards, errors 0x64/0x68/0x6c/0x70/0x74 at 0x2222/37/4c/61/76),
    +0x1d5 START_ATTITUDE (unguarded), +0x1b0 SHIP_PATIENCE, +0x1d7/1d9/1db
    BIO_PERIOD/MAXPOSITVE/MAXNEGATIVE, +0x1dd/1e1/1e5 BIO_SIN floats (fild/fstp),
    +0x1c7 NEG_PLAYER_TURNS — EXACTLY the t13 positional map, now with the
    writer cited;
(3) TAIL 0x4460c: BYTE[row+0x19d] := row+1 (ability mirror — THE SOLE WRITER of
    +0x19d in the entire image; the tSYSSCR-19 identity row+1==+0x19d is a
    STATIC CONSEQUENCE of this hook, no runtime law needed), then
    DWORD[row+0x19e] := 0, close file 0x773be.
(4) NO writes to colours, names, home pointer, relation bytes (+0x1c0..), or
    attitude cells (+0x1b2..) — the hook reloads DIP PARAMS ONLY.
Hook fires for ROW 0 (player) TOO: the draw-tail 0x22f8d leg calls the writer
for owner 0 with bl=player-spec; writer 0x3e6bc writes row+0 UNCONDITIONALLY
(0x3e6c6, the tSYSSCR-19 row+0==r writer) and the hook iff row+1 CHANGED
(0x3e6d0 cmp; reset helper 0x3e648 does NOT touch row+0/+1, so the hook fires
whenever prior row+1 != player spec — boot-zeroed rows: always unless pspec==0).

MID-GAME CHANGE QUESTION — ANSWERED NEGATIVE BOTH WAYS:
STATIC: row+1 writers in the whole 140902-line image = (a) 0x3e6d4 (roster draw,
    setup chain 0x2142e/0x214b0/0x24f8f/0x52cb6->0x226e4->0x22ce4 only), (b) ONE
    direct write 0x52ccc `mov BYTE ds:0x12e17,dl` dl=0 (xor dl,dl 0x52cbb, right
    after call 0x226e4; zeroes ds:0x7458e alongside — a setup-path force of ROW 0).
    No computed-pointer write to row+1 near any 0x1ee-stride site (census).
MEASURED (this iteration, corpus sweep): 28 lineages / 558 saves, consecutive-
    save compare of (row+0, row+1, row+0x19d) for owners 0..n-1 length-guarded:
    CHANGES = 0/530 comparisons; row+1 FROZEN after setup in every lineage.
    (Naive first pass counted 35 changed — artefact of owner-count growth
    changing the compared row-set; length-guarded = 0.)

PORT COVERAGE (tSYSSCR-21 audit): setup-time roster-ordered dip load
(main.cpp:314-321) + abilities vector covers 100% of the hook's firing
occasions and 100% of its fields as CONSUMED by the port. RESIDUE (named,
non-blocking, no divergence-in-practice): the vendor loads dip params for the
PLAYER ROW too; the port loads dips for owners 1..N only — every port-side
DIPVALUES consumer reads owner>=1 cells (dipState_ is AI->player; the player-
row dip fields feed AI->AI/pair-cell paths outside the port model, the banked
gap-row-12 residue t204 D2/t280). NO field the vendor re-initialises at change
time is set-only-once by the port: the divergence candidate is CLOSED NEGATIVE.

SIDEBANK: sibling fn 0x441e8 (callers 0x25a14/0x26144) = scenario row SAVE/LOAD
(rep movs 0x7b dwords + 1 word = 0x1ee stride; 0x3e5e0 name-array refresh from
ds:0x74590 20 entries stride 0x14; +0x7 home-pointer fixup via star table
0x13bc5). Save-format law, no port delta. Reset helper 0x3e648 field map banked
in _wip_tSYSSCR22.md W3. tSYSSCR-19 stable exception (r1ad-20261011-102543
row2 +1=5 vs +0x19d=16) NOT explained by the hook (sole writer, unconditional
mirror predicts 150/150); stays banked, no static writer bypass exists.
