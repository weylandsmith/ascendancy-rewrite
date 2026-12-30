# tP19E-SHIFTSHAPE — the latch's k1/k0 swap is LIVE; the suppressor gates the OTHER writers

Parent task: docs/STATE.md NEXT tP19E-SHIFTSHAPE. Prerequisite docs:
docs/re/_wip_tP19E_CORNERTRIG.md and docs/re/_wip_tP19E_SUPPRESSOR.md F1..F10
(latch identity, corner gate, k0/k1 shapes — not re-derived except where this
doc re-measures and CORRECTS).

All addresses are PAYLOAD offsets in save 51.sav (H=0x88, P0=0x1bf450, runtime =
payload + 0x1aa928; DS runtime 0x242000; self-test DS+0x1ca1 == b'abres%02d'
passing on every read below). Decoded from the SAVE's runtime code bytes with
scripts/tP19e_dump.py per notation law tNOTATION-1. Shape planes measured with
scripts/tP19ES_k0k1.py (the shipped shp.h row grammar).

## F1 THE THREE CALLERS OF THE SHAPE SETTER 0x30a60 — MEASURED BY BYTE SCAN
An E8-rel32 scan of the runtime code span for callee 0x30a60 finds EXACTLY
THREE call sites: `0x546af` (the latch ENTER leg), `0x546d6` (the latch EXIT
leg) and `0x5a1fe` (inside the suppressing setter 0x5a1e4). The scan is
instruction-aligned (walks E8 opcodes and decodes the rel32 target), which is
why it does not reproduce the eight-entry byte-grep phantom list that
suppressor-doc F2 killed for 0x5a1e4.

THE SETTER 0x30a60 (verbatim, 0x30a60..0x30ab3):
```
0x30a62  mov  esi, edx              ; esi = shape index
0x30a64  mov  ecx, ebx              ; ecx = caller's library arg
0x30a66  test ebx, ebx / jne 0x30a70
0x30a6a  mov  ecx, [eax + 0x733]    ; ebx == 0 -> the cursor object's OWN table
0x30a70  test ecx, ecx / jne 0x30a85 ; no library -> error log 0x2c7, RET (no set)
0x30a85  test esi, esi / jge 0x30a9a ; shape < 0 -> error log 0x2c8, RET (no set)
0x30aa3  mov edx,esi / mov eax,ecx / call 0x64ea9   ; THE APPLY
```
0x64ea9 is the one-slot applier (globals DS+0xa208c object / DS+0xa2074 index,
re-apply only when one CHANGES — 0x64ec1..0x64ece, measured tP19E-CORNERCURSOR).
The applier has exactly two callers, both inside the shape library: 0x30a4d
(the restore sibling 0x309d4) and 0x30aa7 (0x30a60). So the shape slot has
exactly three live writers: 0x30a60, 0x309d4, and nothing else.

## F2 CORRECTION TO THE DRAFT CLAIM MADE EARLY THIS ITERATION
An earlier draft of this doc claimed the ENTER leg's `mov edx,1` was DEAD CODE
because 0x546af "calls the suppressing setter 0x5a1e4, whose first act is to
read the latch the ENTER leg set one instruction earlier". THAT IS WRONG and
the byte scan in F1 is the refutation: 0x546af calls **0x30a60 DIRECTLY**. The
suppressor 0x5a1e4 is a DIFFERENT function with THREE callers of its own
(0x1be54 the per-window chooser, 0x28c63 the drag-cancel path, 0x547a6 the
corner edge — all with `xor ecx,ecx`, so its `cmp ecx,-1` bypass never applies
at any of them; suppressor-doc F6 said the same for the corner edge alone).

CONSEQUENCE, and it inverts the task's premise: **the shift-press k1 shape write
IS LIVE.** The ENTER leg sets the latch and then applies shape 1 through a path
that never consults the latch. The suppressor gates the CORNER edge and the
per-window chooser, NOT the latch's own shape writes.

## F3 THE FULL SHAPE-SLOT LAW (all three writers, in pump order)
fn_0x54650 is the input pump; within ONE pass the order is: latch legs
(0x54673..0x54709), then the corner edge (0x5470e..0x547ab), then the
right-button leg (0x54af9..0x54b1f).

