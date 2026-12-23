# tQ11-NEBULA-1 — BG2-B/C + D44 field-position: static operand map + dbg-rig capture

Task: STATE.md NEXT ACTION Q11 (design + run the dbg-rig live capture for the
BG2-B/C nebula-ring residues and the D44 per-planet FIELD-POSITION law).
Static pre-flight done FIRST this iteration (rig-free, cheap); it materially
changes the capture design. All addresses are payload file offsets; runtime
linear = P0 + off, P0 = 0x1bf450 (pointer law OQ-011). The window object is the
BatModeWnd block at ds-relative 0xd9a89c in every save (tSYSVIEWBANK-1 F4);
its fields below are window-object offsets.

## F1 (MEASURED, static disassembly work/r331_disasm.txt) — THE CAMERA
## ORIENTATION OPERAND IS A 3x3 MATRIX AT win+0x4e46, AND IT IS IN EVERY SAVE.

The kind-4 (nebula) projection 0x1c299..0x1c30d and the star pass 0x1e8f1 both
call the rotator 0x530b4, whose second operand (edx) is the 3x3 row-major
float matrix at win+0x4e46 (loaded by `lea eax,[ecx+0x4e46]` at 0x1c215 into
[esp+0x130], re-read at 0x1c2b4; the star pass passes the same base). 0x530b4
(0x530b4..0x53137, read in full) is a pure 3x3 row-major multiply with NO
translation: out.x = v.M[0..2], out.y = v.M[3..5], out.z = v.M[6..8].

CORPUS CENSUS (scripts/tQ11NEB_census.py, 219 saves across every playcap dir +
all save-bank-* dirs, window located by the tSYSVIEWBANK-1 pass-2 name law
"BatModeWnd"@+0x20 + cap 0x80@+0x1d2e):

    180/219 saves  win+0x4e46 = rows (1,0,0) (0,+0.948683,-0.316228)
                                  (0,+0.316228,+0.948683)
                   = a pure rotation about X by atan(1/3) = 18.4349 deg
                     (cos = 3/sqrt(10), sin = 1/sqrt(10), EXACT float values),
                   AND [win+0x4e6e] focal = 726.2952270507812 in the SAME 180.
    39/219 saves   identity matrix AND focal 0.0 — the early banks where the
                   view was never initialised (the same 39 that tSYSVIEWBANK-1
                   F5 found with focal 0.0).
    ZERO distinct matrices among the initialised saves — including the two
    banks whose display-list count [win+0x1d32] is NON-ZERO (playcap-20261014-
    214407 cnt=22/…, playcap-20261014-224611 cnt=18/…, 40 saves total): the
    matrix in a save taken WHILE THE VIEW WAS OPEN equals the matrix in saves
    where the view never opened.

