# tSYS2FOCAL-3 — THE GRID DRAWER IS FOUND; IT HAS NO ORIGIN PATH OF ITS OWN

Task: STATE.md NEXT ACTION tSYS2FOCAL-3 (2026-12-11). Seam FOCAL-3 (named by
tSYS2FOCAL-2 F4): the drawn field grid is anchored at column 238 / row ~237.4
while the 0x53374 centre-adds give (236,239), and tSYSSCR2 measured that the
grid is NOT drawn by the 0x53374 caller FUN_000284bc — so "the grid has its own
projection/origin path". This iteration FINDS the drawer and tests that claim.

Method: static disassembly of work/r331_disasm.txt (base-0 restored image,
OQ-011 pointer law), zero captures, zero save writes.

## F1 (MEASURED, disasm) — THE GRID DRAWER IS FUN_0001df1c
Sole caller: the state-16 frame painter FUN_0001d85d at 0x1d905
(`cmp DWORD [ebp+0x503a],0 / je skip / test BYTE [ebp+0x4f2f],0x1 / jne skip /
call 0x1df1c`) — the TOGGRID gate plus the rotate-inhibit already recorded in
docs/re/_wip_tSYS2BG.md F1/F3. Body 0x1df1c..0x1e689 (objdump window of
work/ascend_restored.bin, verified identical to r331_disasm.txt lines
10688..11090).

GEOMETRY LAW (all from the body, cited):
- disc radius R = [win+0x4f2a]; squared half-radius kept at (R*0.5)^2
  (0x1df50 fld [eax+0x4f2a] / 0x1df56 fmul ds:0x831f6=0.5 / 0x1df63 fmul st0).
- plane height y = [win+0x4f16] * ds:0x83206 (=0.125) + [win+0x1d22]
  (0x1e068/0x1e06e; the +[win+0x1d22] add is at 0x1e192).
- chord family: running world-x in a float loop slot, incremented by ds:0x65a
  per step (0x1e365 fadd ds:0x65a), half-chord z = sqrt((R/2)^2 - x^2)
  (0x1e0d1..0x1e109, sqrt via 0x76da0), two endpoints z=+sqrt (0x1e19d fadd
  [edi+8]) and z=-sqrt (0x1e20d fadd [edi+8] with the negated value).
- WORLD CENTRE = [win+0x1d1e/+0x1d22/+0x1d26] (edi = lea [esi+0x1d1e] at
  0x1e09d; the three adds at 0x1e185/0x1e192/0x1e1a4). THE SAME TRIPLE THE
  OBJECT UPDATER USES (0x1c78c fadd [ecx+0x1d22]) — the grid has NO separate
  world offset either.
- cell lattice: 32 world units per cell, MAJOR line every 5 (160 = 5*32 at
  0x1dfff/0x1e008; the divisibility-by-5 test at 0x1e2e9 idiv 5), major colour
  97 (0x1e00b mov ebp,0x61), minor colour 104 (0x1dfe9 mov edi,0x68) only while
  R < ds:0x83202 (=960.0, test at 0x1e056); loop count = (round(R*K1)+2)/2
  with K1 = ds:0x64a (0x1df77), initial step = round(R*K2)+16 with
  K2 = ds:0x64e (0x1dfa9, 0x1dfc5 lea edx,[eax+0x10] = the HALF CELL).
- draw = the line renderer 0x5bf71 (0x1e34f), 7 args (colour, y2, x2, y1, x1,
  ... surface rect).

## F2 (MEASURED, disasm) — FOCAL-3'S PREMISE IS REFUTED: THE GRID USES THE
## SAME PROJECTOR, THE SAME FOCAL AND THE SAME ORIGIN WORDS AS EVERYTHING ELSE
Inside FUN_0001df1c the projection is 0x53374 — the same pinhole FOCAL-1 F7
decoded — called at 0x1e294 and 0x1e2dc (chord family 1) and 0x1e592/0x1e5da
(family 2), and EVERY call pushes the identical operands:

    push sar16[win+0x4f22]      ; row centre   (0x1e26b/0x1e274, 0x1e2b2/0x1e2bb)
    push sar16[win+0x4f20]      ; col centre   (0x1e275/0x1e27e, 0x1e2bc/0x1e2c5)
    push [win+0x4e6e]           ; focal        (0x1e283, 0x1e2cd)

