
# tSYS2-FRAME WIP — D43 item (1): "Frame is missing around the buttons in the upper right" (2026-12-05)

## F1 — SITTING CHECK (pre-task, mandatory)
live-timeline.jsonl mtime 2026-12-05 14:22; tail 3 MB = 127 records, max_turn
1086 == the ring banked max; watch.log tail 14:22:52 all t=1086; rig pid
2836775 idling at title. NO new sitting -> r1_t85g_sitting.py RUN ANYWAY per
the instruction (output = the same t<=1335 sitting set, no new sitting); the
STATE.md assignment tSYS2-FRAME stands.

## F2 — THE DEFECT MEASURED (scripts/tSYS2frame_attr.py, offline on the t338
## live capture work/r1/dbg-t338-20261107-224027/10_state16_screen.png + the
## decoded 16battle.shp/tmp planes via tools/shp_pngdump; palette law
## (v<<2)|(v>>4) per _wip_tSYSSCR1 F5/F9)
Per-rect pixel attribution of every state-16 button rect (FACE record at
rect+record bbox / .tmp backdrop / black / OTHER):
  Pass    1290 face +  74 OTHER(navy 12,32,48)   rect 479,55-522,85  (1364 px)
  Repeat  1282 face +  74 OTHER(navy)            rect 531,55-574,85
  Auto    1282 face +  74 OTHER(navy)            rect 583,55-626,85
  MyItems  759 face + 1411 OTHER(navy 1303 + green text 80)  479,103-548,133
  OtherItems 2070 face + 100 OTHER(navy)         557,103-626,133
  (control group, the LOWER console the user did NOT complain about:
   BATROTLEFT 420 face + 45 OTHER; RECENTER 900+61; TOGGRID 231+730 maroon
   well (the t425c swap, already ported); ABANDON 1133+1037 navy)
BACKDROP PAINT MAP over the rail x474..632 (16battle.tmp rec0, per y-band):
  header y0..50            painted     0 /  8109
  button row 1 y55..85     painted     0 /  4929
  gap 86..102              painted     0 /  2703
  button row 2 y103..133   painted     0 /  4929
  gap 134..141             painted     0 /  1272
  BatListWnd y142..394     painted     0 / 40227
  gap 395..402             painted  1270 /  1272   <-- backdrop DOES paint
  console row 1 y403..433  painted  1085 /  4929
  gap 434..441             painted  1270 /  1272
  console row 2 y442..472  painted  1798 /  4929
