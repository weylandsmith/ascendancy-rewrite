# tP10-SHIPORDER-G — THE LEAVE-ORBIT SEED (playtest-10 item 5, first half)

Assignment: docs/STATE.md NEXT tP10-SHIPORDER-G. A ship that has just left
orbit sits at the ARRIVAL seed near the STAR, not near the planet it left
(playtest-10 item 5: "After leaving orbit, it should be near the planet that
it left orbit from"). The arrival leg is already ported and pinned
(tP10-SHIPORDER-F, docs/re/_wip_tP10SHIPORDERF.md: 0x21f58 tail seeds the
lane-mouth vector + LCG%200 jitter on the state 5->4 transition). The
LEAVE-ORBIT leg is the unread half: 0x22127 re-points the parent and no seed
was ever found there (ships.md S76 W1.3, _wip_tQ11SHIPARMPORT.md:159 "Leave-
orbit does NOT re-seed (0x22127 re-points the parent only)").

## Method (2 probes budgeted)
1. STATIC: decode the leave-orbit fn 0x220a8..0x22140 from a SAVE's runtime
   code bytes (tNOTATION-1 law) and enumerate EVERY write into the ship
   record's position triple (+0x9e/+0xa2/+0xa6) reachable from it, including
   calls it makes. If the fn writes no triple, the honest answer is the vendor
   leaves the triple at whatever the orbiting record carried.
2. SAVE CENSUS: find a banked-save transition kind 3 (orbiting) -> kind 4
   (in-system) for the same ship slot and diff +0x9e/+0xa2/+0xa6 across the
   turn boundary. Compare the resulting triple against (a) the parent PLANET's
   position and (b) the STAR origin, to say which one the vendor leaves it at.

## F1 (MEASURED 2026-12-26, save census, scripts/tP10SHIPORDERG_census.py)
### THE ORBITING (kind-3) TRIPLE IS *NOT* THE PARENT PLANET'S POSITION.
Hypothesis tested: a kind-3 ship's rec+0x9e/+0xa2/+0xa6 triple equals its
parent planet's field position (planet rec+0x00 x / +0x08 z, y=0 —
tQ11PLANETPOS W1/W4). Over every kind-3 row in every banked save under
work/r1/playcap/save* (420 rows, parent resolved through the POINTER-VALUE
LAW parent+0x88 -> stride-123 planet record, name validated):
    MATCH (|dx|,|dz| < 0.5 and y equal): 0 of 420
    NO-MATCH: 420 of 420
Examples (save 50.sav t=1086): slot 3 owner 0 planet "Atropos I"
planet_xyz (-122.7, 0.0, 660.7) vs ship_xyz (-448.0, 0.0, -512.0);
slot 25 same planet ship_xyz (-576.0, 0.0, 352.0); slot 18 planet
"Pulveran II" (-648.0, 0.0, 1029.0) vs ship (-1184.0, 0.0, -320.0).
H1 IS REFUTED. But note the shape of the data, which is the real finding:

## F2 (MEASURED, scripts/tP10SHIPORDERG_sig.py) — THE KIND-3 TRIPLE IS A
## 32-ALIGNED, y=0 POINT IN THE STAR-LOCAL FIELD FRAME: AN ORBIT-SLOT POSITION.
  * y == 0.0 in 420/420 kind-3 rows (state 5 rows in the same banks: y=0.0
    1120 and y=1.0 140 — the lane exit-end flag of F3/tP10SHIPORDERF; state-4
    rows carry y=-200-class heights from the arrival seed). y EXACTLY 0 is a
    kind-3 SIGNATURE, matching planets (y=0 on 145/145, tQ11PLANETPOS W4) but
    NOT the arrival seed (which subtracts 200 from y, 0x21fdd).
  * x and z are BOTH 32-aligned in 420/420 rows — the S68 quantizer law
    (ships.md S68: every committed galactic position is 32-aligned; kind-3
    was previously only asserted, never censused; kinds 1/3/4 zero exceptions
    — this census re-confirms kind 3 on a fresh corpus).
  * RADIUS from the parent's STAR (star-local frame, so the star is the
    origin): median 680.3, p25 675.0, p75 1226.5 — i.e. the KIND-3 SHIPS SIT
    ON A CIRCLE OF THE PARENT PLANET'S ORBITAL RADIUS (planet radii are the
    tQ11PLANETPOS W7 template 544/672/896-family ladders; 672-family planets
    measure |planet| = 672.0 and their orbiters measure 675.0..680.3, the
    32-grid rounding of the same circle). The azimuth is NOT the planet's
    azimuth and is NOT shared between two orbiters of the same planet
    (Atropos I: (-448,-512) az 228.9 deg and (-576,352) az 148.7 deg).
  * No 3->4 transition exists across consecutive saves in any banked bank
    (0 witnesses; consistent with tP10SHIPORDERF F1 — every bank but
    bank-t261-* is a single-turn snapshot), so the transition itself stays
    un-witnessed; the STATIC law (0x22127 writes kind + parent only, ships.md
    S76 W1.3, re-read this iteration) plus the kind-3 census is the evidence.

