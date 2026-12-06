# tPLN2-3 — D43 planet item 3: orbital SHIP slot draws MISSILE BASE art

Status: IN PROGRESS. Task: measure the vendor orbital-slot item ART selector
and find why the port shows Missile-Base art for an orbital ship project.

## T1 — THE BANKED "NO ITEM-23 BRANCH IN 0x3c8b0" CLAIM IS REFUTED (static)

docs/re/_wip_tPF4.md P4 / _wip_tPLV2.md SEAMS claim producer 0x3c8b0 (the
ORBITAL leg) has NO item-23 branch — only 0x3c84c swaps the race lib. WRONG.
work/r331_disasm.txt 47945.. (0x3c8b0 verbatim):

    3c8d4: mov ax, ds:0x6fd80          ; default lib = planitem.shp (id 30)
    3c8da: dx = si (item idx); WORD[edi] = ax
    3c8e5: WORD[ecx] = 0               ; selector default 0
    3c8ed: eax = [ds:0x43508 + 0x10]; eax += idx*4     ; SUB-TABLE ptr
    3c8f6: dl = BYTE[eax+1]            ; sub-table byte +1
    3c8fb: if dl != 0xff: WORD[ecx] = dx (selector = item idx)
    3c908: else: if BYTE[eax] & 8: WORD[ecx] = 0x27    ; RECORD 39 GENERIC
    3c91a: cmp ax(dx), 0x17; jne 0x3c973               ; *** SHIP BRANCH ***
    3c929: call 0x396cc (item idx -> ship/design record)
    3c930: eax = [[esi]+0x54] sar 16   ; design index (t298 pointer law)
    3c936: ax = WORD[eax*2 + 0x6fd60]  ; per-race smship lib  -> WORD[edi]
    3c941: assert shiprec+0xa7 byte24 >= 0 && shiprec+0xaa < 4 (0x48a)
    3c968: WORD[ecx] = sxw BYTE[esi+0xaa]  ; SELECTOR = ship record +0xaa

So for item 23 the orbital leg overrides BOTH the lib (race smship table) and
the selector (ship-record byte +0xaa, design class index 0..3). tPF-4's
conclusion "orbital Ship drawing its planitem icon is CORRECT vendor
behavior" is dead; the TPF4-B seam (sub-table selector) is the live lead.

## T2 — FULL ORBITAL-LEG READ (caller 0x3c4d9..0x3c723 + 0x3c8b0), CLOSED

CALLER (paint loop 2, cell loop over WORD[rec+0x1a] cells, cell dword at
[[ds:0x43508]+0x10] + cell*4, ITEM = BYTE[cell+1] at 0x3c508):
- 0x3c5e8: item == 0xff -> skip art, hover-only arm 0x3c546 (tPLN2-2 law);
  else 0x3c614 call 0x3c8b0(cell) -> (lib out edi, selector out ecx).
- 0x3c62d: scale esi = 0x10000, EXCEPT item == 0x17 -> 0x8000 (HALF).
- 0x3c637..: if WORD[rec+0x52] == cell (the build-queue cell) draw the
  progress TEXT overlay (0x76e30 palette 0x96 hover / 0xf2 else, 0x5d5a1
  string 0x4850c) — build-progress label seam, NAMED, out of scope.

0x3c8b0 VERBATIM (the TPF4-B seam RESOLVED — the "sub-table indexed by
item" reading was WRONG; the sub-table IS THE CELL ARRAY indexed by the
CELL ITSELF): arg edx/si = the CELL INDEX (caller passes WORD[esp+0x330]);
- lib := WORD ds:0x6fd80 (planitem.shp id 30); selector := 0.
- assert 0x3c8bb cell < WORD[rec+0x1a] (cell count — only coherent under
  the cell-index reading).
- 0x3c8ed eax = [rec+0x10] + cell*4 = THE CELL; sel := item byte iff
  BYTE[cell+1] != 0xff (0x3c903 stores dx = the item); else sel := 39 iff
  BYTE[cell] & 8 else 0 (0x3c908..0x3c910). Occupied-paint caller never
  passes 0xff (0x3c5e8 skips empty), so FOR EVERY OCCUPIED CELL THE
  SELECTOR == THE ITEM BYTE — the port's planitemLib.record(item) is
  CORRECT for non-Ship items.
