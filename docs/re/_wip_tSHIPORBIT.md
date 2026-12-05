# tSHIP-ORBIT WIP — the vendor two-state ship model (D43 SHIPS-MODEL)

USER LAW (docs/DECISIONS.md D43): a ship is either a SYSTEM object OR
ORBITING a planet; while orbiting it does NOT appear in the system object
list; a newly built ship STAYS in orbit around the planet it was built on.

## W1 VENDOR TWO-STATE LAW — MEASURED FROM DISASM (work/r331_disasm.txt)

The kind byte +0x58 + parent pointer +0x59 ARE the two states (no separate
orbit flag exists — the flag the D43 note asked us not to invent is already
the vendor's own pair):

1. BUILD COMPLETION (sole caller 0x391ba inside the build-completion tail
   FUN_00038f68: `cmp BYTE [planet+0x54],0x17` = pending item 23 SHIP, then
   ecx = 0x396cc(planet, slot +0x52) resolves the ship record from the slot
   word2>>8, then call 0x49c14). Body 0x49c14:
   - 0x49c1a/0x49c20 assert kind in {1,2} (under-construction kinds at the
     build site; the record was allocated at ORDER time — the port collapses
     this to create-at-completion, named seam below).
   - 0x49c37 assert [+0x59] != 0; 0x49c4e/0x49c5e ASSERT
     [planet+0x57] (owner) == ship owner (assert 'ship.cpp' 0x263) —
     +0x59 IS THE BUILD PLANET RECORD at this point.
   - 0x49c71: kind==1 -> [+0x52] := ds:0x12e10 (BIRTH-DAY stamp, the field
     the pip-count law 0x4a96c reads); player gets event 0x11/0x12 via
     0x55a60 (0x49c9d/0x49cc2 — new-ship notices, NOT ported, named seam).
   - 0x49cd3-0x49cd6: **BYTE [ship+0x58] := 3** (ORBIT kind) with
     [ship+0x59] = the build PLANET record (read at 0x49cd3 before the
     store). Then [planet+0xc]>>word = owning STAR index -> star record
     0x13bc5 + idx*96 -> 0x21f58(ship, star): the kind-3 leg SKIPS the
     placement jitter (0x21f7d jne -> 0x22035 cmp 4 -> jne 0x2203d) and only
     ORs the owner bit (1<<[ship+0x56]) into the STAR +0x15/+0x17 masks and
     the lane-end +0x20/+0x16 masks (visibility of the star to the owner).
   - 0x49cfb: 0x49534(ship, hull=[+0xa7]>>24) art registration;
     0x49d0d: 0x4a74c POWER refill (the t101 recharge law).
   => A NEWLY BUILT SHIP IS KIND 3, PARENTED TO ITS BUILD PLANET. The user
   law is the vendor law verbatim.

2. LANDING (FUN_00039810 0x39859, caller 0x4988f = move completion): on a
   free orbital ring slot (byte1==0xFF in [planet+0x18..0x1a] range):
   ship+0x58 := 3, ship+0x59 := PLANET, ring slot byte1 := 0x17 (item 23
   Ship) word2 := 1 ACTIVE (0x39863/0x3986b). An orbiting ship IS an
   item-23 slot entry of the planet record (ships.md §10 already banked).

3. LEAVE-ORBIT (FUN_000220a8 0x220f2..0x22133, callers 0x2222e/0x22286
   per-ship issuer loop, 0x49a6f kind-2 completion, 0x49dc7, 0x4cd0d
   Magnetron, 0x4d038): kind in {3,1,2} -> targetability check
   0x39894(ship, [ship+0x59]) == 0 -> 0x22112: re-read parent, derive its
   STAR via [parent+0xa]>>16, **BYTE [ship+0x58] := 4** and
   **[ship+0x59] := STAR record** (0x22127/0x22130), then assert
   kind==4 && [ship+0x59] == the star argument (0x22133/0x22139, assert
   0x836b0:148). kind 3->4 IS the departure: parent pointer re-points
   PLANET -> STAR.

4. SYSTEM-SCREEN LIST MEMBERSHIP (clip builder 0x1d6bb, ships.md S24 G1
   re-read): `cmp BYTE [ship+0x58],0x4; jne skip` — ONLY KIND 4 (in-system)
   ships get a clip entry (kind := 2 @0x1d6e6); kind 3 = planet clip class
   (0x1d745 leg). An ORBITING ship is therefore structurally absent from
   the system object list — the user's complaint is the vendor law, and the
   port (listing every fleet entry with from==star) violates it.

5. KIND-4 STORES COMPLETE CENSUS (grep `c6 4? 58 04`): 0x2202f (placement
   tail — kind 5 arrival at a star), 0x22127 (leave-orbit, #3), 0x398f5
   (landing NO-FREE-SLOT scatter, ships.md §10), 0x4989c (move-completion
   no-landing), 0x49db9 (0x49d30 fn: init-at-star, ship kind 0 -> 4 +
   parent := star of the planet arg, then 0x220a8). KIND-3 STORES
   (`c6 4? 58 03`): EXACTLY 0x39859 (landing) + 0x49cd6 (build completion).
   No other writer — the two-state law is exhaustive.

## W2 PORT MAPPING (this iteration)

Port ship state is the transit-only vector fleet_ (campaign.h GAP-ROW-16
boundary; expansionPhase CLEARS it every boundary — a kind-3 record CANNOT
live there). Mapping, minimal + cited:
- ShipInTransit gains `orbitStar` (-1 = not orbiting; >=0 = kind 3 parented
  to that star's colonised planet — the port models ONE colonised world per
  star, t406, so the planet record == the star's PlanetState).
- NEW orbiters_ vector = the kind-3 records. buildPhase completion of item
  23 (0x3917e leg analogue) pushes one (0x49cd6 law): owner=o,
  from=target=orbitStar=the build star, birthTurn=turn_ (0x49c7c stamp
  analogue), hullClass default 3 (tSYSSCR-9k).
- systemRowList LOOP A unchanged in FORM (fleet_ = kind-4/5 analogues) —
  orbiters are absent from fleet_ BY CONSTRUCTION, which is the 0x1d6bb
  filter's port analogue. Pin asserts it.
- Ships screen (fleetlist fleetRows, t407 law "EVERY live ship record of
  the owner"): orbiters ARE live records -> fleetRows must include them
  (key carries an orbit flag; ui painter resolves per-flag).
- fleetAllowedFor 0x40ec0 analog counts ALL records (orbiters included).
- checkVictory fleetPending: orbiters count (a ship record exists).
- Departure law (0x220a8 0x22127): Campaign::shipLeaveOrbit(i) moves the
  record orbiters_->fleet_ with orbitStar := -1, from=target=old star
  (parent PLANET->STAR re-point analogue; kind 3->4). UI wiring = tSYS2-2
  (object-list selection), seam named.
- NAMED SEAMS (not invented): (a) under-construction kind-1 record at order
  time (0x391a6 pop subtract ds:0x741dc on completion) — the port charges
  the Ship upop through active-slot accounting instead; (b) new-ship notice
  events 0x11/0x12 (0x49c9d/0x49cc2) not ported (D43 does not ask);
  (c) AI expansionPhase launches synthesize kind-4 transit directly (the
  vendor builds to orbit then issues travel orders; the port's launch
  channel IS the order); (d) cosmos-map pip layer draws fleet_ only —
 orbiters render on the PLANET screen's orbital ring, which the port
 already paints from the active item-23 slot (0x39863 twin).

 ## W3 LANDING (2026-12-05)
 Shipped: campaign.h orbitStar + orbiters_ + shipLeaveOrbit(); campaign.cpp
 buildPhase item-23 completion push (0x49cd6/0x49c7c) + event01 skip
 (0x39117) + checkVictory fleetPending counts orbiters; fleetlist.{h,cpp}
 kind-blind census (0x40f0c) + #143 orbit rows; ui.cpp painter resolves both
 row kinds; planetview vendorShipLegAllowed counts orbiters; sysview.cpp
 LOOP A cites the 0x1d6bb filter (holds by construction). Pins
 test_shiporbit_tshiporbit x3; MUTATION 4/4 CAUGHT (drop push /
 push-to-fleet_ / drop 0x39117 skip / kind-filtered census); suite 776/0;
 GATE_EXIT=0. ships.md S76 banks the law.
 RESIDUE (honest): the planet screen's orbital RING does not yet DRAW the
 orbiting ship sprite from orbiters_ (the ring paints the item-23 slot which
 buildPhase DOES fill; the ship-record linkage slot-index<->orbiter is not
 modeled — tPLN2 work); the leave-orbit UI wire (system-list selection ->
 departure order) is tSYS2-2; the new-ship notice 0x11/0x12 is unmodelled.
