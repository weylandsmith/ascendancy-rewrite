# t631-SYSZOOM — the system-view zoom LAW: what the vendor's zoom scalar actually does (WIP)

## Assignment (docs/STATE.md NEXT ACTION, 2026-12-16)
Live half of user playtest note System-1 (scratchpad/t631-build-notes.txt:35).
The t631-SYSARTFLICKER iteration landed the vendor zoom CLAMP and proved the
clamp is necessary but NOT sufficient: deep zoom-in still empties the field at
zs 6.59, inside the measured band (_wip_tSYSARTFLICKER.md F6). The named cause
is the port's zoom PIVOT: `y = H + zs*B/(DC+Y)` with H = -4.50 (ABOVE the
window top y=7) scales every row's offset away from a point outside the window,
so zs>1.111 puts the far rim below BatModeWnd y1=472 and zs 6.59 puts
everything off-screen.

## SITTING CHECK (first act)
work/r1/playcap/live-timeline.jsonl unchanged since the assignment (11,767,147,140
bytes, mtime Dec 15 08:56, tail 51.sav turn 1086). No new sitting ->
scripts/r1_t85g_sitting.py has nothing to re-run; the STATE.md assignment stands.

## F1 (MEASURED, 20/20 banked saves, scripts/tSYSZOOM_zoomwords.py) — THE SPRITE
## SCALE NUMERATOR IS *NOT* THE LIVE ZOOM. It is the zoom scalar's INITIAL value,
## which the zoom pump then clamps against.
The handoff (docs/re/_wip_tSYSARTFLICKER.md F4 line 190, docs/re/
_wip_tSYS2PLANETART.md F11) writes the sprite-scale law as
`16384 * [win+0x4f1a] / depth` and glosses [win+0x4f1a] as "the zoom". The
disassembly agrees the NUMERATOR is +0x4f1a:

    0x1c5a3 fld  DWORD [ecx+0x4f1a]     ; NUMERATOR  (NOT +0x4f16)
    0x1c5ae fmul DWORD ds:0x83052       ; * 16384.0 (image bytes 00 00 80 46)
    0x1c5d7 fdiv DWORD [item+0x2f]      ; / item depth
    0x1c74a fcomp DWORD ds:0x8305e      ; ceiling compare, 131072.0
    0x1c755 mov  [esp+0x148],0x48000000 ; = 131072.0f = 2.0 in 16.16
    0x1c767 fmul DWORD [esi+0xb]        ; per-item multiplier (1.0 for built items)
    0x1c76f fistp QWORD [esp+0x100] -> 0x1c77d mov [esi+0xf],eax   ; scale16

but +0x4f1a is ALSO the zoom handler's UPPER CLAMP (0x1ceeb fcomp / 0x1cef6 mov
/ 0x1cefc mov [ebx+0x4f16]), and MEASURED OVER 20/20 READABLE SAVES (41..60.sav,
tSYSVIEWBANK-1-corrected window block, base = 4*i):

    +0x4e6e focal / LOWER clamp = 726.295227     (20/20)
    +0x4f16 LIVE ZOOM            = 7051.628906   (20/20, ONE distinct value)
    +0x4f1a NUMERATOR/UPPER      = 7300.080566   (20/20)
    +0x4f26 R seed (int)         = 35            (20/20)  <- NOT 0
    +0x4f2a R                    = 4446.740234   (20/20)
    num/live = 1.035233  !=  1.0

So the sprite numerator is a PER-SESSION CONSTANT and the live zoom is 3.40 %
BELOW it. The two are equal at window init: 0x1cba0 (window init) computes one
value and stores it to BOTH words with an fst/fstp pair —

    0x1cc0a fst  DWORD [edx+0x4f16]
    0x1cc10 fstp DWORD [edx+0x4f1a]