Argument shape of 0x53374 decoded from its body (0x53374..0x533da, ret 0x14):
eax = &point(3 floats camera-space); arg1 = out_x ptr ([esp+0x24]), arg2 =
out_y ptr ([esp+0x28]), arg3 = COL centre ([esp+0x1c], added as a WORD at
0x533cb), arg4 = ROW centre ([esp+0x20], added at 0x533d2), arg5 = focal
([esp+0x18], the one f for both axes). So the centre adds are 16-BIT adds onto
round(f*x/z + 0.5) — integer pixels, no sub-pixel path anywhere.

=> There is exactly ONE projection-origin path in the state-16 field renderer:
background star pass (0x1e924/0x1e936), object item pass (0x1e26b/0x1e275 of
FUN_000284bc's projector family), AND the grid (0x1df1c) all add the same two
window words. The "+2 column / -1.6 row" residual is NOT a grid-specific origin.

## F3 (MEASURED, disasm) — THE ORIGIN WORDS ARE THE WINDOW RECT HALF-EXTENTS,
## RECOMPUTED, NOT A RECORD COPY. WRITER = FUN_0001cf20.
    1cf2e  mov  ax, WORD [eax+0x10]      ; rect right
    1cf32  sub  ax, WORD [ebp+0x8]       ; - rect left
    1cf3a  mov  WORD [ebp+0x4f22], ax    ; HIGH HALF of dword [win+0x4f20]
    1cf43  mov  ax, WORD [ebp+0x14]      ; rect bottom
    1cf4a  sub  eax, WORD [ebp+0xc]      ; - rect top
    1cf47  sar  bx,1                     ; bx  = (right-left) >> 1
    1cf4c  mov  WORD [ebp+0x4f22], bx    ; <- the surviving write (col half-extent)
    1cf55  sar  si,1                     ; si  = (bottom-top) >> 1
    1cf5e  mov  WORD [ebp+0x4f24], si    ; HIGH HALF of dword [win+0x4f22]
THE TRAP THIS EXPLAINS: every reader does `sar eax,0x10` on the DWORD at
+0x4f20/+0x4f22, which extracts the word stored at +0x4f22/+0x4f24. The words
are WHOLE-PIXEL half-extents, NOT 16.16 fixed point — the low halves
(+0x4f20/+0x4f23) are written first then overwritten, and nothing ever stores
a fractional part. For the BatModeWnd rect (7,7,465,472) this reproduces the
measured pair EXACTLY: (465-7)>>1 = 229, (472-7)>>1 = 232 (465>>1 = 232, an
integer truncation, so the ROW centre is truncated by 0.5 px by construction).
Screen principal point = rect origin + half-extent = (7+229, 7+232) =
(236, 239) — the FOCAL-1 F7 reading, now derived from its writer instead of
inferred from the value.
SECOND WRITER: 0x1eee6/0x1eef4 (the window record-copy path) writes the same
two words from a streamed record (esp+0x33f0 / esp+0x33f2, WORD writes) — so a
record CAN override them, and both writers keep the whole-pixel WORD shape.
CENSUS of every read of these two words in the whole image (grep
`0x4f20]`/`0x4f22]` over work/r331_disasm.txt): 0x1bb79/0x1bb88, 0x1c2ec/
0x1c2f6, 0x1c544/0x1c54e, 0x1c82d/0x1c837, 0x1c92a/0x1c934, 0x1cc00,
0x1e26b/0x1e275 + 0x1e2b2/0x1e2bc (grid family 1), 0x1e579/0x1e583 +
0x1e5c0/0x1e5ca (grid family 2), 0x1e924/0x1e936 (background star pass),
0x1f48e/0x1f49b/0x1f4aa. WRITERS: only 0x1cf3a/0x1cf4c/0x1cf5e and
0x1eee6/0x1eef4. THERE IS NO THIRD ORIGIN PATH.

## F4 (MEASURED) — THE GRID LATTICE IS ITS OWN LAW, AND ITS HALF-CELL OFFSET
## IS THE WHOLE "+2 COLUMNS" RESIDUAL. FUN_0001df1c PROJECTION CHAIN:
world point = lattice point + [win+0x1d1e/+0x1d22/+0x1d26] (0x1e185/92/a4,
edi = lea [esi+0x1d1e] at 0x1e09d) -> 0x53324 affine [win+0x4e86] (three rows
stride 0x10, row = 3 floats + translation; 0x1e256/0x1e29d/0x1e564/0x1e5ab)
-> 0x53374 pinhole with sar16[win+0x4f20]/[win+0x4f22] + [win+0x4e6e]
-> 0x5bf71 line renderer, which adds the CLIP ORIGIN rect left/top
(0x5c006..0x5c015: `add [ebp+0xc],[ebp-0x54]` etc, where [ebp-0x54]/[ebp-0x58]
= [rect+4]/[rect+8] = 7,7 for the BatModeWnd).
LATTICE (0x1df50..0x1e034, constants read OUT OF A SAVE at their ds addresses,
not guessed: ds:0x64a=0.03125, ds:0x64e=0.00625, ds:0x65a=-32.0):
  N     = (round(R*0.03125) + 2)                       0x1df77..0x1df98
  start = 32*((round(R*0.03125)+2) >> 1) + 16          0x1dfa3..0x1dfcf
  cap   = ((round(R*0.00625)+2)/2)*160 + 16, clamped  0x1dfff..0x1e034
  step  = -32.0 world units per line                   ds:0x65a @0x1e365
  MAJOR every 5th line (idiv 5 at 0x1e2e9, 160 = 5*32 at 0x1dfff/0x1e008),
  colour 97 (0x61); MINOR colour 104 (0x68) ONLY WHILE R < ds:0x83202=960.0,
  else ebx=-1 and the draw is SKIPPED (0x1e056 test, 0x1e302/0x1e313 `cmp
  ebx,-1 / je skip`) — at the live R=4446.74 ONLY MAJORS DRAW.
  TWO FAMILIES: family 1 (0x1e0b7..0x1e375) fixes x=start-32k and chords
  z=+-sqrt((R/2)^2-x^2); family 2 (0x1e3c3..0x1e689) fixes z=start-32k and
  chords x=+-sqrt((R/2)^2-z^2). R = [win+0x4f2a], plane y = [win+0x4f16]*0.125
  + [win+0x1d22].
LIVE VALUES (scripts/tSYS2FOCAL3_grid_sim.py, work/r1/playcap/save/41.sav,
BatModeWnd ds 0xd9a89c, H=0x88): rect (7,7,465,472), centre words
sar16[+0x4f20]=229 sar16[+0x4f22]=232 -> SCREEN (236,239); focal 726.2952271;
affine [+0x4e86] = rows (1,0,0|0) (0,.9486833,-.3162278|.0000665)
(0,.3162278,.9486833|7051.629) -> tilt atan2(.3162278,.9486833) = 18.4349 deg =
atan(1/3) EXACT; zoom 7051.6289; R 4446.7402 -> N=141, start x=2256,
step -32, 29 majors; world origin triple 0,0,0.
*** THE LATTICE IS NOT CENTRED ON THE CAMERA AXIS: start 2256 with step -32
over 141 lines spans [-2224, +2256], CENTRE +16 WORLD UNITS = HALF A CELL. ***
That half cell projects to +1 px at the far rows and +2 px at the near rows
(scripts/tSYS2FOCAL3_grid_sim.py "THE FOCAL-3 RESIDUAL" block: z=2256 -> 237,
z=0 -> 238, z=-2000 -> 238, against the axis at 236). FOCAL-2 measured the
drawn grid's column anchor at 238 (spine column 238 holds 121 blue px, the most
of any column) — THE +2 IS THE HALF-CELL LATTICE OFFSET, NOT AN ORIGIN ADD.

