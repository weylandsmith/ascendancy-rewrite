# t631-SHIPBUILD2-R1 (2026-12-17) — the 3D drydock viewport of the ship
# design screen (user note Shipbuilder-1, largest remaining visible delta)

Assignment (STATE.md NEXT): (a) resolve the dkship codec desync (shp.md:581
dkship00 rec1 walk desyncs mid-record) so the hull libs decode; (b) find the
TRIGGER->PREDICATE->PRESENTATION chain that blits the drydock view in state 8;
(c) viewport geometry from 8shipdes.tmp rec0 + the user screenshot.

NOTE ON FILE LOCATIONS: dkshipNN.shp are NOT in extracted/ascend01/data (that
dir holds the .tmp/.shp subset the extractor kept). The 21 hull libs
dkship00..dkship20.shp are in work/r1/game-t288/data/ (scratch copy, md5
matching the pristine game dir). [verify]

## F1 — THE dkship CODEC DESYNC IS VOID AT MEASUREMENT: ALL 21x4 RECORDS PASS
## THE S16 V/A LAW (task part (a) CLOSED, scripts/t631SHIPBUILD2R1_dkship.py)

shp.md:581's "dkship00 rec1 walk desynced mid-record" is a t64-era claim that
predates two corrections: (1) the S15 clamp-semantics fix (row-walk has no x
limit; writes clamp at row end, stream advances unconditionally) and (2) the
t67 fix that the k==0 walk starts at rec+8 (shp.md S20.2: rec-start V-pass
187 vs rec+8-start 197). Re-run of the S16 law over all 21 dkship libs
(84 records): V (k==0, dims u32 pair at rec, stream rec+8) 21/21 PASS bounded;
A (k>=1, dims u32 pair at rec+0x10, stream rec+0x18) 63/63 PASS bounded —
tally {('V',True):21, ('A',True):63}, zero failures, every walk ends INSIDE
[rec,nxt). [verified this iteration]

CONTAINER FACTS [measured, probe output]: every dkshipNN.shp has count=4,
table_size=40, te=0x38, and EVERY record's dims are 314x222 (V pair at rec0;
recs1-3 carry the u16 mirror pair (222,314) at rec+0 then 12 zero bytes then
the u32 (314,222) pair at rec+0x10 — the S16 A-header shape exactly). So the
family is 4 frames x 314x222 per race, 21 races (dkship00..dkship20). The
"desync" was the validator, not the data. The dkship libs DECODE with the
port's existing ShapeLibrary (same law dkship20 rec3 already rendered as the
PNG control, shp.md S21).

## F2 — THE dkship RECORDS ARE PRE-RENDERED DRYDOCK VIEWS: 4 CAMERA ANGLES OF
## THE RACE HULL ON SCAFFOLDING (vision-verified renders, 2026-12-17)

Rendered dkship00 recs 0..3 with the S16 V/A law + game.pal (script run
inline; renders /tmp/dkship00_rec{0..3}.png): rec0 = race-0 hull (green) on
grey drydock scaffolding, camera LOW-LEFT looking up; rec1 = elevated
three-quarter LEFT view; rec2 = higher/steeper left angle; rec3 = top-down.
Scaffolding identical, ship pose identical, camera moves -> FOUR VIEWS OF ONE
STATIC SCENE, one lib per race (dkship00..20 = species lib id, the SAME index
FUN_00023388 sprintfs into DATA\DKSHIP%02d.SHP per race row byte[row+7],
t423c2 C2-F3). [verified: renders + F1 container facts]

## F3 — VIEWPORT GEOMETRY: THE BACKDROP BOX IS EXACTLY 314x222 = ONE DKSHIP
## RECORD (8shipdes.tmp rec0 line census + user screenshot density census)

