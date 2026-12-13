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

## F4 WITNESS REBUILD PROBE FINDINGS (2026-12-12, tFLEETROW-2-WITNESS)

Driving the player's own build clicks (scripts/tFLEETROW2_fleet_witness.py,
tPLACE1_witness.sh as the click-path template) surfaced four things that each
change the witness design. All MEASURED this iteration on the live port.

F4a THE COMPLETION DETECTOR MUST NOT BE "discovered X". The string
    "owner N researched <tech>" (campaign.cpp:2652) and the player's
    "player Science Report: ... discovered <tech>." (campaign.cpp:2663) are
    EVENT-RING pushes. The event00 line reaches stdout in --ui ONLY through
    the cont-advance HALT line ("ui cont advance halt tN notice: <text>",
    ui.cpp:2624), and a modal dismissed by clicking OK logs only
    "ui notice dismiss (ok)" — the TEXT IS LOST. The first witness attempt
    pumped 385 turns grepping "discovered Orbital Structures" and timed out
    with the tech genuinely incomplete; the RELIABLE instrument is
    --dbg-res (campaign.cpp:2645, prints in BOTH modes, and prints prog
    BEFORE the completion reset, so `prog >= cost` marks the completing turn).
    A fleet witness must therefore run --dbg-res and detect
    "dbg-res tN owner 0 ... prog P cost C" with P>=C.

F4b THE PLAYER'S RES BUCKET IS ZERO FOR DOZENS OF OPENING TURNS. Measured
    with --dbg-res on --ui --seed 5 (scripts/tFLEETROW2_resprobe.py): owner 0
    bucket 0 add 0 prog 0 for t1..t30 straight; the SAME headless run shows
    EVERY owner (0..6) at bucket 0 through t57, with owner 3 first reaching
    bucket 1 at t64 and completing tech 0 at t113 (owner 2: Orbital Structures
    t124, Interplanetary t174). So the zero bucket is NOT a player-side defect
    — it is the opening-economy shape (colonyChannel of a fresh single-RES
    homeworld). CONSEQUENCE FOR THIS WITNESS: tech 0 lands ~t110-130, tech 1
    ~t170-190, and the Shipyard's 240 IND (planitem.txt Shipyard row
    `1 0 0 0 1 240 0 255`) adds hundreds more turns, so the run is a
    MULTI-HUNDRED-TURN pump (~1.6 turns/s observed on the cont-advance pump),
    i.e. ~10 minutes wall-clock, and any witness timeout must be sized for it.

F4c SDL SILENTLY FALLS BACK TO KMSDRM WHEN DISPLAY IS PRESENT-BUT-EMPTY. A
    background launch with DISPLAY="" booted fine (archives parsed, window
    640x480, palette loaded) and then exited "ui title exit: quit" with NO
    X11 window for tools/xsend to reach — the run looked alive and produced
    nothing. The witness now asserts `video driver: x11` in app.log within
    4 s of boot and fails loudly (scripts/tFLEETROW2_fleet_witness.py boot
    guard). Related standing trap: `pkill -f ascendancy` matches the caller's
    own shell — PID-only kills, as docs/BLOCKED.md already says.

F4d THE EVENTWIN MODAL IS SILENT ON ARRIVAL and MUST BE CLEARED PIXEL-WISE.
    An arriving notice prints nothing (only the halt line mentions it, and only
    while the latch is armed), while ui.cpp treats it as MODAL — every other
    input branch is inert, so a witness that does not dismiss it simply stops
    being able to click. Detector that works: the modal frame is a 336x256
    rgb(150,130,110) outline at windows.txt EVENTWIN 60,100-395,355 with a
    (8,12,20,242) fill, so sampling 24 points along the y=100 and y=355 edges
    and requiring both >=90% plus a dark centre is unambiguous; the OK button
    (EVENTBUTTON1 275,320-385,345, centre 330,332) then logs
    "ui notice dismiss (ok)" — VERIFIED live at t89 (the species-energy ability
    notice) during the first witness attempt.

F4e CONT-ADVANCE LATCH IS READ-FROM-LOG, NOT MODELLED. contMode toggles on the
    button press ("ui click next-turn-cont"), is cleared by a notice halt
    ("ui cont advance halt"), by the second press ("cont advance cancelled")
    and by game over ("cont advance stop") — ui.cpp:2605-2645. A witness that
    models the flag in a variable silently stalls the pump the first time a
    notice lands. The robust form is the count
    presses - cancelled - halts - stops > 0.

## F5 THE CLIP LAW MEASURED ON SCREEN, THREE WAYS (2026-12-12, tFLEETROW-2-WITNESS)

scripts/tFLEETROW2_census_smoke.py + scripts/tFLEETROW2_fleet_census.py
measure the PORT's own render differentially: two runs of the SAME seed parked
on the Ships rail, differing ONLY in the --dbg-fleet-home hook
(main.cpp:1331 -> Campaign::setFleetForTest, a hullClass-3 record at the home
star — campaign.h:191 default), so EVERY differing pixel is something the row
drew. Art is isolated to x<159 (the NAME column starts at 159, ui.cpp:4684)
MINUS the empty-list line's rect: that line "No ships in transit ..." draws at
interior.x0+8 = 15, y = interior.y0+8 = 54 (ui.cpp win.empty() branch) and
DISAPPEARS when a row appears, so its pixels land in the diff and FORGED a
left edge of 15/16 until excluded (measured: species 18, whose art composes at
x=18, reported left=16 before the exclusion — a census bug caught by running
the NON-OVERHANG control). Expected edges are DERIVED, not hardcoded:
composed_box() parses the vendor smship<species>.shp bbox quad and applies
x = 73+L / y = 97+T (the same law as tFLEETROW2_clipbite.py).

