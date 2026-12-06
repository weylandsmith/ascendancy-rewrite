
# tPLN2-2 — D43 planet item 2: hover greys the tile + selected-project outline

## T0 — SITTING TRIAGE (first action)
live-timeline.jsonl tail (30MB window, 1265 parseable recs, date-filtered per
lesson S-3): max turn 1086 = banked ring max, zero USER: lines; last row wall
10:30:23 turn 1086 (idle rig watcher churn). NO NEW SITTING. scripts/
r1_t85g_sitting.py re-run anyway: replays the stale t1253/1254 sitting (known
t152 trap — the shared accumulating timeline). Assignment tPLN2-2 stands.

## T1 — WIDGET MAP (windows.txt + class factory 0x56e13)
- windows.txt ln1518: PLSQUARE TYPE 14, PARENT PLANETALLOC, rect X0 152 Y0 120
  X1 487 Y1 375, SENDMESSAGE 1. PLSQUARE is the POPUP (fn 0x3d2fe, tPLN2-1 P1..P8).
- windows.txt ln1486: PLANETALLOC TYPE 7, PARENT NONE, full screen 0,0-639,479,
  SENDMESSAGE 3, HELPINDEX planal. THE TILE GRID IS THE PLANETALLOC WINDOW.
- Class factory fn 0x56e13 (0x57700..0x57b6e cmp-ecx chain): TYPE -> init fn:
  7->0x3a750, 14->0x3d240 (PLSQUARE), 15->0x33584, 19->0x155ec, 20->0x33ee0...
  Init fns set widget+0xa7 = class vtable.
- VTABLES (payload file 0x82bb0+X; the vtable image bytes live in the DATA
  segment — the code-segment bytes at 0x5e50 are CODE, a trap):
  PLSQUARE vtable 0x5e50 = [0x3d25c ctor, 0x30d08, msg 0x3d2fc, paint 0x3db7c,
    0x311b8, 0x316f0]
  PLANETALLOC vtable 0x5e1c = [0x3a76c ctor, 0x30d08, msg 0x3aa08, paint 0x3b96c,
    0x311b8, 0x3ca80]
- fn 0x3db7c = PAINT = fn 0x3db80 = THE POPUP TEXT PAINTER (tPLN2-1 P6/P8,
  jump table at FILE 0x3db54..0x3db78 — the cs:0x28fb8 displacement base is
  0 so the table sits right after the jmp: cases [0x3de72,0x3df1f,0x3de84,
  0x3dea3,0x3debf,0x3dc61,0x3dd17,0x3ddc0,0x3de5a(SQUARE),0x3e2c8]).
- fn 0x314e8 = CHILD FAN-OUT (walks widget+0x67 child list, calls child vtable
  +0x8 handler per msg; skips children with +0x35==0 unless msg high word==1).
- fn 0x311b8 (vtable+0x10 for BOTH classes) = tooltip/paint helper reading
  widget+0x1c (help id) + 0x18 (width).

## T2 — PLSQUARE msg dispatch COMPLETE MAP (fn 0x3d2fc, bands 0x3d343 + 0x3db06)
  msg 0 -> framework 0x336b4; msg 1 -> 0x3d397 button composition;
  msg 2 PAINT -> 0x3d747 (paints via 0x314e8 fan-out + clears widget+0x35/
    +0x39, clears ds:0x7d35e if it points at self, 0x56730/0x56434 with
    ebx=-1 on parent [widget+0x63])
  msg 4,5 -> 0x3d800 (returns -1, NO-OP);
  msg 6 -> 0x3d7e0: if widget+0x39/+0x35/+0x3d all nonzero -> [widget+0xa7]+0xc
    (vtable PAINT fn 0x3db7c) edx=0; returns -1.  [candidate: leave/deactivate]
  msg 7 -> 0x3d7b5: same three-field gate -> [widget+0xa7]+0x10 (0x311b8);
    returns -1.
  msg 0x32(50) -> 0x3d80b: ds:0x74528 = ebx(arg); widget+0xab(word) = ecx —
    THE CELL INDEX STORE (parent notifies the popup which cell, arg = reason).
  msg 0x33..0x3a button legs: see tPLN2-1 P4.
  DEFAULT -> 0x336b4 framework.
- FIELD MAP (popup widget): +0x35/+0x39/+0x3d = three "show" flags (all three
  must be nonzero for msg 6/7 to repaint); +0x39 set to 0xffffffff at 0x3d39a
  (msg 1 composition); +0x63 parent; +0xa7 vtable; +0xab WORD cell index.
