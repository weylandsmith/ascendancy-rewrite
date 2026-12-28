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

## F12 tP19d-RACESLOT-RACEORDER — THE SLOT->FACE BINDING IS THE RACE RECORD'S
##     COLOUR BYTE (row+2), MEASURED ON THE LIVE RING (scripts/
##     tP19d_raceslot_race.py, tP19d_discriminate.py, 20 saves, t=1086 sitting).
THE QUESTION (F6 left it open): windows.txt gives RACE<N>CONTROL SHAPEFRAME
20/25/30/35/40/45/50 in TABLE order, but the live strip paints family bases
[20,25,50,30] in slot order 1..4. So which per-race value picks the family?

MEASURED (production ring work/r1/playcap/save, B=0x1bf4d8 via the anchor vote;
race table runtime 0x12e16, stride 0x1ee, POINTER LAW member = B+0x82bb0+X):
  row i (= owner index = filter bit 1<<i)   +0 owner  +1 spec  +2 colour
  i=0  0  19  0     i=1  1  2  1     i=2  2  11  6     i=3  3  0  2
  i=4  4   9  2     i=5 255 0  0     i=6 255 0  0   (rows 5/6 are DEAD: owner
  byte 0xffff-word = -1, so only five races are alive in this game — the strip
  shows 4 VISIBLE + 3 FILTERED because bit 4 of win+0xd8 is set for the
  duplicate-colour row, see F13).
  SPECIES ROSTER (row+1) = [19, 2, 11, 0, 9] — matches the OQ-PLNSCR roster
  quoted in STATE.md, so row index == roster index == owner index (tSYS2
  S-TSYSSCR21 law re-confirmed on this save).

THE DISCRIMINATOR (tP19d_discriminate.py): scanned EVERY byte offset 0..0x1ed of
the seven rows for the offset whose rows 0..3 read exactly [0,1,6,2] — the
family-index vector tP18 F6 measured from the painted faces. EXACTLY ONE OFFSET
IN THE WHOLE 494-BYTE RECORD MATCHES: byte +2, whose full 7-vector is
[0,1,6,2,2,0,0]. So the face family is NOT the slot index and NOT the species
index (roster [19,2,11,0,9] would give bases 115/30/75/20/65 — out of the 20..50
range) and NOT the owner index (would give 20,25,30,35 — contradicted by slot 3
painting base 50). It is the race record's COLOUR BYTE, the same byte the
star-paint law reads.

WHY THE TWO LAWS ARE THE SAME BYTE (static, from the SAVE's runtime code bytes,
tP19d_frame_producer.py, tNOTATION-1 protocol, save 54.sav H=0x88 P0=0x1bf450):
the star-draw filter/consumer at 0x2995f..0x299b9 walks ebp = 0..0xd82 step 0x1ee
(the race table) with a running bit [esp+0x54] = 1<<i:
  0x29976  mov  cl, byte ptr [eax+0xd8]   ; COSMOSWnd race-visible mask
  0x2997c  test edx, ecx ; je 0x29947     ; bit i clear -> skip race i
  0x29980  mov  al, byte ptr [ebp+0x254e18]  ; = DS 0x242000+0x12e18 = row+2
  0x29986  shl  al, 2
  0x2998b  add  al, 0x13                  ; colour index = 0x13 + 4*row[+2]
  0x29993  sub  edx, 3                    ; -> 0x10 + 4*row[+2]