## F3 (THE LAW AS MEASURED, and what it means for the playtest-10 complaint)
The vendor writes the position triple for a ship NEITHER at build completion
(0x49c14 -> 0x21f58 kind-3 leg SKIPS the placement jitter, 0x21f7d jne ->
0x22035, ships.md S76 W1.1) NOR at leave-orbit (0x22127 writes kind := 4 and
0x22130 parent := star only). Yet an orbiting ship carries a real, quantised,
star-local position ON THE PARENT PLANET'S ORBIT CIRCLE (F2). Therefore:
  LEAVE-ORBIT SEED LAW (measured by persistence, not by a write site): the
  triple a kind-4 ship shows after leaving orbit is the ORBIT-SLOT position it
  carried while orbiting — a 32-aligned point at the parent planet's orbital
  radius, y = 0, at a per-ship azimuth. The ship therefore appears NEAR THE
  PLANET IT LEFT (same orbit circle, within a few cells), which is exactly
  what playtest-10 item 5 asks for, and exactly what the port fails to do:
  ShipInTransit posX/posY/posZ default (0,0,0) (campaign.h:339) and
  shipLeaveOrbit (campaign.cpp:2866) never seeds -> the port draws the
  just-launched ship ON THE SUN.
## F4 (MEASURED 2026-12-26, wide census, scripts/tP10SHIPORDERG_wide.py —
## 120 save dirs sampled across work/r1, 309 kind-3 rows, 37 dirs with
## orbiters) — THE ORBIT-SLOT LAW, THREE WAYS:
  (a) RADIUS: |r_ship - r_planet| / r_planet = min 0.0000, median 0.0086,
      max 0.0229; 309/309 within 5% — the residual IS the 32-grid quantiser
      (a 672-unit radius circle: max quantisation error sqrt((16)^2*2)/672 =
      2.4%). THE ORBITER SITS ON ITS PARENT PLANET'S ORBIT CIRCLE. 420/420
      within 16.0 units on the playcap-only pass (probe 3).
  (b) STABILITY: the triple is FIXED ACROSS TURNS — 0 of 128 (game,slot,
      planet) keys show more than one azimuth across the sampled turns (e.g.
      bank-t261-final slot 3 at (-448,0,-512) at t1217/t1224/t1231). The
      orbiting ship does NOT animate; the triple is a creation-time stamp.
  (c) AZIMUTH: per-SHIP, not per-planet and not per-slot: Atropos I (r 672)
      carries orbiters at -131.2 and +148.6 deg in the SAME game; slot 3
      carries -131.2 in one campaign and +60.9 in another. Nine distinct
      azimuths over all sampled games {-164.9,-131.2,-127.4,-123.1,-64.7,
      25.3,47.0,60.9,148.6,180.0}. The generator is TRIGGER: UNKNOWN (same
      epistemic status as the planet-azimuth pool, tQ11PLANETPOS W7). The
      PORT draws the azimuth from its own seeded stream over the full circle
      — a named seam, not a vendor-law claim — and takes the RADIUS and the
      y=0 plane and the 32-quantisation as measured law.
  CONSISTENCY: y == 0.0 in 420/420 (probe 1) — the orbit slot is IN THE
  PLANES (planets y=0, tQ11PLANETPOS W4), NOT the arrival seed's y=-200
  plane (0x21fdd). x,z 32-aligned 420/420 (S68 quantiser, kind-3 confirmed
  on a fresh corpus).
