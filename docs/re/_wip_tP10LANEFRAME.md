# tP10-LANE-FRAME — the lane stub's HEIGHT AXIS (playtest-10 system items (a)+(c))

Ruling 2026-12-24 (docs/DECISIONS.md): (a) "Sun isn't drawn right - it looks
like sun art superimposed over red link art"; (c) "in the home system ... a
star lane right in the middle of the system (on the x and y axes), above the
sun. I'm pretty sure star lanes are supposed to be always more off to the
side". Screenshot scratchpad/t728-red-link-art-at-sun-position-...png:
pal114 (121,0,0 ~ RGB(106,0,0)) dropline px at x=227 y207..215 directly under
the sun disc, pal144 line through the sun column (measured from the PNG,
pixel census via PIL).

## F1 (MEASURED 2026-12-24, scripts/tP10LANE_stubframe.py on
## work/r1/dbg-t338-20261107-224027 slot 56.sav) — THE SYSTEM-VIEW HEIGHT AXIS
## IS THE STAR TRIPLE'S y, NOT ITS z. The lane stub direction is the 3D lane
## delta (cos(T, delta3d) == 1.0000000 on 58/58, |T| law 25/22|d|+2000 resid
## 0.0002 re-verified), so the stub's vertical fraction is |Ty|/|T| under the
## y-is-height reading:
  - stub hf_y = hypot(Tx,Tz)/|T| : min 0.322 median 0.909 max 1.000, ZERO of
    58 below 0.3  -> VENDOR STUBS NEVER COLLAPSE NEAR THE SUN AXIS.
  - stub hf_z = hypot(Tx,Ty)/|T| : min 0.110, 6/58 below 0.3 (Pulveran->Icarus
    hf_z 0.110 — that stub would drop within ~1.4 cells of the sun centre).
  - CROSS-CHECK vs the probe5/F15 solved streaks (t338 capture, camera
    inversion): left streak hf 0.871, right 0.952 — matches the Icarus lanes'
    hf_y (Vega 1.000, Willy 0.947), NOT their hf_z (0.835, 0.622).
  - The star triple itself is NOT planar on any axis (mean |c|/r ~0.5 for all
    three), so this is purely the SYSTEM-VIEW axis map, not galaxy shape.
  - Consistency: tQ11-SHIPARM-PORT feeds the ship triple's y into fieldProject
    as Yw DIRECTLY (depth exact 0.00 on 3/3 witnesses) and tQ11-PLANETPOS
    census has planet rec y == 0 on 145/145 (bodies ON the plane). Every other
    system-view consumer already treats vendor-y as the height axis. The lane
    dropline was the one consumer still mapping strategic z -> height (the
    F16 "[UNVERIFIED] G2 seam" note named it; this measurement closes it).
  - COROLLARY (why the port draws through the sun): the port's Star.z is the
    t399 synthetic splitmix depth uniform on +-r, and systemLaneDrops used
    dir.z*kLaneStubCells as the stub HEIGHT. Monte-Carlo over the port's own
    shell law: median |dz|/|d| 0.325, 3.6% of lanes >0.9 (stub plane radius
    collapses onto the sun column) — vs the vendor's y-law min plane fraction
    0.322 over 58/58 real lanes. The artifact is a PORT axis-map artifact.

## PORT FIX (PRESENTATION-role law; no TRIGGER/PREDICATE involved — pure
## drawer geometry, D46 n/a): systemLaneDrops must build the stub as
##   plane point  = (dx, dz) * kLaneStubCells rotated by fc.yaw   (port x,z)
##   height       = dy * kLaneStubCells                          (port y = vendor y)
## i.e. the port's strategic PLANE is (Star.x, Star.y) but the system-view
## height axis follows the VENDOR triple's y. Star.z stays the depth axis
## (engine lane-distance/combat consumers untouched — gate 3l byte-identity).

