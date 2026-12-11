# tSYS2FOCAL-5 — the 0x5bf71 line renderer: IS IT RAMPED? (WIP)

## Assignment
STATE.md NEXT tSYS2FOCAL-5: "MEASURE AND PORT THE LINE RENDERER'S
ANTIALIASING RAMP 0x5bf71 (the last named seam on the system-view grid
fidelity chain)". Premise carried from tSYS2FOCAL-3/4 F5: the ~2450 vendor px
residual between the port render (F1 0.8235) and the record render (0.8374)
is an AA ramp drawn by 0x5bf71.

## F1 (MEASURED, static read work/r331_disasm.txt 86296..87310 = 0x5bf71..
## 0x5c972) — 0x5bf71 IS A SOLID-COLOUR LINE FILLER WITH AN OPTIONAL XLAT
## MODE. IT HAS NO ANTIALIASING RAMP AND NO RAMP TABLE.
Signature (prologue 0x5bf7e..0x5bf81 + the grid call sites' push order):
  eax = pointer to rect {u32+0 fieldbase_offset, +4 xoff, +8 yoff, +12 xmax,
  +16 ymax}; [ebp+8]=eax; args [ebp+0xc..0x18] = x0,y0,x1,y1;
  [ebp+0x1c] = MODE; [ebp+0x20] = COLOUR.
  (grid site 0x1e318..0x1e34f pushes: ebx=colour-slot value, then x0,y0,x1,y1
  — both endpoints read sar16 [win+0x4f20]/[win+0x4f22] — then push 0x0 =
  MODE 0. Identical shape at the second grid site 0x1e626..0x1e65d.)
Behaviour:
- Clip (0x5bf81..0x5c005): rect from [eax]; returns -1 bad rect / -2 empty.
- Bresenham-family integer walk (0x5c06c..0x5c0f5: abs(dx)/abs(dy), quotient
  [ebp-0x20] = 0xffffffff sentinel when dx==dy i.e. 45 deg).
- DRAW (0x5c455 onward, octant replication):
    mode 0 (0x5c4b5..0x5c4da): `mov eax,[ebp+0x20]; mov BYTE PTR [edi],al`
      — writes the colour index BYTE VERBATIM. No blend, no table, no
      neighbour pixel touched.
    mode 1 (0x5c4e1..0x5c519): `mov al,[edi]; xlat BYTE PTR ds:[ebx];
      mov [edi],al` — replaces each pixel with TABLE[pixel] where the table
      pointer is the COLOUR ARG (ebx). A 256-entry palette-MAPPING mode
      (fade/palette-swap lines on other screens), NOT an intensity ramp: the
      table index is the DESTINATION pixel already in VRAM and the same table
      index is used for every pixel of the call.
    mode > 1 (0x5c51f..0x5c545): `call [ebp+0x20]` per pixel — callback
      plotter.
- The only "fractional" arithmetic in the function is the fixed-point
  Bresenham step itself (0x5c07b..0x5c08a minor*2^32/minor-major `div ebx`,
  the eight octant start-derivation arms 0x5c199..0x5c455 use
  mul/add-0x80000000 round-half-up on the clipped start, and the draw loop
  accumulates `add edx,q; adc edi,stride` 0x5c4bc). Nothing reads an endpoint
  fraction to pick a blend level.
CONCLUSION: the assignment's premise "0x5bf71 is a ramped line, ramp core
cited at 0x5c06c..0x5c08c" is REFUTED. 0x5c06c..0x5c08c is the dx/dy-abs +
quotient setup of a plain integer line walker. THE GRID CALLS PASS MODE 0 =
SOLID. There is NOTHING TO PORT: the port's 1-px solid Bresenham in pal97 is
already the vendor behaviour. Per the assignment's own step-(2) clause ("if
the ramp does NOT close the gap, bank the negative and keep the seam open —
do not port an unproven ramp"), step (3) is void and no rewrite/src change
was made this iteration.

## F2 (MEASURED, scripts/tSYS2FOCAL5_gapcensus.py on the t338 capture) —
## THE 2310-px RESIDUAL DECOMPOSES AS 1707 GRID-COLOUR px ADJACENT TO ALREADY
## DRAWN LINES + 603 NON-GRID SCENE-ART px. IT IS NOT A RAMP OF ANY KIND.
Record render (scripts/tSYS2FOCAL3_score.py law, 41.sav camera) vs the t338
is_blue mask: drawn 13536 vendor 13723 inter 11413 F1 0.8374, miss 2310.
- 1707 of 2310 missed px are EXACTLY palette 97 (20,93,142) — the grid's own
  colour — and 1695 of those are ADJACENT (<=1 px) to a line the render
  already draws; only 12 are >1 px away. A ramp would paint gradient COLOURS
  beside the lines; these are same-colour pixels shifted by one.
- 603 are NOT palette 97: (20,52,117) 204, (24,48,109) 132, (20,56,93) 66,
  (56,77,109) 58, (105,154,203) 45, (0,48,93) 37... — none of these is a
  scaled game.pal entry reachable from 97 by any ramp; the dense blob at
  rows 311..352 cols 182..227 (40+ px per 4x4 block, blues incl. pal213
  (105,134,162)) is the NEBULA/STAR/LANE scene art showing through the grid
  window inside the scorer's is_blue mask, which the grid render can never
  match and must not try to match.
- Mask correction: scoring against a GRID-COLOUR-ONLY mask (vendor px that
  ARE pal97: 12971 px) the numbers become: record render F1 0.8499 (inter
  11264, miss 1707); THE PORT'S LIVE SHOT (/tmp/tsysscr1_shots/sysview.png,
  pal97 px only, 13339 drawn) scores F1 0.8418 — the port is WITHIN 0.008 of
  the best-known record render on the like-for-like mask, and it draws MORE
  grid px than the vendor (13339 > 12971), so nothing is under-drawn.

