# t631-GHOSTOUTLINE — "a greyed-out structure outline isn't always displayed
# when a project has been queued" (scratchpad/t631-build-notes.txt Planet-2).
# Fresh static read of the vendor's SURFACE paint loop this iteration
# (work/ascend_restored.bin via work/r331_disasm.txt, FUN_0003b96c loop 1 =
# the SURFACE tile loop 0x3bb85..0x3c1e2; loop 2 = the orbital ring 0x3c33a..).

## F1 — THE VENDOR PAINTS THE BUILD GHOST ON SURFACE CELLS TOO, AND THE PORT
##     DOES NOT: THE PORT'S SURFACE ART PASS DRAWS ACTIVE ITEMS ONLY.

THE SURFACE LOOP'S BUILD ARM (all addresses verbatim from
work/r331_disasm.txt; roles per the D46 evidence-role law):

  0x3befa/0x3bf0d  PRESENTATION selector: call 0x3c8b0(planet, cell) with
      ebx = [esp+0x368] (lib out), ecx = [esp+0x378] (record out). 0x3c8b0
      reads BYTE[slot*4+1] — THE BYTE1 OCCUPANCY BYTE (written at ORDER TIME by
      0x38b1b, tORBIT-CELL-B F6b) — and returns lib WORD ds:0x6fd80 (planitem)
      + record = that byte (0x3c903 `mov [ecx],dx`), or 0x27 for an
      unbuildable empty cell (0x3c910). So the SELECTOR ALREADY RESOLVES A
      QUEUED BUILD'S SHAPE: byte1 is order-time, not completion-time.
  0x3bf19/0x3bf21  lib index -> 0x1fc34(0x9f10c, lib) -> shape surface.
  0x3bf34  PREDICATE (the whole build arm): `mov ax,WORD [ds:0x43508+0x52]`
      (the QUEUE CELL) `cmp eax,edx` (edx = this cell index) `jne 0x3c0cf`.
      THE QUEUE CELL IS THE ONLY CELL THAT GETS THE GHOST TREATMENT.
  FALL-THROUGH ARM (this cell IS the queue cell) 0x3bf4c..0x3c08b:
      0x3bf5b  0x61770(0x4850c, 4, [esp+0x260]) — clip to THIS cell's diamond
               quad (the same 4-corner quad the hover/edge passes use).
      0x3bf67  si = WORD[PL+0x50] (the build ACCUMULATOR) `imul esi,esi,0x22`
               = acc * 34.
      0x3bf78  0x394d8(planet, cell, ebx=0xff) = the COST PICKER priced from
               THE CELL'S byte1 (tSYSSCR-14 F2 / tPLN2-6 A12) — so a queued
               build's cost is the QUEUED item's cost.
      0x3bf82  idiv (signed, truncating) -> [esp+0x360] = PROGRESS PX IN
               0..34 (the surface cell's height: 0x3c24b [esp+0x264] = y_top,
               0x3c252 = y_top+0x11 centre, 0x3c25c = y_top+0x22 bottom).
      0x3bf9b..0x3bfc7  PEN = 0xf2 (242), or 0x96 (150) when WORD[widget+0xac]
               (the hovered cell) == this cell; 0x76e30 builds the 256-entry
               flat pen table, 0x5cf77 installs it (tSELGREY F9/F11 — the same
               sticky-global install the orbital ghost uses).
      0x3bff7  0x5cf96 blit #1 = THE GHOST: the item's OWN shape record through
               the flat pen table at the cell anchor = a flat silhouette.
      0x3c004..0x3c023  copies the surface descriptor (5 dwords, 0x4850c ->
               [esp+0x2d4]) and PATCHES COPY+8 (the clip TOP) to
               [esp+0x264] + 0x22 - progress = CELL BOTTOM - PROGRESS.
      0x3c02c..0x3c08b  blit #2 = the REAL sprite through the patched clip,
               y-param = [esp+0x264] - clipTop = progress - 34, so
               dest_abs = clipTop + (p-34) + s*(L,T) = y_top + s*(L,T): the
               ANCHOR CANCELS exactly as in the orbital loop (S14/S15), and
               only rows >= bottom - p survive => THE SPRITE FILLS UPWARD FROM
               THE CELL BOTTOM. When hovered, the real sprite goes through
               TABLE 21 (0x3c03e [0x48c33]+0x1500 install) — the same
               hover-grey named seam the orbital arm leaves unported.
  OTHER ARM 0x3c0cf..0x3c146  (NOT the queue cell): plain 0x5caac blit of the
      selector's record, with the table-21 hover-grey install when hovered.

