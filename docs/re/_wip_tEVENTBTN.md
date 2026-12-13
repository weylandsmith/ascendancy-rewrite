# tEVENTBTN — does the EVENTWIN notice dialog lay its buttons by the tABILS1
# paint-time band law, or by the static windows.txt rects? (WIP)

TASK (docs/STATE.md NEXT ACTION 2026-12-13): decide whether the port's STATIC
EVENTBUTTON0/1 rects are a defect. OFFLINE ONLY: work/ascend_payload.bin
(base-0x88 NOT applied) + work/ascend_restored.bin (base applied) + capstone via
scripts/tMSGPARAM1_scan.py's resyncing scan().

## W0 THE INPUTS (measured from the extracted table this iteration)

extracted/ascend00/windows.txt (CRLF, verbatim this iteration):
  * EVENTWIN      ln 2187: TYPE 23, PARENT NONE, MOUSEFOCUS 0, rect
                  X0 60 Y0 100 X1 395 Y1 355, SHAPEFRAME -1, SENDMESSAGE 0.
  * EVENTBUTTON0  ln 2204: TYPE 0, PARENT EVENTWIN, MOUSEFOCUS 1, rect
                  70,320-180,345, SENDMESSAGE 50, SENDPARAM1 0.
  * EVENTBUTTON1  ln 2221: TYPE 0, PARENT EVENTWIN, MOUSEFOCUS 1, rect
                  275,320-385,345, SENDMESSAGE 50, SENDPARAM1 0.
  * ABILITYWIN    ln 2136: TYPE 22, SAME rect 60,100-395,355; its two
                  ABILBUTTON children are TYPE 0 with the FULL parent rect
                  60,100-395,355 (tABILS1 W9) — i.e. the EVENT buttons have
                  DISTINCT static rects while the ability buttons do not.
  So the discriminating question is narrow: does the EVENTWIN class's paint
  slot chain into the generic dialog layout pass 0x34a04 (which OVERWRITES the
  child rects at every repaint), or not?

## W1 THE CLASS-DESCRIPTOR REGION IS A FIXED-STRIDE VTABLE ARRAY (measured)

work/ascend_restored.bin u32 dump 0x886a0..0x88a60
(scripts/tEVENTBTN_class.py section (a)) shows repeating 6-dword groups:

    +0x00 ctor-A  +0x04 0x30d08 (universal msg dispatcher thunk, ships.md
    S1618)  +0x08 msg proc  +0x0c PAINT proc  +0x10 0x311b8  +0x14 0x316f0

i.e. stride 0x20 per class descriptor, and the +0x08/+0x0c msg/paint slot
layout is the one tABILS1 W2 established for ABILITYWIN.

## W1b NO CODE REFERENCES THE DESCRIPTOR ADDRESSES DIRECTLY (measured, negative)

Resyncing scan of the code segment 0x14bb0..0x82bb3+0x88 for immediates in
0x88800..0x88b00 (scripts/tEVENTBTN_class.py section (b)) returns ONLY false
positives (`mov eax,0x888`, `[esi+0x888]` displacement hits, `mov edi,0x88888888`
in a fill). The table is reached through the window record field +0xa7
(docs/re/ships.md WINDOW-CLASS DISPATCH LAW: `mov ecx,[win+0xa7]; call [ecx+4]`),
and +0xa7 is loaded with a TABLE-RELATIVE immediate by each TYPE's ctor — see W2.

## W2 THE windows.txt TYPE -> CLASS-TABLE DISPATCH IS MEASURED, AND EVENTWIN'S
## PAINT SLOT IS A BARE `jmp 0x34a04` — THE BAND LAW APPLIES

