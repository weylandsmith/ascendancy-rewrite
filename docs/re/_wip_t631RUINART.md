# t631-RUINART — Xeno-archaeological ruins draw NO structure art (user t631 Planet note #3)

Status: IN PROGRESS. Scratch pad for the iteration; distil into docs/re/*.md at landing.

## F1 THE ASSIGNMENT'S PREMISE WAS WRONG: planitem.shp record 39 IS the ruins art, not "empty/unbuildable"

The NEXT ACTION's note said "record 39 of planitem.shp is the empty/unbuildable
tile art". REFUTED by the selector plus its caller. Roles tagged.

SELECTOR `FUN_0003c8b0` (work/r331_disasm.txt:47945..47975), cell record =
`[planet+0x10] + 4*cell`, byte0 = class byte, byte1 = item byte:

    0x3c8d4  ax = ds:0x6fd80            ; lib = the planitem library (RESOLVER-fed)
    0x3c8f6  dl = BYTE[cell+1]          ; byte1 = the ITEM byte
    0x3c8fb  cmp ebx,0xff / je 0x3c908  ; OCCUPIED -> record = byte1 (0x3c903)
    0x3c908  al  = BYTE[cell+0]         ; byte0 = the CLASS byte
    0x3c90a  and al,0x8                 ; THE RUINS BIT
    0x3c90c  and eax,ebx                ; ebx == 0xff on this path, so == (byte0&8)
    0x3c90e  je  0x3c915                ; no ruins bit -> RECORD 0 left in [ecx]
    0x3c910  mov WORD[ecx],0x27         ; RUINS -> RECORD 39

So the selector only ever returns 39 for an EMPTY (byte1 == 0xff) cell whose
class byte carries bit 3. Whether such a cell is painted at all is decided by
the caller, and the caller's gate is exactly the ruins bit:

CALLER `FUN_0003b96c` surface tile loop (loop head 0x3bb85, per-cell body
0x3bc0..0x3c1b3; work/r331_disasm.txt:47309..47317):

    0x3c2aa  al = BYTE[cell+1] ; 0x3c2b4 BYTE[esp+0x37c] = byte1   (PREDICATE feed)
    0x3c2c5  al = BYTE[cell+0] ; 0x3c2cc DWORD[esp+0x374] = byte0
    0x3bed1  cmp BYTE[esp+0x37c],0xff
    0x3bed9  jne 0x3bef1                  ; occupied  -> selector + blit
    0x3bedb  eax = DWORD[esp+0x374] ; 0x3bee4 and al,0x8 ; 0x3beeb je 0x3c148
                                       ; EMPTY + no ruins bit -> NO ART AT ALL
    0x3bef1  call 0x3c8b0 (selector)      ; record 39 for an empty RUINS cell
    0x3bf12  0x1fc34(lib, record) -> shape
    0x3bf34  queue gate (t631-GHOSTOUTLINE) -> ghost + clipped fill
    0x3c0cf  else if hovered -> 0x3c0dc install table-21 pen, blit 0x5cf96
    0x3c11d  else plain blit 0x5caac at the cell TOP VERTEX ([esp+0x260]/[esp+0x264])
    0x3c148  (empty non-ruins) hover-only branch: pending-pick ghost 0x3c84c

TRIGGER  : the planet paint fn repaints every cell of the planet each frame
           (loop 0x3bb85..0x3c1e2 over all +0x1a slots; PLANETALLOC msg 7 repaint
           chain already mapped in docs/re/_wip_tPLN2-2.md T3..T7).
PREDICATE: 0x3bed1 + 0x3bedb/0x3bee4 — paint iff byte1 != 0xff OR byte0 & 8.
RESOLVER : none needed — nothing mutates; the ruins art is pure terrain state
           (the class byte), which is why no item is involved.
PRESENTATION: 0x3c11d/0x3c13e blit, same anchor law as the placed-art pass.

Consequences, all from the above and nothing else:
  * an EMPTY RUINS CELL paints planitem record 39 every frame, forever, with no
    order, no item, and no research involved;
  * an EMPTY PLAIN CELL paints NOTHING (0x3c148 is the hover branch, not art);
  * an OCCUPIED RUINS CELL paints its ITEM record (0x3c903 returns before the
    ruins test is reached) — so record 38 (Xeno Dig) replaces record 39;
  * the ruins bit is cleared when the dig completes (port campaign.cpp:1741
    cites vendor 0x39156), after which the cell paints record 38 only.

## F2 THE SHAPE RECORDS EXIST AND CARRY INK (measured, this iteration)

extracted/ascend01/data/planitem.shp, count 40, tsz 328, file 84694 B. Directory
law per docs/re/shp.md (entry k = start of record k+1, record 0 starts at
0x10+tsz=344). THE HEADER QUAD IS THE SIGNED BBOX, NOT DIMS (the tFLEETROW-1
trap, docs/re/_wip_tFLEETROW2.md): the words at +0x08/+0x0c/+0x10/+0x14 are
L,T,R,B as int32, so the extent is W = R-L+1, H = B-T+1:

    rec 38  start 80521 end 82635  L,T,R,B = -34,-16,33,33 -> EXTENT 68x50
    rec 39  start 82635 end 84694  L,T,R,B = -34,-16,33,33 -> EXTENT 68x50

The ShapeLibrary reader reports exactly that (record(39).width/height == 68/50,
left/top == -34/-16, canonical 50-row walk completes unswapped), and the S9
walk over the 68x50 plane writes 1675 px of which 1088 are non-zero palette ink
(rec 39 top indices 3,4,1,2,201,139,157,137 — the terrain band family). So
record 39 is a FULL-CELL sprite (68 wide = the diamond width, 50 tall = 34 cell
plus 16 px standing above the anchor) with real artwork, NOT a blank or a
marker. An earlier draft of this file recorded "dims 33x33 / 1158 written px":
that was the (R,B) half read as dims, which truncates the walk to 33 rows
(33 rows really do write 1158 px — the number is reproducible, the extent was
mis-stated). Pinned at the correct extent in test_ruinart_t631.cpp P5.
(The earlier "record 39 = empty cell" note came from reading the selector
WITHOUT its caller gate.)

## F3 THE PORT DEFECT

rewrite/src/ui/ui.cpp surface pass (the t631-GHOSTOUTLINE block, ~:4424) paints
ONLY `psv.items` (the ACTIVE set) plus the queued cell. Nothing in rewrite/src
paints a cell that has no item, so an empty ruins cell — the common case on any
planet whose class byte carries bit 3 — draws NOTHING. That is the user's note #3.
The port already models the ruins bit (campaign.h cellClasses, rule D at
campaign.cpp:2451 / planetview.cpp:333 `ruins = cellClasses[cell] & 8`, and the
"Xenoarcheological Ruins" popup title at indpopups.cpp:298 from getter 88), so
no new state is needed: the art is one missing arm on an existing loop.

## F4 Z-ORDER CONSEQUENCE (why the fix is a per-cell loop, not an extra pass)

The vendor has ONE loop over cells in ascending index order and resolves the
record per cell inside it (0x3bb85 loop head increments edi/esi/eax by 1/1/4).
Sprites are 68 px wide (bbox -34..+33, F2) against a 68x34 diamond, so
NEIGHBOURS OVERLAP and paint order is visible. An extra "ruins pass"
after the items loop would paint a ruins cell over a structure that should sit
in front of it. The faithful port is therefore a single ascending per-cell loop
whose per-cell decision is the selector's: item byte, else ruins record 39,
else nothing.

## F5 THE PAINT PREDICATE, READ AT BYTES (closes the D46 role gap)

work/r331_disasm.txt:47283..47316 (surface tile loop of FUN_0003b96c):

    3be70  jne 0x3bed1        ; not the hover cell -> straight to the ART gate
    3be79  jne 0x3bed1        ; ditto
    3be7b..0x3becf           ; hover-only: four 0x5bf71 lines colour 0x96
                             ; (pal 150) at the cell corners [PRESENTATION];
                             ; the 4-line loop's only exit FALLS THROUGH into
                             ; the art gate at 0x3bed1
    3bed1  cmp BYTE[esp+0x37c],0xff   ; 0x37c == cell BYTE1 (item byte,
                             ; written 0x3c2b4 off [eax+0x1])
    3bed9  jne 0x3bef1                ; OCCUPIED -> paint art
    3bedb  eax = DWORD[esp+0x374]     ; 0x374 == cell BYTE0 (class, 0x3c2cc)
    3bee4  and al,0x8                 ; THE RUINS BIT
    3beeb  je  0x3c148                ; empty + no ruins bit -> NO ART
    3bef1  call 0x3c8b0 -> 0x1fc34(lib, rec) -> blit

So the ONLY two reasons a surface cell gets structure art are (a) its item byte
!= 0xff and (b) its class byte has bit 3 (ruins). There is no third arm and no
terrain-art arm: an empty non-ruins cell is painted by the tile/terrain pass
only, never by the structure pass. TRIGGER = the per-frame cell loop;
PREDICATE = byte0 & 8; RESOLVER = none (pure terrain state, no mutation);
PRESENTATION = the 0x3c11d blit at the cell-top anchor.

HOVER IS UNAFFECTED (F5b — corrects the earlier draft of this file, which
claimed a ruins cell gets no hover outline): the hover arm's four-line loop
(0x3be7b..0x3becf, exit `jl 0x3be7d` at 0x3becf) FALLS THROUGH into the art
gate at 0x3bed1 — it does not return, so a hovered empty ruins cell gets the
pal-150 outline AND then the record-39 art painted OVER it. And the hover FILL
gate 0x3c315 (`cmp eax,0xffffffff; jne 0x3bbc3` on the 0x3830c(cell,0xff)
result) already refuses a ruins cell through rule D 0x38519, which the port
models in tileOverlayInset (planetview.cpp:425). CONCLUSION: planetSurfaceHover
needs NO ruins leg — its empty-gate is the vendor's byte1 test, not the byte0
test. The residue is a Z-ORDER seam on the hovered cell only (vendor: lines
under the sprite; port: hover block runs after the art block). NAMED SEAM, not
fixed here — moving the hover block inside the per-cell loop would re-touch the
tPLN2-2 hover law and its pins for a 68x34 overlap.

## F6 THE SELECTOR HAS NO RUINS LEG ON THE GHOST PATH

0x3c84c (pending-pick ghost selector, called from 0x3c171 surface / 0x3a94b /
0x3c409 orbital / 0x3d06d project-list) resolves record = the PICKED item byte
(0x3c87c), never 39, and swaps in the race ship lib for item 0x17 (0x3c88e).
The ruins leg `and al,0x8 -> mov WORD[ecx],0x27` (0x3c90a/0x3c910) lives ONLY
in 0x3c8b0 (placed-cell selector, called from 0x3bef1 surface, 0x3c614 orbital,
0x3d07e project-list). So a ruins cell shows the picked structure's ghost
normally: the ruins bit does NOT veto the ghost (rule D vetoes BUILDING there,
not painting it). ORBITAL NOTE: 0x3c614 calls the same selector, so an orbital
ring slot would also answer 39 for byte1==0xff + byte0&8 — unreachable, since
world-gen forces ring classes to 1, bit3 CLEAR (campaign.cpp:267 `cls.assign
(cells+10, 1)`, tPLN2-6 census 5790/5790 bit3-clear ring bytes), so the port
needs no ruins arm on the ring.

## F7 PORT FIX (the shape of it)

One ascending per-cell loop replaces the item-list loop in ui.cpp's surface
pass, per-cell decision = the selector's:
    item = cellItemOccupied(star, c);            // byte1 view (active U pending)
    rec  = (item >= 0) ? item
           : (cellClasses[c] & 8) ? kRuinsRecord // 39, selector 0x3c910
           : -1;                                 // no art
Z-order forces the single loop (F4). The ruins record is 39 (0x27), NOT 38:
38 is the Xeno Dig STRUCTURE (extracted/ascend00/planitem.txt item 38
"Xeno^Archeological^Dig", REQ 6), which replaces 39 the moment it is built
because byte1 wins (0x3c903 returns before the ruins test). The port's
cellClasses is the byte0 analog (campaign.h:59), so no new state is needed.

## F8 LANDING (2026-12-16, t631-RUINART)

PORT SHIPPED as F7 describes: ui.cpp's surface structure pass is now ONE
ascending per-cell loop `for cell in [0, surfaceCells)` reading
`camp.cellItemOccupied(planetStar, cell)` (byte1 view) and
`psv.cellClasses[cell]` (byte0 analog), resolving each cell through the new
`ascend::ui::surfaceArtRecord(occupiedItem, cellClass)` (planetview.{h,cpp},
verbatim selector 0x3c8b0 arms: byte1 wins 0x3c903; byte1==0xff && byte0&8 ->
kRuinsRecord 39 (0x3c910 `mov WORD[ecx],0x27`); else -1 = no art, the 0x3beeb
hover fall-through). The t631-GHOSTOUTLINE queued-cell pass is SUBSUMED by
this loop (byte1 includes the pending pair; the build gate keys on the CELL),
and test_ghostoutline_t631.cpp P6 was retargeted to the new loop shape.

CORRECTION BANKED MID-ITERATION: record 39 is 68x50 (signed bbox
L=-34 T=-16 R=33 B=33 in planitem.shp, tsz 328, count 40, file 84694 B), not
the 33x33 an early read of the (R,B) half of the bbox quad suggested — same
(R,B)-misread class as the tFLEETROW-1 "49x15 != 96x42" residual.

PINS: rewrite/tests/test_ruinart_t631.cpp x7 (selector arms incl. the -1 leg
and byte1-wins precedence; kRuinsRecord==39; record-39 68x50 shape law;
z-order law = one ascending loop, source pin; P6 liveness; P7 DIFFERENTIAL
PIXEL WITNESS: planitem.shp rec 39 blit at a staged cell paints ink where the
pre-fix code painted nothing, with source-ink non-vacuity).
MUTATION scripts/t631RUINART_mutate.py: M1_no_ruins_leg, M2_ruins_wins_over_item,
M3_wrong_bit, M4_paint_everything, M5_ui_loop_ignores_ruins,
M6_descending_cell_loop — 6/6 KILLED, restored suite green.
SUITE: 993 tests, 0 skipped, 0 failed.

HONEST LIMIT: no live vendor capture of a ruins tile; the paint law rests on
the byte-level predicate chain (F5) plus the port-side pixel witness, per D46
roles stated in the planetview.h comment (TRIGGER = per-frame repaint loop
0x3bb85, PREDICATE = byte0&8, PRESENTATION = 0x3c11d blit; no RESOLVER — ruins
are pure terrain state, so D46's trigger rule is satisfied by the repaint loop
itself, not by an input edge).