=> THE USER'S DATUM IS EXACTLY THE BACKDROP HOLE: the .tmp chrome paints the
   LOWER console bezels (y395..472) and NOTHING in the upper rail (y0..141),
   yet the live capture shows a full chrome/bevel grid there. Row-map of the
   live capture y52..137 x474..632 (N=navy(12,32,48) .=black #=other):
   the button rects are solid navy wells and the GUTTERS (x474..478,
   x523..530, x575..582, x627..632, and every row above/below/between the two
   button rows) are CHROME COLOURS (85,125,125)/(77,113,117)/(125,182,182) =
   pal56/55/99 bit-replicated bevel ramp, NOT black. The port paints the .tmp
   (zero there) over the kBg clear, so its upper rail is FLAT — the missing
   frame IS the unpainted upper-rail chrome.
## F3 — CANDIDATE: THE THREE UNCONSUMED 173x141 RECORDS
16battle.shp k10/k11/k19 are 173x141 and are consumed by NO state-16
SHAPEFRAME (max FR=18) — _wip_tSYSSCR1 F6b named them unconsumed candidates.
173 x 141 vs the upper rail region x466..638 (173 px) x y0..140 (141 px) is an
EXACT size match for the header + two button rows + gutters. FIT TEST FOLLOWS.

## F4 — THE MISSING FRAME IS 16battle.shp RECORD 10, BLIT AT SCREEN (466,0)
F6b's three unconsumed 173x141 records k10/k11/k19 fit-tested against the t338
live capture (scripts/tSYS2frame_fit.py + tSYS2frame_k10.py, numpy exact-colour
fit, palette bit-replication (v<<2)|(v>>4), button-rect INTERIORS excluded
because the face records overlay them):
  k10 best origin (466,0)   exact 13445/13821 painted px = 0.9728
  k11 best origin (466,0)   exact  4508/6557           = 0.7438  (loses)
  k19 best origin (466,0)   exact  2976/6061           = 0.4910  (loses)
  16battle.tmp rec0 over the same region: paints 0 px (control, F2)
Sharpness (hit counts, +-2 px around (466,0)): 13445 at (0,0) vs 5411/5365 at
+-1 px, 2699/2035 at +-2 — a 2.5x cliff per pixel: THE PLACEMENT IS (466,0),
NOT a soft optimum. A full-canvas coarse sweep (-100..640 x -100..480 step 6)
for k11/k19 also returns (466,0) as their best, i.e. k10 is the ONLY record
that fits the upper rail, and k11/k19 fit NOTHING on the canvas in this screen
state (k19 coarse best (466,339) 0.107 = noise) — they are chrome for OTHER
states/modes, NOT state 16's (F6b's "candidates for BatListWnd content art" is
REFUTED: list-region fit k10 0.052 / k11 0.096 / k19 0.107 = noise).
RESIDUAL ANATOMY (k10 @ (466,0), the 376 painted-but-mismatched px): bbox
y10..33 x482..629, live colours (0,170,81) x82 = the pal19 header NAME text,
(255,255,255) x75 = the white spectral-class line, (255,73,85)/(255,40,56)/
(255,105,117) = the SUN DISC (tSYSSCR-7c suns.shp law), (12,32,48) x54 = the
owner-emblem well. ALL of it is the DYNAMIC HEADER BAND (tSYSSCR-1 F12/F13
measured: name x515..546 y10..18, class x515..562 y19..31, sun disc x482..495
y15..28, emblem x615..629 y10..34) painted OVER the chrome. And the 194 live
chrome px k10 does NOT paint are bbox y11..33 x482..628, colours navy 137 +
white 42 — the same header band. => k10 EXPLAINS 100% of the upper-rail chrome
px outside the dynamic header band: 13899 live non-black px there, 13445 exact
matches + the 376+194 in the header band = zero chrome px unexplained.
LAW (measured, this iteration): THE STATE-16 UPPER RAIL CHROME (header band +
the Pass/Repeat/Auto row + the My^Items/OtherItems row + every gutter between
and around them, x466..638 y0..140) IS 16battle.shp RECORD 10 BLIT AT (466,0),
painted BEFORE the button faces and the header text (the faces fit 1290/1364
ON TOP of it; the header band overpaints it). The 16battle.tmp rec0 backdrop
paints ZERO px in y0..141 (measured per y-band: header 0/8109, row1 0/4929,
gap 0/2703, row2 0/4929, gap 134..141 0/1272) and DOES paint y395..402
(1270/1272) + the console rows — so the two chrome records are DISJOINT and
their relative order is unobservable; the k10 order law is the face/text
overpaint. THE PORT'S DEFECT IS EXACTLY THIS: ui.cpp paints the .tmp rec0 and
then the faces straight onto the kBg clear, so the upper rail has NO frame —
the user's "Frame is missing around the buttons in the upper right".