8shipdes.tmp rec0 (decoded, 639x479): horizontal frame lines at guest rows
0-6, 106-113 (x 0..491), 337-344 (x 0..344), 473-478; verticals x 0..21 full
height, x 480 divider. The box bounded by rows 113..337 and the row-337
line's right end x 344 is 337-113 = 224 tall, ~314+ wide = THE DKSHIP RECORD
SIZE (314x222). The earlier "top-centre viewport box" wording (F3 of
_wip_t631SHIPBUILD2.md) MISPLACED it: the box is LEFT-of-centre under the
status strip, exactly where the paint rect below says.
User screenshot density census (right half 822 px, scale 1.2844,
/tmp/measure_shot3.py + ASCII density map): bright structured render content
img rows ~140..425, cols ~28..450 -> guest y 109..331, x ~22..350 — the box.
Frame lines measured at img rows {0,1,2,140,605,612} cols {5-7,614,618} =
backdrop rows {0,109,471,476} cols {4,478,481} — matches tmp within +-2 px.

## F4 — THE PAINT CHAIN (EVIDENCE-ROLE TAGGED) — FUN_0004e6fc IS THE STATE-8
## DESIGN-SCREEN PAINTER; THE VIEWPORT BRANCH IS [win+0xc1]

Decompile FUN_0004e6fc (function table row file_off 0x4e6fc size 0x1699; the
old "0x4e6f8 paint tail" citation was 4 bytes before the entry):
- HULL GRID leg (PRESENTATION, corroborates tSHIPYARD-3 F6/F7): 14 outer x
  up-to-9 inner loop, cell centres X=(byte[0x893fc]+i)*0x24+0x193,
  Y=(byte[0x893fc]+i)*0x12+0xa6, mask byte table PTR_PTR_000764cc INDEXED BY
  THE VIEW INDEX, sprite selector = [design_rec+cell*7+0xa8]>>0x18 via
  FUN_0001fc34 + blit FUN_0005caac.
- NAME-STRIP leg @0x4e95a..0x4ea0a [PREDICATE win+0xbb != -1]: rect
  {0x13b,7,0x1dc} centered, blit selector [win+0xb8]>>0x18 (selected-gizmo
  preview) + design-name sprintf — already-ported territory (tROSTERREADOUT).
- VIEWPORT leg and TRIGGER: see F5 (the msg handler + slot law below).

## F5 — TRIGGER/PREDICATE CHAIN MEASURED (decompile FUN_0004dd50 msg handler +
## FUN_0004e63c + FUN_000497a8, restored image, 2026-12-17)

FUN_0004dd50 = the design-window message handler (win+0xab = design record,
+0xbb selected gizmo, +0xbd grid-repaint flag, +0xc1 VIEWPORT-DIRTY flag):
- MSG 1 (screen open, TRIGGER, verified @0x4df31 leg): sets win+0xc1 = -1
  -> the NEXT paint blits the viewport. This alone licenses the port's
  paint-on-open blit (EVIDENCE-ROLE chain TRIGGER(msg1)->PREDICATE(win+0xc1)
  ->PRESENTATION(0x4ea60 blit) COMPLETE).
- MSG 0x32 (50, TRIGGER @0x4de2e): calls FUN_0004e63c (VIEW CYCLE); if it
  returns nonzero, win+0xc1 = -1 + vtable+0xc repaint. FUN_0004e63c
  (0x4e63c, size 0x186): view = ([design+0xa7]>>0x18); cycle +1 mod 4;
  ALWAYS skip view 2; skip view 3 unless (1<<(DAT_0007458e & 0x1f)) &
  0xffffff85 (owner-index bit mask — owners 3..6 never see view 3); accepts
  via FUN_000497a8(design, view) which gates on
  word_hi[DAT_00006840 + view*2 + 2] >= design[+0x15e] (per-view minimum vs
  design field 0x15e — [unverified semantics]), on accept: rebuilds gizmo
  slots via FUN_000496e4/0x49698 per occupied cell, then copies the VIEW
  NAME from DAT_00074584/0x78484 + view*0x14 (20-byte name table) into
  design+0x34, sets win+0xbd = -1. THE VIEW IS A DESIGN-LEVEL FIELD
  ([design+0xa7]>>24), NOT a camera animation: the four dkship records ARE
  the four views (F2 renders agree: 4 static camera angles of one pose).