- ITEM-23 SHIP BRANCH 0x3c91a..0x3c970 (REFUTES the banked tPF-4 "no
  item-23 branch" claim): ship := 0x396cc(world ds:0x43508, cell);
  lib := WORD[([ship+0x54] sar 16)*2 + ds:0x6fd60] — [ship+0x54]>>16 is
  the SPECNUM (tSYSSCR-9j G3: == ds:0x7458e viewer specnum for own ships),
  table = the tPF-4 P-permutation smship{P[specnum]}; selector :=
  sx_word(BYTE[ship+0xaa]) = HULL CLASS, asserted < 4 at 0x3c94e (guarded
  by [ship+0xa7]>>24 >= 0); smship*.shp have EXACTLY 4 records (measured
  this session: smship00 = 4 x 111x157) — selector = record index.
- GHOST leg 0x3c3c3 (pick-pending, tPLN2-2 paint gate 2) uses 0x3c84c:
  item 0x17 -> lib = WORD[byte[planet+0x57]*2 + 0x6fd60] (planet owner
  specnum), selector 0, AND scale 0x8000 at 0x3c3ec (half). So a pending
  SHIP ghost draws smship{planet-race} record 0 at HALF scale, NOT the
  planitem icon.

## T3 — THE PORT DEFECT (measured in code)

rewrite/src/ui/ui.cpp orbital loop 3454-3461 blits planitemLib.record(item)
for EVERY occupied slot incl. item 23 Ship -> planitem.shp record 23 (the
"Ship" icon in the 69x69 orbital art band, span 3183 — the art the user
reads as a missile base). The vendor draws smship{specnum} record =
hullClass at 0.5 scale. Same defect in the tPLN2-2 pick-ghost leg (3415-
3423: blits planitemLib.record(planetPick); vendor = race smship record 0
half scale for item 23). The PLANLIST row leg (3577-3609) ALREADY does the
race-lib swap (tPF-4) with record 0 — only the orbital/slot legs were built
on the refuted "no item-23 branch" claim.

## T4 — MEASUREMENT (scripts/tPLN23_orbital_ship_probe.py, 34 banked saves)

kind-3 (orbiting) ship records vs item-23 orbital cells (cell byte1==23 at
index >= surfaceCells, slot array via +0x10 ptr +0x88 law):
- 169 kind-3 ships across 34 saves; **169/169 ship.parent (+0x59,
  guest-physical, +0x88 law) == a planet record holding an item-23 orbital
  cell**. Cells (251) exceed ships (169) because the vendor creates the ship
  record at ORDER time (tSHIP-ORBIT seam W2(a)) — cells under construction
  have the item byte set with no record yet; the port creates at completion.
- HULL-CLASS selector BYTE[ship+0xaa]: histogram {1:106, 2:7, 3:56} — three
  distinct values, ALL inside the 0x3c94e assert domain 0..3 = smship record
  index (smship*.shp have exactly 4 records, 111x157 each). NOT a constant:
  the orbital slot art record genuinely varies per ship — the port's fixed
  planitem record cannot reproduce it.
- specnum [ship+0x54]>>16 == 0 for all 169 (banked saves are player-race
  ships; the 0x6fd60 table r0 -> smship19 per tPF-4 P6).
=> LAW CONFIRMED: orbital occupied slot art = smship{P[specnum]}.shp record
   BYTE[ship+0xaa] (hull class) at 0.5 scale; non-ship items = planitem
   record == item byte (0x3c8b0 selector == item for occupied cells).

## T5 — PORT

1. ShipInTransit gains paint-side `orbitCell` (precedent: birthTurn,
   hullClass — GAP-ROW-16 boundary stays; set at build completion from
   ps.pendingCell, the cell the order took).
2. ui.cpp orbital loop: item==23 -> smshipLibs[owner specnum]
   .record(hullClass) at 0.5 scale centred in the 70px slot (0x3c632 scale,
   0x3c936 lib, 0x3c968 record); fallback planitem when no orbiter record
   (under-construction cell — vendor has a record from order time, named
   seam W2(a)) or lib refused.
3. ORBITAL GHOST ARM (same loop, 0x3c3c3 — loop 2 IS the orbital loop:
   seeded at surfaceCells 0x3c39c): empty hovered cell + pick pending +
   checker pass -> blit via 0x3c84c selector: item -> planitem record item;
   item 23 -> smship{planet-owner specnum} RECORD 0 at 0.5 scale (0x3c88e
   uses byte[planet+0x57] = planet owner specnum, NOT the ship's). The port
   had NO orbital ghost at all (tPLN2-2 landed the surface arm only) —
   porting the whole arm.
4. Comment fixes: the ui.cpp block citing "0x3c8b0 has NO item-23 branch"
   (refuted) is rewritten citing T1/T2.

## T6 — OPEN QUESTIONS / SEAMS
(a) build-progress TEXT overlay on the queue cell 0x3c637..0x3c70d (string
    0x4850c, pal 0x96 hover / 0xf2) — NAMED, out of scope for item 3.
(b) under-construction orbital ship: vendor draws the order-time ship record
    (hull class from the design), port falls back to planitem rec 23 until
    completion (W2(a) seam, named).
(c) the 0x3c8b0 EMPTY-cell leg (sel 39 iff cell class byte & 8 = rock)
    serves other callers (0x3bf0d, 0x3d07e) — the occupied-paint caller
    never hits it; NAMED, not ported.

## T7 — PORT + PINS + MUTATION (LANDED)

PORT: ShipInTransit.orbitCell (campaign.h, stamped at the build-completion
tail from ps.itemCells.back() — the port analog of the vendor cell word+2
ship index); planetview.cpp orbitalShipForCell (cell->orbiter resolution,
0x396cc analog) + orbitalGhostVisible (0x3ba72/0x3c3c3 ghost gate: pending +
EMPTY + checker pass + foreign guard twin); ui.cpp orbital loop rewritten:
occupied ship slot -> smshipLibs[specnum].record(hullClass) at 0.5 scale
(0x3c936/0x3c968/0x3c632), occupied non-ship -> planitem record == item byte
(the 0x3c8b0 selector law), empty+pick -> ghost arm (0x3c84c selector: Ship
-> smship{planet-owner specnum} rec 0 half scale, else planitem rec item),
empty+no-pick -> the tPLN2-2 pal-150 outline (unchanged, arms mutually
exclusive on +0xab). specnum via speciesSpecnumOfOwner (the tPF-4 witness
hazard: smshipLibs is SPECNUM-indexed, file number != specnum).

PINS rewrite/tests/test_orbitalship_tpln23.cpp x4 (suite 804/0 = 800 + 4):
P1 cell->orbiter resolution table (per-cell disambiguation, bounds);
P2 build-completion stamps orbitCell == the itemCells ring cell (4 seeds);
P3 ghost gate table (pending/empty/hovered-slot-only/mutual-exclusion/
foreign-guard, item 5 Create-Colony exemption);
P4 wiring source pins (ship arm routes through orbitalShipForCell + smship
0.5-scale blit; ghost guard LIVE; the refuted "NO item-23 branch" comment is
gone from the orbital block region).

MUTATION 8/8 CAUGHT (scripts/tPLN23_mutate.sh, md5-verified restore, suite
804/0 after restore): M1 ship branch dead (the D43 defect itself, 6 FAILs),
M2 orbitCell unstamped, M3 ghost EMPTY-gate removed, M4 ghost pending-gate
removed, M5 hull-class record fixed to 0, M6 full-scale ship blit, M7 ghost
wiring dead-guard, M8 foreign guard removed.

CORRECTIONS BANKED IN PLACE: _wip_tPF4.md P4 + _wip_tPLV2.md SEAMS carry
SUPERSEDED banners (the "0x3c8b0 has NO item-23 branch" claim was a partial
read — the branch is at 0x3c91a; the TPF4-B "sub-table indexed by item"
reading was wrong — [rec+0x10]+4*idx IS the cell array indexed by the CELL,
so for occupied cells the selector == the item byte, which is why the
planitem default was right for everything EXCEPT item 23).
