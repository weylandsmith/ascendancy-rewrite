# t631-SHIPORDER — WIP (human ship-order path)

## Session start checks (2026-12-14, this iteration)

1. PLAYCAP STEERING CHECK (prompt rule: new sitting outranks the assignment).
   scripts/r1_t85g_sitting.py re-run over work/r1/playcap (full 476,150-row
   timeline, 45,227 trusted turn-change rows): the last TURN CHANGE in the
   timeline is t1086 at file mtime 2026-12-13T23:48:56 (56.sav). Rows after
   that are same-turn autosave churn at t=1086 (the live dosbox-x session is
   running, turn never advanced past 1086; the t1253/1254 events in the tail
   are the ALREADY-ADJUDICATED sitting that closed OQ-021/OQ-023, replayed by
   the ring's save rotation). VERDICT: no new sitting -> the STATE.md
   assignment (t631-SHIPORDER) stands. Full output: /tmp/sitting_t632.out.

2. ASSIGNMENT: t631-SHIPORDER (user defect, scratchpad/t631-build-notes.txt
   General-4: "Planets are colonized only by visiting an empty planet with a
   ship that is equipped with a colonizer module, or a planet populated by
   another race with a ship that is equipped with enough invasion modules to
   overcome any surface defenses ... (except the Minions ...)"). t631-FREEPLANET
   (commit dfadf67f) removed the illegal sim-side auto-launch for kPlayer, so
   the port currently has NO path at all that moves a human ship: fleetlist is
   read-only rows, shipLeaveOrbit has zero UI callers.

## Vendor law in hand for the ORDER SEMANTICS (all previously cited; no new
## vendor measurement this iteration — the click-road half of the task is
## CLOSED-NEGATIVE territory, see "UI road" below):

- ISSUER RESOLUTION LAW (ships.md S11, FUN_00041260 case state-1
  0x41adf..0x41b60): order target = the LANE NEIGHBOUR on the strict
  descending-distance gradient (MAT grid DAT_00045beb indexed 100*y+x; scan
  target's lane list for lane-end N with MAT[A..N] == MAT[A..B]-1); ONE HOP
  PER ISSUE, re-issued until arrival (cancel-at-destination branch
  0x41a0b..0x41a4a clears +0x5d when +0x5e == focus). NO range reject exists
  in the issuer (SCALE STATUS, S11): drive Level never appears in a distance
  compare on the issue/completion paths — range gates the AI AUTO chooser
  only, never a human order.
- QUEUE-TURN LAW (S11): queued orders live in the ship record (count dword
  +0x15a, slot stride 7 from +0xab: type byte +0xab, turn w16 +0xac); a queued
  order with remaining turns SUPPRESSES the move (FUN_00049768 decrement,
  ships.md S12 item 1).
- TRAVEL LAW T1 (ships.md S17, FUN_00049f54): walk = min(world_dist/160,
  MOVES[+0x94]); MOVES re-granted EVERY turn to the drive stat sum
  (+0x10, FUN_0004a658); POWER (+0x88) is the MULTI-TURN budget, -= steps
  per commit at 0x4a2d4..0x4a314; distance is raw float world distance —
  NO hop/turn abstraction exists in the vendor executor.
- ARRIVAL (ships.md S12 item 2/3 + _wip_tSYSSCR17): FUN_00049880 -> landing
  attempt FUN_00039810 (gate: planet owner != ship owner REQUIRES the combat/
  capture check FUN_00039a00 != 0, else FAIL; free orbital slot -> kind 3,
  +0x59 := planet rec, ring slot byte1 := 0x17 item-23 Ship). THE COLONISE
  CLAIM IS A TYPE-GATED BRANCH: transport arrival 0x41cf9 (type==3) ->
  0x41d5e pop := 2, 0x41d64 OWNER ASSIGN, 0x41d7b CB picker (the port's
  seedColonyBaseColony models 0x41d5e+0x41d7b). A NON-transport arrival at an
  unowned planet does NOT claim (gate FAILS the capture check) — it lands or
  scatters. Colonizer gizmo = cidx 0x47 (gizmos.txt row 301 "Colonizer",
  shipsim.h kCidxColonizer).
- LEAVE-ORBIT LAW (0x22127, _wip_tSHIPORBIT W1.3): kind 3 -> 4, parent
  re-points PLANET -> STAR, item-23 cell freed — already ported as
  Campaign::shipLeaveOrbit (campaign.cpp:2508) with ZERO UI callers; the
  order path must route an orbiter through it on the first march step.
- AUTO-ORDER LAW (FUN_00040178 0x401ae..0x401c8): the human's idle ships are
  FORCED HOLD; the chooser 0x402c4 is AI/autoplay-only. So a human order is
  the ONLY way a human ship ever moves — exactly the user's law.

## UI ROAD: CLOSED-NEGATIVE, PORT CHOICE DOCUMENTED
The vendor's click road to the order issuer was chased t313..t336 (ships.md
S39..S55) and is UNREACHABLE-BY-CAPTURE (S49 t323: no mouse/key/msg reachable
from the campaign session can activate BatModeWnd's state; S51 t332: all
arming legs zero live; S53 t333: no global active-screen-state datum exists).
help.txt fleetwin (line 1657): fleet-row LEFT click = "go to its current
location" (camera), RIGHT click = contents display — neither is an order
issue. CONSEQUENCE: the vendor's human order-entry WIDGET is unrecovered;
there is no measured UI geometry to copy. The PORT affordance is therefore a
documented PORT CHOICE (fleet-row select + map star click = issue order),
while every ORDER SEMANTIC above is cited law. This split is the honest
shape of the fix; the ledger row must say so.

## PORT DESIGN (this iteration)
- ShipInTransit gains `int orderTarget = -1` (final destination star; -1 = no
  order — the aggregate AI launch path is UNTOUCHED and keeps its next-turn
  arrival law, so every existing pin holds).
- Campaign::issueShipOrder(owner, row): validates owner==row owner, target
  reachable in the lane graph; if the ship orbits, first shipLeaveOrbit
  (cited 0x22127 law); sets orderTarget. NO range reject (S11).
- expansionPhase march pass BEFORE the legacy claim pass: ordered ships
  advance ONE lane hop per turn along the descending-BFS-distance gradient
  (port analog of the S11 issuer re-issue: the port has no per-ship float
  position, so hop-per-turn is the march model; POWER budget = named residue,
  the port has no per-ship power pool).
- ARRIVAL: unowned target + ship carries the Colonizer gizmo (designSlots
  holds cidx 0x47) -> the SAME claim path as the aggregate arrival (pop:=2 +
  CB grant); unowned + no colonizer -> NO claim (0x41cf9 type gate), ship
  enters orbit at the star; owned target -> ship enters orbit there.
  INVASION of inhabited planets is OUT OF SCOPE (needs the combat/capture
  check FUN_00039a00 — named residue).
- UI: fleet-row select (existing fleetSel) + map star click while a ship is
  selected issues the order instead of opening the system view.

## IMPLEMENTED + PINNED (this iteration)

PORT SURFACE (rewrite/src/game):
- ShipInTransit.orderTarget (final-focus store; vendor analog [rec+0x5e] with
  order-state [rec+0x5d] != 0; the port re-derives the hop each turn).
- Campaign::laneHops(from,to,owner) / laneHopFrom: BFS hop count / next
  gradient hop over the lane graph, SA_BlockStarLanes-filtered (the port
  analog of the DAT_00045beb grid + the 0x41b03 strict-gradient test;
  unreachable -> refusal, the labelled divergence from the vendor assert
  FUN_0002a428).
- Campaign::issueShipOrder(owner, fleetIdx, orbiterIdx, targetStar):
  refusals (unknown row, foreign owner, bad star, target==current, no lane
  path); orbiter FIRST leaves orbit via the cited shipLeaveOrbit (0x22127
  kind 3->4 + cell-keyed 0x49de0 free); sets orderTarget; NO range reject
  (S11 SCALE STATUS). UI affordance = fleet-row select + map star click
  (LABELLED PORT CHOICE — see "UI ROAD" above).
- Campaign::shipOrderMarchPhase (advance() order: ...research, MARCH,
  firstContact, combat, expansion): one lane hop per turn toward the focus
  (S11 one-hop + S16 T4 one-sub-turn-per-day); arrival waits one boundary
  at the focus exactly like the aggregate model's pinned shape, so
  firstContactPhase notifies the entered system the same turn (vendor
  contact-at-endpoint FUN_0004a74c 0x4a8c2).
- expansionPhase ORDERED-ARRIVAL BLOCK (before the aggregate claim loop):
  UNOWNED + shipCarriesColonizer (cidx 0x47 in designSlots — the transport
  predicate, recalc 0x49b9b / shipsim.h kCidxColonizer) -> the 0x41cf9 trio
  (owner store 0x41d64 + seedColonyBaseColony 0x41d5e/0x41d7b) + LAND
  (orbiters_ kind-3 analog, orbitCell -1); UNOWNED without colonizer ->
  LAND, NO CLAIM (General-4 negative); OWNED -> LAND, no capture (FUN_
  00039a00 out of scope, named residue). The aggregate loop's fleet_.clear()
  became an erase-if-unordered so mid-march ordered ships SURVIVE the turn.
- UI: map click with a fleet row selected ISSUES the order instead of
  opening the system view (refusal falls through to the t410 ENTRY law);
  the fleet row LOCATION column shows the order FOCUS + ETA 1+hops for
  ordered rows (vendor #146 destination = the issuer's stored target).

MEASURED FIXTURE FACT (fixture-building law worth keeping): Campaign
construction ASSIGNS HOME STARS via pickHomeStars (seed 4243/5-star chain
assigns owners 0/1/2 to stars 0/1/2 — probe: n=5 owners "0 -1 1 2 -1",
n=6 "−1 1 −1 0 −1 2"); the t631-FREEPLANET fixture's setStarOwnerForTest
calls at construction are what make stars "free". A march-target fixture
must FORCE its target unowned AFTER construction or the claim correctly
refuses (this cost one debug cycle; the 942-suite caught it immediately).

PINS test_shiporder_t631.cpp (6 tests, suite 942/0):
  P1 colonizer transport marches 1 hop, claims unowned star (owner store +
     colonise event + lands in orbiters_, fleet_ empty);
  P2 SAME ship WITHOUT the colonizer arrives, LANDS, claims NOTHING;
  P3 two-lane order advances EXACTLY one lane per turn (mid-lane at t+1
     with focus persisted, arrival no earlier than t+2);
  P4 refusals: own star, unreachable star (no lane path), out-of-range,
     foreign owner, stale fleet/orbit row keys — nothing moves;
  P5 ordering an orbiter leaves orbit AND frees its build cell (the
     cell-keyed 0x49de0 free — the pin ALSO fails the pre-existing
     test_orbitcell_torbitcell pin when the leg is broken);
  P6 the aggregate AI auto-launch leg is UNTOUCHED by the march/claim split
     (AI colonises with no order path involved; no aggregate ship ever
     carries an orderTarget).
MUTATION-VERIFIED 4/4 (md5 e83578c664650775073b0b0a16932125 restored
identical after each): M1 colonizer gate removed -> P2 fails (2);
M2 march jumps straight to the focus -> P3 fails (4); M3 mid-march ships
cleared by the aggregate sweep -> P3 fails (3); M4 leave-orbit cell-free
disabled -> P5 + the existing orbitcell pin fail. A fifth mutation
(delete the leave-orbit CALL in issueShipOrder) segfaulted the suite —
caught, but recorded as a crash-catch, not an assertion-catch.

NAMED RESIDUES (this row stays OPEN on them):
  - the UI ROAD is a labelled port choice (fleet-row select + map click);
    the vendor's own click road is unreachable-by-capture (ships.md
    S49/S51/S53) — closing it needs the vendor widget, not more RE here;
  - per-ship POWER budget (+0x88 multi-turn fuel) unmodelled: one hop per
    turn is the cadence ceiling, no fuel exhaustion;
  - invasion of inhabited worlds (FUN_00039a00 capture check, invasion
    modules vs surface defences, the Minions single-module rule from
    General-4) is OUT OF SCOPE — an armed arrival LANDS, it does not fight;
  - the vendor's no-landing scatter (FUN_00049880 step 3 RNG jitter) has no
    port analog — landed ships stay in orbit visibly;
  - the fleet-row LOCATION ETA "1 + remaining hops" is a labelled
    derivation (vendor ETA = round(remaining/speed)+1, 0x50fd4, needs
    per-ship pos/speed the port does not carry).
