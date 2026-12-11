# tSYS2FOCAL-1 — RECONCILE THE MEASURED VENDOR FOCAL 726.2952 WITH THE PORT'S PINNED GAUGE f = B*s0 = 766.7

Task: STATE.md NEXT ACTION tSYS2FOCAL-1 (2026-12-11). Seam BG-2
(docs/re/_wip_tSYS2BG.md) named the projector's focal `[win+0x4e6e]` as having
no writer in the image and therefore unmeasurable; tSYSVIEWBANK-1 F5 measured
its value (726.2952270507812) in 639/786 saves and found the same float 14x in
game/ascend02.cob. This iteration names the SOURCE of that constant and decides
whether the port's fitted gauge F16 (f = B*s0 = 766.73 px) is the same quantity.

Tools: scripts/tSYS2FOCAL1_cob.py (COB TOC + neighbourhood),
scripts/tSYS2FOCAL1_win.py (window-block float lattice from real saves).

## F1 (MEASURED) — THE FOCAL IS BIT-EXACTLY `229 / tan(35.0deg / 2)`, AND THE
## `35.0` IS THE FIELD IMMEDIATELY BEFORE IT IN THE VENDOR RECORD.

float32 726.2952270507812 = bits 0x443592e5. Computing
`float32(229 / tan(17.5 deg))` yields the SAME 4 bytes e5 92 35 44
(python: struct.pack('<f', 229/math.tan(math.radians(17.5))) == b'\xe5\x92\x35D').
Exact to the last bit, so this is a CONSTRUCTION, not a coincidence:

    focal_px = half_width_px / tan(hfov_deg / 2)      with hfov = 35.0

and the float that sits at focal-4 in every one of the 14 file copies is 35.0,
with focal+4 = 1.0 (aspect?) and focal+8 = 100000.0. The sextet is identical
in all 14 copies:

    ..., 1.0, 35.0, 726.2952271, 1.0, 100000.0, 0.0, 0.0, -1500, ...

So the vendor's projection constant is a VIEWPORT FIELD OF VIEW, not a fitted
gauge: a 35.0-degree horizontal field over a 458-px-wide viewport.

## F2 (MEASURED) — THE 229 IS THE BatModeWnd RECT, MEASURED FROM THE SAVE.

scripts/tSYS2FOCAL1_win.py reads the window block (located by the class-name
string "BatModeWnd" at +0x20, magic 0x12345678 at +0x00) in
work/r1/playcap/save/41.sav, /60.sav and
work/r1/playcap-20261014-214407/save/41.sav — identical in all three:

    head u32s: +0x08 = 7, +0x0c = 7, +0x10 = 465, +0x14 = 472,
               +0x18 = 65535, +0x1c = 0x0000ffff

So the window rect is left 7, top 7, right 465, bottom 472:
    width  = 465 - 7 = 458 = 2 * 229      <-- the 229 in F1
    height = 472 - 7 = 465 = 2 * 232.5
and the two 16.16 fields the projector adds as screen offsets
(0x53374: out = round(coord*f/depth) + sar16(win+0x4f20/0x4f22), per
_wip_tSYS2BG.md F13) read

    [win+0x4f20] = 0x00e5450a = 229.2697     (width/2  = 229.0)
    [win+0x4f22] = 0x00e800e5 = 232.0035     (height/2 = 232.5)

i.e. they are the RECT CENTRE IN PIXELS relative to the window origin, which
is what 0x53374 wants — this independently CONFIRMS F13's "0x4f20/0x4f22 =
screen centre fixed-point" reading and CONFIRMS tSYSVIEWBANK-1 F7's retraction
of the yaw/elev reading (232.0035 is a pixel row, not an angle).
It also independently confirms the pinned BatModeWnd rows 7..472 that F16's
visible band was derived from: the rect says top 7, bottom 472.

## F3 (MEASURED) — THE SAVE HOLDS THE WHOLE VENDOR RECORD VERBATIM, SO THE
## SOURCE STRUCTURE IS NAMED, NOT INFERRED (this closes seam BG-2's writer).

The float lattice around [win+0x4e6e] in the save is the FILE's record layout,
same offsets, same values (scripts/tSYS2FOCAL1_win.py, identical in 3 saves):

    win-0x18: 0.948683   win-0x14: -0.316228  win-0x10: -0.0
    win-0x0c: 0.316228   win-0x08:  0.948683  win-0x04: 35.0
    win+0x00: 726.2952   win+0x04:  1.0       win+0x08: 100000.0
    win+0x10: -2229.92   win+0x14:  -6689.76  win+0x18: 1.0

