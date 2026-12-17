# t631-SHIPBUILD2-R3 (2026-12-17) — THE "BOTTOM BUTTON ROW" IS A PHANTOM:
# THE ORIGINAL HAS NO SUCH ROW, THE *REWRITE* DOES

Assignment: R3 of t631-SHIPBUILD2 — "LOAD SCHEME / SAVE SCHEME / BUILD DISH /
CLEAR GRID / DONE visible in the screenshot's bottom band; the rewrite draws
NONE of them" (as recorded in _wip_t631SHIPBUILD2.md F6 and the STATE.md NEXT
row). MEASURED THIS ITERATION: the premise is FALSE in both halves. The
original has no bottom button row on the ship-design screen, and the rewrite
is the half that draws a button-shaped band there.

## F1 — PIXEL MEASUREMENT: THE ORIGINAL'S BOTTOM BAND HAS ZERO TEXT PIXELS

scripts/t631SHIPBUILD2R3_bandcensus.py — neutral-text mask
(max-min <= 26, 70 < luma < 210) over the ORIGINAL half of
work/r1/evidence/t631-shipbuilder-screen-rewrite-vs-original.png (right half,
822 img px for 640 guest, scale 1.284375 — the same calibration F1/F3 used),
row-by-row profile of guest y 0..479. TEXT BANDS FOUND (guest y0,y1,px):
(0,3,664) (5,81,2533) (85,86,17) (88,340,22219) (344,355,209) (357,360,30)
(363,414,995) (421,431,80) (433,457,206) (459,461,21) (471,477,1203).
The assignment's band is guest y ~445-470. Measured there: y445..457 = 206 px
and y459..461 = 21 px, ALL of it the DIAMOND OUTLINE of the class-0 cell at
(43,453) (proven by scripts/t631SHIPBUILD2R3_bandbmp.py, which bitmaps guest
x5..125 y425..479: the only marks in y434..470 are the diamond's two edges,
x11..48 — the same cell F1/F2 already identified). y462..470: ZERO text px.
y471..477 is the backdrop's bottom FRAME BAND (its stipple texture trips the
neutral mask; scripts/t631SHIPBUILD2R3_bandcmp.py measures it: rows 472..478
are 640/640 non-black = a solid band, and 2464 non-black px in y436..472 are
93% the backdrop fill colour (12,32,48) = 1613 px).
CONCLUSION: there is no text, no button label, and no button chrome anywhere
in the ORIGINAL's bottom band. The F6 note ("LOAD SCHEME / SAVE SCHEME /
BUILD DISH / CLEAR GRID / DONE visible in the screenshot's bottom band")
described a band that contains only the frame texture and one diamond.

## F2 — THE REWRITE IS THE HALF THAT DRAWS A BUTTON BAND THERE

