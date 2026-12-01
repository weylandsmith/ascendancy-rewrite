# tSYSSCR-2 — STATE-16 LEFT FIELD: THE VENDOR CAMERA MODEL (working log)

Source capture: work/r1/dbg-t338-20261107-224027/10_state16_screen.png (state
word measured 16; the framing authority per _wip_tSYSSCR1 F2). Measurement
scripts: scripts/tSYSSCR2_field_measure.py (colour census),
scripts/tSYSSCR2_camfit.py (first fit, superseded — see F2 caveat).

## F1 — FIELD COLOUR/GEOMETRY CENSUS (t338 capture, BatModeWnd 7,7-465,472)
Grid-blue (pal97/98/99 family) px in the field: 14,382. y-range 126..453
(the 126..252 px are the GREEN-planet blue-family false hits above the disc;
rows with >=20 grid px span y 253..440).
Row x-extents (grid px only): y253 x176..300 (115 px DENSE = far silhouette
edge where lines crowd); y258 x149..326; y268 x106..370; y293 x50..425;
y346 x17..459 (widest); y400 x42..435; y425 x93..385; y440 x125..348 (223 px
DENSE = near silhouette edge). => the field grid is a CLOSED ELLIPTICAL DISC
(widest at mid-height, crowding to both top and bottom edges), NOT a grid
receding to an on-screen horizon. Stray grid-blue px at x=7 and x=465 are the
window bevel, not the disc.
Column y-extents (every 19th px): symmetric about x~238 (x197:253..440,
x273:253..440; x102:270..428 vs x368:270..428; x64:285..417 vs x387:194..428
(the x387 upper outlier = the blue planet sphere at ~x393 y200, not grid)).
DISC ESTIMATE from extents: centre x ~238, top y ~253, bottom y ~446 =>
semi-minor b ~96.5, semi-major a ~221 (x17..459 at mid-height).
YELLOW STALKS (pal144 family, columns with >=6 px): x141-145 y155..265;
x163-164 y222..275; x178-180 y216..284; x203-205 y354..448; x217-218
y285..364; x236 y248..322; x244 y223..301; x393-397 y219..278 (plus a 6-px
blip x173). => stalks connect a body (top) DOWN to its grid-plane position
(bottom): the bottom ends are the bodies' PLANE positions, the tops are the
drawn spheres. Stalk bottoms y range 265..448 => bodies sit at very different
plane depths (perspective scale differs a lot).
ORANGE (sun glow) bbox x154..349 y197..247, n=303 — the glow cloud; the sun
DISC is the bright core near (250,222) (vision read). NOTE: that is ~127 px
ABOVE the disc centre (238,349) — see F2/F3.

## F2 — FIRST CAMERA FIT (SUPERSEDED, kept as the honest negative)
Assumed the boundary of the grid-blue mask = the projected silhouette of a
plane disc; fit conic + pinhole (f/R, d/R, elevation, principal point).
Result: e=26.0 deg, f/R=1335, d/R=4.00, sse "0.000000", pp=(240.0,349.2),
horizon y=-302 (off-screen). THE FIT IS NOT TRUSTWORTHY: (a) the fitted
semi-major a=226.6 ~= the field half-width 229 (x7..465) — the conic absorbed
the stray bevel px at x=7/465 instead of the disc silhouette, so the shape was
rectangle-dominated; (b) the model says the world origin projects exactly to
the principal point (camera looks at origin) => sun at (240,349), but the
measured sun core is at ~(250,222): THE SUN IS NOT THE PLANE ORIGIN the model
assumed; (c) sse 0.000000 = a degenerate conic-coefficient metric. KEEP ONLY:
the elevation reading e ~26 deg is corroborated independently by the raw
extent ratio b/a = 96.5/221 = 0.437 = sin(25.9 deg) — the disc's FLATTENING
is a clean measurement; the depth/scale/centre are NOT.