## F2 (MEASURED 2026-12-24, same script) — THE PORT'S STAR z IS A CYLINDER,
## THE VENDOR'S STAR TRIPLE IS EXACTLY ON THE SHELL SPHERE. THE DATA LAW IS
## THE ROOT CAUSE OF ITEMS (a)/(c), NOT THE DRAWER.
- 56.sav star triples: |v| == shell radius {440,365,290,215,140,65,50} for
  50/50 stars, max deviation 4.87e-05 (float noise). The vendor places
  star = shell_r * UNIT VECTOR (OQ-012(c) "shell radius x random unit
  vector, z uniform marginal" — uniform direction on the sphere IS uniform
  marginal z, so the sphere IS the measured law).
- The port (mapgen.cpp t399 block): x,y on the CIRCLE of radius r (full r)
  and z = splitmix uniform on [-r,r] INDEPENDENTLY — a CYLINDER of radius r.
  Consequence census (Monte-Carlo over the port's own shell law, 200k lanes):
  port lane |dz|/|d| median 0.325, 3.6% of lanes > 0.9 (stub plane radius
  < 0.44*R -> dropline through the sun column ~9 px from the disc centre —
  EXACTLY the playtest-10 screenshot: pal114 dropline px x=227 y207..215
  under the sun disc at column ~236, pal144 line through the sun column).
  VENDOR lanes 58/58: min plane fraction 0.322 (max |dy|/|d| 0.947) — the
  vendor NEVER drops a lane through the sun; the artifact is impossible in
  vendor data and an artifact of the port's synthetic-z cylinder.
- HEIGHT-AXIS CROSS-CHECK (which vendor axis is the system-view height):
  probe5/F15 solved the two visible t338 stubs at hf 0.871/0.952 (horizontal
  radius / |stub|). Icarus-lane stubs (the capture's system): hf_y
  (hypot(Tx,Tz)/|T|) = 1.000/1.000/0.947 — BOTH solved streaks have
  candidates; hf_z = 0.835/0.110/0.622 — the right streak (0.952) has NO
  candidate (max 0.835). The height axis is the triple's y (consistent with
  tQ11-PLANETPOS planet rec y==0 ON the plane and tQ11-SHIPARM y-as-Yw depth
  exact 3/3). The port's axis map (port z = height) is structurally
  consistent; only the z DISTRIBUTION (cylinder vs sphere) is wrong.
- F3 (PREDICATE, disasm 0x1c4f2/0x1c79c read this iteration): the dropline's
  second point is gated — item+0x23 = (sqrt(camera-rel |stub|²) < R/2) - 1
  ([esp+0x138] = win+0x4f2a * ds:0x49e, ds:0x49e MEASURED 0.5 from 56.sav
  DS pool; R = 4446.7402 recorded -> gate 2223.37 world units = 13.90 cells).
  The vendor DRAWS NO DROPLINE for stubs beyond R/2 (lanes |d| > 196 strategic
  units: 3+ of 58 in t338); the port's fixed 13-cell stub (2080 units) never
  trips the gate, so implementing it changes nothing at kLaneStubCells=13 —
  documented, NOT the sun-overlay fix.

## FIX DECISION (this iteration): mapgen sphere fix — xy radius
## sqrt(r^2 - z^2) with z from the SAME splitmix64 draw (z values unchanged
## per seed) and azimuth from the SAME rng_ draw (trajectory unchanged, gate
## 3l rng-stream law preserved). This makes the port's star distribution the
## MEASURED vendor law (sphere, 50/50 exact) and removes the near-vertical
## lane stubs at the data layer; the drawer law stays as ported (it is the
## vendor's). Blast radius checked below (save format + test pins).

## F4 (MEASURED 2026-12-24, t728 screenshot pixel census + port code read) —
## THE FAULT GEOMETRY IN THE PLAYTEST-10 BUILD.
- Pixel census (PIL, scratchpad/t728-red-link-art-...png): pal114-family
  (106,0,0)-(121,0,0) dropline px at x=227 y207..215 (directly under the sun
  disc, sun core ~(228,190)), plus normal off-axis pal114 droplines at
  x=51 y267..284 and x=387..398 y338..340; a pal144-family line runs the
  whole column x~227 y110..270 THROUGH the sun disc. Two lane stubs sit
  within ~1 cell of the star axis: one above plane (yellow, stub visible
  above the disc, foot hidden), one below (red, segment visible below the
  glow). THE SUN ITSELF IS ALSO DRAWN TOO SMALL (port 12-px glow vs the
  measured vendor glow bbox x154..349 y197..247 = 195x50 px, seam S2b
  docs/re/_wip_tSYSSCR2.md F8) so it covers none of the near-axis lines.
- Port lane law (sysview.cpp systemLaneDrops): stub = unit(far-cur)*(13
  cells) in the port star space with strategic z = HEIGHT; a lane with
  |dz|/|d| -> 1 puts the dropline IN the sun column. The port's synthetic
  z (cylinder law F2) can drive the plane fraction arbitrarily close to 0.
- VENDOR NEVER DOES THIS: 58/58 stubs plane fraction >= 0.322 (F1); the
  worst vendor case (Pulveran->Icarus 0.322) puts the stub 0.322*|T| =
  ~700 world units = ~4.3 cells = ~70 px off the sun column at the record
  camera (726.295*160/7051 = 16.5 px/cell) — outside even the port's small
  disc. The port's fault is the DATA (F2 cylinder), not the drawer.

## F5 (MEASURED 2026-12-24, post-fix witness + A/B census) — THE SPHERE FIX
## LANDS; THE FAULT CLASS IS REDUCED, NOT ELIMINATED (honest limit).
- PORT-SIDE CENSUS (rewrite/tests/probe stub, 200 seeds x full lane sets,
  n=11285 port lanes): plane fraction hypot(dx,dy)/|d| — sphere law (post-fix)
  mean 0.789, min 0.007, frac<0.322 5.18%, frac<0.11 0.62%; Monte-Carlo of
  the OLD cylinder law (same shell pops, z independent uniform, 75k lanes):
  frac<0.322 9.49%, frac<0.11 3.09%. The sphere law HALVES the artifact class
  and quarters the near-vertical tail. HONEST LIMIT: the vendor's own law can
  also produce low-elevation lanes (its 58/58 census floor is 0.322 but that
  is a sample, F1) — a lane crossing near the sun is POSSIBLE in the vendor
  too; the vendor's additional guard is the F3 gate (stubs beyond R/2 =
  2223.37 world units draw NO line; vendor |T| = 25/22|d|+2000 exceeds it for
  |d| > 196.5 — 4 of the 58 t338 lanes), which is INERT in the port at the
  fixed kLaneStubCells = 13 cells = 2080 units (F3), so implementing it would
  change nothing here — documented, not ported.