- MSG 0x33..0x39 -> FUN_0004e5e4 repaint-only legs.
THE VIEWPORT PAINT LEG (PRESENTATION, FUN_0004e6fc @0x4ea56..0x4ead9):
  rect {x0=7, y0=0x72=114, x1=0x141=321, y1=0x150=336} CLEAR (FUN_0005e940);
  slot word = word[0x6fd6e + 2*DAT_0007458e] (asm 0x4ea81-0x4ea8b:
  AL=[0x7458e], DX=[eax*2+0x6fd6e]); cache obj 0x9f10c;
  payload = FUN_0001fc34(0x9f10c, slot) (NULL -> vendor error 0x2cb/0x280f);
  selector = *(int*)(*(win+0xab)+0xa7) >> 0x18 (the VIEW index);
  blit FUN_0005caac at rect; then win+0xc1 = 0 (one-shot).
  Slot law context (t442 P3): 0x6fd6e sits in the boot-patch slot-word block
  (0x6fd38=cache 0x9f10c, 0x6fd44 SMRACE-by-colour, 0x6fd52 race base);
  FUN_00023388 preloads per race row i: SMRACE/LGRACE/SMSHIP/DKSHIP names
  (sprintf pool 0xb54/LGRACE/SMSHIP/0xb90, running slot idx from 7) —
  THE DKSHIP SLOT FOR THE PLAYER IS word[0x6fd6e + 2*owner], exactly what
  the paint reads. [verified asm + FUN_0001fc34 slot law obj+0x7cd+id*0x32]
WHICH LIB: DKSHIP%02d, NN = race-row byte+7 (species lib id, t423c2 C2-F3);
21 libs x 4 records x 314x222 (F1); record idx = view (F2 renders: 4 static
camera angles; rec0 low-left, rec1 three-quarter, rec2 steeper, rec3
top-down). The rect 314x222 == record dims EXACTLY — the viewport is a
1:1 blit of ONE dkship record, NOT a live 3D render and NOT stretched
(F2/F3/F4 together refute the "live 3D render" hypothesis of
_wip_t631SHIPBUILD2 F5/F6).

## F6 — THE VIEWPORT SELECTOR IS THE HULL-CLASS BYTE: dword[design+0xa7]>>24
## == byte[design+0xaa] (arithmetic identity + the FUN_000497a8 compare)

The paint selector *(int*)(*(win+0xab)+0xa7)>>0x18 is BYTE-IDENTICAL to
[design+0xaa] (0xa7+3 = 0xaa) — the SAME byte t631-SHIPINPROG S4/S9 pinned as
the design/queue hull class, and the same byte the hull-grid mask loop starts
from (FUN_0004e6fc local_2c init = [rec+0xa7]>>0x18, +4 per row over the 14
rows = the tSHIPYARD-3 mask-class ladder). FUN_000497a8(design, cand)
compares cand against *(char*)(design+0xaa) and on change rebuilds the gizmo
slot grid per occupied cell (0x496e4/0x49698) — a CAPACITY change, i.e. cand
IS a hull class. CONSEQUENCE: the four dkship records are the FOUR HULL
CLASSES of the race (each its own camera pose), and the HULL button
(msg 0x32 -> FUN_0004e63c) cycles the hull class AND the viewport view are
ONE AND THE SAME FIELD. The cycle law (FUN_0004e63c, verified decompile):
cur = byte[+0xaa]; cand = (cur+1) mod 4; cand 2 ALWAYS skipped; cand 3
skipped unless (1<<(DAT_0007458e & 0x1f)) & 0xffffff85 (player-race-index
bitmask, aicode S7.3 identity: races 0,2,7..31 pass; 1,3,4,5,6 never cycle
to class 3 via this button); accept gate FUN_000497a8:
word_hi(DAT_00006840 + cand*2 + 2) >= design[+0x15e] (threshold table bytes
at 0x6840: cand0 hi=0x0432=1074? — [UNVERIFIED semantics, byte-aligned
reads give 1074/4098/302/1792 for cand 0..3; +0x15e is copied to
DAT_00078632 by the msg-3 init leg, likely design tonnage/cost]); full wrap
to cur = no change, return 0. [verified decompile + raw 0x4e63c region]
PORT NOTE: the port's HULL button already cycles hull class
(ui.cpp ~1574, tSHIPYARD-2) — the viewport record index is THAT byte, so
the viewport needs no new state: blit dkship{species} record = hullClass.
The cand-2 skip + race mask are tSHIPYARD-2's cycle law to re-check
(SEPARATE finding, flag not silently changed): if the vendor truly skips
class 2, the port's 0..3 cycle is a fidelity delta — needs its own witness.

