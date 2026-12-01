# tSYSSCR-1 WIP — D38 item 7: the planetary SYSTEM screen (state 16) full RE (working notes, streamed)

Assignment: docs/STATE.md NEXT ACTION tSYSSCR-1 (2026-12-01). User datum
(D38 verbatim, DECISIONS.md:1205 + the 1209 CORRECTION): the system screen
"is almost completely wrong, from the framing, to the SYSTEM DISPLAY ON THE
LEFT, even down to many of the buttons shown. Eight buttons are shown
correctly." Phase scope: framing + LEFT system display + ALL buttons.
Precondition checked FIRST: playcap byte-exact baseline 10,512,108,087 B /
2026-11-26 00:30:25 => no new sitting, r1_t85g_sitting.py NOT run.

## F0 — THE VENDOR STATE-16 WINDOW FAMILY (extracted/ascend00/windows.txt, verbatim census this iteration, records at ln ~1140-1440)
TYPE 100 STATENUMBER 16 SHAPEFILE DATA\16BATTLE.SHP (ln 1140-1142).
 20 records carry STATE "1 16":
 - BatModeWnd   TYPE 4  PARENT NONE  rect 7,7-465,472  BACKGRNDCOLOR 0 CURSORSHAPE 2 HELPINDEX batmode   <-- THE LEFT SYSTEM DISPLAY
 - BatControlWnd TYPE 19 PARENT NONE rect 0,0-0,0 (parent-only, never a hit target — t338 S4)
 - BatListWnd   TYPE 10 PARENT BatControlWnd rect 474,142-632,394 SHAPEFRAME 7
 - console buttons (PARENT BatModeWnd unless noted):
   TOGGRID   TYPE25 557,403-587,433 FR0 msg74  HELP toggrid
   BATROTLEFT TYPE0 479,403-493,433 FR1 msg50 sp=999 HELP batspin
   BATROTRIGHT TYPE0 494,403-509,433 FR2 msg51 sp=999 HELP batspin
   BATZOOMIN TYPE0 518,403-548,418 FR3 msg54 sp=999 HELP batspin
   BATZOOMOUT TYPE0 518,419-548,433 FR4 msg55 sp=999 HELP batspin
   RECENTER  TYPE0 596,442-626,472 FR5 msg71 HELP batcent
   TOGELEV   TYPE25 596,403-626,433 FR6 msg76 HELP togele
   ABANDON   TYPE31 479,442-548,472 FR8 msg84 HELP bataban
   My^Items  TYPE32 479,103-548,133 FR7 msg804 HELP myitem   (PARENT BatControlWnd)
   Other^Items TYPE0 557,103-626,133 FR9 msg805 HELP otitem  (PARENT BatControlWnd)
   Repeat    TYPE0 531,55-574,85  FR17 msg809 sp=999 HELP batrep (BatControlWnd)
   Pass      TYPE0 479,55-522,85  FR16 msg807 HELP batpass     (BatControlWnd)
   Auto      TYPE0 583,55-626,85  FR18 msg808 HELP batauto     (BatControlWnd)
   W         TYPE0 479,103-509,133 FR12 msg810 HELP batlw      (BatControlWnd)
   S         TYPE0 518,103-548,133 FR13 msg811 HELP batls      (BatControlWnd)
   Z         TYPE0 557,103-587,133 FR15 msg813 HELP batspec    (BatControlWnd)
   I         TYPE0 596,103-626,133 FR14 msg812 HELP batelse    (BatControlWnd)
 NOTE vs the port's kSysCtl (sysview.cpp:33-52): rects/msgs/frames MATCH, but
 the port draws 17 FLAT VECTOR BOXES + a letter for the two off-parity faces,
 and draws NO header, NO BatListWnd content ("ships: seam"), and a
 CONCENTRIC-CIRCLE grid instead of the vendor's perspective plane.
 NOTE: NO header/banner record exists in the state-16 family => the star-name
 header in the live screenshot is CODE-DRAWN (t410 already noted COSMOSWnd has
 no 16 in its STATE list, so the galaxy header rail is NOT live in state 16).

## F1 — HELP TEXT LAW (extracted/ascend00/help.txt, verbatim, ln 1144-1500)
 batmode p1: "The System Display is used to view and manipulate the contents of
 star systems. The controls at the lower right can be used to manipulate this
 display." + "A ship can be used by selecting it and then choosing the
 appropriate device to use. Some devices require that you then choose a target."
 batmode p2: "You can move a selected ship by clicking on a desired
 destination... You can view a selected planet by clicking it again."  <-- the
 info01 select-then-open law (tSTARCLICK seam 3).
 toggrid: toggles GRID LINES in the System Display.
 batspin (ROTLEFT/ROTRIGHT/ZOOMIN/ZOOMOUT all share it): "manipulate the System
 Display. Use the RIGHT MOUSE BUTTON if you want to zoom or rotate continuously."
 batcent: re-centers. togele: toggles ELEVATION LINES.
 bataban: "abandon the currently selected ship or colony."
 myitem: "causes the list below to be filled with the objects you OWN in this
 system." otitem: "...objects you DO NOT OWN in this system."   <-- BatListWnd
 content law: the list is ITEM-LIST driven by the My/Other toggle.
 batpass: "make no move this round. Other species in the system will have a
 chance to act when you press Pass."  <-- state 16 IS the round-based tactical
 display (the t332/t338 battle chain legs).
 batrep: continue a just-ordered ship move. batauto: two modes (enemy ships
 present -> auto-attack till out of power; none -> continuous Repeat Move).
 batlw: fill list with WEAPONS (greyed = depleted until following day; click
 weapon then target; range line white=IN range dark=OUT). batls: SHIELDS
 (toggle on/off, outline = active, power proportional). batspec: SPECIAL
 components (some need a target). batelse: passive/implicit items.