- LIVE WITNESS post-fix (scripts/tP10LANE_witness.sh, seed 5 --ui --resume,
  home star click -> system view): sun core rows 141..241 at x~236; pal144
  column x=236 spans rows 252..322 (n=71) = THE SUN'S OWN STALK (vendor law
  tSYS2-SUN: 69 px at x236 y248..322) with ZERO row overlap with the disc;
  the lane droplines stand OFF-AXIS at x181..183 and x266..267; the pal114
  family sits at x320..339, nowhere near the sun column. The playtest-10
  screenshot fault (pal114 px at x227 y207..215 directly under the disc +
  pal144 THROUGH the sun column) does not reproduce post-fix on this seed.
- A/B seed 5 home lanes (probe_ab5): sphere pf 0.917/0.868 vs cylinder-twin
  0.920/0.917 — seed 5's home lanes were never the bad case; the fix's effect
  is statistical (the census above), the witness shows a clean field.
- SUITE + GATE: run_tests 1115/0 after the sphere law (pins updated:
  test_mapgen shell law now asserts the 3D radius on the shell (tol 1.75,
  int rounding on 3 axes), density-ladder runs classify by 3D radius,
  cam3d_t399 |z| bound is the 3D radius; control_end_to_end_flood_wins_t291
  seed 1 V dropped 60 -> 23 under the new topology (re-swept
  rewrite/tests/probe_t291seed_tP10.cpp: 23/48/60/42/53/58/31/55/44/48/52 for
  seeds 1/3/7/11/42/99/777/1234/5555/2024/2026, seed 2 V=55) — pin moved to
  seed 7 (V=60). gate.sh GATE_EXIT=0 incl. input-surface audit 0/0.