So the palette ramp base for race i is 0x10 + 4*row[+2], and the t425b family
fit (tP18 F5: family base 20 -> +2 dominant idx16, 25 -> idx20, 30 -> idx24,
50 -> idx40, i.e. dominant idx = 16 + 4k for family index k) is the SAME ramp.
Therefore family index k == row[+2] and the strip's frame base is
  20 + 5 * row[+2]        (row = race table row for the slot's owner index)
The prediction `20+5*colour_byte(row i)` reproduces all four measured live bases
[20,25,50,30] on 20/20 saves of this sitting (tP19d_raceslot_race.py: verdict
match 20/20, "PREDICTION ... CONFIRMED").

EVIDENCE-ROLE TAGS (D46): row[+2] read at 0x29980 = PREDICATE-side RESOLVER for
the STAR-PAINT colour (proves the byte's meaning as a colour/family index); the
STRIP face producer is a separate site — TRIGGER for the strip paint is the
COSMOSWnd paint pass, and the frame-index producer inside it is still being
hunted (tP19d_mul5.py: eight `imul r,[r+0x16],5` sites at 0x1d4cf/0x2acdd/
0x2ad59/0x2add5/0x2ae35/0x2b257/0x2b291 and one `imul ebx,ebx,5` at 0x32028).
The port change is licensed by the MEASUREMENT (the painted face identity is a
pixel measurement, not an inferred mutation), and the colour-byte identity is
cited static, so the port does not fill a seam with a resolver's semantics: the
behaviour "slot i paints family 20+5*row(i)[+2]" is directly witnessed.

## F13 tP19d — THE PRODUCER OF THE STRIP FACE FRAME IS 0x32000, AND ITS LOOP
##     BOUND IS THE RACE-COUNT WORD: slots >= count NEVER GET A FACE.
Static, from the SAVE's runtime code bytes (tNOTATION-1 protocol, 54.sav
H=0x88 P0=0x1bf450), scripts/tP19d_frame_producer.py + tP19d_mul5.py:

  0x32000  push ebx/ecx/edx/esi ; mov esi,eax          ; esi = the window obj
  0x32006  mov  dx, word ptr [0x255b98]                ; = word[state+0xd88]
  0x3200f  test dx,dx ; jle 0x32043                    ; PREDICATE: i < count
  0x32014  movsx edx, ax                               ; ax = loop index i
  0x32017  imul ebx, edx, 0x1ee                        ; i * race stride
  0x3201d  mov  bl,  byte ptr [ebx + 0x254e18]         ; race row i, BYTE +2
  0x32023  imul ecx, edx, 0xe                          ; i * 14 (control stride)
  0x32026  xor  bh, bh
  0x32028  imul ebx, ebx, 5                            ; 5 * colour byte
  0x3202b  mov  edx, dword ptr [esi + 0xab]            ; control-array base
  0x32031  add  ebx, 0x14                              ; 20 + 5*colour
  0x32034  mov  word ptr [ecx + edx + 0xc], bx         ; control[i].SHAPEFRAME
  0x32039  inc  ax ; cmp ax,[0x255b98] ; jl 0x32014
Callers: 0x32128 (inside a msg-id switch: 0x3210a `dec eax; cmp ax,8; ja
0x322d8; jmp cs:[eax*4+0x1f1524]` — a WINDOW MESSAGE, so the store has a real
TRIGGER, not just a resolver) and 0x52b37 (`mov eax,0x2bc35c; call 0x56d1c`
then `mov edx,1; call 0x32000` — a setup path on the window object).
D46 CHAIN: TRIGGER msg 0x3210a switch / init 0x52b37 -> PREDICATE i <
word[state+0xd88] -> RESOLVER store control[i].+0xc = 20+5*row(i)[+2].

0x255b98 IS THE RACE-COUNT WORD: 0x255b98 - 0x242000 = 0x13b98 = state(0x12e10)
+ 0xd88, the word t295 S1 names RACE COUNT / the diplomacy loop bound. Live
value in the production ring (20 saves, t=1086): 4, while FIVE race rows carry
live owner bytes (owner=[0,1,2,3,4], rows 5/6 = 0xffff) — the ring's own
relation matrix is n=4 (Chamachies/Orfa/Ungooma/Minions). So count = the FOUR
MAJOR races and row 4 (owner 4, spec 9, colour 2 — the SAME colour byte as row
3) is outside the strip's initialised range.
=> THE VENDOR INITIALISES FACE FRAMES FOR SLOTS 0..count-1 ONLY. Slots >= count
   keep the windows.txt template SHAPEFRAME (20+5i, the +0 member) and paint
   NEUTRAL GREY live (tP18 F4 measured slots 5/6/7 = the +4 grey member, 191 px
   idx0 black + 65 px idx6 grey, chromatic-free). A 5-race game therefore shows
   FOUR race buttons and three grey ones — which is exactly what tP18 measured
   live, so the count bound explains the third grey slot without needing the
   filter mask.
HONEST SEAM (do not close it here): two mechanisms both produce that grey and
the saves cannot separate them — (H1) the game clears win+0xd8 bits for slots
>= count so they paint the filtered +4 member, vs (H2) the mask stays 0xff (the
INIT at 0x2718c sets byte d8=0xff) and the paint leg renders an uninitialised
control as the grey member. Discriminating needs win+0xd8 of a LIVE cosmos
window, and the control array is NOT IN THE SAVE IMAGE: a stride-14 scan of the
whole 16 MB Memory member for the word vectors [20,25,50,30] / [22,27,52,32] /
[24,29,54,34] / [20,25,30,35] returns ZERO hits (scripts/tP19d_ctrlarray_scan.py,
2 saves), and [0x2bc35c] reads 0 in the save (the window object is not
resident/reachable there). The OBSERVABLE is the same under both, so the port
change is the observable: a slot at or beyond the race count renders the grey
member and takes no hover.

F12's byte identity plus F13's producer closes the question F6 left open: the
windows.txt SHAPEFRAME column 20/25/.../50 is the TEMPLATE DEFAULT that the
window record carries before 0x32000 overwrites it per slot with 20+5*colour.

## F14 tP19d — THE COLOUR BYTE'S PRODUCER IS FUN_000232ec (row+2 = a distinct
##     rand()%7 DRAW), THE +4 GREY MEMBER IS FAMILY-INVARIANT, AND THE COUNT
##     BOUND EXPLAINS THE GREY SLOTS. (scripts/tP19d_colour_writer.py,
##     tP19d_mask_writer.py, tP19d_strip_paint.py, tP19d_ctrlarray_find.py)
(1) WHO WRITES row+2. `FUN_000232ec @0x232ec` (capstone over the save's runtime
    code bytes, tP19d_mask_writer/colour_writer run + the dump):
      0x232f5  mov  byte ptr [eax+8], dl            ; row0 byte+2 = clicked
      0x232fd  mov  dx, word ptr [eax+0xd88]        ; race count
      0x23309  cmp  dx, cx(=1) ; jle done           ; count<=1 writes NOTHING
      0x2333e  call 0x7824f                         ; Borland rand()
      0x23345  mov  ebx,7 ; idiv ebx                ; signed rand()%7
      0x2335e/0x2335f  inc ax ; cmp ax,cx           ; scan bound = i (not count)
      0x2336d  mov  bl, byte ptr [edx + esi + 8]    ; already-written row j, byte+2
      0x2337a  cmp  ebx,edx ; jne ...               ; collision -> redraw
      0x23320  mov  byte ptr [edx + esi + 8], al    ; row i byte+2 = cand
    `base+8` with row base = 0x12e16 is row+2 — THE SAME BYTE the strip's face
    family is computed from (F13) and the same byte the star-paint ramp reads at
    0x29980 (t425b S-f). So ONE byte per race row is the race's colour index,
    drawn as DISTINCT values 0..6 for rows 0..count-1, row 0 = the player's
    picked chip. The port ALREADY has this law as `assignRaceColours()`
    (rewrite/src/ui/menulaw.cpp:49, cited FUN_000232ec) — but only the species
    screen's RING picker consumes it (ui.cpp:5421-5447); the RACE FILTER STRIP
    never reads it, which is exactly the tP18 F6 defect.
(2) LIVE CONFIRMATION (20 saves of the t=1086 sitting, tP19d_raceslot_race.py):
    row+2 = [0,1,6,2,2,0,0] with owner=[0,1,2,3,4] and word[state+0xd88] = 4.
    Rows 0..3 (= count) are DISTINCT {0,1,6,2} exactly as FUN_000232ec's
    no-collision loop requires; row 4 (beyond count, owner 4 alive but outside
    the count word) carries a duplicate 2 — i.e. it was never assigned, which
    independently confirms the `count` bound is the assignment bound.
    Row+8 (the ring index the species screen uses) is [101,101,98,92,104] and is
    NOT the same byte (tP19d_colour_writer F: "+2 == +8 for live rows? False"),
    so the strip's family source and the ring's source are different fields.
(3) THE +4 MEMBER IS FAMILY-INVARIANT (decode of all 68 1starmap records with
    the canonical t425b row-walk): the seven +4 members (frames 24,29,34,39,44,
    49,54) are SEVEN BYTE-IDENTICAL 16x16 faces — index multiset {0:191, 6:65}
    (black + idx6 (97,97,97)) — and NO other record in the lib has that
    signature. So "grey slot" is family-independent: painting base+4 of ANY
    family looks identical.
(4) THE GREY SLOTS ARE THE COUNT BOUND, NOT THE FILTER MASK. Live pixels
    (work/r1/tP18RACECTRL2/BASE_park0.png, per-slot 17x17 palette census):
    slot1 fam0+2 (idx16 x191 + idx19 x98), slot2 fam1+2, slot3 fam6+2 (idx40),
    slot4 fam2+2 (idx24), and slots 5/6/7 = EXACTLY {idx0:191, idx6:98} with
    mean|max-min| 0.7 (achromatic). The window's filter mask byte [win+0xd8]
    initialises to 0xff (0x26e0d and 0x271b4 both `mov byte [esi+0xd8],0xff`)
    and the only other writers are the msg-62 toggle (0x2783a/0x27846) and the
    scene-frame restore 0x29349 — NOTHING masks it to the race count. So with
    mask=0xff all seven bits are set and the grey of slots 5-7 CANNOT come from
    the mask; it comes from F13's 0x32000 loop bound: slots >= count never get
    their control frame word written, and the paint leg renders them on the +4
    member (which is grey for every family, (3)). OBSERVABLE RULE, measured:
    slot i paints family 20+5*row(i)[+2] member +2 (visible) / +3 (hover) for
    i < race count, and the grey +4 member for i >= count — 4 coloured + 3 grey
    at count=4, which is what the live frames show.
    HONEST SEAM (do not close here): which of the two mechanisms the vendor
    uses internally (unwritten frame word vs a cleared mask bit) is NOT
    separated -- SEE F16 BELOW, WHICH CORRECTS THE EVIDENCE CLAIMED HERE. The
    "ZERO hits" in the draft above was the STRIDE-2 scan's result
    (tP19d_ctrlarray_scan.py searches consecutive u16s, which cannot hit a
    stride-14 layout) restated as if it covered the stride-14 scan; the
    stride-14 scan HITS at member 0xfd5e3c and the array IS readable. What
    F16 establishes supersedes the paragraph: the frame word for an
    out-of-count slot is stale RESIDUE (slot 4 = 25, neither formula 30 nor
    template 40), so the renderer keys grey off the per-slot +0xa field
    (5 for in-count, 0 for out-of-count), not off the frame word. [win+0xd8]
    itself is still unread (the back-pointer hunt found zero occurrences of the
    array address as a member-index dword).
(5) PORT (this iteration): the strip's family index becomes the slot's COLOUR
    byte, obtained from the port's own FUN_000232ec implementation, and slots
    at/beyond the race count render the grey member and take no hover. Named
    seams carried, NOT closed: (a) the port's LCG seed for assignRaceColours is
    a named seam (title.cpp:275 "vendor srand chain 0x21490 feeds saved state;
    no cited initial value"), so a port game's colour ORDER need not equal a
    given vendor save's [0,1,6,2] — the LAW (distinct draw -> family 20+5c) is
    what ports, not this save's permutation; (b) the degraded data-less fill
    still keys kOwnerRgb by OWNER index, which is the port's own CVD-safe set,
    not the vendor's 0x10+4c ramp; (c) tP19b (the idx103 outline remap) and
    tP19c (the 19x19 ring) are unchanged by this and stay open.

## F15 tP19d-2 — THE FACE RECORD'S SIGNED BBOX IS THE RING: THE PORT DREW THE
##     19x19 FACE AT THE RECT CORNER, THE VENDOR DRAWS IT AT RECT + (L,T) = -1.
##     CLOSED AT MEASUREMENT + PORTED, and it CLOSES F8.1 (the "separate ring
##     draw whose producer is UNMAPPED") WITHOUT A NEW DRAW.
(1) THE DECODER CORRECTION THAT UNBLOCKED IT. The t425b/tP18 python walk
    (scripts/t425b_face_census.py) decodes the +2 member of family 0 as a 16x16
    {idx16:191, idx19:65}; the PORT'S decoder (rewrite/src/formats/shp.cpp, the
    shp.md canonical walk) decodes the SAME record 22 as 19x19 L=-1 T=-1
    {16:191, 19:98, 103:72}. THE PIXELS SIDE WITH THE PORT: the live vendor slot
    interior 17x17 is EXACTLY {16:191, 19:98} (measured rgb (0,85,41)=pal16 x191
    and (0,170,82)=pal19 x98, dist<=1, scripts run on
    work/r1/tP18RACECTRL2/BASE_park0.png), i.e. 289 px = 17x17 with NO hole and
    NO cyan, and the 72 cyan px form a HOLLOW 19x19 PERIMETER (positions
    col 0..18 at rows 0 and 18, row 0..18 at cols 0 and 18 = 19*4-4 = 72) at
    rect-1. So the python walk's 16x16/65 reading is WRONG and F8.2's "no
    1starmap record carries the live {191,98} shape, so the vendor remaps idx103
    at blit time" is REFUTED — record 22's own inner 17x17 IS {16:191,19:98}
    exactly, and the idx103 px are the record's own perimeter, NOT a remap and
    NOT a separate draw. (scripts/tP19d_family_decode.py over all 35 family
    records with the port decoder: every +2/+3 member is 19x19 L=-1 T=-1 with
    72 idx103 perimeter px; every +0/+1 is 17x17 L=0 T=0; every +4 is 17x17
    L=0 T=0 {0:191, 6:98} — byte-identical across all seven families, which
    independently re-confirms F14(3).)
(2) THE DEFECT AND ITS SIZE. blitShape (rewrite/src/ui/vendortext.cpp
    blitShapeCircular path) composes `SDL_Rect dst{x, y, w*scale, h*scale}` —
    the record's signed bbox is IGNORED — while blitShapeScaleF composes
    `x + lround(scale*r.left), y + lround(scale*r.top)` (vendortext.cpp:228-232,
    the tRS-V2p anchor law). The strip used blitShape, so the port painted the
    19x19 record at (r.x, r.y) = the rect corner: ring at x 479..497 / y
    449..467, and 33 of its 72 perimeter px (the left column + top row inside
    the 17x17 rect) landed INSIDE the slot, painting cyan over the face where
    the vendor shows pure pal16/pal19. MEASURED on the port build before the
    fix (scripts/tP19d_raceslot_pwitness.py, /tmp/p19drace): ring x479..497
    y449..467 and slot1 interior census {16:191, 19:65, 103:33} — 33 cyan px
    where the vendor has none.
(3) THE FIX AND ITS WITNESS. One line: the strip's face blit becomes
    blitShapeScaleF(..., 1.0) so the anchor law applies. MEASURED AFTER (same
    script, /tmp/p19drace3, rebuilt binary): PORT ring x478..496 y448..466 px=72
    == VENDOR ring x478..496 y448..466 px=72, and the port's slot interiors are
    now clean 191+98 two-colour with ZERO cyan for all seven slots — identical
    census SHAPE to the vendor's. F8.1's "a SEPARATE draw whose producer is
    UNMAPPED: D46 BLOCKED, not ported" is therefore CLOSED BY DELETION: there is
    no separate ring draw, the ring is the face record's own border and the only
    defect was the anchor. F8.2's blit-time-remap premise is REFUTED (1).
(4) THE FAMILY ORDER, MEASURED PORT vs VENDOR (same witness, both builds' cold
    strip, per-slot inner-17x17 dominant palette index):
      VENDOR  slot1..7 = 16, 20, 40, 24,  GREY,  GREY,  GREY
      PORT    slot1..7 = 16, 24, 28, 40,    32,    36,    20
    Both are colour-byte permutations, and the port's is NOT the identity — the
    pre-fix port could only ever produce 16,20,24,28,32,36,40 in slot order, so
    F12/F13's colour-byte binding is what makes the port's strip a permutation
    at all. The two differ because the vendor save's count word is 4 (slots 5-7
    grey per F14(4)) while the port's default campaign has ownerCount = aiCount+1
    = 7 (main.cpp:382-384), so all seven of the port's slots are in-bounds and
    coloured; and the vendor's [0,1,6,2] vs the port's [0,2,3,6,4,5,1] is the
    named LCG-seed seam of F14(5a), not a law difference. THE GREY ARM IS
    WITNESSED ONLY BY THE UNIT PIN (race_slot_beyond_the_race_count_is_grey_and_
    never_hots_tp19d, passing) — no port campaign with ownerCount < 7 was run.
    HONEST STATUS: the count-bound grey arm is CODE+PIN, not live-witnessed.

