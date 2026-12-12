# tORBIT-CELL — CLOSE THE OQ-PLNSCR orbitCell-KEY SEAM
# (STATE.md NEXT tORBIT-CELL 2026-12-11; residue clause of OQ-PLNSCR item 3,
#  docs/re/_wip_tSYS2SHIPART.md S6 "NOT EXPLAINED / STILL OPEN").
# CLAIM UNDER TEST (the port's own comment, planetview.cpp:488): the cell ->
# ship binding is ShipInTransit::orbitCell, stamped ONLY at build completion
# (campaign.cpp:1890), so "an orbiter that reaches orbit by a route OTHER than
# build-completion has orbitCell == -1 and the planet view falls through to
# planitem record 23". Task: measure the VENDOR's binding, then census the save
# bank for orbiters the port's stamp would miss.

## F1 — THE VENDOR HAS NO orbitCell FIELD: THE BINDING LIVES IN THE PLANET'S
##     SLOT ARRAY (word2 HIGH BYTE = SHIP RECORD INDEX), AND THREE SITES WRITE IT.

Disasm source: work/r331_disasm.txt (restored image work/ascend_restored.bin).

GETTER  fn 0x396cc (eax = planet rec, edx = cell)  [0x396cc..0x3975c]:
  0x396d3 assert cell < WORD[planet+0x1a]            (assert 0x400)
  0x396ec esi = [planet+0x10]                        (slot array base)
  0x396f2 ax  = WORD [esi + cell*4 + 2]              (slot word2)
  0x396fc sar ax,8 / 0x39702 and 0x7f                -> THE SHIP RECORD INDEX
  0x3970c assert idx < 0x6b                          (assert 0x404)
  0x3972a eax = [idx*0x162 + 0x3a0e9]; 0x39733 assert its >>16 != 0xffff
                                                      (assert 0x405: record live)
  0x3974e return 0x3a095 + idx*0x162                 (the ship RECORD POINTER)
=> slot stride 4 = {byte0, byte1 = ITEM ID, word2}; word2 = (shipIdx << 8) |
   activeBits. Ship pool = ds:0x3a095, stride 0x162, capacity 0x6b = 107.

SETTER  fn 0x39760 (eax = planet, edx = cell, ebx = ship REC POINTER)
  [0x39760..0x3980e]:
  0x39769 assert cell < [planet+0x1a]   (0x40e)
  0x39780 assert cell >= [planet+0x18]  (0x40f)  <-- ORBITAL RING ONLY
  0x39799 idx = (ebx - 0x3a095) idiv 0x162 ; 0x397b2 assert idx < 0x6b (0x413)
  0x397d3 assert ship[idx]+0x54 >>16 != 0xffff      (0x414: owner live)
  0x397fa/0x39806 word2 = (word2 & 0x00ff) | (idx << 8)
=> THE BINDING IS ONE 7-BIT FIELD IN THE PLANET'S ORBITAL SLOT, not a ship
   field. The port's orbitCell is a MIRROR of this field stored on the ship;
   the vendor never stores it on the ship (the ship stores only kind +0x58 = 3
   and parent +0x59 = planet record).

THE THREE WRITERS (all three call 0x39760 — grep "call 0x39760" = exactly 3
hits in the restored image: 0x3987c, 0x3b860, 0x3f87b):

 W1 0x3987c  inside fn 0x39810 = THE LANDING PATH (tSHIPORBIT W1.2). Verbatim
    0x39810..0x39891: gate planet+0x57 owner vs ship+0x54>>16, else combat
    0x39a00; scan ring slots 0x39834 start = WORD[planet+0x18], 0x39847 end =
    WORD[planet+0x1a], step +4 (0x39841), hit-test 0x39852
    BYTE[esi+slot*1+1] == 0xff (FREE); on find 0x39859 ship+0x58 := 3,
    0x3985d ship+0x59 := planet, 0x39863 slot byte1 := 0x17, 0x3986b word2 := 1,
    0x3987c call 0x39760(planet, edx = THE FOUND SLOT, ebx = ship).
    => A SHIP THAT ARRIVES BY MOVEMENT AND LANDS GETS ITS SLOT MARKER WRITTEN
       IN THE SAME BASIC BLOCK AS THE KIND-3 STAMP. There is no route to
       kind == 3 that skips the marker.
 W2 0x3b860  UI path (fn ~0x3b80d): ebx = record from 0x40de0 over the
    design/owner table ds:0x12e16 + idx*0x162 (0x3b821 bl = BYTE[rec+0x57],
    0x3b832 eax = bl*33*8 + 0x12e16), edx = cell [ebp-0x14]; then 0x3b89a
    0x396cc(planet, cell) feeds 0x4da1c — i.e. it SETS the marker and reads it
    straight back.
 W3 0x3f87b  build/allocation path (fn ~0x3f7dd): 0x38818(planet, 0x17)
    ALLOCATES a ring cell for item 23 (0x3f83e fail if 0xffff), 0x40de0
    get/create the ship record, 0x40358, then 0x39760(planet, edx = si = the
    allocated cell, ebx = the record).
    => THE SHIP'S MARKER IS WRITTEN WHEN THE BUILD SLOT IS ALLOCATED, i.e. at
       CONSTRUCTION TIME, not at build completion.

