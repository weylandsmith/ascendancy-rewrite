# tP10-SHIPCMD — SHIP SELECTION + ORDER INTERACTION (USER LAW D48)

Assignment: docs/STATE.md NEXT tP10-SHIPCMD + steering note. D48 verbatim in
docs/DECISIONS.md ("I am still unable to select a ship in the system view, or
issue orders to it"). Decomposed L1..L6 there. User-reported-defect closure
law: REPRODUCE on the built binary first; pins are not evidence.

REPRO FIXTURE (user-provided 2026-12-26): work/r1/evidence/
tp10shipcmd_repro_03.sav — a save WRITTEN BY THE PORT ('CSAV' v4, day 391,
ship "Enterprise", star "Crell"). Read-only; scratch copies only. Loads via
the port's own load path (loadCampaignSaveWithTablesFor, main.cpp:1071;
--saves DIR per D47).

## F0 (MEASURED, first) — `--resume` NEVER LOADS THE SAVE.
`--resume` pre-selects BootState::Campaign at boot (main.cpp:902
`o.resume ? BootState::Campaign : BootState::Title`) and the title RESUME
restore leg (title.cpp:1510 `newestLoadableSave(savesDir)` -> `loadPathOut`)
is gated on `st == BootState::Title && !liveCampaign`. Entering at Campaign
skips that leg entirely, so `--resume --saves DIR` boots the DEFAULT
scenario, not the save on disk. Witness: boot with the fixture on disk printed
`ui home star Amoroso at 251,401` (the seed-5 default home) and
`ui click map (318,335) -> none` with NO `load restore` line at all. This is
NOT the user's defect (the playtest used the title LOAD button) but it is a
trap for every scripted witness: THE FIXTURE MUST BE ENTERED THROUGH THE
TITLE LOAD BUTTON (159,360)-(477,390) -> slot row (1 row = y 61), which is
what scripts/tP10SHIPCMD_repro.sh does. Whether `--resume` SHOULD load the
newest save (the tP10-LOAD law says RESUME == "Return to Current Game" == the
newest loadable slot) is a separate question, not this row.

## F1 REPRODUCTION (MEASURED 2026-12-26) — the user's fixture, on the built binary
Recipe (scripts/tP10SHIPCMD_repro.sh, geometry probe scripts/tP10SHIPCMD_probe.sh
-> rewrite/tests/probe_tp10shipcmd.cpp): copy the fixture to a scratch saves
dir, boot `--ui --saves DIR`, title LOAD button (318,375) -> slot row 1
(318,61). The load WORKS: `load restore /tmp/tp10sc/saves/03.sav turn 391
species 19 seed 2139630524`, home star reported `ui home star Crell at
218,263`. Map click there -> `ui system view Crell (state 16)`. THE FIELD
SCREENSHOT (/tmp/tp10sc/03-sysview.png, pixel-censused): the only objects in
the 470x480 field are the sun swirl and ONE green disc at centroid (236,239)
— which is the field's own principal point (kFieldPcX/kFieldPcY, and the probe
prints the sun anchor there too). No ship sprite anywhere.

PROBE (fixture loaded, default camera yaw 0 zs 1.0, star 6 "Crell"):
    fleet[0] owner=0 from=6 target=6 order=-1 hull=1 pos=(0.0,0.0,0.0) name=Enterprise
    ship obj fleet=0 pos=(236,239) foot=(236,322) depth=7051.6
    dot[0] pos=(236,239) colonised=1      <-- Crell II, ON THE SUN
    dot[1] pos=(236,239) colonised=0      <-- Crell I,  ON THE SUN
    row[0] ship=1 fleetIdx=0  row[1] ship=0 planet=1
FRESH CONTRAST (same seed 2139630524, mapgen-generated galaxy): Crell is star
31 there (name->slot differs, expected: the save's galaxy is stored, the fresh
one is generated), and its planet 0 carries fx=322.9 fz=589.3 -> dot (267,221).
Spread. The loaded galaxy's planets carry fx=fz=0.