## F5 (MEASURED, scripts/tSYS2FOCAL3_grid_sim.py + scripts/tSYS2FOCAL3_score.py)
## — THE RECORD CAMERA REPRODUCES THE DRAWN GRID EXACTLY; THE FIT LOSES.
LADDER TEST: project the 29 major constant-z lines (z = 2256-32k, k%5==0,
|z| <= R/2) through the record affine + pinhole + (236,239). Predicted rows
253,257,261,266,270,275,280,285,291,296,302,308,315,321,328,335,343,350,359,
367,376,385,395,406,417,428,440 — **27/27 measured rows matched, mean delta
+0.000 px, no unmatched measured row** (measurement: _wip_tSYSSCR2 F3/F5).
This is the t338 capture scored against the t41.sav record: the camera record
is the SAME in every banked save (41/42/43/44/45/46 identical), and the ladder
is zoom-locked to it, so the match is a genuine cross-check, not a fit.
MASK TEST (scripts/tSYS2FOCAL3_score.py, the SAME metric as
scripts/tSYSSCR2_fidelity.py — blue mask rows 240..459 cols 9..463, F1 over
drawn vs vendor px): rendering BOTH chord families majors-only + rim from the
RECORD ALONE (zero fitted parameters) scores **F1 = 0.8374** (13536 drawn px,
13723 vendor px, 11413 intersect) vs the F9 fit's 0.8121 and FOCAL-2's
record-pinned mode-A 0.7522. Row-by-row the ladder rows match to the pixel
(row 270 247/247 vendor px recovered, row 280 302/302, row 350 452/452, row
440 223/223); the residual 2310 vendor px / 2123 drawn px are the
ANTIALIASING RAMP rows between ladder lines (the vendor line renderer 0x5bf71
is a ramped/AA line, this render is 1-px Bresenham) — rows 290..430 carry
~11-16 ramp px each. Run-midpoint median: render 237.5 vs vendor 238.0.
WHY FOCAL-2's mode A scored 0.7522 with the SAME triple: its parametrised
gauge `row(Y)=H+B/(DC+Y)` (H=p-f tan t, B=f h/cos^2 t, DC=D+h tan t) fits the
LADDER ONLY and hardcodes the column anchor at 238 with a fitted s0; it never
models the lattice, so its (h,D,R) triple is a ladder-only compromise, and its
F1 penalty came from the mask model, not the camera. THE CAMERA WAS NEVER
WRONG; the F9 FIT WAS A WORSE MODEL OF THE GRID THAN THE RECORD.