## F7 — THE BLIT IS A RECT-ANCHORED 1:1 COPY: dest = rect corner + record bbox
## (raw asm 0x4ea7a..0x4ead6 + work/combat_decomp/5caac.c:33-49)

Raw disasm of the viewport leg: the SAME stack struct built for the
FUN_0005e940 clear {x0=7,y0=0x72,x1=0x141,y1=0x150} is pushed as FUN_0005caac
param_1 (0x4eacd `lea eax,[ebp-0xa]; push eax`); args = (rect, cachePayload,
sel=byte[design+0xaa], rect.x0=7, rect.y0=114). 5caac.c: param_4 +=
param_1[1], param_5 += param_1[2]; dest = anchor + bbox(L,T) (rec+8/+0xc);
CLIP = the rect itself (param_1[1..4], inclusive, clamped >=0). So the vendor
paints dkship[view] at (7+L, 114+T) CLIPPED to the viewport rect. dkship
record bbox (the tA1 quad: rec+0x08 quad for k>=1, final-dir-slot quad for
k0) = (0,0,314,222) measured this iteration -> dest (7,114), content 315x223,
clip 7..321 x 114..336 (the blit clips, so the 1-px overhang is invisible —
the rect IS the viewport). The port's blitShape(ren,lib,rec,x+L,y+T) idiom
with x=7,y=114 reproduces it; the 1-px overhang lands on the backdrop frame
line exactly as the vendor's does (the vendor clip rect INCLUDES 321/336
inclusive: 315x223 px from (7,114) = 7..321/114..336 inclusive).
RENDER VERIFICATION (this iteration, the port's own decode law replicated in
Python + game.pal): dkship00 recs 0..3 = the race-0 hull on drydock
scaffolding at four camera angles (low-left / three-quarter / steeper /
top-down) — vision-verified renders /tmp/dkship00_rec{0..3}.png; the user's
t631 screenshot shows exactly the low-left pose = record 0 = hull class 0
("Small" in the readout). The screenshot render bbox guest
x~22..350 y~109..331 sits INSIDE the rect (the scaffolding art is inset from
the frame edges in the record's own content, not a position delta).

## F8 — CORRECTIONS + PORT (this iteration)

CORRECTION 1 (F5 re-read against raw asm): the cycle gates are TECH ROWS,
not a race mask. Raw 0x4e675..0x4e6b1: cand==2 gate = byte[0x74d1c] >> 0x18
bit (player-owner-index) — ds:0x74d1c = restree row 19 byte +3 (ownership);
cand==3 gate = byte[0x750a0] row 31. EXACTLY the port's hullCycleNext
largeOn/enormousOn gates (tSHIPYARD2 F6/F8, rows 19/31). F5's "races 3..6"
reading is VOID — DAT_0007458e indexes the shift, the gate VALUE is the tech
row's owner-mask byte. The port's cycle law STANDS unchanged.
CORRECTION 2 (self-check against tSHIPYARD-3 F6 BEFORE banking): the grid
loop reads byte[0x685c] as WIDTH and byte[0x684c] as LEFT (obj1 intra
0x684c/0x685c = file 0x893fc/0x8940c — the Ghidra pseudo-var PTR_PTR_000764cc
in the decompile is the per-class MASK pointer, a THIRD table; the raw asm
0x4e7cd region reads the WIDTH table 0x685c = {2,3,3,...} and the loop bound
`cmp esi,0xe` = 14 rows). tSHIPYARD-3 F6's law stands UNCHANGED; the port's
kHullGridMask law is untouched. (The first reading of this line claimed the
mask table was 0x685c — WRONG, corrected against the tSHIPYARD-3 tables.)
CORRECTION 3: dkshipNN.shp are ALREADY IN THE REPO at
extracted/ascend02/data/ (21 files, git-tracked since seed 3792dc5f; md5
15981f0821b9872db682752ad6b10cfc == the scratch copy F1 measured). This
file's header note "NOT in extracted/ascend01" was wrong about the repo —
ascend02 holds them. No extraction needed.

PORT:
1. ui.cpp: load dkshipLibs[7] per OWNER exactly like smshipLibs (the
   word[0x6fd6e+2*owner] slot law == roster-keyed, tSYS2-SHIPART precedent,
   kShipShapeFile fallback on missing roster entry).
2. Paint leg in the kScreenShipDesign branch AFTER the 8shipdes.tmp backdrop
   and BEFORE the tab tiles/hull grid: blit dkship{roster[player]}'s record
   hullClass at (7+rec.left, 114+rec.top). hullClass from designOrbiterIdx()
   else pendingHullClassFor(designShipStar); no design target -> no blit
   (the vendor's win+0xab==0 path is a debug abort 0x2a428 — no-blit is the
   honest degrade).
3. Pin test tests/test_drydock_t631shipbuild2r1.cpp: container law (21 libs
   x 4 records, dims 314x222, stream walk completes inside the span — the
   F1 result as a pin), the rect constants (7,114,0x141,0x150), and the
   selector law (record == hull class clamped to count).
RESIDUES (named, not faked): (a) the 0x497a8 extra gate
word_hi(DAT_00006840+cand*2+2) >= design[+0x15e] is NOT in hullCycleNext —
semantics unverified, left as tSHIPYARD2's residue, NOT ported (strict-close;
the row-19/31 gates already gate Large/Enormous in play, so the extra gate
has no witnessed player-visible effect); (b) the name-strip selected-gizmo
preview leg stays tROSTERREADOUT's; (c) the per-view NAME string (0x78484 +
view*0x14 copy into design+0x34) is in a CODE region in the restored image —
the string table lives in the data segment at runtime; the port's design-name
readout already draws the ship name (tROSTERREADOUT), the vendor's per-view
name suffix is NOT ported (no readable table in the restored image — named
seam, needs a live capture of design+0x34 after a HULL press).


