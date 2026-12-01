# tPROJ-NONE working log (D38 item 3) — 2026-11-30

TASK (STATE.md NEXT ACTION, USER PLAYTEST 5 verbatim authority DECISIONS.md D38):
"When the project has been completed, and you go to the planet, the current
project indicator in the upper right should say 'No Project (No Free
Population)' (split across two lines)". Predicate + append site already cited
(planets-ui.md S22, _wip_tPROJETA.md F3: 0x3d143 predicate WORD[PL+0x42]==
WORD[PL+0x4c]; getter(40) leg 0x3d152). REMAINING QUESTION: the RENDER SHAPE —
(a) wrap at panel width by the vendor text primitive 0x2fb38, or (b) getter(40)
carries an embedded newline/control.

## F0 — (b) REFUTED: getter(40) raw bytes carry NO newline/control [verified]
extracted/ascend00/static.txt slot 40 is one quoted single-line entry:
  file offset 0x4c7 region: b'\r\n\r\n// 40\r\n"(No Free Population)"\r\n\r\n\r\n//psqwin.cpp'
The quoted payload is exactly "(No Free Population)" — no \n, no tab, no
embedded break char. (The \r\n are the index-file's own separators, outside the
quotes; slot 142 "   (No Free Population)" is the STATUS-LIST variant with
leading spaces, different family.)

