# tFLEETROW-2 — REBUILD THE FLEET-WINDOW WITNESS (player-driven build)

Assignment: STATE.md NEXT tFLEETROW-2. t407_fleetlist_witness.sh has been dead
since tHUMANBUILD-1 (d533a104): a passive bot never queues, fleet census
permanently empty (tFLEETROW-1 F6). The rebuild must DRIVE the player's own
build clicks: order Shipyard + Ship on a player planet through the real UI,
advance to completion, open the Ships rail (553,184), screenshot.

Plan (this iteration):
  W1  Rebuild witness as scripts/tFLEETROW2_fleet_witness.sh (port-side):
      RESUME -> research clicks (t408 advertised-centre law) until tech 0
      (Orbital Structures, Shipyard req) and tech 1 (Interplanetary, Ship req)
      are owned -> planet view -> PLBUILD -> read "ui planlist opts" id list
      -> click the Shipyard row (item 22) -> orbital slot click -> order ->
      NEXTTURN until "build complete ... item 22" -> same for Ship (item 23)
      -> Esc x2 -> rail Ships (553,184) -> row click -> screenshot.
      PASS = "ui fleet select row" + fleet screenshot holding the row.
  W2  R1b port-side: census the screenshot's row-0 art column ink bbox vs the
      COMPOSED origin for the row's class (the port's built ship is class 3 —
      ShipInTransit default, campaign.h:191 — the exact class the composed
      origin puts at x = 73-77 = -4, left of the FLEETWND frame at x=7).
      Measures what OUR RENDER does at the composed origin (SDL clips at the
      window edge, not the window frame). The VENDOR clip question (0x5caac
      dest-struct W=8 H=47) stays R1-side; named residue.

Facts gathered so far (this iteration, all cited):
- Shipyard = planitem 22 (REQ restree row 0 "Orbital Structures"), Ship = 23
  (REQ row 1 "Interplanetary^Exploration") — extracted/ascend00/planitem.txt
  lines 123/126 + restree.txt lines 3/4.
- projectOptionsFor logs "ui planlist opts n=N [ids,...]" on every opts-size
  change while the planet screen paints (ui.cpp ~:4317) — the witness READS
  that line instead of re-deriving row indices (t408 advertised-centre
  discipline).
- Orbital slot hit law (orbitalSlotHitFor, planetview.cpp:407, FUN_0003a880
  verbatim): field 0xe<=x<=0x98, 0x78<=y<=0x1d4; cell = surface + ((x-13)/70)*5
  + (y-119)/70.
- Build-completion log line: "build complete star %d item %d cell %d owner %d"
  (campaign.cpp:1866); the Ship completion creates the orbiter record
  (campaign.cpp:1889-1919) with hullClass DEFAULT 3 for owner 0 (only non-
  player owners get kVendorAiHullClass=1) — fleetRows() reads orbiters_
  (fleetlist.h tSHIP-ORBIT law), so the row exists with NO launch.
- Fleet rail click 553,184 (t407 law); row 0 click 300,105 -> "ui fleet select
  row 0" (ui.cpp:1780).
- tPLACE1_witness.sh is the working click-path template (popup Build bar
  227,353, list row click, NEXTTURN pump, PID-only kills).

## F1 THE BANKED t434b DEST STRUCT IS A CLIP RECT — the R1b clip question decodes OFFLINE (this iteration)

The R1b residue said the t434b live stop "read the dest struct as pixptr
0x28a4f8 W=8 H=47, unexplained by the composition law". The banked dump
work/r1/dbg-t434b2-a1-20261120-034958/MEM_ARTSSHIPS#1_002E8974.BIN is 24 BYTES
= SIX int32s, read verbatim this iteration:
    [0]=0x28a4f8 (surface pixptr) [1]=8 [2]=47 [3]=603 [4]=152 [5]=625
Read through FUN_0005caac's prologue (work/combat_decomp/5caac.c:33-49):
param_1[1]/[2] are the CLIP RECT x0/y0 (clamped >=0 at 0x5ca.. iVar5/iVar6),
param_1[3]/[4] are x1/y1 (clamped against the SURFACE dims piVar1[1]/[2]),
and the empty-intersection test `iVar7<iVar5 || iVar8<iVar6 -> return -2` is
a RECT test, not a dimension test. The blit then does `param_4 += param_1[1];
param_5 += param_1[2]` — the SAME +8/+47 terms t434b read as "struct[+4]=8,
struct[+8]=47" in the origin law are the CLIP RECT ORIGIN.
DECODE: the fleet-row blit clips to the rect (8,47)-(603,152):
  - x0=8 = the FLEETWND interior left edge (window rect 7,7-632,472);
  - y0=47, y1=152 -> height 106 = EXACTLY the measured row pitch
    kFleetRowPitch=106 (fleetlist.h, t253-measured): the struct is ONE ROW BAND;
  - x1=603 = interior right minus the scroll column (kFleetArrowUp.x0=606).