— and the pump (0x1ce68) only ever moves +0x4f16, clamping it to +0x4f1a. So
+0x4f1a = the zoom the window OPENED with, and the saved games are 3.4 % zoomed
IN from their opening value. Consequence for the port's sprite law: the numerator
is constant, so scale16 = 16384*7300.0806/depth, and depth for a plane item is
czm = zoom*(1 + sin*0.125) = 1.0395284*zoom (F2 below), i.e.

    scale = 16384*7300.0806/(1.0395284*zoom)/65536 = 0.24900 * zs   (zs = 7051.6289/zoom)

The port's law is `0.25 * zs` clamped at 2.0 (sysview.h sysFieldSpriteScale), so
it is RIGHT to 0.4 % (0.2490 vs 0.25) and the 2.0 ceiling is right (0x1c755).
At the vendor's max zoom-IN (zs 9.709) the law would want 2.42 and the 2.0
ceiling binds — exactly as the port already clamps. NO CHANGE NEEDED here; the
0.4 % is recorded as a residue, not a defect. What F1 kills is the idea that
sprites are the reason the field leaves the screen: they scale ∝ zs, bounded.

## F2 (DERIVED FROM CITED CONSTANTS + ARITHMETIC CHECK) — THE VENDOR'S PROJECTED
## FIELD GEOMETRY IS ZOOM-INVARIANT. Zoom does NOT move the plane, the grid, or
## the disc silhouette on screen. It changes (a) the sprite scale, (b) the grid
## LINE COUNT, and (c) how world-fixed items foreshorten.
Three cited facts compose:
  (i)  PLANE HEIGHT rides the zoom: `fld [ecx+0x4f16]; fmul ds:0x83056 (0.125);
       fadd [ecx+0x1d22]` (0x1c780..0x1c78c, and the grid drawer's own copy at
       0x1e068..0x1e074) -> plane y = 0.125*zoom + origin (origin triple
       [win+0x1d1e/22/26] = 0 in every banked save).
  (ii) GRID RADIUS rides the zoom too, and FOCAL-4a's "one-point ratio" is now
       CLOSED ANALYTICALLY. 0x1cda0..0x1cddf:
         fild [eax+0x4f26]        ; seed = 35 (MEASURED 20/20; init 0x1cbb5
                                   ; `mov DWORD [eax+0x4f26],0x23` = 35 — the
                                   ; earlier note "0.0 in every save" was WRONG)
         * ds:0x8843c (0.017453292 deg2rad) * ds:0x4c9 (0.5)
         -> call 0x77567          ; the TRIG fn
         fstp [edx+0x4f2a]        ; R = trig(35*0.5 deg)
         fld [edx+0x4f16] ; * R ; * ds:0x4cd (2.0) ; fstp [edx+0x4f2a]
                                  ; R = 2*zoom*trig(17.5 deg)
       Measured R/zoom = 0.630598 (20/20). tan(17.5 deg) = 0.3152987, and
       2*0.3152987 = 0.6305974 — matches to 6 decimals, so **0x77567 is tan**
       (cos(17.5) = 0.953714 -> 1.907428, refuted by the measurement) and
           R = 2 * zoom * tan(17.5 deg).
       The field disc is therefore a fixed ANGULAR radius of 17.5 deg at the
       camera, i.e. its PROJECTED size cannot depend on zoom. FOCAL-4a
       ("composes from [win+0x4f26] which is 0.0 in every save, so the ratio is
       a one-point measurement and the dial's R-update path is UNMEASURED") is
       superseded: the seed is 35, the fn is tan, and R/zoom is a derived
       constant, not an empirical ratio.
  (iii) ZOOM IS ADDITIVE DEPTH in the 0x53374 projector (cited sysview.h
       FOCAL-4 block): czm = sin*y + cos*z + zoom with sin=1/sqrt10,
       cos=3/sqrt10, f = 726.2952271, principal point (236,239).
Compose (i)+(iii) for a point ON the plane (z=0):
    cym = 0.9486833*0.125*zoom + 0.0000665 ; czm = 1.0395284*zoom
    sy  = 239 + f*cym/czm -> zoom cancels -> 321.86 at EVERY zoom.
And with (ii) the disc rim too (rim at z = +-R/2 = +-0.3152987*zoom):
    near rim row 453.13, far rim row 249.24, half-width 220.29 px — IDENTICAL
    at zs = 0.966, 1.0, 1.25, 2.0, 4.0 and 9.709 (the whole measured band;
    arithmetic in scripts/tSYSZOOM_geom_invariance.py).
The port instead uses y = H + zs*B/(DC+Y) (fit gauge H=-4.50 B=15831.7
DC=48.60), which multiplies the row offset by zs: far rim 252.5 at zs 1.0 ->
489.6 at zs 1.111 -> 2490.8 at zs 9.709. THAT is the defect F6 measured.
Note the two gauges AGREE at zs=1 by construction (the fit reproduces the t338
ladder 27/27 and the record-camera law reproduces it 27/27 too, FOCAL-4 F5) —
they diverge only in the ZOOM DEPENDENCE, which is exactly what this task is.

## F3 — WHAT THE VENDOR'S ZOOM DOES DO (so the port fix must keep it)
Rewriting the vendor map in NORMALISED world coordinates u = z_world/zoom:
    sy = 239 + f*(0.1185854 + 0.0000665/zoom - 0.3162278*u)/(1.0395284 + 0.9486833*u)
    sx = 236 + f*(x/zoom)/(1.0395284 + 0.9486833*u)
so the screen map of normalised space is zoom-FREE (bar the 6.65e-5/zoom term).
Consequences, all arithmetic from the cited constants:
  * The plane, the disc silhouette and the grid EXTENT are fixed on screen.
  * Grid LINE COUNT moves: N = round(R*0.03125)+2 with R = 0.630597*zoom, so
    zooming IN (zoom smaller) draws FEWER lines (each cell is bigger on screen
    = magnification), and MINORS appear once R < 960 i.e. zs > 4.632 (already
    ported in fieldGridLines, and it already divides R by zs — that half was
    right).
  * Sprite scale ∝ zs, ceiling 2.0 (F1).
  * A WORLD-FIXED point (game data that does not scale with zoom) does move:
    its u grows ∝ zs, its row runs toward the plane's VANISHING row
    239 - f*tan(tilt) = 239 - 242.10 = **-3.10** and its x-spread SATURATES at
    f*x/(cos*z_world) rather than running to infinity. The port's law has no
    saturation: (y-H) grows without bound. Whether the vendor's system-view
    ITEMS are world-fixed or scale with the field is F4.

## F4 (MEASURED, 20/20 saves + zero-parameter fit) — THE VENDOR AFFINE, APPLIED
## TO WORLD-UNIT COORDINATES, REPRODUCES THE PINNED 27-ROW LADDER EXACTLY AND
## IS THE LAW THE PORT MUST USE. THE FIT GAUGE IS A zs=1-ONLY APPROXIMATION.
The grid lattice is a FIXED-SPACING world lattice (step -32.0 world units per
line, ds:0x65a @0x1e365; MAJORS every 5th line = 160 world units) centred HALF
A CELL (+16 world units) off the camera axis on BOTH axes (the seed 2256 =
16 + 160*14 feeds both families, 0x1dfa3..0x1e034; tSYS2FOCAL-3 F4 already
identified that half-cell as "the measured column-238 anchor"). Feed those
world coordinates through the BatModeWnd record's OWN affine + pinhole
(cited sysview.h FOCAL-4 block: f=726.2952271, sin=1/sqrt10, cos=3/sqrt10,
t=0.0000665, principal point (236,239), plane y = 0.125*zoom) with
    Zw = 160*Y + 16 , Xw = 160*X + 16 , Yw = 0.125*zoom - 160*z
    czm = sin*Yw + cos*Zw + zoom ; cym = cos*Yw - sin*Zw + t
    sx = floor(f*Xw/czm + 0.5) + 236 ; sy = floor(f*cym/czm + 0.5) + 239
and the 27 measured t338 ladder rows (253,257,...,440) come out
**27/27 EXACT under the vendor's own floor(+0.5)**, rms 0.306 px, max 0.485.
The port's fit gauge (H=-4.50 B=15831.7 DC=48.60) reaches rms 0.857 / max 1.55
on the same rows, so the affine is not merely an alternative — it is the
better fit AND it has no fitted parameters at all.
CONSEQUENCES, all arithmetic from cited constants (scripts/tSYSZOOM_geom_invariance.py):
  * PLANE ORIGIN ROW 321.86 AND THE SUN ROW ARE ZOOM-INVARIANT (zoom cancels in
    cym/czm when Yw ∝ zoom): 321.9 at zs 0.966/1.0/1.25/2/4/9.709. The sun sits
    at the WORLD ORIGIN (measured: sun core centroid row 237.4 == the origin's
    239.0 to within the 37-px core's centroid noise; the plane is 0.125*zoom
    BELOW the origin, which is where the port's fictional "lift 5.4 cells" was
    fitting from). => THE SUN IS THE FOCAL POINT AT EVERY ZOOM — this is exactly
    user note System-2 "zoom-in focal point = THE sun", derived, not tuned.
  * THE GRID RING IS A FIXED-ANGLE VIEW RING: R = 2*zoom*tan(17.5 deg)
    (0x1cda0, F1 above) so its screen half-width f*tan(17.5) = 229.0 px and its
    rim rows 249.24/453.13 are the SAME at every zoom (measured blue extents
    249..253 / 452..453 — agrees). Zooming changes the grid's LINE COUNT
    (N = round(R*0.03125)+2) and the world extent it covers, not its size.
  * CONTENT MAGNIFIES ABOUT THE SUN: a world-fixed point at 160*Y units moves
    away from the sun's column as zoom shrinks, and its row runs toward the
    plane's vanishing row 239 - f*tan(atan(1/3)) = **-3.10** (NOT the port's
    H = -4.50 pivot, which sits ABOVE the window top y=7 and is what throws the
    whole body pass out of the clip rect).
  * ITEM WORLD COORDINATES ARE NOT ZOOM-SCALED: the item triple is read from a
    table (0x1c396..0x1c3be: [item+0x31]>>24 * 12 indexing a table at
    [esp+0x128]), affine-rotated by 0x53324, then the camera position
    [esp+0x144] is subtracted (0x1c43d..0x1c468) — no zoom factor anywhere in
    that path. Only the PLANE (0x1c780, 0x1e068) and the GRID RADIUS (0x1cda0)
    scale with the zoom scalar. So items spread relative to the ring as you
    zoom in, which is what a magnification of a fixed world must do.
  * SPRITE SCALE (F1) is unchanged in form: 16384*[win+0x4f1a]/czm with
    [win+0x4f1a] = 7300.080566 MEASURED (20/20), ceiling 131072.0 = 2.0
    (0x1c755). For a plane-depth item czm = 1.0395284*zoom, so the unit scale
    at the record zoom is 16384*7300.080566/(65536*1.0395284*7051.628906) =
    **0.248967** — the port's 0.25 (tSYS2PLANETART F11/F12 blob fit 0.24-0.25)
    is 0.4 % high; the 2.0 ceiling binds at zs >= 8.033.