=> THE SURFACE LAW IS THE ORBITAL LAW (S12/S14/S15) WITH PITCH 34 INSTEAD OF
   70 AND THE CELL-DIAMOND CLIP INSTEAD OF THE TOP-ONLY HALF-PLANE. The
   TRIGGER->PREDICATE CHAIN IS FULLY CITED: player Build click -> order writer
   0x38840 cmd-2 leg (0x38b12 stores the queue cell +0x52, 0x38b1b stores the
   cell's byte1) -> paint predicate 0x3bf34 (+0x52 == cell) -> the two blits.
   Nothing here is a resolver standing in for a trigger.

## F2 — THE PORT SIDE (the defect): ui.cpp's SURFACE structure-art pass
##     (rewrite/src/ui/ui.cpp ~4411-4434) iterates `psv.items` — THE ACTIVE SET —
##     and nothing else, so a QUEUED surface structure (pendingItem/pendingCell,
##     byte1-equivalent set, vendor-drawn from order time) paints NOTHING. The
##     build-ghost helpers added by t631-SHIPINPROG-B2 (orbitalBuildProgressPx /
##     orbitalBuildPen / orbitalBuildClip, ui/planetview.{h,cpp}) are wired ONLY
##     into the ORBITAL ring pass (ui.cpp 4649/4685); the surface pass has no
##     build arm at all. t631-SHIPINPROG-B2's LANDED block claims note #2 is
##     closed by its planitem arm — that arm is the ORBITAL planitem arm (the
##     ring slots), not the surface tiles, so note #2 was only half closed.

## F3 — WHY THE USER SAID "NOT ALWAYS" — THE VENDOR ITSELF SHOWS NO GHOST FOR
##     CELL-LESS ITEMS, AND THAT IS LAWFUL, NOT A BUG: 0x38af5/0x38b05/0x38b0c —
##     the order writer CLEARS +0x52 (0x38af5 `mov WORD [esi+0x52],0xffff`) and
##     stores the clicked cell ONLY when the item's table FLAG word has VALUE
##     BIT 0x2 CLEAR (0x38b05 `and al,0x2` / 0x38b0c `jne 0x38b1e` skips the
##     0x38b12 store). An item with that bit therefore has +0x52 == 0xffff for
##     its whole build, the 0x3bf34 gate never matches, and THE VENDOR PAINTS NO
##     GHOST FOR IT.
##
##     THE BIT IS VALUE 0x2, NOT FLAG POSITION 2 — MEASURED CENSUS of
##     extracted/ascend00/planitem.txt (39 records after the `39 22 9` triple;
##     the FLAG column lists bit POSITIONS, which economy.cpp packFlags:101
##     ORs into a mask). EXACTLY FIVE items carry value bit 0x2:
##       31 Alien Hospitality, 32 Interstellar Trucking, 33 Endless Party,
##       34 Scientist Takeover (the four ability items: MPOP 0, UPOP 0, COST 1)
##       37 Lush Growth Bomb.
##     NO SURFACE STRUCTURE (records 0..21) carries it. Items carrying value 4
##     (position 2) — 17 Tractor Beam, 24 Orbital Docks, 25 Orbital Cloaker,
##     28 Orbital Missile Base, 29/30 the Whoppers — are NOT cell-less. An
##     earlier draft of this note asserted Tractor Beam was bit-0x2: WRONG, and
##     the census above is the correction (pinned in
##     rewrite/tests/test_ghostoutline_t631.cpp).
##     Consequence for the report: the cell-less half of "not always" covers
##     only the four ability items and the Lush Growth Bomb, so a plain
##     Factory/Agriplot/Laboratory queue ALWAYS shows a ghost in the vendor and
##     NEVER showed one in the port — F2 is the defect the user saw.
##     The port's orderProject already mirrors the flag law (`ps.pendingCell =
##     (pi->flags & 0x2) ? -1 : cell`, campaign.cpp:2346, the tPLACE-1 +0x52
##     law), so gating the new surface arm on pendingCell == cell reproduces
##     both halves of "not always" for free.

## F3b — THE SURFACE BUILD ARM'S GEOMETRY (the numbers the port needs).

Cell geometry (loop 1 prologue 0x3c211..0x3c274): the cell's quad corners are
(x, y), (x+0x22, y+0x11), (x, y+0x22), (x-0x22, y+0x11) — the diamond whose TOP
VERTEX is ([esp+0x260], [esp+0x264]), so the port's `structureBlitPos` anchor
(centre - (0,17)) IS that vertex, and the cell's vertical extent is 0x22 = 34 px
(the ORBITAL pitch is 0x46 = 70; the two loops differ only here).

BLIT #1 THE GHOST 0x3bff7 `call 0x5cf96` (the table-installing blit variant;
0x5cf77 has just installed the flat pen table at ds:0x8308, so every opaque
pixel of the sprite renders as the pen byte). Args (push order 0x3bfcf..0x3bff7,
esp-shift corrected): surface 0x4850c, shape lib, record = [esp+0x378] (the
0x3c8b0 selector's RECORD = the cell's byte1), param_4 = [esp+0x260] = x,
param_5 = [esp+0x264] = y_top — THE TOP VERTEX, the same anchor the placed-art
blit 0x3c13e uses. Clip = the cell DIAMOND installed by 0x61770 at 0x3bf5b (the
4-corner quad; the same call the hover-fill pass uses at 0x3c32d, which the port
already draws as a filled diamond) — a POLYGON clip, not a bbox.

