# tP10-SHIPORDER-F — the lane-transit / arrival-seed FRAME (W4(a) residue)

Assignment: STATE.md NEXT tP10-SHIPORDER-F. Open residue W4(a)
(_wip_tQ11SHIPARMPORT.md): the arrival placement tail 0x21f58 seeds the
state-4 ship triple from `[lane+0x08]` / `[lane+0x14]`, whose FRAME was never
resolved, so the port seeds at the STAR ORIGIN (0,0,0) instead
(campaign.h posX/posY/posZ default + seedShipFieldPos). The playtest-10
complaint "when a ship has left orbit it is drawn in the same position as the
sun" is the player-visible face of exactly that seam.

## F0 — SCOPE CHECK: DOES THE VENDOR DRAW A STATE-5 (LANE-TRANSIT) SHIP AT ALL?
Cited predicate (banked, _wip_tP9SHIPGONE1.md S1): fn 0x22304 THE SHIP-IN-
SYSTEM PREDICATE iterates the ship array and admits state 1/2/3 (parent =
planet record -> star via ([ecx+0xa]>>16)*0x60 + star base) and state 4
(DIRECT pointer equality [ship+0x59] == star). "state 5 (in transit on a
lane) matches NEITHER arm -> NOT in the system field". The cosmos display
builder FUN_00028fc0 emits kind 0 = star sprite, kind 1 = lane LINE, kind 2 =
ENCOUNTER — no ship kind (ships.md S23 L9).
=> HONEST FRAME FOR THIS TASK: the vendor draws a lane-transit ship NOWHERE
   too. The playability gap the user filed is the LEAVE-ORBIT / ARRIVAL
   PLACEMENT (the ship sits at the sun), NOT a missing mid-lane sprite.
   The task's premise ("resolve the FRAME so the port can draw mid-transit
   ships") is therefore re-scoped to: resolve the frame so the port can place
   ARRIVED and just-launched ships where the vendor does. (TRIGGER/PREDICATE
   note per D46: 0x22304 is the PREDICATE for system-field membership; there
   is no TRIGGER that draws a state-5 ship, and inventing one would be
   exactly the D46 error.)

## F1 (MEASURED, this iteration) — bank census for a 5->4 flip witness
scripts/tP10SHIPORDERF_scan.py over 34 banked save banks (33 campaign banks +
work/r1/playcap/save), per-bank st5 row counts and 5->4 flips:
  ONLY bank-t261-final-1255 and bank-t261-t1255 (the same ring, 20 slots)
  contain state flips: flips 5->4 = 3. Every other bank is a single-turn
  snapshot (all 20 ring slots the same turn), so it can show st5 rows but no
  transition. (The scan's turn column prints garbage for the same reason
  r1_star_table's H convention differs from r1_slot's: the counter was read
  at H+0x12e10 instead of B+0x82bb0+0x12e10 — cosmetic, the flip detection
  keys on the ship state byte, not the turn.)
=> THE FLIP WITNESS EXISTS in bank-t261-t1255. That bank is the W4(a)
   instrument: post-flip triple vs the lane's cached endpoint candidates.

## F2 (MEASURED, scripts/tP10SHIPORDERF_frame2.py on bank-t261-t1255)
### F2a THE ENDPOINT KEY HOLDS ON THIS BANK: endpoint(mem-idx) - nearest star
NAME address = -0x1c on 20/20 endpoints (the tSYS2LANES6 F5 key law,
re-verified on a bank other than t338).

### F2b THE LANE CACHED PAIR IS THE SYSTEM-VIEW STUB VECTOR, AND ITS LENGTH
### LAW REPRODUCES EXACTLY (the frame question, first half ANSWERED).
lane Vernunft<->Atropos: cachedA = (-1200.0, 1557.4, -1326.8), cachedB =
-cachedA EXACTLY; the endpoint STAR triples (name-0x14, the strategic triple)
are Vernunft (320.6,-196.7,-228.3) / Atropos (155.0,18.1,-411.4), so
|starB - starA| = 327.2 and
    |cachedA| = 2371.9  ==  (25/22)*327.2 + 2000 = 2371.8   [tP10LANEFRAME F1
    stub-length law 25/22|d|+2000, reproduced to 0.1]
and cachedA is PARALLEL to (starB - starA): unit(starB-starA)*2371.9 =
(-1200.2, 1557.1, -1327.3) vs cachedA (-1200.0, 1557.4, -1326.8) — agreement
<= 0.5 units on all three axes.
=> THE CACHED PAIR IS +-T, THE SYSTEM-VIEW LANE STUB (origin = the viewed
   star = the field-frame origin, direction = the strategic lane delta, length
   25/22|d|+2000 field units = 13.6..14.9 cells at 160 units/cell). It is NOT
   a second coordinate system: it is the SAME field frame the ship triple
   lives in (tQ11SHIPARM W0/W1b), which is what W4(a) asked.