## F3 (MEASURED, scripts/tSYS2FOCAL5_rasterizer.py) — NO RASTERIZER
## CONVENTION CLOSES THE 1707-px GRID-COLOUR RESIDUAL; IT IS ENDPOINT
## JITTER, I.E. CAMERA-PRECISION TERRITORY (FOCAL-4a), NOT RENDERER LAW.
Candidate line laws scored against the pal97-only mask with the record
camera, endpoints rounded per 0x53374 (fistp after +0.5, half-up):
  bresenham (port's current rule)   F1 0.8499  drawn 13536 miss 1707
  halfup interpolation              F1 0.8499  drawn 13536 miss 1707
  python round                      F1 0.8503  drawn 13536 miss 1702
  vendor fixed-point accumulator
    transcription of 0x5c455..0x5c6f9 (minor*2^32/minor-major, round-half-up
    clipped start, carry-steps minor)  F1 0.8412  drawn 13535 miss 1822
  floor                             F1 0.8410  drawn 13535 miss 1825
  ceil                              F1 0.7782  drawn 13534 miss 2658
A float32 replay of the projection (0x53374 does fmul/fdiv on f32 stack
values then frndint via the 0x76e0a control-word helper) changes NOTHING
(F1 0.8499 identical) — precision of the arithmetic is not the seam.
The residual's SHAPE along each constant-x chord drifts monotonically from 0
near the chord middle to +1..+2 px at the FAR end (per-chord probe: k=90..135
drifts [1,1,1,2,1,1,0] etc.) — the signature of endpoints that differ from
the record camera's by a sub-pixel amount that grows with depth, NOT of a
rasterizer that would shift pixels independent of depth. The ladder ROWS
match at +0.000 px (FOCAL-3 F4 27/27), so the y-endpoints are exact and the
x-endpoint drift is the R/zoom composition seam ALREADY NAMED as FOCAL-4a
(the R-recompute writer 0x1cd9e..0x1ce0f reads [win+0x4f26]=0.0 in every
banked save; capture-blocked).
A forward|reversed double-draw (the 0x234a4 lane-pass habit) moves F1 only
0.8499 -> 0.8502 — not a law, rejected.

## VERDICT / SEAM STATUS
- 0x5bf71 AA-RAMP SEAM: CLOSED AS NONEXISTENT. The renderer draws solid
  colour in mode 0 (the mode both grid call sites pass); the mode-1 xlat is
  palette mapping, not AA. Port needs no change; nothing ported this
  iteration (assignment step 2's negative branch).
- The residual formerly attributed to that phantom ramp is RE-ATTRIBUTED at
  measurement: 603 px = non-grid scene art inside the scorer mask (nebula/
  star/lane pixels — the is_blue mask over-collects); 1707 px = pal97 grid
  px offset <=1 px = the FOCAL-4a camera/R precision seam, unchanged in
  status (capture-blocked), plus the minors gate (FOCAL-4b-minors,
  capture-blocked). The honest grid-fidelity ceiling with the record camera
  is ~0.85 on the pal97-only mask; the port sits at 0.8418.
- Scorer note for future iterations: tSYSSCR2_fidelity.py's is_blue mask
  admits the lane-ramp/nebula blues; the grid-line metric should mask on
  EXACT palette 97 (scripts/tSYS2FOCAL5_rasterizer.py builds it).