BLIT #2 THE FILLED PART 0x3c004..0x3c08b: copies the 5-dword surface descriptor
and patches COPY+8 (the clip TOP) to `[esp+0x264] + 0x22 - p` (0x3c019 add
0x22, 0x3c021 sub p) = cell BOTTOM - PROGRESS; y-param pushed =
[esp+0x264] - clipTop = p - 34, so dest_abs = clipTop + (p-34) + s*(L,T) =
y_top + s*(L,T) — THE SAME ANCHOR CANCELLATION as the orbital arm
(_wip_t631SHIPINPROG S14/S15), and only rows >= bottom - 34*p/cost survive:
the structure FILLS UPWARD FROM THE CELL BOTTOM inside the diamond.
NON-BUILD CELLS take 0x3c0cf/0x3c13e: one plain 0x5caac blit of the selector's
record at the same anchor, no ghost, no clip (hover installs table 21
[0x48c33]+0x1500 — the same unported hover-grey named seam as the orbital arm).

PORT MAPPING (what this iteration ships):
  anchor      = structureBlitPos(centre) = (centre.x, centre.y - 17)   [F3b]
  gate        = pendingCell == cell && pendingItem >= 0                 [F1 0x3bf34]
  record      = cellItemOccupied(star, cell)  (the byte1 view — for an
                AUTOMATION queue byte1 is still the STRUCTURE, 0x38b16 skips
                item 35, so the vendor repaints the structure filling again)
  p           = buildAcc * 34 / pendingCostFor(star), idiv-truncated, [0,34]
  ghost       = flat pen 242 / 150 hovered, diamond-masked
  real        = palette blit, same anchor, diamond AND rows >= bottom - p
  NAMED SEAM  the arm also calls 0x61770 (0x3bf5b) with the cell's 4-corner
              diamond. MEASURED THAT IT DOES NOT CLIP THE BLITS: a census of
              every reference to the polygon-clip globals 0x8468/0x846c/0x8470/
              0x8474/0x848c/0x8490/0x8b0c0/0x8b040/0x8b050 in
              work/r331_disasm.txt (177 refs) puts them ONLY in the 0x61770..
              0x647c0 polygon-fill family — ZERO refs inside the shape blitters
              0x5cf96..0x5d5a0 (0x5cf96 reads only its param_1 descriptor's own
              rect clip, decompile work/combat_decomp/5cf96.c:39-56). So the
              diamond clip constrains the FILLER (0x62d15, the tile overlay),
              never the sprite blits, and blit #1 (the ghost) uses the AMBIENT
              descriptor 0x4850c unpatched = no progress clip at all. The port
              therefore clips ONLY blit #2, to the progress half-plane, and the
              ghost is unclipped — no diamond mask needed. Hover-grey of the
              real sprite through table 21 (0x3c03e) stays the named seam it
              already is on the orbital arm.

