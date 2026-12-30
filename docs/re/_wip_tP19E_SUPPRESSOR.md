# tP19E-CORNERCURSOR — the suppressor word [core+0x24da4] is the MOUSE-BUTTON-HELD cursor mode, not a modal/dialog suspend

Parent task: docs/STATE.md NEXT tP19E-CORNERCURSOR. Prerequisite doc:
docs/re/_wip_tP19E_CORNERTRIG.md (trigger already measured). All addresses are
PAYLOAD offsets in save 51.sav (H=0x88, P0=0x1bf450, runtime = payload +
0x1aa928; DS runtime 0x242000). Self-test DS+0x1ca1 == b'abres%02d' PASSING on
every read below. Decode from the SAVE's runtime code bytes per notation law
tNOTATION-1 (scripts/tALTCHORDG_disp.py, scripts/tP19e_dump.py,
scripts/tP19EC_callers.py); Ghidra's active program is work/ascend_restored.bin
(image base 0) whose addresses equal these payload offsets.

## F1 CENSUS OF [core+0x24da4] — 16 instructions, ALL in one function body
`scripts/tALTCHORDG_disp.py 24da4` (the disp-census tool, NOT a byte grep — see
the capstone mem.disp/imm aliasing note in that script's docstring) prints
exactly 16 hits, and the `IMM mov esi,0x24da4` lines are the modrm-sib
mis-decode shadows of the 8 real memory hits (each real hit is
`<op> [esi+disp32]`, and the disp32 bytes also decode as `mov esi,imm32` one
byte in). The 8 REAL memory sites:

  WRITERS (4)
    0x54532  mov dword [ecx+0x24da4], 0        (init/clear; see F3)
    0x546a5  mov dword [esi+0x24da4], -1       (ENTER)
    0x546d0  mov dword [esi+0x24da4], ebx      (EXIT; ebx==0 proven at 0x546c5)
    0x54b10  mov dword [esi+0x24da4], 0        (clear; see F4)
  READERS (4)
    0x54687  cmp dword [esi+0x24da4], 0        (ENTER gate)
    0x546b6  cmp dword [esi+0x24da4], 0        (EXIT gate)
    0x5470e  mov edi,[esi+0x24da4] / test / jne 0x54788   (CORNER GATE)
    0x54a88  cmp edi, [esi+0x24da4]            (the msg-0xc-vs-4 poster gate,
                                               already law'd in
                                               docs/REFUTED-ROUTES.md t319
                                               amendment 2 + tFLEETMAP-adjacent
                                               notes — NOT this task's subject)
    0x5a1e8  mov edi,[esi+0x24da4]             (the corner-setter suppressor
                                               this task was assigned to name)

ALL FOUR WRITERS AND ALL FIVE READERS live in the payload range
0x54532..0x54b10 plus the one callee 0x5a1e4. Ghidra: the site at 0x54b10 is
inside FUN_00054650 (body 0x54650..0x54d15 — the same input pump that holds the
corner-index computation and the ALT dispatcher), and 0x54532 is NOT inside any
Ghidra function (`get_function_by_address 0x54532` -> "No function found"; it is
the tail of the preceding function, see F3). So the word is PRIVATE TO THE INPUT
PUMP. It is not a global modal/dialog mode: no window code, no dialog code, no
day-advance code touches it. That answers the assignment's branch question
directly — "if only the corner site is affected, the word is a corner-specific
mode; if the other six too, it is a global cursor-suspend". Neither framing was
right: it is a THIRD thing, a button-held cursor mode that happens to gate the
corner site.

## F2 THE "8 CALLERS OF 0x5a1e4" IN THE ASSIGNMENT IS A BYTE-GREP PHANTOM LIST
STATE.md's NEXT ACTION listed callers `0x1b7aa 0x1be54 0x27c3b 0x27cab 0x28c6d
0x28d44 0x547a6 0x54a06`. Verified two ways this iteration:
 - scripts/tP19EC_callers.py (E8 rel32 scan over the runtime code span) decodes
   those addresses as DATA/misaligned bytes — e.g. 0x1b7aa decodes `mov ebp,eax`
   and 0x27c3b decodes `push 0`, i.e. they are not call instructions at all.
 - Ghidra `get_function_callers(address=0x5a1e4)` -> total 3:
   FUN_0001be10 (0x1be10), FUN_00028bd8 (0x28bd8), FUN_00054650 (0x54650).
So the setter has THREE callers, and the only one in the input pump is
FUN_00054650 at 0x547a6 (the corner edge). The other two are the same
0x5a1e4-with-ecx-? question; see F5.

## F3 THE ENTER/EXIT PAIR IS DRIVEN BY THE BUTTON-HELD WORD  (0x54673..0x546d6)
Verbatim from the save's runtime bytes (scripts/tP19e_dump.py 0x54650 0x547c0):

```
0x54673  mov  edi, dword [0x28a4ac(DS+0x484ac)]   ; THE INPUT TO THE LATCH
0x54679  mov  dword [esi+0x48b2], -1
0x54683  test edi, edi
0x54685  je   0x546b6                    ; word == 0 -> take the EXIT leg
0x54687  cmp  dword [esi+0x24da4], 0
0x5468e  jne  0x546b6                    ; already entered -> no re-enter
0x54690  cmp  dword [esi+0x489e], 0
0x54697  jne  0x546b6                    ; second gate (see F4)
0x54699  mov  edx, 1                     ; shape index 1
0x5469e  mov  eax, 0x28a4f8(DS+0x484f8)  ; the cursor object
0x546a3  xor  ebx, ebx
0x546a5  mov  dword [esi+0x24da4], -1    ; WRITE -1  = latch SET
0x546af  call 0x30a60                    ; set cursor shape 1
0x546b4  jmp  0x5470e
0x546b6  cmp  dword [esi+0x24da4], 0
0x546bd  je   0x5470e                    ; not latched -> nothing to do
0x546bf  mov  ebx, dword [0x28a4ac]
0x546c5  test ebx, ebx
0x546c7  jne  0x5470e                    ; still held -> stay latched
0x546c9  mov  eax, 0x28a4f8(DS+0x484f8)
0x546ce  xor  edx, edx                   ; shape index 0
0x546d0  mov  dword [esi+0x24da4], ebx   ; WRITE 0    = latch CLEAR (ebx==0)
0x546d6  call 0x30a60                    ; restore cursor shape 0
0x546db  mov  ecx,[esi+0x3002] / cmp -1 / je 0x5470e
0x546e6..0x54709  call 0x56ca4 (ebx=6, edx=[esi+0x3002]) and
                  call 0x56ca4 (ebx=7, edx=[esi+0x3002])   ; the release posts
```

So [core+0x24da4] is a TRANSITION LATCH on the global word DS+0x484ac: -1 for
the whole time that word is nonzero, 0 while it is zero, and the latch's
transitions themselves set cursor shape 1 (on) / shape 0 (off). It is therefore
NOT a corner-specific mode and NOT a dialog mode — it is the "a button is
currently held, so the cursor is in its held skin" mode, and the corner gate at
0x5470e simply declines to compute a corner index while that mode is on.

WHAT DS+0x484ac IS is the remaining half of the naming question: see F4.

## F4 THE SUPPRESSOR IS THE SHIFT-HELD CURSOR LATCH — NAMED (this closes the
## naming question the task asked)
The latch's only INPUT is global word DS+0x484ac, read at 0x54673 (ENTER leg)
and again at 0x546bf (EXIT leg). That word's writer is fn 0x2a5f0, verbatim
from the save's runtime bytes (scripts/tP19e_dump.py 0x2a5f0 0x2a650):

```
0x2a5f4  mov ah,2 / int 0x16            ; BIOS KEYBOARD SHIFT-FLAGS service
0x2a611  and bl,1                        ; AL bit0 = RIGHT SHIFT
0x2a61a  jne 0x2a629                     ;   held -> -1
0x2a61c..0x2a627  dl = AL & 2            ; AL bit1 = LEFT SHIFT
0x2a627  je  0x2a635                     ;   not held -> store 0
0x2a629  mov dword [0x28a4ac], -1        ; EITHER SHIFT HELD
0x2a635  mov dword [0x28a4ac], ebx       ; (ebx = AL&1 = 0 on this road) not held
```
This agrees with the BINDING tMSG45GESTURE amendment in
docs/REFUTED-ROUTES.md: "the full decoded field map is bit0/1 SHIFT -> 0x484ac,
bit2 CTRL -> 0x484a8, bit3 ALT -> 0x484a4" (fn 0x2a5f0 = INT 16h AH=2, NOT a
mouse poll — the older t320 "button-held" reading is REFUTED there). So the
NAME of [core+0x24da4] is: **SHIFT-HELD CURSOR MODE LATCH** (-1 while either
SHIFT key is held, 0 otherwise), maintained by the input pump fn 0x54650.

What the latch does, all inside fn 0x54650 (the same pump as the corner edge):
  ENTER  (0x54687..0x546b4): iff DS+0x484ac != 0 AND latch == 0 AND
         [core+0x489e] == 0  ->  latch := -1 AND cursor shape := 1
         (0x546af call 0x30a60 with edx=1, eax = cursor object 0x28a4f8 =
         DS+0x484f8, whose shape table is DATA\MOUSE.SHP — the string literal
         at DS+0x1764 measured this iteration).
  EXIT   (0x546b6..0x54709): iff latch != 0 AND DS+0x484ac == 0  ->
         latch := 0 AND cursor shape := 0, then posts msg 6 and msg 7 with
         edx = [core+0x3002] (0x546f3 / 0x54709).
  CORNER GATE (0x5470e..0x5471b): `mov edi,[esi+0x24da4]; mov eax,-1;
         test edi,edi; jne 0x54788` — while the latch is SET the corner index
         is FORCED to -1, so the k4..k7 corner cursor is never selected and the
         corner-click screen-pop at 0x549e9..0x54aca cannot fire.
  FOURTH WRITER 0x54b10 (pump right-button region): iff [DS+0x484d4] != 0 (the
         RIGHT button word per tMSG45GESTURE's field map) AND latch == -1 ->
         latch := 0 and call 0x309d4 (the cursor restore sibling of 0x30a60).
  INIT 0x54532: latch := 0 alongside [core+0x489e]:=0, [core+0x24d9c]:=0,
         [core+0x24da0]:=0, [core+0x24da8]:=-1 — one core-init block that
         initialises the corner index to -1 in the same breath. Not inside any
         Ghidra function body (get_function_by_address 0x54532 -> none).

ANSWER TO THE ASSIGNMENT'S BRANCH QUESTION: neither option it offered. The word
is not corner-specific (it has three other readers in the pump) and not a
modal/dialog suspend (no window or dialog code touches it; the modal-pump flag
is a DIFFERENT field, [core+0x489e], set -1 by FUN_0005558c's loop and cleared
at 0x54a26 / 0x54ecb / 0x56324 / init 0x5450a). It is the SHIFT-held cursor
mode, and the corner gate is one of four consumers of it.

## F5 THE FULL CORNER PREDICATE CHAIN (0x5470e..0x54788, fn 0x54650)
eax is preset to -1 at 0x54714, then four gates must all pass for it to become
0/1/2/3 (tP19-CORNERPROBE's exact-pixel law):
  P1 0x54719 [core+0x24da4] == 0   (SHIFT not held)          <- this task
  P2 0x54721 [core+0x489e] == 0    (no modal message pump: -1 is set by
                                    FUN_0005558c's loop, cleared on pump exit)
  P3 0x5472e [core+0x4226] >> 16 != 0   (a nesting counter's high word —
                                    inc'd at 0x57207, dec'd at 0x5711e; its
                                    non-window-meaning is NOT measured here)
  P4 0x5473b..0x54783 exact-pixel corner test on DS+0x484f0 (Y) / DS+0x484ec (X)
Then the TRIGGER edge 0x54788 `cmp eax,[esi+0x24da8] / je 0x547ab` and the
EFFECT 0x547a6 -> 0x5a1e4 (shape = corner+4).
LIVE VALUES in save 51.sav (member = linear + H, core = guest-linear 0x2bc35c):
  core+0x24da4 = 0        (shift not held at save time — latch clear)
  core+0x24da8 = 3        (corner index = 3, i.e. pointer parked at 639,479)
  core+0x489e  = 0        (no modal pump)
  core+0x4226  = 0x00010012  (high word 1 -> P3 passes)
  DS+0x484ac   = 0        (shift word clear)
  DS+0x484f0   = 479      DS+0x484ec = 639   (the exact bottom-right corner)
That is a self-consistent witness: all four gates pass and the stored corner
index is exactly the value the P4 law predicts for the stored pointer position.
It does NOT witness the k4..k7 cursor being displayed (that would need a
capture, which this task is scoped not to run).

## F6 SETTER SHAPE (for the port): FUN_0005a1e4 decompiles to exactly
```
if ((*(int*)(param_1 + 0x24da4) == 0) || (param_3 == -1)) FUN_00030a60();
```
(__regparm3; Ghidra FUN_0005a1e4). The corner call site 0x547a6 passes
ecx = 0 (0x547a2 `xor ecx,ecx`), so the `|| param_3 == -1` bypass NEVER
applies on the corner edge — the suppressor is absolute there. Ghidra's
caller list for 0x5a1e4 is 3 (FUN_0001be10, FUN_00028bd8, FUN_00054650); the
other two are the mouse-shape-table loader paths and are not corner edges.

## F7 THE PORT DECISION (DO(2) precondition MET) AND ITS MEASURED CONSTRAINTS
The assignment's condition was: port the edge trigger ONLY IF the suppressor's
writers are named AND readable. F4 names them. So the port is licensed, under
these MEASURED constraints, each of which was measured this iteration and none
of which is an inference:

 (a) SHAPE INDEX LAW: shape = corner_index + 4 (0x5479d `lea edx,[eax+4]`), and
     the shape table is the cursor object's [obj+0x733] whose library string is
     the literal at DS+0x1764 = `DATA\MOUSE.SHP` (read this iteration). So the
     four corner shapes ARE mouse.shp k4..k7 — the same records the painted
     overlay already uses.
 (b) THE FOUR CORNER RECORDS ARE THE SAME PICTURE AT FOUR ANCHORS. Re-measured
     from extracted/ascend01/data/mouse.shp this iteration with the shp.h row
     grammar: k4 bbox (0,0)-(77,46), k5 (-77,0)-(0,46), k6 (0,-46)-(77,0),
     k7 (-77,-46)-(0,0); all 78x47; the decoded 47x78 planes are BYTE-IDENTICAL
     (md5 232964623470c651 for all four, written-pixels + skip-mask). So only
     the ANCHOR differs, and the anchor is the pointer-hotspot offset: hotspot =
     (-L,-T) = k4 (0,0) top-left corner, k5 (77,0), k6 (0,46), k7 (77,46) —
     i.e. the glyph hangs INTO the screen from the corner pixel. That is exactly
     what rewrite/src/ui/exitpopup.h's exitPopupRect already computes, and
     exactly the hotspot expression the shipped cursor helper uses
     (ui.cpp:116 `SDL_CreateColorCursor(surf, -int(r.left), -int(r.top))`).
 (c) THE MECHANISM FITS, MEASURED: SDL 2.32.4 SDL_CreateColorCursor accepts a
     78x47 ARGB8888 surface with the hotspot at (77,46) and at (0,46) —
     /tmp/sdlcur3.c under `xvfb-run` on the x11 driver: "surface 78x47
     hotspot(77,46) create=OK", "surface 78x47 hotspot(0,46) create=OK", and it
     REJECTS a hotspot outside the surface ("surface 77x46 hotspot(77,45)
     create=FAIL err=Cursor hot spot doesn't lie within cursor"). So the
     hotspot rule (-L,-T) is in-bounds for exactly the four corner records and
     the shape is buildable. There is NO size ceiling hit at 78x47.
 (d) THE NAMED SCALE DELTA (do not paper over): SDL cursors live in WINDOW
     pixels, not logical pixels — SDL_RenderSetLogicalSize scales rendering and
     mouse EVENTS but not the OS cursor. The port asks for a 640x480 window and
     the WM rescales it to 512x384 (t394, D10), so a 78x47 cursor glyph covers
     78x47 device px = 97.5x58.75 logical px, i.e. 1.25x larger than the
     vendor's on that WM. The same delta ALREADY ships for the tGIZMO-TARGETMODE
     k10/k11 cursors (ui.cpp:8791) — this port inherits it, does not introduce
     it. Recorded here so the delta has one home.
 (e) ONE CHANGE-GUARDED CURSOR SLOT, NOT TWO. The vendor keeps a single
     (cursor-object, shape-index) pair in globals 0x2e408c / 0x2e4074 and
     re-applies ONLY when one changes (0x64ec1..0x64ece), and the corner index
     lives SEPARATELY in [core+0x24da8]. So the corner setter fires on the
     corner-index CHANGE EDGE and does NOT re-assert every frame; whoever wrote
     the shape slot last wins. The port must therefore share ONE installed-cursor
     slot between the corner glyph and the system-view target-mode cursor
     (installedCursorRec, ui.cpp:905), not keep two that fight per frame.
 (f) SUPPRESSION, PORTED: the port's analogue of DS+0x484ac is
     SDL_GetModState() & KMOD_SHIFT — the same two bits the BIOS INT 16h AH=2
     service reports (bit0 right-shift, bit1 left-shift, 0x2a611/0x2a61e), and
     KMOD_SHIFT is exactly SDL's OR of those two. Holding either SHIFT therefore
     suppresses the corner cursor AND the corner's exit affordance, matching
     0x5470e forcing the corner index to -1.
 NOT PORTED (named deltas, no measurement to port): P2 [core+0x489e] (a nested
 modal pump is running — FUN_0005558c's while-loop sets it -1; the port's
 modal-flag analogue is an inference, not a measurement) and P3
 [core+0x4226]>>16 (a nesting counter; census: high word == 1 in 20/20 saves
 read, so it never suppressed in any captured game state — a no-op in practice,
 which is why porting it would add an unmeasured gate that never fires).

## F8 PORT DECISION (taken) + THE MEASURED SDL CONSTRAINT
DECISION: PORT the edge-triggered cursor shape and RETIRE the painted overlay,
per the assignment's DO(2) (suppressor named in F4 = precondition met), with
these measured facts in hand:
 - SDL 2.32.4 accepts the corner shapes MEASURED, not assumed: /tmp/sdlcur3.c
   under `xvfb-run -a` on the x11 driver — "surface 78x47 hotspot(77,46)
   create=OK" and "surface 78x47 hotspot(0,46) create=OK", and it REJECTS an
   out-of-bounds hotspot ("surface 77x46 hotspot(77,45) create=FAIL err=Cursor
   hot spot doesn't lie within cursor"). The port's makeShapeCursor sanity
   bound (ui.cpp `r.width > 64 || r.height > 64`, comment "vendor cursors are
   <=16x16") is FALSE for this library (k1 is 27x23, k4..k7 are 78x47 —
   measured from extracted/ascend01/data/mouse.shp this iteration) and must be
   raised to 128 (SDL accepted 128x128 in the same probe).
 - The four corner records are ONE picture at four anchors (F7a: decoded planes
   byte-identical, md5 232964623470c651 x4), and the hotspot (-left,-top) law
   the port's makeShapeCursor already uses lands the glyph INSIDE the screen
   from the corner pixel for all four (k4 (0,0), k5 (77,0), k6 (0,46),
   k7 (77,46)) — the same rect exitPopupRect computes, so the cursor swap is
   placement-neutral at the corner pixel.
 - ONE shape slot, last writer wins, every writer change-guarded (vendor
   globals 0x2e408c/0x2e4074, 0x64ec1..0x64ece). The port shares
   installedCursorRec between the corner glyph and the system-view target-mode
   cursor; the corner writer gets priority WHILE the corner index is set (the
   corner pixels are outside BatModeWnd 7,7,465,472, so the vendor's window
   chooser 0x1be10 gets no hover message there — the corner glyph persists
   while parked; leaving the corner lets the next chooser pass re-assert the
   ring, which the port reproduces by re-enabling the target writer).
 - SUPPRESSOR PORT: SDL_GetModState() & KMOD_SHIFT is the analogue of
   DS+0x484ac (INT 16h AH=2 bit0 right-shift / bit1 left-shift at
   0x2a611/0x2a61e; KMOD_SHIFT is SDL's OR of exactly those two). Shift-held
   forces the corner index to -1 (0x5470e), which kills BOTH the glyph and the
   corner-click affordance (the click leg 0x549de reads the STORED index
   [core+0x24da8]), so the port gates the corner click on !shift too.
 - NAMED, NOT PORTED: (i) the latch's shape-1/shape-0 swap on shift
   ENTER/EXIT (0x546af edx=1 / 0x546d6 edx=0 — mouse.shp k1 is 27x23, an
   arrow variant; a separate affordance with its own trigger chain, out of
   this task's scope); (ii) P2 [core+0x489e] modal-pump gate and P3
   [core+0x4226]>>16 (census: high word == 1 in 20/20 saves read, never
   suppressed in any captured state); (iii) the SDL cursor scale delta (cursors
   are window-pixel sized, not logical-pixel sized — same inherited delta as
   the shipped tGIZMO-TARGETMODE cursors); (iv) the vendor's corner-click
   modal-abort leg 0x549e9->0x54a26 (clears 0x489e instead of popping) and the
   index reset 0x54a12 (self-heals on the next pump pass — one-pass flicker
   at most).

## F9 LIVE WITNESS OF THE PORTED BEHAVIOUR (2026-12-29, Xvfb :79, x11 driver)
An outside XFIXES observer (XFixesGetCursorImage — it asks the X SERVER what the
pointer image is, so it cannot be fooled by the game's own log lines) run against
the built port (`ascendancy --ui --resume --campaign 999 --no-audio --seed 9`
under `SDL_VIDEODRIVER=x11`; witness source /tmp/tP19EC_cursorwitness.c, linked
-lX11 -lXfixes + libXtst.so.6 for the shift-hold; the tool warps the pointer and
reads the cursor after ~1.8 s of paint passes):

  x=320 y=240                      -> cursor 16x16 hotspot(7,7)  nonempty=176  sum=8bffffc4   (the arrow)
  x=0   y=0                        -> cursor 78x47 hotspot(0,0)  nonempty=3666 sum=7824a6a5
  x=639 y=0                        -> cursor 78x47 hotspot(77,0) nonempty=3666 sum=7824a6a5
  x=0   y=479                      -> cursor 78x47 hotspot(0,46) nonempty=3666 sum=7824a6a5
  x=639 y=479                      -> cursor 78x47 hotspot(77,46) nonempty=3666 sum=7824a6a5
  x=638 y=478 (one px in)          -> cursor 16x16 hotspot(7,7)  nonempty=176  sum=8bffffc4   (the arrow)
  x=639 y=479 WITH SHIFT_L HELD    -> cursor 16x16 hotspot(7,7)  nonempty=176  sum=8bffffc4   SUPPRESSED
  x=639 y=479 (shift released)     -> cursor 78x47 hotspot(77,46) nonempty=3666 sum=7824a6a5   (returns)

WHAT THIS PROVES, each line against a measured vendor law:
 - THE SHAPE IS THE VENDOR'S: nonempty (alpha!=0) pixel count 3666 EQUALS the
   written-pixel count of the decoded mouse.shp k4..k7 planes measured straight
   from the file with the shp.h row grammar (k4=k5=k6=k7 = 3666 written px of a
   78x47 plane), and the four corners report the SAME sum 7824a6a5 — matching
   the F7 finding that the four records are ONE picture at four anchors.
 - THE HOTSPOT LAW IS THE VENDOR'S: (0,0)/(77,0)/(0,46)/(77,46) == (-L,-T) of
   the four measured bboxes, i.e. the glyph hangs inside the screen from the
   corner pixel — the placement the retired paint rect had.
 - THE EXTENT IS EXACTLY 1 PX: (638,478) is the arrow, (639,479) is the glyph —
   tP19-CORNERPROBE's exact-pixel law reproduced in the shipped port.
 - THE SUPPRESSOR IS LIVE: holding SHIFT_L at the corner pixel returns the
   16x16 arrow, releasing it restores the 78x47 glyph. This is F4's law
   ([core+0x24da4] latch <- INT 16h AH=2 shift bits -> corner index forced -1)
   reproduced through SDL_GetModState()'s KMOD_SHIFT, witnessed end to end.
 - THE EDGE IS AN EDGE: the log shows "ui corner cursor shape 7" /
   "ui corner cursor released" printed on TRANSITIONS only, never per frame.
NOT WITNESSED (honest scope): pixel-identical ink vs the vendor's own rendered
cursor under DOSBox (the sum is compared against the DECODED FILE, not against
a DOSBox cursor grab), and the vendor's own shift-latch shape swap (shape 1 /
shape 0 at 0x546af/0x546d6) which this port deliberately does NOT implement
(named delta (ii)).

## F10 BONUS MEASUREMENT: THE LATCH'S OWN TWO SHAPES ARE THE ARROW AND THE ARROW+MARK
Measured from extracted/ascend01/data/mouse.shp with the shp.h row grammar
(k0's bbox quad lives at rec-0x08 == the final directory slot, per shp.cpp):
  k0  bbox (-1,-1)-(10,14)  WxH 12x16  hotspot (1,1)  palette {0,5,7,8,10,11,13,14,15}
      decoded = the plain arrow (8-px diagonal shaft + tail), i.e. the vendor's
      NORMAL cursor — this is shape index 0, what the latch's EXIT leg restores
      (0x546d6 `xor edx,edx` -> call 0x30a60).
  k1  bbox (-1,-1)-(25,21)  WxH 27x23  hotspot (1,1)  palette {0,4,5,6,7,8,10,
      11,13,14,15,242}  = THE SAME ARROW AT THE SAME HOTSPOT PLUS AN APPENDED
      MARK. Measured relation between the two planes (measured this iteration,
      row-by-row on the decoded planes): k1's bbox shares k0's top-left corner
      (-1,-1) and therefore its hotspot (1,1) exactly; k1's palette is a strict
      SUPERSET of k0's (k1 adds 4, 6, 242; k0 has no colour k1 lacks); decoded
      rows 0..13 are colour-IDENTICAL between the two, rows 14 and 15 differ,
      and k1 carries 7 EXTRA rows holding 96 written pixels to the lower right
      of the shaft. Written-pixel totals: k0 102, k1 208. [CORRECTED
      tP19E-SHIFTSHAPE F4, re-measured row-by-row over the shared 16x12 overlap
      with the shipped shp.h grammar (scripts/tP19ES_k0k1.py): the WRITTEN MASK
      is identical in 15 of the 16 shared rows — only row 15 differs — and FIVE
      pixels differ in colour (two 8->6, one 8->4, one 0->15, one unwritten->15)
      in the arrow's shaft and bottom edge. "rows 0..13 colour-identical, rows
      14 and 15 differ" is WRONG by those five pixels; the bbox, hotspot,
      palette-superset and written-count claims above all hold.]
      So shape 1 is the arrow with a mark appended, not a different pointer. This is shape index
      1, what the latch's ENTER leg sets
      while SHIFT is held (0x54699 `mov edx,1` -> 0x546af call 0x30a60).
So the vendor's SHIFT-HELD cursor is not a different pointer but THE ARROW WITH
AN APPENDED MARK at the same hotspot (1,1) — named delta (ii) is therefore fully
specified and cheap to port: the latch's ENTER/EXIT legs swap k1/k0 on the same
shape slot, and the corner glyph simply overrides while a corner is active
(because the corner gate 0x5470e forces the index to -1 while the latch is set,
the two never compete for the corner shape). PORTED NEXT (tP19E-SHIFTSHAPE):
the port currently restores SDL's default arrow for shape 0 (named delta (iii))
and has no shape-1 affordance at all.

SUPERSEDED BY tP19E-SHIFTSHAPE 2026-12-29 (docs/re/_wip_tP19E_SHIFTSHAPE.md):
both items of the "NOT PORTED" list in F8 that concern the latch — the k1/k0
swap (delta ii) and the SDL-arrow rest shape (delta iii) — are now PORTED. An
E8-rel32 call-site scan of the save's runtime code span shows the ENTER leg
0x546af calls the INNER setter 0x30a60 DIRECTLY (0x30a60 has exactly three
callers: 0x546af, 0x546d6, 0x5a1fe), so the shape-1 write never passes the
suppressing setter 0x5a1e4 and IS live; F8's framing of the swap as "a separate
affordance with its own trigger chain" understated it — it is the same latch, and
its ENTER leg simply bypasses the suppressor. F9's witness line "HOLDING SHIFT_L
at (639,479) -> the 16x16 arrow" was the PORT's SDL default arrow at the time,
not the vendor's shape; with the swap ported the same probe reads the vendor's
k1 (27x23 hotspot(1,1), 208 written px).