THE DISPATCH (fn 0x575e4 = the windows.txt parser, docs/re/_wip_t334.md:57). The
TYPE keyword arms are a cmp-chain on ecx = the parsed TYPE value; each arm calls
a small ctor that allocates the window and installs its class table at +0xa7:

    0x57994  cmp ecx,0x14 (TYPE 20 HELPWINDOW) -> call 0x33ee0  -> [+0xa7]=0x5cec
    0x579ea  cmp ecx,0x16 (TYPE 22 ABILITYWIN) -> call 0x37ac0  -> [+0xa7]=0x5d84
    0x57a15  cmp ecx,0x17 (TYPE 23 EVENTWIN)   -> call 0x2aa30  -> [+0xa7]=0x5b08
    0x57a40  cmp ecx,0x18 (TYPE 24)            -> call 0x2be88  -> [+0xa7]=0x5ad8
  (verbatim: 0x57a15 `cmp ecx,0x17` / 0x57a18 jne / 0x57a29 `call 0x78b4c`
   (allocate) / 0x57a34 `call 0x2aa30`; and 0x2aa30 =
      0x2aa31 call 0x33ee0                      ; build on the GENERIC dialog base
      0x2aa38 mov dword [eax+0xa7],0x5b08       ; *** OVERWRITE with EVENTWIN's own
      0x2aa42 call 0x2aa90                      ; [+0xdaf]=0 (one more field init)
   so EVENTWIN is the generic dialog with its msg/paint slots swapped.)

TABLE BASE LAW (measured, and it corroborates docs/re/ships.md's live-measured
table addresses exactly): the +0xa7 immediate is RELATIVE TO THE obj1 DATA
SEGMENT FILE BASE 0x82bb0, i.e. restored-file addr = 0x82bb0 + imm, runtime =
0x242000 + imm. Cross-check against the RUNTIME addresses ships.md measured live
(run 59.sav): COSMOSWnd table 0x247a4c == 0x242000+0x5a4c, BatModeWnd 0x2478e8
== +0x58e8, BatControlWnd 0x247850 == +0x5850, type-0 buttons 0x247cb8 ==
+0x5cb8, type-25 toggles 0x247ca0. FIVE independently live-measured tables land
on the same law, so the reading of the immediates is confirmed, not inferred.

THE CLASS TABLES THAT MATTER (restored-file dump of 0x82bb0+imm, this iteration):
    imm     file     runtime    ctor     msg      PAINT(+0xc)
    0x5cb8  0x88868  0x247cb8   0x30ad8  0x336b4  0x30fb4   <- plain TYPE 0 button
    0x5cec  0x8889c  0x247cec   0x33ef8  0x33ff8  0x34a04   <- GENERIC dialog
    0x5d84  0x88934  0x247d84   0x37ad0  0x37b6c  0x37cf8   <- ABILITYWIN (tABILS1)
    0x5b08  0x886b8  0x247b08   0x2aa4c  0x2b384  0x2b3b4   <- EVENTWIN (TYPE 23)
    0x5ad8  0x88688  0x247ad8   0x2be98  0x2bee0  0x2bfa8   <- TYPE 24
    0x5af0  0x886a0  0x247af0   0x2b3cc  0x2b414  0x2b48c   <- TYPE 18

*** THE MEASURED ANSWER: EVENTWIN'S PAINT SLOT 0x2b3b4 IS A ONE-INSTRUCTION
TAIL JUMP INTO THE BAND LAYOUT PASS:
    002b3b4  e9 4b 96 00 00   jmp 0x34a04
A whole-image resyncing call/jmp census for 0x34a04 finds EXACTLY TWO inbound
edges (scripts/tEVENTBTN_class2.py): the tABILS1 E8 call at 0x37cff (ABILITYWIN)
and this E9 jump at 0x2b3b4 (EVENTWIN). So the equal-column band pass
0x34aad..0x34b1d runs on EVERY EVENTWIN repaint too, and it OVERWRITES the
children's X0/Y0/X1/Y1 (+8/+0xc/+0x10/+0x14) — the same four fields the click
router hit-tests at 0x30e0e/0x30e17/0x30e20/0x30e29 (tABILS1 W9).

## W3 EVENTWIN'S OWN MSG PROC ARMS THE LAYOUT PASS ON MSG 1

EVENTWIN's class-table msg proc (+0x8 of table 0x5b08) is 0x2b384, verbatim:

    002b384  cmp dx,1
    002b388  jb  0x2b390
    002b38a  jbe 0x2b398                 ; dx == 1  -> the arm leg
    002b38c  cmp dx,0x32                 ; dx == 50 -> falls through to generic
    002b390  movsx edx,dx
    002b393  jmp 0x33ff8                 ; everything else: GENERIC dialog msg proc
    002b398  mov dword [eax+0x35],-1     ; *** ARM THE LAYOUT SLOT (same field
    002b39f  mov ebx,[eax+0xa7]          ;     the 0x34a95 band filter tests)
    002b3a5  mov dword [eax+0x39],-1
    002b3ac  xor edx,edx
    002b3ae  call dword [ebx+0xc]        ; *** repaint -> 0x2b3b4 = jmp 0x34a04
    002b3b1  xor eax,eax
    002b3b3  ret

