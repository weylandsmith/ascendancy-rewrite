# tQ11-PLANETPOS-PORT — W1 findings: THE STATE TASK'S PREMISE WAS A KIND
# MISLABEL; THE REAL PLANET LAW IS MEASURED HERE, CLEAN, 3/3.

Task: docs/STATE.md NEXT ACTION tQ11-PLANETPOS-PORT.

## W0 (MEASURED, offline, zero rig) — THE WITNESSES WERE LANES, NOT PLANETS.
The STATE task said "pin the projection against rec 0x258195 / rec 0x2589f6".
Those two stride-39 records (the 58-record table at file 0x2581d7 in save
46.sav, mirrored triples rec+0x08/+0x14) are the STAR-LANE records, not
planets:
  * the kind-3 item records at 0x258195/0x2589f6 carry rec+0 = pointer to the
    STAR record 0x255c85 ("Atropos" at +0x27) and rec+4 = pointer to the far
    star — exactly the tSYS2LANES law (lane+0 == current star -> use the
    +0x08 triple, 0x1c613/0x1c63c; already ported as systemLaneDrops).
  * kind-1 items in the SAME W3 dump are the PLANET items: rec 0x26d339/
    0x26d3b4/0x26d42f, stride 123, names "Atropos I/II/III" at rec+0x20
    (the r1_planet_layout.py stride-123 name table).
So NEBULA-3's "planet field law" F2-CLOSED the LANE stub law under a wrong
name; D44's planet field position was still open until this iteration.
(Do not re-derive the lane law — it is tSYS2LANES, verified again here:
the kind-3 witnesses reproduce through M*v + pinhole to <1.2 px.)