=> THE BG2-B PREMISE ("the per-capture camera yaw is in no save") IS REFUTED
   for the operand the projection actually consumes: the orientation lives at
   win+0x4e46, it is resident in every initialised save, and it never varies
   across the whole corpus. The ring is drawn with a FIXED camera tilt and
   yaw-component ZERO; the ring's on-screen azimuth IS the table azimuth
   composed with a constant matrix. No live capture is needed to know the yaw —
   it is a saved constant. (The BG2-B pixel witness can now be computed from
   the t338 capture + its bank's own matrix instead of waiting for a rig.)
   Honest boundary: the census covers the banked corpus; a live capture could
   still catch the matrix mid-rotation IF some control rotates it — the
   builder/copy sites are named in F2 so the rig leg can watch them.

## F2 (MEASURED, static) — THE MATRIX'S INPUTS ARE ALL SAVED WINDOW FIELDS;
## [win+0x4f20]/[win+0x4f22] ARE THE SCREEN-CENTER OFFSETS, NOT ANGLES.

Builder: 0x1cc1b `lea ebx,[edx+0x4e46]` -> push 1.0, push 100000.0
(0x47c35000), push fild [win+0x4f26] (saved value 35 = 0x23, init 0x1cbb5),
push [win+0x4f20]>>16 (= 229 in every save) -> call 0x203b8 (a matrix-setup
helper: stores args at +0x24/+0x2c/+0x30, +0x70=1.0, then 0x203e4 computes
+0x28 = arg * ds:0x5900 * ds:0x833a4 via 0x77567). Copy sites: 0x1cb51 copies
win+0x4eea -> win+0x4e46 (9 floats), 0x1d2fe copies win+0x56e -> win+0x4e46.
Census: in the Oct-14 banks win+0x4eea == win+0x4e46 (tilt) while win+0x56e is
the IDENTITY; in bank-20261221 all three are the tilt. So 0x4e46 has (at least)
two sources and the live rig leg at 0x1cc34/0x1cb51/0x1d2fe can attribute it.

The pinhole 0x53374 (read in full, 0x53374..0x533da): eax = rotated vector ptr,
stack args (focal, cx, cy, out_x_ptr, out_y_ptr); it rounds with 0x76e08 and
then ADDS arg3 to out_x (`add WORD [ebx],ax` @0x533cb) and arg4 to out_y
(@0x533d2). The nebula pass calls it with focal=[win+0x4e6e],
arg3 = [win+0x4f22]>>16, arg4 = [win+0x4f20]>>16 (0x1c2ec..0x1c30d).
CENSUS: every initialised save has [win+0x4f20]>>16 = 229 and
[win+0x4f22]>>16 = 232 (the low 16 bits vary 17671..17702 across banks —
fractional residue only; the high words are constant 229/232 in 219/219).
The window rect [win+8..0x14] = (7,0,7,0,465,0). 229+7 = 236 and 232+7 = 239 —
EXACTLY the pinned tSYSZOOM screen constants (screen x = 236 + f*Xw/czm,
y = 239 + ...; STATE.md CLOSED tSYSZOOM affine). So the two fields tSYSVIEWBANK-1
F7 correctly dethroned from "camera angles" are in fact the PROJECTION CENTRE
offsets, and their +rect-corner sum reproduces the pinned 236/239 — F7 is
upgraded from "not the angles, convention unknown" to "screen-centre offsets,
role cited to 0x533cb/0x533d2".

## F3 (MEASURED, static) — THE KIND-4 DRAW GATE IS A PURE SKIP; OFF = NEBULA
## ABSENT, NOTHING DRAWS IN ITS PLACE.

0x1a876 `cmp BYTE [esi],0x4` (display-list item kind) -> 0x1a87b/0x1a87f
`cmp DWORD [eax+0x504a],0 ; je 0x1a848` (next item). kind==0xff also skips
(0x1a888). So gate==0 skips the kind-4 item's DRAW only; the projection pass
0x1c299 still runs and still writes item outputs. BG2-C's "what does OFF look
like" is statically answered: the nebula is simply absent over the black
backdrop. The live SM-write witness is still worth one leg (cheap, confirms
the draw-loop reading end-to-end), but it is CONFIRMATORY, not load-bearing.

## F4 (MEASURED, static) — THE NON-NEBULA ITEM POSITION SOURCES (the D44
## probe target) ARE RESOLVED IN CODE: item flag byte decides the source.

The item loop 0x1c248 dispatches on BYTE[item+0] (kind): 6 = special arm
0x1c248..0x1c278, 0xff = terminator, 4 = nebula (0x1c290..0x1c350, position =
[record+1/+5/+8] RAW, no current-star subtract — the BG2 world-anchor law),
ELSE 0x1c37a: `mov al,[item+0x33]; and al,0x10` —
  bit SET   (0x1c396): xyz = [win+0x4f80 + 12*(BYTE[item+0x31]>>24)] +0/+4/+8
                       (a per-item WORLD-POSITION TABLE inside the window
                        object; the same table the loop preamble 0x1c235 hands
                        to [esp+0x128]);
  bit CLEAR (0x1c63c): xyz = [record+0x14/+0x18/+0x1c] (record = ptr at
                       [item+1]);
  and the 0x1c613 arm (flag bit 0x1 of [item+0x33]) reads [record+8/+c/+10].
The loop preamble at 0x1c1e1..0x1c242 loads: item array base win+0x1d36
(stride 0x35, count [win+0x1d32]), display list A win+0x2d3e, matrix
win+0x4e46, current-star xyz win+0x1d1e (SUBTRACTED on the non-nebula path at
0x1c43d — the BG2 contrast, confirmed), item-pos table win+0x4f80,
[win+0x4e86], [win+0x1d0a].
CENSUS NOTE: win+0x4f80 holds LIVE floats in the two Oct-14 banks where the
display-list count is non-zero (41.sav first entries 960.0, -1792.0, -640.0)
and ZEROS in the never-opened banks — so the table is per-view-session state
that IS captured in saves taken with the view open. The D44 per-planet field
position is therefore readable from a view-open save IF the item array is
resident; tSYSVIEWBANK-1 F9 showed the stride-0x35 items themselves are NOT
resident (counts persist, item bytes are cleared), so the LIVE leg is still
the reliable route: at the 0x1c290 dispatch fire, dump 0x35 bytes at esi (kind
+0, record ptr +1, scale +0xf, vis +0x23, outputs +0x25/+0x27/+0x29, depth
+0x2f, idx byte +0x31, flags +0x33) and the record the pointer names, then
cross-reference the record to the save's planet/star records.

## F5 (MEASURED) — 0x1c290 IS THE ONE-LEG-TO-RULE-THEM-ALL PROBE POINT.
0x1c290 (`cmp bh,0x4`, file offset; linear P0+0x1c290 = 0x1db6e0) executes for
EVERY display-list item every frame the system view paints, with esi = item
pointer, ecx = the BatModeWnd window, bh = the kind byte (already loaded at
0x1c287). One BP there yields: the whole window camera block (0x4e46..0x4f2a +
0x504a), the item array walk with per-kind classification, the nebula record
pointer (-> ds:0x4348d+13i ring table), and the planet/other items' record
pointers + flag bytes for D44. Arm ONE leg only (tP9Q10 lesson: two arms in
one 64-byte cache line lose the second — 0x1c290 and 0x1c299 share a line).

## CAPTURE DESIGN (the task's deliverable) — scripts/tQ11NEB_session.py
Route (tRIG-1 runbook A + the tP9RSHOVERETA-Q12 correction):
  dbg rig (work/r1/bin/dosbox-x-dbg, MCP out-dial, private Xvfb, core=normal)
  on scratch game dir, RESUME.GAM = a COPY of the live campaign
  (work/r1/game/RESUME.GAM), entered via the game's own Return-to-Current-Game
  (318,333 GAME coords) — NOT the dfsg ZIP route (restores RAM but resumes the
  TITLE loop, tP9RSHOVERETA-Q12 correction).
  BREAK lottery -> RUN -> title -> Return-to-Current-Game -> drain popups ->
  ring base check B == 0x1BF4D8 -> FLEET rail (553,184) -> row (200,93) jumps
  to a ship's system view (r293 enter_system_via_fleet) -> arm BP
  CS:(P0+0x1c290) AFTER load, cold-leg protocol (read WHILE STOPPED, then
  BPDEL/re-arm/RUN).
  Per fire (cap ~24): MEMDUMPBIN 0x35 at esi + 0x100 at ecx+0x4e40 + the
  registers; classify kind; for the nebula kind dump the record at [esi+1].
  BG2-C leg: after banking, BREAK, SM CS:<win+0x504a> D:0, RUN, screenshot
  (import -window root), SM back D:0xffffffff, RUN, screenshot; the diff IS
  the OFF witness (predicted by F3: nebula pixels vanish, nothing replaces
  them).
  Pulse input during windows (tP9SHIPGONE lesson).

## OPEN / HONEST NEGATIVE
- The BG2-B PIXEL witness (ring azimuth vs the t338 capture using the now-known
  constant matrix) is NOT yet computed — it is rig-free and is the natural
  next step; this iteration ran the rig session (below).
- Whether any player control ever rewrites win+0x4e46 mid-session is UNMEASURED
  (the three write sites are 0x1cb51 copy, 0x1cc34 builder, 0x1d2fe copy; the
  rig legs at those three would settle it — not armed this run to stay inside
  the one-cache-line rule).

## Capture-rig entry-route lessons (attempt 1 + 2, 2026-12-22)

- ATTEMPT 1 (run tQ11NEB-20261222-223719): entry via FLEET-row jump (553,184
  then row 200,93; diff 64740) lands in the PLANET view (planet surface grid
  + orbiting ships), where the kind-dispatch leg 0x1c290 NEVER fires — 0
  stops in a 240 s armed window. The fleet-row jump is NOT the system-view
  entry for this save.
- ATTEMPT 2 (run tQ11NEB-20261222-225045): r293 enter_system's brightness
  pip scan (r+g+b>380, nearest-to-centre) picks line pixels, not star pips:
  six clicks, diffs 320-384 px = no-ops, screen never left the galaxy map
  (screenshots 04-08 byte-identical, 09-15 differ only by cursor ticks).
- THE MEASURED ENTRY LAW is the t308 GREEN-ANNULUS scan (r1_dbg_session
  .star_candidates, reused by tSYSSCR9d/9e/9f): exact-match greens
  {(0,85,40),(0,113,56),(0,142,69)}, >=10-px clusters (8-neighbour flood),
  exclude d_ic<50 from (238,282) = Icarus' own pip; entered == diff>15000.
  Inlined into scripts/tQ11NEB_session.py as Q11.annulus_pips /
  enter_via_annulus for attempt 3.
- Pulse target inside the system view moved to canvas centre (236,240):
  tP9SHIPGONE pulse law (SDL rejects synthetic motion; a real Button press
  is the repaint driver).

## Save-corpus position-table census (scripts/tQ11NEB_census.py, 2026-12-22)

The win+0x4f80 item-position table (stride 12, the D44 candidate field) was
swept across the BANKED SAVE CORPUS (40 saves with the view-open signature):
- distinct first-6-row position tuples: 3, not 1 —
  (960,-1792,-640) x11 saves, (0,0,0) x220 rows, (-128,544,-160) x9 saves.
- VERIFIED: each nonzero tuple appears VERBATIM as a little-endian <3f triple
  in the same Memory image — playcap-20261014-214407/save/41.sav has
  (960,-1792,-640) at 0x27c87f (adjacent to the string "Enterprise", i.e. a
  ship record) and at 0xfe18a4; 43.sav has (-128,544,-160) at 0xfe18a4. The
  0xfe18a4 slot holds the VIEWED SYSTEM'S star position [inferred: same slot
  both saves, value changes with the viewed system]. So the table row 0 is
  the star's WORLD position copied in at view-entry — real world coords, not
  screen coords.
