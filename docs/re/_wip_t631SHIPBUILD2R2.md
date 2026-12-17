# t631-SHIPBUILD2-R2 (2026-12-17) — icon-pad FACE dim/grey of unavailable
# categories (the last open sub-residue of OQ-SHIPBUILD2)

Assignment: STATE.md NEXT ACTION. Question: does the vendor dim/grey a
SHIPDESSCREEN category FACE (the 7 tab tiles at x485..632 y7..76) when the
category is unavailable, and does our port draw them at full brightness?
EVIDENCE-ROLE LAW applies: a dim is a PRESENTATION of a PREDICATE — no port
without TRIGGER->PREDICATE->PRESENTATION.

## F1 — THE FACE LIBRARY HAS NO SPARE/DIMMED ART (data side, DONE)

scripts/t631SHIPBUILD2R2_facecensus.py (port's own shp.cpp law: bbox-diff
dims, stream rec+8/rec+0x18, S9 walk; game.pal 6->8):

8shipdes.shp count=9, ALL walks clean:
  rec0 bbox(-36,-18)..(37,18) 74x37 meanLum 35.8 colors 2  = the EMPTY-cell
       diamond (0x4e903 leg, t631-SHIPBUILD2-A F2)
  rec1 bbox(-36,-18)..(37,18) 74x37 meanLum 89.1 colors 2  = the HOVER frame
       (0x4e886, kHullHoverFrameRec); SAME written mask as rec0 (1.000),
       lumRatio 2.493, sameIdx 0.000 — a brighter twin of the diamond, not a
       tab tile.
  rec2 31x31 meanLum 77.5 | rec3 70x31 meanLum 61.3 | rec4 31x31 66.1
  rec5 31x31 66.1 | rec6 31x31 45.0 | rec7 31x31 93.0 | rec8 31x31 66.1
Pairwise dim-variant test over the six 31x31 + one 70x31 tab tiles: every
pair shares the written mask trivially (all fully-written rects) but NO pair
is a scaled-brightness twin of another (sameIdx 0.11..0.42, lumRatio spread
0.58..2.07 with different index sets) — there is NO greyed twin record.
CONCLUSION (b): the library holds EXACTLY 7 tab tiles + diamond + hover
frame. There is no "separate greyed face" art. IF the vendor dims an
unavailable category it must do it at PAINT time (palette remap / dark fill
over the tile), not by selecting different art.

## F2 — windows.txt: SHAPEFRAME n -> record n, NOT n-1 (the port is off by
## one on the tab faces!)

windows.txt ln 897..1002 (extracted/ascend00/windows.txt, verbatim):
  WEAPONS SF2 rect 485,7-515,37 (31 wide)   HULL SF3 524,7-593,37 (70 wide)
  DEFENSES SF4 602,7-632,37                ENGINES SF5 485,46-515,76
  SENSORS SF6 524,46-554,76                ENERGY SF7 563,46-593,76
  SPECIAL SF8 602,46-632,76
Record widths from F1: rec2=31, rec3=70 (THE ONLY WIDE TAB TILE), rec4..8=31.
The wide rect is HULL (524..593 = 70 px inclusive) and the wide record is
rec3 — HULL carries SHAPEFRAME 3. So SHAPEFRAME n selects RECORD n (0-based),
and the tab tiles are recs 2..8, NOT 1..7.
tPLN2-5 T10's "tab i -> record i+1 ... SHAPEFRAME n -> record n-1" was
derived under the OLD (pre-tA1) dims law where rec3's dims words read
"69,30" and rec2's read "30,30" but rec1's read 37x18 — its quoted width
sequence 30/69/30/30/30/30/30 is EXACTLY the bbox-diff widths of recs 2..8;
the labels were off by one. The vendor's own record numbers corroborate:
0x4e886 pushes record 1 = the 74x37 hover frame (kHullHoverFrameRec) and
0x4e903 record 0 = the 74x37 diamond — records 0/1 are the HULL-GRID sprites,
so only recs 2..8 remain for seven tabs.
CONSEQUENCE (port bug, PRESENTATION): ui.cpp:6792 blits `shipdesLib, t + 1`
for tab t — WEAPONS draws the HOVER DIAMOND (74x37, drawn at 485,7 spilling
to x558 over the HULL tile), HULL draws WEAPONS' tile, DEFENSES draws the
wide HULL tile at x602 spilling off-screen (clipped at 639), SPECIAL draws
ENERGY's tile, and rec8 (SPECIAL's art) is NEVER DRAWN.