F15 MUTATION PROOF (suite 1202/0 clean; rewrite/tests/test_raceslotface_tp19d.cpp
P1..P5, each mutant applied then reverted and the clean md5 re-verified
ui.cpp 0dd5780692e69ddae462372bb7a80de3 / mapchrome.h 8243f8652f727edcf1d19791d23458f4):
  M1 anchor law reverted (blitShapeScaleF -> blitShape at the strip leg) ->
     race_slot_face_blit_uses_the_anchor_law_tp19d FAILS 2 checks (1202/2).
  M2 colour-byte law reverted (kRaceSlotFrameBase -> 20 + 5*i) -> 16 FAILED
     across P1/P2 (family_is_the_colour_byte, beyond_the_race_count).
  M3 count bound dropped (raceSlotFace drops `i >= raceCount`) -> 8 FAILED in
     race_slot_beyond_the_race_count_is_grey_and_never_hots_tp19d.
  Restored -> 1202 tests, 0 skipped, 0 failed.

F15b BOUND-QUANTITY SEAM, MEASURED AND LEFT OPEN (do not close it by
substituting ownerCount). Re-measured on the production ring saves 41/60.sav
with the pointer-value law (scripts/tP19d_ctrlarray_read.py's CNT_DS =
0x255b98-0x242000, member 0x82bb0, base from build_anchors/find_base):
word[0x255b98] = 4 in BOTH saves while the race table carries FIVE live owner
rows (owner=[0,1,2,3,4], rows 5/6 = 0xffff). So the 0x32000 loop bound is NOT
the owner count — it is the MAJOR-race count (the ring's relation matrix is n=4:
Chamachies/Orfa/Ungooma/Minions, F13). THE PORT'S `raceSlotCount` IS
`camp.ownerCount()` (= aiCount+1, default 7; main.cpp:382-384), which is the
WRONG QUANTITY for a vendor game like this one: the vendor would paint FOUR
coloured slots + three grey, the port paints seven coloured. The port has no
major/minor race concept at all (grep -rn "minor|isMinor|minorRace"
rewrite/src/game/*.h *.cpp -> ZERO hits), so this is not a one-line fix and it
is NOT what this iteration claims. WHAT IS CLAIMED: the family INDEX law
(20+5*colour byte) and the grey-for-out-of-bounds rule, both measured; WHAT IS
NOT: which quantity bounds the loop in the port's model. NEXT TASK SHOULD MEASURE
what word[state+0xd88] counts (major races only? playable races? the diplomacy
loop bound t295 S1 names) and whether the port's aiCount should split into a
major count + minor rows.

## F16 tP19d-3 — CORRECTION TO F14(4): THE CONTROL ARRAY *IS* IN THE SAVE, AND
##     IT CARRIES A PER-SLOT INITIALISED FLAG THAT IS WHAT SEPARATES GREY FROM
##     COLOURED. MY EARLIER "ZERO HITS" NEGATIVE WAS WRONG.
WHAT I GOT WRONG: F14(4) (and the STATE.md LANDED block, and the ledger's F6
entry) state that the control array is NOT in the save image, citing
"stride-14 scan ... returns ZERO hits, scripts/tP19d_ctrlarray_find.py". That is
FALSE. scripts/tP19d_ctrlarray_find.py DOES hit; its own output (left running in
the background and reported after I had already banked the negative) is
`colour 20+5c (4 slots) [20, 25, 50, 30]: 1 hits ['0xfd5e3c']`. The zero-hits
result belongs to the EARLIER stride-2 scan (tP19d_ctrlarray_scan.py, which
searched the frame words as consecutive u16s and therefore could not hit a
stride-14 layout), and I restated its result as if it covered the stride-14
scan. Lesson banked: a negative from scan A does not license a claim about scan
B's geometry — re-read scan A's own output before generalising.

THE ARRAY, READ OUT (scripts/tP19d_ctrlarray_readout.py, 54.sav and 60.sav, both
identical; base B=0x1bf4d8, member 0x82bb0, array at member 0xfd5e3c = DS
0xf5328c). EIGHT stride-14 records; byte0 is the filter bit 1<<i, which
identifies the records beyond doubt (1,2,4,8,16,32,64,0 — matching windows.txt
ln429-435's bit column 1/2/4/8/16/32/64 exactly), the rect is at +2/+4/+6/+8
(479,449)-(495,465) etc., matching windows.txt's RACE<N>CONTROL rects exactly:

  slot byte0  rect                   +0xa   frame(+0xc)  20+5c  template
    0    1    (479,449)-(495,465)      5        20         20      20   FORMULA
    1    2    (501,449)-(517,465)      5        25         25      25   FORMULA
    2    4    (523,449)-(539,465)      5        50         50      30   FORMULA
    3    8    (545,449)-(561,465)      5        30         30      35   FORMULA
    4   16    (567,449)-(583,465)      0        25         30      40   NEITHER
    5   32    (589,449)-(605,465)      0        45         20      45   TEMPLATE
    6   64    (611,449)-(627,465)      0        50         20      50   TEMPLATE
    7    0    (garbage — past the 7 controls)               40      -1

THREE THINGS THIS SETTLES.
(1) THE COUNT BOUND IS CONFIRMED AS A WRITTEN FACT, not an inference: slots
    0..count-1 (count = word[state+0xd88] = 4 here) carry frame == 20+5*colour
    EXACTLY (20/25/50/30 for colour [0,1,6,2]), and slots >= count do not.
(2) THE GREY MECHANISM IS THE +0xa FLAG, NOT THE FRAME WORD. Slot 4's frame word
    is 25 — NEITHER the formula value (30) NOR the windows.txt template (40),
    i.e. stale residue from an earlier init pass — yet tP18 F4 measured slot 5
    (index 4) rendering the +4 GREY member live. So the renderer cannot be
    keying grey off the frame word's value; it must be testing the per-slot
    +0xa field, which is 5 for exactly the four in-count slots and 0 for exactly
    the three out-of-count ones. F14(4)'s "which of the two mechanisms the
    vendor uses is NOT separated" is now SEPARATED: the frame word is
    uninitialised garbage for out-of-count slots and the discriminator is +0xa.
    (The +0xa VALUE 5 is still unexplained — it is not in windows.txt's seven
    columns, and 5 is not a bit mask for 7 slots. Candidate reading: a
    state/kind enum where 5 = initialised-visible. NOT claimed.)
(3) ROW 4's COLOUR BYTE IS RESIDUE, SO THE ASSIGNMENT LOOP IS BOUNDED TOO.
    Row 4's colour byte is 2, identical to row 3's, which F14(2) already read as
    "never assigned"; the frame word being residue (2) above CONFIRMS it from a
    second field. FUN_000232ec's loop bound and 0x32000's loop bound are the same
    word and both stop at count.

STILL NOT FOUND (honest): the back-pointer hunt for the owning window object
found ZERO occurrences of the array's member address as a 4-byte little-endian
value anywhere in the Memory member (scan over the whole member in
tP19d_ctrlarray_readout.py), so [win+0xd8] (the race-visible mask, init 0xff at
0x26e0d/0x271b4, msg-62 toggle 0x2783a/0x27846) is STILL unread from saves and
the mask-vs-flag question for the FILTER (as distinct from the grey) stays open.
The stored pointer is probably not a bare member-index dword (guest segment:
offset, or the array is reached through a table the scan did not model); the
next attempt should search for the array address under the guest-physical
conversions the save loader applies rather than one guessed form.