## F3 — GRID STRUCTURE MEASURED (scripts/tSYSSCR2_lines.py, t338 capture)
THE GRID IS A SQUARE GRID IN PINHOLE PERSPECTIVE, NOT a polar web and NOT
receding to an on-screen horizon. Evidence (grid-blue runs):
- RINGS (constant-depth grid lines) are FLAT HORIZONTAL screen lines: the
  column scans at x=120/160/200/238/280/320/360 cross the SAME y-ladder
  (253,257,261,266,270,275,280,285,291,296,302,308,315,321,328,335,343,350
  | 359,367,376,385,395,406,417,428,440(+clipped)) — a constant-y line
  within +-1 px across 240 px of width. Constant-y screen lines for
  constant-world-depth lines == the camera's right axis is exactly world-x
  (zero roll) AND the projection is pinhole (spacing increases with nearness:
  far gaps 4-5 px -> near gaps 11-12 px; NOT affine/orthographic).
- SPINES (constant-world-x lines) converge to a single VANISHING POINT: the
  row scans show 1-px crossings, spacing UNIFORM ALONG EACH ROW and linear in
  row: y300 14.7 px (x46..430, 29 crossings), y330 17.0 (27), y346 17.1 (31),
  y380 19.0 (23), y410 20.1 (19), y435 21.25 (13, x111..366). Linear fit
  s(y)=0.0750*(y-103.4) -> the pinhole law s(y)=K*G/(y-H) fits K*G=1465+-,
  H=118 (both fit within measurement noise; H = horizon ROW).
- DISC BOUNDARY: elliptical silhouette, top edge y=253 (crowded far-edge
  row), widest x17..459 at y~346 (centre x=238), bottom edge clipped by the
  BatModeWnd bottom (dense run to y=453 at the centre column; the disc's near
  edge is BELOW the window, y>472 — the window CUTS the near half).
- SUN: white-hot core (min channel >170) centroid (234.0, 237.4) bbox
  x176..239 y220..241 (n=37); orange glow bbox x154..349 y197..247. The sun
  sits ABOVE the disc top edge (253) on screen — it is FLOATING ABOVE the
  plane centre in world space (a plane-centre sun would project into the
  dense centre band y~350), OR the camera aims above the plane centre.