## W1 (MEASURED, strict-close grade) — THE PLANET FIELD-POSITION LAW.
WITNESS: work/r1/tP9SHIPGONE-20261222-145312 W3 paint dump
(MEM_W3_PAINT#0_ITEMS_000000_00FE18F0.BIN + WIN_*) + the capture's OWN save
directory work/r1/tP9SHIPGONE-20261222-145312/save/*.sav (NOT the live
playcap save/ — the campaign drifted between Dec 22 14:57 and today; the
capture-dir saves reproduce the W3 items exactly, the live ones do not).
Same-instant check: the capture saves' Atropos star record is byte-equal to
the W3 dump's star-table region except 2 unrelated bytes (visibility flags);
all 20 capture saves give IDENTICAL planet triples (positions are static
game data, not per-turn state).

THE LAW (3/3 witnesses, no free parameters; VERIFIED 2026-12-23 fresh-session
re-computation with the CORRECTED record triples — the first draft of this
section carried triples read at the WRONG offset (item dword pointer is a
LINEAR address; the save-file offset is linear + 0x88, so e.g. item->2544441
is file 2544577 = Atropos I; reading the linear value as a file offset lands
136 bytes early inside the PREVIOUS record. The first draft's predicted/
observed numbers were computed from the correct bytes; only the transcribed
triples below were wrong. Corrected here — do not re-derive):
  planet record (stride 123, name at +0x24) carries its FIELD POSITION as
  float x at rec+0x00 and float z at rec+0x08 (rec+0x04 = y is 0.0 for all
  three witnesses — planets sit ON the plane); project with the SAME view
  matrix + pinhole as everything else in the field. At the captured camera
  the 0x4e46 matrix is the pure-tilt basis (yaw 0), so the law reduces to:
    czm = D + cos(th)*z
    sx  = 229 + floor(f*x/czm + 0.5)
    sy  = 232 + floor(f*(t - sin(th)*z)/czm + 0.5)     depth = czm
  with f=726.2952270507812 (win+0x4e6e), D=7453.49169921875 (win+0x4f1a),
  sin(th)=0.31622776601683794, cos(th)=0.9486832980505138, t=6.65e-05,
  centres win+0x4f20>>16 / win+0x4f22>>16 = 229/232 (the +7/+7 to the port's
  236/239 is the line renderer's rect-origin add, tSYS2FOCAL-3 F2/F3).

  Predicted vs observed (W3 item words x WORD +0x27 / y WORD +0x29 / depth
  FLOAT +0x2f; records via item+1 dword + 0x88 file offset):
    Atropos I   rec+0=(322.92578125, 589.32373046875)   pred (258,215) d=8012.57  obs (258,216) d=8012.57
    Atropos II  rec+0=(649.0021362304688, -766.4403076171875) pred (299,258) d=6726.38 obs (299,258) d=6726.38
    Atropos III rec+0=(-1332.4356689453125, -57.70274353027344) pred (98,234) d=7398.75 obs (99,234) d=7398.75
  DEPTH EXACT to the printed digits on all three; screen error <=1 px
  (subpixel floor(+0.5) rounding at .5 boundaries).
  Radii 4.200 / 6.2769 / 8.3355 cells — INSIDE the rim (13.9 cells), NOT the
  port's invented 3+2*i ladder. The star (kind 0, rec 0x255c85) projects at
  (0,0,0) -> (229,232,7453.49) EXACTLY = the system origin (F3 of NEBULA-3
  stands).

## W2 (MEASURED) — THE CAPTURED CAMERA HAS NO YAW IN THE 0x4e46 BASIS.
win+0x4e46 at the W3 instant = identity-in-x rows [1,0,0 | 0,c,-s | 0,s,c]
(the pure tilt basis; win+0x4e86 holds its transpose). The planet triples
reproduce the observed screen positions with yaw=0 IN THIS BASIS. The
tP9SHIPGONE "32-degree camera yaw" (STATE commit 64c1a6e6) is therefore a
yaw applied to the CAMERA basis (or a yaw-pumped copy), not baked into the
planet records. PORT CONSEQUENCE: the port must rotate the planet world
(x,z) by its camera yaw EXACTLY as it already rotates lane stubs
(systemLaneDrops spins the layout) — the vendor rotates the MATRIX, and the
port's fieldProject has no matrix, so spin the input the same way the lane
law does. The yaw-hold/rate question stays the NEBULA-3 rig leg (unchanged).

## W3 — POPULATION LAW (what writes rec+0x00/+0x08): STILL UNKNOWN (D46
TRIGGER: UNKNOWN). Census of the stride-39 LANE table across 6 banked saves
(script scripts/tQ11PLANETPOS_census.py) shows lane radii 2022.8..2371.9
(mirrored pairs); the PLANET table (stride 123) radii in the Atropos system
are 660.7..1325.6 units (4.1..8.3 cells) with y=0. What generator writes
planet x/z at world-gen is NOT measured — the port must derive them from the
seed with a documented, bounded distribution and say so; the RENDER path is
the vendor law, the POPULATION path stays an open seam (do not invent a
rule and call it vendor).

## W4 (MEASURED) — THE VENDOR PLANET POPULATION LAW (50 systems, 145 planets,
capture-dir save 46.sav; stride-123 planet table, name at rec+0x24 — the
r1_planet_layout.py "+0x20" name offset is off by 4 for this table variant,
measured: name byte-offset = 0x24, record stride 123, 145 records):
  * r_i = hypot(x, z) is STRICTLY MONOTONE in orbit index in 50/50 systems.
  * first radius r1: 544..896 units (3.40..5.60 cells), mean 720.6.
  * consecutive radii DIFF: min 313.1 max 352.0 units (1.957..2.200 cells),
    mean 330.7 — a per-system constant step drawn from a NARROW band
    (uniform-diff expected std 11.2 vs measured 12.2 — consistent with one
    uniform step per system reused for all gaps; not separately drawn per
    gap: within-system gap spread <=1 unit where tested).
  * y = 0.0 for ALL 145 planets — planets lie exactly ON the field plane.
  * azimuth atan2(x,z) spans the full circle (-179.3..164.7 deg).
  * max observed r = 2216.4 = 13.85 cells (5-planet system: 5.6+4*2.0 cells).
PORT SYNTHESIS (seeded, NOT claimed as the vendor's generator — TRIGGER for
the real generator UNKNOWN): r1 uniform [544,896], step uniform [313,352]
per system, azimuth uniform [0,2pi) per planet, y=0. Draw via the splitmix64
(seed, star-slot, planet-index) pattern (the t399 star.z precedent) so the
engine rng_ trajectory and gate 3l byte-identity are untouched.

## W5 — WHAT THE PORT MUST CHANGE (and must NOT keep). VERIFIED PORT FORM.
The port's systemOrbits() golden-angle spiral (sysview.cpp:301-318,
kOrbitBase/kOrbitPitch/kGoldenAngle) is REFUTED as vendor law: the vendor's
planets are record data (rec+0x00 x, rec+0x08 z, y=0) projected through the
field camera. VERIFIED PORT FORM (fresh-session re-check, 3/3):
    d.base  = fieldProject(fc, x/160, z/160, sysSunHeightCells(fc.zs))
    d.depth = fieldDepth  (fc, x/160, z/160, sysSunHeightCells(fc.zs))
with (x,z) = the planet record's own floats / kFieldWorldPerCell. This
reproduces the W3 item words EXACTLY up to the known +7/+7 rect-origin
offset (item words are window-relative centres 229/232; the port's
fieldProject adds the screen centres 236/239 — tSYS2FOCAL-3 F2/F3):
pred = obs + (7,7) on ALL THREE witnesses, depth EXACT (8012.57/6726.38/
7398.75). WHY z = sysSunHeightCells: the vendor forces bit-0x10 items' world
Y to the CAMERA plane (0x1c404, [win+0x1d22]=0, tSYSZOOM F5), i.e. Yw=0,
which in the port's parameterisation (Yw = 0.125*zoom - z*160) is exactly
z = 0.125*zoom/160 = sysSunHeightCells(zs). So the sprite point is NOT the
plane point: the stalk (tSYSSCR-1 F13) hangs from the sprite at camera
height down to the plane point fieldProject(fc, x/160, z/160, 0). The port's
kBodyLiftCells=2.5 constant lift has no vendor support — replace it with
sysSunHeightCells(fc.zs) for the body point (it is zoom-scaled, 5.82 cells
at the record zoom, not 2.5). Yaw: the port rotates the LAYOUT (fc.yaw)
exactly as systemLaneDrops does — rotate (x,z) by fc.yaw BEFORE dividing by
160; at the captured camera yaw=0 so the witnesses pin the yaw=0 case only
(the yaw-hold/rate rig leg stays NEBULA-3's).


## W6 (MEASURED 2026-12-23, PORT ITERATION) — W4'S "UNIFORM STEP" POPULATION
## MODEL IS REFUTED: THE VENDOR RADIUS LADDER IS A DISCRETE 15-TEMPLATE SET.
W4 measured 50 systems / 145 planets from ONE save and inferred "first radius
uniform [544,896], per-system CONSTANT step uniform [313,352]". A 40-save /
2039-system / 5953-planet census (scripts/tQ11PLANETPOS_poolcensus.py; saves =
work/r1/r1sav-*/save/4{1,5}.sav + playcap/save-bank-*/4{1,5}.sav +
playcap/save/4{1,5,6}.sav + this capture's 46.sav; record base 0x26d0df,
name at +0x24, x=+0x00 z=+0x08, systems split on the roman "I") says the
opposite: THE LADDER IS DISCRETE AND REPEATED, not drawn from a band.
  * FIRST RADIUS IS ONE OF EXACTLY THREE VALUES: 544.0 / 672.0 / 896.0
    (385 / 1066 / 588 of 2039 systems = 19% / 52% / 29%). Not a band.
  * THE WHOLE LADDER IS ONE OF 15 TEMPLATES = 3 families x 5 lengths, each
    keyed by the system's PLANET COUNT n (the ladder is NOT a truncation of a
    longer one — family 544 runs 544,896 at n=2 but 544,889.1,1218.5 at n=3):
      base 544: n1 544
                n2 544, 896
                n3 544, 889.1, 1218.5
                n4 544, 896, 1216, 1568
                n5 544, 880.4, 1216.4, 1555.2, 1882.3
      base 672: n1 672
                n2 672, 992
                n3 672, 1004.3, 1333.7
                n4 672, 992, 1344, 1664
                n5 672, 1011.9, 1331.8, 1670.4, 1983.5
      base 896: n1 896
                n2 896, 1216
                n3 896, 1218.5, 1548
                n4 896, 1216, 1568, 1888
                n5 896, 1214.3, 1555.2, 1901.0, 2216.3
    MEASURED WEIGHTS (systems; n,family): n1 78/281/114, n2 99/184/154,
    n3 68/270/69, n4 66/158/108, n5 73/182/158 (544/672/896). Templates with
    count <= 3 (0.5% each, single-game) are float-twins or artefacts and are
    NOT part of the law: n3 "544,896,1882.3" x2, n4 four variants x2-3, n5
    "672,1004.3,1333.7,1216,1568" x2 (NON-MONOTONE — see the inversion note).
    The 896-family n5 pair (1901.0/2216.3 vs 1900.9/2216.4) is the SAME
    template at float precision, so the set is 15 templates not 19.
  * Per (family, index) the radius pool is DISJOINT AND ORDERED across the
    index (family 672: idx1 {992,1004.3,1011.9} < idx2 {1331.8,1333.7,1344} <
    idx3 {1664,1670.4} < idx4 {1983.5}), so ANY pick within a family's pool
    keeps W4's strictly-increasing-radius property.
  * MONOTONICITY HOLDS 2037/2039 systems; the 2 inversions are the rare
    non-monotone n5 sequence "672,1004.3,1333.7,1216,1568" (2 systems, 0.1%).
    W4's "50/50 strictly monotone" stands as a property, its CAUSE (constant
    step) does not.
  * MAX RADIUS 2216.4 units = 13.85 cells; projecting all 5953 census planets
    through the W1 camera law puts ZERO outside BatModeWnd (x 45..394,
    y 188..334 at the captured zoom; 34..402 / 185..342 at the port's zs=1).
    THE TEMPLATES ARE WHY THE VENDOR NEVER OVERFLOWS THE PANEL — an open
    uniform step (W4's model) can exceed 2216.4 and put a planet off-screen.
    THIS IS THE DECISIVE REASON THE PORT USES THE TEMPLATE TABLE.
  * AZIMUTH IS A SMALL PER-GAME POOL, NOT A UNIFORM DRAW (W4's "spans the
    full circle" is true of the union, false of any one game): 85 distinct
    azimuths over all 5953 planets, but only 21 in some single 151-planet
    games (range 21..41 across the 40 saves), and the modes are enormous —
    az 90.0 deg alone covers 1265 planets, -90.0 466, -10.518 358, 100.97 233,
    161.565 214 (= atan(1/3) tilt, i.e. axis/special directions). Within a
    SYSTEM the azimuths are DISTINCT (duplicate-azimuth systems: 4/2039), and
    the equiangular hypothesis az_i = az_0 + i*360/n is REFUTED (residual up
    to 177.9 deg over 5602 consecutive pairs; only 2494 are exactly 0 — and
    those are the n<=2 systems where the hypothesis is vacuous or 180-degenerate).
    THE POOL'S GENERATOR IS STILL TRIGGER: UNKNOWN (W3 stands). PORT CHOICE,
    NAMED AS A DEVIATION: the port draws azimuth UNIFORM [0,2pi) per planet
    from its own seeded stream. Choosing the continuous draw over sampling the
    measured 85-value pool is deliberate: the pool is a per-GAME subset whose
    generator is unknown, so sampling the global pool would reproduce a
    mixture that no single vendor game exhibits, and inventing a generator
    would be inventing the seam. What the port DOES take from the measurement
    is the radius law (exact templates) and the support (azimuth uniform over
    the full circle, which the census supports as a marginal).

## W7 (MEASURED 2026-12-23, SAME ITERATION — SUPERSEDES W6'S "POOL") — THE
## VENDOR PLANET LAYOUT IS A FIXED TEMPLATE TABLE, AND THE GAME PICKS ONE OF
## THREE GLOBAL COPIES OF IT. NOT RANDOM AT ALL.
W6 (above, written ~1h earlier this session) reported the azimuth as "a small
per-game POOL, generator unknown" and the radius ladder as 15 templates. A
cleaner census — scripts/tQ11PLANETPOS_poolcensus.py, now fixed (W6's numbers
came from a struct.unpack_from("<ff", rec, 0) bug: that reads +0x00/+0x04, and
+0x04 is the float's zero padding, so every azimuth collapsed to 0/180; the
fix reads +0x00 and +0x08 separately) — over 332 saves / 17390 systems /
50290 planets says something much sharper:

  * PER (family, planet-count) CELL THERE ARE EXACTLY THREE DISTINCT
    (radius, azimuth) SEQUENCES. Not a pool of 85 azimuths, not a
    distribution: THREE. Measured 100% coverage of every cell with no
    minority variant except float twins (e.g. 896-family n5 modal
    2216.383/-91.971 vs 2216.332/72.35 — same template, float noise).
  * THE THREE ARE A PER-GAME GLOBAL CHOICE. Within one game, EVERY system of
    a family uses the SAME one of the three. Across the 332 saves exactly
    THREE coherent signatures exist (the mixed signatures are directories
    holding saves of two games):
      SET A:  544 -> az0 0.0    672 -> az0 0.0     896 -> az0 0.0
      SET B:  544 -> az0 -16.1  672 -> az0 61.3    896 -> az0 -123.0
      SET C:  544 -> az0 81.2   672 -> az0 100.5   896 -> az0 -11.0
    Counts of the pure signatures: A x72, B x84, C x120 (of 332 saves; the
    rest are mixed-game directories).
  * THE RADIUS LADDER IS TIED TO THE FAMILY, NOT TO THE SET: the same 5 radii
    per (family, count) appear under all three sets (family 672 n=3 is
    672/1004.3/1333.7 in all three sets; only the AZIMUTHS differ). So the
    table decomposes: radii = f(family, count), azimuths = f(set, family,
    count).
  * MONOTONIC RADIUS: 17390/17390 systems (W6's "2 inversions" was the
    unpack bug, not vendor data).
  * FIRST RADIUS IS EXACTLY THREE VALUES: 544 / 672 / 896 in the ratio
    3148 : 8768 : 5474 = 18.1% : 50.4% : 31.5% of the 17390 systems.

CONSEQUENCE FOR THE PORT (this is why W7 matters more than W6): the port must
NOT draw azimuth uniformly (the synthesis W6 justified, and which this
session's code draft implemented, is REFUTED by W7 — a uniform draw produces
layouts no vendor game ever shows). The port carries the measured table
VERBATIM: 3 sets x 3 families x 5 counts = 45 templates of (radius, azimuth)
pairs, and picks the SET once per game from the seed. What stays UNKNOWN is
the vendor's SELECTOR (TRIGGER: UNKNOWN — which of the 3 sets a game gets,
and what makes a system 544 vs 672 vs 896): the port draws the set per game
and the family per system from its own seeded stream over the MEASURED
support, which is a named seam, not a vendor-law claim.

THE 45 TEMPLATES (radius,azimuth) degrees, modal member of each cell,
measured verbatim from the saves (float twins collapsed):
  SET A (az0 = 0.0 for every family)
    544: n1 [544,0]  n2 [544,0][896,180]  n3 [544,0][889.116,-120.256][1218.524,119.932]
         n4 [544,0][896,-90][1216,180][1568,90]
         n5 [544,0][880.436,-70.907][1216.421,-144.638][1555.213,143.366][1882.296,72.181]
    672: n1 [672,0]  n2 [672,0][992,180]  n3 [672,0][1004.311,-120.651][1333.675,120.256]
         n4 [672,0][992,-90][1344,180][1664,90]
         n5 [672,0][1011.929,-71.565][1331.754,-144.782][1670.449,143.569][1983.484,72.15]
    896: n1 [896,0]  n2 [896,0][1216,180] n3 [896,0][1218.524,-119.932][1547.953,119.745]
         n4 [896,0][1216,-90][1568,180][1888,90]
         n5 [896,0][1214.315,-71.565][1555.213,-143.366][1900.972,143.902][2216.332,72.35]
  SET B (az0: 544 -> -16.094, 672 -> 61.279, 896 -> -123.044)
    544: n1 [-16.094] n2 [-16.094,56.956] n3 [-16.094,19.698,-15.631]
         n4 [-16.094,146.956,30.44,-148.523]
         n5 [-16.094,-56.586,68.157,-128.801,97.567]   (radii as SET A 544)
    672: n1 [61.279] n2 [61.279,126.85] n3 [61.279,-49.743,-177.52]
         n4 [61.279,-143.15,-74.684,79.931]
         n5 [61.279,73.899,-90.717,147.377,-121.772]  (radii as SET A 672)
    896: n1 [-123.044] n2 [-123.044,30.44] n3 [-123.044,104.504,-171.904]
         n4 [-123.044,120.44,-58.523,123.903]
         n5 [-123.044,129.456,-55.534,-163.065,132.046] (radii as SET A 896)
  SET C (az0: 544 -> 81.15, 672 -> 100.518, 896 -> -10.97)
    544: n1 [81.15] n2 [81.15,169.03] n3 [81.15,144.7,74.265]
         n4 [81.15,-100.97,122.201,123.17]
         n5 [81.15,85.161,159.604,147.376,-73.892]    (radii as SET A 544)
    672: n1 [100.518] n2 [100.518,85.666] n3 [100.518,-107.461,-161.968]
         n4 [100.518,175.666,-64.874,-38.826]
         n5 [100.518,6.244,-74.076,26.776,48.014]     (radii as SET A 672)
    896: n1 [-10.97] n2 [-10.97,122.201] n3 [-10.97,-165.6,106.869]
         n4 [-10.97,-147.799,-146.83,-48.69]
         n5 [-10.97,-137.527,-139.357,21.792,-91.971] (radii as SET A 896)

### W7a — SET A IS REAL, AND SET A IS EQUIANGULAR (settles whether the table
### has filler). Measured per-save over the same 332 saves: a save whose
### systems are ALL set-A has 72 occurrences with 50/50 UNIQUE star names (the
### r1sav-20261005-* family) — set A is a genuine per-game layout set, not a
### zero-fill artefact of short/uninitialised records. Set membership by
### first-name vs duplicate-name occurrence: first {A 3966, B 6000, C 7000},
### duplicate {A 424, B 0, C 0} — sets B and C NEVER appear on a repeated star
### name, so the A-rows on duplicate names are a save-directory artefact, not
### a fourth set.
### SET A's azimuths ARE equiangular: n=2 gaps {180,180}, n=3 {120.26,119.93,
### 119.81}, n=4 {90,90,90,90}, n=5 {73.73,70.91,72.18,71.19,72.0} against
### 360/n = 180/120/90/72 — i.e. set A is the "even spacing" layout and sets
### B and C are the irregular ones (B n=5 gaps {40.02,67.51,184.99,2.59,64.89}).
### THE EQUIANGULAR HYPOTHESIS IS THEREFORE TRUE FOR ONE OF THREE SETS, which
### is exactly why W6's whole-population test of it "refuted" it: pooling the
### three sets smears 3 equiangular/irregular patterns into noise. Any
### statistical model of the layout (uniform azimuth, uniform step, golden
### angle) is the wrong MODEL CLASS; the vendor ships a table.

### W7b — THE SET IS A PER-GAME DRAW, INDEPENDENT OF THE GALAXY SEED.
The 60+ capture dirs under work/r1 that share ONE galaxy fingerprint (the same
50 star names with the same planet counts — the harness's fixed test seed) do
NOT share a layout set: work/r1/dbg-t299-leg-*, dbg-tSYSSCR*, t283-wp*,
t299-leg-*, tP9Q10-*, tP9M3-* all use SET C, while
work/r1/tP9SHIPGONE-{132004,133728,145312} use SET B, and the
r1sav-20261005-* dirs use SET A — same names, same counts, different layout
set, and within one capture dir the set NEVER changes across its 20 saves
(measured: tP9SHIPGONE-20261222-132004, 20 saves, set B in all 20, zero
mid-game changes). So: THE SET IS FIXED AT GAME CREATION AND IS NOT A
FUNCTION OF THE STAR-NAME/COUNT SEED. TRIGGER: UNKNOWN (which of the three a
given game gets, and from which draw). PORT CHOICE, NAMED AS A SEAM: the port
draws ONE set per game from its own seeded stream over the measured support
(A/B/C). Weights are NOT estimable from this corpus — the dirs are re-saves of
a handful of games, so per-DIR set counts (A x9 dirs, B x3, C x~90 of the
fingerprinted dirs) measure OUR capture habits, not the vendor's draw. The
port therefore draws the three sets UNIFORMLY (1/3 each) and says so; a later
iteration with fresh vendor games can re-weight.
### THE FAMILY (first radius 544/672/896) IS GALAXY-CORRELATED, NOT SET-
CORRELATED: within one game all three families appear, and the same family
carries the same radius ladder under all three sets (measured spread across
sets <= 0.058 units = 0.0004 field cells, i.e. float noise). Family mix over
511 fingerprint-distinct systems: n=1..5 -> 113/110/106/80/102.

## W8 — PORT LANDED (2026-12-23) + ONE UNRESOLVED TENSION TO CARRY FORWARD.
RESOLVED THE SAME DAY BY tQ11-BODYLIFT (see docs/re/_wip_tQ11BODYLIFT.md W1):
the body lift IS the camera height, F7's kBodyLiftCells = 2.5 is REFUTED and
DELETED from sysview.h. Kept below as written, with the resolution marked,
because the "do not let a later session read the code comment as settled"
warning is exactly the failure mode that produced the contradiction.
LANDED (rewrite/src, pinned by rewrite/tests/test_planetlayout_tq11planetpos.cpp,
5 pins, suite 1108/1108 green):
  * game/mapgen.h now carries the MEASURED TABLE verbatim:
    kPlanetFieldRadiiUnits[family][count][index] and
    kPlanetFieldAzimuthDeg[set][family][count][index], generated from the
    census (work/r1/tQ11_layout_table.json), with accessors
    planetFieldRadii()/planetFieldAzimuthDeg().
  * game/mapgen.cpp generate() fills Planet::fx/fz from the table. Only two
    random choices remain (layout SET per game, FAMILY per system), both
    splitmix64(seed, slot) so rng_ and gate 3l byte-identity are untouched.
  * ui/sysview.cpp systemOrbits() projects (fx/160, fz/160) through the field
    camera instead of the golden-angle spiral; orbitAngle/orbitRadius are now
    DEAD for planets (still pinned by test_sysview_t410 as the historical law;
    kGoldenAngle stays LIVE for ship placement, which has no position datum).
  * census script scripts/tQ11PLANETPOS_poolcensus.py is the reproducible
    measurement (it locates the record array by STRUCTURE, not a hardcoded
    base — see the W6 correction above about the struct.unpack offset bug).

UNRESOLVED TENSION (do NOT let a later session read the code comment as
settled): the BODY LIFT.
  * W5 (this task, fresh re-check) measured 3/3 W3 paint witnesses reproducing
    EXACTLY with the body at CAMERA HEIGHT, z = sysSunHeightCells(fc.zs):
    pred = obs + (7,7) and depth exact (8012.57 / 6726.38 / 7398.75).
  * tSYSZOOM F7 (docs/re/_wip_tSYSZOOM.md line ~254, older) reads the SAME
    address 0x1c404 and concludes the OPPOSITE for planets: "the planet witness
    row 284 sits 45 px BELOW the camera-height row 239, so planets are NOT
    bit-0x10 camera-height items", and pins kBodyLiftCells = 2.5 cells as law
    (c) FIXED-world-height.
  Both cannot be right. The port currently follows W5 (camera height), because
  W5 is the direct witness reproduction with the record triple. BUT the 45 px
  discrepancy F7 measured is unexplained by W5, and kBodyLiftCells is now
  UNREFERENCED by any src/ code path (grep: only its own definition and two
  comments) — a dead constant with a live claim attached. NEXT ACTION for this
  seam: re-measure the planet sprite row against the camera-height row in the
  tP9SHIPGONE W3/W4 paint dump and decide once, then either restore
  kBodyLiftCells as the planet lift (F7 right) or delete it and amend F7
  (W5 right). Do not leave both claims standing.

### W7c — SETS B AND C ARE NOT PHASE ROTATIONS OF SET A (checked before
### collapsing the table). Hypothesis tested: one layout per (family,count)
### rotated by a per-set phase, which would shrink the 45-entry table to 15
### entries + 2 phases. REFUTED: best single-phase fit of each set-B/C row to
### its set-A row leaves up to 177.3 deg of azimuth error (worst: family 896,
### 5 planets, phase -123.0 -> 177.3 deg off on one body). Set A alone is
### equiangular: az_i = -360/n*i holds to <=1.09 deg across all 9 set-A rows
### (n=1..5; n=3 worst 0.65 deg, n=4 exact). The radii ARE set-independent
### (max spread 0.058 units over 332 saves), so the table is 15 radius ladders
### + 45 azimuth fans, which is exactly what mapgen.h now carries.

### W7d — THE TABLE IS REPRODUCIBLE FROM THE COMMITTED CENSUS SCRIPT.
`scripts/tQ11PLANETPOS_poolcensus.py --cpp-table` now emits the C++ rows
(15 radius ladders keyed (family,count) + 45 azimuth fans keyed
(set,family,count), set A auto-labelled by the equiangular test <=2 deg).
VERIFIED against the committed kPlanetFieldRadiiUnits/kPlanetFieldAzimuthDeg in
rewrite/src/game/mapgen.h: 15/15 radius rows and 45/45 azimuth rows match, every
azimuth to <=1.1 deg and every radius to <=0.072 units (0.0005 field cells; the
delta is the script's 0.1-unit modal KEY rounding, the header holds the full
floats). So a future session can re-derive or extend the table without the
gitignored work/r1/tQ11_layout_table.json intermediate.