CONSEQUENCE FOR THE COMPLETION BLOCK: t345 S5 banked that completion writes the
CONSTANT 15 / 35 into word2's high byte when the item-table flag bit 0x8 is set
(0x3927a/0x3928b). If that ran for item 23 it would clobber the real ship index
with 15, and the getter would then assert-fail or resolve the wrong record for
every orbiter whose index != 15. So either item 23 lacks flag bit 0x8, or the
completion write is gated off for ships. MEASURE, DON'T ASSUME: read the item
table flag for item 23 from a save and read the completion block's gate.

CONSEQUENCE FOR THE PORT (stated before measuring, so the census can refute it):
the port's orbitCell is stamped at completion (campaign.cpp:1890) which is the
WRONG TIME (vendor: at allocation), and it is stamped on ONLY ONE route
(build completion) where the vendor stamps on THREE (allocate, UI assign,
land). A port ship that lands into orbit therefore has no cell and the planet
view falls through to planitem 23 — the reported symptom. The fix keyed on the
vendor's field is: the binding is the PLANET'S slot array, so the port should
resolve cell -> orbiter by the slot marker (its ps.items/ps.itemCells already
carry item 23 per cell), not by a ship-side stamp.

## F2 — MEASURED: THE BINDING IS WRITTEN AT ORDER TIME, AND THE SLOT'S ACTIVE
##     BIT (word2 bit0) IS WHAT SEPARATES UNDER-CONSTRUCTION FROM ORBITING.
##     scripts/tORBITCELL1_vendor_binding.py, 220 saves (work/r1/bank-play-20261111,
##     bank-t1086-preplay, bank-t1096, bank-t1253-preresolve, bank-t1254,
##     playcap/save-bank-20261207) + 20 saves (work/r1/playcap/save, turn 1086).

Ship kind byte (+0x58) histogram over the pool (0x3a095 stride 0x162, cap 0x6b),
220 saves:
    kind 0 (dead/free) 15740   kind 1 (UNDER CONSTRUCTION) 440
    kind 3 (ORBITING)  1280    kind 4 (in system) 2780      kind 5 3300
Item-23 (Ship) orbital slots in the same saves, slot word2 split:
    marker != 0 AND bit0 SET   1280   <- equals the kind-3 count EXACTLY
    marker != 0 AND bit0 CLEAR  440   <- equals the kind-1 count EXACTLY
    marker == 0 AND any          0   <- NO item-23 slot EVER lacks a marker
BACK-LINK TEST (kind-3 ship -> its parent planet record via +0x59 + 0x88, then
scan that planet's ring for the item-23 slot whose marker == the ship's pool
index): 1280 FOUND / 0 MISSING. The parent-pointer translation is the SAME
+0x88 heap constant r1_income_law.find_records uses for [planet+0x10] -> slot
array, and it resolves 1280/1280, so that constant is confirmed a second time.
  MEASUREMENT PITFALL (cost one false run): D_BASE + H (0x242000 + H) IS
already obj1's memory base — it equals B + 0x82bb0. Adding r1_slot.OFF again
double-counts 0x82bb0 and reads the kind byte as 128..140 and the turn as 0.
The arbiter template adds image offsets to `base` directly; copy THAT form.