W1 LATCH ENTER 0x54687..0x546af — TRIGGER: DS+0x484ac != 0 (INT 16h AH=2 shift
   bits, fn 0x2a5f0) AND latch [core+0x24da4] == 0 AND [core+0x489e] == 0 (no
   nested modal pump). RESOLVER: latch := -1 (0x546a5) then `mov edx,1` /
   `mov eax,DS+0x484f8` / `xor ebx,ebx` / **call 0x30a60** (0x546af) = APPLY
   SHAPE 1 = mouse.shp k1. NOT gated by the suppressor (F2).
W2 LATCH EXIT 0x546b6..0x546d6 — TRIGGER: latch != 0 AND DS+0x484ac == 0
   (re-read at 0x546bf, so a still-held shift keeps the latch). RESOLVER:
   latch := 0 FIRST (0x546d0), THEN `xor edx,edx` / **call 0x5a1e4** (0x546d6).
   Because the latch is already 0, the suppressor's gate PASSES and shape 0 =
   mouse.shp k0 is applied. THEN 0x546db..0x54709 posts msg 6 and msg 7 to
   [core+0x3002] (see F6). The latch-clear-before-call ORDER is what makes the
   EXIT write land and the corner edge (below) not: it is the reason the vendor
   shows k0 on release and the corner glyph on the same pass.
W3 CORNER EDGE 0x5470e..0x547ab — the corner index is forced to -1 while the
   latch is set (0x5470e..0x5471b, tP19E-CORNERCURSOR), and on an index CHANGE
   the edge calls **0x5a1e4** with `xor ecx,ecx` (0x547a2), which the suppressor
   blocks ABSOLUTELY while the latch is set. So shift-held suppresses the corner
   glyph AND, because the corner write is blocked, the k1 shape from W1 stays on
   screen at a corner pixel. On release the same pass runs W2 (k0) and then the
   corner edge with the latch clear -> shape corner+4.
W4 RIGHT-BUTTON LEG 0x54af9..0x54b1f — TRIGGER: right button CHANGED
   ([DS+0x484e0] == -1) AND right button HELD ([DS+0x484d4] != 0, the held-state
   word per tMSG45GESTURE F5) AND latch == -1. RESOLVER: latch := 0 (0x54b10)
   and `call 0x309d4` (0x54b1a). fn_0x309d4 (0x309d4..0x30a5c) loads the library
   from the literal DS+0x1764 `DATA\MOUSE.SHP` if [obj+0x733] is null, stores
   **[obj+0x737] = 0** (0x30a32) and applies `edx = [obj+0x737]` (0x30a41) =
   **RECORD 0 = k0**. A disp-census of offset 0x737 over the whole code span
   (scripts/tALTCHORDG_disp.py 737) finds EXACTLY TWO instructions, both inside
   0x309d4: that store of 0 and the read. So the stored shape word is always 0
   and this leg also applies k0. Side effect worth naming: this leg is reached
   INSTEAD of the msg-5 right-press broadcast (0x54b21..0x54b36) — a right press
   while shift is held drops the k1 skin and swallows that pass's msg 5.
W5 BOOT RECOVERY 0x213d1 `mov eax,DS+0x484f8` / 0x213d6 `call 0x309d4` — the
   fifth writer of the slot, the library (re)load path; applies record 0 as well.

LIVE VALUES (20/20 saves in work/r1/playcap/save, 41..52 + 8 others): global
shape object DS+0xa208c == the cursor object's [obj+0x733] (DS+0x48c2b) in
20/20; global shape INDEX DS+0xa2074 == 0 in 20/20; [obj+0x737] == 0 in 20/20;
latch [core+0x24da4] == 0 and shift word DS+0x484ac == 0 in 20/20 (the saves are
all taken with no key held, as expected). The handle at DS+0xa208c resolves
through the POINTER-VALUE LAW (member = value + 0x88) to a blob whose header is
`1.10`, count 12, tsz 104, and whose 10435 bytes are BYTE-IDENTICAL to
extracted/ascend01/data/mouse.shp (md5 1780e582e9edb1b1418a025371b144c1). So
the shape table the latch indexes IS the shipped mouse.shp, and every captured
game sits on record 0.