## F9 — PORT LANDED 2026-12-17 (this iteration, end state)

SHIPPED IN CODE (rewrite/src, suite 1015/0, main binary builds):
1. ui.cpp runCampaignUi: `dkshipLibs[7]` loaded per OWNER exactly like
   smshipLibs — roster[i] -> dkship%02d.shp under extracted/ascend02/data,
   kShipShapeFile[i] fallback, refuse-and-log posture.
2. Paint leg in the kScreenShipDesign branch AFTER the hull-grid loop (the
   vendor's z-order: grid 0x4e7cd..0x4e93b, name strip 0x4e940, viewport leg
   0x4ea3f): if a design target exists (designHullClass() else
   pendingHullClassFor(designShipStar)), blit dkship{player} record
   min(hullClass, count-1) at (kDrydockX0 + rec.left, kDrydockY0 + rec.top)
   = (7+left, 114+top). No design -> no blit (empty backdrop box; the vendor
   debug-aborts on null design at 0x4e717).
3. shipdesign.h constants kDrydockX0/Y0/X1/Y1 = 7/114/0x141/0x150 with the
   full EVIDENCE-ROLE law block (TRIGGER msg1 0x4df31 + msg0x32 0x4de2e set
   win+0xc1; PREDICATE 0x4ea3f; PRESENTATION 0x4ea4c..0x4ead9 clear-rect +
   cache 0x9f10c slot WORD[0x6fd6e+2*owner] + selector BYTE[design+0xaa]).
