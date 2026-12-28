# tP18-HOTFACE-RACECONTROLS — do the RACECONTROLS slots have a hover face?

Task tP18-HOTFACE-RACECONTROLS (2026-12-28), assigned by STATE.md NEXT ACTION as
the next unmeasured hover surface after tP17. Question from tP15 F18(a): the
RACECONTROLS strip and its seven RACEnCONTROL sub-slots are TYPE 3 (a third
vtable, not the TYPE 0/TYPE 25 families the 242->150 fill law and the SHAPEFRAME
well law were measured on), so the flat-fill arm is NOT transferable by class —
does this surface have a hover face at all, and by what mechanism?

## F0 TASKING GEOMETRY CORRECTION (windows.txt verbatim, measured this iteration)
The tasking placed the rows at "roughly y=50..290 x=474..632 ... right above the
Intelligence row" citing a t436 sighting of "four large circular race portraits".
That is the WRONG surface — those are the RACE_1..RACE_7 rail rows (windows.txt
ln725..826, TYPE 6, STATE "1 7", rect 474,7-632,271, SHAPEFRAME -1), which are
rail buttons, not the RACECONTROLS strip. The strip's OWN record (ln415-435):

    TYPE 3  NAME RACECONTROLS  PARENT COSMOSWnd  STATE 3 1 7 13
    X0 474 Y0 442 X1 632 Y1 472   SHAPEFRAME 19   SENDMESSAGE 62  NUMCONTROLS 7
    RACE1CONTROL 1  479 449 495 465 0 20      RACE5CONTROL 16 567 449 583 465 0 40
    RACE2CONTROL 2  501 449 517 465 0 25      RACE6CONTROL 32 589 449 605 465 0 45
    RACE3CONTROL 4  523 449 539 465 0 30      RACE7CONTROL 64 611 449 627 465 0 50
    RACE4CONTROL 8  545 449 561 465 0 35

So: 17x17 px slots on a 22 px pitch (5 px dead gaps at 496-500, 518-522, ...),
y449-465, INSIDE the strip 474,442-632,472 — the sidebar BOTTOM, BELOW the
Intelligence row (303-333) and the map control rows (364-394, 403-433). The
sub-rect fields parse as `bit x0 y0 x1 y1 ? shapeframe` and the shapeframe
column 20/25/30/.../50 is the +0 member of the t425b face family (base 20+5i).
COROLLARY FOR THE MEASUREMENT: STATE contains 1, so the strip is ALREADY on
screen on the map screen the production session sits on — this surface needs
ZERO clicks, motion only. That is a strictly safer protocol than tP17's (which
needed one click to open screen 7) and it removes the screen-7 z-order question
entirely. Overlap census over the strip rect (parsed all 132 records): on
screen 1 the only windows overlapping 474,442-632,472 are RACECONTROLS itself
(ln415) and EXITTODOS (ln153, 159,440-477,470 — x-disjoint, ends at 477 vs the
strip's 474 and its own x1=477 < 479 = slot 1's x0, so no slot is shared).
ABANDON (479,442-548,472) and RECENTER (596,442-626,472) overlap the strip's
band but are STATE "1 16" (BatModeWnd screen 16), NOT screen 1 — so on the map
screen nothing can paint over the slots.

## F0b MECHANISM HYPOTHESES (all four must be distinguishable from one frame pair)
The slots are NOT flat navy fills, so a navy->teal count alone would miss every
mechanism but the first. t425b FACE FAMILY LAW (docs/re/_wip_t425.md F5, census
scripts/t425b_face_census.py over extracted/ascend01/data/1starmap.shp): slot i
owns FIVE records at base 20+5i — +0 16x16 dark tone, +1 16x16 brighter tone,
+2 17x17 dark+idx103 OUTLINE, +3 17x17 brighter+outline, +4 16x16 GREY neutral.
The vendor paints +2 (visible) / +4 (filtered) per the help text (help.txt
ln370-373, HELPINDEX rcontrol). Candidate hover mechanisms:
  H1 flat fill swap 242 navy -> 150 teal (the tP14/tP15/tP16 rail law)
  H2 well swap to hot idx 150 or the [win+0xab]==-1 arm 202 purple (tP15 law)
  H3 brighter-tone member swap: +2 -> +3 or +4 -> +1, i.e. a LUMINANCE change
     with the SAME hue (t425b measured visible 82.8..149.8 vs hidden 23.2 mean
     lum — this is invisible to a palette-membership census)
  H4 outline on/off (idx103 appears/disappears at the slot edge)
  H5 NO HOVER FACE (the honest negative; the strip is a filter toggle row, and
     its visible/filtered state is already the "lit" state — a hover face would
     be redundant with the filter encoding)