READ WITH THE DISASM (F1), THIS IS THE LAW, AND IT IS NOT WHAT THE PORT DOES:
  * ORDER TIME (0x3f82e -> 0x38818 allocates the ring cell for item 23, then
    0x40de0 get/create the ship record, then 0x3f87b 0x39760 stamps marker =
    that record index). The marker therefore EXISTS FROM THE MOMENT THE SHIP IS
    ORDERED, while the ship record is still kind 1 (under construction).
  * COMPLETION (0x391fe `cmp BYTE [planet+0x54],0x17` -> 0x3920d
    `or BYTE [slot*4+2],0x2`) sets bit1, and 0x49c14 moves the record to kind 3.
    Item 23's FLAGS word is 0x0000 MEASURED (runtime item table member
    0x2b5ec8, stride 0x28, FLAGS u16 @+6, read from work/r1/playcap/save/41.sav
    for all 39 items), so the completion block's CONSTANT-marker write
    0x3927a/0x3928b is GATED OFF for ships by `and al,0x8 / je 0x39290`
    (0x39245/0x3924c). t345's "completion writes the constant 15" therefore
    NEVER touches a ship slot — the marker is never clobbered. Closes the F1
    open question. (Item 23's NAME field reads empty in that dump because the
    name starts at +0x11, not +0x10; items 5/17/26/28 decode correctly, which
    is the anchor that validates the table base.)
  * LAND (0x39859..0x3987c) sets word2 := 1 (bit0 ACTIVE) AND the marker.
  * EMPIRICALLY bit0 == (ship kind == 3) on all 1720 item-23 slots sampled:
    1280 active + kind-3, 440 inactive + kind-1, zero exceptions, zero
    markerless slots. bit1 (the completion bit 0x3920d) is not part of the test.

## F3 — THE CONSEQUENCE: THE VENDOR DRAWS THE HULL ART DURING CONSTRUCTION,
##     AND THE PORT DRAWS THE MISSILE-BASE ICON THERE. THE RESIDUAL HALF OF
##     D44 item 8 THAT tSYS2-SHIPART COULD NOT EXPLAIN.
DRAW ARM fn 0x3c8b0 (verbatim 0x3c8b0..0x3c975, the orbital-slot selector):
  0x3c8d4 default selector = WORD ds:0x6fd80 (planitem lib, the i=16 slot)
  0x3c8f6 dl = BYTE[slot*4+1]  (the slot's ITEM byte — and NOTHING ELSE; the
         arm never tests word2 bit0, so the ACTIVE bit does not gate the draw)
  0x3c8fb if item == 0xff: 0x3c908 al = BYTE[slot*4] & 8 -> if set, selector =
         0x27 (the unbuildable-cell record), else the planitem default stands
  0x3c91a if selector == 0x17 -> 0x3c929 call 0x396cc(planet, cell) -> ship
         record; 0x3c936 lib = WORD[ds:0x6fd60 + 2*(record+0x54 >> 16)] (OWNER,
         as tSYS2-SHIPART measured); 0x3c968 record = BYTE[record+0xaa] hull
         class, asserted < 4 at 0x3c94e.
So for a cell whose item byte is 23 the vendor draws THE SHIP'S HULL ART
whenever the marker is set — construction included, because the marker is
stamped at ORDER time (F2) and the active bit is not consulted.
THE PORT: orbitalShipForCell (rewrite/src/ui/planetview.cpp:488) keys on
ShipInTransit::orbitCell, which campaign.cpp:1890 stamps ONLY at build
COMPLETION, and ui.cpp ~4158 falls through to planitemLib.record(item) for
item 23 — the Orbital Missile Base icon — for the whole construction window.
Worse, the port never puts item 23 into ps.items/ps.itemCells until completion
(campaign.cpp appends at the completion tail), so during construction the
port's ring cell is EMPTY and shows NOTHING at all, while the vendor shows the
ordered ship's hull. BOTH halves share one root cause: the port models the
vendor's SLOT-SIDE marker as a SHIP-SIDE stamp made late.

## F4 — THE VENDOR'S LEAVE-ORBIT FREES *THE CELL*, KEYED BY CELL NUMBER
##     (0x49d30 dispatch leg, verbatim 0x49d67..0x49deb) — THE PORT FREES THE
##     FIRST ITEM-23 ENTRY, WHICH IS A DIFFERENT SHIP'S CELL WHEN A PLANET HAS
##     MORE THAN ONE ORBITER. MEASURED THAT THAT CASE IS REAL.