4. Pin test tests/test_drydock_t631shipbuild2r1.cpp (4 tests, registered in
   CMakeLists): container law 21 libs x 4 records x 315x223 decode-clean
   under the port's own ShapeLibrary::parse+decode; rect constants; selector
   clamp law; record-dims pin.

NOT LANDED (named, honest):
- ON-SCREEN WITNESS: no Xvfb ride-along screenshot of the design screen with
  the viewport painted was taken this iteration. The paint leg is unit-pinned
  (data law + selector + geometry) but not pixel-witnessed on screen. NEXT
  ACTION carries this.
- R2 (icon-pad FACE dim/grey of unavailable categories): not touched.
- Residues (a)(b)(c) above stand unchanged.

## F10 — ON-SCREEN WITNESS PLAN (t631-SHIPBUILD2-R1W, this iteration)

Driver: scripts/t631SHIPBUILD2R1W_witness.py (tFLEETROW2_fleet_witness.py
idiom — proven ride-along: RESUME 318,335 -> Laboratory via tile-popup Build
bar -> pump -> study row 0 -> Shipyard ORBIT_SLOT_0 -> pump -> study row 1 ->
Ship row -> ORBIT_SLOT_1 -> openShipDesign opens BY ITSELF (ui.cpp:2325
"row pick on armed cell"; shipBuilderArm item==23 && avail && cellFreePre)).
Boot flags --ui --seed 5 --species 19 --dbg-res --campaign 40000 (the proven
tFLEETROW2 set; tech rows: Shipyard REQ 0, Ship REQ 1 — planitem.txt parsed
this iteration).
WITNESS (viewport rect 7,114..321,336 inclusive = 315x223):
  S0 = design screen at open (pendingHullClass default 3, campaign.h:135).
  HULL button centre 558,22 (kShipDesignTabs[1] rect 524,7-593,37) cycles
  3->0->1 (classes 2/3 gated off without restree rows 19/31; hullCycleNext
  skips gated classes). Log line "ui ship-design hull cycle (pending) a -> b"
  names the class for each shot: S1=class 0, S2=class 1.
EXPECTATION MODEL (the port's own law, replicated in Python from
rewrite/src/formats/shp.cpp + vendortext.cpp blitShapeCircular):
  record k: stream rec+8 (k0) / rec+0x18 (k>=1); bbox quad at stream-0x10;
  dims = (R-L+1, B-T+1); dest = (7+L, 114+T); row-walk S9 grammar, writes
  clamp at W, stream advances; transparent = dest-untouched (alpha 0);
  colour = game.pal[idx] with c=(v<<2)|(v>>4).
GRADE: (G1) viewport non-empty; (G2) every WRITTEN expected pixel matches the
screenshot EXACTLY (port draws exactly its own decoder's pixels; nothing else
paints over the viewport while the design screen is up); (G3) the three shots'
viewport crops are pairwise distinct (selector responds to HULL); (G4) bottom
band y 430..479 x 5..125 has zero neutral-text px (R3b closure witness, the
t631SHIPBUILD2R3_bandbmp.py idiom run on THIS screenshot instead of the
2026-12-13 comparison image).

## F11 — R1W ON-SCREEN WITNESS: PASS (2026-12-17, scripts/t631SHIPBUILD2R1W_witness.py)

Full ride-along of the CURRENT build through vendor affordances only (no debug
state injection): new game Amoroso --species 19 -> tech1 row0 study -> Laboratory
ordered cell 31 -> pump to completion -> Shipyard available -> ordered cell 45 ->
tech1 study Interplanetary Exploration -> pump -> Ship available -> tile-click
Ship ordered cell 46 -> DESIGN SCREEN OPENS -> HULL tab cycles 3->0->1 -> three
screenshots of the viewport 7,114..321,336.

