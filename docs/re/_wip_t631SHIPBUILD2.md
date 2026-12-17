# t631-SHIPBUILD2-A (2026-12-17) — the shipbuilder screen's MISSING BACKDROP
# and the EMPTY-CELL DIAMOND (the user's "still just mostly wrong")

Assignment: t631-SHIPBUILD2 (user note Shipbuilder-1, comparison screenshot
scratchpad/t631-shipbuilder-screen-rewrite-vs-original.png). Sub-task A = the
panel body (backdrop + hull-grid cell rendering), the largest delta.

## F1 — THE WITNESS IS GEOMETRICALLY CALIBRATED AND THE CELL-CENTRE LAW HOLDS

Right half of the comparison PNG = the user's original game, 821 px wide for
guest 640 => scale 1.283. Measured with scripts/t631SHIPBUILD2_diamonds.py
(blue-edge component census, edge family ~(56,91,136)):

  diamond outlines at guest centres (404,165) (368,291) (153,399) (+ one
  merged with the frame line at (45,453)), each 74x37 guest px.

Those are EXACTLY the class-0 (Small hull) valid-cell centres of the
tSHIPYARD-3 F6/F7 law X=0x193+36*(L+c-row), Y=0xa6+18*(L+c+row):
class-0 mask cells = {(403,166),(367,292),(439,436),(151,400),(43,454)}.
The screenshot's readout says 'Chamachies "Small"' — hull class 0 — and the
design carries NO modules, so every class-0 cell is EMPTY. Four of the five
empty cells measure a diamond at the predicted centre (+-2 px); the fifth is
inside the backdrop's lower frame region. THE PICK/PAINT CELL LAW IS
CONFIRMED ON THE ORIGINAL AT THE PIXEL LEVEL. (EVIDENCE-ROLE: paint arms
0x4e832..0x4e928 PRESENTATION; witness is the user's own capture.)

## F2 — tSHIPYARD-4c F8-D IS REFUTED AT MEASUREMENT: EMPTY CELLS DRAW THE
## 8shipdes.shp rec0 DIAMOND, NOT NOTHING (user witness + decoded art)

tSHIPYARD-4c F8-D claimed "empty cells in design2_defenses_game.png are PURE
BLACK (hull0 cells 1,2 = 0/289 non-black px in a 17x17 patch) -> the port
draws NOTHING." TWO independent defects in that witness, both measured now:

(a) GEOMETRY BLINDNESS. The cell sprite is 74x37 (bbox (-36,-18)..(37,18));
    a 17x17 patch at the cell CENTRE cannot touch the outline, which runs
    36 px left/right and 18 px up/down of centre. The old patch sampled the
    INTERIOR only — consistent with a diamond and blind to one.

(b) PALETTE CONFUSION. design2_defenses_game.png was captured under the
    R1/dosbox palette in which the diamond colours land at (33,56,57) /
    (49,77,82) / (57,93,99) — 20-23 outline px DO exist per cell in a 40x60
    ring around (367,292) and (439,436) (measured this iteration, colour
    census of the cell region: the region is NOT pure black). The user's
    t631 screenshot uses the palette where the same indices render
    (12,32,48) fill / (68,108,160) edge — EXACTLY the colours of the
    decoded 8shipdes.shp rec0 sprite (below), 9201 exact (12,32,48) px and
    122 exact (68,108,160) px in the design panel.

THE DECoded SPRITE (this iteration, RLE walk per rewrite/src/formats/
shp.cpp walkRows, game.pal x4): 8shipdes.shp rec0 decodes CLEANLY at
W=74 H=37 consuming the span EXACTLY (427-8=419 bytes walk to the span end,
324 nonzero px at the wrong 37x18 read, 1370 at 74x37): a HOLLOW DIAMOND
OUTLINE, interior palette index for RGB(12,32,48), edge RGB(68,108,160).
The k==0 dims words are (37,18) = the R,B half of the signed bbox quad —
the port's OWN ShapeLibrary bbox-diff law (shp.cpp tA1 law, slot-N quad
dc ff ff ff ee ff ff ff 25 00 00 00 12 00 00 00 = L,T,R,B =
(-36,-18,37,18) -> 74x37) already produces the right dims. THE "loader-
synthesised runtime header, NAMED SEAM, UNPORTED" CALL WAS WRONG: the
existing port decoder decodes rec0 at 74x37 with bbox (-36,-18) directly.

WITNESS (scripts/t631SHIPBUILD2_diamonds.py + this-iteration colour census,
user screenshot scratchpad/t631-shipbuilder-screen-rewrite-vs-original.png,
right half = original, calibration 821 px / 640 guest = 1.283 fixed by the
SHIPDESSCREEN manifest rect): the user's design is hull class 0 ("Small" in
the readout) with ZERO modules, so ALL FIVE class-0 valid cells are EMPTY,
and four diamonds measure at guest centres (404,165) (368,291) (153,399)
plus the fifth (439,436) confirmed by EXACT fill-colour census (bbox
x 407.7..472.4 y 417.8..451.4, centre (440,435) +-2 px) — against the
predicted tSHIPYARD-3 F6/F7 centres (403,166) (367,292) (151,400) (439,436)
(43,454) (the fifth hides under the backdrop frame line at y473). NEGATIVE
CONTROLS: cell (367,220) (class-1-valid, class-0-INVALID) and control point
(300,250) have ZERO fill px — the diamonds appear on VALID cells only,
exactly the paint loop's mask gate. THE CELL-CENTRE LAW AND THE LEG-D BLIT
ARE BOTH CONFIRMED ON THE ORIGINAL AT PIXEL LEVEL: leg D (0x4e903, record 0,
lib [win+0x18]=8SHIPDES.SHP, merge blit 0x4e913, anchor = cell centre, bbox
added by 0x5caac) DOES blit; PRESENTATION role.

