# t631-SHIPLISTALIGN — WIP (orbital build-list Ship-row alignment)

Task (STATE.md NEXT ACTION, user-reported t631 note): in the vendor PLANLIST
(planet build list) the Ship row's art sits at the row's LEFT art column with
the label to the right of the art, like every other row; the rewrite indents
the Ship art and floats its label mid-row. Witness
work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png
(left half = vendor, right half = rewrite; mtime 2026-12-14 01:28).

## F1 WITNESS CALIBRATION (VERIFIED, scripts/t631SHIPLISTALIGN_measure2.py)
The vendor half's PLANLIST frame LIGHT tan line (116,102,88) spans img
x155..667, y154..537 == windows.txt PLANLIST guest rect 120,120..520,420
(400x300 guest px) -> scale (667-155)/400 = 1.2800 img px per guest px.
Rewrite half frame verticals img x969 (y138..546) and x1492 (y142..537) for
the same logical rect kProjectListRect{120,120,520,420}
(rewrite/src/ui/planetview.h:185) -> scale 522/400 = 1.3050.
Row pitch: teal hover band img rows 248..339 = 92 img px = 71.9 guest px
(the port's kProjectRowPitch = 72 agrees).

## F2 MEASURED GEOMETRY, guest px relative to each panel's LEFT edge
(scripts/t631SHIPLISTALIGN_measure12.py vendor / measure10.py both halves;
teal band excluded from ink; runs merged at 2 px; LABEL = the near-white run)

VENDOR (scale 1.28)                 | REWRITE (scale 1.305)
row0 Shipyard    art  12.5..79.7 w67.2 |  art 12.3..78.2  w65.9  label 86.6
                 label 96.9             |
row1 Ship        art  -0.8..25.8 w26.6 |  art 34.5..61.3  w26.8  label 86.6
                 label 56.2             |
row2 Orb Shield  art  14.8..75.0 w60.2 |  art 12.3..78.2  w65.9  label 86.6
   (rewrite: Docks)  label 94.5         |
row3 Orb Missile art  11.7..78.9 w67.2 |  art 18.4..75.1  w56.7  label 86.6
   (rewrite: Cloaker) label 95.3        |

READ OF THE DEFECT (measured, not inferred):
 - The two halves AGREE on the structure rows to within ~2 px of art extent
   (12.5/14.8/11.7 vs 12.3/12.3/18.4) — the structure arm is right.
 - The Ship ROW art WIDTH agrees (26.6 vendor vs 26.8 rewrite) — the 0.5
   scale is right; only its POSITION is wrong: the port draws it 35 px too
   far RIGHT (34.5 vs -0.8) and its label 30 px too far right (86.6 vs 56.2).
 - The vendor's Ship sprite starts at panel-relative x = -0.8, i.e. AT/just
   outside the panel's inner left edge, while structure art starts ~+12.
   The vendor's Ship LABEL (56.2) is LEFT of the structure labels (94..97).
 - The rewrite puts EVERY label at the same x (86.6) because ui.cpp computes
   nameX from the record width; the vendor does not (96.9/94.5/95.3/56.2).

## F3 VENDOR ROW-ART ANCHOR LAW (VERIFIED from the shape records + F2)
planitem.shp record bbox quads (scripts/t631SHIPLISTALIGN_bbox.py, the
port's own record law rewrite/src/formats/shp.cpp:176-178 — L=rd32s(b_off),
width = rd32s(b_off+8) - L + 1): rec1 L=-34 T=-4 R=33 B=33 -> plane 68x38;
rec2 L=-34 T=-9 R=33 -> 68x43; rec3 L=-34 T=-1 R=33 -> 68x35. So EVERY
planitem record has L=-34 and R=+33.
blitShapeScaleF's law (rewrite/src/ui/ui_internal.h:66 + vendortext.cpp:226
-230, research.md S9(a)/(c)): dest.x = anchor.x + round(scale*rec.left).
With the port's structure-arm anchor lr.x0+12 and scale 1: dest.x =
anchor-34 == panel_left+12 -> anchor = panel_left+46, and the drawn plane
spans panel_left+12 .. panel_left+79 — EXACTLY the measured vendor structure
extent 12.5..79.7 (F2). So the vendor's row art anchor is panel_left+46 and
the structure arm needs NO change.