Instrument scripts/tP18RACECTRL_census.py reports per slot: n242/n150/n202
palette counts (L1<=6 for the live x11 drift), DIFF px vs the cold reference,
mean luminance cold-vs-hot, and the top 4 changed colour PAIRS cold->hot, plus
a backdrop-diff over the strip minus the slots (does the strip chrome itself
react?). H1..H4 are mutually distinguishable in that output; H5 is all-zero.

## F1 LIVE PROTOCOL (scripts/tP18RACECTRL_live.py)
Motion ONLY, zero clicks, zero keys — see the script header for the frame list
(park / slot1 / slot4 / gap / backdrop / slot7 / leave / second park position).
Frames land in work/r1/tP18RACECTRL/. Session healthy throughout (pid 1745952,
t=1086 idle, ring banking); the run is non-mutating by construction.

## F2 ANSWER: YES, THE SLOTS HAVE A HOVER FACE, AND IT IS A SAME-HUE BRIGHTEN
##      (mechanism H3), NOT the 242->150 flat fill (H1) and NOT a well swap (H2).
Census (scripts/tP18RACECTRL_census.py over the 8 frames, ref = S0 cold park,
per-slot 17x17 = 289 px, L1<=6):

  frame (pointer)      slot1    slot2   slot3   slot4   slot5/6/7  backdrop
  S0 park (200,400)      0        0       0       0        0          0
  S1 (487,457) SLOT 1   208        0       0       0        0         37
  S2 (553,457) SLOT 4     0        0       0     208        0         37
  S3 (500,457) GAP        0       45*      0       0        0         57
  S4 (476,444) backdrop  55*       0       0       0        0         46
  S5 (620,446) above s7   0        0       0       0      60*         20
  S6 park (200,400)      0        0       0       0        0          0
  S7 park (200,200)      0        0       0       0        0          0
  (* = the mouse ARROW overlapping the rect, not a hover face — see F3.)

THE SIGNAL (the two frames whose pointer is genuinely INSIDE a slot rect):
  slot 1 (green race):  191 px  (0,85,41)   -> (0,142,66)    lum 73.1 -> 104.2
  slot 4 (amber race):  191 px  (165,101,0) -> (231,190,66)  lum 148.2 -> 185.3
  plus a 17 px (..)->(132,134,132) pair in both = the arrow's grey edge.
Both are the SAME shape: 191 of the 289 px in the 17x17 rect change, hue
PRESERVED (the ordering of the channels is unchanged, green stays dominant in
slot 1, red stays dominant in slot 4) and luminance RAISED ~+31 points.
n242 == 0 and n150 == 0 and n202 == 0 in EVERY slot in EVERY frame — the slots
contain NO navy and NO teal and NO purple at all, so H1 (the tP14/tP15/tP16
242->150 rail fill law) and H2 (the idx-150/202 well swap) are BOTH REFUTED for
this surface, exactly as tP15 F18(a) predicted from the TYPE-3 vtable argument.
The 191 px is not the arrow (the arrow is 17 px of grey + its own black edge,
visible as the second colour pair), and it is not a repaint artefact: S6/S7
return every slot to diff 0, so the change is HOVER and it LEAVE-CLEARS.

PER-SLOT DISCRIMINATOR (this is what makes it a hover face and not a global
repaint): hovering the 5 px GAP at (500,457) lights NOTHING (slot 2's 45 px are
arrow pixels only — no hue-preserving brightening pair appears), and hovering
the strip backdrop at (476,444) lights nothing either. So the predicate is
per-slot-rect, not strip-level.