## F5 — k10 GEOMETRY/PLACEMENT LAW (scripts/tSYS2frame_footprint.py +
## tSYS2frame_bbox.py, offline)
k10 painted footprint = x0..172 y0..140 (ALL 173 columns painted in rows
0..6, 50..54, 134..140 — the full-width rails; the button rows keep only 33-41
painted px/row = the inter-button gutters + outer margins; rows 7..49 = 100-114
px = the header band chrome + its black text well). AT ANCHOR (466,0) that is
screen x466..638 y0..140 — EXACTLY the upper rail (header band y0..50, button
row 1 y55..85, gutter y86..102, button row 2 y103..133, gutter y134..141) and
it does NOT touch the field (field is x7..465; k10's leftmost painted column
is screen x466).
OVERLAP WITH THE .tmp BACKDROP IS ZERO PIXELS (measured over x466..638 y0..140:
0 px painted by both) — the two chrome records are DISJOINT, so their relative
paint order is UNOBSERVABLE from this capture; the observable order law is
k10 UNDER the button faces and UNDER the dynamic header band (the 376
mismatched px are exactly the header band's name/class/sun/emblem, F4).
HEADER QUAD (scripts/tSYS2frame_bbox.py, the shp.cpp:176-179 bbox-diff law
read straight off the container): k10 L=0 T=0 R=173 B=141 (dims 174x142, the
decoder's walk yields 173x141 as tools/shp_pngdump reports) — L/T ZERO means
the blit ANCHOR IS THE CONTENT CORNER: blitShape(ren, lib16battle_shp, 10,
466, 0) needs no bbox offset (contrast k7 MyItems L=3,T=1 and k8 ABANDON L=2,
T=1 which is why F13 needed the +left/+top correction).
k11/k19 (the other two 173x141 records) share the same quad L=0,T=0 and fit
NOTHING on the canvas in state 16 (coarse full-canvas sweep best 0.69 / 0.11
at (466,0)/(466,339) vs k10 0.9728) — they are chrome for another state/mode;
F6b's "candidates for BatListWnd content art / the header emblem" is REFUTED
(list-region fit 0.05-0.11 = noise).

## F6 — THE TWO CHROME RECORDS TILE THE RAIL EXACTLY (scripts/tSYS2frame_tiling.py)
Divider columns x466..473 (the field/rail split), full height, per 20-row band:
live non-black 168/168 px per band y0..140 = k10 paints 168/168 EXACT-COLOUR
(168/168 match) and the .tmp paints 0; from y141 down the .tmp paints and k10
does not (k10 rows painted y0..140, tmp rows painted y141..478, OVERLAP ROWS
ZERO). UNION EXACT-COLOUR AGREEMENT OVER THE WHOLE DIVIDER COLUMN BAND:
3824/3824 = 1.0000. => THE STATE-16 CHROME IS EXACTLY TWO RECORDS:
16battle.tmp rec0 (y141..478) + 16battle.shp k10 at anchor (466,0) (y0..140),
disjoint, together 100% of the rail chrome including the divider column the
port currently draws as an invented kLane(120,120,120) vector line.
PORT DEFECT INVENTORY (all measured, all state-16):
 (a) NO upper-rail chrome at all — ui.cpp:2030 blits the .tmp (which paints
     ZERO px in y0..141, F2 band census) and everything else lands on the
     kBg clear; the user's "frame is missing around the buttons in the upper
     right" IS this hole (the button WELL px (12,32,48)=pal242 x74/rect that
     attribution found as OTHER is part of k10's painted well field).
 (b) ui.cpp:4057-4061 draws an INVENTED kLane(120,120,120) viewport rect at
     x6..466 y6..473 — the live capture has ZERO (120,120,120) px on all four
     edge segments (x=6 top3 (36,56,60)/(48,48,48)/(40,65,69); x=466 top3
     (81,81,81)/(89,89,89)/(69,105,109); y=6 top3 (28,28,28)/(12,12,16)/
     (24,48,40); y=473 top3 (85,125,125)/(77,113,117)/(97,97,97) = the .tmp
     frame colours). The real divider is the chrome column x466..473 painted
     by k10 (y0..140) + the .tmp (y141..478).

## F7 — PORT-COMPOSITE CHECK (scripts/tSYS2frame_composite.py, THE FIX MEASURED)
Composites exactly what ui.cpp paints on the upper rail (the .tmp backdrop,
which paints ZERO px there, + the button faces at their windows.txt rects with
the F13 bbox offsets) against the t338 capture, region x466..638 y0..140,
planes decoded by the CURRENT library (tools/tframe_dump.cpp — the stale
tools/shp_pngdump binary predates the tA1 bbox-diff dims law and reports k10
as 173x141 where the library computes 174x142; re-decoded, the fit IMPROVES
0.9728 -> 0.9734):
  BEFORE (faces only, no chrome)                 exact  9880/24393 = 0.4050
  AFTER  (k10 chrome + faces)                    exact 23325/24393 = 0.9562
  BEFORE, dynamic header band y10..33 excluded   exact  8734/20841 = 0.4191
  AFTER,  dynamic header band y10..33 excluded   exact 20499/20841 = 0.9836
The AFTER residual OUTSIDE the dynamic header band is 292 px, bbox
y107..131 x484..517, live colours navy (12,32,48) x184 + the pal19/18/17/16
GREENS x108 — that is the MyItems WIDE FACE's own content (the k7 emblem/glyph
the port draws from record 7; the port's composite draws k9+k7 there, so the
residual is the FACE content difference, NOT the frame). 35 px left unpainted
(navy inside the k7 well bbox y117..131 x493..506) — same face-content seam.
=> THE FRAME DEFECT IS CLOSED BY THE k10 BLIT: 0.4191 -> 0.9836 exact on the
chrome the user complained about; the residual belongs to the k7 MyItems glyph
seam (already named in _wip_tSYSSCR1 F9 "residual mismatch = the dynamic
MyItems emblem glyph"), not to the frame.

## F8 — NO RIGHT-EDGE REGRESSION (scripts/tSYS2frame_rightedge.py)
k10 is 174x142 so at (466,0) it covers x466..639 y0..141 — the right columns
x633..639 are the OUTER FRAME BAND the .tmp paints for the full height.
MEASURED: over y0..141 the .tmp paints ZERO px in x630..639 (its top rows are
unpainted there), k10 paints 114..142 px per column and matches live 100% of
them (x633/634/638/639: 142/142 EXACT). OVERLAP BETWEEN THE TWO RECORDS OVER
THE WHOLE REGION IS ZERO — no overwrite, no regression; the union is the whole
rail chrome.

## PORT (landed this iteration)
rewrite/src/ui/sysview.h: kSysRailFrameRec=10 / kSysRailFrameX=466 /
kSysRailFrameY=0 (measured constants + the citation block).
rewrite/src/ui/ui.cpp state-16 paint: (1) the k10 blit added IMMEDIATELY after
the .tmp backdrop blit and BEFORE the console faces + header text (the
observable order: chrome under faces/text); (2) the t410 INVENTED
kLane(120,120,120) viewport rect at x6..466 y6..473 REMOVED (clip kept) — zero
(120,120,120) px exist on ANY of its four edges in the vendor capture (x=6 top
colours (36,56,60)/(48,48,48)/(40,65,69); x=466 (81,81,81)/(89,89,89)/
(69,105,109); y=6 (28,28,28)/(12,12,16)/(24,48,40); y=473 (85,125,125)/
(77,113,117)/(97,97,97)) and its right edge sat ON the divider chrome column
that k10 (y0..140) + the .tmp (y141..478) paint 3824/3824 EXACT — the grey
line was overwriting measured vendor chrome.
PINS: tests/test_sysview_t410.cpp sysview_rail_frame_tsys2frame (the record
identity + left/top==0 anchor + full-width gutter rows + ZERO paint inside all
five upper button rects + the divider column fully painted + the .tmp paints
ZERO px of the k10 region = the tiling law, all against the REAL 16battle.shp/
.tmp) + sysview_rail_frame_wiring_tsys2frame (the blit stays wired between the
.tmp backdrop and the faces, gated to kScreenSystemView; the kLane rect stays
removed). SUITE 781/0 (779 before the two pins).
NAMED SEAMS left open by this iteration: (a) the k7 MyItems wide-face glyph
residual (292 px, F7) — the DYNAMIC emblem glyph tSYSSCR-1 F9 named; (b) the
header band y10..33 (name/class/sun/emblem) is painted by the port's own
header code, unchanged here; (c) k11/k19 (the other two 173x141 records) fit
NOTHING in state 16 — their state is unidentified, NOT needed for D43-1;
(d) the port screenshot-vs-vendor live comparison was NOT run (no scripted
star-click entry into the port's system view); the composite check F7 is the
paint-path measurement this iteration ships on.

## F9 — RECORD-IDENTITY DISCRIMINATOR + MUTATION PROOF OF THE PINS
(tools/tframe_ident.cpp, decoded with the CURRENT libascend_core, not the stale
tools/shp_pngdump plane: k10/k11/k19 are all 174x142)
  record  painted  8 gutter rows  px inside the 5 button rects  divider x466..473
  k10     14132    1384           0                             1136
  k11      6868     907           496                           1136
  k19     10712     907          4340                           1136
=> "some 174x142 record" is NOT the law. k10 is the only one of the three that
paints NO pixel inside a button well and fills all eight full-width chrome rows
(8 rows x 173 px = 1384). Both discriminators are asserted in
sysview_rail_frame_tsys2frame, plus CHECKs pinning the constants themselves
(rec==10, x==466, y==0).
MUTATION CAMPAIGN 5/5 CAUGHT (each mutant applied to a pristine snapshot copy,
rebuilt, `run_tests rail_frame`, then restored UNCONDITIONALLY and md5-verified
against the pristine hash — mutation-campaign skill rules 8/11; after-restore
suite 781/0 and `git status --porcelain` clean):
  M1 rec 10 -> 11                       CAUGHT, 7 checks (identity discriminators)
  M2 x  466 -> 464                      CAUGHT, 17 checks (sharp +-1px optimum)
  M3 blit guard -> `if (false && ...)`  the FIRST wiring pin MISSED this — a
      text-order grep cannot see a dead guard. Pin rewritten to assert the call
      exists EXACTLY ONCE, that the immediately-preceding `if (` guard contains
      `screen == kScreenSystemView` + `kLibs[6].count() > 10`, and contains no
      `false`, no `!`, no `//` -> CAUGHT, 1 check (line 558)
  M4 blit call deleted outright         CAUGHT, 5 checks
  M5 invented grey viewport rect RESTORED (SetRenderDrawColor(kLane) +
      RenderDrawRect(ren,&vf) re-added after the clip)  CAUGHT, 2 checks
LESSON (banked to the mutation-campaign skill): a grep-style wiring pin must
assert the GUARD is live, not merely that the call's text sits in the right
place — deleting the call is caught by any grep, neutralising it is not.