## F4 THE SHIP ARM IS THE ONLY PER-ITEM BRANCH IN THE VENDOR PAINTER
Region 0x3cf00..0x3d22b (restored image, obj0; roles: TRIGGER = the PLBUILD
widget's paint path, PREDICATE 0x3d045 `cmp byte [esp+0x68],0xff`, RESOLVER
the art+label emit):
 - 0x3c84c (item branch) / 0x3c8b0 (orbital branch) BOTH write the shape
   selector pair (libSel@[esi], recIdx@[ecx]); only item 23 swaps libSel to
   WORD[2*owner + 0x6fd60] and forces recIdx 0 (0x3c88e..0x3c8a6).
 - 0x3d087 `mov edi,0x10000` then 0x3d08c `cmp bl,0x17` / 0x3d091
   `mov edi,0x8000` — the ONLY per-item variation in the whole painter is
   the Ship's 16.16 scale 0.5. Nothing else in the painter branches per item,
   so the vendor has NO separate label column for the Ship row: the label x
   comes out of the same record+scale arithmetic as every other row.
 - smship00.shp rec0 bbox L=-39 T=-20 R=41 B=30 -> plane 81x51; smship19
   rec0 L=-27 T=-17 R=32 B=9 -> plane 60x27 (the witness race is 19 per the
   banked corpus; tPF-4 logged 'ship row file 19 scale 0.5').
   AT SCALE 0.5 with anchor panel_left+46: smship19 rec0 dest.x =
   46 + 0.5*(-27) = 32.5, width 0.5*60 = 30 -> spans 32.5..62.5.
   MEASURED rewrite Ship art 34.5..61.3 — the PORT reproduces exactly this.
   MEASURED vendor Ship art -0.8..25.8 — 33 px LEFT of it.
   => THE PORT'S SHIP ART MATCHES THE OBVIOUS READING OF 0x3d08c AND STILL
      DOES NOT MATCH THE VENDOR. The vendor's ship row therefore uses a
      DIFFERENT ANCHOR or a different record/scale than the strip painter's
      0.5-of-smship-rec0 reading. NOT PINNED — named residue R1 below.

## F5 WHAT IS AND IS NOT ESTABLISHED
ESTABLISHED (measurement, F2): the defect's magnitude and direction — Ship
row art 35 px too far right, label 30 px too far right; widths already right;
structure rows already right.
ESTABLISHED (disasm, F4): the vendor has no per-item label column; the only
per-item branch is the item-23 lib/rec swap and the 0.5 scale.
NOT ESTABLISHED: the vendor's Ship-row anchor. The 0x3cf00 region is the
PLBUILD STRIP painter (the "Ship / N days until completion" panel), NOT the
4-row list. The list's per-row painter is a virtual at [widget+0x8fa]
(called 0x32a9c by the TYPE-10 list painter 0x32950; the setter is 0x33456
`mov eax,eax / mov [eax+0x8fa],edx / ret`, which has NO direct E8 caller —
it is reached through a function-pointer table not yet located).
R1 (residue): locate the +0x8fa installer to read the list's real per-row
art/label emit. scripts/t631SHIPLISTALIGN_find_rowpainter.py scans the image
for the 0x33456 dword to find that table.