## F3 CONFOUND IDENTIFIED: THE MOUSE ARROW CONTAMINATES A 17x17 RECT
The arrow is ~26-34 px of (189,186,189)/(255,255,255) with a (0,0,0) edge, and
its hotspot is the pointer position, so ANY pointer inside or near a slot rect
paints arrow pixels into it. Two of the six probe frames were MIS-AIMED
(measured, not assumed): (476,444) and (620,446) are at y=444/446, ABOVE the
slot rect top y=449, so they hovered the strip backdrop, NOT slot 1 / slot 7 —
their slot diffs are arrow spill only. Consequence: F2's positive witness is
slots 1 and 4 (correctly aimed at y=457), and the FILTERED-slot question is
still open (slots 5/6/7 were never actually hovered). A second protocol with
every slot centre at y=457 is required before the law can name the filtered
case. The discriminator that separates arrow from face: the face is a
HUE-PRESERVING BRIGHTEN of >=150 px; the arrow is a small light-grey/black
overlay of <=40 px.

## F4 ROUND 2 — ALL SEVEN SLOTS AT THEIR RECT CENTRES (scripts/
## tP18RACECTRL_live2.py, frames work/r1/tP18RACECTRL2/, ref BASE_park0).
Motion only, zero clicks. Protocol note: one park frame follows each hover, and
the capture fires immediately after the XTEST move, so the CAPTURE LABEL LAGS
ONE STEP — the hover state of HOT_slotN is visible in PK_after_slotN. That is a
labelling artefact of the rig, not of the game; the census is read against the
frame where the change appears, and the following frame always returns to diff 0
(leave-clear holds for all seven slots).

  hovered slot   changed px   dominant cold -> hot pair            mean lum
  1              208/289      (0,85,41)   -> (0,142,66)     x191   73.1 -> 104.2
  2              208/289      (74,40,74)  -> (132,69,140)   x191   74.3 -> 108.1
  3              208/289      (115,48,0)  -> (198,97,0)     x191   89.7 -> 126.2
  4              208/289      (165,101,0) -> (231,190,66)   x191  148.2 -> 185.3
  5 (FILTERED)    48/289      (0,0,0)->(189,186,189) x31 + (99,97,99)->(132,134,132) x17  = ARROW ONLY
  6 (FILTERED)    48/289      identical arrow signature, face px unchanged
  7 (FILTERED)    48/289      identical arrow signature, face px unchanged

THE 48 px ON SLOTS 5-7 IS THE MOUSE ARROW, NOT A FACE: it is the same two grey
pairs in all three frames, 31+17 = 48 px, the arrow's light-grey body on the
black face and its mid-grey edge on the bright-grey ring. The FACE PIXELS OF A
FILTERED SLOT DO NOT MOVE. So the hover face exists for VISIBLE slots only.
The 208 px on slots 1-4 = 191 face px + 17 arrow px (the arrow's grey edge,
counted in the same 17x17 rect — see F3).

## F5 THE MECHANISM IS THE t425b FACE FAMILY'S +3 MEMBER (static art swap, no
## runtime ramp), AND THE OUTLINE RENDERS IN THE RACE'S BRIGHT TONE.
scripts/tP18_face_family.py + tP18_memberid.py + tP18_perpixel.py decode the 35
1starmap family records (base 20+5i, members +0..+4) with the CANONICAL t425b
row-walk and fit them to the measured frames.

  slot  live COLD dominant      lib +2 member   live HOT dominant     lib +3 member
  1     (0,85,41)   idx16      (0,85,40)       (0,142,66)   idx18    (0,142,69)
  2     (74,40,74)  idx20      (73,40,77)      (132,69,140) idx22    (130,69,142)
  3     (115,48,0)  idx40      (117,48,4)      (198,97,0)   idx42    (195,97,4)
  4     (165,101,0) idx24      (166,101,4)     (231,190,66) idx26    (227,190,65)