- ds:0x7d35e = GLOBAL "popup showing this widget" pointer (cleared to -1 when
  self paints out); ds:0x74528 = global msg-0x32 reason/arg (read by fn 0x3db80
  case selector: cmp eax,4 / jmp table — THE PAINT CASE SELECTOR, values 0..4).

## T3 — PLANETALLOC HOVER LAW (msg handler 0x3aa08, verbatim)
Dispatch bands: <7 -> 0x3b8f0 (0->0x3aaea init, 1->0x3ab01 fan-out-init 20 msgs
via 0x56ce4, 2 PAINT->vtable+0xc, 3->0x3aea0, 4/5->0x3af0c, 6->0x3aabf);
7,8 -> 0x3abb2; 0x33..; 0x1c01/0x1c02 -> 0x3b3b6/0x3b50e; default 0x336b4.
- HOVER = MSG 7 HANDLER 0x3ac02 (reached from the 7/8 band 0x3abb2 when
  widget+0x35 != 0; 0x3abb2 leg = popup-open: queues deferred msg 8 via
  0x5669c(parent,+0x41,0,ecx=8,ebx=4) + tooltip vtable+0x10):
    gate: widget+0x35==0 AND [other widget eax+0x35]==0 else bail;
    hit-test: call 0x3a880(eax=x, edx=y) -> WORD widget+0xac = CELL INDEX;
    GUARD: if planet-owner BYTE[world0x43508+0x57] != player ds:0x7458e AND
      widget+0xab != 5 AND hovered cell item byte != 0x17(Ship) -> +0xac=0xffff
      (i.e. on a NON-OWNED planet hovering only survives for SHIP cells, and
      widget+0xab==5 (a pending action mode 5) also keeps the hover);
    second pass 0x3aca5: if hovered cell holds item 0x17 (Ship) and
      ship+0x54>>16 != player -> +0xac = 0xffff (enemy ships don't hover);
    repaint: call [vtable]+0xc (0x3b96c PAINT) edx=0.
- HIT-TEST fn 0x3a880(x,y)->cell: rect gate x in (13,152] EXCLUSIVE-ish
  (cmp eax,0xd jle / cmp eax,0x99 jge -> out) and y in (0x77,0x1d5]; inside:
  cell = n*4 + (x-13)/70 + (y-119)/70 * n where n = WORD[world+0x18] (grid
  dimension); OUTSIDE the rect -> fn 0x3a820(x,y) -> u16 cell then fn 0x395c4
  (n, idx) mapping (the irregular planet-shape mask).
- widget fields: +0xab BYTE mode/hover byte (0xff init at 0x3aae6 init path;
  ==5 checked as "action mode 5"), +0xac WORD HOVERED CELL (0xffff none),
  +0xae WORD copy of +0xac at init, +0xb0 WORD another cell-ish (0xffff init,
  fn 0x3c978 called on it at init when != 0xffff), +0x35/+0x39/+0x3d show
  flags (init 0xffffffff at 0x3ab24..0x3ab32).

## T4 — THE HOVER + GHOST LAW, MEASURED (paint fn 0x3b96c = PLANETALLOC
## vtable+0xc, verbatim read of the per-cell loop 0x3bb48..0x3c20b)
WINDOW FIELDS (PLANETALLOC widget): +0xab BYTE = PENDING BUILD ITEM (0xff =
none; item id while a pick is pending; 5 = a special mode also allowed to
hover on foreign planets); +0xac WORD = HOVERED CELL (0xffff none); +0x18b
bit0 = grid-lines-shown flag; +0x35/+0x39/+0x3d show flags; +0x14 WORD = grid
n (world ds:0x43508+0x14), cell records stride 4 at world+0x10, byte0 =
terrain class, byte1 = item (0xff empty).
- HOVER STATE WRITE (msg 7 -> 0x3ac02): fn 0x3a880(x,y) hit-test: rect
  x in (13,152] y in (119,469] -> cell = n*4 + (x-13)/70 + ((y-119)/70)*n
  (70 px pitch); OUTSIDE the rect -> fn 0x3a820 ellipse test (constants
  0xc9e/0x29d6, divisor -1156/0x484) -> fn 0x395c4(n, idx) mask map. Guards
  (hover forced to 0xffff): foreign planet unless mode==5 or hovered cell
  holds item 0x17 Ship; AND ship owner != player -> 0xffff. Then repaint via
  [vtable+0xc].
- PAINT PER-CELL LOOP (0x3bb48..0x3c20b): rows y=110+17*r (r until y=365),
  x = 410-34*r; cell rect corners built at esp+0x260..0x2b8 (24-byte stride,
  base table ds:0x892ac copied 20B); cell pitch 34x17.
  GRID OUTLINE (0x3bbd6, gated widget+0x18b bit0): colour by cell byte0
  terrain class: 0 -> di=0 NO LINE; 2 -> 0x75(117); 3 -> 0x92(146); 4 -> 0xff;
  else 0xd(13). Rect INSET depends on availability: 0x3830c(world,cell,item)
  == -1 (available) -> inset 1px (0x3bc5b corner math +1/-2/+2/-1); NOT
  available -> inset 0xe (0x3bd4d +0xe/-0x1c). THE GRID LINES ONLY.
  HOVER OUTLINE (0x3be53): iff hovered(+0xac)==cell AND BYTE widget+0xab ==
  0xff (NO pending item) AND cell item byte == 0xff -> FOUR LINES 0x5bf71
  (surface 0x4850c, corners, 0, COLOUR 0x96 = PAL 150) at the FULL corner
  rect; AND iff 0x3830c(world,cell,0xff) == -1 additionally call 0x61770(
  surface, 4, &rect) (0x3c31e — MODE-4 RECT OP, to be read).
  BUILDABLE-EMPTY MARKER (0x3c8b0 via 0x3bef1): empty cell with byte0 & 8 ->
  sprite id 0x27(39) drawn (marker); item!=0xff -> sprite = item id; item
  0x17 ship -> sprite 0 + palette ds:0x6fd60[race].
  PENDING-ITEM GHOST (0x3c148, prologue 0x3ba72): prologue computes
  [esp+0x36c] highlight: 0xffff default; 0xfffe if mode != 0xff; = hovered
  cell IFF mode != 0xff AND cell empty AND 0x3830c(world,cell,mode item) != 0.
  When highlight == cell: 0x3c84c resolves palette = ds:0x6fd80 (global GREY
  palette index; ship 0x17 -> race palette ds:0x6fd60[race] and sprite 0 =
  NO ghost for ships) + sprite = pending item id, then 0x5caac draws the item
  sprite at the cell rect WITH THE GREY PALETTE = the user's "greyed-out
  OUTLINE of the structure". Gate = pick pending + empty cell + item
  AVAILABLE per the OQ-014 checker 0x3830c.

## T5 — HOVER/GHOST LAW FINALIZED (paint loop 0x3bb48..0x3c335 fully read)
WIDGET FIELDS CONFIRMED: +0xab BYTE = PENDING BUILD ITEM (0xff none; the
Build-button pick; msg 6 clears it to 0xff at 0x3aabf along with +0xae; the
Create-Colony msg-0x32 param 0xc sets it to 5 at 0x3b600); +0xac WORD =
HOVERED CELL (msg 7/8 -> 0x3ac02 hit-test; msg 0x32 param 0xa clears to
0xffff; msg 6 clears +0xae copy). HOVER MSG 7/8 GATE: if widget+0x35 != 0
(a child popup is open) hover does NOT update (deferred msg 8 to +0x41 +
repaint instead, 0x3abb2).
PER-CELL PAINT (loop over grid rows y=110+17r, x=410-34r, cell pitch 34x17;
terrain byte ds:0x7445c[cell], loop bound +0x744a8[cell]):
 1 GRID OUTLINE (widget+0x18b bit0 gate, 0x3bbd6): colour di by cell byte0
   terrain class: 0 -> NO LINE; 2 -> 0x75(117); 3 -> 0x92(146); 4 -> 0xff;
   else 0xd(13). INSET: 0x3830c(world,cell,0xff)==-1 (buildable-empty) ->
   1px inset (full-ish diamond, corner math +1/-2/+2/-1); NOT buildable ->
   inset 0xe=14 (the 34x17 cell collapses to a 6x-11px sliver -> the
   "GREYED/shrunken" tile look). 4 lines 0x5bf71 colour di on surface
   0x4850c. THE "GREYING" = AVAILABILITY-BASED INSET, NOT A FILL.
 2 HOVER OUTLINE (0x3be53 gate 0x3c2f3): iff hovered(+0xac)==cell AND
   BYTE +0xab==0xff (NO pending item) AND cell item byte==0xff -> FOUR LINES
   colour 0x96 = PAL 150 (game.pal raw (4,17,19) scaled (16,69,77) dark teal)
   at the FULL cell corner rect; PLUS (0x3c31e, same iteration) iff
   0x3830c(world,cell,0xff)==-1 a 4-vertex polygon FILL 0x61770(surface
   0x4850c, 4, corners) of the cell rect. Fill BEFORE outline (jmp 0x3c335 ->
   0x3be53).
 3 PENDING-ITEM GHOST (0x3c148): prologue 0x3ba72 computes highlight
   [esp+0x36c]: 0xffff default; 0xfffe iff +0xab != 0xff and the hover cell
   fails the gate; = hovered cell IFF +0xab != 0xff AND cell item == 0xff
   AND 0x3830c(world, hovered-cell, PENDING ITEM) != 0 (0x3830c = THE OQ-014
   REQUIRES CHECKER, -1 = buildable). When highlight==cell: fn 0x3c84c(cell,
   dl = pending item) resolves shape = (lib WORD ds:0x6fd80 = 30 planitem.shp
   per tPF-4/5A, shape = item id; item 0x17 Ship -> race lib ds:0x6fd60[race]
   shape 0 = NO ghost sprite for ships) then 0x5caac draws the ITEM SPRITE at
   the cell rect with COLOUR = 0x1fc34(0x9f10c, cell byte0 terrain class) =
   THE CELL'S TERRAIN CLASS COLOUR. THE USER'S "greyed-out OUTLINE of the
   structure" = THE PENDING ITEM'S OWN planitem.shp SPRITE TINTED IN THE
   CELL TERRAIN COLOUR (the planitem glyphs ARE outline-style art), gated on
   pick-pending + empty cell + 0x3830c availability. NOT a box outline.
 4 BUILD-IN-PROGRESS CELL (world+0x52 == cell, 0x3bf46): 0x61770 fill + item
   NAME text (getter 0x394d8 at +0x22 offset); text colour PAL 150 iff cell
   hovered else 242 (0x3bf9b al=0x96/0xf2).
 5 HOVERED CELL TEXT (0x3c033/0x3c0cf): hovered cell's sprite/text draw
   switches surface 0x4850c -> ds:0x48c33+0x1500 (the bright overlay surface)
   — the hover ALSO brightens the cell content, on top of the 150 outline.
 6 0x3830c = OQ-014 requires-checker (banked: avail iff req==0xFF ||
   (req<66 && owned)); -1 = available-empty.
MSG MAP ADD (PLANETALLOC 0x3aa08 bands): msg 0 init 0x3aaea (+0xab=0xff,
+0xae=0xffff, +0x35/+0x39=0xffffffff, fan-out 0x56ce4 x20 msgs, +0xb0 fn
0x3c978); msg 1 -> 0x3aaea init; msg 2 PAINT -> vtable+0xc 0x3b96c; msg 3 ->
0x3aea0; msg 4/5 (buttons) -> 0x3af0c; msg 6 (leave) -> 0x3aabf CLEAR
pending+hover + repaint; msg 7 MOVE / msg 8 PRESS -> 0x3abb2 -> hover update
0x3ac02 (gated on popup-closed +0x35==0); msg 0x32 (child notify) -> 0x3b540
(param 0xa cancel / 0xb build / 0xc create-colony sets +0xab=5); msg 0x33..
0x3b6f3 band; 0x1c01/0x1c02 -> 0x3b3b6/0x3b50e.

## T6 — GHOST/HOVER VISUALS RESOLVED (the exact pixels the user described)
FILL COLOR MEASURED: the hover fill 0x61770(surface 0x4850c, 4 verts, corner
records stride 0x18 at esp+0x260..0x2b8) takes its COLOR from VERTEX[+8]:
0x61803 eax=[v0+8]+0x8000 shr 16 -> fill color. The corner records are built
at 0x3c274 with eax=0x960000 stored into every +8 slot (esp+0x268/0x280/
0x298/0x2b0) -> FILL COLOR = 0x96 = PAL 150 = game.pal raw (4,17,19) scaled
(16,69,77) DARK TEAL. The hover OUTLINE lines 0x3be53..0x3becf are ALSO
colour 0x96. THE USER'S "HOVER GREYS THE TILE" = THE PAL-150 FILLED DIAMOND
+ OUTLINE OVER THE TERRAIN TILE.
GATES (paint 0x3c2f3 fill / 0x3be53 outline / 0x3c148 ghost), all three read
widget +0xab (pending item byte) and the cell item byte:
  FILL  (0x3c2f3): hovered==cell AND +0xab==0xff AND cell item==0xff AND
        0x3830c(world,cell,0xff)==-1 (buildable) -> solid pal-150 diamond at
        FULL cell corners (fill BEFORE outline, 0x3c335->0x3be53).
  OUTLINE (0x3be53): hovered==cell AND +0xab==0xff AND cell item==0xff ->
        four 0x5bf71 lines colour 0x96 at FULL corners (NO buildability gate).
  GHOST (0x3c148, prologue 0x3ba72): highlight cell = hovered cell IFF
        +0xab != 0xff (pick pending) AND cell empty AND 0x3830c(world,cell,
        pending item) != 0; then 0x3c84c(dl=pending item) -> out1 = shape LIB
        (WORD ds:0x6fd80 = 30 planitem.shp; item 0x17 Ship -> race lib
        ds:0x6fd60[race] and out2=0 = NO ghost for ships), out2 = item id;
        draw 0x5caac(surface 0x4850c, lib, color 0x1fc34(0x9f10c, 0) = PAL 0
        BLACK, x/y = corner V0 record esp+0x260/0x264 = diamond TOP vertex =
        the SAME anchor as the placed structure sprite). THE "GREYED-OUT
        OUTLINE OF THE STRUCTURE" = THE PENDING ITEM'S planitem SPRITE DRAWN
        IN PALETTE 0 (BLACK SILHOUETTE OF THE OUTLINE ART) AT THE HOVERED
        CELL, gated pick-pending + empty + AVAILABLE (0x3830c checker).
  HOVERED OCCUPIED CELL (0x3c033/0x3c0cf): the cell's item sprite draws via
        0x5cf96 on surface ds:0x48c33+0x1500 instead of 0x5caac on 0x4850c —
        a SECOND SURFACE, SEMANTICS UNMEASURED (NAMED SEAM TPLN2-2a; the
        port has one surface; skip).
HOVER STATE WRITE (msg 7 MOVE / msg 8 PRESS -> 0x3abb2 -> 0x3ac02): gate
widget+0x35 == 0 (child popup open -> hover FROZEN, deferred msg 8 to
+0x41); hit-test 0x3a880 (rect x(13,152] y(119,469] pitch 70, else ellipse
0x3a820 -> 0x395c4 mask); GUARDS: foreign planet (world+0x57 != player)
unless +0xab==5 (create-colony mode, set by parent msg-0x32 param 0xc at
0x3b600) or the hovered cell holds item 0x17 Ship; ship owner != player ->
no hover. msg 6 MOUSE-LEAVE (0x3aabf): +0xab BYTE := 0xff, +0xae := 0xffff,
repaint (pending pick cleared on leave). msg-0x32 param 0xa (0x3b543):
+0xac := 0xffff (hover cleared).
PORT DELTA (tPLN2-2b): planet screen gains planetHoverCell tracked from
SDL_GetMouseState per paint (msg-7 semantics; frozen while the square popup /
project list open per the +0x35 gate); the CLICK white diamond (port
affordance t418b) REPLACED by the vendor hover law above: pal-150 fill iff
empty+buildable (placementBlock None), pal-150 outline iff empty, ghost sprite
(black-tinted planitem rec at structureBlitPos) iff pick pending + empty +
placementBlock None; foreign-planet guard mirrored; orbital-slot hover
already matches the vendor 0x3c546 law (69x69 box pal 150) - unchanged.

## T7 — GHOST DRAW CORRECTED (0x3c148 leg, stack-accurate re-read; supersedes
## T5/T6 "BLACK TINT" line): 0x3c84c(out1 LIB, out2 REC, dl=pending item) ->
## out1 = WORD ds:0x6fd80 (planitem lib; item 0x17 Ship -> race lib ds:0x6fd60
## [race] + REC 0 = no ship ghost; item >= 39 -> assert 0x461@0x84abf), out2 =
## item id. DRAW 0x3c176..0x3c1ab: push y [esp+0x264], x [esp+0x260], recId
## out2, then 0x1fc34(eax=0x9f10c mgr, edx=out1 LIB) -> record handle, push;
## push 0x4850c; call 0x5caac(surface, record, recId, x, y) = THE SAME PLAIN
## BLIT THE PLACED-ITEM PATH 0x3c13e USES. NO TINT PARAMETER. THE GHOST IS
## THE PENDING ITEM'S FULL-COLOUR planitem SPRITE AT THE CELL-TOP ANCHOR;
## the "greyed-out outline" the user describes IS THE planitem GLYPH ART
## (outline-style art) over the dark tile. The pal-150 GREYING is the HOVER
## FILL/OUTLINE (T6), which is MUTUALLY EXCLUSIVE with the ghost (fill/
## outline gate BYTE +0xab==0xff no-pick; ghost gate +0xab!=0xff pick).
HIGHLIGHT PROLOGUE 0x3ba72 VERBATIM: highlight[esp+0x36c] = 0xffff; if +0xab
!= 0xff: highlight = 0xfffe; IFF +0xac (hover) < 0xffff AND cell item byte ==
0xff AND 0x3830c(world, hover-cell, pending item) != 0 -> highlight = hover
cell. FOREIGN-PLANET PAINT GUARD 0x3baf4: world+0x57 owner != ds:0x7458e
player -> call 0x3958c(0xb); result != 0xffff -> SKIP PATH AT 0x3c33a (flag
0xb = observer-mode-ish UI query; port mirrors ownership gate on HOVER, not
on paint). MSG-7 HIT-TEST 0x3a880: rect x in (13,152] y in (119,469] pitch 70
= THE ORBITAL SLOT GRID (cell = n*4 + col + row*n, ring cells first);
ELSEWHERE fn 0x3a820 ellipse (consts 0xc9e/0x29d6, div -1156/0x484) ->
0x395c4(n, idx) surface-mask map. PORT: diamond-containment hit-test over
tileCenter lattice (vendor ellipse constants = named seam TPLN2-2c).

## T8 — PORT LANDED + MUTATION PROOF (this iteration)
PORT (rewrite/): new pure helper ascend::ui::planetSurfaceHover(camp, star,
Pt, pendingItem) in ui/planetview.{h,cpp} = msg-7 WRITE law reduced: hit-test
(tileHitFor lattice == vendor 0x3a880 ellipse-map for the port geometry) +
EMPTY-cell gate (all paint gates test item byte 0xff) + foreign-planet guard
(starOwner != kPlayer && pendingItem != 5 -> no hover; ship exemption dropped
as SEAM TPLN2-2d, PlanetState items carry no owner) + ghost gate (pending >=0
&& placementBlock None == vendor 0x3ba72 checker != 0). PAINT (ui.cpp planet
screen, REPLACES the t418b white click-diamond affordance): hover frozen while
popup/list open (+0x35 gate analog); no pick -> pal-150 FULL-corner OUTLINE
(0x3be53) + pal-150 diamond FILL iff tileOverlayInset (0x3c2f3 gate ==
0x3830c(cell,0xff)==-1, the SAME predicate as the overlay inset law); pick
pending + ghost -> the pending item planitem sprite PLAIN blit at
structureBlitPos (same anchor as placed art, 0x3c13e/0x3c1ab share V0).
TESTS rewrite/tests/test_hover_tpln2.cpp (5 tests, registered in
CMakeLists): hover-at-point + off-lattice none; occupied paints nothing;
foreign guard incl. colony-mode exemption; ghost gate legal/vetoed (Terraforming
on non-barren = seed-independent 0x38554 veto leg — the RockMismatch leg is
SEED-DEPENDENT: seed 2024 home planet has NO empty rock cell, first mutation
attempt survived because of it — use Terraforming for deterministic veto
tests); fill-gate == inset law census (fills > 0 on home planet).
MUTATION PROOF 3/3 CAUGHT: (1) guard -> if(false): hover_foreign FAIL x2;
(2) ghost gate placementBlock->true: hover_ghost_gate FAIL !hv.ghost;
(3) empty gate -> dead: hover_occupied FAIL x2. Suite 800/0 after restore
(795 baseline + 5 new; test_tileoverlay_tpf3b source-pins retargeted c.x ->
hc.x with the affordance rename, + white-diamond-stays-gone pin).
SEAMS NAMED: TPLN2-2a occupied-hover surface swap 0x3c033 (second surface
ds:0x48c33+0x1500, unported, single-surface port); TPLN2-2c vendor ellipse
hit-test constants (0xc9e/0x29d6 div -1156) vs port diamond-lattice hit
(edge-to-edge diamonds, unique strict hit — same partition for well-formed
grids); TPLN2-2d ship-owner hover exemption (no per-item owner in port).