## F6 THE PLANLIST ROW CALLBACK IS INSTALLED IN THE FILL HANDLER (VERIFIED)
FUN_00033458 (0x33456 `mov eax,eax` / 0x33458 `mov [eax+0x8fa],edx` / ret) is
the SOLE writer of widget+0x8fa — the per-row callback the generic TYPE-10
list painter 0x32950 invokes per row at 0x32a9c (`mov eax,esp` then
`call dword [esi+0x8fa]`, tFLEETROW-BITE law). 20 call sites exist
(scripts/t631SHIPLISTALIGN_rowcb.py). THE PLANLIST'S OWN SITE IS 0x3b743 —
inside fn 0x3aa0a, the msg-51 fill handler documented in planets-ui.md S15
(surrounded by the fill loop: `cmp byte [ebp-0xc],5 / je` skip-item-5 at
0x3b76a/0x3b76e and the checker call 0x3830c at 0x3b786, exactly the S15
fill law). The install block:
    3b71c  mov edx, 0x25d4c          ; the row callback
    3b724  mov dword [eax+0xab], 0
    3b731  mov word [eax+0x8c9], 0x4b   ; ROW PITCH = 75
    3b73c  mov byte [eax+0xc6], 0xf2
    3b743  call 0x33458              ; [eax+0x8fa] = 0x25d4c
(the fleet precedent 0x51d86 writes 0x50d10 with pitch 0x6a=106 — same
shape, so the reading is the same law.)

## F7 VENDOR PLANLIST ROW PITCH IS 75, NOT 72 (MEASURED, port differs)
`mov word [eax+0x8c9],0x4b` @0x3b731 = pitch 75. The panel is 300 guest px
tall (windows.txt PLANLIST 120,120..520,420) and 4 x 75 = 300 EXACTLY, so
four rows tile the panel edge-to-edge. The PORT uses kProjectRowPitch = 72
(rewrite/src/ui/planetview.h:192) which leaves 12 px of the 300 unused.
The witness's teal hover band measures 92 img px = 71.9 guest px, i.e. the
BAND is ~72 tall; whether the vendor's band is pitch-minus-3 or the pitch is
72 and the 0x4b is a different field is NOT settled — the tFLEETROW-BITE
precedent (0x51d72 writes 0x6a=106 == the measured fleet pitch 106) says
+0x8c9 IS the pitch, so 75 is the better reading. NAMED RESIDUE R2.

## F8 THE CALLBACK BODY IS NOT YET READ (honest negative, R1)
Linear disassembly at 0x25d4c/0x25d52 (capstone, restored image) opens with
a struct-validation prologue (`cmp dword [esp+0x1a0],0x1d72` etc. reporting
via the 0x2a428 error reporter) and then table loads through 0x20b44 with
strides 0x60/0x7b/0x162/0x1ee — game-data table strides, NOT row drawing.
Across 0x25d52..0x26400 there is NO call to the shape blitters (0x5caac /
0x5cf96 / 0x5d5a1) nor the text fn 0x2fb38. So either 0x25d4c is a
data-refresh callback and the PLANLIST row painter comes from the widget
CLASS default (class descriptor 0x5c70 is a packed descriptor, not a plain
vtable — 0x5c70+0x8fa reads 0x70100700, not a code pointer), or the painter
is reached through a dispatch not yet decoded. THE ART/LABEL X LAW IS
THEREFORE STILL UNMEASURED. Do not "fix" the Ship arm from a guess.

## F9 DECISION THIS ITERATION
No code change. The defect is MEASURED and BOUNDED (F2: Ship-row art 35 px
too far right, label 30 px too far right; art WIDTH and the three structure
rows already agree with the vendor within ~2 px), the candidate law from the
strip painter is REFUTED as the source (F4), and the vendor's row painter is
NARROWED from "unknown" to "0x25d4c installed at 0x3b743, or the class
default behind descriptor 0x5c70" (F6/F8). Strict-close applies: no row
closes this iteration. NEXT: read 0x25d4c from its real entry (walk in from
the generic loop's call convention eax=esp/dl=row/ecx=selected rather than a
linear sweep), or dump the PLANLIST widget instance's +0x8fa from a save to
see which address is live; either settles which code draws the row.