0x49d30 fn (kind dispatch `dec al / cmp al,4 / ja 0x49e18 / jmp [eax*4+0x35168]`,
0x49d4d..0x49d5f) — the kind-3 leave-orbit leg:
  0x49d67 esi = [ecx+0x59]                      ; esi = the PARENT PLANET
  0x49d6a dx  = [esi+0x52]                       ; the planet's QUEUE CELL word
  0x49d6e assert dx < [esi+0x1a]                 (assert 0x295)
  0x49d8d call 0x396cc(planet, that cell)        ; resolve the cell's SHIP
  0x49d92 cmp eax, ecx / je 0x49da7              ; ASSERT 0x297: the cell's ship
                                                 ;   IS THIS SHIP
  0x49db9 BYTE [ecx+0x58] := 4                   ; kind 3 -> 4
  0x49dc2 DWORD [ecx+0x59] := 0x13bc5 + star*0x5c ; parent PLANET -> STAR
  0x49dc7 call 0x220a8                           ; the placement fn (tSHIPORBIT W1.3)
  0x49dd2 BYTE [esi+0x54] := 0xff                ; planet's pending item := none
  0x49ddb if cell == 0xffff -> done
  0x49de0 BYTE [[esi+0x10] + cell*4 + 1] := 0xff ; FREE THAT CELL'S ITEM BYTE
  0x49de5 WORD [esi+0x52] := 0xffff              ; clear the queue cell
So the vendor's release is CELL-KEYED and it ASSERTS the cell resolves to the
departing ship (0x49d92, reporter msg 0x297 at 0x8517f). Freeing some other
ship's slot is not a legal vendor state — it trips the assert.

THE PORT (rewrite/src/game/campaign.cpp):
  shipLeaveOrbit  :2437..2444  frees the FIRST ps.items entry == item 23,
      ignoring sh.orbitCell entirely.
  abandonCell     :2386..2392  erases the FIRST orbiters_ record whose
      orbitStar == star, ignoring the abandoned cell.
Both are the same root cause as the NEXT ACTION's seam: the port keeps the
cell->ship binding in the ship record (orbitCell) but then resolves it by
SEARCH, so the binding is only ever consulted one way and never honoured the
other way.

MEASURED THAT MULTI-ORBITER PLANETS ARE REAL (scripts/tORBITCELL1_vendor_binding.py
corpus, distinct save snapshots): item-23 slots per planet = {1: 6, 3: 2}. Two
distinct snapshots carry a planet with THREE occupied ship slots:
  work/r1/playcap/save/41.sav planet member 2559337 cells 73/74/75 -> markers 32/33/5
  work/r1/playcap/save/41.sav planet member 2544577 cells 73/75/76 -> markers 25/31/3
