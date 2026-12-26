# tP10-SUNSIZE — THE FIELD SUN'S SIZE LAW (working log)

Assignment (STATE.md NEXT tP10-SUNSIZE, 2026-12-25): the port draws a 12-px glow
where "the vendor's measured sun bbox is 195x50" (quoted from
_wip_tSYSSCR2 F8 / _wip_tP10LANEFRAME F4). Work the size law from the vendor
draw path.

## F1 (MEASURED 2026-12-25, scripts/tP10SUNSIZE_probe1.py v3) — THE 195x50
## PREMISE IS A SCATTERED-FAMILY BBOX, NOT THE SUN'S EXTENT. THE FIELD SUN IS
## AN 18x19 PX ROUND DISC.
The cited bbox came from scripts/tSYSSCR2_field_measure.py's `is_orange` RGB
predicate (r>120 and 40<g<200 and b<110 and r>g+30) applied to the WHOLE field
window, bbox over all matches. Re-measuring with the PALETTE-EXACT index map
(the t338 PNG is RGB with 203 unique colours, ALL 203 present in game.pal under
(v<<2)|(v>>4) — verified 0/203 missing this iteration, corroborating
tSYS2LANES2-witness5's L1-distance-0 proof) and 8-connected components over the
warm families {15,16,17,79..87,113..119,228..233}:
  comp 8  n=251  bbox x227..244 y229..247  w=18 h=19  centroid (235.3, 238.2)
          = THE SUN (matches tSYSSCR-2 F8's white-core centroid (234.0,237.4))
  comp 6  n=22   bbox x167..185 y215..232  w=19 h=18  = a WARM PLANET at x~175
  comp 7  n=16   bbox x346..350 y227..231  w=5  h=5   = another warm body x~348
  comps 2..5,9  = 1-2 px specks (planet mottle)
So the 195x50 (x154..349 y197..247) figure is the bbox of the sun PLUS two
neighbouring warm planets plus speckle. THE SUN'S MEASURED FIELD EXTENT IS
18x19 PX, ROUND (probe2 row extents: 2,6,11,12,15,18,17,17,17,16,18,16,17,17,
15,13,13,7,5 px per row y229..247 — a disc, widest at mid-height, symmetric).
CONSEQUENCE: the seam premise "the port draws 12 px where the vendor draws 195"
is FALSE. The port's `filledCircle(r=12)` glow spans 25 px — the port is
TOO BIG, not too small, and it is a flat three-ring circle rather than the
star's art record. The user-visible complaint (playtest-10: "Sun isn't drawn
right — it looks like sun art superimposed over red link art") is a SHAPE/ART
defect, not a scale-only defect.

## F2 (MEASURED) — THE SUN'S WARM DISC IS 18x19 WITH A ~7x6 WHITE CORE.
probe2 ASCII mask (warm families; '#' = core families 15/16/17/79/80/81):
  core run rows 235..240, x233..239 (7x6); full warm disc 18x19 (x227..244,
  y229..247). The sun's pal144 stalk (tSYS2-SUN F6: x236 y248..322) starts at
  y248 = one row below the disc's bottom row 247 — the disc overpaints the
  stalk top exactly as tSYS2-SUN F6 measured.
Index census of the disc (probe2): 232 x40, 231 x32, 233 x24, 17 x21, 117 x20,
80 x18, 119 x17, 15 x16, 84 x14, 83 x14, 118 x13, 230 x13, 82 x12, 81 x11,
229 x9, 85 x9, 16 x7, 116 x6, 228 x6, 79 x6, 114 x5, 86 x4, 115 x3, 87 x2,
113 x1 — a multi-family dither, i.e. a SPRITE with subsample-phase dither
(the tSYSSCR7 F17 dither mechanism), not a procedural ramp.

## F3 (MEASURED 2026-12-25, probe3/probe4/probe5/probe6/probe7) — THE FIELD
## SUN'S INDEX PROVENANCE IS suns.shp RECORD 12, BUT ITS FILL DENSITY IS NOT A
## 0.25-SCALE SUBSAMPLE OF THAT RECORD. TWO CANDIDATE DRAW PATHS REMAIN.
- suns.shp DIMS LAW re-verified (probe5, golden walkRows + tA1 bbox-diff): ALL
  13 records' streams END EXACTLY at their directory span end (slack 0) using
  the bbox-diff dims (k12 76x77 at L,T=-38,-39; k1 130x127; k9 93x94). The
  150x150 canvas walk OVER-READS into the next record (slack -1946 for k1) —
  t427 F6's "row-walk consumes the span at H=150" is the WRONG dims for this
  lib; the tA1 bbox-diff law is the one that closes the spans. (Record table
  starts[0]=0x10+tsz, tsz=112=8*(13+1).)
- INDEX PROVENANCE (tSYS2LANES2 law: a blit's indices are a subset of its
  source record's). Measured field-sun warm index set (probe7):
  {15,79,81,82,83,84,85,86,87,113,114,115,116,117,118,119,228,229,230,231,232,233}.
  suns.shp warm sets: k12 = EXACTLY that set (superset, 22 families); k1 lacks
  232 (has 228..231 + 113..119 + 79..87 + 15); k9 lacks 113..116; k2 lacks
  15/228..232; k3/k4/k5/k6/k7/k10 lack most of the set. => k12 is the ONLY
  record whose index set covers the measured sun (k1 is a near-miss: the
  measured 232 count is the disc's LARGEST single family, 40 px). k12 is also
  the t338 star's sun-type (Icarus, starstat type 12 — tSYS2-SUN F1), and
  tSYSSCR7 F16 measured [star+0] = the suns.shp record index (Vega=11, census
  0..12). PROVENANCE: the field sun's pixels come from suns.shp rec [star+0].
- BUT THE GEOMETRY DOES NOT FIT A 0.25 SUBSAMPLE (probe6): the measured disc is
  SOLID — 251 of 342 patch px (73%) are warm families, an 18x19 disc with a
  solid 7x6 white core (rows 235..240, x233..239). suns.shp k12 at scale 0.25
  (19x19, the cited field sprite scale 16384/65536) is a SPARSE dither: its
  centre 19x19 crop is mostly transparent, warm coverage ~20%. Best exact-index
  agreement over the whole sweep (k 0..12 x scale 0.152..0.519, dest origin
  free) is 145/251 = 58% at k12 s=0.504 — no scale reproduces the fill.
- MEANING: either (A) the sun's sprite is drawn at a scale whose DENSE core
  lands on the measured 18x19 (k12's dense rows are x0..20 of its 76-wide
  frame — a big scale with the LEFT edge anchored, not a centre crop), or
  (B) the sun's disc is a PROCEDURAL ramp disc (the measured radial profile
  white core -> amber -> deep-red rim = a dithered radial ramp) and the
  suns.shp provenance only supplies the palette families it was tuned to.
  NEXT PROBE: the renderer's disc arm 0x1a70a..0x1a796 (kind==1 gate,
  0x39a00 == -1, CALL 0x5efb8, radius scaled by the same float) — read
  0x5efb8's radius/ramp law and its kind gate; the measured sun has 22 palette
  families, which a single-colour 0x13+4*T18[owner] disc cannot produce, so
  0x5efb8 must take a RAMP or a sprite argument.

## F4 (MEASURED 2026-12-25, probe8/probe9/probe10) — NEITHER BLIT MODEL
## REPRODUCES THE FIELD DISC FROM A suns.shp RECORD AT ANY SCALE. The blit
## MODEL, not the record, is the open variable.
- probe8 (dest-iterated subsample, 16 phase offsets, k 0..12 x scale16
  14336..24576, dest origin free): BEST 6.3% exact-index agreement (k1
  s16=24576 cov 55%). The model CANNOT do better: dest-iterated subsampling
  reproduces at most the source's own opaque fraction (suns k12 = 1523/5852 =
  26% opaque), while the measured field disc is 251/342 = 73% warm over its
  bbox. So a dest-iterated model is refuted for THIS draw whatever the record.
- probe9 (wide 105x105 window around the sun, scales 1.0/0.5/0.375/0.25,
  dest-iterated): k12 best 14.1% at 0.25, 0.9% at 1.0 — same verdict.
- probe10 (SOURCE-iterated last-write-wins, the model tSYSSCR7 F17's inner-loop
  reading implies: iterate source px, dest += step-delta table, later writes
  overwrite): k12 @1/4 -> 149 opaque dest px, 16 exact-index agreements, 90
  warm-overlaps; k12 @1/3 -> 246 px, 138 warm overlaps. Best agreement 10.7%.
  Still far below the byte-identity standard tSYSSCR7 F15 achieved for the
  HEADER disc (4096/4096 source bytes verified at the fire esi).
- WHAT IS SETTLED by this iteration regardless of the blit model:
  (1) the 195x50 premise is a scattered-family bbox (F1) — the field sun is
      18x19 px with a 7x6 white core;
  (2) the field sun's INDEX SET is exactly suns.shp rec 12's warm set (F3), and
      rec 12 IS the t338 star's sun-type (Icarus = starstat type 12, and
      [star+0] = the suns.shp record index per tSYSSCR7 F16);
  (3) suns.shp rec 12's bbox-diff content is 76x77, and the field sprite scale
      law (0x1c5a3..0x1c77d, scale16 = round(16384*zoom/z), = 0.25 at the
      record camera) maps 76x77 -> 19x19, which MATCHES the measured 18x19
      bbox within a pixel. The GEOMETRY matches and the PIXELS do not.