Compare the COB record (scripts/tSYS2FOCAL1_cob.py, all 14 copies):

    -24: 0.948683  -20: -0.316228  -16: -0.0  -12: 0.316228  -8: 0.948683
     -4: 35.0       +0: 726.2952   +4: 1.0    +8: 100000.0

The 5-float ROTATION BLOCK at -0x18..-0x04 is byte-identical in the file and in
the window: {0.948683, -0.316228; 0.316228, 0.948683} = (3,1)/sqrt(10) — a
rotation by atan(1/3) = 18.4349 deg. So the window object receives a VERBATIM
COPY of the vendor's camera/view record (rotation 2x2, FOV, focal, aspect 1.0,
100000.0) and the "no writer in the image" observation is simply a struct copy
(Ghidra renders it as a block move, so no `mov [reg+0x4e6e], ...` literal ever
appears). THE WRITER IS THE RECORD LOAD, and the source structure is the
per-screen camera record in ascend02.cob.

## F4 (MEASURED) — THE 7 PAIRS ARE ONE PER TSV BLOB, NOT ONE PER RESOLUTION.

The assignment's hypothesis was that 7 pairs might be per-screen or
per-resolution (a DPI/zoom law). Mapping each of the 14 occurrences through the
.cob TOC (u32 N + N*50B names + N u32 offsets — OQ-004 grammar) resolves it:

    blob[7]  battle.tsv    @0x42332  rel 0x106ac / 0x120ce
    blob[8]  beginnew.tsv  @0x54575  rel 0xb95c  / 0xd37e
    blob[9]  galactic.tsv  @0x61a68  rel 0x1a99f / 0x1c3c1
    blob[10] planet.tsv    @0x7df9e  rel 0x11f6c / 0x1398e
    blob[11] ship.tsv      @0x91aa1  rel 0x1239e / 0x13dc0
    blob[12] species.tsv   @0xa59d6  rel 0x15e82 / 0x178a4
    blob[13] tutintro.tsv  @0xbd3ef  rel 0xb95c  / 0xd37e

SEVEN TSVs, TWO copies each, and ALL FOURTEEN FOCALS ARE THE SAME VALUE
(726.2952271) with the same 35.0 FOV. beginnew.tsv and tutintro.tsv even share
identical relative offsets (0xb95c/0xd37e — tutintro is a copy of beginnew).
So there is NO per-resolution and NO per-screen focal law: the vendor ships one
35-degree/458-px viewport constant duplicated into every screen's camera
record. The "real find" the assignment hoped for does not exist; the honest
negative is recorded here.

## F5 (MEASURED) — THE NEIGHBOURS -1500, -2229.92, -6689.76 ARE THE CAMERA
RANGE FIELDS, and the zoom clamp reads them. In the file, the first copy of
each pair carries `+0x14 = -1500` and zeroes at +0x10/+0x18, while the second
copy carries the LIVE values (+0x10 = -2229.92, +0x14 = -6689.76 in the saves,
-2361.1/-7083.3, -2441.71/-7325.12 etc. per blob). The zoom handler 0x1ce68
"writes only 0x4f16, clamped by 0x4e6e/0x4f1a" (_wip_tSYS2BG.md F11) and the
save reads [win+0x4f16] = 0x45dc5d08 = 17884.36 (16.16 px). So the pair
-2229.92/-6689.76 flanking the record's +0x10/+0x14 are the camera-distance
min/max the zoom clamp uses, and 726.2952 (focal) sits immediately BEFORE the
FOV/aspect/100000 triple and immediately AFTER the rotation block: the record
is a view/camera block, and the focal's role is exactly the projector's focal.

## F6 (THE DECISION) — HYPOTHESIS (b): THE PORT'S f = B*s0 = 766.73 IS NOT THE
## VENDOR'S FOCAL. The vendor focal is a viewport FOV constant; the port's is a
## gauge fitted from the rendered disc.

Ratio 726.2952/766.7293 = 0.947264 — not an integer ratio and not any scale the
projection applies (0x53374 multiplies x and y by the SAME single operand
[win+0x4e6e] and adds the rect centre; no window-size factor enters, per F11).
So the two numbers cannot both be "the focal" — one is wrong.