## F2 (ROOT CAUSE, MEASURED) — Planet::fx/fz ARE NOT SAVED, AND THE LOAD PATH
## NEVER REGENERATES THEM: every planet collapses onto the sun after a LOAD.
  * Planet::fx/fz are the system-view field position (mapgen.h:196-208, the
    tQ11-PLANETPOS rec+0x00/+0x08 stand-in). systemOrbits projects exactly
    that pair (sysview.cpp:322-327) — fx=fz=0 projects to the pinhole centre
    (236,239) at EVERY camera, because fieldProject's X/Y terms are the only
    terms that vary laterally for a plane point at the origin.
  * WRITER: only mapgen.cpp:289-290 (`p.fx = radii[k]*cos(az)` /
    `p.fz = radii[k]*sin(az)`) — grep over rewrite/src finds NO other writer,
    so the field is IMMUTABLE after generation (this is what makes the fix
    below lossless rather than a guess).
  * SAVE: writeCampaignSave writes ONLY `w.i32(pl.index); w.str(pl.name);`
    (camsave.cpp:254); the reader assigns ONLY index+name onto a
    default-constructed `Planet{}` (camsave.cpp:410-411, fx/fz default 0.0 at
    mapgen.h:207-208). So a loaded campaign's WHOLE GALAXY has fx=fz=0.
  * The intent was already written down and never implemented: mapgen.h:205
    "Positions are stable across saves because they regenerate from the
    seed." They do not regenerate — deserializeCampaign builds the Campaign
    from the galaxy it READ (camsave.cpp:940), it never calls the generator.
  * CONSEQUENCE = the user's exact words. With every planet dot at the sun's
    point, the field click chain resolves there: `dotNearer`
    (ui.cpp:3748-3753) is `dist2(dot,p) <= dist2(ship,p)`, so on a COINCIDENT
    dot/ship the DOT ALWAYS WINS (`<=`), the ship arm at ui.cpp:3755 is never
    taken, and the click lands on the `sysSelDot` arm which CLEARS
    sysSelShip (ui.cpp:3816). Clicking anywhere near the centre therefore
    SELECTS A PLANET and DESELECTS THE SHIP — "I am still unable to select a
    ship in the system view". The tP10-SHIPORDER L1 code (ui.cpp:3755-3770,
    marker 7183) is correct and unreachable in a loaded game: it was pinned
    (9cc7cb5d) on a FRESH game, where the planets are spread and the ship's
    orbit-slot stamp keeps it off the sun. A LOADED game collapses the field.
  * SECOND, SMALLER CONTRIBUTOR (fixture-specific, not a code defect): the
    Enterprise's triple is (0,0,0) — the documented ShipInTransit default
    (campaign.h:326-335) — because the fixture was saved at 01:26, BEFORE
    commit 65b97948 (03:27) stamped the orbit-slot position. So in THIS save
    the ship also sits at the star origin. After F2's fix the dots move away
    and the ship becomes the sole occupant of the centre point, which is what
    makes the field-click leg testable on the user's own save.

