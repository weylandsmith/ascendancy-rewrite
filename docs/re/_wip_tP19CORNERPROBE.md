
## F1 THE VENDOR'S CORNER PREDICATE IS AN EXACT-PIXEL TEST, NOT A PROBE BAND
##   (tP19-CORNERPROBE, 2026-12-28; runtime code bytes, NOT the restored image)

Source of truth: `scripts/tP19CORNER_probe.py` (new this task; decodes any span
from the SAVE's runtime bytes with the BDA-derived H + vtable-anchor P0, and
annotates absolute operands as DS offsets). Witness save: the live ring
(work/r1/playcap/save/*.sav, H=0x88, P0=0x1bf450). Output banked:
work/r1/tP19CORNER_span.out.

THE CORNER INDEX COMPUTATION, fn_0x54650 0x5470e..0x547ab, verbatim from the
save's runtime bytes (this is the block the banked note
docs/re/_wip_tMSG45GESTURE.md F2 localized as "0 at (0,0), 1 at (639,0),
2 at (0,479), 3 at (639,479), else -1" — the CONSTANTS are new measurement):

    5470e  mov  edx,[esi+0x24da4]      ; the SHIFT latch (tMSG45GESTURE F2)
    54714  mov  eax,-1                 ; the default = NOT in a corner
    54719  test edi,edi / jne 0x54788  ; guard: latch==0 required
    54721  cmp  dword [esi+0x489e],0 / jne 0x54788
    5472e  mov  edx,[esi+0x4226] ; sar edx,0x10 ; test edx,edx ; je 0x54788
                                     ; guard: the screen-stack HIGH word (state
                                     ; id, t337) must be non-zero
    5473b  mov  edx,[DS 0x484f0]       ; MOUSE Y (the sampler's Y word)
    54741  test edx,edx / jne 0x54762  ; Y == 0 ?
    54745  mov  ebp,[DS 0x484ec]       ; MOUSE X
    5474b  test ebp,ebp / jne 0x54788  ; X == 0 -> eax = 0 (TOP-LEFT), else fall
    5474f  xor  eax,eax / jmp 0x54788     through to the Y!=0 legs (X==0,Y!=0
                                          is NOT a corner)
    54753  cmp  ebp,0x27f / jne 0x54788   ; Y==0 and X==639 -> eax=1
    5475b  mov  eax,1
    54762  cmp  edx,0x1df / jne 0x54788   ; Y==479 ?
    5476a  mov  ecx,[DS 0x484ec]
    54770  test ecx,ecx / jne 0x5477b     ; Y==479 and X==0 -> eax=2
    54774  mov  eax,2
    5477b  cmp  ecx,0x27f / jne 0x54788   ; Y==479 and X==639 -> eax=3
    54783  mov  eax,3
    54788  cmp  eax,[esi+0x24da8] / je 0x547ab    ; only on CHANGE
    54792  mov  [esi+0x24da8],eax
    54798  cmp  eax,-1 / je 0x547a0 / else edx = eax+4
    547a0  mov eax,esi ; xor ecx,ecx ; xor ebx,ebx ; call 0x5a1e4

READ OFF THE INSTRUCTIONS, NOT INFERRED:
 * THE PREDICATE IS EQUALITY, NOT A RANGE. There is no subtraction, no
   magnitude, no threshold immediate anywhere in the block — only
   `test reg,reg` (== 0) and `cmp reg,0x27f` / `cmp reg,0x1df`. So the vendor's
   corner predicate is TRUE AT EXACTLY FOUR PIXELS OF A 640x480 field:
   (0,0)=0, (639,0)=1, (0,479)=2, (639,479)=3. THE PROBE EXTENT IS 1 PIXEL.
 * 0x27f = 639 and 0x1df = 479 are the field's LAST coordinates, so the test is
   "cursor on the extreme pixel", not "within k of the edge".
 * The three guards (0x54719 shift-latch==0, 0x54721 [core+0x489e]==0,
   0x54739 screen-stack state word != 0) all short-circuit to eax=-1, i.e. they
   suppress corner-ness rather than widen it.
 * The effect fires ONLY ON CHANGE (0x54788): the index is stored to
   [core+0x24da8] and fn_0x5a1e4(core, edx = corner+4, or 0 when leaving a
   corner) is called. ROLE: this block is TRIGGER + PREDICATE; fn_0x5a1e4 is
   the RESOLVER.

## F2 THE RESOLVER IS THE CURSOR-SHAPE SETTER — THE GLYPH IS A MOUSE SHAPE, NOT
##   A PAINTED OVERLAY (D46 role assignment)
fn_0x5a1e4 (0x5a1e4..0x5a205, runtime bytes, work/r1/tP19CORNER_5a1e4.out):
    5a1e8 mov edi,[esi+0x24da4] ; 5a1f0 test edi,edi ; je 0x5a1f9
    5a1f4 cmp ecx,-1 ; jne 0x5a203
    5a1f9 mov eax,[DS 0x484f8] ; 5a1fe call 0x30a60
i.e. the shape setter fires when the shift latch is 0 OR ecx==-1 (the
leave-corner call), and `edx` (corner+4) is the shape id handed to fn_0x30a60
via its documented register contract (t344 S3: "fn 0x30a60: esi:=edx ...
ebx==0 -> ecx := [eax+0x733] = the MOUSE.SHP handle"). With ebx=0 and ecx=0
from 0x547a0/0x547a2 the shape id is edx.

SO THE VENDOR'S "Exit <ESC>" IS THE *CURSOR SHAPE*: entering a corner selects
MOUSE.SHP shape 4/5/6/7 (corner index + 4), leaving selects shape 0 (the
default). That is exactly why the glyph's four records in mouse.shp are
byte-identical 78x47 planes with CORNER-ANCHORED signed bboxes — k4 (0,0),
k5 (-77,-46), k6 (77,0), k7 (-8,-8) (docs/re/shp.md S27/S28) — a shape pinned
to a corner rides the cursor and needs no painted overlay, and the corner
anchor differs per corner while the art does not.

D46 ROLE LEDGER for this behaviour:
  TRIGGER     0x54788 change-of-corner-index (mouse pump, motion only) for the
              SHAPE; and separately 0x549e4..0x54a1c (left button held +
              corner index != -1 -> fn_0x57020 POP-STATE, t319/_wip_tMSG45GESTURE
              F3) for the EXIT ACTION.
  PREDICATE   0x5473b..0x54783 exact-pixel corner test (F1) + the three guards.
  RESOLVER    fn_0x5a1e4 -> fn_0x30a60 cursor-shape set.
The port currently ports the RESOLVER's visual (a painted 78x47 glyph) under a
HOVER predicate it invented (kCornerProbePx = 24), and does not port the
press-triggered POP-STATE at all. Per D46 the press->pop leg stays BLOCKED
(porting it is a behaviour change needing its own witness); the EXTENT question
this task was assigned is fully answered by F1.

## F3 THE EXTENT MEASURED LIVE: the corner index is nonzero at EXACTLY FOUR
##   PIXELS — 13/13 probes, all three guards clean (scripts/tP19_corner_index_live.py,
##   work/r1/tP19CORNER_index_live.out, live session display :9, 2026-12-28)

Protocol: RFB->XTEST MOTION ONLY (never click — 0x549d1..0x54a1c makes a LEFT
PRESS with index != -1 POP A SCREEN STATE, fn_0x57020; a click on a race slot
sends msg 62). Park the pointer, wait for the ring writer's next autosave
(~10 s cadence), read the FIELD out of the save: [core+0x24da8] s32 (core =
DS+0x7a35c, ships.md:1747 rebase law), plus the three guards [core+0x24da4],
[core+0x489e], [core+0x4226]>>16 and the sampler words [DS 0x484ec]/[0x484f0]
(which confirm the motion landed where it was sent).

    probe            sent     IDX  guards(latch,g2,state)
    park             200,400   -1   0,0,1   OK
    br_exact         639,479    3   0,0,1   BOTTOM-RIGHT      <- the ONLY BR hit
    br_in1           638,478   -1   0,0,1
    br_in2           637,477   -1   0,0,1
    br_in6           633,473   -1   0,0,1
    slot7_c          619,457   -1   0,0,1   <- the port's failing probe (tP18 F11)
    br_in20          620,460   -1   0,0,1
    x_exact_y_off    639,460   -1   0,0,1   one axis exact is NOT a corner
    y_exact_x_off    620,479   -1   0,0,1
    tl_exact           0,0      0   0,0,1   TOP-LEFT
    tr_exact           639,0    1   0,0,1   TOP-RIGHT
    bl_exact           0,479    2   0,0,1   BOTTOM-LEFT
    park_again       200,400   -1   0,0,1

13/13 match the static exact-pixel prediction, 13/13 conclusive (guards clean).
THE VENDOR'S CORNER PROBE EXTENT IS 1 PIXEL, not 24. The port's
kCornerProbePx = 24 (exitpopup.h:34, "[port default]") is refuted, and with it
tP18 F11's premise that the port swallows race slots 5-7 where the vendor does
not: at slot 7's centre the vendor's own index is -1.

## F4 THE CORNER EFFECT IS A CURSOR SHAPE, AND IT PAINTS FLUSH TO THE CORNER
##   (measured, with an honest intermittency caveat)

The effect fn the index drives (0x5479d `lea edx,[eax+4]` -> fn_0x5a1e4 ->
fn_0x30a60, t344 S3: ebx=0 -> ecx := [mouse+0x733] = the MOUSE.SHP handle,
edx = the shape id) selects mouse.shp shape corner_index+4 = k4..k7 — the four
BYTE-IDENTICAL 78x47 "Exit <ESC>" planes (shp.md S27/S28). So the glyph IS the
cursor shape, not a painted overlay, which is why the four records share one
plane and differ only in their corner-anchor signed bboxes.

PAINT WITNESS (scripts/tP19_corner_glyph_live.py, work/r1/tP19corner2/):
the glyph's lime text is a unique detector (the decoded k5 plane has 1440 lime
(116,228,8) px at 4x = 90 at 1:1; the map chrome around all four corners has
zero lime). At the bottom-LEFT and bottom-RIGHT exact corners the FULL glyph
paints flush (BR box navy field 1775 px == the plane's complete navy field at
1:1 = 28400/16; lime bbox (581,458)-(617,468) = +19/+25 inside the flush
(562,433)-(639,479) box; BL lime (19,458)-(55,468) = +19/+25 inside
(0,433)-(77,479)); leaving the corner clears it (bl_in1/br_in1 lime 0).
TOP-RIGHT RENDERS NOTHING: tr_exact delta = 20 px = the cursor arrow only,
lime 0 — consistent with k6's signed anchor putting the plane off-screen at
that corner (the port's own header reads k6 as (77,0): at cursor (639,0) that
anchor places the plane fully outside 640x480). NAMED SEAM, not ported: the
per-corner anchor mapping (which of k4..k7 the vendor selects for which corner)
is INFERRED from the flush bboxes of the three corners that paint; only three
of four corners are witnessed.

INTERMITTENCY CAVEAT (honest, do not paper over): two LATER sweeps
(work/r1/tP19corner3, tP19corner4, tP19corner5 — dwell 0.5/2/5/10/20 s and a
leave-and-revisit control) found ZERO lime at all four corners WHILE the index
read 0/1/2/3 from the save at the same instants (tP19corner4 correlates frame
and save in one run: TL idx=0, TR idx=1, BL idx=2, BR idx=3, near-corner -1,
guards clean). So the index law is rock solid and the PAINT is intermittent:
it was observed in one sweep at 3 of 4 corners and not reproduced in two later
sweeps at the same coordinates with the index verified set. Candidate cause
(NOT measured): the per-window cursor chooser fn_0x1be10 (t344 S4: fires iff
[eax+0x41]==ds:0x7d35e, shape = [win+0xb8]+{0,6,8}(+1)) re-runs after the
corner setter and overwrites shape k4..k7 back to the window's own shape, so
the glyph survives only until the next chooser pass. TRIGGER for the PAINT is
therefore NOT fully closed per D46; the TRIGGER for the INDEX is closed
(F1+F3) and the TRIGGER for the EXIT ACTION is closed (left-press +
index != -1 -> 0x549e9 -> fn_0x57020 POP-STATE, t319/_wip_tMSG45GESTURE F3).

## F5 PORT CONSEQUENCE (what this task changes, and what it deliberately does not)

CHANGES (measured): kCornerProbePx 24 -> 1. exitCornerFor with probe=1 IS the
exact-pixel predicate (left = px>=0 && px<1, right = px<=w-1 && px>=w-1 — the
existing clamps make probe==1 exactly "on the extreme pixel", the same four
pixels the vendor's index fires on). This fixes tP18 F11's defect (at probe 24
the port painted the 78x47 glyph over race slots 5-7 (x 562..639 vs the strip
474..632, y 442..472 vs the glyph's 433..479) and swallowed the slot-7 hover;
at probe 1 the glyph box exists only when the cursor is ON the corner pixel,
which is the vendor's own geometry (F3). The click leg at ui.cpp:2392 uses the
SAME predicate, so the corner-click-exits affordance narrows to the exact
corner — which is ALSO the vendor's geometry (0x549e4 requires index != -1,
i.e. the exact pixel, plus the held left button at 0x549d1).

DOES NOT CHANGE (named seams, D46):
 - The overlay-vs-cursor-shape MECHANISM: the port paints a flush overlay at
   the probe point; the vendor sets a corner-anchored CURSOR SHAPE. At the
   exact corner pixel the two coincide on the measured flush bbox; they differ
   only while the cursor is in flight near a corner. Re-porting it as a cursor
   shape needs the PAINT trigger (F4 caveat) first.
 - The TOP-RIGHT corner rendering nothing in the vendor (F4): the port keeps
   painting TR flush; one unreproduced sweep + an inferred anchor is not a
   licence to suppress a feature.
 - The t425 click leg's POP semantics (unwind-one-level) already matches
   fn_0x57020's pop-one-level; no change.