Evidence that the port's is the wrong one:
  (a) The vendor value has an exact closed form from measured viewport fields
      (F1+F2: 458-px rect, 35.0-deg FOV field, bit-exact). The port's 766.73 is
      B*s0 = 15831.7*0.04843, a PRODUCT OF TWO FITTED QUANTITIES (the disc
      diameter and the px-per-unit scale from tSYSSCR-2 F9).
  (b) The port's OWN earlier fit disagrees with itself: _wip_tSYS2BG.md F15
      solved the literal pinhole through the disc anchors (horizon row -4.5,
      disc-centre row 321.7) and got f_y = 665.0 px, while the horizontal fit
      gave f_x = 766.7 px. F16 then chose ONE focal (766.7) because the vendor
      passes one operand — a reasonable inference, but the two fitted values
      bracket the vendor's 726.2952 rather than confirming it. A fit whose two
      axes disagree by 15% is not a measurement of a single focal.
  (c) The band that pinned F16 is the WINDOW RECT, not an independent focal
      measurement. F16's "visible band = elevations -32.5..-0.65 deg (window
      rows 7..472)" DERIVES those elevations from f and Hc; the rows 7..472
      themselves are the clip rect (now measured directly from the save's head
      words, F2). Rows 7..472 constrain the CLIP, which the port already does;
      they cannot discriminate between focals.
  (d) With the vendor focal and the same horizon anchor H = -4.5,
      Hc = H + f*tan30 = -4.5 + 726.2952*0.577350 = 414.83, and the band rows
      7..472 become elevations -0.685..-34.51 deg instead of -0.65..-32.52 —
      a WIDER field, which is what a shorter focal means. Nothing measured
      pins the band's elevation edges, so nothing measured supports 766.73.

CONSEQUENCE FOR THE PORT: the focal is not a fitted gauge at all, it is
`viewport_half_width_px / tan(17.5 deg)`. The port must compute its focal from
ITS OWN system-view viewport half-width with the vendor's 35.0-deg field, so
the law (not just the number) transfers: at the vendor's 458-px rect the focal
is 726.2952; the port's current system-view width is what decides its number.

## F7 (MEASURED) — THE PROJECTOR 0x53374 IS FULLY DECODED: `out = round(f *
## coord / depth + 0.5) + centre`, and THE CENTRE IS THE RECT CENTRE THE SAVE
## ALREADY GAVE US. Instruction-by-instruction (work/r331_disasm.txt
## 0x53374..0x533da; eax = caller's 3-float camera-space triple (x, y, depth),
## args = focal, centre_x, centre_y, out1, out2):

    53381 fld  [esp+0x18]        ; focal  = [win+0x4e6e] (pushed by the caller)
    53385 fld  [eax]             ; x
    53387 fmul st,st(1)          ; x*f
    53389 fld1
    5338b fdiv DWORD [eax+0x8]   ; 1/depth
    ...  ->  x*f/depth  and  y*f/depth  (SAME f for both axes: F2 confirmed)
    5339b fld  QWORD ds:0x2c50   ; 0.5   (read from a save: ds:0x2c50 = 0.5)
    533a3 fadd st,st(1)          ; + 0.5
    533a5 call 0x76e08           ; round-to-int
    533b4 mov  WORD [ebx],ax     ; out1
    533c4 mov  WORD [edx],ax     ; out2
    533cb add  WORD [ebx],ax     ; out1 += centre_x  (sar16 [win+0x4f20] = 229)
    533d2 add  WORD [edx],ax     ; out2 += centre_y  (sar16 [win+0x4f22] = 232)

So the projection's PRINCIPAL POINT is the rect centre: window rect
(7,7,465,472) + (229, 232) = SCREEN (236, 239). Both the background pass
(0x1e947 pushes [eax+0x4e6e], 0x1e936/0x1e93f the two centres) and the object
pass (0x1e283 + 0x1e275/0x1e27b) use THE SAME focal AND THE SAME CENTRES — so
the principal point is a measured constant of the whole system view, not a
per-pass fit. The port's bg pass uses fc.cx = 238 (a fitted spine column) and
principal row H + f*tan30 = 438.2; the MEASURED values are (236, 239).

## F8 (MEASURED) — THE CAMERA TILT IS atan(1/3) = 18.4349 deg, NOT 30 deg. THE
## PORT'S 30-deg GAUGE WAS NEVER MEASURED (its own comment says "seam S7").

The window block carries the camera's own vectors. scripts/tSYS2FOCAL1_pitch.py
reads them from two saves (identical):

    [win+0x4e56..0x4e6a] = 0.948683, -0.316228, -0.0, 0.316228, 0.948683
        = the rotation pair (3,1)/sqrt(10); atan2(0.316228, 0.948683)
          = 18.434948 deg = atan(1/3) exactly. Byte-identical to the COB
          record at the same relative offsets (F3), so it shipped, not fitted.
    [win+0x4f02/06/0a] = (-0.0, 0.3162277, 0.9486833), |v| = 1.0000000
        = the NORMALISED camera direction; atan2(0.3162277, 0.9486833)
          = 18.434948 deg. Writer 0x1cd17/0x1cd25/0x1cd33 negates the vector at
          +0x4ede/+0x4ee2/+0x4ee6 and 0x53804 normalises it; the save holds
          that vector as (0, -2308.49, -6925.46) — components in the ratio
          1:3, so the tilt is 1:3 by construction, and 0x1cc62 computes the
          middle component as focal x (1/3) (the save's +0x4ee2/+0x4ee6 ratio
          is 0.33333332 = float32 1/3).
    [win+0x4e7a..] = (0.0, -2229.92, -6689.76) — the same 1:3 direction at the
          ZOOM length (|v| = 7048.6 vs the zoom scalar [win+0x4f16] = 7051.63),
          i.e. the camera DISTANCE, which is what zoom moves (F11's
          "zoom moves the CAMERA, never the focal" — now corroborated: the
          distance vector scales with the zoom, the focal does not).