CONSEQUENCE [inferred from the cited prologue + the cited 24-byte dump]:
the vendor CLIPS each row's ship art to its row band. Class-3 composes to
x = 65+8-77 = -4 (smship19 rec3 L=-77; smship00 rec3 L=-78 -> -5), so the
vendor trims the first 12 px of the Enormous hull at the band's left edge
x=8; class-2 (x=7 smship19) loses 1 px. t434b's "W=8 H=47 unexplained" is
RESOLVED: those are clip x0/y0, and the composition law's anchor 73 =
65 + clip-x0, 47 = clip-y0 (tFLEETROW-1's kFleetArtAnchorX/AnchorDy already
absorb them — the anchor IS the clip origin, one witness, row 0).
SCOPE LIMIT: one live witness (t434b, class-1 row, row 0 of a 1-ship window).
x0/x1 row-invariance is INFERRED (x0=8 is the window interior, not a row
function); per-row y0 = 47 + 106*row is INFERRED from pitch == height. The
witness rebuilt this iteration measures the PORT side: does our render spill
ink left of x=8 / above the row band for a class-3 row (the port's fleet draw
site ui.cpp ~4633 has NO SDL_RenderSetClipRect — grep: clip rects exist only
at 2868/3179/4734/5063, none in the fleet block).

## F2 USER WITNESS CONFIRMS THE F1 CLIP INDEPENDENTLY (2026-12-12)

The user supplied five screenshots from the ORIGINAL game, day-1254 save (the
one holding the Large-hull "Ignatz B"), after being told which hull classes the
ring saves contained: tFLEETROW-Shot-A (window as opened, class-1 rows),
tFLEETROW-Large-Shot-B/-C (Large hull, unselected/selected),
tFLEETROW-Enormous-Shot-B/-C (Enormous hull, unselected/selected). The user's
own reading: "It clips the art."

MEASURED (work/r1/fleetrow_verdict.py — pixel run-length over the row band,
hull art classified warm r>b, frame classified blue b>r+12):
  CALIBRATION, no scale assumption: on a row with no art the pale frame band
  ends at screenshot x=11; screenshots are 936 px wide for a 640-px guest
  (scale 1.4625), so the frame inner edge sits at guest x = 11/1.4625 = 7.5,
  matching windows.txt `NAME FLEETWND / X0 7`. That is what makes the art-edge
  numbers below mean anything in guest space.
  class-1 rows (Shot A):   leftmost warm pixel guest x = 31.5 .. 45.1 — art
                           starts well RIGHT of the frame, nothing to clip.
  LARGE-hull rows:         guest x = 8.2 — flush against the frame inner edge.
  ENORMOUS rows:           guest x = 8.2 on every art row sampled, AND the left
                           edge is a STRAIGHT vertical cut at a constant x down
                           the whole art height. A real hull silhouette narrows
                           toward bow/stern; a constant left edge over the full
                           height is a clip signature.
  No warm pixels were found at guest x < 7.5 on any row, i.e. NO BLEED over the
  frame chrome in any screenshot.

VERDICT: R1b CLOSED — the vendor CLIPS the row art to the window interior, at
the F1-derived x0 = 8, exactly as F1 predicted from the 24-byte dest struct and
FUN_0005caac's prologue. Two independent routes (a banked live dest struct +
blit prologue, and user screenshots of two different large-hull classes) agree
to within a pixel. The user's aesthetic argument is consistent: art bleeding
over the window chrome would look broken, and no vendor window does it.

PORT FIX (what to implement, replacing the W2 port-side question): draw the row
art at the COMPOSED origin (anchor 73 + the record's signed LEFT/TOP) and clip
to the row band rect x0=8, y0 = 47 + 106*row, x1=603 — i.e. let a class-2/3
hull lose pixels at the band's left edge. Do NOT clamp, shift, or recentre the
origin to keep the art inside the band: that is a different render and would
mis-position every class. The port currently has no SDL_RenderSetClipRect in the
fleet draw block (ui.cpp ~4633), which is the defect.

## F3 PORT FIX + CLIP-BAND LAW MEASURED (2026-12-12, tFLEETROW-2-CLIP iteration)

F1/F2 closed the vendor law; this iteration ports it and measures the two
numbers the fix needs (inclusive bounds + per-class bite table).

F3a INCLUSIVE BOUNDS from the blit prologue (work/combat_decomp/5caac.c:33-49,
    re-read this iteration): x0/y0 clamp to >=0 (`if (iVar10 < 1) iVar5 = 0`),
    x1/y1 clamp to the surface dims (`if (iVar8 <= param_1[3]) iVar7 = iVar8`
    keeps min), and the ROW WALK stops with `if (iVar8 < iStack_24) return 0`
    (5caac.c:105) — it walks rows bottom-up and stops when clipY1 < row, i.e.
    clipY1 ITSELF IS DRAWN. Same for columns (run walk bounded by the
    pbStack_2c/pbStack_30 pair built from clip x0/x1 at 5caac.c:113-114).
    So the banked struct (8,47,603,152) is an INCLUSIVE rect: 596 x 106 px —
    and 152-47+1 == 106 == the t253-measured row pitch kFleetRowPitch exactly.
    Row bands tile with no gap and no overlap: row i = x [8,603], y
    [47+106i, 152+106i]. (F1 wrote "height 106" — correct only under this
    inclusive reading; half-open would be 105 and leave a 1-px seam.)
    SDL translation: SDL_RenderSetClipRect takes (x,y,w,h) INCLUSIVE extent
    too, so the port clip is {8, 47+106*row, 603-8+1=596, 152-47+1=106}.
    SDL software-renderer behaviour VERIFIED this iteration (scratch /tmp
    probe): clip {8,20,40,10} over a full 64x64 fill paints x in [8,47],
    y in [20,29] — inclusive, matching the vendor walk.

F3b PER-CLASS BITE TABLE (scripts/tFLEETROW2_clipbite.py over all 21
    extracted/ascend01/data/smship*.shp bbox quads + the composed origin law
    x = 73+L, y = 97+T+106*row): row-0 composed left edge spans
    class 0: +21..+48 (never clipped, 0/21 libs)
    class 1: -2..+47 (clipped in 3/21 libs — race 19 is NOT one: L=-46 -> x=27)
    class 2: -6..+27 (clipped in 9/21 libs)
    class 3: -6..+18 (clipped in 20/21 libs; race 19 composes x=-4 exactly as
    tFLEETROW-1 F3 predicted)
    Top edge: class 2 tops down to y=42, class 3 down to y=41 — ABOVE the
    band top 47 — so the y-clip bites too (up to 6 px trimmed at the top for
    the worst libs); class 0/1 tops (60/46 min) are at/below the band top.
    The user's F2 screenshot witness (Large + Enormous flush at guest x 8.2,
    straight vertical cut) is the x-clip at x=8 on race-19-class rows.