## F1 — 0x2fb38 IS A WRAPPING TEXT PRIMITIVE [verified disasm 0x2fb38..0x2fc80,
## work/ascend_restored.bin base-0; functions_full.tsv:200 entry 2fb38 size 676]
regparm shape: eax = draw-context pointer W, edx = 0, ebx = arg (0x19/0xa at
the call sites), ecx = string pointer; stack pushes (top->up at call): 2, -1,
0xff, 0 (call sites 0x3d186 / 0x3d0e0-family). Frame: 3 pushes + sub 0x34 =>
callee [esp+0x44] == last push == FLAGS 2; [esp+0x4a] high half of -1 -> -1;
[esp+0x4c] == 0xff; [esp+0x50] == 0.
  0x2fb4c: FLAGS & 0x80 == 0 (flags=2) -> je 0x2fb83 = THE WRAP PATH (the
           0x80 arm is the single-line fast path via 0x5e940).
  0x2fba3: bound := [esp+0x50]; if bound < 1 -> bound := [W+0x14] - [W+0xc]
           (the context's INNER WIDTH; the box call passes 0 => wrap-to-width).
  0x2fbbf: call 0x788ab(string) -> scratch copy; scan loop 0x2fbd4..0x2fc35:
    per byte: NUL-terminate segment, call 0x2f784 (measure segment width),
    restore byte.
    0x2fbf8: if the byte == 0x0a -> FORCED LINE BREAK (byte[ebx]=0, ebx++,
             line counter [esp+0x20]++).
    0x2fc0e: else if measured width > bound AND a word was consumed (ecx>ebp)
             -> WORD WRAP AT LAST SPACE: byte[ecx]=0, ebx=ecx+1, line++.
    0x2fc2b: else if byte == 0x20 -> ecx := ebx (remember last space).
  0x2fc37..0x2fc50: total = call 0x2f824(...) + 2; height = total * lines.
=> TWO-LINE CAPABILITY IS REAL and is width-gated when flags==2; hard break
   needs a literal 0x0a in the drawn string.

## F2 — THE TWO-LINE SHAPE IS NEITHER HYPOTHESIS: THE VENDOR MAKES TWO DRAW
## CALLS WITH DIFFERENT Y ANCHORS, AND THE NO-POP LINE IS NOT AN APPEND
## [verified disasm 0x3d045..0x3d1b7 + 0x3cf20..0x3cf60, base-0]
REGPARM SHAPE OF 0x2fb38 AT THESE SITES: eax = draw struct W, ecx = TEXT,
ebx = Y ANCHOR, edx = 0, then pushes (flags, ink, screen, bound) = (2, -1,
0xff, 0). Cross-check inside the callee: 0x2fb48 stores ecx->[esp+8] and
0x2fbbf passes [esp+8] to 0x788ab (the clone) whose result is then scanned
byte-wise as a string (0x2fbd4) => ecx IS the string, so the tPOPUPLAYOUT
shorthand "ebx=x edx=y ecx=colour" (ui-runtime.md S POPUP TEXT LAYOUT LAW) is
WRONG for ecx; ebx is the anchor consumed as a Y at 0x2fc60 (`sub eax,edi`
against the total block height when flags bit4). [Correction banked; the
popup CENTRE conclusion (flags bit1) is untouched.]
BODY TAIL, no-project path (0x3d045 `cmp byte [esp+0x68],0xff / je 0x3d143`):
  0x3d143  if WORD[PL+0x42] != WORD[PL+0x4c] (FREE pop) -> jne 0x3d18b, i.e.
           ONE draw: ecx = getter(36) "No Project" (the pointer stashed at
           0x3cf5c `mov [esp+0x44],eax` right after `mov eax,0x24 / call
           0x21a20`; re-read at 0x3d191 as [esp+0x48] under the extra push),
           ebx = 0xa.
  0x3d152  if pop == used (NO free pop) -> getter(40) "(No Free Population)"
           is drawn FIRST, ecx = the getter result (0x3d178 `mov ecx,eax`),
           ebx = 0x19 (25); the call at 0x3d186 FALLS THROUGH to 0x3d18b, so
           "No Project" is drawn SECOND at ebx = 0xa (10).
=> VENDOR LAW, no-project planet: line at y-anchor 10 = "No Project"; when the
   colony has no free population an ADDITIONAL line at y-anchor 25 =
   "(No Free Population)". Anchor delta = 15 px. The user's D38-3 ask
   ("'No Project' / '(No Free Population)' split across two lines") IS the
   vendor law, and the earlier F3 note "appended into ONE draw call at
   buffer+4" is REFUTED — the movsd x5 at 0x3d181/0x3d1b2 copies the WIDGET
   RECT (esi = [esp+0x50]+4 = widget+4) into the static draw template
   0x7d3a2+8..+0x18, not text into a string buffer (0x7d3aa is INSIDE that
   template: dword[+0]=0xc0008 font handle, +4=0x10ffcf — a struct, not text).
   Two draws, two anchors, mutually-exclusive arms.
FLAGS 2 = CENTRE (bit1, ui-runtime law). bound = 0 at both sites -> the
0x2fba3 arm recomputes it as [W+0x14]-[W+0xc] (0x2fbaa..0x2fbb2), so each line
is independently word-wrapped to the template rect the widget supplied; the
greedy wrap only breaks at a SPACE (0x2fc2b tracks the last one) and "(No Free
Population)" has 3 spaces, so a wrap would land after "(No" or "(No Free" —
NOT the user's shape. The measured width census (F3 below) settles whether it
wraps at all.

## F3 — CALL-ARG RESOLUTION: ecx = TEXT, ebx = Y ANCHOR, AND THE FONT
## [verified 0x3ceb0..0x3d1b7; the frame's own callee code proves it]
The box's font record is fetched via 0x1fc34(0x9f10c, WORD[0x6fd9c]) (0x3cec7,
0x3d10f) — the t251/t254-banked planet art lib (slot 44 live). The 0x2f784
measure + 0x2f8a0 draw legs inside 0x2fb38 take the record via the struct.
ARG PROOF (independent of any prior shorthand):
  - 0x2fb48 `mov [esp+8],ecx` and 0x2fbbf passes [esp+8] to the clone 0x788ab
    whose result is scanned byte-wise until NUL (0x2fbd4) => ecx = TEXT.
  - 0x2fcd..0x2fcf1 store flags bits 3/1/5 into scratch words; the per-line
    leg 0x2fd01..0x2fd83 computes the X coordinate from bits (bit1 centre =
    (boxW - w)/2 at 0x2fd6e..0x2fd81) and passes ebx UNCHANGED as a draw arg
    (0x2fd2c: eax=struct edx=X ecx=advance ebx=Y pushed via 0x2fd1c = the
    caller's ebx + 0x2fd24 stack word) => ebx = Y ANCHOR, per-line advance via
    ecx = strlen(line)+1 (0x2fd3a repne scasb).
  - So the box's two no-pop draws are: "(No Free Population)" at y-anchor 25
    (0x3d162/0x3d178) THEN "No Project" at y-anchor 10 (0x3d195/0x3d191),
    each with flags 2 (CENTRE), ink -1 (-> default 0xf3), bound 0 (-> [W+0x14]
    -[W+0xc] recomputed at 0x2fbaa).
  - The ordered-project draw pair is the SAME shape: the ETA string via
    0x2fb38 (0x3d186 fallthrough arm is the FREE-POP one; the ordered arm at
    0x3d0f0..0x3d120 uses 0x5d5a1 for the NAME and the 0x2fb38 tail for the
    days line) — see F4.

## F5 [verified disasm 0x2fb38..0x2fc80 + 0x3d143..0x3d1b7, re-derived 2026-11-30
## fresh session with /home/hrethric/tools/revenv/bin/python scripts/t442_disasm.py]
STACK MAP PROOF of the 0x2fb38 call shape. Call site 0x3d160..0x3d186 pushes
(top->up): 0, 0xff, -1, 2 => on entry [esp+0x44]=FLAGS=2, [esp+0x4a]hi=-1 (ink),
[esp+0x4c]=0xff (screen), [esp+0x50]=0 (bound). Callee confirms: 0x2fb4c tests
[esp+0x44]&0x80 (wrap path taken for flags=2); 0x2fb86 reads [esp+0x46] hi-half
-> ink -1 -> default 0xf3 at 0x2fb8f; 0x2fba3 `cmp dword [esp+0x50],1 / jge`
=> bound<1 => RECOMPUTES bound := [W+0x14]-[W+0xc] (0x2fbaa..0x2fbb2).
THE RECT IS RUNTIME-FED: both draw sites copy 20 bytes widget+4 -> static
template 0x7d3aa (movsd x5 at 0x3d181..0x3d185 / 0x3d1b2..0x3d1b6, esi=
[esp+0x50]+4 = widget+4), and eax=0x7d3a2 with [0x7d3a6]=draw-context ptr
(0x2fb96 `mov eax,[esi+4]` derefs it to store ink at ctx+0xf3). So
[W+0xc]/[W+0x14] = widget rect fields (rect at widget+4: +8/+c/+10/+14 in W
== widget+4/+8/+c/+10). Static template bytes at 0x7d3aa are NOT a rect
(arithmetic tables 0,32,48,64,128,192 / 0,64,128,256,512,768) — overwritten
per draw.
WRAP LEG (0x2fbd4..0x2fc33): per segment measure via 0x2f784 (eax=W struct,
edx=segment; per-glyph sum via 0x605c3(glyph,c)->w); forced break on 0x0a
(0x2fbf8); else if w>bound AND last-space seen (ecx>ebp, 0x2fc14) break AT the
last space (0x2fc1f zeroes it, next line starts ecx+1); space tracked at
0x2fc2b. Lines count [esp+0x20]; total h = (0x2f824(W)+2)*lines.
NO-POP BRANCH FINAL SHAPE (0x3d143): `cmp WORD[PL+0x42],WORD[PL+0x4c] / jne
0x3d18b` — FREE pop -> SKIP the pop line entirely, draw ONLY "No Project"
(ecx=[esp+0x48] getter(36) result stashed 0x3cf5c, ebx=0xa). NO free pop ->
draw "(No Free Population)" getter(40) FIRST at ebx=0x19 (25), FALL THROUGH
0x3d186 into the same "No Project" draw at ebx=0xa (10). Two independent
centre draws (flags 2), anchor delta 15 px. The D38-3 two-line shape needs NO
wrap law and NO embedded newline: it is two draw calls. q9 NOT NEEDED unless
the measured width census shows the vendor line actually wraps inside the box.
OPEN (F6): bound value = widget rect width. PLBUILD window rect
windows.txt 463,8..632,106 => width 169 (X1-X0). Need (a) widget+4 rect
semantics doc, (b) measured string widths of "No Project" (10 ch) and
"(No Free Population)" (20 ch) in the planet font (0x1fc34(0x9f10c,
WORD[0x6fd9c]) — slot 44 per t251/t254) vs bound 169.

## F6 [verified] THE WRAP BOUND IS THE WINDOW RECT WIDTH; NO WRAP EVER FIRES
## IN THIS BOX — and the STRUCT IDENTITY is resolved via the independent blit
## arg-map (shp.md S12 W3 round 7, t64, code-pinned): the 20-byte widget+4
## block IS [pixptr/fontrec][+4 x0][+8 y0][+0xc x1][+0x10 y1] (FUN_0005caac
## [EBP+8] map: "s+4..+0x10 = clip rect"). Cross-check inside 0x2fb38 itself:
## [W+4] is dereferenced as a RECORD (0x2fb96 ink store ctx+0xf3; 0x2fb71
## [W+0x1c] default-ink word), never as a coordinate => +4 = font-record ptr,
## the rect occupies +8..+0x14 => 0x2fbaa bound := [W+0x14]-[W+0xc] = x1-x0 and
## the CENTRE leg 0x2fd6e x = x0 + (x1-x0-w)/2. PLBUILD window rect
## 463,8..632,106 (windows.txt ln1604-1609) => bound = 169 px.
## MEASURED WIDTHS [measured, scripts inline over extracted .fnt glyph widths,
## advance==width per fnt.md]: smfont "No Project" 52, "(No Free Population)"
## 99, "30 days until completion" 115; bigfont 58/109/127. The box draws the
## .shp font record (slot WORD[0x6fd9c]=44 = 17np.shp per t251/t254) whose
## face is undecoded (tPOPUPLAYOUT residue: measured pitch 12 between the .fnt
## h=8 and h=11) — proxy face lands BETWEEN 99 and 109 for the long line, vs
## bound 169: MARGIN >= 60 px => the greedy wrap (0x2fc0e) CANNOT fire for ANY
## of the box's five strings on ANY face in that family. [inferred-from-bounds,
## stated honestly: exact .shp-face widths unavailable; the margin is 1.5x.]
## => THE TWO-LINE SHAPE IS FULLY DERIVED, NO RULING (q9) NEEDED:
##   idle + pop==used  -> draw "(No Free Population)" getter(40) at Y-ANCHOR
##     ebx=0x19 (25) FIRST (0x3d152..0x3d186), FALL THROUGH to draw
##     "No Project" getter(36) at ebx=0xa (10) (0x3d18b..0x3d1b7). Two
##     independent centre draws (flags 2), same box rect, delta 15 px.
##   idle + free pop   -> the jne at 0x3d150 SKIPS the pop line: ONE draw
##     "No Project" at 10. (0x3d148 cmp WORD[PL+0x42],WORD[PL+0x4c]; equal =
##     NO free pop = draw the line.)
##   The D38-3 sentence IS the vendor law. The tPROJ-ETA header note "appends
##   getter(40) at buffer+4" is REFUTED (movsd x5 copies the RECT struct, F2).

## F7 [verified 0x3d0eb..0x3d120] ORDERED-ARM TEXT CALLS: the NAME goes out
## via 0x5d5a1 (pushes esp+0x40 rect-copy, widget+4, 0,0, box words
## [esp+0x80]x2, font rec 0x1fc34(0x9f10c,WORD[0x6fd9c])) — a DIFFERENT text
## primitive; the ETA string goes out via 0x2fb38 at ebx=0x50 (80) with the
## SAME static template 0x7d3a2/0x7d3aa rect-copy (0x3d123..0x3d141, flags 2
## centre, ink -1, bound 0). So the box's cited y-anchors: NAME via 0x5d5a1
## (its own anchor law), ETA at y0+80, idle line-1 at y0+10, idle no-pop
## line-2 at y0+25. The port's tPROJ-ETA line-2 anchor pb.y1-14 was a
## labelled guess; the cited law is y0+25 for the no-pop line. SHIP: projbox
## idle+no-free-pop -> {"No Project","(No Free Population)"}; ui.cpp line-2
## anchor -> pb.y0+25 (cited 0x3d162) for the idle pair; the ordered ETA
## anchor -> pb.y0+80 is CITED ONLY IF the 0x5d5a1/0x2fb38 ebx=0x50 pair is
## the name/ETA pair (0x3d123 tail = the ETA leg per tPROJ-ETA F7) — y for
## the ETA = anchor 80; NAME anchor stays the labelled choice (0x5d5a1
## internal law unread this iteration).

## F8 [verified 0x3d045..0x3d1b7 full-branch trace + 0x2f8a0 rect copy] THE
## FULL THREE-ARM PAIR LAW, ANCHORS RESOLVED TO ABSOLUTE Y:
## 0x2f8a0 (the per-line draw 0x2fb38 calls) copies W+8..W+0x1c into its frame
## (lea esi,[ebp+8]; movsd x5) and draws at x0'=[W+0xc]+X, y0'=[W+0x10]+Y,
## clip x1=[W+0x14], y1=[W+0x18] (0x2f935..0x2f94f + the clip cmps
## 0x2f973/0x2f98c/0x2f999/0x2f9a2). So the W rect is x0@+0xc y0@+0x10
## x1@+0x14 y1@+0x18 (widget+4 is the 5-dword copy SOURCE: widget+8=x0,
## +0xc=y0, +0x10=x1, +0x14=y1 — the blit arg-map shp.md S12 says the same
## block is the shape clip rect), and ebx IS the y anchor ADDED TO y0.
## bound = x1-x0 = 632-463 = 169 for PLBUILD (windows.txt 463,8..632,106).
## THE ARM TRACE (byte-exact, re-derived):
##  IDLE (byte[esp+0x68]==0xff from 0x3d045):
##   pop==used (0x3d148 cmp WORD[PL+0x42],WORD[PL+0x4c] EQUAL) ->
##     draw1 ecx=getter(40) "(No Free Population)" ebx=0x19 -> y0+25 (0x3d152..
##     0x3d186 FALLS THROUGH to draw2);
##     draw2 ecx=[esp+0x48]=getter(36) "No Project" (stashed 0x3cf5c) ebx=0xa
##     -> y0+10 (0x3d18b..0x3d1b7).  TWO lines.
##   pop!=used (jne 0x3d18b) -> draw2 only. ONE line at y0+10.
##  ORDERED: the item NAME ptr overwrites [esp+0x44] at 0x3d0c1
##     (0x73e40+item*40+0xa = planitem name30@+10, OQ-014 map), the ETA string
##     is sprintf'd into [esp+8], 0x3d12f lea ecx,[esp+8] + ebx=0x50 then
##     0x3d141 jmp 0x3d17f JOINS THE SHARED CALL PREAMBLE -> ETA drawn at
##     y0+80 via call 0x3d186, FALLS THROUGH to draw2 = the NAME at y0+10 via
##     0x3d1b7. THE tPROJ-ETA "name top / ETA bottom labelled choice" IS
##     NOW CITED: NAME y0+10, ETA y0+80. (0x5d5a1 at 0x3d11b is the
##     planitem thumbnail blit, not text — it takes the widget+4 rect copy +
##     the shp record, no string arg.)
## NO-WRAP MEASURED: bound 169 px; widest box string "(No Free Population)"
## 99 px (smfont) / 109 px (bigfont) -> greedy wrap 0x2fc0e cannot fire.
## SHIP: projbox idle -> {"No Project","(No Free Population)"} iff
## projectBoxNoFreePop; ui.cpp anchors: line2 at y0+25 idle-pair, y0+80 ETA
## (replaces the labelled y1-14 guess), NAME stays y0+10 (now cited).

## F9 [verified 2026-11-30 full-esp-account trace 0x3cbb1..0x3d1b7] THE BOX IS
## A THREE-ARM TWO-LINE RENDERER; THE ARMED ARM ALSO DRAWS THE ITEM NAME.
## Esp base S := esp at 0x3cf51 (the 0x3ceb4..0x3ceea pushes are the 0x5caac
## blit's 5 cdecl args, cleaned by add esp,0x14; loop at 0x3cef2). Buffer
## S+0.. is the ONE line-2 string buffer: sprintf getter(38) ETA writes
## lea eax,[esp+0xc] AT esp==S-0xc -> S (0x3cfff bytes 8d 44 24 0c verified);
## "No Progress" copied to edi=esp==S (0x3d013); "Pick a Location" copied to
## edi=esp==S (0x3cf6a). Draw1 (0x3d123..0x3d186 + 0x3d17f preamble; 0x2fb38
## ret 0x10 VERIFIED at 0x2fdd9 pops the 4 pushes) takes ecx=lea[esp+8]@
## 0x3d12f == S at that point (fc34 pops its own arg; 0x5d5a1 add esp,0x28
## balances its 10 pushes) and ebx=0x50 => LINE 2 AT y0+80, string = ETA /
## "No Progress" / "Pick a Location" by arm. Draw2 (0x3d18b..0x3d1b7, ecx=
## [esp+0x48]@esp==S-4 == [S+0x44] stored 0x3cf5c/0x3d0c1, ebx=0xa) => LINE 1
## AT y0+10 = getter(36) "No Project" (idle) or planitem[byte[S+0x68]].name
## (ordered AND armed — 0x3d0c1 overwrites the stash with the name table ptr
## 0x73e40+item*40+0xa in BOTH arms; armed item = widget BYTE[+0xab] via
## helper 0x3c84c(0x3d05d arm, bx==0xffff path)).
## ARM TABLE (final):
##  ARMED   [widget+0xab]!=0xff: line1 = item NAME (y0+10), line2 = "Pick a
##          Location" (y0+80). tPROJ-ETA's "Pick a Location ONLY" REFINED —
##          the name draw is ungated (0x3d096 name-ptr store runs armed too).
##  ORDERED line1 = NAME (y0+10), line2 = ETA sprintf / "No Progress"
##          (y0+80); FLAGS&0x20 skips the sprintf (0x3cfd2) leaving buffer S
##          STALE — t428 witness B saw NOTHING there (stale-NUL in practice);
##          port keeps name-only, honest residual.
##  IDLE    line1 = "No Project" (y0+10); IF WORD[PL+0x42]==WORD[PL+0x4c]
##          (0x3d148) line2 = getter(40) "(No Free Population)" at y0+25
##          (ebx=0x19, 0x3d162), drawn FIRST then falls through to line1.
##          jne 0x3d150 skips line2 when free pop exists. THE D38-3 SHAPE.
## NO WRAP: bound = x1-x0 = 169 (F6); widest string 99/109 px on the .fnt
## proxy faces. q9 NOT needed.

## F10 [measured 2026-11-30] RUNTIME WITNESS PASS (scripts/tPROJNONE_witness.sh)
Seed 5, Xvfb :97: order Factory on the home world (Amoroso I, star 13, pop=2
used=1, Factory UPOP=1 -> used==pop at completion), pump NEXT TURN, re-enter
the planet view -> the app logs ui planet projectbox "(No Free Population)"
(round 4, after 'build complete star 13 item 0 cell 5'; once-per-string log,
law rewrite/src/ui/projbox.h). VERDICT PASS. Witness-harness laws learned
(banked here because they bit twice): (1) Escape on the MAP QUITS
(escape-key-at-bottom, tPF-1d) — a blind double-Escape after a completion
NOTICE (which swallows the first Escape as dismiss, ui.cpp notice modal)
kills the app; dismiss notices via the OK rect 275,320-385,345 (center
330,332) instead, Escape ONLY from a known non-map screen. (2) The needle
must be POSITIONAL (after the newest 'ui status select Amoroso I' line):
'build complete ... item 0' fires for AI colonies too and their planet boxes
render the same string. (3) pkill -f on the witness pattern matches the
tool's own shell (skill rule 9iii) — kill exact PIDs (pgrep -x).