- Rows 1..5 are (0,0,0) in EVERY banked save: consistent with the table being
  REBUILT per view-entry and saves catching it right after entry with only
  the star slot filled, OR planet rows living elsewhere. The live capture
  (leg q11_item dumps the row per item with flags bit 0x10) is what decides
  which.
- CONSEQUENCE FOR D44: the "field position" is NOT a constant per planet
  index across saves; whatever fills rows 1..N at view-entry is the law to
  witness live, which is exactly what the q11_item leg dumps
  (pos_table_row = 12 bytes at win+0x4f80+12*(idx>>24)).
- ATTEMPT 3 (run tQ11NEB-20261222-231329): the green-annulus pip scan found
  19 pips and clicked 6 (nearest-first, two passes) — ALL diffs <= 384 px =
  repaint only. The pip click SELECTS on the galaxy map (tSYSSCR9's
  DAT_43504 delta oracle measured exactly that) but does NOT enter a system
  view; no tSYSSCR9g verdict carries entered=True either. ENTRY IS A SHIP
  ROW, NOT A STAR PIP: tP9SHIPGONE (run 20261222-145312, same RESUME.GAM)
  entered the system view by FLEET-rail 553,184 -> KIND-4 (state==4,
  in-system) SHIP-ROW click (dispatch 0x51ff6 -> SET-STATE 16; kind-3 rows
  go to the PLANET view — that is why attempt 1's row-1 jump missed).
  Attempt 4 therefore arms the q11_item leg FIRST and uses the LEG ITSELF as
  the entry oracle: 0x1c290 fires only while the system view paints, so the
  first fire == entered; rows are tried at y = 96/202/308/414 (row band
  47+106*ivis+50) with escape-back-to-fleet between misses.

## LIVE WITNESS from the tP9SHIPGONE W3 paint dump (no new capture needed)

work/r1/tP9SHIPGONE-20261222-145312/MEM_W3_PAINT#0_WIN_*.BIN is a live
system-view BatModeWnd dump (name@+0x20 verified, cap 128 @+0x1d2e, linear
0xFDC89C) taken DURING a paint pass today, under the same RESUME.GAM turn-1086
scenario the Q11 rig replays. Read with the offsets this task established:
- win+0x4e46 matrix = [1,0,0 | 0,.948683,-.316228 | 0,.316228,.948683] —
  a TILT-ONLY rotation: yaw = 0 exactly, tilt = atan(1/3) = 18.4350 deg
  (.316228 = 1/sqrt(10), .948683 = 3/sqrt(10) EXACT). win+0x4eea (source A)
  and win+0x56e (source B) hold the IDENTICAL matrix. So on fresh view entry
  the live camera operand BG2-B says "is in no save" MEASURED = yaw 0,
  tilt atan(1/3); the F7 constant [win+0x4f22] float = 232.0034942
  (word pair (229,232) at +0x4f20/+0x4f22, +0x4f26=35) matches the corpus
  constant exactly.
- focal win+0x4e6e = 726.2952270507812 (matches the game-file constant),
  gate win+0x504a = 0xffffffff LIVE (BG2-C: ON at paint time, as in all 786
  saves), item count win+0x1d32 = 30, item array ptr win+0x1d2a = 0xfe18f0.
- ITEM ARRAY (0xfe18f0, stride 0x35, 30 items, matches the W3 log kinds
  {6:1,255:1,0:1,1:3,3:2,2:13,4:9}): the NINE kind-4 items' record pointers
  are 0x28548d, 0x28549a, ... +0xd each — i.e. ds:0x4348d + 13*i under the
  0x242000 pointer law = THE NEBULA WORLD TABLE, consecutive records 0..8.
  LIVE CONFIRMATION of the BG2-B static law "one kind-4 item per record of
  the 9-record world table ds:0x4348d stride 13, world-anchored" — the
  display list carries the TABLE POINTERS, not copies.
- WIN+0x4F80 POSITION TABLE IS ALL ZEROS (rows 0..40) WHILE THE VIEW PAINTS
  30 items. The corpus nonzero rows (11 saves with row0 = star triple) are
  therefore NOT what the painter consumes at paint time — the item records
  are. D44 negative result: win+0x4f80 is not the per-planet field-position
  source at paint; the planet items' own records (recptr chain) are.

## ATTEMPT 4 (run tQ11NEB-20261222-233635) — fleet-row entry, no scroll

Armed q11_item (0x1c290) FIRST and clicked fleet rows y=96/202/308/414 at
scroll=0 with the leg as entry oracle: ZERO fires across all four rows, ~40s
each, escape-and-reopen between. ROOT CAUSE from tP9SHIPGONE's own W1 log
(run 20261222-145312): the state-4 target row (Adirondack) is ROW INDEX 7 in
a 16-row list; at scroll=0 the visible rows 0..3 are NOT state-4 rows, and
tP9SHIPGONE had to SCROLL (click 615,300 gutter) to scroll=5 before row idx 7
sat at ivis=2 -> click y=309. A blind 4-row sweep at scroll 0 cannot hit a
kind-4 row on this save. ATTEMPT 5 FIX: reproduce tP9SHIPGONE W1 exactly —
arm leg sg_lst 0x32664 (fleet row-list walker, eax=window 0xfe7ac0, rows at
win+0xc7+8*i, scroll word +0x8cd), hover-warp pulse 200+-17,96 to make it
fire, read the row pointers, map row->ship state (rec+0x58==4), compute
y=47+106*ivis+50, then click that row with q11_item armed.