## F3 — THE STATE-8 BACKDROP: 8shipdes.tmp rec0 IS THE SCREEN CHROME (PORT
## NEVER LOADED IT — THE BIGGEST SINGLE DEFECT IN "MOSTLY WRONG")

extracted/ascend01/data/8shipdes.tmp: magic '1.10', N=1, rec0 dims 639x479
(640x480 content by the slot-N bbox law) — the SAME full-screen chrome class
as 16battle.tmp (tSYSSCR-1 precedent) and 10status.tmp. loader.md:87 lists
8shipdes.tmp among the loaded libs; datafiles.md:67 names its pool referrer
0x5a305. DECODED (same walk, /tmp/8shipdes_tmp_rec0.png): a full-screen
frame — outer border rows 0..3/473..478 cols 0..3/636..638, the
panel-divider horizontal at rows 106..110, the rail divider VERTICAL at col
480, a top-left status box (x4..307 y1..105), a top-centre viewport box, and
the 2x4 icon-pad cell grid top-right — NO drydock scene, no diamonds (the
drydock 3D view is a separate live render, named seam F5).

FRAME-LINE MATCH vs the user screenshot (teal-line projection census, scale
1.283): backdrop rows {0-3,106-110,473-478} predict img rows {1-5,137-142,
608-614}; measured shot rows {0-4,135-141,605-612}. Backdrop cols {0-3,480,
636-638} predict img cols {1-5,617,817-819}; measured {0-6,616-617,816-818}.
5/5 long lines match within +-2 img px (= +-1.5 guest px at scale). THE
SHIPDESIGN SCREEN'S FRAME IS THIS RECORD; the port today draws a vector
rect 7,114..476,472 (tPLN2-5's honest-vector stand-in, chosen when rec0's
dims words read "garbage" — the same k==0 dims misread as F2). t391's
backdrop census only inventoried .shp files ("8shipdes 9 recs max 69x30")
and t417b's decline was for 10status.tmp on state 10 — NEITHER ever decoded
8shipdes.tmp. The port's kLibs has 16battle.tmp at index 10 as the exact
precedent (STATE.md/ui.cpp:3137).

## F4 — PORT (this iteration)
1. LOAD 8shipdes.tmp (ui.cpp, next to shipdesLib) and blit rec0 at (0,0)
   whenever screen==kScreenShipDesign, BEFORE any design-screen content
   (the backdrop is the frame; content paints over it). The vector rect
   kShipDesignPanel draw is REMOVED (the backdrop's x4..480/y110..473 box
   replaces it — the vector rect was the stand-in).
2. HULL-GRID EMPTY CELLS: HullCellSprite::Empty now blits shipdesLib record
   0 at the cell centre (bbox (-36,-18) added by the blitShape anchor idiom,
   identical to the hover-frame leg). The "draws nothing" branch and its
   PURE-BLACK rationale are deleted (F2).
NOT ported this iteration (named seams): the 3D drydock ship render in the
top-centre viewport (dkshipNN / 3D vector pipeline — its own subtask), the
Proton-Shaver viewport box contents, the rail icon-pad FACE art (the
backdrop draws the pad FRAME; the faces stay the shipdesLib rec 1..7 tiles).

## F5 — WHAT THE USER SCREENSHOT SHOWS THAT THE PORT STILL LACKS (next rows)
- The top-centre 3D drydock viewport (gold hull + scaffolding) — a live 3D
  render of the designed hull (dkship%02d.SHP string 0x83740 / COSMOSWnd
  scale law t423c2 C2-F2 territory); NOT in any .tmp.
- The rail icon FACE art is already ported (gizmos.shp record == gizmo id);
  the screenshot's rail matches the port's law.
- Status strip + readout already ported (tROSTERREADOUT).

## F6 — RESIDUES NAMED (next sub-rows of t631-SHIPBUILD2)
R1 THE 3D DRYDOCK VIEWPORT (the top-centre box in the original screenshot:
    a live 3D render of the designed hull — gold hull + scaffolding + the
    'Proton Shaver' name line above it). NOT in any .tmp; lives in the
    dkship/COSMOSWnd 3D pipeline (t423c2 C2-F2 scale-from-field law
    territory). Needs its own subtask.
R2 The icon-pad FACE art: the backdrop draws the pad FRAME; the faces are
    the shipdesLib rec 1..7 tiles the port already blits. Unverified whether
    the vendor's pad also dims/greys unavailable categories — open.
R3 The bottom button row (LOAD SCHEME / SAVE SCHEME / BUILD DISH / CLEAR
    GRID / DONE visible in the screenshot's bottom band): NO windows.txt
    record names those buttons (the SHIPDESSCREEN child census tSHIPYARD-1
    F1 has exactly 8 children, none of them a bottom button) — they are
    either the state-8 frame art with code-drawn labels or a window the
    census keyed under another STATE. Next subtask must resolve it from the
    state-8 frame lib + the paint code, NOT by approximation.