(the user's own turn-1086 game). So the port's first-match release is wrong on
the user's own saved state: with three orbiters at one planet, leaving orbit
frees the wrong cell and abandonCell kills the wrong ship.

## F5 — PORT FIX LANDED + MUTATION-PROVEN (this iteration)

CODE (rewrite/src):
  game/campaign.cpp shipLeaveOrbit (~:2437) — the slot-free is now CELL-KEYED:
      frees the item-23 entry whose itemCells[i] == sh.orbitCell (the port
      analog of 0x49de0 freeing `[planet+0x10] + cell*4 + 1` for the cell read
      at 0x49d6a), instead of the FIRST item-23 entry in the vector. If the
      record names no cell, NOTHING is freed — the vendor's 0x49d92 assert
      makes "free a stranger's slot" an illegal state, not a fallback.
  game/campaign.cpp abandonCell (~:2386) — the ship leg now erases the orbiter
      whose orbitCell == the abandoned cell (0x3d856 loads the hovered cell ->
      0x3d862 0x396cc resolves THAT cell's ship -> 0x3d867 0x49d2c death
      handler), instead of the first orbiter at the star.
  ui/planetview.cpp orbitalShipForCell was ALREADY cell-keyed (tPLN2-3); it is
      now pinned (M3 below) rather than merely asserted in a comment.

PINS rewrite/tests/test_orbitcell_torbitcell.cpp (3, all pass):
  P1 leave_orbit_frees_the_named_cell_not_the_first_torbitcell — two orbiters
     staged on ring cells surf+0 / surf+2 with matching item-23 slot entries;
     releasing the surf+2 orbiter frees surf+2 and LEAVES surf+0 occupied.
  P2 orbital_ship_for_cell_resolves_by_cell_torbitcell — cell->orbiter
     resolution is per-cell (0x396cc), an empty ring cell resolves to -1, and
     after the release the freed cell resolves to -1 while the survivor's cell
     still resolves.
  P3 abandon_cell_kills_the_cells_own_ship_torbitcell — abandoning the surf+2
     cell erases the surf+2 orbiter and KEEPS the surf+0 orbiter alive.
  Fixture pitfall hit and banked: the first draft returned `ag::Campaign*`
     into a local std::optional — use-after-free, segfault at test ~910. The
     fixture must RETURN the optional (the owner), not a pointer into it.

MUTATION PROOF scripts/tORBITCELL_mutate.sh (MUT_EXIT=0, md5-verified restore
of BOTH campaign.cpp and planetview.cpp):
  M1 shipLeaveOrbit back to first-item-23-match  -> CAUGHT, 2 failing checks
     (test_orbitcell_torbitcell.cpp:179 and :182 — exactly the two sides of
     the law: named cell freed, other cell intact).
  M2 abandonCell back to first-orbiter-at-star   -> CAUGHT, 1 failing check
     (:224 the surviving orbiter must still own cell A).
  M3 orbitalShipForCell star-only (ignores cell) -> CAUGHT, 5 failing checks.
  Suite after restore: 913 tests, 0 skipped, 0 failed (was 910 before the 3
  new pins).

PLAYER-VISIBLE vs LATENT (honest scope):
  * abandonCell HAS a UI caller (ui/ui.cpp:1893, the planet popup's Abandon
    button), so the abandon half is player-visible: on a planet hosting more
    than one orbiter (measured real: the user's own turn-1086 save, planet
    member 0x26f095, three orbiters at cells 73/75/76), abandoning one orbital
    ship slot used to erase a DIFFERENT ship from the fleet and leave the
    abandoned cell's orbiter alive.
  * shipLeaveOrbit has NO ui/ caller today (grep: only campaign.cpp's
    definition and a sysview.cpp comment) — the launch path does not route
    through it yet, so that half is correctness-for-the-record, not a
    player-visible change. NOT claimed in the CHANGELOG as shipped behaviour.

WHAT THIS ITERATION DOES NOT CLOSE (kept open in OQ-PLNSCR):
  * The CONSTRUCTION-WINDOW half of F3 (the vendor stamps the marker at ORDER
    time 0x3f87b and its draw arm 0x3c8f6 reads only the slot's item byte, so
    the vendor shows the ordered ship's hull while it is still being built;
    the port has no item-23 cell entry until completion, so it shows nothing).
    Fixing that means moving the port's item-23 cell entry from completion to
    order time, which touches the build-queue completion chain
    (campaign.cpp ~:1696/1785) — a separate, larger change than this seam, and
    it needs its own witness for what the port should draw mid-build.
  * hullClass (BYTE[ship+0xaa]) for NON-HUMAN hulls is still unverified
    (tSYS2-SHIPART S6 residue; the corpus was single-lineage player ships).

### F2b — THE ORDER-TIME HALF, MEASURED (census extended to 240 saves, all
### banks incl. work/r1/playcap/save): the back-link holds for KIND 1 TOO.
    kind 1 (UNDER CONSTRUCTION): back-link FOUND 440 / MISSING 0
    kind 3 (ORBITING):          back-link FOUND 1360 / MISSING 0
A kind-1 record is a ship still being BUILT, and its index is ALREADY in its
planet's item-23 slot marker. That is the direct measurement of the F1 static
reading (0x3f87b stamps 0x39760 at ALLOCATION time, before completion): the
cell->ship binding exists from the moment the ship is ordered, NOT from build
completion. The port stamps orbitCell at completion only (campaign.cpp:1890),
which is the timing half of the seam; F5 fixes the KEYING half and leaves the
timing half open (named in F5's open list).

## F6 — ORDER-TIME SLOT OCCUPANCY, READ VERBATIM (tORBIT-CELL-B step 1).

Static source: work/r331_disasm.txt (restored image), read this iteration.

W1 THE ORDER WRITER 0x38840 WRITES THE SLOT'S ITEM BYTE AT ORDER TIME, FOR
   EVERY ITEM EXCEPT AUTOMATION. Cmd dispatch 0x388ba (cl==2/3 -> 0x38a38, the
   human-order leg): after the checker 0x38a65, 0x38af5 clears +0x52, 0x38b12
   stores the ordered cell when table flag bit 0x2 is clear, and 0x38b16
   `cmp dl,0x23 / je 0x38b1e` SKIPS ONLY ITEM 35 (Automation) before 0x38b1b
   `mov BYTE [edi+0x1],dl` — dl = the ORDERED ITEM ID, edi = the slot. So a
   queued build OCCUPIES its slot (byte1 = item id, word2 bit0 CLEAR) from the
   moment of the order. The cmd-0 leg 0x38948/0x38958 writes byte1 AND
   `word2 := 1` (active) — that leg is the non-human/AI path, not the builder.
W2 THE SHIP ORDER ALLOCATES THE RING CELL AT ORDER TIME (fn 0x3f7dd, verbatim
   0x3f82e..0x3f88d): 0x3f837 0x38818(planet, 0x17) -> picker 0x3875c (empty +
   checker 0x3830c among slots < [planet+0x1a]) -> writer 0x38718 calls 0x38840
   with cmd=2 (0x3873f `mov ecx,0x2`); 0x3f843 refuses on 0xffff; 0x3f84b
   0x40de0 get/create the ship record (kind 1); 0x3f86d 0x40358; 0x3f87b
   0x39760 stamps word2 = (recIdx<<8)|low — marker SET, bit0 still CLEAR.
W3 COMPLETION ONLY SETS THE ACTIVE BIT AND FLIPS THE RECORD KIND: the
   completion tail 0x3917a `or BYTE [eax+0x2],0x1` sets bit0 on the QUEUE CELL
   (+0x52 read at 0x3913d), and 0x3917e `cmp BYTE[+0x54],0x17` -> 0x3918c
   0x396cc(cell) -> 0x391ba 0x49c14 (kind 1 -> 3, 0x49cd6). The getter at
   0x3918c PROVES the marker already resolves before completion. Item 23's
   flags word is 0x0000 (F2 measured), so the constant-marker write 0x3927a is
   gated off and the marker survives completion untouched.
W4 THE RECALC SKIPS INACTIVE SLOTS, AND SKIPS SHIP SLOTS ENTIRELY: recalc
   fn 0x38ba4 reads word2 bit0 at 0x38ca4-0x38cb8 (`and edi,0x1; je 0x38c07`)
   and the INACTIVE leg 0x38c07 starts `cmp cl,0x17 / je 0x38c79` — an
   under-construction ship slot contributes NOTHING (no income line, no pop).
   The ACTIVE leg 0x38cbe adds the table contribution bytes. => THE VENDOR'S
   MID-BUILD SHIP OCCUPIES THE CELL (byte1) BUT IS NOT AN ACTIVE SLOT.
W5 THE ORDER-TIME CANCEL KILLS THE QUEUED SHIP: 0x38a9f — when a NEW order
   arrives while +0x52 names a slot whose byte1 == 0x17, the writer calls
   0x396cc(+0x52 cell) then 0x49d2c (the death handler F4), and 0x38ae2 frees
   the slot (byte1 := 0xff) when its bit0 is CLEAR. 0x38a13 clears +0x52/+0x54
   when the cancelled cell IS the queue cell. Queue-cancel is CELL-KEYED
   (confirms F4's cell-keying on the cancel leg too).
W6 THE PICKER EXCLUDES THE MID-BUILD CELL: 0x3875c picks among slots with
   byte1 == 0xff (0x387a6) — a queued build's cell is occupied, so no other
   order can be allocated into it.

DECISION (step 2) — OPTION (b), SHARPENED. Option (a) as posed ("push the
item-23 entry into ps.items/ps.itemCells at ORDER time") is NOT vendor-faithful
for this port: the port's ps.items IS the vendor's ACTIVE set (word2 bit0),
while the vendor's mid-build ship is occupied-but-INACTIVE (W4: the recalc
skips inactive slots, and skips item 0x17 even more strictly). Pushing item 23
into ps.items at order time would credit income/pop/accounting for a ship that
the vendor excludes until 0x3917a sets bit0. The faithful port mapping is:
  OCCUPANCY VIEW (vendor byte1) = ps.items/itemCells (active) UNION the
  pending pair (pendingItem, pendingCell) — pendingItem == 23 makes ring cell
  pendingCell read as item 23, marker = "the pending ship".
  ACTIVE VIEW (ps.items) stays completion-time, matching word2 bit0
  (0x3917a) — the port's completion tail already activates the ORDERED cell
  (campaign.cpp `ordered = ps.pendingCell`) and clears pendingItem/pendingCell
  (campaign.cpp:1895-1896), which is exactly 0x3917a + 0x39290.
The PAINT arm (ui.cpp ~4127 orbitalSlotItem -> hull branch at 4137) then paints
the hull for the mid-build cell exactly like 0x3c8b0 (reads byte1 only, F3).
Hull class for the mid-build record: the vendor paints BYTE[ship+0xaa] of the
KIND-1 record (0x3c968) — the record exists from order time (W2); the port's
record is created at completion with hullClass default 3, so the mid-build
paint uses the same default the completion record will carry. Named seam: the
port has no design-at-order state (aggregate model), so a player-chosen hull
cannot be painted mid-build; the vendor paints the chosen hull. Recorded as
residue, not invented.

GENERAL LAW BANKED (bigger than ships, follow-up queue row): W1/W4 say the
vendor paints EVERY queued build in its cell during construction (byte1 set,
bit0 clear), not just ships. The port shows nothing for any pending build.
Ship-only paint is this task's scope; the general pending-occupancy paint is
the next row.

## F6b — THE ORDER-WRITER DISPATCH, READ VERBATIM (same iteration, deeper read
## than F6; confirms F6 W1/W2 and adds the cmd map + two new laws).

fn 0x38840 dispatch on cl (cmd): cl==0 -> 0x388e2 IMMEDIATE BUILD (gate
BYTE[slot+1]==0xff at 0x388e2, then 0x38948 byte1:=item and 0x38958 word2:=1
ACTIVE at once — the AI/gift leg; 0x38718's cmd-0 arm is reached only with
ecx==-1, which 0x38818 never passes: the picker PRESERVES ecx across 0x3875c
(push ecx 0x3875d / pop ecx 0x38812), so 0x3f7dd's ebx=0 -> ecx=0 != -1 ->
cmd 2 QUEUE). cl==1 -> 0x389be ABANDON (0x389be reads byte1; refuses only when
the slot is ACTIVE and the pop cost exceeds cap-pop 0x389e1..0x389ff; 0x38a05
frees byte1 + zeroes word2; 0x38a13 cancels the queue iff +0x52 == cell).
cl==2/3 -> 0x38a38 the human ORDER leg:
  0x38a3a table flag bit2 check -> cell-less items jump to 0x38a9f;
  0x38a65 checker 0x3830c on (item, cell);
  0x38a72 an ACTIVE cell (word2 bit0) refuses a NEW order UNLESS item==35 and
        bit1 clear (the Automate-on-existing rule F);
  0x38a9f QUEUE CANCEL: if +0x52 names a cell whose byte1 == 0x17 (a QUEUED
        SHIP) -> 0x396cc(cell) + 0x49d2c KILLS the kind-1 record; if that cell
        is INACTIVE (bit0 clear) -> 0x38ae2 byte1 := 0xff (freed);
  0x38af5 +0x52 := 0xffff; bit2-clear items: 0x38b12 +0x52 := cell AND
  0x38b1b `mov BYTE [edi+1], dl` — THE ORDERED ITEM ID LANDS IN THE SLOT AT
        ORDER TIME (only item 35 skips; 0x38b0c jumps BOTH writes for bit2
        items). 0x38b26 +0x54 := item.
The ship order path 0x3f7dd -> 0x38818 -> 0x38718 passes cmd=2 (0x3873f
`mov ecx,2`), so the allocated ring cell gets byte1 := 0x17 with word2 bit0
CLEAR, then 0x3f87b stamps the marker. Completion 0x3917a `or BYTE[+0x2],0x1`
sets bit0 on the QUEUE CELL (+0x52 read at 0x3913d); 0x49c14 flips kind 1->3.
THE LAW, RESTATURATED: byte1 (OCCUPANCY) is order-time; word2 bit0 (ACTIVE) is
completion-time. The recalc 0x38ba4 gates every contribution on bit0
(0x38ca4/0x38cb8 `and edi,1; je 0x38c07`), so a mid-build slot contributes
NOTHING to income — and the inactive leg 0x38c07 additionally skips item 0x17
outright. THE PAINT ARM 0x3c8b0 reads byte1 ONLY (F3), which is why the vendor
paints the hull mid-build while paying nothing for it.
PORT MAPPING DECISION (final): ps.items stays the ACTIVE set (bit0); a NEW
occupancy view (active UNION the pending pair when pendingItem != 35 and
pendingCell >= 0) mirrors byte1. Option (a) — pushing item 23 into ps.items at
order time — is REFUTED as vendor-faithful: it would credit income during
construction that 0x38cb8 withholds. The completion tail must ALSO activate the
ORDERED cell (0x3913d reads +0x52; the port's ring branch currently ignores
pendingCell and picks lowest-free — a divergence fixed here). Abandon reads
byte1 (0x389be), so abandoning a mid-build cell SUCCEEDS in the vendor, cancels
the queue (0x38a13) and never hits the MPOP refusal gate (0x389f2 refuses only
when bit0 set); the port currently refuses it (idx<0 -> false). Named residue,
NOT ported this iteration: the vendor's queue-REPLACE at 0x38a9f (order onto a
queued planet kills the old queue; the port's orderProject refuses at 0x388e2
first — the port models cmd-0's empty-slot gate on the cmd-2 path); the AI
selector arms pendingItem without a cell (pendingCell -1) so AI mid-build cells
paint empty (the vendor's allocator 0x3f7dd allocates one); the vendor kills
the kind-1 SHIP RECORD on mid-build abandon (0x38ab7 0x396cc -> 0x49d2c) — the
port has no mid-build record to kill.

## F7 — PORT LANDED (tORBIT-CELL-B, 2026-12-12): occupancy view, ordered-cell
## completion, writer veto, mid-build abandon; suite 916/0.

PORTED (all cited F6/F6b):
1. cellItemOccupied (campaign.cpp) = the byte1 view: ACTIVE items UNION the
   pending pair (pendingItem != 35 && pendingCell == cell), per 0x38b1b /
   0x38b16. cellItemAt stays the ACTIVE view (word2 bit0).
2. orderProject writer veto 0x38a72: an order naming an ACTIVE cell refuses
   unless item 35 on a non-automated cell (0x38a81/0x38a99). The checker
   0x3830c exits LEGAL on own-active cells (rule G 0x385ee), so the UI still
   offers Build there — placementBlock models the checker, orderProject now
   models the writer. Fixture consequence: three tplace1 terrain legs and one
   abandon test had staged orders onto cells holding STARTING items — vendor-
   illegal states the old port accepted. Re-keyed by sweep
   (tests/probe_torbitcellb_seeds.cpp, writer-legal frontier = placementBlock
   None AND cellItemAt < 0): red 33->6 {0@30,2@36,0@40}, green 33->26
   {0@2,3@7,0@12}, blue 2024->2 {0@5,4@8}; the abandon test re-staged to a
   cell holding ONLY the queued item (the vendor-legal queue-cancel shape).
3. Completion honours the ORDERED ring cell (0x3913d/0x3917a): the ring
   branch takes pendingCell verbatim when set; the lowest-free picker stays
   the cell-less (AI/selector) fallback. Witness: new pin
   ordered_ring_cell_survives_to_completion_torbitcellb — completion prints
   `build complete star 42 item 23 cell 15` for the ordered surf+4.
4. abandonCell cancels a MID-BUILD cell (0x389be reads byte1, the inactive
   leg: 0x38a05 frees byte1, 0x38a13 cancels the queue keyed at +0x52; the
   MPOP refusal 0x389f2 gates on bit0 so a queued cell is never refused).
   The popup (indpopups.cpp) and the planet-window name path (planetwin.cpp)
   now read the occupancy view like 0x3df4c/0x3d506, so the queued cell names
   itself and offers Abandon.
5. Paint: orbitalSlotItem returns the occupancy view (paint arm 0x3c8f6 reads
   byte1 only), orbitalPendingShip marks the mid-build hull arm; ui.cpp draws
   the owner's default-class hull record for a pending-ship cell (seam W2(a):
   no ShipInTransit until completion). The builder-arm "cell empty" gate now
   reads OCCUPANCY before orderProject runs (post-order the pending pair
   would make its own cell look occupied).
6. Popup/armed-cell paths (ui.cpp) read cellItemOccupied: an occupied cell
   (incl. mid-build) shows its item name, not "empty".

TESTS: 3 new pins in test_orbitcell_torbitcell.cpp (occupancy-vs-active split,
ordered-ring-cell completion, veto + mid-build abandon). Suite 916/0 (was
913/0 pre-change; the 4 initial failures were the fixture re-keys above, all
vendor-ILLEGAL stagings, fixed by re-staging not by weakening the veto).
Mutation anchors for the pins are listed in the test file header.

STILL OPEN (named, unchanged): queue-REPLACE 0x38a9f (port refuses at 0x388e2
first); AI selector arms pendingCell -1 so AI mid-build cells paint empty
(vendor 0x3f7dd allocates at order time); hull class BYTE[ship+0xaa] for
non-human hulls (F2 open question (b)).