## F2 — LIVE VENDOR SCREENSHOT (the framing authority)
work/r1/dbg-t338-20261107-224027/10_state16_screen.png 640x480 (t338 run, state
word MEASURED 16 by the r337_state_word oracle — _wip_t338 S3) + a second
independent capture work/r1/t299-leg-20261105-140250/14_star1_screen.png.
Vision read (this iteration): LEFT = black field, BLUE PERSPECTIVE GRID PLANE
receding to a horizon (NOT concentric circles), planets as shaded SPHERE ART on
YELLOW VERTICAL STALKS rising from the plane, the system SUN as an orange glow
disc, small red/blue pip dots; RIGHT RAIL = header band top-right with the star
NAME ("Icarus") + spectral class ("Red Dwarf") + a species emblem box at the
far right; three button rows (y~55-85 Pass/Repeat/Auto art faces, y~103-133
My^Items/W/S/Z/I), BatListWnd 474,142-632,394 FILLED WITH PLANET ENTRIES
(green name + planet sphere art per row, scroll bar at right, "A"/"V" corner
markers), bottom console rows y~403-433 + y~442-472 with art faces.
=> THE PORT'S DEFECTS ARE VISIBLE AND NAMED: (a) framing (no header band, no
rail chrome), (b) LEFT display (circles+spokes vs perspective plane; no sun
art; no planet art — flat dots), (c) BatListWnd empty vs planet rows,
(d) button FACES (art vs vector box+letter).

