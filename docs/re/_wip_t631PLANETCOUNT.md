# t631-PLANETCOUNT — "all systems seem to have only one planet" (notes System-3)

WIP working notes, iteration 2026-12-17. Assignment premise (STATE.md NEXT):
"the original has 1-5 planets per system, the port's mapgen makes exactly one."

## F1 — THE MAPGEN PREMISE IS FALSE AT MEASUREMENT (2026-12-17)

Probe rewrite/tests/probe_planetcount.cpp (stdlib-only link vs libascend_core):
MapGenerator with the SHIPPED defaults (MapConfig::maxPlanets = 5,
mapgen.h:108; draw `std::uniform_int_distribution<int> nplan(1, cfg_.maxPlanets)`
mapgen.cpp:197, in place since commit 3b13baf9 "P4 mapgen" 2026-10-04) yields:

    seed 1:    1:15 2:8  3:10 4:9  5:8   (50 stars)
    seed 2:    1:6  2:9  3:14 4:8  5:13
    seed 42:   1:8  2:12 3:9  4:8  5:13
    seed 2024: 1:10 2:8  3:10 4:9  5:13

That is the CLOSED OQ-012(b) law (docs/re/mapgen.md §4.3 "Planets per star:
uniform 1..5"; ledger OQ-012 CLOSED 2026-10-06 "pps U{1..5}"). The generator
has NEVER made exactly one planet per star in any committed build
(`git log -S "nplan(rng" -- rewrite/src/game/mapgen.cpp` = one commit, 3b13baf9).

## F2 — THE SYSTEM VIEW DRAWS ONE DOT PER PLANET (2026-12-17)

Probe rewrite/tests/probe_planetcount2.cpp builds the Campaign exactly like
main.cpp buildCampaign and calls the live draw path au::systemOrbits for every
star (seed 42): dots.size() == star.planets.size() for ALL 50 stars
(1:8, 2:12, 3:9, 4:8, 5:13 stars -> dots). Sample 5-planet star "Discordia":
dots at screen (284,285) (180,266) (248,335) (313,247) (54,297) — all inside
the BatModeWnd field rect 7,7..465,472 (kBatModeWnd, chrome law t410).
The draw loop (ui.cpp ~5973-6135) iterates ALL dots: stalk + planets.shp
sprite via camp.orbitArtRecord(star, planetIndex) (orbitArt_ seeded per-orbit
by Campaign::seedOrbitArt, campaign.cpp:782 — every orbit gets its own
size%5/row%11 pair, 0x23a86/0x23a97 law), fallback owner disc when art absent.
The dot loop has NO colonisation gate (d.colonised only picks radius 7 vs 4
in the fallback path).

## F3 — WHERE A PLAYER WOULD LEGITIMATELY SEE "ONE PLANET"

- The system view's OBJECT LIST (right rail) shows ONE planet row per star in
  BOTH port and vendor: systemRowList LOOP B is the vendor law 0x1683f
  "the star's own-race planets" (sysview.cpp:836-842) — an uncolonised system
  shows ZERO rows, a colonised one exactly one (the port models one PlanetState
  per star, t406). The vendor FIELD shows every body; so does the port's.
- The PLANETS status list lists colonised worlds only (port + vendor).
- The COSMOS pip is one pip per STAR in both.

## F4 — BUILD-TIME CHECK (was the note's build ever single-planet?)

User notes dated 2026-12-13 (scratchpad/t631-build-notes.txt System-3).
- mapgen 1..5: since 2026-10-04 (3b13baf9). NOT the cause.
- systemOrbits loop over s.planets: since t410 (fdc41f45, 2026-11-16),
  unchanged through t631-SYSZOOM (1f73af32 rewrote fieldProject, not the loop
  — verified via `git show 1f73af32^:rewrite/src/ui/sysview.cpp`).
- planets.shp FIELD ART per dot: landed tSYS2-PLANETART (D44 item 1
  "The planets have no art"), in-tree before the notes.
- t631-SYSZOOM (LANDED 2026-12-17 00:38, the iteration BEFORE this one):
  BEFORE it, ANY held zoom ran the old screen-space gauge off-panel and the
  ENTIRE FIELD (sun + all planet sprites) emptied (t631-SYSARTFLICKER F6:
  stalk px 135 -> 0 at 18 zoom-in pumps). A user who zoomed even a little in
  the note-era build saw a near-empty field — plausibly "only one planet"
  (the centred sun/colonised dot surviving while the rest left the clip rect).
  That defect is CLOSED (OQ-SYSARTFLICKER, vendor affine, 27/27 ladder).

## F5 — LIVE WITNESS (current HEAD, 2026-12-17)

scripts/t631PLANETCOUNT_witness.sh: fresh `--ui --seed 2024 --resume` under
Xvfb, RESUME, click the home star (app's own diagnostic: "ui home star pixel:
298,161"), screenshot the system view. App log line: "ui system view Highbeam
(state 16)". Field census: 7 pal144 stalk-column clusters (x 42..308) and
16246 field-ink px; native-vision read of the frame: FIVE distinct planet
sprites on stalks plus the sun (blue planet lower-left, two small bodies
mid-field, green body right, blue-grey body far right). VERDICT PASS — the
current build draws a five-body field on the player's home system.

## F6 — MUTATION PROOF OF THE PINS (2026-12-17)

Pins: rewrite/tests/test_planetcount_t631planetcount.cpp x3 (suite 1009/0).
M1 (systemOrbits draws ONLY the colonised dot — the reported defect): 52 test
failures incl. dots.size()==planets.size() and the witness-seed pin. KILLED.
M2 (mapgen constant n=1): 34 failures incl. span pins on all four seeds.
KILLED. Both mutants reverted; git diff of rewrite/src clean after restore.

## CONCLUSION

The assignment's fix route (RE the cosmos.txt consumer to seed a 1..5 law into
mapgen) is MOOT and was NOT taken: mapgen already implements the vendor's
uniform 1..5 law (OQ-012(b) CLOSED 2026-10-06; F1 histogram re-measured at
HEAD), and the system view already draws every body as its own dot+sprite
(F2, F5). The user's System-3 report is consistent with the t631-SYSARTFLICKER
residual — pre-2026-12-17 ANY held zoom ran the old screen-space gauge off the
BatModeWnd clip rect, emptying the field to (at most) the centred sun (F4) —
which LANDED fixed as OQ-SYSARTFLICKER the day before this iteration. No
planet-count port change is owed; the pins make a regression to either
single-planet failure mode loud. Honest negative kept open for the user:
re-test System-3 in a fresh build; if a system still shows one planet on the
user's machine, that is a NEW defect (build/stale-binary), not this law.

