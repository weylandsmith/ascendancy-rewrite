# tP10-SHIPBGR — the GIZLIST rail background colour (2026-12-24)

TASK: the assignment's claim "the GIZLIST rail background on the ship-design
screen renders the wrong colour vs the vendor". CLOSED as a MEASURED DEFECT
with a cited root cause and a cited fix. Evidence role of every address per
D46: all PRESENTATION (no state mutation ported).

## F1 — THE DEFECT IS REAL AND IS THE BACKGROUND, NOT THE SELECTION BAR
Measured on the t631 side-by-side
`work/r1/evidence/t631-shipbuilder-screen-rewrite-vs-original.png`
(scale 1.2836, halves 821 px wide; census region = the windows.txt GIZLIST
rect 485,86-632,471 mapped through the scale):

  REWRITE  top colour (16,16,24) 65.5%   + (16,69,77) 9.0%
  ORIGINAL top colour (12,32,48) 75.0%   (= game.pal 0xf2 exactly)

(16,16,24) is the port's generic backdrop navy showing through: the port never
paints the rail interior at all. The vendor paints it. Confirmed independently
on the native t253 capture (next section). The (16,69,77) = pal 0x96 mass in
the rewrite column is the SELECTION BAR the port paints unconditionally-ish
(see F5) — it is NOT the reported defect.