Same bandbmp pass on the LEFT half (the rewrite): guest rows 469-471, x5..125
are a SOLID light band — 80/80 px per row above the neutral-text mask,
colours (112,112,113) 467 px + (46,46,52) 498 px + (31,31,38) 467 px in
y436..472 (bandcmp). That is the rewrite's own button-strip chrome (grey,
unlabelled) sitting in exactly the band the assignment claimed the ORIGINAL
showed labelled buttons. So the delta is INVERTED: the vendor draws frame +
diamonds there; our build draws a grey bar. (EVIDENCE-ROLE: PRESENTATION both
sides; the witness is the user's own side-by-side capture.)

## F3 — WINDOWS.TXT: NO RECORD EXISTS IN THAT BAND, AND NONE WOULD BE LABELLED
## THOSE WORDS ANYWAY (census scripts/t631SHIPBUILD2R3_wincensus.py)

135 records parsed. STATE '1 8' (SHIPDESSCREEN tree) = exactly 9 records —
SHIPDESSCREEN itself (7,114..476,472) + GIZLIST + the six rail buttons
WEAPONS/HULL/DEFENSES/ENGINES/SENSORS/ENERGY/SPECIAL, all at y 7..76 or
x>=485. NONE falls in the bottom band x<480, y>430. So tSHIPYARD-1 F1's "8
children, none a bottom button" stands, and the "maybe the census keyed them
under another STATE" hypothesis is dead too: the full 135-record census shows
every bottom-band record in the file and none of them is in the ship-design
tree — SAVE/EXITTODOS are STATE '1 0' (title screen), the COSMOSWnd toggles
are STATE '3 1 7 13', BatModeWnd's are '1 16', RESWIN's are '1 20'.
Also decisive on the LABEL question: every labelled button in the vendor's
window system carries a TEXTITEM field (16 records do — 'Play^Introduction',
'Tutorial', 'New^Game', 'Alt-L', 'Species', 'Research', 'Ships', 'Planets',
'Special^Ability', 'Star^Density', ...). NONE of the nine STATE-'1 8' records
has a TEXTITEM at all: the ship-design rail buttons are SHAPEFRAME art
(frames 2..8 of 8shipdes.shp), never text labels. A five-button labelled row
on this screen has no representation in the window manifest in any form.

## F4 — THE FIVE LABEL WORDS DO NOT EXIST IN THE SHIPPED GAME (control-tested)

scripts/t631SHIPBUILD2R3_labelstrings.py — case-sensitive search of
work/ascend_restored.bin (576,643 B), work/ascend_payload.bin, game/ascend.exe
(587,475 B) for SCHEME/Scheme/scheme/DISH/Dish/CLEAR/Clear/'LOAD '/'SAVE '/
DONE/Done/Reset/ERASE/Erase: 0 HITS IN ALL THREE FILES, every pattern.
scripts/t631SHIPBUILD2R3_coblabels.py — same search over ascend00.cob
(377,589 B: 'Done' x15, 'BUILD' x1), ascend01.cob (12,385,306 B: zero),
ascend02.cob (60,787,718 B: zero), and every file under extracted/: 'Done'
x14 in help.txt (all in special-ability confirmation prose, "Done.  You have
repaired all your ships." etc.), 'Done' x1 in race03.dip, 'BUILD' x1 = the
PLBUILD window NAME. Zero 'scheme'/'clear grid'/'build dish' anywhere.
CONTROL TEST (scripts/t631SHIPBUILD2R3_control_strings.py) proves the search
is not blind: SHIPDESSCREEN hits 4x in the payload (0x83aae, 0x84aa8, 0x84afb,
0x8571b), 'gizmo' 2x (0x850e8, 0x859ba), 'load' 10x, 'save' 1x — plaintext IS
readable in the image, so 0 hits for the five labels is a true negative.
extracted/ascend00/static.txt (the vendor's own 524-line static string table)
contains NONE of scheme/clear/dish/done/reset/grid.
=> The five words are not in the shipped game in any form. They cannot be
labels the vendor draws.

## F5 — CONCLUSION: R3 IS CLOSED AS A REFUTED PREMISE, NOT IMPLEMENTED

The ship-design screen's bottom band carries NO buttons in the original —
the vendor's screen ends at the backdrop frame (8shipdes.tmp rec0 rows
473..478) and the design panel interior (SHIPDESSCREEN rect 7,114..476,472).
Nothing to port. What DOES need fixing is the mirror image: our build paints
a grey unlabelled strip at guest y469..471 inside the panel where the vendor
shows backdrop fill + the bottom diamond (F2). That is a rewrite-side
over-draw, and it is the real residue of "Shipbuilder-1 still mostly wrong"
in this band. Recorded as R3b below.
DO NOT implement the five buttons: EVIDENCE-ROLE LAW forbids filling a seam
with invented semantics — there is no TRIGGER, no PREDICATE, and no RESOLVER
for "LOAD SCHEME"/"BUILD DISH" anywhere in the vendor binary, the window
manifest, the string tables, or the user's own screenshot.

## F6 — THE REWRITE'S PHANTOM STRIP IS THE VETERAN VECTOR RECT'S BOTTOM EDGE,
## ALREADY REMOVED BY SUB-A (t631-SHIPBUILD2-A, commit 76a62e2e 2026-12-17)

scripts/t631SHIPBUILD2R3_rewritestrip.py measures the LEFT half's strip
precisely: a contiguous run of RGB(112,112,113) — the rewrite's kLane
vector-rect colour family — at img row 603 ONLY, run img x 9..609 = guest
x 7.0..474.2 at guest y ~469.5. That is EXACTLY the tPLN2-5 stand-in vector
rect 7,114..476,472 bottom edge (SDL_RenderDrawRect bottom edge = y1 = 472,
+-2 px at the 1.283 calibration; the vertical edges show in the bandbmp as
the constant 'o' column at guest x5..7). The screenshot predates sub-A
(png mtime Dec 14, sub-A commit 76a62e2e Dec 17), so it captures the OLD
build. The current ui.cpp (6732-6743) blits 8shipdes.tmp rec0 FIRST and draws
the vector rect ONLY in the `shipdesTmpLib.count() == 0` fallback; decoded
rec0 rows 465..472 are BLACK at x0..470 with the frame band at rows 473..478
(measured this iteration on /tmp/8shipdes_tmp_rec0.png: rows 465-472 = 470x
(0,0,0) across x0..479; row 473 first frame row (76,112,116)x256) — matching
the original's black interior + frame at guest rows ~471+ (F1). SO R3b IS
ALREADY RESOLVED IN CODE by sub-A; a fresh screenshot of the design screen
under the current build is the remaining witness (fold into the R1 drydock
iteration's screenshot pass — do not spend an iteration on it alone).

## F7 — R3 DISPOSITION

R3 (the "bottom button row") is CLOSED AS REFUTED, not implemented: F1+F3+F4
show the vendor has no such row in pixels, in windows.txt (135-record census,
no STATE-'1 8' record below y430, no TEXTITEM on any design-screen record), or
in any shipped string table (control-tested zero hits for SCHEME/CLEAR/DISH/
DONE-label words in ascend.exe, both payload images, all three .cob archives,
and static.txt). The screenshot's bottom band is backdrop frame + one
diamond. The rewrite-side delta that DID exist there (the grey vector-rect
bottom edge) was removed by sub-A. Per EVIDENCE-ROLE LAW no TRIGGER/PREDICATE
exists for LOAD SCHEME/SAVE SCHEME/BUILD DISH/CLEAR GRID/DONE, so nothing may
be ported for them. If the user re-reports a missing button row, the correct
answer is the measurement: the original has none.