## F3 (MEASURED 2026-12-26, probe `regen` leg) — THE POSITIONS ARE DERIVABLE,
## SO OLD SAVES ARE FIXABLE: regeneration from the save's own seed is EXACT.
`Planet::fx/fz` are not stored state, they are a LOOKUP keyed by
(seed, star slot, planet index) — mapgen.cpp:244-290 draws the layout SET once
per game from splitmix64(seed) and the FAMILY per star from
splitmix64(seed, slot) (NEITHER consumes the mt19937 stream), then reads the
measured radius/azimuth rows (planetFieldRadii / planetFieldAzimuthDeg). So the
positions are recomputable from data the save ALREADY carries. PROOF
(probe_tp10shipcmd.cpp `regen` leg, the user's own fixture, seed 2139630524,
100 stars): re-running MapGenerator on the save's seed reproduces the save's
galaxy EXACTLY — name-slot match 100/100, per-star planet-count match 100/100,
planet-NAME match 313/313 (a planet name is "<star base> <roman(index+1)>", so
a name match confirms the star slot AND the count). Crell regenerates at the
SAME slot 6 with planet 0 at fx=322.9 fz=589.3 (the 672-family radius the
tP10-SHIPORDERG F4a census measures on the vendor's own orbiters) and planet 1
at (-594.9, 793.8). THEREFORE: re-derive fx/fz at LOAD (the law mapgen.h:205
already asserts — "Positions are stable across saves because they regenerate
from the seed" — which nothing ever implemented) rather than serialising them
and bumping kSaveVersion, which would REFUSE every existing save including the
user's fixture (v4). fx/fz join scoreStars_ as deliberately-derived state
(camsave.h "WHAT IS DELIBERATELY NOT SAVED"). Golden-checksum guard: the
refactor must not change GENERATION — probe_tp10shipcmd_gold.cpp prints the
fx/fz FNV checksum per seed BEFORE the move: seed 5 a926d020cd65e494, seed
2139630524 3cd286c0881cfdfb, seed 2024 29ef77ea05d9b026.

## F4 (MEASURED, the second half of "unable to select") — THE DOT/SHIP CLICK
## TIE-BREAK IS SCREEN-DISTANCE, THE VENDOR'S IS DEPTH.
ui.cpp:3748-3753 `dotNearer` = `dist2(dot.pos,p) <= dist2(shipObjs[hit].pos,p)`:
with a dot and a ship at the SAME screen point the dot always wins (`<=`) and
the ship arm at 3755 is unreachable, and the arm it wins into CLEARS sysSelShip
(3816). The vendor has no screen-distance rule at all: the system field is ONE
depth-sorted display list (0x1d7dc pre-pass sorts list OBJ via 0x1a39c with
comparator 0x1a364 = DESCENDING by float [item+0x2f]) and the hover/click
hit-test 0x1a3b8 walks it BACKWARD (0x1a3da `dec edi`) so the TOPMOST =
NEAREST-BY-DEPTH item wins (this exact law is already documented and already
implemented for the dot list alone at sysview.cpp:344-349 and in
sysHoverHit). The port splits the one list into two vectors and then
invents a screen-distance tie-break the vendor does not have. FIX: compare
DEPTH (the item+0x2f analog both vectors already carry), nearer wins.

## F5 (MEASURED 2026-12-26, witness scripts/tP10SHIPCMD_witness.sh on the
## USER FIXTURE 03.sav) — THE FIX WORKS END-TO-END: THE SHIP SELECTS.
Run: title LOAD -> slot row -> home star Crell -> system view -> field click
at the ship's projected point (236,239, measured by tP10SHIPCMD_probe.sh).
Result on the FIXED build:
  "ui system select ship 0"                       (L1a field click)
  marker border px white 94/96 -> MARKER PRESENT  (L1 "selection is VISIBLE")
  "ui sysview row 0 select ship"                  (L1b fleet-list row click)
Pre-fix the SAME click resolved to the dot arm and cleared the selection
(F2's stacked dots + F4's screen-distance tie). The earlier S5 "segfault" in
the first witness run was xsend dying against a closed X display, NOT the
app: scripts/tP10SHIPCMD_s5probe.sh re-ran every step with an app-alive check
after each click — app alive throughout, L1b confirmed.
Fixes that produced this (all three required):
  1. camsave.cpp readCampaignStateInto: re-derive Planet::fx/fz via
     applyPlanetFieldPositions(planets, cfg.seed, slot) after reading each
     star's planet list (F2/F3; golden-checksum no-op on generation: probe
     checksums a926d020cd65e494 / 3cd286c0881cfdfb / 29ef77ea05d9b026
     identical pre/post refactor for seeds 5/2139630524/2024).
  2. ui.cpp field click: tie-break by DEPTH via sysFieldPickPrefersDot
     (F4), and resolve dots[hit] through sysDotVectorIndex (planetIndex vs
     vector-index mixup — the colonised flag was read off the WRONG dot).
  3. probe-verified geometry after fix: Crell dots project to (181,216) and
     (267,221), NOT both on the sun at (236,239).

## F6 (MEASURED, the L3 GAP) — THE SYSTEM VIEW HAS NO ORDER LEG AT ALL.
The order affordance (ui.cpp ~3538-3602, `ui ship order row N -> star`) lives
ONLY on the kScreenMap click path: select a fleet row, click a STAR ON THE
MAP. Inside the system view (kScreenSystemView click chain ui.cpp 3621-3856)
the field arms are ship-select / dot-select / planet-open only; clicking a
LANE DROP while a ship is selected does NOTHING (sysHoverHit already
recognises lanes, kind Lane + farStar, but no click arm consumes them;
grep 'systemLaneDrops' in ui.cpp: only the hover 1973 and paint 7019 sites).
D48 L3 "ship selected + click a star lane -> move order" therefore has NO
port path from the screen where the user is looking at the ship — which is
exactly the second half of the playtest-12 complaint "or issue orders to it".
The map-screen leg can't serve it: entering the system view CLEARS sysSelShip
(ui.cpp 3614) and the map needs a star click, not a lane click.
PORT FOR L3 (labelled, same precedence as the map leg's t631-SHIPORDER
choice — vendor arming chain unreachable by capture, t323/t332): in the
system-view field click, when sysSelShip >= 0 and the click resolves to a
LANE (sysHoverHit kind Lane), issue issueShipOrder(player, sysSelShip, -1,
lane.farStar) — farStar is the lane's endpoint star (sysview.h LaneDrop,
hover-text law 0x1dd66..0x1dd84), and issueShipOrder's own cited law
(one-hop-per-turn march, cancel-at-destination) carries the semantics.
A PLANET-dot click with a ship selected stays a no-order case in the port:
the vendor order target [rec+0x5e] is a STAR index, the ship is already at
this star, and cancel-at-destination (0x41a0b) makes same-focus a stop — the
port's issueShipOrder refuses target==cur (-1), which IS the stop.

