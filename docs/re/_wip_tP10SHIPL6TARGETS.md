# tP10-SHIPL6-TARGETS — fn 0x4c794 (PLANET target) and fn 0x4ca50 (LANE target)
# Decoded 2026-12-26/27 from SAVE runtime bytes (tP10SHIPL2_decode.py, saves
# 42..51.sav H=0x88 P0=0x1bf450). NOTE: an earlier mid-iteration write of
# sections F1..F16 was lost to a bad cleanup patch; the facts below were
# RE-DERIVED from the disassembly this session and every cited byte was
# re-dumped. The F-number references kept in the port comments map onto the
# sections here (F10 planet chain, F11 lane chain, F13 constants, F14 flag
# mask census, F16 x87 gate proof, F17 mouth law).

## F10 (MEASURED) — PLANET VALIDATOR 0x4c794, predicate chain, D46 roles.
TRIGGER: rail weapon-row click -> map mode 1 -> PLANET clip click posts msg
0x322 action 2 (0x1b953 kind map, tP10-SHIPCMD-L6); consumer writes the
request block, kick 0x49f28 -> 0x4a360 dispatch on [ship+0x67]==1 -> 0x4c794.
PREDICATE CHAIN (bytes re-dumped 0x4c794..0x4c990, saves 42/51.sav):
  0x4c7a4  esi = design record: [[ship+0x63] byte]*0x6a + DS 0x2b850c.
  0x4c7cf  AFFORD: design[+0x36] (power cost) <= [ship+0x88] (power pool);
           fail -> accumulator 0.
  0x4c831  design[+0x3a]==0 -> je 0x4c91d SKIPS the range maths entirely:
           range 0 == UNLIMITED (accumulator keeps its -1 TRUE init).
  0x4c854..0x4c8b7  dist = |ship[+0x9e triple] - planet target triple| via
           3 fsub + squares + fsqrt call 0x76da0.
  0x4c8bc  budget = design[+0x3a] << 5.
  0x4c8d0  [ship+0x9c] bit 0x4 -> budget *= f32 [DS 0x2762] (doubler; the
           status-word seam — ShipInTransit has no status word, never
           applies in the port).
  0x4c8f4  `fld dist; fcomp budget; fnstsw; sahf; jbe pass` -> MAX-RANGE:
           pass iff dist <= budget, EQUAL PASSES (executed x87 proof F16).
  0x4c903  cmp cl,0x2f leg: only when the design byte == 0x2f an extra
           dist <= budget*f64[DS 0x2766] test runs (never for weapon rows;
           inert for targets).
  0x4c91d  ACCEPT-AND: afford-acc TRUE && range-acc TRUE &&
           0x4c928 design[+0x33] & 0xC != 0 (TARGETORBIT|TARGETSURFACE).
  0x4c942  acc&1 && action==1 -> 0x4c958 SUB power cost from [ship+0x88]
           (RESOLVER), then 0x4c966 [design+0x32]==0 -> 0x39f00 spend call
           with [ship+0x54]>>16; NO move-order write inside the validator
           (the order-clear is the 0x1636a commit tail, tP10-SHIPCMD-L6 F11).
  0x4c991..  a per-slot scan (cat flag bit 0, [item+0x18] count, 0x38840
           availability, cap 5) — the SPEND bookkeeping, not the target gate.
NO damage, no casualty, no combat-queue write inside 0x4c794.