Identical arm-and-repaint shape to the generic msg proc's msg-14 leg tABILS1 W5
measured (0x33ff8 -> 0x336b4 -> 0x30dbb `mov dword [eax+0x35],-1` ->
`call dword [ebx+0xc]`). And 0x30dbb is REACHABLE FROM AN EVENTWIN CHILD TOO,
because 0x2b384 forwards every non-1 msg to the generic proc 0x33ff8.

## W4 THE windows.txt PARSER PUTS EVERY TABLE CHILD INTO THE +0x67/+0x69 CHILD
## ARRAY THE BAND PASS ITERATES, AND THE CTOR DEFAULT LEAVES IT UNARMED

The band pass reads the child count at `[win+0x69]>>16` and the pointer array at
`[win+0x67]` (tABILS1 W1a). The ONLY writer of `[reg+0x67]` inside the windows.txt
parser fn 0x575e4 is 0x57c2c, and the attacher it calls is 0x30c20:

    0057c24  mov eax,[ecx+0x41]          ; the PARENT's window index
    0057c27  mov [edx+0x63],eax          ; child+0x63 = parent-index back-link
    0057c2a  mov eax,ecx                 ; eax = the newly parsed child record
    0057c2c  call 0x30c20                ; attach to the parent's child array
    (0x30c20: reads [parent+0x69]>>16 as the count, allocates a 0x17a0-byte
     0x50-slot array at 0x30c49 and stores it at [parent+0x67] at 0x30c5a,
     bound-checked against 0x14 = 20 children at 0x30c68.)

So a windows.txt `PARENT EVENTWIN` child IS in the array the band pass walks.
Its +0x35 at creation is 0, NOT -1: the window field-init routine 0x30b74 writes
    0030b99  mov dword [eax+0x35],0      ; 0030ba0 [eax+0x39]=0
i.e. the ctor default is ARMED-OUT (slot 0 = "placed"). A child only joins the
band when something sends it msg 14 (generic proc -> 0x30dbb writes -1) or msg 1
(EVENTWIN's own 0x2b398 writes -1).

## W5 *** THE HELP BLOCK'S `button` KEYWORD IS THE ARM: IT SENDS MSG 14 TO THE
## Nth EXISTING CHILD OF THE PARENT, SO THE windows.txt RECT IS OVERWRITTEN

The help-block child loader 0x34148's `button` arm (re-read verbatim this
iteration; tABILS1 W5 quoted only the tail):

    003442b  jne 0x34493                 ; keyword == 'button' (pool imm 0x19f1)
    003442d  cmp dword [ebp+0x5a],-1     ; first `button` record?
    0034433  mov dword [ebp+0x5a],0      ;   yes -> child index 0
    003443a  add dword [ebp+0x72],4      ; no  -> next child (index*4)
    0034443  inc ebx  / 0x34447 mov [ebp+0x66],ebx
    003444d  mov eax,[ebp+0x76] / 0x3444d mov eax,[eax+0x69] / sar eax,0x10
    0034456  cmp eax,[ebp+0x66] / jg 0x3446b   ; bound = PARENT's child count
    003446b  edx = [ebp+0x76]            ; the PARENT window
    0034471  edx = [edx+0x67]            ; the parent's CHILD POINTER ARRAY
    0034474  add edx,[ebp+0x72]          ; + index*4
    0034476  push 0                      ; param2 = 0
    0034478  mov ebx,0xe                 ; *** MSG = 14 ***
    003447d  mov edx,[edx]               ; the Nth child's WINDOW INDEX (+0x41)
    003447f  mov eax,0x7a35c             ; msg registry
    0034484  xor ecx,ecx                 ; param1 = 0
    0034489  call 0x56ca4                ; deliver NOW