- THEREFORE the open question is: what makes the drawn disc solid where the
  record is 26% opaque? Two candidates remain: (A) my blit model of 0x5d5a1 is
  wrong in a way that densifies (tSYSSCR7 F15 proved byte-identity for the
  HEADER blit, so the model must be validated against the header case FIRST —
  header = rec11 @ scale 0.2 at surface rect {474,7,632,37}, a proven
  ground-truth pair); (B) the field disc is NOT the shape blit but the
  renderer's DISC arm 0x1a70a..0x1a796 (kind==1 gate + 0x39a00==-1,
  CALL 0x5efb8 with colour 0x13+4*T18[owner] and radius = [item+0x17]*scale —
  a procedural disc whose radial ramp would explain the measured gradient and
  the solid fill). NEXT: validate the blit model on the header ground truth;
  then read 0x5efb8.

## F5 (MEASURED 2026-12-25, probe11 + probe12) — OFFLINE BLIT MODELLING IS NOT
## A TRUSTWORTHY INSTRUMENT FOR A SCALED shp DRAW: THE BYTE-VERIFIED GROUND
## TRUTH SCORES 26.4% UNDER MY MODEL. probe11 HAD A PHASE BUG, probe12 FIXED IT.
- probe11 BUG (recorded so nobody re-reads its 5.6% as a refutation): its
  dest-iterated sweep varied only the INTEGER dest origin. At scale s the source
  sample of dest pixel x is floor((x-ox)/s), so shifting ox by one dest pixel
  shifts the sample by exactly 1/s source pixels — at s=0.2 that is 5, i.e. the
  SAME sub-pixel phase mod 5. probe11 tested one phase.