## F4 k0 AND k1 MEASURED WITH THE SHIPPED DECODER (scripts/tP19ES_k0k1.py)
```
k0  bbox (-1,-1)-(10,14)  WxH 12x16  hotspot (-L,-T) = (1,1)  written 102 px
    palette {0,5,7,8,10,11,13,14,15}
k1  bbox (-1,-1)-(25,21)  WxH 27x23  hotspot (-L,-T) = (1,1)  written 208 px
    palette {0,4,5,6,7,8,10,11,13,14,15,242}
```
k1 IS k0 PLUS A MARK, and the correction to suppressor-doc F10's row claim:
F10 said "decoded rows 0..13 are colour-IDENTICAL between the two, rows 14 and
15 differ". Re-measured row-by-row over the shared 16x12 overlap: the WRITTEN
MASK (which pixels are painted at all) is identical in 15 of the 16 shared rows
— only row 15 differs (k0 paints its bottom edge at columns 6..10, k1 paints
column 6 plus a mark fragment at column 11) — and FIVE PIXELS differ in COLOUR
inside the shared rows: 2 px of k0 colour 8 become 6 in k1, 1 px of 8 becomes 4,
1 px of 0 becomes 15, and 1 unwritten px becomes 15 (all in the arrow's shaft
and bottom edge). So F10's "rows 0..13 colour-identical" is WRONG by five
pixels; the correct statement is one mask-differing row and five recoloured px.
The parts of F10 that hold and matter: the bbox top-left is IDENTICAL
((-1,-1) both), so the hotspot law (-L,-T) gives (1,1) for BOTH shapes — the
swap is same-hotspot, exactly as F10 concluded — k1's palette is a strict
superset of k0's (k1-only colours 4, 6, 242), and k1's 7 extra rows hold 96
written px forming a mark at columns 7..26, rows 16..22 (75 of those px lie at
columns >= k0's width, i.e. outside k0 entirely). Written totals 102 / 208 as
F10 reported. The mark reads as small text glyphs to the lower-right of the
arrow (see the ASCII planes the script prints).

## F5 THE PORT LAW (D46 chain complete for both legs)
  ENTER  TRIGGER shift word (SDL analogue: SDL_GetModState() & KMOD_SHIFT — the
         OR of exactly the two BIOS bits fn 0x2a5f0 reads) on a 0->nonzero EDGE
         (the latch itself is the edge detector) -> PREDICATE latch==0 &&
         [core+0x489e]==0 -> RESOLVER apply shape 1 (k1). PORTED.
  EXIT   TRIGGER shift word nonzero->0 on a latched latch -> RESOLVER latch:=0
         then apply shape 0 (k0). PORTED.
  SUPPRESSOR  the corner edge and the per-window chooser both call 0x5a1e4 with
         ecx==0, so while the latch is set NEITHER may write the shape slot.
         PORTED as a latch gate on the port's corner writer, its target-mode
         chooser writer, and its every-frame restore.
  NOT PORTED (named): (a) the ENTER leg's second predicate [core+0x489e] (no
         nested-modal-pump word exists in the port; already named unported in
         suppressor-doc F7); (b) W4's swallow of that pass's msg-5 right-press
         broadcast — porting it would change right-click semantics that other
         shipped tasks witnessed; the port keeps k1 on screen through a
         shift+right press instead of dropping it; (c) F6's msg 6/7 hover-refresh
         posts — the port has no mouse-capture window model with enter/leave
         messages (hover is recomputed per frame from SDL_GetMouseState), so a
         refresh post would be a no-op.