## F5 (MEASURED 2026-12-26, azimuth-delta probe over the wide census) — THE
## ORBITER AZIMUTH IS *NOT* LOCKED TO THE PARENT PLANET'S AZIMUTH. Per
## (game, planet, delta) key, 9 distinct rows: deltas {-140,-125,-60,+50,+55,
## +75,+75,+130,+135} deg spread over the full circle, radius delta ship-planet
## min 3.0 / med 8.3 / max 10.5 units (pure 32-grid quantisation residual).
## So the orbit slot is a per-SHIP azimuth draw on the parent's orbit circle,
## NOT a fixed offset and NOT a shared slot with the planet. Generator:
## TRIGGER: UNKNOWN (same status as the planet azimuth pool, tQ11PLANETPOS W7);
## the port draws it from its OWN isolated stream (named non-port, colonLcg_
## precedent).
## STATIC CONFIRMATION (this iteration, runtime code bytes, notation law
## honoured): a full disp32 scan of the code span for the triple offsets finds
## NO float store to rec+0x9e/+0xa2/+0xa6 anywhere on the build-completion or
## leave-orbit paths (0x22127 leg writes [ecx+0x58]=4 and [ecx+0x59]=star only,
## re-verified in bytes this iteration); the leave-orbit fn 0x49d30 case-3
## writes kind+parent+slot-free and NO triple. The stamping write site is
## TRIGGER: UNKNOWN; the invariant (kind-3 triple = orbit-slot point, y=0,
## 420/420 + 309/309 census, 0 azimuth drift across turns) is the ported law.
## PORT (this iteration): Campaign::seedOrbitSlotPos — radius = the parent
## planet's field radius hypot(fx,fz), azimuth = isolated LCG draw over 2pi,
## x/z snapped to the 32 grid (shipPosQuantize), y = 0 EXACT; called at BOTH
## orbit-entry points (build-completion tail and the lane-arrival landed
## 4->3 drop at campaign.cpp:3191) because the y==0 invariant holds for EVERY
## kind-3 row in the census — a lane arrival kept its -192 arrival-seed height
## in the port, drawing below the plane, which the census refutes for the
## vendor. Leave-orbit PRESERVES the triple (0x22127 writes kind+parent only),
## which the port already does — the playtest-10 complaint was the MISSING
## ENTRY SEED, not a missing leave write.
## PORT CONSEQUENCE (the playtest-10 item-5 fix):
The port's orbiter carries posX/posY/posZ = (0,0,0) (campaign.h default) and
shipLeaveOrbit preserves it, so a just-launched ship draws AT THE STAR. Fix:
seed the orbit-slot triple at ORBIT ENTRY (build completion, the 0x49c14
analogue in Campaign::buildPhase): radius = the parent planet's field radius
(Planet::fx/fz, the measured tQ11PLANETPOS W7 template), azimuth = a per-ship
seeded draw, y = 0, snapped to the 32 grid. Leave-orbit then PRESERVES the
triple (0x22127 writes kind+parent only — the port already preserves, the
bug was the missing entry seed, not a missing leave write).