## F6 — ANSWER TO SEAM FOCAL-3, AND WHAT IT OPENS
FOCAL-3 ASKED: "does the grid pass add a different origin word than
[win+0x4f20/0x4f22]?" ANSWER: NO (F2/F3, exhaustive read/write census). The
grid's anchor at column 238 is the lattice's half-cell world offset (F4), and
the row anchor ~237.4 is the row the F9 fit's free-p wanted; the record's 239
plus the measured tilt reproduces the measured ladder exactly (F5). Consequences:
 (a) THE RECORD TRIPLE IS THE OBJECT-PASS GAUGE TOO — the object item pass
     (0x2859a/0x285a4) uses sar16[win+0x574/+0x576] + [win+0x102], a DIFFERENT
     window (the state-16 ITEM window, not BatModeWnd), so the object pass keeps
     its own centre words; the GRID and the BACKGROUND STAR PASS share
     BatModeWnd's (236,239). fieldProject's F9 fit is no longer justified as
     "the grid's gauge" — but see (b) before porting.
 (b) PORTING DECISION: the record-camera render beats the fit (0.8374 vs
     0.8121) AND is derived from cited constants, so it is the better model of
     THE GRID. Whether fieldProject may adopt it is gated on the 17-assertion
     witness scripts/tSYSSCR1_witness.sh (the objects: sun/planets/stalks),
     which the assignment names as the port condition.
 (c) NEW NAMED SEAM FOCAL-4: the AA ramp. 2310 vendor px are NOT reproduced by
     a 1-px Bresenham of the same geometry; they sit on the rows BETWEEN ladder
     lines. The vendor's 0x5bf71 line renderer at 0x5c06c..0x5c08c computes a
     per-step error accumulator (dx/dy, `div ebx`) — a ramped line, colour 97 ->
     98 -> 99. Porting the AA ramp is a separate, well-scoped job.