## F11 (MEASURED) — LANE VALIDATOR 0x4ca50, predicate chain, D46 roles.
TRIGGER: same mode-1 chain, LANE clip -> msg 0x322 action 4 -> [ship+0x67]
dispatch -> 0x4ca50.
  0x4ca5e  same design-record prologue ([ship+0x63]*0x6a + DS 0x2b850c).
  0x4ca89  AFFORD leg identical shape (design[+0x36] vs [ship+0x88]).
  0x4caa0  esi = [ship+0x68] (the clicked LANE record; null -> error 0x275).
  0x4cab8  DEFAULT AIM = [lane+0x14/+0x18/+0x1c] triple.
  0x4cad1  END-SELECT: IF [lane+0] == [ship+0x59] (the ship's parent star
           record) THEN aim = [lane+8/+0xc/+0x10] (the mouth toward B) ELSE
           keep [lane+14] (mouth toward A). A lane-in-transit ship's +0x59
           is a LANE pointer, never equal to a star pointer -> [lane+14].
  0x4caed  store aim into [ship+0x78] triple (RESOLVER side effect: the
           aim point is written even on the range-fail path).
  0x4cb06..0x4cb71  dist = |ship[+0x9e] - aim| (same 3-fsub/square/sqrt
           shape, call 0x76da0).
  0x4cb76  design[+0x3a]==0 -> je 0x4cb99 SKIP (range 0 = UNLIMITED, acc
           keeps -1 TRUE).
  0x4cb88  `fild budget; fcomp dist; fnstsw; sahf; jae pass` — budget on
           the ST(0) side, dist compared: PASS iff budget >= dist, EQUAL
           PASSES. MAX-RANGE, same polarity as the planet leg.
  0x4cb99  ACCEPT-AND: afford-acc TRUE && range-acc TRUE && 0x4cba7
           design[+0x33] & 0x2 != 0 (TARGETLANE).
  0x4cbdf  SUB power cost; 0x4cbe9 [design+0x32]/[design+0x52]>1 legs gate
           the [lane+0x23] bit-1 SET/CLEAR (0x4cc0e sets, 0x4cbfd clears —
           the lane-blocked marker) and the 0x4cc1f parent-or-bit leg.
NO move-order write inside the validator (same 0x1636a commit tail).

## F13 (MEASURED) — constants: [DS 0x2743] == f32 2.0; [DS 0x2762] == f32
2.0 (the [ship+0x9c] bit-4 budget doubler, 0x4c8d0/0x4c8ea); [DS 0x2766]
f64 (the 0x2f-design secondary test, inert for weapon rows); design stride
0x6a from DS 0x2b850c; design[+0x36] power cost, [+0x3a] range, [+0x32]
spend-kind byte, [+0x52] spend sub-kind.

## F14 (MEASURED, LIVE-TABLE CENSUS) — design[+0x33] IS the gizmos.txt
target-flag mask: live design table read from saves via the pointer law,
76/76 rows match the parsed gizmos.txt flags word. Bit 0 TARGETSHIP, bit 1
TARGETLANE, bits 2|3 TARGETORBIT|TARGETSURFACE. (An earlier draft doubted
this; the census refuted the doubt.)

## F16 (MEASURED, EXECUTED x87 PROOF) — THE LANE GATE IS MAX-RANGE.
work/tP10SHIPL6TARGETS_x87gate.c compiled and run 2026-12-27:
  "LANE-SHAPE fild budget; fcomp dist; jae pass: budget=1600 dist=4700
   pass=0 | dist=800 pass=1 | dist=1600 pass=1"