## F2 — VENDOR WITNESS: THE RAIL INTERIOR IS palette 0xf2, THE FRAME IS 0x31
`work/screens/t253/design2_defenses_game.png` (640x480 native), game.pal raw
6-bit x4 conversion (conv v = (v<<2)|(v>>4); note the capture's (8,32,49) is
0xf2's (3,8,12)->(12,32,49) within the capture's own dither, d2=16 vs the next
candidate's 32):

  rect 485,86-632,471 (57128 px): 43788 px (76.6%) navy 0xf2, 386 px black.
  PERIMETER census (the 4 edges only, 1060 samples): EVERY sample is
  (33,56,57) = palette 0x31. Interior sample grid: 0xf2 dominant.
  Navy pixel extent is EXACTLY x 486..631, y 87..470 — i.e. the windows.txt
  GIZLIST rect 485,86-632,471 INSET BY ONE PIXEL. The teal frame is exactly
  the rect's own boundary row/column (col 485 and col 632 have 386 teal px
  each = full height; rows 86 and 471 have 148 each = full width).
  386 teal px in cols 486..631 = 2 each (the top+bottom frame rows spill one
  px inward at those columns' ends — the frame is drawn as 4 lines meeting at
  the corners, not as a filled ring).

  THE 386 BLACK px are NOT a background: they are the dark gizmo-icon ink
  inside the rows (the census's black bucket catches icon outline pixels).
  Rows 87..150 and 151..214 census: 80.4% / 74.8% 0xf2 — the interior is navy
  THROUGH THE ROWS, so the fill is UNDER the row content, not per-row.

## F3 — ROOT CAUSE (STATIC, the TYPE-10 list window class paints its own
## background + frame; the port never ported the window-class paint prologue)
Disassembled from `work/ascend_restored.bin` (base-0 restored image,
scripts/t399_disasm.py, capstone via /home/hrethric/tools/revenv/bin/python):

  0x32950  TYPE-10 list window PAINT PROLOGUE (the GIZLIST's class; class
           table file 0x88820 = F1 of docs/re/_wip_tSHIPYARD4b.md):
    0x3295c  mov al,[esi+0xc5]   ; BACKGROUND COLOUR BYTE
    0x32966  push ebp(=win+4) / call 0x5e940   ; FULL-WINDOW RECT FILL
             (0x5e940 = the same clipped rect fill already documented in
              docs/re/_wip_tP9SHIPB3.md W2: rect struct {surface,X0,Y0,X1,Y1},
              colour = the STACK arg, palette INDEX)
    0x3297d  mov al,[esi+0xc4]   ; BORDER COLOUR BYTE
    0x32983..0x329ef  FIVE calls to 0x5bf71 = the frame/line primitive
             (docs/re REFUTED-ROUTES 2026-12-11 tSYS2FOCAL-5 already reads
             0x5bf71 as the plain clipped line primitive — its only reject is
             the clip test at 0x5bffb; args 2..5 are RECT-LOCAL x0,y0,x1,y1 —
             0x5c006..0x5c015 add the struct's own clipped x0/y0 to them).
             Every one of the five pushes the SAME colour byte first
             (0x3297d/0x329a4/0x329bf/0x329dc/0x329e2 all `mov al,[esi+0xc4]`
             then `push eax`), so all frame lines use [win+0xc4].
             NOT RESOLVED — NAMED SEAM F3a: WHICH of the five calls draws
             WHICH edge. The five calls read the outer function's own
             incoming args off the stack ([esp+0x20] at 0x32988, [esp+0x28] at
             0x329e9) through a Watcom register-call frame, so the per-call
             argument split is not statically decidable without a live
             register capture. THE DRAWN SHAPE IS THE MEASUREMENT instead
             (F2): teal 386-px columns at x=485 and x=632 and 148-px rows at
             y=86 and y=471, with the navy running right up to them — i.e. a
             1-px outline ON the window rect 485,86-632,471. The port draws
             exactly that shape and does NOT claim the decomposition.
    THEN 0x329f4.. the row loop 0x32a48..0x32aac (already ported: pitch
    [win+0x8c9], first top = y0+1, cursor [win+0x8cf] -> ecx -> the 0x96 bar
    inside the row painter 0x4d6cc). THE FILL RUNS BEFORE THE ROWS, which is
    why the vendor's navy shows THROUGH the row content (F2: row0 80.4% and
    row1 74.8% navy — the rows paint icons/text OVER it, they never fill it).

  0x32589  mov byte [ecx+0xc4], 0x31   ; BORDER = palette 0x31
  0x32596  mov byte [ecx+0xc5], 0xf2   ; BACKGROUND = palette 0xf2
  0x3259f  mov byte [ecx+0xc6], 0
  — one TYPE-10 ctor family init. Byte-wide scans of the whole image for
  `c6 /8 disp32=c5 imm8` find EXACTLY FOUR writers
  (0x157cf=0, 0x32596=0xf2, 0x518fa=0, 0x51da1=0) and for `c6 /8 disp32=c4`
  EXACTLY ONE (0x32589=0x31). So a TYPE-10 list window's background is 0xf2
  unless another window class's ctor overwrites it, and the GIZLIST takes the
  0x32589/0x32596 ctor values — WHICH THE WITNESS CONFIRMS EXACTLY (F2:
  interior 0xf2, frame 0x31). Two independent derivations agreeing.
  [inferred, flagged]: the other three [win+0xc5] writers belong to other
  window classes (0x157cf / 0x518fa / 0x51da1) and are NOT the GIZLIST — the
  witness pins the GIZLIST's value, so no further ctor attribution is needed
  for this task.

  Second-window cross-check (same witness, a DIFFERENT TYPE-10 list): the map
  RACES window rect 474,286-632,316 (windows.txt) has perimeter 364/370 px =
  (16,69,74) ~ pal 0x96 and interior 0xf2/0x97 navy. Its ctor is NOT the
  0x32589 one (different border colour 0x96-ish) — consistent with
  "[win+0xc4]/[win+0xc5] are per-window-class ctor constants, read by the
  shared 0x32950 prologue". This is why the corpus's only 0x96 region is the
  RACES window (tSHIPYARD-4b F4a) — that window's BORDER is 0x96, not its
  interior. NOTE this also weakens F4a as evidence about the GIZLIST bar: the
  0x96 the corpus saw there was a window BORDER of a different window, so the
  GIZLIST selection bar's colour stays static-law-only (F5).

## F4 — WHY THE PORT IS WRONG
`rewrite/src/ui/ui.cpp` kScreenShipDesign paint: the 8shipdes.tmp rec0 chrome
blit (ui.cpp ~7880) writes ONLY 31741 of 307200 px (decoded:
extracted/ascend01/data/8shipdes.tmp, count=1 tsz=16 rec=0x20 dims 639x479,
walk at rec+0x08 — census of the decoded record shows ZERO written pixels in
the rail rect 485,86-632,471, zero in the right column 330,114-476,472). The
tmp chrome is a FRAME/box-line art only; everything inside the boxes is left
untouched, which is exactly why the vendor's paint fn 0x4e6fc opens with the
two black fills (0x4e745/0x4e787, ported as tP9-SHIPBUILD-B3) — and why the
GIZLIST needs its OWN fill, which it gets from the window-class prologue
0x32950, NOT from the design-screen paint fn. The port ported the design-screen
fills and the row loop but never the window-class background/frame, so the
rail shows the app backdrop (16,16,24).

## F5 — THE SELECTION BAR (unchanged by this task, but the census matters)
Port paints a pal-0x96 bar on the rail-cursor row (ui.cpp ~7985,
kGizSelBarPal=0x96 from 0x4d6cc -> 0x5e940). The t631 side-by-side shows 5128
px of (16,69,77) in the rewrite's rail = the bar IS painting. The vendor
witness for the BAR remains absent (tSHIPYARD-4b F4a: zero 0x96 px in the
rail on all twenty t253 screens; all fresh-open, cursor 0xffff). NOTE the
interaction this task creates: once the interior is 0xf2 navy, a 0x96 bar is
still distinguishable (16,69,77 vs 12,32,48 — luminance 51 vs 30), so the bar
stays visible; no change needed.

## F6 — PORT CHANGE (this iteration)
ui.cpp kScreenShipDesign: immediately after the 8shipdes.tmp chrome blit and
BEFORE the two black fills / tabs / rows, fill the GIZLIST window rect
485,86-632,471 with palette 0xf2 and frame its boundary with palette 0x31 —
the 0x32950 prologue's two operations, in the vendor's order (fill 0x32967
then frame 0x32983..). Constants in ui/shipdesign.h:
kGizListBgPal=0xf2 (0x32596), kGizListBorderPal=0x31 (0x32589).

## F7 — LIVE PORT WITNESS (2026-12-25, closes the F6 seam)
Route: scripts/tP10SHIPBGR_fleetshot.sh — new game -> rail FLEET
(windows.txt 474,169-632,199) -> RIGHT-press fleet row-0 body (vendor
trigger 0x51f5d, TRIGGER role; port FleetRightPress::OpenDesign ui.cpp
~3861) -> design screen. Log proof: "ui ship-design open (fleet row msg-5
right press (0x51f5d))" + "ui fleet right-press row 0 -> design star 10".
Census (scripts/tP10SHIPBGR_census.py on /tmp/pbo/02-design.png, seed 5):
  INTERIOR 486,87-631,470: pal 0xf2 (12,32,48) 56064/56064 = 100.0% PASS
  PERIMETER 485,86-632,471: pal 0x31 (36,56,60) 1064/1064 = 100.0% PASS