## F4 — THE CANCEL LEG THE USER SUSPECTED: NO PORT DEFECT FOUND ON THIS PATH.
##     abandonCell (campaign.cpp ~2484) cancels the queue when pendingCell == the
##     abandoned cell (0x38a13 `cmp cx,[+0x52]` -> +0x52:=0xffff, +0x54:=0xff),
##     so after a cancel the vendor's 0x3bf34 gate and the port's gate BOTH go
##     false, and a RE-QUEUE on the same cell re-arms both (orderProject writes
##     the pair unconditionally). The user's "might be related to cancelling" is
##     better explained by F2: with no surface build arm at all, the ghost is
##     missing before AND after a cancel, and the cancel is simply when the
##     player looks at the cell again. MEASURED ON THE PORT (see F5) rather than
##     argued: the gate is exercised through the real queue/cancel/re-queue
##     sequence in the pin.

## F5 — PORT SHIPPED + MEASURED (this iteration). rewrite/tests/
## test_ghostoutline_t631.cpp (7 tests, all passing; full suite 986/0).
##   P1 gate: p==0 fresh queue at its cell, -1 elsewhere / cell-less / bad star.
##   P2 arithmetic p = acc*34/cost truncated, clamped [0,34], DISTINCT from the
##      orbital pitch 70 (orbitalBuildProgressPx returns -1 for a surface cell).
##      MUTATION-KILLED: swapping 34->70 in surfaceBuildProgressPx fails 4 tests.
##   P3 FLAG CENSUS pinned on the loaded table: cell-less == {31,32,33,34,37}
##      ONLY; no surface structure (0..21) carries value bit 0x2; Lush Growth
##      Bomb orders with pendingCell -1 -> no ghost on ANY cell (lawful half).
##   P4 cancel/re-queue: abandonCell cancels the queue (0x38a13), p goes -1,
##      re-queue re-arms p==0 on the same cell (the user's cancel suspicion,
##      exercised on the port).
##   P5 clip law top = cellTop+34-p, top-only, anchor cancellation identity.
##   P6 SOURCE LIVENESS of the ui.cpp pass. MUTATION-KILLED: `false &&` on the
##      ghost blit call fails this pin.
##   P7 PIXEL WITNESS (the defect itself): software surface, planitem.shp
##      record 0 (Colony Base, bbox -34,-9 H=43), anchor (300,200), p=17,
##      fillTop=217. PASS A (real blit clipped at fillTop) measures ZERO ink
##      above fillTop (the clip cuts); PASS B (ghost blitShapeFlatPen + the
##      same clipped real blit) measures ink > 0 above fillTop. That ink can
##      only come from the ghost blit — the exact pixels the vendor's 0x3bff7
##      puts on screen and the port omitted. Non-vacuity: the source record is
##      decoded (a==b written-pixel law) and must itself carry ink above the
##      fill line.
## PORT CHANGE (rewrite/src/ui): planetview.{h,cpp} surfaceBuildProgressPx +
## surfaceBuildClip; ui.cpp's surface structure-art pass factored into a
## paintStructureArt lambda that takes (cell,item), runs the build arm
## (ghost 242/150 pen -> clipped real blit) when surfaceBuildProgressPx >= 0,
## and gains a queued-cell pass (pendingItem>=0, != kAutomationItem,
## pendingCell>=0, cellItemAt<0) painting cellItemOccupied's record — the
## byte1 view the vendor's selector 0x3c8b0 reads.