- probe12 sweeps the sub-pixel phase (phi in [0,1) at 1/20 steps) and scores
  BOTH the header ground truth and the field sun:
    HEADER disc (t338 x481..497 y14..29; tSYSSCR7 F15/F16 PROVED by debugger
      fire that this is suns.shp rec [star+0] blitted by 0x5d5a1 at scale 0x3333
      = 0.2 with a raw index copy): BEST 26.4% exact-index agreement
      (rec k12 s=0.200, n=53 fg px, 14 agree).
    FIELD sun (t338 x227..244 y229..247): BEST 16.3% (rec k12 s=0.25, n=92).
  So a model that must reproduce a KNOWN-GOOD blit reaches only 26%: the
  residual is the blitter's sub-pixel step-delta lattice (tSYSSCR7 F17: dest
  advances by tables [ebx*4+0x8458]/[ebx*4+0x8b008] built from the fractional
  accumulators — a dither PHASE PATTERN, not a floor-sampling), which the
  static image cannot pin. CONSEQUENCE, BINDING FOR THIS SEAM: pixel-fit
  scores CANNOT refute a record+scale hypothesis here (this is the same
  failure class REFUTED-ROUTES tSYSSCR-4 warned about for ramp-map scoring:
  "49.7% best is NOT a sprite refutation"). The F4 negatives are void as
  refutations of record+scale; they stand only as "no offline model reproduces
  the pixels, including for a case we KNOW is a sprite blit".