## F3 — TAB i -> RECORD i+2 CONFIRMED ON NATIVE VENDOR CAPTURES; THE INACTIVE
## FACE IS THE SHAPEFRAME RECORD EXACTLY (scripts/t631SHIPBUILD2R2_padcensus.py)

Native 640x480 t253 captures (design2_defenses_game.png = DEFENSES active,
tab2_hull_game.png = HULL active, tab3_engines_game.png = ENGINES active).
Per tab rect (windows.txt rects), per record render (port's own decode law +
game.pal 6->8, tolerance 12):
  INACTIVE tabs match their SHAPEFRAME record with match=1.000 EVERYWHERE:
  WEAPONS=rec2 (3 shots), HULL=rec3 (2 shots when inactive), DEFENSES=rec4
  (2 shots when inactive), ENGINES=rec5 (2), SENSORS=rec6 (3), ENERGY=rec7
  (3), SPECIAL=rec8 (3). The off-by-one SHAPEFRAME n -> record n law holds at
  PIXEL EXACTNESS on the vendor's own screens.
  ACTIVE tab NEVER matches its record (DEFENSES-active rect: 0.586 vs rec4;
  HULL-active 0.320 vs rec3; ENGINES-active 0.364 vs rec5) — the vendor
  PAINTS THE SELECTED TAB DIFFERENTLY.
  NO DIM/GREY STATE EXISTS IN THESE CAPTURES: every tab that is not the
  selected one matches its full-brightness record at 1.000, whatever its
  availability. The R2 premise ("unavailable categories are dimmed") has NO
  witness here; what IS witnessed is an ACTIVE-tab treatment.
Pixel-identical cross-shot census (t631SHIPBUILD2R2_activetab.py): the ONLY
rects that ever differ between the three shots are the three tabs that change
active state (mean |delta| 16.6..22.8); all five never-active rects are
0.00-identical across all three shots — the tab pad is static except for the
active-state treatment.
ACTIVE-TAB TRANSFORM (same-rect before/after, activetab.py):
  HULL def->hull: 1475/2170 px change (68%), mean delta R+9 G+34 B+23
  DEFENSES def->hull (deactivation): R-24 G-30 B-11 (mirror image)
  ENGINES def->eng: 611/961 px (64%), R+19 G+39 B+33
  Geometry: the ENTIRE border ring changes (388/388 for HULL, 198/198 for
  ENGINES) + 61% of the interior. LUT-consistency: 61/1475 conflicts — NOT a
  pure per-pixel LUT of the inactive image.
  -> the active treatment is BRIGHTENING (not dimming), border-complete,
     not a plain colour LUT. Characterisation ongoing (probe 3b/3c).

## F4 — THE FACE STATE LAW, MEASURED PIXEL-EXACT 7/7: IT IS A HOVER TEAL-WELL
## SWAP 242->150, NOT A DIM (scripts/t631SHIPBUILD2R2_wellswap.py +
## t631SHIPBUILD2R2_hoverscan.py, t253 native corpus)

LAW (measured, then code-confirmed in F5): a SHIPDESSCREEN category face is
the SHAPEFRAME record blitted PLAIN, EXCEPT the face under the MOUSE is
re-blitted through the palette-translation blitter with translation-slot
0xf2 = 0x96, i.e. the well index 242 renders as palette 150 (navy (12,32,48)
-> teal (16,69,77)). NO dimming, NO grey, NO availability gate.