F3c PORT CHANGE: ui.cpp fleet draw site sets SDL_RenderSetClipRect to
    fleetRowArtClip(row) (new pure helper in ui/fleetlist.h, constants
    kFleetArtClipX0/X1/Top0/Bottom0 = 8/603/47/152 from the banked t434b dest
    struct MEM_ARTSSHIPS#1_002E8974.BIN, per-row y shift = kFleetRowPitch)
    around the blitShape, then clears it. Origin math UNCHANGED (anchor 73 +
    record L/T — F2's explicit instruction: no clamp/shift/recentre).
    Pin tests/test_fleetrowclip_tfleetrow2clip.cpp: law values, per-row
    tiling, the 21-lib bite census recomputed from the vendor libs, a
    software-renderer PIXEL test (smship19 class 3 at the composed origin:
    zero ink left of x=8, ink AT x=8, ink stops at the band bottom), and a
    source pin on the draw site.

F3d VERIFICATION (this iteration): pins rewrite/tests/test_fleetrowclip_
    tfleetrow2clip.cpp x4 — P1 rect law + tiling + window bounds; P2 the
    21-lib bite census recomputed in-test (0/3/9/20 exactly as
    scripts/tFLEETROW2_clipbite.py prints); P3 a SOFTWARE-RENDERER PIXEL TEST
    (SDL_CreateSoftwareRenderer over a 640x480 surface — the first pixel test
    in the suite): smship19 class 3 at the composed origin x=-4 through the
    row clip => zero ink at x<8 across the band, ink AT x=8 (the user's flush
    cut), nothing above y47/below y152, right edge <=140; plus a NON-VACUITY
    check that the class-3 record really carries ink in the source columns
    that would land at x<8 (decode-twice written-mask, same law as
    blitShape) — without it the left-edge check could pass vacuously. P3
    checks ABSOLUTE expected bounds (8/47/603/152 literals), NOT values read
    back from fleetRowArtClip: M1 (widen the helper) initially SURVIVED a
    self-referential P3 and only died once the expected band was hardcoded —
    a pixel test that asks the helper where the clip is proves nothing.
    P4 source pin on the draw site (set before blit / clear after; forward
    find, since M4 showed `npos > clip` via rfind passes vacuously when the
    set-call is deleted). Mutation battery scripts/tFLEETROW2CLIP_mutate.sh
    5/5 CAUGHT after both fixes: M1 widened clip (pixel test + P1), M2
    half-open height (P1 tiling), M3 x0=0 (P1+P3), M4 draw site drops the
    clip (P4), M5 clamped origin instead of clip — the F2-forbidden fix
    shape (P4 + the tFLEETROW-1 origin pin). Suite 926/0 (922 + 4).
    SDL software-renderer clip semantics VERIFIED first with a scratch probe
    (clip {8,20,40,10} over a full-surface fill paints x 8..47 y 20..29 —
    inclusive extent, matching the vendor walk's inclusive bounds).

STATUS: PORTED + PINNED. R1b (the class-2/3 origin/clip residue of
tORBIT-CELL-C R1) is CLOSED: the origin law was tFLEETROW-1 (anchor + record
L/T, unchanged here), the CLIP law is F1+F2+F3, and the port now matches both.
Remaining named residue: the per-row y-shift (47+106i) is INFERRED (pitch ==
inclusive band height, one live row-0 witness); the x-clip half of the law is
directly user-witnessed on two hull classes.