## F6 (THE LAW THIS ITERATION CAN SUPPORT, and what it cannot)
SUPPORTED (two independent measured legs):
  (a) GEOMETRY: suns.shp rec 12 content bbox 76x77 (tA1 bbox-diff law, probe5
      span-exact for all 13 records) x the field sprite scale 0.25
      (scale16 = round(16384*zoom/z), 0x1c5a3..0x1c77d; = 0.25 at z == zoom,
      measured 13/13 on field ship items, _wip_tP9SHIPGONE1 S5i-2) = 19x19 px
      vs the MEASURED field sun 18x19 px (F1). Agreement to 1 px.
  (b) PROVENANCE: the field sun's index set (22 families, F3) is exactly
      suns.shp rec 12's warm set, and rec 12 IS this star's sun-type (Icarus =
      starstat type 12; [star+0] = the suns.shp record index, tSYSSCR7 F16).
      No other suns record's index set covers it (k1 misses 232, the disc's
      largest family; k9 misses 113..116; k2/k3/k4/k5/k6/k7/k10 miss most).
  (c) PRODUCER: the field star item is built with CLASS 1 = suns.shp and
      RECORD = star type (_wip_tSYS2PLANETART F4 "the sun gets art by the same
      law"; _wip_tSYS2LANES-F20 "CLASS 1 = suns.shp, RECORD = star type"), and
      renderer 0x1a4f8's shape arm 0x1a6d8 blits [item+7] at scale [item+0xf].
  => THE FIELD SUN IS A suns.shp SPRITE AT THE FIELD SPRITE SCALE. The port's
     three flat filled circles (r=12/6/2, 25 px across, ui.cpp drawSun) are
     wrong in BOTH size (25 vs 18-19 px) and substance (flat discs vs the
     star's art record). PORT: blit sunsLib[star sunType] at the projected sun
     point at sysFieldSpriteScale(zoom, sunDepth) = 0.25, stalk first.
NOT SUPPORTED (state it, do not paper over): the exact dither PHASE of the
vendor's blit, hence not pixel identity. The port will draw the right record at
the right size in the right place; its dither lattice is its own. If pixel
identity is ever required it needs a runtime witness of 0x5d5a1's step-delta
tables (a capture task, not an offline one), or reading the tables
[0x8458]/[0x8b008] out of a save's runtime image.

## F7 (SHIPPED 2026-12-26, tP10-SUNSIZE PORT) — THE FIELD SUN NOW DRAWS THE
## STAR'S suns.shp RECORD AT THE FIELD SPRITE SCALE; WITNESSED LIVE.
- PORT (rewrite/src/ui/ui.cpp drawSun): the three flat filledCircle glow rings
  (r 12/6/2 = 25 px across) are replaced by blitShapeScaleF(kLibs[7]=suns.shp,
  statusSunSelector(star.type), sun point, sysFieldSpriteScale(zs)) — the same
  record selector the HEADER disc uses (tSYSSCR7 F15/F16) and the same scale
  law the planet/ship field sprites use (0x1c5a3..0x1c77d). The flat glow
  remains ONLY as the no-lib fallback, resized to the MEASURED 18x19 disc
  (radius 9). Hover follows the drawn shape (sysHoverHit sunArt arg = the
  sprite bbox at scale, the same RECT arm 0x1a44c..0x1a4e3 the planets use;
  no suns.shp -> the r9 fallback disc box).
- WITNESS (scripts/tP10SUNSIZE_witness.sh + tP10SUNSIZE_measure2.py, seed 5
  --ui --resume, star Amoroso sun rec 8 = content 107x107 -> 26.8 px at 0.25):
  the port's sun neighbourhood now holds 50 DISTINCT colours (the fallback
  draws 3) — the sprite is drawing — and the warm component measures 23x23
  (the record's warm content is sparser than its bbox; the vendor's rec-12
  field disc measured 18x19 against a 76x77 content box, the same
  content-bbox-vs-warm-bbox relation). Suite 1140/0 with the new pin
  sysview_sunart_wiring_tp10sunsz + the updated tsys2sun stalk-order pin and
  the tsys2lanes4 call-tail pin.
- RESIDUALS (named, not invented away): (1) the vendor blitter's sub-pixel
  step-delta lattice is unrecovered (F5: even the byte-verified header case
  fits only 26.4% under any offline nearest/phase model), so the port's
  dither PHASE is its own — the SIZE/RECORD/PLACEMENT law is cited, pixel
  identity is not claimed; (2) the sun's per-item scale uses the port's
  zoom-scaled sysFieldSpriteScale(zs) like every other field body (z==zoom at
  the record camera, seam S9 in sysview.h); (3) the t338 capture is star
  Icarus (type 12); the witness star is Amoroso (rec 8) — the SIZE law was
  verified on Icarus's 18x19 disc, the port path on both.