PASS iff budget >= dist; EQUAL passes. t377 C1's "TOO-CLOSE rejected"
reading of the same bytes is INVERTED — REFUTED by executed semantics. The
port's shipsim.cpp useMagnetron C1 polarity (`rangeOK = !(dist <
range*32)`, pins in test_shipsim_t377) INHERITED that inverted reading and
IS A DEFECT — fix is a named follow-up (pin surgery included). The NEW
lane-validator port in campaign.h requestAttackLane uses the CORRECT
max-range polarity.

## F17 (MEASURED, SAVE CENSUS + THE M1 WITNESS RE-ADJUDICATED) — THE LANE
## MOUTH LAW AND THE MAX-RANGE PROOF, 58/58 LANES.
Lane pool DS+0x16147 stride 0x27 (count [DS+0x177d3]=58, saves 44/52/59);
star table DS+0x13bc5 stride 96 (name at +0x1c, field triple at +8/+c/+10,
verified by the name-anchor census). Lane record: [lane+0]/[lane+4] = STAR
RECORD POINTERS (guest addresses; resolve member = ptr+H, POINTER-VALUE LAW).
CENSUS 58/58 (residual < 1.0 unit, 3 saves): [lane+0x14] ==
unit(starA - starB) * (25/22*d + 2000) where A=star([lane+0]), B=star([lane+4]),
d = |A-B| in star-table units; [lane+8] == -[lane+0x14] EXACT. The two stubs
are the two MOUTHS straddling the system origin, in the same frame the ship
triples live (the validator subtracts them directly from [ship+0x9e]).
THE MOUTH RULE (0x4cad1, bytes): aim = [lane+8] iff [lane+0] == the ship's
parent record, else [lane+14]. Standing at the A end you aim at unit(B-A)*k
(the mouth on the B side); anywhere else (including a lane-transit ship,
whose +0x59 is a LANE pointer and never equals a star pointer) you aim at
[lane+14] = unit(A-B)*k. THE PORT LAW: mouth = unit(A-B)*k with A/B chosen
by that rule; k = 25/22*d + 2000 (tP10-SHIPORDER-F F2b, re-verified 58/58).
THE M1 MAGNETRON WITNESS RE-ADJUDICATED (this iteration, from 59.sav +
ships.md S64): lane 57 = Vernunft(idx12, [lane+0]) <-> Atropos(idx2,
[lane+4]); M1's ship s28 pre-use +0x59 = 0x256045 = the VERNUNFT STAR
RECORD (kind-4 at Vernunft, NOT in transit); post-use +0x59 = 0x255c85 =
ATROPOS (the magnetron re-parents to the far star, 0x4cd0d..0x4cd1c). Ship
triple (-1184,1344,-1184); [lane+8] = (-1200.0,1557.4,-1326.8): DISTANCE
257.2; [lane+14] = (1200.0,-1557.4,1326.8): distance 4517.2. The validator
takes the [lane+8] branch (parent == [lane+0]) and the magnetron budget is
50<<5 = 1600. MAX-RANGE READING (pass iff dist <= budget): 257 <= 1600
PASS — the witnessed COMMIT happens. t377 C1's TOO-CLOSE reading (pass iff
dist >= budget): 257 < 1600 would REFUSE a witnessed commit — REFUTED.
(The landing (1280,-1760,1344) = [lane+14] + jitter (x,z in 0..200, y -=
200) — the magnetron drags the ship to the FAR mouth, t377R's placement
leg, already ported.) THE LANE GATE IS MAX-RANGE, CONFIRMED BY WITNESS +
EXECUTED x87 (F16). The port shipsim.cpp useMagnetron C1 polarity
(`rangeOK = !(dist < range*32)`, shipsim.cpp ~858, pins test_shipsim_t377
"TOO-CLOSE" cases) IS A DEFECT — fix is the NEXT task (pin surgery
included); the NEW lane validator port uses the CORRECT polarity.

## PORT (LANDED this iteration) — Campaign::requestAttackPlanet /
## requestAttackLane (campaign.h) + the ui.cpp mode-1 PLANET/LANE arms.
requestAttackPlanet: gates = TARGETORBIT|TARGETSURFACE flag (0x4c928,
design+0x33 & 0xC), MAX-RANGE dist <= range<<5 with EQUAL passing (0x4c8f4),
range 0 = UNLIMITED (0x4c831); NO same-star gate (0x4b997 is ship-validator
only — the planet leg has none); ACCEPT writes the request block with
sub-action 1 and clears the move order. Planet position = the port's
Planet.fx/fz field triple stand-in. POWER AFFORD (0x4c7cf) is a named seam
(ShipInTransit carries no power word — same seam as requestAttack (b)).
requestAttackLane: gates = TARGETLANE flag (0x4cba7, +0x33 & 0x2), MAX-RANGE
to the MOUTH (0x4cb88, F16 polarity), range 0 = UNLIMITED; aim point per
the F17 mouth law with the 0x4cad1 end-select (at the A end aim toward B);
ACCEPT writes sub-action 2, attackTargetStar = -1 (lanes are galaxy-wide),
clears the move order. The [lane+0x23] blocked-marker legs (0x4cbe9..
0x4cc33) are NOT ported (spend-side bookkeeping, seam (d)).
PINS: tests/test_attackreq_tp10l6.cpp P4 (planet: accept writes block +
clears order, flag refusal, EQUAL-passes/beyond-refuses boundary, range-0
unlimited, owner/index refusals) and P5 (lane: flag refusal, near-mouth
accept, EQUAL pass / one-unit-beyond refuse on an exact-float 22-unit lane,
far-end aim reversal 0x4cad1, owner/index refusals). test_sysview_t410
wiring pin updated: the two new accepted-attack commit tails are the
THIRD and FOURTH legal unpaired sysSelRow resets (rowReset == dotReset+4).