MEASUREMENT (t253 native 640x480 corpus, the seven design-screen shots
design2_defenses/tab2_hull/tab3_engines/tab4_sensors/tab7_special/
tab_energy/tab_weapons2 + three no-hover shots reopen/row1_rightclick/
after_dialog_kill):
- Every tab rect in every shot matches its SHAPEFRAME record (F2 mapping)
  with the 242->150 swap applied IFF the mouse arrow sits INSIDE that rect,
  and matches RAW otherwise: 21 tab-states raw-exact + 7 tab-states
  swap-exact, ALL 28 at tol<=4 with residual = the mouse arrow ONLY
  (the same 102-px white/black arrow bitmap, identical shape in all 7
  shots, at the click point; e.g. HULL-active residual x557..568 y21..36
  = the arrow at the 558,22 click). Outside the arrow box the residual is
  0 px on ALL SEVEN active faces (t631SHIPBUILD2R2_wellswap.py prints
  "residual outside cursor box 0px").
- THE HOVER-vs-SELECTION DISCRIMINATOR: reopen_game.png has the ENERGY rail
  open (rail band 485,86..632,471 pixel-identical to tab_energy_game.png,
  mean |delta| 0.00) so ENERGY is the ACTIVE category there, yet the ENERGY
  face is RAW (no swap) — the mouse was parked off the pad. Selection does
  NOT change the face; the mouse-over does. Full-screen reopen vs
  tab_energy |delta| = 0.09 (near-identical frames).
- NO AVAILABILITY DIM EXISTS: in all 10 design-screen shots every inactive
  tab matches its full-brightness record (t631SHIPBUILD2R2_hoverscan.py
  raw(0) everywhere outside the hovered one), whatever the tech state.
  Combined with F1 (no greyed art in 8shipdes.shp) the R2 premise "the
  original dims unavailable categories" is REFUTED at measurement.
- The 242->150 swap is the same palette-translation mechanism t425c
  measured for TYPE-25 toggles (242->80 maroon ON): a blit-time slot
  rewrite, not per-record art.

## F5 — CODE CHAIN (EVIDENCE-ROLE TAGGED, restored image, Ghidra 2026-12-17)

FUN_000317bc = the generic widget paint (vtable+0xc arm); FUN_00031a30 is
its HOVER twin (vtable+0x10 arm). Dispatch (TRIGGER) 0x317d4..0x317fd:
  if ((DAT_0007d35e == [win+0x41] || msg==3) && [win+0x3d] != 0 && msg != 2)
      call [[win+0xa7]+0x10]   ; THE HOT-STATE PAINT (mouse-over window)
  else generic paint.
DAT_0007d35e is the window-under-mouse global compared against the widget's
own +0x41 slot id — the TRIGGER is mouse-over, exactly what F4 measured.
FUN_00031a30 (PRESENTATION, the hot arm; SHAPEFRAME = [win+0x1c]>>16 per the
audio.md +0x1e word law):
  [win+0x1c]>>16 == -1: FILL rect pal 0x96 (or 0xca when [win+0xab]==-1);
  else if [win+0xab] == -1 (pressed/state): remap blit with
       [pal_base+0xf2] = 0xca (202) around FUN_0005cf77/0x5cf96, restore
       [pal_base+0xf2] = 0x96 after (0x31a62/0x31aa4);
  else (HOVER, normal state): remap blit FUN_0005cf77+0x5cf96 with the
       STEADY slot value [pal_base+0xf2] = 0x96 -> well 242 renders as
       palette 150. THE MEASURED TAB BEHAVIOUR.
FUN_000317bc (the cold arm): SHAPEFRAME==-1 -> FILL 0xf2 (or 0x50 when
  [win+0xab]==-1); else if [win+0xab]==-1 remap blit with slot 242->0x50
  (80) — THE t425c TOGGLE-ON MAROON LAW (242->80), same mechanism, this
  function family; else PLAIN blit FUN_0005caac (no translation — the cold
  well renders palette 242 navy, as measured).