## F5 (MEASURED, disasm 0x1c404 + three independent captures on the sun) —
## FIELD ITEMS ARE PROJECTED AT THE CAMERA HEIGHT, NOT FLOATING ON FIT-LIFT.
The item triple path (0x1c396 table read -> 0x53324 rotate -> 0x1c404)
OVERWRITES the rotated y with the window origin:
    0x1c404 mov eax,[ecx+0x1d22]   ; window y-origin = 0 in every banked save
    0x1c40a mov [esp+0xe0],eax     ; item.y := 0  (x/z keep the table values)
then 0x1c43d..0x1c468 subtracts the camera triple [win+0x1d1e/22/26]=(0,0,0).
So item y = 0 = CAMERA HEIGHT, while the GRID PLANE sits at y = 0.125*zoom
below it (0x1c780/0x1e068, F2). Consequences, all checked against t338:
  * The sun at world (0,0): row = 239 + f*(c*0 - s*0 + t)/zoom -> 239.0 AT
    EVERY ZOOM (the +t term is 0.0000665*f/zoom = 0.07 px). MEASURED sun core
    centroid 237.4 (t338 F8, a 12-px core sprite -> centroid-vs-centre noise).
    THE SUN IS PINNED TO THE PRINCIPAL ROW AT EVERY ZOOM = user note System-2
    "zoom-in focal point = THE SUN", DERIVED not tuned.
  * Stalk length: sun core 239 -> plane foot 321.86 = 83 px, minus the sprite
    bottom overlap ~14 px = ~69 px stalk. MEASURED t338 F1/F8: 69 px (248..322)
    EXACT, and the vendor's general stalk band 40..110 px (tSYS2SUN F1) is
    reproduced by planets at camera height (port's old lift-2.5 model gives a
    21-px stalk, OUTSIDE the measured band).
  * The port's kSunLiftCells=5.4 was a FIT ARTIFACT of the camera height at
    zs=1: 0.125*7051.6289/160 = 5.509 cells. The lift is not a constant in
    cells; it is the camera height, which scales WITH zoom.