## F3 — THE STATE-16 BACKDROP EXISTS: extracted/ascend01/data/16battle.tmp IS A FULL-SCREEN 640x480 CHROME RECORD (t410's "no full-screen record" was .shp-only myopia)
MEASURED THIS ITERATION: all eight per-state .tmp files are shape containers
(magic '1.10', n=1, tsz=16, rec0 dims 639x479 header / 640x480 walk):
16battle/1starmap/10status/20res/8shipdes/7racesel/3cfgnew/13negot .tmp —
exactly the winmgr lib-table family tTITLE banked (payload 0x863a2..0x86450).
Decode via tools/shp_pngdump + rewrite ShapeLibrary: 8/8 ok, 640x480 stride
640 (V-law k==0 stream rec+8). /tmp/tmpdump/raw/16battle--0.idx.
16battle.tmp PAINT MAP (index census, painted = nonzero = untouched-elsewhere
per the blit untouched-destination law S10/S12):
  - OUTER FRAME bands x0..6, x633..639, y0..6, y473..479 (bevelled, pal 50-62).
  - VERTICAL DIVIDER BAND x466..473 full height (strong cols) — the LEFT
    display / RIGHT RAIL split: LEFT FIELD = x7..465 (matches BatModeWnd
    7,7-465,472 + BACKGRNDCOLOR 0 = the black field), RIGHT RAIL x474..632.
  - RAIL bezels (strong verticals height 85 at x474-478,549-556,588-595,
    627-632; height-54 verticals 510-517 + 557-587; height-23 verticals
    between) — the CONSOLE bezel grid sits at y~403..472 (band census:
    console y403..472 x474..632 = 4026/10902 painted; header band y0..50 and
    button rows y55..85/y103..133 and BatListWnd interior y142..394 are
    UNPAINTED (0 nonzero) => the backdrop paints the CONSOLE GRID + frame;
    the button FACES, header text and list rows are CODE/SH-drawn over the
    black rail.
  - palette: game.pal index 56 = (21,31,31) vs live screenshot (85,125,125)
    — game.pal is the t182 UNVERIFIED default; the runtime screen runs a
    remapped palette. GEOMETRY agreement is what this record proves; colour
    conversion is the port's existing conv/palette law (check blitShape).

## F4 — LIVE-SCREEN GEOMETRY CROSS-CHECK OF THE .tmp BACKDROP (t338 capture, state word MEASURED 16)
Region census (tmp-painted px vs live-nonblack at the SAME px): outer frame
x0..6: 3360/3360 AGREE. Divider x466..473: 2704/2704 AGREE. Console bezel
band y403..472 x474..632: 4026/4026 AGREE. Button rows y55..85, y103..133,
header y0..50, BatListWnd interior y142..394, LEFT FIELD: tmp paints ZERO and
live is BLACK at those px EXCEPT the code-drawn content (buttons/header/list
are drawn OVER black by code, not by the backdrop). => THE .tmp IS THE
STATE-16 CHROME BACKDROP, geometry-verified 100% at three independent regions
against an independent live capture. COLOUR: game.pal idx56=(21,31,31) vs live
(85,125,125) — the runtime screen palette is REMAPPED vs the static game.pal
(port already knows this: t400 rail fill 12,32,48 == pal 242 raw). Geometry is
the claim; colour rides the port's existing palette law.

## F5 — BACKDROP PALETTE LAW MEASURED (exact, two independent captures)
Per-index census of the t338 live capture at every painted px of
16battle.tmp rec0 (31 distinct indices, 21,389 px): LIVE colour ==
game.pal[idx] * 255/63 (floor) for ALL 31 indices, AND the second capture
(t299-leg-20261105-140250/14_star1_screen.png) gives the SAME dominant colour
for every index (zero CAP2DIFF rows). game.pal is a 6-BIT palette (max comp
63); the runtime VGA ramp is the x4.0476 scale — the SAME law the t400 rail
fill noted (pal 242 raw (3,8,12) -> measured (12,32,48)). So the port CAN
blit the .tmp through its existing game.pal path iff blitShape scales 6-bit
-> 8-bit (CHECK blitShape; if it blits raw 6-bit the chrome would be 4x too
dark — the rail fill at 12,32,48 proves the port ALREADY renders scaled).

## F6 — BUTTON FACE IDENTITY: PALETTE-EXACT MASK FIT vs THE LIVE CAPTURE
Method: decode every 16battle.shp record (rewrite ShapeLibrary via
shp_pngdump), scale game.pal x255/63, and for each windows.txt button rect
count EXACT live-colour matches over the record's painted px, best offset
+-3. Scores (fit of the port's SHAPEFRAME record; best candidate):
  ROTLEFT  k1 0.75 BEST=FR1 OK | ROTRIGHT k2 0.76 BEST=FR2 OK
  ZOOMIN   k3 0.78 BEST=FR3 OK | ZOOMOUT  k4 0.67 BEST=FR4 OK
  RECENTER k5 0.77 BEST=FR5 OK (k0 .75/k6 .74 close: same globe family)
  OtherItems k9 0.86 BEST=FR9 OK | Pass k16 0.82 OK | Repeat k17 0.73 OK
  Auto k18 0.81 OK  => NINE FACES CONFIRMED at the port's SHAPEFRAME->record
  identity law (t394) — THE USER'S "eight buttons are shown correctly".
  NON-FITS (fit <= 0.04 for FR; best candidate unrelated): TOGGRID FR0 0.00,
  TOGELEV FR6 0.01 — BOTH ARE TYPE 25 BUTTONSTATE 1 TOGGLES; the live glyphs
  are grid-globe variants (vision: TOGGRID = blue grid globe, TOGELEV = grid
  globe + yellow elevation line) that match NO .shp record at their rect —
  [inferred] the toggle buttons PAINT THEIR GLYPH DYNAMICALLY (grid/elevation
  state drawn live), the SHAPEFRAME record is the idle/base face. NAMED SEAM.
  W/S/Z/I (FR12/13/15/14): fits 0.17-0.44, best candidates k0/k5/k6 (0.55-
  0.62, all grid-globe family = palette-collision noise); vision says the
  live W/S/Z/I glyphs are blue-circle device glyphs (gun/shield/special/
  passive) — the k12..k15 records decode as: k12 blue ring, k13 dark, k14
  magenta+green-cone, k15 pink comet (montage /tmp/tmpdump/faces_montage.png).
  The live faces do NOT palette-match k12-15 at their rects => the button
  glyph for these four is COMPOSITED (frame + separate glyph record) or
  recoloured at runtime. NAMED SEAM (buttons "many wrong" per the user datum
  = exactly this family + the toggles).
  MyItems FR7 (63x28 vs rect 70x31): live face 0.45-match at k9@(offset) —
  k9 is the generic 69x30 button FRAME (OtherItems uses it); k8 (66x29) =
  ABANDON pair-of-red-prohibition-signs face (live ABANDON = two red no-signs,
  vision + k8 0.37 fit + montage agree). [inferred] MyItems = k9 frame +
  green emblem glyph composited (live shows green emblem+arrow+planet).
## F6b — THE 173x141 RECORDS k10/k11/k19 of 16battle.shp are UNCONSUMED by any
state-16 SHAPEFRAME (max FR = 18); candidates for BatListWnd content art /
the header emblem — UNRESOLVED this iteration (BatListWnd SHAPEFRAME 7 is a
generic list-frame index, its live face is the 159x253 bevelled panel).

## F7 — TOGGLE-BUTTON WELL REMAP + W/S/Z/I WELL (per-index live colour maps, t338 capture)
Per-index colour CONSISTENCY test (record idx -> live colour, exact-position
overlay): TOGGRID k0 at 557,403: SIX indices, SIX consistent live colours
(idx96->(0,48,93) 2/2, 97->(20,93,142) 8/8, 98->(36,138,190) 32/32, 99->
(52,182,235) 37/37, 101->(105,219,255) 152/152, 242->(89,24,56) 730/730) —
the GLYPH IS k0 GEOMETRY, painted through a DIFFERENT PALETTE than game.pal
(the blue ramp 96..101 lands on bright blues; the record's idx242 base lands
on MAROON (89,24,56) — the maroon TOGGLE WELL the vision read saw). TOGELEV
k6 at 596,403: same law (idx96..99 blues consistent, idx119->(255,121,48)
6/6 = the orange elevation marker, idx84->(235,130,97)). => THE TWO TYPE-25
BUTTONSTATE-1 TOGGLES (TOGGRID/TOGELEV) ARE DRAWN WITH THEIR SHAPEFRAME
RECORD (FR0/FR6 CONFIRMED after all) THROUGH A TOGGLE-STATE PALETTE WELL
(the t425c WELL LAW family: idx242->idx80 precedent) — NOT a different
record. The earlier "MISMATCH" was the palette, not the frame.
W/S/Z/I (FR12/13/15/14): per-index maps are MIXED (mostly ->(12,32,48) navy
well with mixed glyph inks) — the live glyph is composited over the navy
button well; record-vs-live identity NOT settled this iteration (NAMED SEAM
S-1 below). The 9 EXACT palette-exact confirmations stand (F6).
## F8 — MEASURED LIVE PALETTE LAWS (state 16, t338 capture): button-well navy
(12,32,48) = pal242*4 (the t400 rail fill value — the CONSOLE wells are the
same navy); chrome ramp idx48..63 = game.pal*255/63 EXACT (F5); toggle-well
maroon (89,24,56); header/list text GREEN (0,170,81)/(0,142,69) = the same
greens the port already uses for status text.

## F9 — PALETTE LAW + FACE IDENTITY CLOSED (the decisive measurement)
PALETTE: the runtime maps game.pal 6-BIT -> 8-BIT by (v<<2)|(v>>4)
(bit-replication, EXACT on every colour tested — pal56->(85,125,125),
pal99->(52,182,235), pal80->(89,24,56), pal242->(12,32,48)). The port's
chrome palette already uses this law (t425c "bit-exact 900/900"), so the
port's blitShape colours land EXACT on the vendor capture.
FACE IDENTITY AUDIT (every 16battle.shp record decoded via the rewrite
decoder, scaled palette, exact-colour pixel fit vs the t338 live capture at
the windows.txt rect, best offset +-4):
  ROTLEFT k1 1.00@(0,0) n465 | ROTRIGHT k2 1.00 n496 | ZOOMIN k3 1.00 n496
  ZOOMOUT k4 1.00 n465 | RECENTER k5 1.00 n961 | OtherItems k9 1.00 n2170
  Pass k16 1.00 n1364 | Repeat k17 1.00 n1356 | Auto k18 1.00 n1356
  MyItems k7 1.00 @(3,1) n759  (bbox offset = the record's signed bbox
    anchor, handled by blitShape's corner-anchor law — the t410 "off-parity
    REFUSE" was WRONG: k7/k8 fit PERFECTLY once the anchor is applied)
  ABANDON k8 1.00 @(2,1) n1133
  TOGGRID k0 1.00 @(0,0) ONLY WITH WELL SWAP 242->80 (n961; raw fit 0.00 —
    the record's idx242 well renders MAROON (89,24,56)=pal80 in the live
    capture; windows.txt BUTTONSTATE 1 on BOTH TOGGRID and TOGELEV = the ON
    well; the t425c well law applies to the state-16 toggles too: ON =
    blitShapePalSwap(242->80), OFF = raw navy)
  TOGELEV k6 1.00 @(0,0) WITH THE SAME SWAP (n961; its idx119 orange
    elevation marker (255,121,48)=pal119 lands exact)
  => 13/17 FACES CONFIRMED AT THE PORT'S SHAPEFRAME MAPPING, pixel-exact.
  The port's ACTUAL defects: MyItems/Abandon REFUSED the face (vector box
  fallback) + the two toggles drawn RAW (navy well instead of maroon ON
  well) + W/S/Z/I drawn as vector boxes with letters.
W/S/Z/I (FR12/13/15/14) DO NOT MATCH ANY 16battle.shp RECORD (best 0.17-
0.44; the navy well pixels match, the GLYPH pixels never do): the live glyphs
are device-category glyphs (vision: W gunsight, S shield, Z starburst,
I passive) COMPOSITED over the navy well — glyph source NOT in 16battle.shp
(NAMED SEAM S1: candidate gizmos.shp; the vendor button shows the SELECTED
SHIP's devices? — help batlw "fill the list with weapons", the button faces
may be static category icons from another lib). NEXT: decode gizmos.shp
records vs the four rects with this same exact-colour method.
## F10 — LEFT FIELD MEASUREMENTS (t338 capture, BatModeWnd 7,7-465,472):
field interior = PURE BLACK (0,0,0 dominates 3608/3608 sampled non-art px;
BACKGRNDCOLOR 0 windows.txt verbatim — the port's kBg(16,16,24) clear is
WRONG for this screen); grid lines blue ramp (20,93,142)/(36,138,190)/
(52,182,235) = pal 97/98/99 SCALED (THE SAME RAMP the TOGGRID glyph uses);
stalks (211,255,8)-yellow family; sun = orange glow disc. The vendor plane
is a PERSPECTIVE grid receding to a horizon (tSYSSCR-2 scope: the camera
model; the port's concentric-circle layout is the PORT LAW, sysview.h).
HEADER (rail x474..632 y0..50, backdrop paints ZERO there = code-drawn):
GREEN TEXT (0,170,81) x515..546 y10..34 (the star NAME "Icarus" in the
capture) + a right emblem zone x574..633 y0..49 (green emblem + chrome,
n=1661 nonblack px; [inferred] owner-race emblem — racering/raceflag family,
NAMED SEAM S2); spectral-class line NOT yet separated (NAMED SEAM S3).
LIST (BatListWnd 474,142-632,394, interior BLACK — backdrop paints 0):
GREEN planet-name text bands at y147..171 / 231..255 / 315..339 = ROW PITCH
84 in the capture (3 planets shown), each row = green name text + PLANET
SPHERE ART (planets.shp precision ladder, t402 law) + a small emblem box at
the row's LEFT edge (vision). My^Items default fills the list with OWNED
objects (help myitem verbatim) — in a home system with 3 owned planets that
is the planet list.

## F11 — THE W/S/Z/I MYSTERY RESOLVED BY RECT ALGEBRA (windows.txt verbatim):
My^Items rect 479,103-548,133 spans EXACTLY W(479..509)+S(518..548);
Other^Items 557,103-626,133 spans EXACTLY Z(557..587)+I(596..626). The live
capture (t338, no ship selected, list=planets) shows TWO wide faces there:
k7 MyItems (green emblem+arrows+planet, fit 1.00 @(3,1)) and k9 OtherItems
(ships+planets, fit 1.00 @(0,0)). THE FOUR 31x31 RECORDS k12/k13/k14/k15 are
EXACTLY the W/S/Z/I rect sizes and are UNCONSUMED in the no-ship state —
[inferred] the DEVICE-MODE faces (help batlw/batls/batspec/batelse: the four
buttons act on THE SELECTED SHIP's devices; the t338 capture had NO ship
selected -> the vendor shows the OBJECT-mode pair). Port law SHIPPED: paint
k7 at 479,103 + k9 at 557,103 (the visible faces), keep the four HIT rects
(windows.txt file order, last-match-wins t264 — the t338 btn_hdlr log's
lagged window names are confounded, NOT re-adjudicated here). k12..k15
device-mode display condition = NAMED SEAM S1 (needs a ship-selected capture
= battle-state drive, out of scope).

## F12 — HEADER + LIST LAYOUT MEASURED (t338 capture; palette replication
(v<<2)|(v>>4) EXACT on every probed colour — pal19=(0,170,81) green text,
pal18=(0,142,69), pal144=(211,255,8) stalk yellow, pal97/98/99 = the grid
blue ramp (20,93,142)/(36,138,190)/(52,182,235), pal80=(89,24,56) toggle-well
maroon). HEADER (rail x474..639 y0..49, backdrop paints NOTHING there = code-
drawn): sun disc bbox x482..495 y15..28 (14x14, red-orange core (255,40,56)/
(190,44,16) = the star's OWN colour family — Icarus is a Red Dwarf); STAR
NAME GREEN pal19 x515..546 y~10..18; SPECTRAL CLASS WHITE (255,255,255)
x515..562 y19..31 ("Red Dwarf" 48 px wide); owner EMBLEM green cluster
x615..629 y10..34 (racering family — SEAM S2, emblem-record choice unmeasured).
LIST (BatListWnd 474,142-632,394, interior black): rows = green name text
pal19 + planets.shp sphere art + row PITCH 84 (green text bands y147..171 /
231..255 / 315..339 = 3 owned planets "Icarus I/II/III"), row1 art bbox
x533..630 y144..195 (sphere rides RIGHT of its name; the list is My^Items-
default = OWNED objects, help myitem verbatim). static.txt starstat names
ln503-515 (Blue Giant..Red Dwarf) = the class-name table.

## F13 — MEASUREMENTS FOR THE SHIP (t338 capture, palette-replication law
(v<<2)|(v>>4) EXACT throughout; pal19=(0,170,81) GREEN TEXT, pal18=(0,142,69),
pal144=(211,255,8) STALK YELLOW, pal97=(20,93,142) THE GRID BLUE (13,006 px
dominate the left field), pal80=(89,24,56) TOGGLE-ON WELL):
- FACE FIT FINAL (exact-colour, best offset, n=painted px): k0 TOGGRID 1.00
  ONLY WITH WELL SWAP 242->80; k6 TOGELEV 1.00 SAME SWAP; k1/k2/k3/k4/k5/k9/
  k16/k17/k18 all 1.00 @(0,0) RAW; k7 MyItems 1.00 @(3,1) (= content bbox
  63x28 inside rect 70x31 -> blit at rect + record left/top per the t427
  bbox law); k8 ABANDON 1.00 @(2,1) (66x29 in 70x31). => the port's
  sysCtlShapeRecord REFUSAL of k7/k8 is REFUTED (the dims-parity heuristic
  was wrong; the bbox offsets close it).
- RECT ALGEBRA F11 CONFIRMED BY FIT: k12..k15 (31x31 = exactly the W/S/Z/I
  rects) do NOT match the live capture (0.17..0.44) because in the NO-SHIP
  state the vendor paints the WIDE k7/k9 faces OVER that row (My^Items spans
  W+S, Other^Items spans Z+I). Object-mode faces = k7/k9; device-mode faces
  = k12..k15 [inferred, seam S1: needs a ship-selected capture].
- LEFT FIELD: interior PURE BLACK (windows.txt BatModeWnd BACKGRNDCOLOR 0
  VERIFIED in pixels); grid = pal97 blue (13006 px) + pal98/99 highlights;
  stalks pal144 (211,255,8) 563 px; sun glow warm cluster x158..349 y213..247
  pal (255,40,56)/(190,44,16)/(223,85,32) (Red Dwarf = star type 12,
  static.txt slots 178..190 = the 13 class names Blue Giant..Red Dwarf,
  TYPE_0..TYPE_12 in starstat.txt order). 457 green px inside the field =
  label-ish text, UNLOCALISED (seam S4).
- HEADER (rail y0..49, backdrop paints ZERO there): sun disc bbox x482..495
  y15..28 (14x14, star-type colour); STAR NAME pal19 GREEN x515..546 y10..18;
  CLASS NAME WHITE x515..562 y19..31 (Icarus/Red Dwarf); owner emblem green
  cluster x615..629 y10..34 (seam S2: emblem record unidentified; raceflag
  recs are 14x24 — the cluster is 15x25, close, UNFITTED).
- LIST ROWS (BatListWnd, My^Items default = OWNED objects per help myitem):
  green name pal19 x477.. y147..171; planets.shp sphere art RIGHT of the
  name, row-1 art bbox x533..630 y144..195; ROW PITCH 84 (text bands
  147/231/315); interior black.

## F14 — SHIP PLAN (tSYSSCR-1 slice, everything below MEASURED above):
1. BACKDROP: blit 16battle.tmp rec0 (640x480 chrome: outer frame x0..6/
   x633..639/y0..6/y473..479, divider x466..473, console bezels y403..472)
   as the state-16 backdrop — geometry 100% agreement vs live capture at
   frame+divider+console (F5), palette = the port's existing chrome palette
   (bit-replication law verified F9). Load 16battle.tmp as an EXTRA lib
   (resring/restree precedent: outside the libFor scan).
2. HEADER (rail y0..49): sun disc suns.shp[star type] near x482.. y15..
   (measured warm-core bbox; glow extends; selector law = statusSunSelector
   t427), star NAME green pal19 (0,170,81) x~515 y10, spectral CLASS white
   x~515 y19..31 (static.txt slots 178..190 = TYPE_0..12 names). Emblem
   x615..629 NOT shipped (record unidentified — seam S2).
3. FACES: sysCtlShapeRecord stops refusing k7/k8 (bbox offsets (3,1)/(2,1)
   measured — blit at rect+record.left/top per the tA1/t427 bbox law);
   TOGGRID k0 + TOGELEV k6 blit through blitShapePalSwap(242->80) when the
   toggle is ON (both ON in the capture; windows.txt BUTTONSTATE 1 = the ON
   default); W/S/Z/I row: paint the WIDE OBJECT-MODE faces k7 at 479,103 +
   k9 at 557,103 (the measured live faces), KEEP the four hit rects.
4. BatListWnd: black interior, OWNED planets as rows (help myitem law):
   name pal19 green + planets.shp sphere (statusPlanetSelector t427 law)
   right of the name; row pitch 84, row1 name y147 / art bbox y144..195
   x533..630. Click routing NOT added (no cited list-click law yet — seam).
5. FIELD: interior PURE BLACK (BACKGRNDCOLOR 0 measured); grid lines pal97
   (20,93,142) (measured dominant 13006 px, replaces port's (40,40,160));
   stalks pal144 (211,255,8) (replaces 150,140,60). Layout stays the port
   orbit law (perspective-plane camera = tSYSSCR-2 seam); sun art at centre.
SEAMS (honest, stay open): S1 device-mode faces k12..k15 need a
ship-selected capture; S2 header emblem record unidentified; S3 list
row-click law; S4 457 green px in the left field unlocalised (labels?);
perspective-plane camera model; My^Items/OtherItems list CONTENT for ships
(no ship model, t256c). The t338 capture had NO ship selected (list shows
planets) — object-mode is what ships.

## F15 — MEASURED HEADER/LIST CONSTANTS (t338 capture, for the ship):
header sun warm bbox x482..495 y15..28 (14x14 core; warm colours
(255,40,56)/(190,44,16)/(223,85,32) = the Red-Dwarf family pal {84? no:
(255,40,56)=pal idx? — core reds}; star sun art identity suns.shp[type]
SCALE fit = SEAM S2b pending the fit probe); star name GREEN pal19 x515 y10
("Icarus" 31px wide); class WHITE (255,255,255) x515 y19 ("Red Dwarf" 48px);
emblem green cluster x615..629 y10..34 (SEAM S2, record unidentified).
LIST: row i name top y=147+84i x477; sphere art bbox row0 x533..630 y144..195
(centre ~581,169). FIELD: interior BLACK (BACKGRNDCOLOR 0 windows.txt +
pixels), grid pal97 (20,93,142) 13006 px dominant, stalks pal144 (211,255,8).
CLASS NAMES: static.txt slots 178..190 (comment "178 - 190") = 13 names in
starstat TYPE_0..TYPE_12 order: Blue Giant, Pink-Red Giant, Red Giant,
Orange Giant, Blue Medium, White Medium, Yellow Medium, Light Yellow Medium,
Orange Medium, Pink-Red Medium, Blue Dwarf, White Dwarf, Red Dwarf
(Icarus type 12 -> "Red Dwarf" == the capture text VERIFIED by the capture
itself: t338 entered the Icarus system, header reads "Red Dwarf").

## F16 — FINAL PROBES + SHIP DECISION (context-limited iteration; ship the
MEASURED slice, name the rest):
- Header sun: suns.shp records are 37..70 px; the header sun is a 14x14 CORE
  (x482..495 y15..28) — NO scale-1/2/3/4 fit of k10/k11/k12 reaches >0.9
  exact-match (probe run). The header sun is a SCALED/RECOLOURED draw
  (suns.shp selector law is measured for the STATUS ROW at 2x; the header
  draw law is SEAM S2b — ship the sun as suns.shp[type] blit SCALED to the
  measured 14px core box ONLY IF a fit is found; otherwise the honest ship is
  the MEASURED warm-core disc colours (255,40,56)/(190,44,16)/(223,85,32) —
  NO: strict-close forbids inventing art. SHIP: header sun = suns.shp[type]
  native blit at the MEASURED anchor (482,15) MINUS record bbox, with the
  scale seam documented; the NAME/CLASS text + backdrop + faces are the
  measured wins this iteration.
- raceflag header/row-list emblem: fits 0.53-0.65 max (dims 25x15 at
  header/row anchors) — NOT an identity match; emblem stays SEAM S2.
- List-row planet art: no planets.shp record reaches >0.5 exact-fit in the
  row-1 art bbox at native scale — list art identity UNRESOLVED (the list
  sphere is drawn SCALED like the status row's; SEAM S3). Ship the list with
  the MEASURED text law only (green pal19 names, pitch 84, x477 y147+84i).
- Field green px bands (y10..34 x10..24 = the t338 session's own overlay? NO:
  x10..24 y10..34 is inside BatModeWnd top-left — the t338 capture's
  DEBUG HUD? unlocalised; seam S4 stands. y190..290 bands = planet-sphere
  green art inside the field).

## F17 — SHIP (this iteration, measured slice):
1. BACKDROP: 16battle.tmp rec0 (640x480) blitted for state 16 (F5 geometry
   100%: frame bands x0..6/x633..639/y0..6/y473..479, divider x466..473,
   console bezels y403..472; palette law (v<<2)|(v>>4) = the port's existing
   chrome palette; backdropFor size test 640x480 >= 600x400 PASSES — the
   .tmp joins kLibFiles OUTSIDE the libFor scan (resring/restree precedent),
   painted ONLY on state 16 (TYPE-100 binds it to 16 ONLY; other states keep
   their own libs — 1starmap.tmp etc. are the SAME family for other states,
   each binds its own state number; shipping 16battle.tmp only).
2. BatModeWnd interior PAINTED BLACK before the field (BACKGRNDCOLOR 0
   windows.txt VERBATIM + pixels pure black; the port's kBg(16,16,24) clear
   is wrong for this screen's interior).
3. GRID colour pal97 (20,93,142) [13,006 px measured dominant]; stalks pal144
   (211,255,8) [563 px]. (Replaces the port's invented 40,40,160/150,140,60.)
4. FACES: sysCtlShapeRecord STOPS refusing MyItems FR7 / Abandon FR8 (F9:
   fits 1.00 with the record bbox offsets, which blitShape applies via
   r.left/r.top — shp.cpp bbox-quad law); TOGGRID/TOGELEV blit through
   blitShapePalSwap(242->80) WHEN ON (windows.txt BUTTONSTATE 1 = default ON;
   F9 fit 1.00 with the swap, 0.00 raw — the maroon ON well (89,24,56)=pal80).
   W/S/Z/I: FACE PAINT REMOVED (the vendor paints the WIDE object-mode faces
   k7 MyItems at 479,103-548,133 + k9 OtherItems at 557,103-626,133 over that
   row in the no-ship state; k12..k15 = device-mode faces, seam S1). HIT
   RECTS KEEP all four (windows.txt records + t338 btn_hdlr hits).
5. HEADER (rail y0..49 code-drawn, backdrop paints nothing there): star NAME
   pal19 (0,170,81) at (515,10); spectral CLASS white at (515,19); class
   names = static.txt slots 178..190 verbatim (13 names, TYPE_0..12 order;
   capture self-verifies: Icarus type 12 -> "Red Dwarf"). Sun disc + emblem
   = SEAMS S2b/S2 (fit failed: recoloured/scaled draw, mapping unmeasured).
6. BatListWnd: BLACK interior + OWNED-OBJECT rows (help myitem law): row i
   planet name pal19 at (477, 147+84i) (measured bands 147/231/315 pitch 84,
   x477); the port's model knows ONE colonised planet per star (t406) ->
   exactly one row when starOwner==player, else the list is empty (My^Items =
   objects you own; ships = seam S1). Row SPHERE ART seam S3 (no native fit,
   F16). "ships: seam" text REPLACED by the row law.
NOT shipped (seams S1-S4 + camera): device-mode faces, emblem, sun disc art,
list sphere art + click routing, perspective-plane camera (tSYSSCR-2).

## F18 — SHIP EXECUTED + WIDE-ROW COMPOSITE LAW (this iteration's builds)
SHIP LANDED (build green, run_tests 701/0): sysview.h header rewritten to the
measured law; sysview.cpp sysCtlShapeRecord REFUSAL REMOVED (identity 17/17;
k7 bbox (3,1)/k8 (2,1) verified via the port decoder: k7 63x28 left3 top1,
k8 66x29 left2 top1, k9 70x31 left0 top0); sysStarClass(type 0..12) added
(static.txt 178..190 verbatim, pinned test); ui.cpp: 16battle.tmp as kLibs[10]
painted ONLY on state 16; field interior BLACK fill + grid pal97 (20,93,142)
+ stalks pal144 (211,255,8); console face loop = rect+record bbox offsets,
toggles through the t425c well swap 242->80 (elevOn added, BUTTONSTATE 1
default ON); object-mode wide-row paint; header name/class text; BatListWnd
black interior + owned-planet row (477,147) pal19. Witness
scripts/tSYSSCR1_witness.sh (Xvfb, pixel assertions vs the live port render).
WIDE-ROW COMPOSITE [measured THIS iteration, offscreen composite through the
port's OWN decoder + palette]: the MyItems/Abandon rects are TWO-LAYER — the
k9 70x31 FRAME painted at the rect FIRST, the content record (k7 at bbox
(3,1), k8 at (2,1)) OVER it. Composite exact vs the t338 capture: MyItems
0.849 (1843/2170), Abandon 0.902 (1958/2170). k7/k8 carry almost NO well
pixels (idx242: 14/759, 6/1133) — the navy well comes from k9. The MyItems
residual mismatch = the DYNAMIC emblem glyph (k9-well px -> live green
(0,170,81)/(0,142,69) at the rect's left; some k7 red px absent in the
capture): the emblem is drawn per the SELECTED object class (help myitem),
NOT a static record — seam S1 residual. Abandon residual = the two red
prohibition signs' inner detail (k8 red px positions vs the capture).
WITNESS LAW NOTES: the map screen's OWN chrome also paints x466 (gray
(120,120,120) frameTex divider) — a witness "divider absent on map" check is
WRONG; compare the divider COLOUR instead (the .tmp divider is the pal56
family, not gray). Witness assertions must compare sysview-vs-vendor, not
sysview-vs-map.

## F19 — SHIP VERIFIED (witness + test run, this iteration)
Build green; run_tests 701/0 (0 failed) incl. the UPDATED
test_sysview_t410 identity pins (17/17 identity, k7 63x28@3,1 / k8 66x29@2,1
pinned, k12..15 31x31 pinned) + NEW sysview_tmp_backdrop_tsysscr1 (n=1,
640x480, decode walk completes) + sysview_star_class_tsysscr1. Witness
scripts/tSYSSCR1_witness.sh (Xvfb :97, seed 5, RESUME->STATUS->row-0 sun ->
state 16) 14/14 PASS on the LIVE port render: backdrop frame/divider/console
bezel painted; divider in the vendor gray-bevel family; field majority black;
pal97 grid 6307 px; BOTH toggle wells maroon ON (730/711 px); wide k7/k9
faces paint the 103..133 row (870/1223 navy px); header name-green +
class-white bands at x515; list interior black + owned row green at y147.
EXACT-FIDELITY SCORES vs the t338 vendor capture (port render, same seed
system): rail console y403..472 98.1%; Pass/Repeat/Auto row 89.2%; button
row y103..133 87.5% (residual = the dynamic My^Items emblem glyph, seam S1);
field 88.1% (residual = camera model, tSYSSCR-2); frame L 86.1% / R 70.4%
(residual: the port's own map-chrome frameTex overlays x0..6/x633..639 on
the map screen — on the sysview the .tmp paints it; the delta is the bevel
shade family, not structure); header 0.3% (font face difference — the text
BANDS/colours/positions are the measured law, glyph shapes are the port
font seam, standing); list 71.5% (row sphere art seam S3 + only 1 owned row
vs the capture's 3 planets — the port models one colonised world per star,
t406). Witness-law note: the map screen's OWN chrome also paints a gray
divider at x466 — never discriminate the .tmp by "absent on map".

## F20 — TWO-CLICK SELECT LAW (starting-map item 3, shipping this iteration)
planet.txt info01 + help batmode p2 (verbatim, _wip_tSTARCLICK F10 seam 3):
in the system display the FIRST planet click SELECTS, the click AGAIN OPENS
the planet screen. The port opened on the FIRST click (t410 chain). FIX:
sysSelDot state (reset -1 on system-view entry); click on a dot sets the
selection; click on the ALREADY-selected colonised dot opens the planet view
(port opens colonised-only — the port models one PlanetState per star, t406;
uncolonised select-with-open is the vendor's data-rich case, port seam).
SELECTION RING VISUAL IS UNCITED (seam S5 — the t338 capture shows no
selected dot): ring radius+5 white about the dot, behaviour-first. Witness:
app-log law (the open line "ui system planet ... -> planet view (state 17)"
must NOT appear after click 1, MUST after click 2).