## F6 THE TWO POSTS AT 0x546f3 / 0x54709 ARE NAMED: MOUSE LEAVE/ENTER TO THE
## MOUSE-CAPTURED WINDOW — A HOVER REFRESH, NOT A REPEAT LEG
Verbatim 0x546db..0x54709 (runs only on the latch-EXIT road, AFTER the shape-0
apply):
```
0x546db  mov  ecx, [esi+0x3002]        ; THE MOUSE-CAPTURED WINDOW INDEX
0x546e1  cmp  ecx, -1 / je 0x5470e     ; no capture -> no posts at all
0x546e6  push 0 / mov ebx,6 / mov edx,ecx / mov eax,esi / xor ecx,ecx
0x546f3  call 0x56ca4                   ; POST MSG 6 (LEAVE) to [core+0x3002]
0x546f8  push 0 / mov ebx,7 / mov eax,esi / mov edx,[esi+0x3002] / xor ecx,ecx
0x54709  call 0x56ca4                   ; POST MSG 7 (ENTER) to [core+0x3002]
```
fn_0x56ca4 (0x56ca4..0x56cdf) verbatim: eax=core, ebx=msg id, edx=target index,
ecx=0, one stack arg; guard `[core+0x4226]>>16 >= 0` else return; 0x56cc4
computes edx*3 (via `lea eax,[edx*4]` then `sub eax,edx`) — the stride-12 window
table — and 0x56ccd `mov eax,[esi+eax*4+4]` indexes it, then `[win+0xa7]` is the
class vtable and 0x56cda `call [vtable+8]` is the window's message dispatcher.
[core+0x3002] IS THE MOUSE-CAPTURED WINDOW INDEX (docs/re/flowmap-fleetlist.md:
"0x568a1 edx = [core+0x3002] ; THE MOUSE-CAPTURED window index", "0x56aba
`mov [core+0x3002],eax` + 0x56ab1 posts msg 7 to the newly-captured window",
"the trio is the classic mouse protocol: msg 7 = ENTER the captured window,
msg 6 = LEAVE it, msg 8 = MOVE inside it"). Live value in the 20-save corpus:
-1 (nothing captured) in every save read.
VERDICT ON THE ASSIGNMENT'S BRANCH QUESTION: it is the window enter/leave pair,
i.e. a HOVER-STATE REFRESH issued when the cursor skin changes, aimed at
whatever window holds the mouse capture, and skipped entirely when nothing is
captured. It is NOT a repeat/march leg, so the tP10-SHIPCMD march/rotate seams
stay where they are (the march road is the right-button msg-5 broadcast at
0x54b21..0x54b36, a DIFFERENT branch of the same right-button leg).

## F7 WHAT SHIPPED, AND THE ONE DELTA THAT CHANGED
Ported in rewrite/src/ui/exitpopup.h + ui.cpp (see the law blocks there and the
pins in rewrite/tests/test_shiftshape_tp19es.cpp):
 - a latch edge block that runs BEFORE the corner block, mirroring the pump's
   intra-pass order (latch legs then corner edge), installing k1 on ENTER and k0
   on EXIT through the same one shared shape slot;
 - the suppressor as a gate on the corner writer, the target-mode chooser writer
   and the every-frame restore, so a held latch keeps k1 and nothing overwrites
   it (the vendor's `xor ecx,ecx` at 0x547a2/0x1be50/0x28c63 makes the
   suppression absolute at every one of those call sites);
 - NAMED DELTA (iii) RETIRED: the port's REST shape is now mouse.shp k0 (12x16,
   hotspot (1,1), 102 written px, F4) instead of SDL's default arrow. The
   assignment licensed this only if k0 installs at the same hotspot and the
   arrow still looks right at the port's WM scale; the hotspot law is the one
   the corner glyph already ships with (-L,-T, witnessed live in F9 of the
   suppressor doc), and the witness below measures the result.
WITNESS: see F8.