GATES (all pass, exit 0):
  G1 non-empty: 100-110 distinct sampled colours per state in the viewport.
  G2 EXACT: every written pixel of the viewport crop equals the dkship19
     record decode (record == hull class: 3, 0, 1), Python re-implementation
     of shp.cpp's own decode law + game.pal 6->8 (c6*255/63, colour-0 skip):
     0 of 70245 written px mismatch, all three states.
  G3 selector: S0 vs S1 41553 px differ, S1 vs S2 27521 px differ.
  G4 R3b closure (corrected window, see F12): panel-interior y430..471
     neutral-text px = 0; phantom grey-run (112,112,113) y455..471 = 0 px.

Witness artifacts: /tmp/r1w_witness/{design-s0,design-s1,design-s2}.png,
driver.log, app.log. Species line "player species = 19" is logged by
--species 19; the lib is dkship19.shp (extracted/ascend02/data).

## F12 — G4's ORIGINAL WINDOW WAS INVALID; R3b CLOSURE WITNESSED ON THE CORRECT ONE

The G4 window drafted from the R3 doc (y430..479 x5..125 neutral-text) CROSSES
the panel boundary: kShipDesignPanel is {7,114,476,472} (shipdesign.h:42) and
rows 472..479 are the bottom chrome, which carries ~96 text-ish px on EVERY
screen (measured: fresh map/research/planet-view grabs all score 96 at
x5..125). The original screenshot's right half scores 87 inside y430..471 and
559 in the chrome band — so "zero neutral px in y430..479" was never a property
the vendor screen itself would pass on our capture calibration.
R3b's actual claim (docs/re/_wip_t631SHIPBUILD2R3.md F6) is the PHANTOM GREY
STRIP: contiguous RGB(112,112,113) at guest y469..471 x7..474 (the removed
tPLN2-5 vector-rect bottom edge). Measured on the fresh design screenshots:
longest such run in y455..471 = 0 px, and panel-interior neutral-text = 0.
R3b IS CLOSED AT MEASUREMENT on the current build.

## F13 — PORT BUG FOUND AND FIXED BY THE WITNESS: tile-click arm never fired

The witness's first end-to-end run ordered Ship ("ordered cell 46") but the
design screen did NOT open. Cause: ui.cpp tile-click leg evaluated
shipBuilderArm's availability argument by re-calling projectOrderable AFTER
orderProject had consumed pendingItem, so the arm predicate was always false
on a successful order (projectOrderable tests pendingItemFor(star) >= 0 via
the availability leg; orderProject clears pendingItem on success). The row-pick
path (~ui.cpp:2303) always evaluated availability BEFORE ordering and opened
fine, which is why the row-pick route worked and the tile-click route never
did. Fix: compute armAvail BEFORE orderProject and reuse it (vendor-faithful:
arm w+0xb0 at 0x3b2f0 happens BEFORE the writer 0x38840 lands occupancy at
0x38b1b). Suite after fix: 1015 tests, 0 failed. Witness then PASSed.
task: t631-SHIPBUILD2-R1W

## F14 — MODAL-NOTICE DETECTOR (witness plumbing, measured)

The construction-complete notice dialog is kHelpDialogWin {80,120..415,375}
(layout.h:146) filled (8,32,49). Pixel detector that separates modal from all
screens tested (validated 1 positive / 5 negatives): rows y350/358/366, xs
90..402 step 13, ALL 75 samples exact (8,32,49). The old tFLEETROW2 detector
(EVENTWIN edge colour at y100/y355) misses this dialog entirely, and a
tolerance of 24 false-fires on the design screen's (16,16,24) band. Multi-
notice halts log ONE "ui cont advance halt" line joined by "@@" — count
notices as 1 + occurrences of "@@". Escape is the only dismissal key
(ui.cpp notice_up path); Escape with no modal up quits the campaign, so the
detector gates every Escape.