- STALK BOTTOMS (bodies' plane positions): x/ybot pairs (143,265) (163,275)
  (179,284) (204,448) (217,364) (236,322) (244,301) (395,278).

## F4 — VENDOR FIELD PAINTER TRACED (ascend_restored.bin)
State-16 message chain 0x27332-family (same COSMOS-adjacent handler that
calls the map star-click 0x28e70 at 0x27332) calls FUN_00028fc0 (item-list
build: ships DAT_00013bda stride 0x60, stars PTR_DAT_00016147 stride 0x27,
objects DAT_0003a095 stride 0x162 kind-byte==5) then FUN_000284bc (0x273e6
and 0x2745b) = THE STATE-16 ITEM PROJECTOR: per item kind 0 -> FUN_00053374
(the t399/t416 PINHOLE, args = window +0x102 zoom, +0x574/+0x576 origin-shift
ints, output screen x/y short at item+5/+7, depth float item+0xd); kind 1 ->
TWO projected points (item+5/7/9/0xb = a LINE: stalk); kind 5 -> two world
points (item+0x59 pair, 16-byte structs +8/+0xc/+0x10 xyz floats) normalised
by _DAT_00000fd4-scaled delta -> projected point +3px x. Kind 2 = COPY of an
already-projected item (+5/+7 copy, depth+1.0, +2px per visible-race flag
byte+0x14 and [wnd+0xd8], +2 if DAT_00043504 selected-star). THE FIELD GRID
ITSELF is NOT drawn by FUN_000284bc (no 53374 in its grid loop) — the grid
painter is a sibling in the same handler; the PROJECTOR proves the field uses
THE SAME PINHOLE FAMILY (FUN_00053374, zoom wnd+0x102, origin wnd+0x574/6)
with a per-item kind byte; KIND 1 ITEMS ARE THE YELLOW STALKS (two projected
endpoints = body-top and plane-position, exactly the F1 observation).

## F5/F6 — GRID STRUCTURE SETTLED (scripts/tSYSSCR2_lines.py, tSYSSCR2_trace.py)
THE FIELD IS A SQUARE GRID IN PINHOLE PERSPECTIVE CLIPPED TO A DISC, NOT a
polar web (F6c trace settles it: constant-Y lines run FLAT the full disc
width — trace seed y=291 holds y=291 from x=33..441 with zero sag — and the
curvature at the ends is the disc BOUNDARY ellipse; constant-X spines are
straight radial-to-VP lines, uniform spacing along every row: y300 14.70px
29 runs, y330 17.02, y346 17.11, y380 19.03, y410 20.06, y435 21.25).
LADDER (constant-Y rows, 27 lines, x-FLAT plus/minus 1px over 240px — camera
roll ZERO, view axis horizontal): 253,257,261,266,270,275,280,285,291,296,
302,308,315,321,328,335,343,350,359,367,376,385,395,406,417,428,440 (gaps
4..12 growing toward the NEAR edge; the top line 253 IS the disc far-edge
silhouette — it curves down at both x-extremes, and the near silhouette is
the dense run y=440 x125..348 with the disc bottom edge ~446).
DISC SILHOUETTE ELLIPSE: top y=253, widest chord x17..459 (a=221) at y~346,
bottom y~446 -> b=96.5, ellipse centre y=349.5 (the widest-row measurement
346 agrees within 3px: ellipse, not horizon).
FAN LAW (pinhole signature): spine spacing s(y) linear in y: fit
s=0.04630*y plus 1.209 -> ZERO AT y=-26 = THE VANISHING ROW of the spine
family (the horizon of the plane family is NOT this: for a horizontal camera
the plane horizon and the spine VP coincide at the principal row; see F7 fit
for the resolution).

## F7 — THE GRID IS A SQUARE GRID, PROVEN PIXEL-BY-PIXEL; CAMERA MODEL DERIVED
ASCII dump of the raw mask (scripts inline, region x130..180 y285..300 and
x30..80 y283..299): constant-y RUNS are FULL-WIDTH SOLID HORIZONTAL lines
(y285/291/296 solid across the disc), and the crossing lines are 1-px VERTICALS
that LEAN ~1px/4px leftward going up, symmetric about x=238. => SQUARE GRID
(world-X lines project horizontal: camera roll zero AND view axis azimuth
along the grid Y family; constant-X lines fan to a vanishing point). The F6c
"polar web" reading was a tracer artifact (it followed spines); retracted.
FAN LAW (6 rows measured): spine spacing s(y) LINEAR: s = 0.04630*(y+26.1)
px per grid cell (residuals +-0.4 px on rows 300..435). Pinhole law
s(y) = f*Gx/(w.v) and (y - H) = f*h/(cos^2 th *(t + h tan th)) give
s = (Gx cos th / h)(y - H) => THE HORIZON ROW H = -26.1 (OFF-SCREEN ABOVE the
BatModeWnd top y=7 — no horizon is ever visible; the disc TOP EDGE at y=253
is NOT the horizon).
LADDER LAW: the 27 constant-Y lines are EQUALLY SPACED IN DEPTH (unit grid):
y_m = H + B/(t_m + C), t_m = t_far - m (m=0 far). Far lines 4-5 px apart,
near lines 12 px apart (t->small compression). t(y) = B/(y - H) - C.
DISC: silhouette ELLIPSE centre (238, 349.5), a=221 px (widest chord x17..459
at y=346), b=96.5 (top 253 bottom ~446). HONEST NEGATIVE (measured): a flat
pinhole-disc model CANNOT reproduce BOTH the fan-law horizon (-26) AND this
ellipse: pinhole circle projection requires y_far+y_near = 2*cy0 - 2fC/R^2*...
; with H=-26 the observed top/bottom pair 253/446 forces D/R < 0. THE VENDOR
CLIPS THE GRID TO A SCREEN-SPACE ELLIPSE (or a rim drawn by its own law):
the grid lines FLATTEN into solid runs at y=253 (115 px at x176..300) and
y=440 (223 px at x125..348) = the far/near rim lines themselves. SEAM S6:
exact rim law (screen ellipse vs world circle vs rim-line pair) UNRESOLVED.
CAMERA FAMILY (derived from the fan+ladder laws, grid cell Gx=1, pitch th,
height h, focal f, principal col 238): f*Gx = 17.11*(h/cos th)/(26.1+h/cos^3 th)
from the y=346 spacing; ratio C = h tan th = 26.1 Gx h/(h^2+26.1^2)*h...
FAMILY CURVE (exact, one-parameter): sin th = 26.1*Gx/h. AT THE MEASURED
PITCH FAMILY POINT h/D = 0.40 -> th = atan(0.4) = 21.8deg... CHECK vs cosmos:
the COSMOS rest camera (FUN_00026a9c CENTERHOLO, t416 cited) is position
(0,0,-1500) basis IDENTITY; a system-view camera PITCHED with tan = 0.5 =
atan(0.5) = 26.57deg reproduces the ladder B=13589 cell-px at h=146.7*Gx...
[derivation table in scripts/tSYSSCR2_jointfit.py output — pending run]

## F8 — CAMERA LAW FIT CLOSED (scripts/tSYSSCR2_finalfit.py, t338 capture)
MODEL (tilted pinhole over plane z=0, grid cell Gx=1, disc radius R cells,
disc centre at depth D from the camera ground foot, camera height h, pitch th
DOWN, focal f, principal col cx, horizon row H):
  y = H + B/(t + C)  per constant-depth line, B = f*h/cos^2(th), C = h*tan(th)
  x = cx + s0*(y - H)*X  per constant-X line, s0 = cos(th)/h (Gx=1)
  chord half-width w(y) = s0*(y-H)*sqrt(R^2 - (t(y)-D)^2)
MEASURED LAW CONSTANTS (all from F5/F6/F7 data, fits cited below):
  H = -26.11 px (horizon row, ABOVE the BatModeWnd top y=7 — no horizon ever
  visible; fan law s(y)=0.04630*(y+26.11) px/cell, 6-row fit residual +-0.5px)
  s0 = 0.04630 px-per-px-per-cell
  B  = 18004.5 px*cell; K = t_far + C = 64.764 cells (27-line ladder fit
     y_m = H + B/(K-m), m=0 far..26 near: rms 0.72 px over ALL 27 measured
     rows 253..440; u-diffs constant 5.55e-5 +-7e-6 = unit depth spacing
     CONFIRMED — the grid is a SQUARE GRID of unit cells)
  DC = D + C = 51.76 cells (ladder: K-13) vs rim-rows fit 51.57 — agree 0.2%
  R  = 13.0 cells EXACTLY if the 27 ladder lines are t = D + j, j=-13..13
     (rim rows 253/440 independently give R=12.94; chord fit R=13.57 rms
     3.1px over 5 chords — the three agree; adopt 13 = the 27-line count)
  cx = 238 (central spine column, every row)
  DISC SILHOUETTE predicted top 251.9 / bottom 438.4 vs measured 253/440.
GAUGE (HONEST NEGATIVE): the single image fixes (H, B, DC, R, s0, cx) ONLY —
the (th, h, f, D) split is a 1-parameter gauge family: sin(th)=C*s0,
h=cos(th)/s0, f=B*s0*cos(th), D=DC-C. Pitch 15..45 deg ALL reproduce the
image exactly (pitch 30: C=10.80 D=40.97 h=18.70 f=722px). The vendor's true
pitch is NOT recoverable from one screenshot; the PORT renders the
gauge-free 2D law. [inferred] family anchor: state-16 BATROTLEFT/RIGHT/
ZOOMIN/OUT use SENDMESSAGE 50/51/54/55 = THE SAME dial msgs as COSMOSWnd
(t416: wnd+0xc0 latch, msg-0x3b pump 2 deg/tick, FUN_00028428 zoom) — the
system view rides the SAME camera pump; its rest pitch is whatever the pump
starts with (not measured this iteration — seam S7).
SUN: white core centroid (234.0, 237.4); stalk bottom (236,322) projects to
plane (X=-0.12, Y=-0.04) = THE DISC CENTRE — the sun floats ABOVE the plane
centre. Lift q=z/h = 0.288 AT THE 30-DEG GAUGE (gauge-dependent number; the
gauge-free statement: sun row 237.4 vs plane-centre row H+B/DC = 321.7).
STALK BOTTOMS -> PLANE CELLS (gauge-free, r=radial): (143,265)->(-7.05,+10.08)
r12.3; (163,275)->(-5.38,+8.03) r9.7; (179,284)->(-4.11,+6.29) r7.5;
(204,448)->(-1.55,-13.79) r13.9; (217,364)->(-1.16,-5.61) r5.7; (236,322)->
sun; (244,301)->(+0.40,+3.28) r3.3; (395,278)->(+11.15,+7.44) r13.4. All
planets r<=13.9 ~ the R=13 rim (the 13.9 outlier is the near planet whose
stalk bottom is 8 px BELOW the near rim row — seam S8: stalk foot vs rim
clipping). PLANET POSITIONS ARE GAME DATA, not camera law — the port keeps
its own layout law (t408 one-planet-per-star seam) projected through THIS law.

## F9 — FIT RE-FIT ON GRID-PIXEL F1: SUPERSEDES THE F8 LSQ CONSTANTS

The F8 least-squares fit on 1-px-quantised ladder rows sat in a worse local
optimum: rendering the F8 law (H=-26.11 B=18004.5 DC=51.76 R=13.0 s0=0.04630)
and scoring grid-pixel overlap vs the t338 capture gave F1 0.40.
scripts/tSYSSCR2_fidelity.py scores the DRAWN GRID MASK (27 ladder chords +
27 spines + rim ellipse) against the capture's pal97-blue pixel mask over
window x9..463/y240..459, hill-climbing H,B,DC,R,s0 on F1 directly.

RESULT (seeded from the exactly-reproduced 27-row ladder, free climb):
  H = -4.50   B = 15831.7   DC = 48.60   R = 13.98   s0 = 0.04843
  F1 = 0.8123 (inter 11505 / vendor 13723 px, drawn 14603)
  27/27 ladder rows EXACT (253..440); fan residuals +-0.8 px; chord
  residuals +-12 px (rim slightly wide at mid rows — the residual mass is
  the rim-ellipse antialiasing band, not structure).
The constrained family (outer rows pinned to 253/440) topped out at F1
0.6635 — the vendor rim rows 249..253/452..453 sit OUTSIDE the outermost
ladder chords, so R > 13 (13.98: rim tangents 252.5/452.8) and the outer
ladder lines sit just inside the rim. 30-deg gauge at the new s0: h=17.88,
C=10.32, D=38.28, f=664; sun lift kSunLiftCells=5.4 lands core row 238.5
(measured 237.4, +-2 px pin).

PORT: SysFieldCam constants updated (sysview.h); ui.cpp draws the square
grid (ladder chords + clipped spines + rim ellipse, pal97) and projects
sun/bodies through fieldProject. WITNESS: tSYSSCR1_witness.sh 17/17 PASS
with updated dot-0 click (287,284) + 3 new field assertions (27/27 ladder
rows at x=238, fan spacing 17px at row 346, sun core near (238,237)).
FULL-SCREEN exact-vs-capture: FIELD 95.1% (was 88.1%), DISC BAND 92.3%.
Pins: tests/test_sysfield_tsysscr2.cpp (4 tests, suite 705/0).