## F8 LIVE WITNESS OF THE PORTED SWAP (2026-12-29, Xvfb :79, SDL_VIDEODRIVER=x11)
Outside observer scripts/tP19EC_cursorwitness.c (XFixesGetCursorImage — it asks
the X SERVER what the pointer image is, so the game's own log lines cannot fool
it) against `ascendancy --ui --resume --campaign 999 --no-audio --seed 9`; the
tool warps the pointer and reads the cursor after ~1.8 s of paint passes, and
holds Shift_L with XTestFakeKeyEvent when given a third argument.

  x=320 y=240                 -> 12x16 hotspot(1,1) nonempty=102  sum=c35d5d34
  x=320 y=240  SHIFT_L held   -> 27x23 hotspot(1,1) nonempty=208  sum=906d9555
  x=639 y=479 (BR corner)     -> 78x47 hotspot(77,46) nonempty=3666 sum=7824a6a5
  x=639 y=479  SHIFT_L held   -> 27x23 hotspot(1,1) nonempty=208  sum=906d9555
  x=639 y=479 (shift released)-> 78x47 hotspot(77,46) nonempty=3666 sum=7824a6a5
  x=200 y=300 (rest)          -> 12x16 hotspot(1,1) nonempty=102  sum=c35d5d34

THE SUMS ARE INDEPENDENTLY RECONSTRUCTED, not just self-consistent: replaying
the shp.h row grammar over extracted/ascend01/data/mouse.shp and colouring each
written pixel with game.pal through the DOSBox 6->8 conversion
c=(v<<2)|(v>>4) (rewrite/src/formats/gamepal.h:25,33 — the conversion the port's
chromePaletteArgb uses) and summing the ARGB8888 words gives
  k0 -> 102 px, sum c35d5d34   k1 -> 208 px, sum 906d9555   k4 -> 3666 px, sum 7824a6a5
— EQUAL to the three XFIXES sums above. So the cursor the server shows is the
mouse.shp record's own pixels, not merely a same-sized blob.

WHAT EACH LINE PROVES:
 - REST IS NOW k0, NOT SDL'S ARROW. Before this change the same probe at
   (320,240) reported `16x16 hotspot(7,7) nonempty=176 sum=8bffffc4` (the SDL
   default arrow, recorded in tP19E-SUPPRESSOR F9). It now reports 12x16
   hotspot(1,1) / 102 px / c35d5d34 = mouse.shp k0 exactly. Named delta (iii) is
   retired by measurement, not by assertion.
 - SHIFT HELD AT A NON-CORNER PIXEL SHOWS k1: 27x23, hotspot (1,1) — the SAME
   hotspot as k0, so the swap does not move the pointer — 208 written px,
   sum 906d9555 = k1 exactly. This is the W1 ENTER leg (0x546af `mov edx,1` ->
   call 0x30a60) reproduced; the F1/F2 finding that the ENTER leg reaches the
   INNER setter directly is what made this port legal.
 - THE SUPPRESSOR WORKS BOTH WAYS AT THE CORNER. Parked on (639,479) with no
   shift the glyph k4 is up (unchanged from tP19E-CORNERCURSOR). Holding shift
   replaces it with k1 (the corner index is forced to -1 at 0x5470e AND the
   corner edge's shape write is blocked by 0x5a1e4, so nothing overwrites the
   latch's k1) — and RELEASING shift at the same pixel brings the glyph back in
   the same frame, which is exactly the pump's intra-pass ORDER (W2 writes k0 at
   0x546d6, then the now-unblocked corner edge writes corner+4 at 0x547a6; net
   glyph). The port's log shows that order: `ui shift latch EXIT shape 0`
   followed by `ui corner cursor shape 7`.
 - THE LOG IS EDGE-TRIGGERED: `ui shift latch ENTER shape 1` / `ui shift latch
   EXIT shape 0` appear once per transition, never per frame — the latch itself
   is the edge detector, mirroring 0x54687/0x546b6.

NOT WITNESSED (honest scope): the vendor's own rendered cursor under DOSBox (the
sums are compared against the DECODED FILE + game.pal, not a DOSBox grab), the
WM-scaled size of the glyphs (delta (i): SDL cursors are window-pixel sized; the
window here came up 640x480 so the witness is at 1:1 and says nothing about a
scaled WM), and the W4 right-button leg (0x54af9..0x54b1a), which is NAMED AND
NOT PORTED — the port keeps k1 up through a shift+right press instead of dropping
it to k0 and swallowing that pass's msg-5 right-press broadcast.