THE LOADER DOES NOT CREATE A WINDOW. It takes the Nth child that windows.txt
already attached to the parent and sends IT msg 14, which the generic msg proc
routes to 0x30dbb: `mov dword [eax+0x35],-1` + repaint. So `button` in a help
block means "the Nth windows.txt child of this window JOINS THE BAND LAYOUT",
and N is the record's ordinal among the block's `button` records.

CONSEQUENCE FOR EVENTWIN (the defect, stated precisely): EVENTBUTTON0/1 are
windows.txt children of EVENTWIN (W4), the help blocks' `button` records arm
them (W5), and EVENTWIN's paint slot IS the band pass (W2). Therefore the
static rects 70,320-180,345 / 275,320-385,345 are the INITIAL rects only; on
the first repaint after the notice's help block is loaded they are overwritten
with the band x = X0+8..X0+327 = 68..387, y = Y0+217..Y0+247 = 317..347 split
into equal columns — 68..227 / 227..387 for two armed children, and the WHOLE
band 68..387 for one.

HELP-BLOCK CENSUS (fresh parse of extracted/ascend00/help.txt split on
`^help \S+$`): 36 blocks carry exactly 2 `button` records —
abil05/06/07/08/09/10/11/12/13/14/16/17/19/20, event00, event01, event03,
event04, event05, event06, event07, event08, event09, event15, event16, event17,
event18, event19, event20, event22, event23, event25, STATE00, endtut, abanship,
abanplan — and 110 blocks carry exactly 1. The EVENTWIN notices are the eventNN
ones, so the vendor's notice buttons are 2-column 68..227/227..387 for the 22
two-button events and full-band 68..387 for the one-button events.

## W6 THE GENERIC HELP-DIALOG OPENER 0x33f40 OVERWRITES THE WINDOW RECT — THE
## windows.txt RECT IS ONLY A PLACEHOLDER (this is the second half of the defect)

EVENTWIN's content loader is fn **0x2ab04** (called from the EVENTWIN pump
0x55ae8 family at **0x55b69**; it stores the event record at `[win+0xdaf]`, the
same field the TYPE-23 ctor 0x2aa30 zeroes via 0x2aa90). At 0x2ab4f it calls
**0x33f40**, the generic help-dialog opener:

    002ab2a  mov [ecx+0xdaf],esi        ; esi = the event record
    002ab4f  call 0x33f40               ; open the help block on this window

And 0x33f40, AFTER copying the title/text strings into [win+0xab]/[win+0xc9]
and calling the help-block loader 0x34148, OVERWRITES THE WINDOW RECT:

    0033f9f  mov eax,ecx / 0033fa1 call 0x34148   ; the help loader (arms the
                                                 ;   `button` children, W5)
    0033fa6  mov eax,[0x7e582]          ; the screen-mode word
    0033fb0  sar eax,0x10
    0033fb3  mov ebx,0x98               ; X0 = 152 by default
    0033fb8..0x33fd3  cmp eax with {0,1,7,8,0x10,0x14}; jne 0x33fda
    0033fd5  mov ebx,0x50               ; X0 = 80 for those six modes
    0033fda  mov [ecx+8],ebx            ; *** X0 = 80 or 152
    0033fdd  mov [ecx+0xc],edx          ; *** Y0 = 0x78 = 120 (edx from 0x33fab)
    0033fe0  add ebx,0x14f              ; X1 = X0 + 335
    0033fe6  add edx,0xff               ; Y1 = Y0 + 255
    0033fec  mov [ecx+0x10],ebx
    0033fef  mov [ecx+0x14],edx

So the runtime EVENTWIN rect at the six common screen modes is
**80,120 - 415,375**, NOT the windows.txt 60,100-395,355. Note both rects are
exactly 335 wide (X1 = X0+0x14f), which is why a frame-fitted pixel calibration
CANNOT tell them apart — only an absolute-scale grab can (W7).
NOTE 0x33f40 is also the ABILITY dialog's opener: 0x37b14 (the ABILITYWIN code
family — it formats the race-specific ability text via [0x7458e] at 0x37b1e and
format 0x1c8f) calls it at 0x37b5e, so ABILITYWIN's rect is overwritten the same
way. The band law's X0 is therefore the RUNTIME rect's X0, never the table's.