### F2c THE STATE-5 MARCH TRIPLE IS A LANE-LOCAL FRAME, NOT THE FIELD FRAME
(ships.md S21 item 4 CONFIRMED, and now tied to the stub): across 32 distinct
st5 rows the triple is (x = k*step, y in {0,1}, z = a LANE CONSTANT) and the
lane constant EQUALS +-T.z of that lane within ~15 units (Vernunft->Atropos
z=-1312 vs |T.z|=1326.8; Corncob->Crimea z=-1056 vs |T.z|=1045.3;
Sarsaparilla->Byzantium z=+1120, |cA|=2250). The march x saturates at
lane_len (S22 L1). Neither x nor the triple is a position in the field frame:
perp distance from the ship triple to the cached stub SEGMENT is 966..1162
(median 1063) — the st5 triple does NOT lie on the stub. So a mid-transit
position CANNOT be projected into the system view from the fields the vendor
keeps, and the vendor never asks: predicate fn 0x22304 (banked,
_wip_tP9SHIPGONE1 S1) admits states 1/2/3/4 and NOT 5, and the cosmos list
builder FUN_00028fc0 emits kind 0 star / 1 lane-line / 2 encounter only
(ships.md S23 L9). F0's re-scope stands: DRAWING mid-transit ships is not a
vendor behaviour; the port's "ship vanishes in the lane" is FAITHFUL.

## F3 (MEASURED THIS ITERATION, capstone over work/ascend_payload.bin — the
## 0x21f58 CALLER CENSUS + the y-flag) — THE ARRIVAL-SEED ENDPOINT IS CHOSEN
## BY THE SIGN OF THE SHIP'S STATE-5 y, AND THE CACHED PAIR IS THE FIELD-FRAME
## LANE-MOUTH VECTOR. THE W4(a) FRAME QUESTION IS ANSWERED.
Eight call sites of the arrival/placement tail 0x21f58: 0x22247, 0x22298,
0x43d1a, 0x43ee5, 0x49cf6, 0x4a93d, 0x4cd1f, 0x4d05d. The decisive one is the
ALL-SHIPS SWEEPER 0x43e98..0x43eea (verbatim):
    0x43e98 mov edi, 0x3a095            ; ship array
    0x43ea8 mov eax, [0x43489] >>16     ; ship count loop
    0x43ec3 cmp byte [edi+0x58], 5      ; STATE 5 ONLY
    0x43ec9 mov edx, [edi+0x59]         ; the LANE record
    0x43ecc mov ebx, [edi+0xa2]         ; THE SHIP TRIPLE'S y COMPONENT
    0x43ed4 test ebx, 0x7fffffff        ; y != 0 ?
    0x43edc (else) mov ecx, [edx+4]     ; y == 0 -> ENDPOINT B pointer
    0x43ed2 (else-if-zero kept) ecx = [edx]  ; y != 0 -> ENDPOINT A pointer
    0x43ee1 mov eax, ecx ; 0x43ee5 call 0x21f58
Inside 0x21f58 (re-read verbatim this iteration): `mov edi,eax` then
`cmp edi,[eax_lane]` -> take [lane+0x08]; `cmp edi,[lane+4]` -> [lane+0x14]
(the caller's choice is what selects the ENDPOINT TRIPLE; 0x21f58 only maps
pointer -> triple offset). So:
  *** THE STATE-5 y COMPONENT IS THE EXIT-END FLAG: y != 0 -> exit at the
  [lane+0x00] end (seed triple [lane+0x08]); y == 0 -> exit at the [lane+4]
  end (seed triple [lane+0x14]). ***
MEASURED CORROBORATION on bank-t261-t1255 (F2 rows): the st5 triples pair
y<->z sign exactly as this law predicts — lane Vernunft<->Atropos cachedA
z = -1326.8, cachedB z = +1326.8; the y=1.0 ships carry z = -1312.0 (the A
side, |z| match to 14.8 = the march-frame z rounding) and the y=0.0 ships
carry z = +1312.0 (the B side). S21 item 4's "y EXACTLY 0 or 1" is THIS FLAG,
not a coordinate.
FRAME ANSWER (F2b + this): the seed triple [lane+0x08]/[lane+0x14] = +-T, the
lane-MOUTH vector IN THE SYSTEM-FIELD FRAME (origin = the entered star,
direction = the strategic lane delta, |T| = 25/22*|starB-starA| + 2000 field
units, parallel within 0.5 units, 20/20 endpoints keying). The ship triple is
system-LOCAL (the field affine subtracts the VIEWED star at 0x1c43d while the
ship triple goes in RAW — tQ11SHIPARM W0), so the arrival law is exactly a
RE-EXPRESSION of the ship into the NEW system's local frame, AT THE LANE
MOUTH (13.6..14.9 cells out from the star along the lane), plus the cited
jitter (x,z += LCG%200 signed idiv, y -= 200.0, quantised g=32).
HONEST LIMIT: the bank's three 5->4 flips are STALE witnesses (prev slot
turn 1092, flip slot turn 1255 — a 163-turn ring gap; fuel/moves 0 at
observation, order kind 1 = walk-to-absolute-triple, so the observed P4 is
the ship's ORDER TARGET after 163 turns of walking, not its seed: |P4-cA|
1122.4 vs |P4-cB| 4333.1 discriminates NOTHING about the seed). WHAT IS
PINNED WITHOUT THEM: (i) the FRAME (F2b, 20/20 endpoints on a fresh bank);
(ii) the ENDPOINT SELECTION, statically load-bearing at 0x2203a:
`cmp ah,4 / mov dword [esi+0x59], edi` — the state-4 parent handle STORED BY
THE PLACEMENT TAIL ITSELF IS THE CHOSEN ENDPOINT POINTER, and the state-4
parent is the star the ship is IN (predicate 0x2237a, tP9SHIPGONE S1), so
"chosen endpoint == arrival star" is code-proven, not inferred; combined
with the measured cachedA = unit(B-A)*|T| (A=[lane+0], B=[lane+4]) the seed
vector in the ARRIVAL star's local frame is unit(otherStar - arrivalStar) *
(25/22*d + 2000) — the mouth of the arrival star's stub pointing BACK toward
the star the ship came from; (iii) the NOT-DRAWN-while-state-5 fact (F0). The
seed-time jitter band around the mouth needs a capture timed to an arrival
turn = named residue.