PORT MAPPING (the re-gauge): world unit = 160 port cells-of-grid (the grid
major step, ds:0x65a, and the FOCAL-3 F4 half-cell anchor 16); plane y =
0.125*zoom; body y = 0 (camera height); zoom = kSysZoomDistanceRecord/zs.
Item screen row at rest: a planet 3 cells deep lands (282,224) with an 78-px
dropline (inside the vendor's measured 40..110 band); at zs 9.709 (the clamp
ceiling) the sun row STAYS 239.0 and the plane row stays 321.86 — the field
cannot empty the way the fit gauge emptied it (F6 of _wip_tSYSARTFLICKER).
SEAM (named, not hidden): bit-4 coverage per item kind is unmeasured (0x1c37d
tests item+0x33 bit 0x10 and only that arm runs 0x1c404); the sun's y=0 is
corroborated by THREE captures (core row, stalk length, System-2 focal ask),
planets inherit it by the same arm.

## F6 (MEASURED, verification arithmetic in scripts/tSYSZOOM_geom_invariance.py)
## THE VENDOR AFFINE REPRODUCES EVERY PINNED REST-CAMERA WITNESS WITH ZERO
## FREE PARAMETERS, SO THE FIT GAUGE IS RETIRED AND THE AFFINE IS PORTED.
Verified before editing (all with the cited constants only — f 726.2952271,
sin/cos 1/sqrt10 / 3/sqrt10, affine t 0.0000665, principal point (236,239),
plane y = 0.125*zoom, world unit = the grid major step 160, lattice anchor
+16 on BOTH axes, R = 2*zoom*tan(17.5 deg)):
  * the 27-row t338 ladder: 27/27 EXACT under floor(+0.5), rms 0.000 (the fit
    gauge gets the same 27 rows only after fitting H/B/DC, and its raw rows
    differ by up to 1.55 px before rounding);
  * plane centre row 321.86 (measured 322), sun core row 239.0 at EVERY zoom
    (measured core centroid 237.4 — sprite-centroid vs anchor, seam named);
  * sun stalk: sun row 239 -> plane foot 321.86 minus the ~14 px the sun
    sprite overpaints = ~69 px of visible pal144 stalk (t338 F1/F8 measured
    69 px at x236 y248..322 EXACT; the old lift-2.5 planet model gave a 21-px
    stalk, outside the vendor's measured 40..110 band);
  * fan spacing per cell at rows 300/346/435 = 14.79/17.03/21.37 px vs
    measured 14.70/17.11/21.25 (+-0.15 px, as good as the fit gauge's 0.05);
  * grid-ring chord/rim: rim rows 249.24/453.13 vs measured blue extents
    249..253/452..453; widest chord 230 px at row 351 vs the PAINTED DISC
    221 at 346 — the painted disc ellipse sits 1-13 px INSIDE the grid ring
    (tSYSSCR2 F1 measured the disc ART; the ring is the measured circle).
    fieldChord is re-pinned to the RING law; the disc-art deltas are named.
  * port anchors under the new law at zs=1: plane centre (238,322) pin
    (238,322)+-1 EXACT; sun (238,239) vs pin 237+-2 PASS; planet-0 witness
    (286,284) vs pin (287,284)+-1 PASS.
ZOOM BEHAVIOUR (the defect fix): plane centre row 321.9 -> 315.5 across the
whole clamped band (zs 0.966..9.709) vs the fit gauge's 321 -> 3158 (the run
that emptied the field); the sun row is 239.0 at EVERY zs (System-2 "zoom-in
focal point = THE SUN", derived); the sun stalk is never off-window, so the
System-1 census (stalk px > 0 at s2/s3) passes by law, not by clamping.
Far planets LEAVE the frame at deep zoom-in — vendor-faithful: the visible
ring is R/2 = 0.3153*zoom world units = 13.9 cells at zs 1 but only 1.43 cells
at zs 9.709, so a 3-cell planet is genuinely outside the vendor's own zoomed-in
world. The sun, at the world origin, is always on screen.

## F7 DESIGN DECISION (the one seam F5 left open, resolved by witness)
Body height law, three vendor arms:
  (a) PLANE: y = 0.125*zoom (0x1c780, 0x1e068 — MEASURED, both writers).
  (b) bit-0x10 items: y FORCED 0 = camera height (0x1c404 `mov eax,[ecx+1d22]`
      /`mov [esp+0xe0],eax`); the SUN is the corroborated member (core row
      237.4 ~ camera-height row 239.0+-1.6 sprite centroid, 69 px stalk).
  (c) lane stubs / model-table items: world triple straight from data
      (0x1c607 lane arm reads lane+8/c/10; 0x1c396 model arm indexes a 12-byte
      table by [item+0x31]>>24) — FIXED world y, no zoom term.
PORT MAPPING: fieldProject(X, Y, z) keeps z = cells above the plane AT THE
RECORD ZOOM (1 cell = 160 world units, fixed) = law (c), which is what lane
stubs and planets need. The SUN moves to its own helper sysSunPoint(fc) =
fieldProject(0, 0, kSysCameraHeightCells/zs) with kSysCameraHeightCells =
0.125*7051.628906/160 = 5.509085 — the camera height in cells AT THE RECORD
zoom, divided by zs because camera height is 0.125*zoom WORLD units. kSunLift
Cells 5.4 (the t338 fit of the camera height at zs=1) is superseded by 5.509
(the measured constant); the sun row moves 237 -> 239, inside the existing
pin tolerance, and the 1.6 px anchor-vs-centroid gap is named as a seam.
Planets keep kBodyLiftCells = 2.5 fixed cells (law (c); the tSYSSCR1 witness
(287,284) pins it at zs=1, where both laws agree — the laws differ only under
zoom, where no witness exists; (c) chosen because the two DATA arms are
zoom-free and the planet witness row 284 is 45 px below the camera-height row
239, so planets are NOT (b)).

F7 SUPERSEDED FOR PLANETS (2026-12-23, tQ11-BODYLIFT, docs/re/
_wip_tQ11BODYLIFT.md W1 — MEASURED, not re-argued). The last paragraph above is
WRONG and the constant it pinned is DELETED from sysview.h. The three kind-1
(planet) items in the banked tP9SHIPGONE W3 paint dump draw at rows
216/258/234; projecting their OWN record triples (rec+0x00 x, rec+0x08 z) at
the CAMERA HEIGHT gives 215/258/234 (<=1 px, and the item DEPTH word is exact
on all three: 8012.57/6726.38/7398.75, which is what makes the row a real
discriminator rather than a mis-read record); the 2.5-cell lift gives
257/307/279 — 41..49 px off. So planets are law (b) members, exactly like the
sun, and kBodyLiftCells is gone (port: systemOrbits uses sysSunHeightCells).
WHY F7 went wrong, stated so the mistake is not repeated:
  (i) WRONG COMPARAND. "Row 284 is 45 px below the camera-height row 239" is
      not a height measurement. Row 239 is the camera-height row ONLY for a
      body at the world origin — that is F5's own sun result ("the sun at
      world (0,0): row = 239 at every zoom"). Any body at nonzero radius moves
      off 239 by the depth term alone: Atropos I draws at 216, 23 px ABOVE 239.
      Comparing a depth offset against the origin row reads as a height.
  (ii) THE WITNESS WAS THE PORT'S OWN NUMBER. (287,284) is not a vendor row.
      Its only occurrences are rewrite/tests/test_sysfield_tsysscr2.cpp:99-103
      ("(284,285), where the RETIRED FIT GAUGE put (287,284)") and
      _wip_tSYSSCR2.md:225 ("updated dot-0 click (287,284)") — a hitOrbitDot
      CLICK coordinate derived from the port's projection under the fit gauge
      that t631-SYSZOOM itself retired. No vendor row was ever compared to 239.
STILL STANDING from F7: arms (a) and (c) and the SUN's law-(b) assignment are
unaffected — lane stubs really do read zoom-free world triples (0x1c607), and
the sun's camera-height evidence (core row, 69 px stalk, System-2 focal ask)
is independent. The correction is confined to the PLANET claim and the
constant it produced. Reproduce: scripts/tQ11BODYLIFT_rows.py; pinned by
rewrite/tests/test_planetlayout_tq11planetpos.cpp P6 (both the camera-height
rows AND a >25 px minimum miss for the 2.5-cell lift, so it cannot be quietly
restored).

## F8 (MEASURED 2026-12-17, VERIFY witness — scripts/tSYSARTFLICKER_repro.sh
## re-run on the RE-GAUGED build, distinct-colour census over the field
## interior x10..460 y20..460):
  s0_default     distinct=121 nonblack=15995  sun-stalk (97,36,24)=391
  s1_zoomout12   distinct=120 nonblack=16459  stalk=390
  s2_zoomin18    distinct= 79 nonblack=10429  stalk=387   <-- WAS 0 pre-fix
  s3_zoomin43    distinct= 79 nonblack= 8845  stalk=387   <-- WAS 0 pre-fix
  s4_recenter    distinct=121 nonblack=15995  stalk=391   (byte-equal to s0)
The System-1 symptom (art empties at deep zoom-IN inside the vendor band) is
CURED: the sun stands at the world origin so it projects at the principal
point (236,239) at EVERY zoom in the clamped band — stalk/sun px > 0 at 18
and 43 zoom-in pumps satisfies the assignment's VERIFY. Far planets leaving
the frame at deep zoom is vendor-faithful (visible ring R/2 = 0.3153*zoom
world units shrinks with zoom, F6); the census drop 121->79 distinct is the
ring + fan spreading out, not art loss.
The repro script's PIL census silently no-oped under system python3 (no PIL;
the ImportError fallback never fired because the exec line ran under the
broken interpreter) — fixed to use /home/hrethric/tools/revenv/bin/python.