MEASURED (port build at HEAD, --dbg-fleet-home class-3 row, 640x480 native so
shot px == guest px — no scale calibration needed, unlike the vendor shots):
  species 19 (composed x -4..140, y 55..119): ink left 8 (41 px exactly ON x=8),
      top 57, right 140, bottom 119 -> x TRIMMED FLUSH at 8, 12 px cut; y not
      clipped (composed top 55 >= 47) and no over-clip.
  species 0  (composed x -5..151, y 48..137): ink left 8 (26 px ON x=8), top
      48, right 151, bottom 137 -> x TRIMMED FLUSH at 8, 13 px cut.
  species 18 (composed x 18..128, y 42..145 — the ONE class-3 lib of 21 that
      does NOT overhang x, tFLEETROW2_clipbite): ink left 18 (ZERO px at x=8),
      top 47, bottom 145 -> x NOT trimmed (correct: nothing to trim, and the
      census would report over-clip if the clip ate pixels it should keep) AND
      y TRIMMED FLUSH at 47, 5 px cut. The y-clip is therefore witnessed on
      its OWN, which species 19/0 cannot do (their tops are below 47).
CONCLUSION: the port's SDL_RenderSetClipRect(fleetRowArtClip(row)) reproduces
the vendor clip on BOTH axes and in BOTH directions (trims when the art
overhangs; keeps every pixel when it does not). Zero art pixels left of x=8 or
above y=47 in all three species. This is the on-screen confirmation of the
F1/F2/F3 law that F3c ported; the F2 user screenshots and this port-side
measurement now agree on the same numbers (flush at guest x 8).
CAVEAT KEPT HONEST: --dbg-fleet-home is INSTRUMENTATION (setFleetForTest), not
a build the player ordered, so this does not by itself close the "player-built
fleet row" witness — the driven run is the separate step below.

## F6 WHY THE DRIVEN WITNESS CANNOT RESEARCH: THE PLAYER'S RES CHANNEL IS 0
### BY VENDOR LAW, AND THE WITNESS NEVER BUILT A LABORATORY (2026-12-12)

MEASURED (scripts/tFLEETROW2_res0_probe.sh, UI run seed 5 species 19, 89
cont-advance turns, --dbg-res on, player study set by CLICKING the advertised
research centre — "ui research study Orbital Structures" in the log):
    owner   turns   sumBkt   maxBkt
    0          89        0        0      <-- the PLAYER
    1          89       29        1
    2..6       89       15        1      (each)
So the earlier 385-turn witness did NOT fail because the study click was
ignored (it was honoured — owner 0 appears in dbg-res at all, which only
happens when the queue is non-idle, since the idle leg `continue`s BEFORE the
print at campaign.cpp:2583) and NOT because UI turns skip research (108
dbg-res lines over 18 turns in a control --ui --resume run proves the
instrument fires on the UI path too). It failed because the player's RES
BUCKET IS ZERO EVERY TURN, so researchProgressAdd(0) = 0 and tech row 0
(cost 50) can never complete.

CAUSE, CITED, AND IT IS NOT A PORT DEFECT: colonyChannel
(campaign.cpp:93-104) grants the +1 kColonyIncomeGrant ONLY on the COMPRESSED
(IND) channel; "The uncompressed RES channel has NO grant: home worlds have
acc 0 and +0x46 == 0 on 157/157 homes, t40 census". The player's home world
therefore yields RES 0 until it BUILDS a RES-producing item, and the only
tech-free one in planitem.txt is Laboratory (RES 1, REQ 255 = none, COST 50).
The AIs' buckets are also near-zero early and only start paying once THEY
build — owner 1's first nonzero bucket is t62, owner 2..6 the same shape.
CONSEQUENCE FOR THE WITNESS: the W1 plan (research tech 0 -> order Shipyard)
is unreachable from a cold start because tech 0 costs 50 RES and the player
earns 0 RES. THE BUILD ORDER MUST BE: Laboratory (tech-free, 50 IND, pays 1
RES/turn) -> then tech 0 completes at ~1/turn -> Shipyard -> Ship. IND income
at a cold home is the kColonyIncomeGrant 1/turn, so the Laboratory itself
takes ~50 turns; budget the pump at 150-400 turns, not 60.
ALSO MEASURED, WORTH KEEPING: the earlier witness's zero-owner-0 dbg-res was
the SYMPTOM of the idle queue, so "owner 0 has no dbg-res line" is a USEFUL
DIAGNOSTIC = the player's study topic is unset; "owner 0 bucket 0 every turn"
= no RES-producing item built. Two different failures, two different fixes.

## F7 WHY THE PLAYER-BUILT FLEET WITNESS CANNOT START AT RESEARCH, AND WHAT IT
### MUST DO FIRST (2026-12-12, tFLEETROW-2-WITNESS — the row STAYS OPEN)

The W1 plan (click research -> tech 0 -> Shipyard -> Ship) is UNREACHABLE from
a cold start, and the reason is a MEASURED INCOME LAW, not a driver bug (F6).
Consequence: the driver's FIRST order must be a RES producer. Measured facts
this iteration, all on the live port build at HEAD, seed 5, species 19,
DISPLAY :97, 640x480:

1. THE PLAYER'S HOME WORLD EARNS ZERO RES. 89 continuous-advance turns with
   the study topic SET BY CLICK (log line "ui research study Orbital
   Structures"): owner 0 bucket 0 add 0 prog 0 on EVERY turn, while owners
   1..6 accrued sumBkt 29/15/15/15/15/16 (max 1 per turn each; owner 1's first
   non-zero bucket is t62). Cause cited in code: colonyChannel
   (rewrite/src/game/campaign.cpp:93-104) grants kColonyIncomeGrant = 1.0 ONLY
   on the COMPRESSED channel (IND); the comment states the uncompressed RES
   channel has NO grant because "home worlds have acc 0 and +0x46 == 0 on
   157/157 homes, t40 census". So the cold home's RES is 0 by the port's own
   cited law, and tech row 0 (cost 50) can never complete there.
2. TWO DISTINCT FAILURE DIAGNOSTICS, worth keeping because they look alike:
   (a) NO "dbg-res ... owner 0" line AT ALL means the player's study topic is
   UNSET — the idle leg `continue`s BEFORE the print (campaign.cpp:2581-2586,
   mayPick = (o != kPlayer) || autoResearch_, and autoResearch_ defaults false
   at campaign.h:1543 with NO setter call anywhere in src/ — the vendor's
   self-managed toggle DAT_0x764ae is a NAMED UNWIRED SEAM).
   (b) owner-0 lines present with bucket 0 every turn = topic set, but NO RES
   PRODUCER BUILT. The 385-turn witness run hit (b) and looked like (a).
   Also: --dbg-res DOES fire on the UI path (108 lines over 18 turns in a
   control `--ui --resume` run), so "no dbg-res in a UI log" is never a
   flag-wiring problem.
3. THE ONLY TECH-FREE RES PRODUCER is Laboratory, planitem index 2:
   IND 0 RES 1 PROS 0 MPOP 0 UPOP 1 COST 50 REQ 255 (extracted/ascend00/
   planitem.txt, name line then numeric line — the columns are IND RES PROS
   MPOP UPOP COST REQ, the trailing 255 is the DELIMITER, NOT a flags byte:
   reading it as flags wrongly suggested Laboratory was a cell-less item).
   It IS offered at turn 0: "ui planlist opts n=5 [0,1,2,20,21]" (measured).
   IND income at a cold home is the compressed grant = 1/turn, so the
   Laboratory itself costs ~50 turns, then tech row 0 at 1 RES/turn is ~50
   more, then Shipyard 240 IND, then tech row 1, then Ship 20 IND: budget the
   pump at 150-400+ turns. Continuous advance runs ~6 turns/s, so minutes.
4. LABORATORY IS NOT A CELL-LESS ORDER despite the trailing 255: picking it
   logs "ui planet pick Laboratory (click a tile)" and the order needs a legal
   cell. ordersWithoutCell (planetview.cpp:390-395, FLAG bit 1, census
   {31,32,33,34,37}) does NOT include it.
5. THE CELL MUST TOUCH AN ACTIVE CELL: placementBlock's 4-way neighbour test
   (planetview.cpp:381-387) returns NoActiveNeighbour otherwise. Measured
   rejection: "ui planet project Amoroso II Laboratory (rejected, cell refuses:
   no active neighbour cell 19 class 4)". At turn 0 the ONLY active cell is the
   home colony base, reported as "ui planet home-cb cell 30 size 3 surf 45".
6. MY TILE-CLICK GEOMETRY IS STILL WRONG AND THAT IS THE OPEN BLOCKER.
   Reusing tPLACE1_witness.sh's centre table (x = 410+col*34-row*34,
   y = 127+col*17+row*17 with the B/C tables copied from that script) over a
   24-px grid on THIS planet produced "ui planet tile 32 selected" for almost
   every click and ids=51 (Cancel only, no BUILD 54) on all 96 clicks — i.e.
   the walk never found a BUILD-eligible tile and, after the first popup opens,
   later clicks are eaten by the popup rather than the tile grid. tPLACE1
   worked because it STOPPED at the first ids=54 and re-clicked that same tile;
   a blind grid sweep over an already-open popup does not reproduce it.
   NEXT SESSION: derive the tile geometry from the app instead of a copied
   table — "ui planet tile N selected" already reports the cell a click hit,
   so a small closed-loop hunt (click, read N, move toward cell 29/31/34 using
   the reported N as feedback) converges without any geometry model. The three
   legal targets are the colony base's 4-way neighbours; cell 24 is class 4
   (rock) and must refuse, which doubles as the negative control.
7. A SECOND, INDEPENDENT FINDING THAT DOES NOT DEPEND ON ANY OF THE ABOVE:
   the clip law itself is now MEASURED ON SCREEN three ways with a negative
   control (F5) — the port trims class-2/3 fleet-row art FLUSH at guest x=8
   and class-3 art FLUSH at y=47, and does NOT over-clip the one lib whose art
   does not overhang. The NEXT ACTION's PASS criterion (flush at x=8, zero ink
   left of the frame, matching scratchpad/tFLEETROW-Enormous-Shot-B.png from
   the ORIGINAL) is therefore SATISFIED on the instrumented row
   (--dbg-fleet-home -> Campaign::setFleetForTest, main.cpp:1331). What is NOT
   satisfied is the stronger form the loop's witness standard asks for: the
   same measurement over a fleet row the PLAYER BUILT. That is the residue, and
   item 6 above is its blocker. The row STAYS OPEN.

## F8 THE LIVE PLAYER-BUILT FLEET-ROW WITNESS PASSES (2026-12-12, tFLEETROW-2-WITNESS)

THE F7 RESIDUE IS CLOSED. scripts/tFLEETROW2_fleet_witness.py now drives the
PLAYER's own clicks from a cold campaign to a fleet row and exits 0
(/tmp/tfr2wA, run wall 244 s, ~818 game turns, seed 5 species 19):
  ui planet project Amoroso II Laboratory (ordered armed cell 24 class 4)
  build complete star 13 item 2 cell 24 owner 0
  ui research study Orbital Structures
  ui planlist opts n=7 [0,1,2,20,21,22,26,]        <- tech row 0 OWNED (22 appears)
  build complete star 13 item 22 cell 45 owner 0   <- the player's Shipyard
  ui research study Interplanetary Exploration
  ui planlist opts n=8 [0,1,2,20,21,22,23,26,]     <- tech row 1 OWNED (23 appears)
  ui planet project Amoroso II Ship (ordered cell 46 class 1)
  build complete star 13 item 23 cell 46 owner 0   <- the player's SHIP
  ui fleet select row 0                            <- the Ships window has a row
