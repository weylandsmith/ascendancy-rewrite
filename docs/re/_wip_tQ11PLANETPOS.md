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