## F4 (2026-12-25) — THE FRAME, RESTATED FOR THE PORT, AND WHAT THE PORT DOES
## WITH IT. The stale-witness ambiguity (F3 honest limit) resolves GEOMETRICALLY
## from the stub-anchor law: the cached pair +-T is the pair of SYSTEM-VIEW
## STUB vectors — anchored at each endpoint star and pointing toward the other
## (tSYS2LANES F1: the drawer projects the endpoint stars and draws the stub
## from the viewed star; |T| = 25/22|d|+2000 re-verified on THIS bank:
## Vernunft->Atropos 2371.9 vs 2371.8, Corncob->Crimea 2250.7 vs 2250.7
## EXACT). A ship arriving at endpoint B appears at the mouth of B's stub =
## the point |T| away from B TOWARD A = unit(A-B)*|T| = cachedB. The y-flag law
## (F3) says exactly this: exit-end's own stub vector is the seed anchor.
PORT (docs/re/_wip_tP10SHIPORDERF.md is the law doc; campaign.cpp
seedShipFieldPos): the arrival seed moves from the DOCUMENTED DEFAULT (star
origin, W4(a) placeholder) to the MEASURED law —
    d = src - dst (port star triples, same units as the vendor's: shell-radius
        strategic units, 160/cell; port (x,y,z) <-> vendor (x,z,y) with the
        HEIGHT axis port-z <-> vendor-y per tP10LANEFRAME F1);
    mouth = unit(d) * (25/22*|d| + 2000)          [F2b stub-length law]
    posX = q(mouth.x + jx); posY = q(mouth.h - 200.0f); posZ = q(mouth.y2 + jz)
        (vendor axis order; jx/jz = the isolated shipPosLcg_ %200 draws IN THE
        VENDOR'S ORDER z-then-x per the 0x21feb/0x2200c instruction order;
        q = the S68 ties-away quantizer — the jitter now quantises WITH the
        mouth offset, exactly as 0x2202a quantises the summed triple).
Degenerate guard: from==target or bad indices (no lane) -> origin + jitter
(the old default; the vendor has no degenerate lane).
WHAT THIS FIXES VISIBLY: an ordered ship's FINAL hop now lands it at the
LANE MOUTH of the destination system (12.5..16 cells out along the lane stub,
the same point systemLaneDrops draws the stub to within the kLaneStubCells
fixed-radius approximation), not on top of the sun. The mid-transit DRAW the
task premise asked for (item (f) "ships moving between stars draw NOWHERE")
stays NOT DRAWN — F0 is the honest answer: predicate fn 0x22304 admits states
1/2/3/4 only and the cosmos builder emits no ship kind, so drawing a state-5
ship would be an invented affordance (D46). The port's mid-transit model
(from/target star indices, one hop/turn) already matches the vendor's
draw-nothing law.
LIVE-WITNESS STATUS: no new screenshot witness this iteration — the visible
change is the ARRIVAL position, which the NEW pin
shipfield_arrival_seed_lane_mouth_tp10shiporderf
(tests/test_shipfield_tp9shipgone.cpp, P8) checks against the measured mouth
geometry across a 30-lane census x 25 seeds: per-axis jitter bound [-215,+215]
around the mouth (199 jitter + 16 snap), dot(pos, src-dst) > 0 (the seed is on
the FAR side of the destination — the pre-F star-origin seed FAILS this on
long lanes, mutation-check by construction), exact y = snap(mouth_z - 200),
S68 32-grid stamps, and the degenerate no-lane branch keeps the old
[0,192]/-192 band (P7 re-pinned). Suite 1138/0 (was 1137/0 + the new test).
A live in-game arrival screenshot needs a UI session timed to an arrival
turn — deferred, the law evidence is the bank + static citations above.