## W7 PIXEL WITNESS — THE BAND LAW ON THE RUNTIME RECT HITS TO <1 PX; THE
## PORT'S STATIC RECTS ARE REFUTED BY ~42 PX (scripts/tEVENTBTN_pixbar.py)

WITNESS: work/r1/t298-run2-swallowed-popup/_raw_11_popup.png — a banked vendor
grab of the event01/event15 notice "Construction of Industrial Megafacility is
complete on Cornucob I" (a help block with TWO `button` records; the same
screenshot t293 banked as the "swallowed End-Turn press" popup). Scale is
EXACTLY 1.0 (the DOSBox content box measures img x 80..719 / y 100..579 = the
640x480 guest screen with offset (80,100)), so guest coordinates are read off
directly with no fit — which is what makes this witness able to separate the
two 335-px-wide rect hypotheses.

MEASURED (scripts/tEVENTBTN_pixlaw.py then tEVENTBTN_pixbar.py):
  * DIALOG FRAME: bright frame columns at guest x 80.5 and 408.5 (the top frame
    row spans guest x 80..412), bright frame rows at guest y 120.5 and 369.5.
    -> the runtime rect, matching 0x33f40's 80,120-415,375 (frame drawn ~3 px
    inside X1/Y1), NOT windows.txt's 60,100-395,355. The left/top edges are
    EXACT (80.5 vs 80, 120.5 vs 120).
  * BUTTON BAR: ONE CONTINUOUS dark bar spanning guest x 87..407, y ~334..368
    (rows 325..328 are the message panel's own dark bottom, rows 329..333 the
    light separator, 369..371 the dialog's bottom frame line). NO GAP anywhere
    near guest x 180..275.
  * LABEL INK inside the bar (aggregate over y 337..367, gap tolerance 10 px):
    group guest x 135..199 centre 167.0 ("Go to Planet") and group 320..334
    centre 327.0 ("OK").

THE THREE HYPOTHESES SCORED (guest x label centres):
    H1 static windows.txt rects 70..180 / 275..385 -> 125.0 / 330.0
       measured deltas 42.0 / 3.0, and predicts a 95-px GAP at 180..275 that
       DOES NOT EXIST in the witness. REFUTED.
    H2 band law on the windows.txt rect (X0=60) -> band 68..387, columns
       68..227 / 227..387, centres 147.5 / 307.0. Deltas 20.5 / 20.0. REFUTED.
    H3 band law on the RUNTIME rect 0x33f40 writes (X0=80) -> band 88..407,
       columns 88..247.5 / 247.5..407, CENTRES 167.75 / 327.25. MEASURED
       167.0 / 327.0 -> DELTAS 0.75 AND 0.25 GUEST PX. HIT, and the bar's own
       extent 87..407 matches the predicted band 88..407 to 1 px.

So BOTH halves of the defect are measured: EVENTWIN's buttons are band-laid
(W2/W5), and the band is anchored on the rect 0x33f40 writes (W6), not on the
windows.txt row. tABILS1's W10 witnesses could not have caught the second half:
that witness was calibrated by fitting the dialog's own frame lines to
X0=60/X1=395, and since both candidate rects are 335 px wide the fit absorbs the
20-px offset exactly (sx 1.4313 either way; only ox shifts, 34.6 vs 6.0).
RE-COMPUTING tABILS1's READY witness with the CORRECTED calibration
(ox = 120.5 - 80*1.4313 = 6.0): measured ink centres img 245.0 / 477.0 become
guest 167.0 / 329.1, against the corrected band prediction 167.75 / 327.25 —
deltas 0.75 and 1.85 (tABILS1 itself measured +2.07 ink asymmetry on "Cancel").
So the ABILITY dialog is band-laid on X0=80 too, and abilitylaw.h's band
constant (kAbilityWin.x0+8 = 68) is 20 px too far LEFT.

## W8 THE RUNTIME RECT IS CONFIRMED A SECOND, INDEPENDENT WAY (the body text)

scripts/tEVENTBTN_pixtext.py (same witness, x-offset bug fixed — the first run
double-offsets x and its x numbers are NOT valid; the numbers below are the
corrected ones). Body-text ink inside the dialog interior:
  * line 1 ink rows guest y 250..259, x extent 101..375
  * line 2 ink rows guest y 263..272, x 101..153 ("Cornucob I")
  * line 3 ink rows guest y 289..299, x 101..387
Line pitch 250 -> 289 (2 lines apart) = 19.5 px/line, and the text LEFT EDGE is
guest x 101 on every line. The port's cited draw-box law is `box.x0 = win.x0 +
0xf` (0x5592b/0x55934, docs/re/ui-runtime.md:907): with the RUNTIME rect
win.x0 = 80 that is x0 = 95 (measured ink starts 101, i.e. 6 px of left inset
inside the box — consistent); with the windows.txt rect win.x0 = 60 it would be
x0 = 75, which the ink clearly does not reach (nothing left of 101 in the
interior). The body's `pos 10 120` anchor is likewise consistent with the
runtime origin (120 + 120 = 240 top of the body slot; the first ink lands 10 px
lower inside it, and the port's own ly=220 with the windows.txt origin is the
same 220 = 100+120 — so the TEXT anchor alone cannot separate the two rects,
but the FRAME EDGES at 80.5/408.5/120.5/369.5 and the BUTTON BAND at 87..407
both do, and both say the runtime rect).

## W9 VERDICT — THE PORT HAD TWO DEFECTS, BOTH MEASURED, AND tABILS1 INHERITED
## THE SECOND ONE

1. THE BAND LAW APPLIES TO EVENTWIN (W2: paint slot 0x2b3b4 == `jmp 0x34a04`;
   W3: EVENTWIN's own msg proc arms [child+0x35]=-1 and repaints; W5: the help
   block's `button` records arm the windows.txt children by index; W4: those
   children are in the [win+0x67] array the pass walks). The port's static
   EVENTBUTTON0 70,320-180,345 / EVENTBUTTON1 275,320-385,345 rects are NOT
   what the vendor draws or hit-tests.
2. THE BAND'S ANCHOR IS THE RUNTIME RECT, NOT THE windows.txt ROW. fn 0x33f40
   (0x33fda..0x33fef) overwrites [win+8/+0xc/+0x10/+0x14] with X0 = 80 (six
   screen modes incl. the one all banked captures use) or 152, Y0 = 120,
   X1 = X0+0x14f, Y1 = Y0+0xff. Measured witness: frame 80.5/408.5/120.5/369.5,
   button band 87..407, label centres 167.0/327.0 vs predicted 167.75/327.25
   (deltas 0.75 and 0.25 px).
   => band = x 88..407, y 337..367; 2 armed children -> 88..247 / 247..407;
      1 armed child -> the whole band 88..407 (centre 247.5).
3. tABILS1's LAW WAS RIGHT AND ITS CONSTANT WAS WRONG. Its band formula
   (X0+8 .. X0+0x147, Y0+0xd9 .. Y0+0xf7, equal columns) is confirmed again
   here on a SECOND dialog class with an absolute-scale witness. Its X0/Y0 came
   from the windows.txt row (60,100) because its own witnesses were calibrated
   by fitting the dialog's own frame to that row — and since 0x33f40 keeps the
   WIDTH (X1 = X0+0x14f = 335 in both), that fit is blind to the 20/20 offset:
   sx 1.4313 either way, only ox shifts (34.6 vs 6.0). Re-computing the tABILS1
   READY witness with the corrected ox = 120.5 - 80*1.4313 = 6.0 gives label
   centres guest 167.0 / 329.1 vs the corrected prediction 167.75 / 327.25
   (deltas 0.75 / 1.85, and tABILS1 W10 itself measured a +2.07 ink asymmetry on
   "Cancel"). So abilitylaw.h's band constants need the same +20/+20 correction.
4. WHAT THE ONE-BUTTON NOTICES DO (the discriminating case the assignment
   asked about): a help block with ONE `button` record arms ONE child, so the
   divisor at 0x34b02 is 1 and that button takes the WHOLE band 88..407 with
   its label centred at 247.5 — NOT the static 275..385 rect (centre 330).
   event21 and event24 are the one-button event notices (census W5).

## W9 THE ABILITY-WITNESS CALIBRATION IS PROVABLY BLIND TO THE ANCHOR (so it
## neither confirms nor refutes X0=80) — and the band SPLIT is confirmed by it

tABILS1 calibrated scratchpad/Chamachies-special-ability-ready.png by FITTING
the dialog's own frame lines (img x 120.5 / 600.0) to X0=60, giving
sx=1.4313, ox=34.62. That fit CANNOT distinguish X0=60 from X0=80, and the
algebra is closed, not hand-wavy: a predicted label centre c (guest px) lands
at img px  ox(H) + (H + c)*sx = (fL - H*sx) + (H + c)*sx = fL + c*sx — the H
cancels. So the witness tests the SPLIT only:
  fL + 87.5*sx = 120.5 + 125.2 = 245.7   vs measured label-1 centre 245.0
  fL + 247*sx  = 120.5 + 353.5 = 474.0   vs measured label-2 centre 477.0
Equal contiguous halves confirmed to 0.7 / 3.0 px; the ANCHOR is undetermined
by it. (An earlier draft of this section quoted "1.25/1.15 vs 19.0/21.4"
deltas from scripts/tEVENTBTN_pixabil.py — those numbers are WITHDRAWN: that
run's row detector locked onto a 535..675 dark run, not the button bar, so its
ink groups (421.5, 531, 555.5) were bar chrome, not labels. scripts/
tEVENTBTN_pixabil.py is kept but is NOT evidence; scripts/tEVENTBTN_pixbar.py
is.)

## W10 THE ANCHOR THEREFORE RESTS ON (a) THE ABSOLUTE-SCALE EVENTWIN WITNESS
## AND (b) THE SHARED OPENER — BOTH HOLD; THE PORT MOVES BOTH DIALOGS

(a) work/r1/t298-run2-swallowed-popup/_raw_11_popup.png is an 800x600 grab with
a MEASURED content box img x 80..719 / y 100..579 = the 640x480 guest screen at
scale 1.0, so guest px are absolute. Measured (scripts/tEVENTBTN_pixbar.py,
output banked at /tmp/pixbar.txt): dialog frame lines at guest x 80.5 / 408.5
and y 120.5 / 369.5 -> X0=80 Y0=120 (0.5 px), vs the windows.txt row's 60/100
(20 px out). Button bar dark run guest x 87..407 on rows 337..367 (predicted
band 88..407 / 337..367), label ink centroids 167.0 and 327.0 vs predicted
equal-half centres 167.5 / 327.0. The static windows.txt rects (70..180,
275..385) predict a 95-px GAP at 180..275 that is NOT in the witness (rows
337..367 are one continuous dark run 87..407) and centres 125/330 (42 px out on
button 1). H1 (static) and H2 (band on the table rect) are both REFUTED; H3
(band on the runtime rect) is CONFIRMED.

(b) The ABILITYWIN opener 0x37b14 calls the SAME generic help-dialog opener
0x33f40 at 0x37b5e (`e8ddc3ffff`), in the same call position as the EVENTWIN
notifier 0x2ab04's call at 0x2ab4f, and 0x33f40's rect write is UNCONDITIONAL
(0x33fa6..0x33fef, re-verified this iteration: `mov eax,[0x7e582] / sar eax,16`
then X0=0x98 (152) by default with `mov ebx,0x50` at 0x33fd5 for modes
{0,1,7,8,0x10,0x14}; Y0=0x78 always; `add ebx,0x14f` / `add edx,0xff`; stores
to [ecx+8],[ecx+0xc],[ecx+0x10],[ecx+0x14]). 0x33f40 is the LAST writer of
those fields before the msg dispatch, and the layout pass reads [win+8]/
[win+0xc], so whatever it wrote is what the band gets. [verified-code] for the
ability dialog, [verified-pixel] for the event dialog.
CAUTION kept open: 28 refs read [0x7e582] and ZERO writers exist in
0x14bb0..0x82bb0, so the mode value is set outside the scanned payload; the
port hard-codes the MEASURED mode class (X0=80) and the 152 branch stays an
open seam (no witness for a non-map-screen dialog).

## W11 ABILITYWIN ANCHOR: no absolute-scale pixel witness exists; the anchor
## for ABILITYWIN therefore rests on CODE ONLY (stated as such, not overclaimed)
work/r1/dbg-t330-20261107-073530/_raw_23_scr_specialab.png (800x600, same debug
rig as the EVENTWIN witness, content box img 80..719 x 100..579) contains NO
dialog frame lines at all (bright>120 tall columns: one at guest x 467 only;
dark<60 tall columns are map/panel chrome, not a 335-px dialog frame) — the
grab is a screen state without the modal up, so it cannot arbitrate. No other
absolute-scale ABILITYWIN grab exists in work/r1 (all ability-named PNGs
censused: 4 crops, 2 at 640x480 that are OUR port's renders —
work/r1/loop/ability-open.png and its t413_grading_page.py:95 copy
work/r1/d1page/d11/t414-ability-full.png, which is why their frame reads
60,100-395,355: that is the PORT's rect, not evidence about the vendor's).
So for ABILITYWIN the claim is: 0x37b14 calls 0x33f40 at 0x37b5e and NOTHING
between 0x37b5e and the paint-slot region 0x37cf8 rewrites [win+8/+0xc/+0x10/
+0x14] (measured: 0 such writes) — [verified-code]. The EVENTWIN pixel proof
covers the same 0x33f40 write that ABILITYWIN shares. SEAM left open: an
absolute-scale vendor grab of the ability dialog with the modal up would
upgrade this to [verified-pixel]; logged for the queue.

## W12 VERDICT + PORTED (tEVENTBTN CLOSED AT MEASUREMENT)

VERDICT: the EVENTWIN notice dialog lays its buttons by the SAME paint-time
band law as ABILITYWIN (both windows are opened through the one generic
help-dialog opener 0x33f40, and EVENTWIN's paint slot is a bare `jmp 0x34a04`
— W2/W3/W5 above), and the windows.txt EVENTBUTTON0/1 rects (70,320-180,345 /
275,320-385,345) are OVERRIDDEN at paint time exactly as tABILS1 proved for
ABILITYWIN. The discriminating one-button case (event21/event24, ONE `button`
record -> divisor 1 at 0x34b02 -> the OK takes the WHOLE band 88..407, centre
247.5) is settled by the same law; the port's static OK rect centred at 330.

THE PORT DELTA (all four sites now share ONE source of truth):
  * layout.h: kHelpDialogWin = 80,120,415,375 (the 0x33f40 runtime rect) +
    bandX0/X1/Y0/Y1(Rect) + buttonBandEdges(Rect,armed) (the 0x34b02 idiv
    split); noticeButtons() returns BAND COLUMNS (2-button: 88..247 / 247..407
    at y 337..367; 1-button: the whole 88..407).
  * abilitylaw.h/.cpp: kAbilityWin moved to the runtime rect 80,120-415,375
    (0x37b14 calls the same 0x33f40 at 0x37b5e and NOTHING between 0x37b5e and
    0x37cf8 rewrites +8/+c/+10/+14 — measured 0 writes); the band helpers now
    delegate to layout.h's (one law, one place).
  * ui.cpp notice draw: frame rect = kHelpDialogWin; body text anchor is now
    WINDOW-RELATIVE `int ly = nw.y0 + 120` (was the hard-coded 220 = 100+120
    off the dead table row; the witness's first body line measures guest y
    250..272 = y0(120)+130 ink top, i.e. anchor 240 + line ascent).
  * ui.cpp notice HIT: goRect/okRect now come from noticeButtons(topic) — the
    same call the painter uses — so paint and hit cannot disagree, and the
    one-button notices (21/24) hit the whole band instead of a 110-px well.
TESTS: test_speciesmenu_t409 (rect 80/120/415/375), test_researchnotice_tres21
(band columns 88..247/247..407 + one-button whole band),
test_abilityfire_tres23 + test_abilitygate_tabiluse (band 88..407, split 247,
y 337..367). Suite: 926 tests, 0 skipped, 0 failed.

OPEN SEAM (honest, not closed): the X0 mode switch at 0x33fa6 selects 152 for
screen modes OUTSIDE {0,1,7,8,0x10,0x14} and [0x7e582] has ZERO writers inside
the payload (28 readers, 0 writers in 0x14bb0..0x82bb0 — it is written by the
overlay/loader outside the scanned segment), so a dialog opened on a non-map
screen would sit at x 152. The port hard-codes the MEASURED map-screen class
(80) — the only class any witness shows. Needs a live capture to close.