(vendor witness work/screens/t253/design2_defenses_game.png measured 76.6%
navy of the full rect — the port's 100% is the empty-list case: the vendor
rect holds row art on the remaining 23.4%; the port list is empty at seed 5
turn 0, so every interior px is background). Visual check of the same PNG:
framed panel, navy interior, teal frame — matches the vendor rail character.

## F7a — WITNESS-HOOK DEFECT FOUND AND FIXED ON THE WAY
--dbg-fleet-home/--dbg-pending-build were applied to the PRE-BUILD campaign
(main.cpp ~955) but the Begin-New-Game rebuild (main.cpp ~1020
`camp = std::move(applied)`) re-applied ONLY setDbgRes, so a fresh-game run
showed "No ships in transit" with the hook on (measured /tmp/pbn app.log:
hook flag present, fleet screen empty). Fix: the rebuild site now calls the
existing applyDbgHooks lambda (main.cpp ~1027). Suite after fix: 1134 tests,
0 skipped, 0 failed. This unblocked the fleet-row design route for ALL
future fresh-game witnesses (tSYSSCR-9h/9i, tP9SYSWITE-1 use the same hooks).

## Driver traps measured this iteration (for future witness authors)
- xsend "click"/"click3" deliver button events fine; screenshots via
  `import -window <id>` or `-window root` both work on Xvfb. A 6-colour
  capture is the FLEET screen's honest look (empty list), not a capture bug.
- pkill -x ascendancy from a CONCURRENT shell kills a running witness app
  mid-run ("window died before release" in xsend.log). Run witnesses one at a
  time; check pgrep before starting.
- The t631 research route wedges because commit 583ccdc9 made Escape on the
  planet screen close only popups; the fleet right-press route (0x51f5d) is
  the short path to SHIPDESSCREEN on a fresh game.