THE CENSUS ON THE PLAYER-BUILT ROW (scripts/tFLEETROW2_fleet_census.py over
fleet-empty.png taken BEFORE the ship existed vs fleet-open.png after, so every
differing pixel is something the row drew; 7920 changed px, bbox x 8..481):
  row-0 ART ink: left 8  top 57  right 140  bottom 119
  PASS no art pixel left of x=8; PASS 41 px sit EXACTLY ON x=8 (the flush
  vertical cut the user sees on Large/Enormous rows in the ORIGINAL,
  scratchpad/tFLEETROW-Enormous-Shot-B.png, measured 8.2 there); PASS nothing
  above the band top 47 or below 152; composed box (vendor smship19 class-3
  bbox + the 73/97 origin law) is x -4..140 y 55..119, so 12 px of art are
  TRIMMED FLUSH AT 8 and the right/bottom edges land EXACTLY on the composed
  140/119 (no over-clip). These are the SAME five numbers F5 measured on the
  --dbg-fleet-home instrumented row, now reproduced on a row the player built
  through the real UI chain — the clip law holds on the live path, not just the
  injected one.

THE FOUR DRIVER BUGS THIS RUN FOUND AND FIXED (each cost one run; all are
reusable witness laws, not one-off fixes):
  D1 NEXTTURNCONT (mapchrome.h 557,52-632,82 -> 594,67) lies INSIDE the planet
     screen's PLBUILD panel rect (planetwin.h kPlanetPanels[4] 463,8-632,106),
     so pumping turns with the planet view up TOGGLES THE PROJECT LIST
     open/closed forever and advances ZERO turns (measured: 19 tile walks then
     open/close forever, 0 "ui cont advance" lines). ALWAYS return to the map
     before pumping.
  D2 Escape at the MAP screen QUITS THE CAMPAIGN TO THE TITLE
     ("ui quit cause=escape-key-at-bottom" -> "ui to title"), so a blind
     double-Escape "back to map" kills the run mid-pump (it ended a 50-turn run
     and a 0-turn run). to_map() now Escapes ONE press at a time and re-reads
     the app's own "ui screen A -> B" line between presses, stopping at map.
     A screen-state cache that is not re-read from the log is as bad as blind:
     the first version read a STALE cached screen and quit anyway.
  D3 PLBUILD is a TOGGLE (ui.cpp:2286 projectOpen = !projectOpen) and leaving
     the planet screen clears projectOpen SILENTLY (ui.cpp:1175/1714/2538 set
     it false with NO log line). No counter of the open/close log lines can
     know the state, so ensure_list_open() PROBES: click, require a NEW "open"
     line, and if the click produced a "closed" line instead, click again.
     Blind-clicking PLBUILD when a stale "open" is believed closes the list and
     the following row click hits nothing (the first Shipyard order failed this
     way, not because Shipyard was unavailable — the planlist DID offer 22).
  D4 The tPLACE1 tile-centre law is x = 410 + col*34 - ROW*34,
     y = 127 + col*17 + row*17. Dropping the -row*34 term makes every click
     land on ONE cell (measured: 96 sweep clicks, "ui planet tile 32" on nearly
     all of them, ids=51 Cancel-only everywhere, and the BUILD popup ids=54
     never appeared). With the term restored the BUILD-eligible tile is found
     at (478,331) = cell 24 on the first walk.
  D5 A PLANLIST ROW CLICK ONLY PICKS (ui.cpp:1980 closes the list, no order);
     the ORDER lands on the next CELL click, and the cell must touch an ACTIVE
     cell (planetview.cpp:381-387 four-way neighbour test -> "rejected, cell
     refuses: no active neighbour"). At turn 0 the only active cell is the home
     colony base, so the FIRST order of any campaign must target a neighbour of
     "ui planet home-cb cell N size S surf F". Rejection CLEARS the pick, so
     every order attempt must re-pick its row first.
  D6 --dbg-res owner-0 diagnostics (the F6 pair) were confirmed on the live
     path: before the Laboratory, owner 0 shows bucket 0 every turn; after it
     completes, bucket 2 and "prog" climbing 2/turn to cost 50, i.e. the
     RES-channel law in F6 is what gates the whole chain, measured end to end.
STILL OPEN (the ONLY residue left on this row): the vendor's per-row y-shift
47+106*i is INFERRED (inclusive band height == the measured row pitch, plus one
live row-0 witness). A second row would confirm it, and that needs a VENDOR
capture of a fleet window with 2+ rows (the R1 dosbox rig), not another port
run. The port's own row-1 band is trivially self-consistent and is NOT a
suspected defect.


## F9 tFLEETROW-2-ROW2 PLAN + PREDICTION TABLE (2026-12-12, written BEFORE the run)

TASK (STATE.md NEXT): witness the fleet window's SECOND row on the live port
path — the port-side-checkable half of the last residue on the per-row clip
shift 47+106i (the vendor's own row 1 still needs the R1 dosbox rig).

SETUP: scripts/tFLEETROW2_fleet_witness.py extended with --rows 2: after the
FIRST ship's fleet shot (fleet-open.png = the 1-row baseline), order a SECOND
Ship onto orbital slot 2 (40,285: orbitalSlotHitFor k=((x-13)/70)*5+(y-119)/70
= 2; slot 0 holds the Shipyard, slot 1 holds ship 1), pump to the SECOND
"build complete star N item 23 cell N owner 0", re-open the Ships rail, shoot
fleet-2row.png, click row 1 (300,208) and require "ui fleet select row 1".
SECOND-SHIP FEASIBILITY (checked against the port source, not assumed):
vendorShipLegAllowed = 1 + soleStars(1) - ships(1) + homeBit(1) = 2 > 0
(planetview.cpp:51-80 — orbiters COUNT in the census, tSHIP-ORBIT); Ship
(planitem.txt "0 0 0 0 1 20 1 255") upop 1, pop grows 1+/turn so free-pop
clears; fleetRows() = transit rows then orbiters in ARRAY ORDER
(fleetlist.cpp:23-31) and the player's built ships are BOTH orbiters
(campaign.cpp:1889-1918 orbitStar=s), so ship 2 IS row index 1 and draws at
y = kFleetRowsTop + 106 with clip band y [153,258] (fleetRowArtClip(i)).

SPECIES CHOICE — species 20, NOT 19, because species 20 makes the y-shift
FALSIFIABLE IN BOTH DIRECTIONS on row 1. Declared composed bboxes (anchor
73/97 + rec-3 signed quad, the SAME basis the F5 on-screen measurement
validated — sp19 measured right 140/bottom 119 == composed exactly):
  sp19 composed x -4..140 y 55..119  -> row 1 composed y 161..225: top 161 is
    BELOW band top 153, so "shifted band" and "no clip at all" predict the
    SAME ink top — species 19's row 1 can only witness the x-clip.
  sp20 composed x 2..145 y 41..151   -> row 1 composed y 147..257: the shifted
    band top 153 CUTS 6 px of composed ink. Three hypotheses, three distinct
    outcomes: per-row shift 106 -> ink top EXACTLY 153 (flush cut) and zero
    ink at y 147..152; FIXED band 47..152 -> row 1 draws NO ART AT ALL
    (composed top 147 > 152 clips it away... no: composed BOTTOM 257 vs band
    bottom 152 — a fixed band leaves ink only at 147..152, a 6-px sliver
    STRADDLING the row boundary); NO clip -> ink from 147. sp20 row 0 is also
    a DOUBLE-BITE witness (composed left 2 -> cut at 8, composed top 41 -> cut
    at 47) — sp19 witnessed x only, sp18 y only.
PREDICTED MEASUREMENTS (species 20, class 3, port build at HEAD):
  row 0 (fleet-empty.png vs fleet-open.png):    ink left 8 (cut from 2),
       top 47 (cut from 41), right <=145, bottom <=152, nothing outside band.
  row 1 (fleet-open.png vs fleet-2row.png):     ink left 8 (cut from 2),
       top EXACTLY 153 (cut from 147), right <=145, bottom <=258; ZERO changed
       art pixels at y < 153 (the straddle = FAIL = clip not re-derived per
       row) and ZERO changed art pixels in row 0's band (row-0 invariance).
CAVEAT KEPT HONEST: the declared bbox may carry transparent top padding
(sp19 measured ink top 57 vs composed 55 = 2 px pad), so if sp20's pad is
>= 6 px the row-1 top lands BELOW 153 and the y-BITE is not witnessed (the
no-straddle + no-ink-sliver assertions still hold, and the x-cut at 8 is
witnessed regardless). My python RLE ink-bbox decode disagrees with the
on-screen truth on right/bottom for sp19 (decoded 110/76 vs measured 140/119)
so predictions use the DECLARED bbox, not the decode.
CENSUS: scripts/tFLEETROW2_fleet_census.py gains --row N (band 47+106N ..
152+106N, composed box shifted +106N); the differential for row 1 is the
1-row shot vs the 2-row shot, so every changed pixel is what row 1 drew
(same differential logic as F5/F8; the header ship-count text moves at y~13,
outside both bands; no row is selected between the two shots).

## F10 ROW 1 IS MEASURED: THE CLIP RECT'S PER-ROW SHIFT IS EXACTLY THE ROW
### PITCH, PIXEL-IDENTICAL (2026-12-12, tFLEETROW-2-ROW2 — THE LAST RESIDUE ON
### THE PORT-SIDE CLIP LAW IS CLOSED)

THE RUN (scripts/tFLEETROW2_fleet_witness.py --rows 2 --species 20, exit 0,
run dir /tmp/tfr2row2, 260 s wall, ~835 turns): the driver ordered TWO Ships
(cell 46 then cell 47, both 'build complete star 13 item 23 ... owner 0') and
the Ships window logged 'ui fleet select row 0' then 'ui fleet select row 1' —
fleetRows() puts the second orbiter at visible row index 1 exactly as
fleetlist.cpp:23-31 array-order predicts. SECOND-SHIP FEASIBILITY confirmed
live: vendorShipLegAllowed 1+soleStars(1)-ships(1)+homeBit(1)=2>0 with the
first ship already in orbiters(), and the planlist kept offering item 23
('ui planlist opts n=8 [0,1,2,20,21,22,23,26,]').

SPECIES 20 WAS THE RIGHT WITNESS (the F9 prediction table, computed BEFORE
the run from the declared rec-3 bboxes + the 73/97 origin law): class-3 art
composes at x 2..145 y 41..151, so on row 1 it composes at y 147..257 and the
shifted band top 153 CUTS 6 PX OF REAL INK — the y-shift is falsifiable in
both directions, not merely consistent.

MEASURED (scripts/tFLEETROW2_fleet_census.py --row 0 / --row 1; differentials:
fleet-empty vs fleet-open for row 0, fleet-open vs fleet-2row for row 1, so
every changed pixel is something the row under test drew):
  ROW 0 (fleet-empty vs fleet-open, 9744 changed px): art ink left 8 (33 px
      exactly ON the edge), top 47, right 145, bottom 151 — composed x 2..145
      y 41..151 -> TRIMMED FLUSH 6 px at x=8 AND 6 px at y=47 (the double-bite
      F9 predicted; species 19 could only witness x, species 18 only y).
  ROW 1 (fleet-open vs fleet-2row, 9228 changed px): art ink left 8 (33 px ON
      the edge), top EXACTLY 153, right 145, bottom 257 — composed y 147 ->
      TRIMMED FLUSH 6 px AT THE SHIFTED BAND TOP 153 = 47+106*1. THE
      PER-ROW-SHIFT HYPOTHESIS MEASURED, NOT INFERRED.
  THREE FALSIFIERS, ALL NEGATIVE: (A) a FIXED band 47..152 would leave row 1
      ink straddling y 147..152 — measured 0 px at y 147..152 x<159; (B) row
      0's band repainted when row 1 appeared — 0 px changed inside 47..152
      x<159 between the 1-row and 2-row shots (row 0 is INVARIANT when a row
      is added); (C) no clip at all would paint past band bottom 258 — 0 px at
      y 259..270. THE KILLER: row 1's full ink MASK (text band y 158..173
      x 15..400 excluded symmetrically from both) IS row 0's ink mask SHIFTED
      BY EXACTLY +106, px-for-px identical — 6966 px each, symmetric
      difference EMPTY. The clip rect for row i is y [47+106i, 152+106i] x
      [8, 603] on the LIVE PORT PATH for i=1 as well as i=0.
HONEST SCOPE: this closes the PORT-side per-row shift (fleetlist.h
fleetRowArtClip(row) reproduces band+pitch on two live rows); the VENDOR's own
second row remains unwitnessed (needs the R1 dosbox rig — the vendor's
per-row shift was INFERRED from band-height == measured pitch plus one live
row-0 witness, and this measurement makes the port's reading self-consistent
but is not a vendor witness). R2 (tier-mask law) and R3 (class-0 unwitnessed)
unchanged.

DRIVER LAWS THIS RUN PAID FOR (each cost one full run): (D7) grab()'s
`import` call MUST pass env=ENV — the driver exports DISPLAY=:97 into ENV but
subprocess.run without env= inherits the LAUNCHER's empty DISPLAY, so
'import -window root' fails with "unable to open X server ''", notice_up()
returns False forever, the halt modal (EVENTWIN, modal: swallows ALL input,
ui.cpp:1131) stays up, every later click is inert, and the failure surfaces
60 s later three layers away as 'advertised centre never named row 0' — the
silent-capture failure was only caught because grab() was made LOUD (checks
op.exists + prints import's stderr). (D8) THE HALT LOG-COUNT UNDERCOUNTS: one
'ui cont advance halt' line can queue TWO notices (Laboratory completion
pushes the Scientist Report AND 'Construction of Laboratory is complete',
campaign.cpp ~1839/1853) and notices arriving while the pump is DISARMED log
NO halt at all — so dismissal must be PIXEL-driven (the authoritative
detector) with the halt-minus-dismiss log count only as the grab-failed
fallback; clear_modals() is now pixel-first. (D9) the Ships window
(kFleetWnd 7,7-632,472) COVERS the STATUS rail, so any step leaving the fleet
screen must to_map() before go_planet(), and go_planet()'s success probe reads
the LAST 'ui status select' line, which is STALE from an earlier step — a
fresh to_map() then go_planet() is the only safe order.

## F11 VENDOR-SIDE MULTI-ROW WITNESS FROM BANKED SCREENSHOTS: PITCH 106 AND
### THE x=8 CLIP APPLY TO EVERY ROW, NOT JUST ROW 0 (2026-12-12,
### tFLEETROW-2-ROW2 follow-on — NO RIG NEEDED)
The rig-free route: the banked USER screenshots of the ORIGINAL game
scratchpad/tFLEETROW-Shot-A.png / -Large-Shot-B.png (936x685 DOSBox-X grabs,
header "Chamachies (25 Ships, 12 more allowed)" = species 19) show FOUR fleet
rows. Census script: scripts/tFLEETROW2_vendor_rowcensus.py (calibration
DERIVED in-header: sx = 936/640 = 1.4625 verified against the FLEETWND frame
inner edge in work/r1/fleetrow_verdict.py; sy = (685-17)/480 = 1.3917 from the
DOSBox menu bar, corroborated by the bottom frame landing at guest 472 +/-
frame thickness). A first calibration attempt that used sx for y produced a
spurious pitch of 101.2 — the grab is NOT isotropic; do not reuse that mistake.
MEASURED (image px, calibration-free deltas):
  - Shot A art-band tops 114/262/410/558 — deltas EXACTLY 148,148,148.
  - Shot B tops 93/239/388/536 — deltas 146,149,148.
  - 148 image px / 106 guest px = 1.3962 vs derived sy 1.3917 (0.3%): the
    vendor's row pitch is 106 guest px within measurement error, uniform
    across rows 0..3, measured from the vendor's own pixels — the FIRST
    vendor-side confirmation of kFleetRowPitch=106 (previously port-side only).
  - Per-row art-top offset vs band top [47+106i,152+106i]: Shot A +22.7 /
    +23.0 / +23.4 / +23.7 (monotone +0.33/row = the 0.3% sy drift), Shot B
    +7.6 / +6.5 / +7.6 / +7.9 (+/-1 px noise). SAME offset on every row: the
    vendor repeats the row geometry per row — the premise of the port's
    per-row +106 translation (F10) now has vendor-side support.
  - x-CLIP ON EVERY ROW (new): Shot B's art (composed box left x=-4, class 3)
    renders flush at guest x 8.2 on rows 0, 1, 2 AND 3. The x0=8 clip cut is
    therefore not a row-0 peculiarity — the vendor clips every row at x=8.
    Shot A's class-1 rows start at 27.4 (composed left 27, no clip) — the cut
    appears exactly when the art overhangs, on all four rows.
  - HONEST NEGATIVE: the vendor-side Y-clip BITE is still unwitnessed. All
    rows in both shots are species-19 art whose top sits BELOW its band top
    (offsets +6.5..+23.7), so there is nothing for the band top to cut. A
    vendor y-bite witness needs species 3/9/16/18/20 (class-3 composed top
    < 47) in vendor row >= 1 — rig capture, deferred. Port-side y-bite is
    already measured (F10).
  - Right-edge caveat for reuse: warm name-column text at guest x ~159-163
    bleeds into the hull mask; the census cuts x at 240 image px, and only
    the LEFT edge is a trustworthy clip witness on these shots.

## F12 tFLEETROW-BITE PREMISE CORRECTION + ROUTE CHANGE (2026-12-13, this iteration)
The assignment as written (STATE.md NEXT tFLEETROW-BITE) says: run
scripts/tFLEETROW2_fleet_witness.py on a SCRATCH dosbox-x session started as
species 3/9/16/18/20 to catch the VENDOR row-1 y-bite. PREMISE DEFECT, checked
before spending an iteration: that script drives THE PORT
(rewrite/build/ascendancy, --ui --species N — main() line ~550), not dosbox-x.
Running it as species 3 re-measures the PORT's row-1 clip, which F10 already
measured (species 20 row 1 ink top EXACTLY 153 = the shifted band top). It
cannot produce a VENDOR witness no matter which species it starts as.
A true vendor witness needs a scratch dosbox-x session played to 2 built ships
in the vendor UI (hundreds of vendor turns through xsend) — the expensive
route, and it can only ever confirm/refute ONE species' pixel outcome.
ROUTE TAKEN INSTEAD (cheaper, and GOAL.txt line 2 accepts a cited Ghidra
address as closure evidence): read the VENDOR'S OWN per-row clip arithmetic.
The F1 dest struct (pixptr, x0=8, y0=47, x1=603, y1=152) is a RUNTIME struct,
not file-backed (0x2e8974 - EXPECT_BASE 0x1BF4D8 = 0x12949C, past the 576643-
byte payload), so SOME code writes y0 per row. The fleet row-art call site is
the F5 stop pair 0x50d34/0x50d49 (docs/re/_wip_t434b.md F5). Decompile the
function containing them and read (a) how struct y0 is formed per row and
(b) where the pushed arg_y comes from. Either answer is a cited law:
  y0 = 47 + 106*row  -> the vendor clip band shifts per row (port is right);
  y0 constant 47     -> the shift lives in arg_y and the band does NOT shift,
                        which would make the port's fleetRowArtClip WRONG.

F12a STATIC SITE FOUND (this iteration, Ghidra ascend_restored.bin): the
fleet row-art blit function is FUN_00050d10 (created this session; body 162
B). Disassembly 0x50d10..0x50d9f: entry MOV EBP,EAX / ESI,EDX / EDI,ECX (3
register args); 0x50d2d loads slot word [0x895c2] -> FUN_0001fc34(cache
0x9f10c) -> art lib; 0x50d39 PUSH 0x32 (arg_y=50 CONSTANT), 0x50d41 PUSH 0x41
(arg_x=65 CONSTANT), 0x50d43 SAR EDX,0x18 (sel = hi byte of [ship+0xa7]),
PUSH EAX(artlib), PUSH EBP(dest struct = EAX ARG), CALL 0x5caac at 0x50d49 —
EXACTLY the t434b F5 stop witness (p1=dest struct, p2=artlib, 65/50). KEY
STRUCTURAL FACT: arg_y is a COMPILE-TIME CONSTANT 50 inside the row-draw, so
the per-row shift CANNOT be in arg_y — it must live in the dest struct's
clip rect y0, which is therefore written per-row by the CALLER (or by a
clip-setter between rows). The F1 witness (8,47,603,152) was a 1-ship
window = row 0 only. Next probe: find the caller/loop that builds the dest
struct per row and read its y0 arithmetic; 106 = 0x6a as an immediate near a
[+0x8]/[+0xc] struct store is the signature.

F12b THE VENDOR'S PER-ROW CLIP LOOP IS FOUND AND READ (2026-12-13, static,
Ghidra ascend_restored.bin; functions created this session: FUN_00050d10 at
the t434b blit site, FUN_00032a00 the row loop).
WIRING: the fleet list widget registers its row-draw callback at widget+0x8fa
with FUN_00033458 (a 1-store setter: `*(widget+0x8fa)=cb`, the only writer of
that field in the payload) — call site 0x51d7b: `mov edx,0x50d10 / mov
eax,[edi+0xab] / call 0x33458`, immediately after 0x51d72 `mov word
[widget+0x8c9],0x6a` = THE PITCH FIELD IS SET TO 106 BY THE FLEET WIDGET
ITSELF. 0x51d96 then registers a second callback 0x155c4 via FUN_00033468
(checked below).
THE LOOP (FUN_00032a00, disasm 0x32a00..0x32aa8) builds the blit clip rect ON
THE STACK and advances it per row:
  0x32a0b EAX=[w+8]+1  -> [ESP+4]   struct[+1] = clip x0 = widget+8 + 1 = 8
  0x32a13 EAX=[w+0xc]+1-> [ESP+8]   row cursor y (starts widget+0xc+1 = 47)
  0x32a1b EAX=[w+4]    -> [ESP+0]   struct[+0] = surface pixptr
  0x32a21 EAX=[w+0x10]-1->[ESP+0xc] struct[+3] = clip x1 = widget+0x10-1 = 603
  loop head 0x32a57: MOV AX,[ESI+0x8c9]  (THE PITCH WORD = 106 for the fleet
    widget); AND 0xffff; ADD EAX,[ESP+8]; DEC; -> [ESP+0x10] = struct[+4] =
    clip y1 = y0 + pitch - 1
  0x32a6e CLAMP: if ([w+0x14] <= y1) y1 = [w+0x14]-1 and EBP=-1 (last row)
  0x32a81 selected-row flag: DI (= [w+0x8cd] start row) vs [w+0x8cf] -> ECX
  0x32a92 EDX = item ptr (linked list walk [EBX]/[EBX+4] from [w+0xc7])
  0x32a9a MOV EAX,ESP ; 0x32a9c CALL [ESI+0x8fa]  -> callback gets the RECT
  0x32aa2 AFTER the call: [ESP+8] = [ESP+0x10] + 1  -> NEXT ROW'S y0
  loop bound: row index < WORD [w+0x8c7] (row count), start = [w+0x8cd].
DECODED AGAINST THE t434b LIVE DUMP (the decisive check): the banked struct
MEM_ARTSSHIPS#1_002E8974.BIN = [0x28a4f8, 8, 47, 603, 152, 625] maps field for
field onto this stack frame — pixptr, x0 = 8 (STATSHIPLST X0 7 + 1), y0 = 47,
x1 = 603, y1 = 152 = 47 + 106 - 1 (INCLUSIVE), and [ESP+0x14] = 625. So the
struct the F1 decode read as a constant IS this loop's per-row frame, and
row i's band is y0 = 47 + 106*i, y1 = min(47 + 106*(i+1) - 1, widget bottom-1)
— THE PORT'S fleetRowArtClip(row) = {8, 47+106*row, 596, 106} IS THE VENDOR
LAW, READ FROM THE CODE THAT WRITES IT, not inferred from pitch==height.
The clamp also means the LAST visible row's band can be SHORTER than 106
(bounded by widget+0x14 = the list's bottom), a refinement the port does not
model — see F13 for whether that matters.

F12c THE VENDOR PER-ROW CLIP BAND IS CLOSED BY CODE READING (2026-12-13,
tFLEETROW-BITE) — the pixel bite witness is NO LONGER NEEDED for the law.
GOAL.txt accepts a cited Ghidra address as closure evidence, and the code
that WRITES the per-row clip rect has now been read end to end. THE CHAIN:
 1. THE FLEET WIDGET SETS ITS OWN PITCH: 0x51d72 `mov word [widget+0x8c9],
    0x6a` (106) on the widget at [EDI+0xab], immediately followed by 0x51d7b/
    0x51d86 `mov edx,0x50d10; call 0x33458` — FUN_00033458 is a one-store
    setter `*(widget+0x8fa)=cb` (sole writer of +0x8fa, 21 call sites across
    the widget classes). 0x50d10 IS THE t434b LIVE-WITNESSED FLEET ROW-ART
    BLIT SITE (push 0x32 y / push 0x41 x / sar edx,0x18 / call 0x5caac at
    0x50d49 — byte-identical to the live stop dbg-t434b2-a1). So the widget
    whose pitch word is 106 and whose row callback is the fleet art blit IS
    the fleet list (FLEETWND child STATSHIPLST, windows.txt X0 7 Y0 46).
 2. THE GENERIC LIST WIDGET ROW LOOP FUN_00032a00 (disasm 0x32a00..0x32aa8)
    BUILDS THE BLIT RECT ON THE STACK PER ROW AND ADVANCES IT BY THE PITCH:
      0x32a1b [ESP+0x00] = [w+4]                (struct[0] surface pixptr)
      0x32a0b [ESP+0x04] = [w+8]  + 1           (struct[+4] clip x0 = 7+1 = 8)
      0x32a13 [ESP+0x08] = [w+0xc]+ 1           (struct[+8] row y0 = 46+1 = 47)
      0x32a21 [ESP+0x0c] = [w+0x10]- 1          (struct[+12] clip x1 = 604-1 = 603)
      loop 0x32a57: AX = [w+0x8c9] (PITCH WORD, 106 for the fleet widget),
            0x32a67 y1 = y0 + pitch, 0x32a69 DEC -> y1 = y0 + 106 - 1,
            0x32a6e CLAMP: if [w+0x14] <= y1 then y1 = [w+0x14]-1 (last row
            can be SHORT, bounded by the widget bottom) and stop flag set;
      0x32a9a MOV EAX,ESP; 0x32a9c CALL [w+0x8fa] — THE ROW CALLBACK RECEIVES
            THE STACK RECT POINTER (param_1 of 0x50d10 = EAX = the rect);
      0x32aa2 AFTER the call: y0_next = y1 + 1  (i.e. y0 += pitch exactly).
    Loop bound: row counter from [w+0x8cd] while < [w+0x8c7] (row count).
 3. THE BLITTER CLIPS INCLUSIVE AT THAT RECT — F1 already proved 0x5caac
    treats struct[1..4] as an INCLUSIVE clip rect (5caac.c:33-49, walk stops
    at clipY1 so y1 is drawn).
 4. THE t434b LIVE DUMP IS ROW 0 OF EXACTLY THIS STACK FRAME:
    MEM_ARTSSHIPS#1_002E8974.BIN = [0x28a4f8, 8, 47, 603, 152, 625] —
    pixptr, x0=widget X0+1, y0=STATSHIPLST Y0+1=47, x1=603, y1=47+106-1=152.
    The dump address 0x2e8974 is a STACK address (per-run base 0x1bf4d8 ->
    payload offset 0x12949c > payload size — it was never file-backed), which
    is exactly what "MOV EAX,ESP; CALL cb" produces.
MEASURED LAW (vendor): fleet row i art clip = x [8,603] INCLUSIVE,
y [47+106i, min(152+106i, widgetBottom-1)] INCLUSIVE, pitch word written by
the fleet widget itself (0x51d72, word 0x6a), advance law y0' = (y0+p-1)+1.
THE PORT'S fleetRowArtClip(row) = {8, 47+106*row, 603, 152+106*row}
(fleetlist.h:237) IS THE VENDOR LAW for every visible row (4 visible rows:
max y1 = 152+318 = 470 < the clamp bound, so the bottom clamp never bites
in a 4-row page — port needs NO change; recorded as a named non-defect).
DYNAMIC-PITCH CAVEAT CLOSED: +0x8f6 (the loop's optional pitch callback)
has EXACTLY ONE writer in the payload — a store of ZERO (0x32620
`mov dword [ECX+0x8f6],0x0` in the generic widget init; setter FUN_00033460
exists at 0x33460 but has ZERO call sites) — so the pitch is ALWAYS the
static word; no widget overrides it.
WHAT THIS CLOSES: the F10/F11 named residue "the vendor's y-clip BITE is
unwitnessed — needs species 3/9/16/18/20 in vendor row >= 1". The bite is a
CONSEQUENCE of the rect law (row 1 band top 153 < species-20 composed top
147+106=... art top 147 -> cut at 153), and the rect law is now READ FROM
THE CODE THAT WRITES IT plus the live row-0 witness of the same frame. The
pixel witness on the rig would only have re-measured one species' pixel
outcome of a law already pinned by four cited addresses; the rig capture is
DROPPED as unnecessary. tFLEETROW-BITE's falsifier ("vendor row-1 top lands
at the art top instead -> port wrong") resolves the OTHER way: y0 advances
by the pitch unconditionally at 0x32aa2, so the band top DOES cut row >= 1.