PREDICATE for the tab face: SHAPEFRAME word != -1 (all seven tabs carry
SHAPEFRAME 2..8) and the widget state word != -1. TRIGGER: mouse-over
dispatch above. RESOLVER: the remap blit. Chain COMPLETE per the
EVIDENCE-ROLE LAW; the port may implement it.
CAVEAT (honest): 0x31a30 has ZERO code xrefs (vtable-resident method — the
class table 0x247cb8 (t301) lives in the data segment, not in the restored
code slab, so the vtable+0x10 target is NOT directly readable). Its identity
as the hot twin is [inferred] from structure (same prologue/fields as
0x317bc, the only other 0xf2-slot writer pair in the image is 0x31873/
0x31aa4 inside those two functions) — and is CONFIRMED INDEPENDENTLY by F4:
the pixel law (hover -> steady 242->150 remap, cold -> plain, selection
irrelevant) is exactly what 0x31a30's else-arm does and nothing else in the
image does. The [win+0xab]==-1 arms (cold 242->0x50=80, hot 242->0xca=202)
are the t425c TYPE-25 TOGGLE-ON family — tabs never take them (reopen_game
shows a SELECTED tab cold-plain, so selection does not set [win+0xab]).
NOTE the blitter pair: FUN_0005caac = plain (no table), FUN_0005cf77 +
FUN_0005cf96 = the TRANSLATED blit (the steady slot 242->150 lives in the
table [pal_base+0xf2] whose restore-writes 0x96 sit at 0x31873/0x31aa4/
0x5757d). The port already has the mechanism: blitShapePalSwap
(vendortext.cpp, tPF6-CPU cached) — call it with (242 -> 150).

## F6 — PORT (this iteration)

1. TAB RECORD OFF-BY-ONE FIX (F2): ui.cpp design-tab blit `shipdesLib, t+1`
   -> `t+2` (record == SHAPEFRAME n; the tPLN2-5 T10 n-1 mapping was an
   artefact of the pre-tA1 dims law — F2 shows the wide record is rec3 =
   SHAPEFRAME 3 = the 70-wide HULL rect). WEAPONS no longer draws the
   hover-diamond, SPECIAL no longer draws ENERGY's art, rec8 is finally
   drawn.
2. HOVER TEAL-WELL (F4/F5): the tab under the mouse blits with
   blitShapePalSwap(242 -> 150); every other tab plain. TRIGGER = mouse
   inside the tab rect (the vendor's DAT_0007d35e window-under-mouse test
   at widget granularity — the tabs are separate windows, so widget rect ==
   tab rect).
3. SELECTION BOX: the vendor draws NO persistent marker on the active tab
   face (F4 discriminator: reopen vs tab_energy pixel-identical). The port's
   SDL_RenderDrawRect selection box on the active tab has no vendor
   counterpart on the face — removed (the rail content IS the state signal).


## F7 — SHIPPED (this iteration, mutation-tested)

- ui.cpp design-tab paint leg (the `for t<7` loop over kShipDesignTabs):
  faceRec = t+2; hover arm blitShapePalSwap(ren, shipdesLib, faceRec, x0, y0,
  kTabWellIdx=242, kTabWellHoverIdx=150) when SDL_GetMouseState is inside
  tb.rect (inclusive inRect), plain blitShape otherwise; the old
  SDL_RenderDrawRect selection box is GONE. Constants + the full cited law
  live in shipdesign.h above kShipDesignTabs.
- Pins: rewrite/tests/test_tabface_t631shipbuild2r2.cpp x3 —
  P1 record geometry (rec t+2 widths 31/70/31x5 vs tab rects; rec0/rec1 are
  the 74x37 diamond/hover-frame, not faces), P2 game.pal well colours
  (242=(12,32,48) navy, 150=(16,69,77) teal), P3 wiring (faceRec t+2,
  PalSwap arm with the two constants, no selection box in the leg).
- MUTATION: faceRec t+2 -> t+1 FAILS 2 pins (P1 geometry + P3 wiring);
  restored, suite 1018 tests 0 failed, ascendancy target builds.
- NOT on-screen witnessed this iteration: the hover arm rides the same
  shipdesLib blit path the R1W witness exercises; the VENDOR law itself is
  measured pixel-exact on the t253 native corpus (F4), so the row closes on
  that measurement + pins, not on a port-side witness. A port-side hover
  screenshot needs the full Lab->Shipyard->Ship build drive (~25 min
  t631SHIPBUILD2R1W-style) — named as the residue if the user reports the
  hover look wrong.
