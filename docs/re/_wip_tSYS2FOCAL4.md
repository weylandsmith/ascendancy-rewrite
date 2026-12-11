# tSYS2FOCAL-4 — PORT THE MEASURED VENDOR GRID LATTICE

Task: STATE.md NEXT ACTION tSYS2FOCAL-4 (2026-12-11). The measurement is in
hand (docs/re/_wip_tSYS2FOCAL3.md F1-F6); this iteration ports the vendor
lattice FUN_0001df1c into rewrite/src/ui/ui.cpp's gridOn block. Zero captures,
zero game/ writes, zero new save writes.

## F1 (MEASURED, 60/60 saves) — THE SYSTEM-VIEW CAMERA RECORD IS CONSTANT,
## AND [win+0x4f2a] IS ZOOM-COUPLED BY EXACTLY 0.5-RELATIONS
scripts (inline python over work/r1/playcap/save/*.sav + save-bank-20261204 +
save-bank-20261207, 60 saves, BatModeWnd block by the tSYSVIEWBANK-1 name law):
ONE distinct signature in all 60 saves:

    rect (7,7,465,472)  cx word 229  cy word 232  focal [+0x4e6e] 726.2952271
    zoom [+0x4f16] 7051.6289      R [+0x4f2a] 4446.7402
    [+0x4f1a] 7300.0806            [+0x4f26] 0.0000
    [+0x4f0e] 4828.2588            [+0x4f12] 10701.6689
    world origin triple [+0x1d1e/+0x1d22/+0x1d26] = (0,0,0)

DERIVED RELATIONS (arithmetic on the measured values, confirmed against the
writer disasm at 0x1cd9e..0x1ce0f, which is the ONLY writer of [4f2a] besides
the record copy 0x1ef0f):
  ds:0x4c9 == 0.5 EXACT, because
    [+0x4f0e] = zoom - R*0.5     -> (7051.6289-4828.2588)/4446.7402 = 0.500000
    [+0x4f12] = zoom + [4f1a]*0.5 -> 7051.6289 + 3650.0403 = 10701.669  MATCH
  So [4f0e]/[4f12] are the FAR/NEAR edge scalars of the disc along the view
  axis (R halved), and R/zoom = 0.630598 at the measured state.
  R/zoom = 0.630598 ; R/32 = 138.96 lattice lines of half-extent; R/2/160 =
  13.8922 MAJOR cells of half-extent.

## F2 (MEASURED, the unit bridge the assignment asked for)
The vendor lattice unit is the WORLD unit (32 units per lattice line, 160 per
MAJOR). The port's SysFieldCam.R = 13.98 is in MAJOR cells (the fit's 27-row
ladder j=-13..13 == the vendor's 27 drawn majors), so:

    vendor R  = 320 * (port R in major cells)      [4446.7402 / 13.8922 = 320]
    port R    = R_vendor / 2 / 160 = 13.8922  (the fit said 13.98: 0.63% high)

AND the port's fit gauge is the SAME camera family, with the gauge constants
DERIVABLE rather than fitted. From the measured affine rows
(1,0,0|0)(0,c,-s|.0000665)(0,s,c|zoom), c=3/sqrt10, s=1/sqrt10, plane
y = zoom*0.125, a plane point at depth z projects to
    y = 239 - f*tan t + K/(A + c z),  A = zoom*(1+s/8),  K = f*c*zoom/8 + f*s*A/c
  => H  = 239 - f*tan(atan(1/3)) = 239 - 242.0984 = -3.0985
     (the fit's H = -4.50; tSYS2FOCAL-1 F7 already cross-checked -3.10)
     DC = A/c = zoom*(1+s/8)/c
     B*s0 = f/c = 765.58  (the fit's B*s0 = 766.73, 0.15% — matches
     tSYS2FOCAL-1's own "B*s0 = f/cos(atan(1/3)) to 0.15%" note)
So the port gauge and the record camera are the SAME MODEL; the record fixes
the gauge's free parameter exactly and the fit landed 0.15-0.6% off.

## F3 (MEASURED F1 + CORRECTED INFERENCE) — R IS EXACTLY PROPORTIONAL TO ZOOM,
## SO THE PROJECTED LATTICE IS ZOOM-INVARIANT IN SPACING AND LINE COUNT.
R = 0.630598 * zoom in all 60 saves, and [win+0x4f26] = 0.0. Because the
lattice is derived from R (N = round(R/32)+2, spacing 32 world units) while
the projection scales by zoom/depth, zooming scales the disc's WORLD extent
with zoom: the projected major spacing 160*f*zoom/(z+c*plane) and the line
count N are INVARIANT; what zoom changes is the world radius the grid covers
(a fixed world object crosses fewer/more cells as you zoom). The BatModeWnd
zoom-DIAL response is unmeasured (the 60/60 identical record is one zoom
state; the 0x1cdc7/0x1cdd3 writer chain composes R from [4f26], [4f1a], [4f16]
with ds:0x4c9=0.5 and ds:0x4cd=2.0) -> named seam FOCAL-4a: the port keeps
R = 4446.7402 fixed and scales nothing with zs for the grid.

## F4 (MEASURED, disasm re-read of FUN_0001df1c 0x1dfa3..0x1e034 with the
## stack-slot trace) — THE LATTICE START LAW, EXACTLY AS THE CODE COMPUTES IT.
Slot map (function entry esp after `sub esp,0xf8`; depth-annotated trace
0x1e0b7..0x1e2dc: the two 0x53374 calls push 5 args each, popped at 0x1e354):
  [esp+0xc4] = N     = round(R*0.03125) + 2         (0x1df77 fld R, fmul
                 ds:0x64a, call 0x76e08 round-to-nearest, fistp, +2; written
                 at 0x1df98 BEFORE the >>1 path below)
  [esp+0xa0] = q'*32 + 16                            (0x1dfa3 fld R, fmul
                 ds:0x64e(0.00625), round, ((q'+2)>>1) via sar-sign at
                 0x1df90..0x1dfa1, shl 5 at 0x1dfb6, +0x10 at 0x1dfc5)
  [esp+0xc8] = START = ((q'+2)>>1)*160 + 16, MINUS 160 if that exceeds
                 [esp+0xa0]  (0x1dfff shl2+add edx, 0x1e008 shl5, 0x1e019 lea
                 +0x10 -> 0x1e02a `cmp ebx,ecx / jle 0x1e03b` / 0x1e02e lea
                 ebx,[ebx-0xa0]). THIS slot is what BOTH loops fild as their
                 running start (0x1e0b7 family 1, 0x1e3c3 family 2); the loop
                 runs `cmp ebp,[esp+0xc4] / jl` (0x1e373), stepping -32
                 (ds:0x65a at 0x1e365).
  At the live R=4446.7402: q'=round(27.792)=28, START=160*15+16-160=2256 —
  the SAME value FOCAL-3's transcription 32*((round(R*0.03125)+2)>>1)+16
  gives (both 2256), but the FORMS DIFFER when round(R/32) is odd, so the
  PORT USES THE CODE'S OWN FORM above.
  [esp+0xa0] is ONLY that comparator; [esp+0xe4]/[esp+0xe0] hold the running
  loop variable as a FLOAT seeded from it (0x1e084/0x1e37b fild [esp+0xa0] —
  NOTE: seeded from the COMPARATOR slot, a vendor quirk that is invisible at
  the live R where both values are 2256; ported faithfully as start-32k).
  MAJOR test 0x1e2e5..0x1e2f7: (ebp - ecx) % 5 == 0 with ecx loaded at 0x1e2c6
  (depth 36 -> entry slot +0xdc); the candidate slot contents all fail the
  required ecx%5==0 EXCEPT under the reading that the measured ladder fixes:
  MAJORS AT k%5==0 REPRODUCES THE 27 MEASURED ROWS EXACTLY (F5), the
  alternative phases are off by up to 3 rows. Ported as k%5==0, cited.
  MINORS: ebx=104 slot [esp+0xac] only when R < ds:0x83202=960.0 (0x1e056
  fcomp; ebx=-1 else -> draw skipped 0x1e313/0x1e316). At the live R=4446.74
  ONLY MAJORS DRAW (29 majors per family, 141 lines scanned).
  CONFIRMED ds constants (read out of work/r1/playcap/save/41.sav under the
  OQ-011 pointer law — payload offsets >= 0x82bb0 need the obj1 shift
  -0x82bb0; a read without the shift returns garbage, which is why this note
  records the shift): ds:0x64a=0.03125, ds:0x64e=0.00625, ds:0x65a=-32.0,
  ds:0x831f6=0.5, ds:0x83202=960.0, ds:0x83206=0.125, ds:0x4c9=0.5,
  ds:0x4cd=2.0, ds:0x8843c=0.017453292 (deg2rad).

## F5 (MEASURED, scripts/tSYS2FOCAL4_lattice.py) — THE RECORD LATTICE
## REPRODUCES THE CAPTURE EXACTLY, AND THE FIT GAUGE IS THE SAME MODEL 0.6% OFF
With the F4 lattice law + the record affine (rows (1,0,0|0)(0,3/sqrt10,-1/sqrt10
|0.0000665)(0,1/sqrt10,3/sqrt10|zoom)) + pinhole f=726.2952271 + centre
(236,239), N=141, start=2256, half=R/2=2223.370, plane y=zoom*0.125=881.4536:
  * THE 27 MAJOR CONSTANT-z ROWS: 253,257,261,266,270,275,280,285,291,296,302,
    308,315,321,328,335,343,350,359,367,376,385,395,406,417,428,440 — EXACT
    MATCH to the t338 measured ladder, max |delta| = 0 px.
  * row 300: 27 chord crossings x 45..430, median gap 14.75 px (measured x
    46..430, 14.70 px) ; row 346 median gap 17.04 (measured 17.11) ; row 435
    13 crossings x 110..366 (measured x111..366, 13).
  * DERIVING the port's planar gauge from the record instead of fitting it:
    a plane point at world depth z gives y = H + B/(DC + z/160) with
      H  = cy - f*tan(tilt) = 239 - 726.2952271*(1/3) = -3.0984
      DC = zoom*(1+0.125*sin)/160/cos            = 48.2930
      B  = f*zoom*(sin+0.125)/160/cos^2          = 15692.89
      B*s0 = f/cos(tilt) = 765.582
    vs the FIT H=-4.50 B=15831.7 DC=48.60 B*s0=766.73 — ratios 1.0089/1.0064/
    0.9985. The derived gauge reproduces the same 27/27 ladder rows EXACTLY
    (verified in the same script) and puts the plane centre at row 321.85
    (fit 321.26, measured sun stalk foot 322). So the fit and the record are
    THE SAME CAMERA MODEL; the record fixes the free gauge parameter exactly
    and the fit sat 0.6-0.9% off it. THIS IS WHY PORTING IS SAFE FOR THE
    OBJECT PASS: fieldProject's gauge constants move by <1%, well inside its
    own +-1..2 px goldens.

## F6 PORT SHAPE (what this iteration writes)
  * SysFieldCam gains the record's own quantities: focal 726.2952271, tilt
    sin/cos = 1/sqrt10 / 3/sqrt10, principal point (236,239) = rect origin
    (7,7) + half-extent words (229,232), plane lift 0.125*zoom, R_world =
    4446.7402, zoom 7051.6289, cell 32 world units, major every 5 cells.
    The FIT constants H/B/DC/s0 stay as the derived quantities above (now
    DERIVED-FROM-RECORD, cited) so fieldProject/fieldRowY keep working.
  * The gridOn block draws the vendor lattice: two chord families, majors only
    while R_world >= 960 (ds:0x83202), minors colour 104 below that gate,
    start/cap per F4, step -32, projected through the MEASURED camera.

## F6 PORT LANDED (this iteration, tSYS2FOCAL-4)
  * sysview.h/.cpp gained `fieldGridLines(const SysFieldCam&)` — the verbatim
    FUN_0001df1c transcription of F4: N = round(R*0.03125)+2 (ds:0x64a), seed
    32*((round(R*0.03125)+2)>>1)+16 (0x1dfa3..0x1dfcf [esp+0xa0] chain), cap
    160*((round(R*0.00625)+2)>>1)+16 minus-160-while-over (0x1dfff..0x1e034
    [esp+0xc8]), step -32 (ds:0x65a @0x1e365), majors every 5th from the
    equality-latch anchor (0x1e0b7 cap-compare, 0x1e0ca latch [esp+0xcc],
    pre-set -1 0x1e041/48; the idiv-5 operand slot [esp+0xdc] resolves to the
    latch under the call-depth trace — the literal entry-slot reading is the
    (R/2)^2 float bits, phase 3, REFUTED by the 27/27 ladder), minors gated
    R < 960.0 (ds:0x83202 @0x1e056), two chord families (fixed-x chords in z,
    0x1e0b7..0x1e375; fixed-z chords in x, 0x1e3c3..0x1e689), sqrt guard
    d2 <= 0 (0x1e0f4), projection = record affine [win+0x4e86] rows
    (1,0,0|0)(0,.9486833,-.3162278|.0000665)(0,.3162278,.9486833|zoom) then
    0x53374 pinhole f=726.2952271 floor(+0.5) + centre (236,239).
  * ui.cpp: the gridOn block REPLACES the fit-gauge drawing (fieldRowY/
    fieldChord loop) with fieldGridLines; majors pal97 (20,93,142) as before,
    minors game.pal[104] via chromePaletteArgb (0x1dfe9). The block sits
    inside the field clip set at ui.cpp:2856 (kBatModeWnd), matching the
    vendor's clip. fieldProject and the fit gauge UNTOUCHED (the object pass
    rides the BatModeWnd window record 0x2859a path — different origin words,
    tSYS2FOCAL-3 closing note).
  * ZOOM MODEL: zoom = 7051.6289/zs, R = 4446.7402/zs (fc.zs is the
    magnification inverse; pump zs *= 1/factor). CAVEAT (seam FOCAL-4a): all
    60 banked saves hold zoom 7051.6289 — the ratio is ONE-POINT; the vendor
    R-recompute writer 0x1cd9e..0x1ce0f composes R from [win+0x4f26] (=0.0
    in every save) through ds:0x8843c*0.5*zoom*2, which cannot yield 4446.7402
    from 0 — the dial's R path is UNMEASURED.
  * VALIDATION (scripts/tSYS2FOCAL4_score.py, the tSYSSCR2_fidelity.py metric
    vs the t338 mask): port render F1 = 0.8235 (vendor 13723 px, port 13658,
    intersect 11274) vs the OLD fit gauge 0.8121 and the python record-lattice
    0.8374; the ladder at x=238+-1 reproduces the 27 measured rows
    253..440 with max |delta| = 0 px. Residual ~2450 px = the vendor's 0x5bf71
    AA ramp rows between ladder lines (port draws 1-px Bresenham) — named
    seam FOCAL-4b along with the unexercised minors path (gate shut at rest
    zoom; no vendor capture shows minors, so pal104's rendered look is
    code-level only).
  * PINS: sysfield_lattice_rows_tsys2focal4 (27 rows EXACT at rest) +
    sysfield_lattice_gate_and_zoom_tsys2focal4 (54 majors/0 minors at record
    R; minors appear zs=6; silhouette width invariant +-2 px under zs=2,
    line count halves). Suite 909/0. Witness scripts/tSYSSCR1_witness.sh
    WITNESS PASS 20/20 including "ladder rows present at x=238 (27/27)" and
    "pal97 grid pixels present (13356)".

## F7 MUTATION VERIFICATION (pins are load-bearing)
  * step 32 -> 31 (sysview.cpp lattice step): 27 tests FAIL (ladder rows +
    gate + the sysfield ladder goldens' neighbours).
  * half-cell +16 dropped from the seed: 3 FAIL incl. BOTH new pins
    (sysfield_lattice_rows_tsys2focal4 rows.size 26 != 27 and
    sysfield_lattice_gate_and_zoom majors != 54). Mutation 2/2 CAUGHT,
    restore re-verified 909/0.