CROSS-CHECK AGAINST THE CAPTURE-FITTED GRID (independent of everything above):
with the three MEASURED quantities — f = 726.2952 (F1), tilt atan(1/3) (F8),
principal row 239 (F7) — the horizon row (elevation 0) is

    row(0) = 239 - f*tan(atan(1/3)) = 239 - 242.10 = -3.10

against the horizon the t338 CAPTURE FIT produced independently from the grid
pixels: H = -4.50 (docs/re/_wip_tSYSSCR2.md F9, 27/27 ladder rows exact).
AGREEMENT 1.4 px. The port's F16 triple (f = 766.7293, tilt 30 deg,
Hc = 438.17) also lands its horizon on -4.5 but ONLY BY CONSTRUCTION —
Hc was DEFINED as H + f*tan30, so it has no predictive content. The measured
triple predicts the fitted horizon without having been fitted to it.

AND THE TWO NUMBERS RECONCILE EXACTLY. The port's x-law for a plane point is
x = cx + zs*B*s0*X/(DC+Y); the literal pinhole with tilt t gives
x = cx + (f/cos t)*X/(Y+C). So B*s0 IS `f / cos(tilt)`, not the focal:

    B*s0 * cos(atan(1/3)) = 766.7293 * 0.9486833 = 727.383
    measured focal                                    726.295   (0.15% apart)

The port's fitted B*s0 therefore agrees with the vendor focal DIVIDED BY THE
COSINE OF THE MEASURED TILT to 0.15% — and NOT with cos(30 deg) (which would
need B*s0 = f/0.866025 = 838.6, 9% off the fit). WHY THE ERROR WENT
UNNOTICED: the plane row law y = H + B/(DC+Y) is TILT-INDEPENDENT (the -C and
+h*tan t terms cancel at z=0, exactly as _wip_tSYS2BG F13(b) noted), so the
tSYSSCR-2 grid fit never constrained the tilt at all — it tuned kSunLiftCells
to land the sun on its measured row, and a wrong tilt hides inside that one
free parameter. Re-solving the lift for the measured tilt reproduces the same
sun row 237.4 at lift 5.60 cells instead of 5.4 (0.2 cells), which is why the
fit tolerated 30 deg.

## F9 (THE ANSWER TO THE ASSIGNMENT) — HYPOTHESIS (b), WITH A THIRD TERM THE
## ASSIGNMENT DID NOT OFFER. The port's f = B*s0 = 766.73 is NOT the vendor
focal (it is f/cos(tilt), the plane-projected form), AND the port's tilt is
wrong too. All three projection constants are now MEASURED:

    focal          f  = 726.2952271  = float32(229 / tan(35.0deg/2))  [F1]
    principal pt   (236, 239) screen = rect origin + (229, 232)        [F7]
    camera tilt    atan(1/3) = 18.434949 deg (up = (0, 1, 3)/sqrt(10)) [F8]

with the cross-check row(0) = -3.10 vs the capture-fitted -4.50 (1.4 px) and
the identity B*s0 = f/cos(tilt) holding to 0.15%. Consequences:
  * The visible band becomes rows 7..472 -> elevations -0.72..-36.22 deg
    (was -0.65..-32.53). It is now symmetric about the view axis
    (half-FOV atan(232/726.295) = 17.70 deg vs the record's 35.0/2 = 17.5 deg
    horizontal — the record's +0x4e72 aspect field is 1.0, F3), which is what
    a real pinhole must be; the port's 30-deg version was asymmetric.
  * The 7 COB copies are ONE PER TSV BLOB, all the SAME value (F4) — there is
    NO per-resolution/per-view zoom law to find. The assignment's hoped-for
    "real find" does not exist; recorded as an honest negative.
  * Seam BG-2 ("the focal has no writer, measurable only from a live save") is
    closed twice over: the value is in the shipped TSVs, and the writer is the
    record copy (the window block holds the COB record's float lattice at the
    SAME relative offsets, F3), which is why no `mov [reg+0x4e6e]` literal
    exists.