Every cold value is a STATIC palette entry of that family's +2 member and every
hot value the SAME family's +3 member, to within the live x11 drift (L1 <= 5).
A runtime ramp would not land on static palette entries of two specific records.
PER-PIXEL (slot 1, family base 20, sprite aligned at rect origin minus (1,1) —
289/289 agreement between the live pal16 mask and the +2 member's idx16 mask):
  COLD = 191 px idx16 + 98 px idx19-coloured;  HOT = 144 px idx18 + 81 px
  idx19-coloured + 64 px arrow. 144+47(arrow-covered) = 191 and 81+17 = 98, so
  EVERY face pixel moved from the +2 member's dominant index to the +3 member's.
  The 33-px OUTLINE RING did NOT change colour between cold and hot.

SECOND FINDING (port-relevant, independent of hover): the +2/+3 members carry 33
pixels of palette INDEX 103 (the shared white-outline index, static
(190,255,255)), but the live slot renders those 33 positions in the race's
BRIGHT tone — slot 1's ring measures (0,170,82) == palette idx19 == the member's
own +3-index-from-dark (dark idx16 -> bright idx19; family 2: 20->23; family 3:
24->27; family 7: 40->43). Arithmetic is exact: live bright px = 98 = 65 (the
member's idx19 ring-inside) + 33 (the idx103 outline positions), all ONE colour.
So the vendor draws these faces with the outline index REMAPPED to the race
bright tone, not through the static game.pal entry 103. The port paints
kRaceSlotFrameVisible(i) through plain blitShape (ui.cpp:5707) — see F7.

FILTERED SLOTS: the +4 grey member is 16x16 (191 px idx0 black + 65 px idx6
(97,97,97)), has NO outline member and NO brighter variant in the family, and
F4 measured no face change on hover. So the family has exactly two painted
states per slot (visible +2 / filtered +4) plus ONE hover state that only the
visible state can enter (+3).

## F6 SLOT -> FAMILY MAPPING IS A PERMUTATION OF THE windows.txt FRAME COLUMN
windows.txt gives RACE<N>CONTROL frame 20/25/30/35/40/45/50 in slot order
1..7. Measured by colour (tP18_memberid.py, fit of the live cold dominant
against each family's +2 dominant): live slot 1 -> family base 20 (frame 20,
MATCH), slot 2 -> base 25 (MATCH), slot 3 -> base 50 (RACE7's), slot 4 -> base
30 (RACE3's). So the STRIP ORDER of the painted faces is not the table order —
the slot index maps to a race index and the race's family is chosen by RACE, not
by slot position. The live game's race order in this save differs from the table
order; the frame column is the RACE-1 default. A port that paints
kRaceSlotFrameBase(i) by SLOT index will show the right colours only when the
save's race order happens to match the table. (The port today indexes by slot —
mapchrome.h kRaceSlotFrameBase(int i) = 20 + 5*i. Whether that is wrong depends
on which race each slot represents at runtime, i.e. on the win+0xd8 filter byte's
bit->race binding, which is NOT measured here. Recorded as a named seam, not a
fix: the hover port must not silently depend on it.)
## F7 PORT (shipped this iteration)
rewrite/src/ui/mapchrome.h: `kRaceSlotFrameHover(i) = base+3` and the pure picker
`raceSlotFace(i, visible, hot)` — `!visible -> +4 (no hover face at all)`,
`visible && hot -> +3`, `visible && !hot -> +2`. rewrite/src/ui/ui.cpp:5703ff
(the RACECONTROLS paint leg, previously a two-state `visible ? +2 : +4`
ternary) now reads the pointer at paint time (`SDL_GetMouseState`, the same
pattern the map-control leg uses at ui.cpp:5639 and the system-console leg at
8695) and calls the picker. TRIGGER = pointer position, PREDICATE = the slot's
visible bit AND pointer-in-rect, PRESENTATION = the +3 member — the D46 chain
is complete (the TRIGGER is the mouse-move measured in F2/F4, not a state
mutation), so porting the resolver is licensed.
PINS rewrite/tests/test_racehothover_tp18racectrl.cpp: P0 the three picker cells
+ the +3 identity and distinctness; P1 the measured colour pair pinned against
game.pal (idx16 (0,85,40) -> idx18 (0,142,69) and the three other measured
families, plus a negative pin that the hover colour is NOT the 242->150 rail
index); P2 per-slot rect geometry incl. the two measured negative controls
(gap (498,457)/(520,457) and backdrop (476,444) own nothing) and inclusive
edges; P3 structural pin that the leg calls the picker with `visible && inRect`
and that the two-state ternary is gone.

## F8 WHAT THIS DOES *NOT* CLOSE (named seams, deliberately not ported)
1. THE WHITE RING. The vendor draws a 19x19 idx103 ((190,255,255)) 1-px ring at
   each VISIBLE slot's rect +/- 1: measured 72 px (= 19*4-4) of (190,255,255) in
   the 19x19 band of EACH of the 4 visible slots and 0 in each of the 3 filtered
   ones, in the COLD frame, and the ring SURVIVES hover (slot 1 hot: 60 px, the
   12-px loss being the arrow's own footprint). The strip's own backdrop k19
   contains ZERO idx103 px (decoded: indices {0,44,104,193,195,196,197,200,242}
   only), so the ring is a SEPARATE draw, not part of the stride face. Its
   producer is UNMEASURED (no TRIGGER known) -> D46 BLOCKED, not ported. The
   port therefore draws no ring; the hover law does not depend on it.
2. THE idx103 REMAP INSIDE THE FACE. The +2/+3 members each carry 33 idx103 px
   (static (190,255,255)) but the live slot renders those 33 positions in the
   race's BRIGHT tone — slot 1's ring reads (0,170,82) == pal idx19, and the
   arithmetic is exact: live bright px = 98 = 65 (the member's own idx19 px) + 33
   (its idx103 positions), all one colour. No 1starmap record carries the live
   {191,98} two-colour shape (census over all 68 records: zero hits), so the
   vendor remaps idx103 at blit time rather than selecting a different record.
   The port blits +2/+3 through plain blitShape, so its 33 outline px render
   WHITE, not in the race bright tone. Mechanism UNMEASURED (per-blit remap vs a
   palette-animated 103) -> named seam, not guessed. NOTE this seam predates
   tP18 (the port has painted +2 this way since t425b); tP18 makes it visible
   and quantified but does not fix it, and fixing it needs the remap's producer.
3. SLOT->RACE ORDERING (F6). windows.txt's frame column 20/25/.../50 is indexed
   by RACE, and the live strip order is a PERMUTATION of it (live slot 3 paints
   family base 50 = RACE7CONTROL's face, live slot 4 paints base 30 =
   RACE3CONTROL's). The port indexes `kRaceSlotFrameBase(i)` by SLOT index, which
   is right only when the save's race order matches the table order. The
   bit->race binding behind win+0xd8 is UNMEASURED, so this is recorded, not
   "fixed" — a fix here would change which colour each filter slot shows, which
   is a gameplay-visible guess.

## F9 LEDGER DISPOSITION
tP15 F18(a) "RACECONTROLS strip + its seven RACEnCONTROL sub-rects: TYPE 3, a
third vtable, the 242->150 arm is NOT transferable by class, UNMEASURED" is
CLOSED by measurement: the surface HAS a hover face and it is the family's +3
member (F2/F4/F5), with the TYPE-3-specific twist that only a VISIBLE slot can
enter it. The tP15 F18(a) prediction that the flat-fill law does NOT transfer is
CONFIRMED (n242 == n150 == n202 == 0 in every slot in every frame). Newly OPEN
and named: the white-ring producer (F8.1), the idx103 bright-tone remap (F8.2),
the slot->race ordering (F8.3). The tP15 F18(b) NEXTTURN pair and (e) ABANDON
(TYPE 31) stay UNMEASURED and untouched.

## F10 PORT WITNESS (scripts/tP18RACECTRL_pwitness.py, Xvfb :98, scratch saves,
## WARP-only steps — a click would send msg 62 and toggle a race filter).
Per-slot census of the port's own frames: the slot family's COLD dominant colour
(game.pal 16+4i) vs its HOT dominant (18+4i), 17x17 rect, tol<=6. Exactly ONE
slot goes hot per frame, it is the hovered one, and the leave frame returns to
cold. Frames 01-park / 21..27-hover / 30-leave in /tmp/p18race:

  frame              slot1   slot2   slot3   slot4   slot5   slot6   slot7
  01-park-cold      0/191   0/191   0/191   0/191   0/191   0/191   0/191
  21-hover-slot1    191/0     0/191   0/191   0/191   0/191   0/191   0/191
  22-hover-slot2      0/191 191/0     0/191   0/191   0/191   0/191   0/191
  23-hover-slot3      0/191   0/191 191/0     0/191   0/191   0/191   0/191
  24-hover-slot4      0/191   0/191   0/191 191/0     0/191   0/191   0/191
  25-hover-slot5      0/191   0/191   0/191   0/191 191/0     0/191   0/191
  26-hover-slot6      0/191   0/191   0/191   0/191   0/191 191/0     0/191
  30-leave            0/191   0/191   0/191   0/191   0/191   0/191   0/191
  (cell = hot-col px / cold-col px; 191 is the member's full dominant count)

The port shows all SEVEN slots cold because it indexes the face family by SLOT
index and every slot's visible face renders its own family's +2 (F8.3 is about
WHICH race's colours appear, not about the state machine). The vendor's live save
has three slots FILTERED (grey +4), so the port's all-visible state differs from
the vendor save — that is a SAVE-STATE difference, not a law difference, and the
hover law is unaffected (the port's filtered path is pinned by P0).

F2/F4 VENDOR COMPARISON: the vendor's hot pixel count is 191 in the same rect
(the same dominant-index count), so port and vendor agree on the face swap and
on the per-slot predicate. The port paints no white ring and renders the 33
outline px white rather than in the race bright tone (F8.1/F8.2 seams) — the
census counts the DOMINANT colour, so those 33 px do not affect this witness.

## F11 NEW DEFECT FOUND BY THE PORT WITNESS: THE t419 CORNER "Exit <ESC>" POPUP
##     SWALLOWS THE RIGHT END OF THE RACECONTROLS STRIP IN THE PORT ONLY.
Frame 27-hover-slot7 (probe (619,457), slot 7's rect centre) came back with the
strip's right end painted NAVY (12,32,48) and the glyph "Exit <ESC>" drawn over
it — vision-verified on /tmp/p18race/zoom27.png. Cause: exitpopup.h
`kCornerProbePx = 24` (marked "[port default]", the header itself says "no vendor
capture covers the corner probe") and `exitPopupRect` paints a 78x47 glyph flush
to the corner = (562,433)-(639,479) on 640x480. Slot 7's centre (619,457) is
dx=21, dy=23 from the corner, INSIDE the 24 px probe box, so the popup fires and
covers slots 5-7 (its rect spans x 562..639, y 433..479; the strip is y 442..472).
THE VENDOR HAS NO POPUP THERE — measured from the frames ALREADY captured in
work/r1/tP18RACECTRL2 (no new capture needed): the same (562,433)-(640,480) box
in BASE_park0 / HOT_slot7 / PK_after_slot7 holds navy=6 white=0 green=0 px in
every frame, and slot 7's rect keeps its face pixels (black 191 / grey 98) at
(619,457); the only change in that box across frames is 15 white px = the mouse
arrow. So the vendor keeps slot 7 hoverable at its centre and the port does not.
SEVERITY: the port's corner probe box overlaps 3 of the 7 race filter slots, i.e.
the bottom-right corner of the map screen is unreachable for the race filter.
NOT FIXED IN THIS ITERATION: fixing it means measuring the VENDOR's probe extent
(scripts/tP18_corner_collision_live.py is written for exactly that sweep and is
unused so far), which is a different question from the hover law and needs its
own TRIGGER evidence (t419's probe size is an explicit port default, so this is
a DEFAULT being wrong, not a law being wrong). NAMED SEAM, next task.