## F7 (MEASURED 2026-12-26, witness run 2) — L3 LANES NOW ISSUE ORDERS; THE
## LANE HIT TARGET IS THE SPRITE STUB, NOT THE DROPLINE MIDPOINT.
Witness scripts/tP10SHIPCMD_witness.sh run 2 on the user fixture, after the
lane-order arm landed in ui.cpp (system-view field-click chain, after the
dot arms, gated on sysSelShip>=0 || fleetSel>=0):
  S3  field click (236,239) -> "ui system select ship 0"
  S4  marker 94/96 white px
  S3b re-select (236,239) -> "ui system select ship 0"; lane click (34,393)
      -> "ui sysview lane order ship 0 -> Terpsichore"   [D48 L3 WITNESSED]
The lane-click arm resolves the target through sysHoverHit with the SAME
inputs the hover leg uses (lane sprite rec-0 bbox 118x118 at
sysFieldSpriteScale 0.25 + sun art; planets passed empty so lane vs sun
priority is the hover's). probe_tp10lanehit.cpp MEASURED the hit geometry on
the fixture: lane 6 (far star 18 Terpsichore) drop (34,393)-(29,345) is
hittable at the STUB end (34,393 kind 2 idx 6 far 18; 34,388 kind 2) and
NOT at the mid-dropline (31,369 kind -1) — the 118x118 sprite at 0.25 is a
~30px box centred on the projected stub, so the dropline itself is painted
chrome, not the hit target (matches the tSYS2-LANES-4 law "the clickable
lane IS the drawn marker at the line's end"). The witness LANEXY default is
(34,393) for exactly this reason.
L5 MEASURED PARTIALLY: after the order issued, selection was already cleared
by the issue arm (0x1bab3 law), so the S6 right-click showed no observable
change ("select-ship lines before 2 after 2"). The right-click cancel scope
(pending order vs selection) stays OPEN for vendor measurement (dbg rig on
the msg-5 arm) — queued, NOT guessed.
S5 NOTE: the witness's S5 xsend segfaulted at (553,200) in runs 1+2 while
the APP stayed alive (scripts/tP10SHIPCMD_s5probe.sh ran every step with an
app-alive check and L1b "ui sysview row 0 select ship" logged there). The
fault is in tools/xsend against this Xvfb, not the game; s5probe is the
authoritative L1b witness.
