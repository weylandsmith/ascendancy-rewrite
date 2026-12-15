# t631-SHIPINPROG — THE IN-PROGRESS SHIP ON THE PLANET GRID (three sub-bugs)

USER REPORT (scratchpad/t631-build-notes.txt line 28, Planet-5, 2026-12-13):
  "Wrong ship art drawn for ship project in progress (apparently always
   enormous), ship art for ship project in progress drawn in wrong location,
   unable to cancel ship project in progress."

Scope split decided at intake: execution against ALREADY-CITED laws
(tORBIT-CELL-B/C) plus one new derivation (the pending design's hull class).
No re-derivation of the class law or the order-time cell law.

## S1 — PORT STATE MEASURED AT INTAKE (code reading, ui.cpp/planetview.cpp)

Paint arm (rewrite/src/ui/ui.cpp ~4347-4412, orbital slot loop):
  item = orbitalSlotItem(star,k)  -> cellItemOccupied = ACTIVE UNION pending pair
  shipIdx = item==23 ? orbitalShipForCell(...) : -1
  midBuildShip = shipIdx<0 && item==23 && orbitalPendingShip(star,k)
  const int hull = shipIdx >= 0 ? orbs[shipIdx].hullClass : 3;   // ui.cpp:4399
  -> THE LITERAL 3 IS SUB-BUG (a). Comment at 4394-4398 states the stale
     reasoning ("the port never queues item 23 for an AI owner"), which
     tORBIT-CELL-C C3 already made stale for the HUMAN: 534/554 human kind-1
     records are class 3, so 20/554 (3.6%) were already drawn wrong, and the
     port draws 100% wrong whenever the player designs a non-Enormous hull.

WHY THE PORT HAS NO PENDING CLASS (the real root cause, seam W2(a)):
  The vendor CREATES the ship record at ORDER time (kind 1, "under
  construction"; tORBIT-CELL F2: the slot marker is stamped at allocation
  0x3f87b, 440/440 kind-1 records carry it) and the ship-design window BINDS
  THAT RECORD (0x39760 get/create on the orbital cell; 0x4df1e init-if-null
  [win+0xab]). The HULL button's cycle 0x4de1a -> 0x4e63c -> redesign 0x4982a
  -> writer 0x4953a `mov [rec+0xaa],dl` therefore mutates the MID-BUILD
  record's class, and the paint arm 0x3c968 reads that same byte.
  The port creates ShipInTransit at COMPLETION (campaign.cpp ~1907), so
  mid-build there is no record: designOrbiterIdx() (ui.cpp:1043) returns -1
  for a star with no orbiter, designHullClass() is -1, the design grid is
  INERT, and the paint arm falls back to the literal 3.
  => sub-bug (a) is not a wrong constant, it is the missing kind-1 record.

## S2 — SUB-BUG (b) LOCATION: the model already stores the ordered cell

orderProject (campaign.cpp:2282-2322) stores pendingCell at ORDER time
(0x38b12 law) and the paint arm resolves the slot from
cellItemOccupied(star, surfaceCells+k) (planetview.cpp:483-490), so a queued
ship paints at slot k = pendingCell - surfaceCells. Measured below (S4).

## S3 — SUB-BUG (c) CANCEL: THE TRIGGER IS CITED, AND THE PORT'S POPUP IS WRONG

EVIDENCE-ROLE chain for cancelling a MID-BUILD (kind-1) ship cell:
  TRIGGER   popup button 53 "Abandon" (msg 0x35 handler 0x3d84c, already
            banked tPLN2-1 P5 — the port's kPbAbandon arm ui.cpp:1903).
  PREDICATE the popup BUILDER's ship-branch gate, read this iteration
            (work/r331_disasm.txt, function containing 0x3d3e4):
              0x3d3e4 mov eax,[eax+0x10]        ; cell array base
              0x3d3e7 mov ax,WORD [edx+eax+0x2] ; word2 of THE CELL
              0x3d3ee and al,0x1                ; ACTIVE BIT
              0x3d3f5 je 0x3d506                ; NOT active -> SHARED TAIL
            So the ship-specific buttons (52 Create Colony 0x3d44b, 57 Invade
            0x3d488, 55 Leave Orbit 0x3d49a, 56 Refit 0x3d4a5) are offered
            ONLY when word2 bit0 (ACTIVE) is set. A QUEUED ship cell
            (byte1 = 0x17 written at order time 0x38b1b, bit0 clear until
            completion 0x3917a — tORBIT-CELL-B F6) jumps to the tail 0x3d506:
            53 Abandon (item != 5) then 0x3d51d Automate-if (rule F 0x385a0
            vetoes Automation on a Ship cell) then 0x3d591 appends 51 Cancel.
            => THE VENDOR'S MID-BUILD SHIP POPUP IS [Abandon, Cancel].
  RESOLVER  0x38840 mode 1 INACTIVE leg 0x38a05 (free byte1) + 0x38a13/0x38a19
            /0x38a1f (+0x52 := 0xffff, +0x54 := 0xff) — already ported as
            abandonCell's pending branch (campaign.cpp:2473-2478).
  So the TRIGGER is NOT unknown: no BLOCKED marker needed for (c).

THE PORT DEFECT (c), measured in rewrite/src/ui/planetwin.cpp:153-181:
popupButtonIds selects the ship branch on `cellItem == 0x17` where the CALLER
(ui.cpp:2386) passes the OCCUPANCY view cellItemOccupied — which includes a
QUEUED build. The vendor's branch additionally requires word2 bit0. Consequence:
a mid-build ship cell offers LEAVE ORBIT (and REFIT when the planet has active
own Docks) — buttons the vendor never offers there — and the port's Leave
Orbit arm (ui.cpp:1963-1986) calls shipLeaveOrbit(planetPopupShipOrbiter) with
planetPopupShipOrbiter == -1 (orbitalShipForCell finds no record for a queued
cell), so it prints "refused" and closes. The player's Cancel/Leave-Orbit
presses do nothing; the one button that works (Abandon) is buried under two
dead ones. FIX: gate the ship branch on the ACTIVE view (cellItemAt == 23) so
a pending ship cell takes the generic tail [Abandon, Cancel], exactly the
vendor's 0x3d3f5 -> 0x3d506 route.

## S4 — SUB-BUG (a): ROOT CAUSE IS THE MISSING KIND-1 RECORD, NOT JUST THE 3

The vendor creates the ship record at ORDER time and binds the DESIGN WINDOW
to it, so the mid-build class is EDITABLE and the paint follows it:
  ORDER      0x3f84b call 0x40de0 (get/create ship record; 0x40e9c stamps
             kind BYTE[+0x58] := 1, 0x40ea2 [+0x59] := planet record),
             then 0x3f87b call 0x39760(planet, cell, rec) stamps the ring-slot
             marker (tORBIT-CELL W3).
  BIND       the shipdesign open path 0x3b80d: 0x3b837 call 0x40de0 (create if
             [ebp-0x1c] == 0), 0x3b860 call 0x39760(planet, [ebp-0x14] = the
             cell) — then 0x3b89a call 0x396cc(planet, cell) and 0x3b8a3 call
             0x4da1c(window, rec) which at 0x4da32 stores
             WORD/DWORD [window+0xab] = THE SHIP RECORD POINTER.
             => the design window's bound object IS the kind-1 record.
  TRIGGER    HULL button msg 50 -> handler arm 0x4de1a -> 0x4e63c:
             0x4e644 ebx = [win+0xab] (the bound record), 0x4e652 ebx =
             [rec+0xa7] >> 24 (class), cycle 0x4e66d inc / wrap at 4, gates
             0x4e67a (class 2 needs restree row 19 mask ds:0x74d1c) and
             0x4e694 (class 3 needs row 31 ds:0x750a0), then 0x4e6d2 call
             0x497a8 (redesign) -> writer 0x4953a `mov [rec+0xaa],dl`.
  PRESENTATION 0x3c968 `movsx ax, BYTE [esi+0xaa]` in the orbital-slot
             producer 0x3c8b0 (esi = 0x396cc(cell) = the kind-1 record).
  => TRIGGER -> PREDICATE -> RESOLVER -> PRESENTATION all on the SAME kind-1
  record. The mid-build hull art IS the design's class, editable while the
  ship is still building. (tORBIT-CELL-C C3 measured exactly this: human
  kind-1 records carry class 3 in 534/554 and class 1 in 20/554 — a real
  distribution, not a constant.)

THE PORT HAS NO SUCH RECORD: ShipInTransit is created at COMPLETION
(campaign.cpp ~1907), so mid-build there is nothing to bind or to read:
  - paint arm ui.cpp:4399 `hull = shipIdx >= 0 ? orbs[shipIdx].hullClass : 3`
    hard-codes 3 (the tORBIT-CELL-C C5 reasoning is now stale for the human);
  - designOrbiterIdx() (ui.cpp:1043) resolves the design window's target to
    THE STAR'S ORBITER, so with a ship pending it returns -1 (no orbiter) and
    the HULL button (ui.cpp:1528-1545) does NOTHING — the player can never
    choose a hull for a new ship, and every player ship is born class 3
    (ShipInTransit::hullClass default 3, campaign.h:212). That is the user's
    "apparently always enormous": not a wrong constant alone, a missing
    pending-design state.

FIX SHAPE (port analog of the vendor's kind-1 record, minimal): carry the
pending design's hull class on the queue pair (PlanetState::pendingHullClass),
initialised at orderProject to the measured human default 3, edited by the
HULL button while a Ship is pending (0x4e63c cycle law + gates), consumed by
the completion tail into ShipInTransit::hullClass, and read by the mid-build
paint arm. NAMED RESIDUE: gizmo placement for a pending design still binds
the star's orbiter (OQ-019 / W2(a) unchanged) — this iteration moves the
CLASS only, not the slot layout.

## S5 — SUB-BUG (b) LOCATION: the model is right, the anchor is the open half

The port stores the ordered ring cell at order time (orderProject 0x38b12 law,
campaign.cpp:2320) and the paint arm resolves slot k from
cellItemOccupied(star, surfaceCells+k) (planetview.cpp:483-490), so the
mid-build ship paints at the ORDERED cell — the model matches the vendor
(0x38b1b stamps byte1 on the clicked cell, 0x3913d/0x3917a honour +0x52).
The remaining candidate is the BLIT ANCHOR: the port centres the half-scale
record in the 70 px slot box (`o + (pitch - w*0.5)/2`, ui.cpp:4404-4408) while
the vendor passes an ANCHOR and lets the blitter compose
dest = anchor + scale*bbox (blitShapeScaleF's own header law). If the smship
records' signed bboxes are NOT centred, centring and anchoring differ by
scale*left — and the Enormous record is the widest, so the error is worst for
the always-class-3 sprite. Measuring next: (i) the vendor's anchor math in the
paint loop 0x3c614..0x3c723, (ii) smship*.shp per-record bboxes.

## S6 — SUB-BUG (c) SHIPPED THIS ITERATION (measured, mutation-tested)

THE PREDICATE, read verbatim this iteration (work/r331_disasm.txt):
  0x3d3c5 `cmp cl,0x17`          byte1 == Ship (the OCCUPANCY byte, 0x38b1b)
  0x3d3c8 `jne 0x3d506`           non-ship -> shared tail
  0x3d3e4 mov eax,[eax+0x10]      slot array base
  0x3d3e7 mov ax,WORD [edx+eax+0x2]
  0x3d3ee and al,0x1              THE ACTIVE BIT (set only at 0x3917a)
  0x3d3f5 je 0x3d506              NOT active -> SHARED TAIL
So a QUEUED ship cell (byte1 = 0x17 written at order time, bit0 clear) enters
NEITHER the ship branch's 55 Leave Orbit (0x3d49a) NOR 56 Refit (0x3d4a5). It
takes 0x3d506 (53 Abandon, byte1 != 5) -> 0x3d51d (Automate: rule F 0x385a0
vetoes item 35 on byte1 == 0x17 BEFORE its own ACTIVE test, so never) ->
0x3d591 (51 Cancel). THE VENDOR'S MID-BUILD SHIP POPUP IS EXACTLY
[Abandon, Cancel].
  TRIGGER  53 Abandon, msg 0x35 handler 0x3d84c (already ported, ui.cpp
           kPbAbandon arm).
  RESOLVER abandonCell's INACTIVE leg 0x38a05 free-byte1 + 0x38a13/0x38a19/
           0x38a1f (+0x52/+0x54 := 0xffff/0xff) — already ported at
           campaign.cpp:2473-2478 and already cancels the queue.
  => TRIGGER IS CITED. No "TRIGGER: UNKNOWN" marker needed; nothing BLOCKED.

THE PORT DEFECT WAS THE BRANCH GATE ALONE (planetwin.cpp popupButtonIds): it
keyed the ship branch on `cellItem == 0x17` where the caller passed
cellItemOccupied (ACTIVE UNION the pending pair), so a queued ship cell was
offered Leave Orbit + Refit whose legs resolve the cell's ship record —
orbitalShipForCell == -1 mid-build (the port creates ShipInTransit only at
completion) — and both refused silently. The one button that WORKS (Abandon)
sat under two dead ones: the user's "unable to cancel ship project in
progress".

FIX (rewrite/src/ui/planetwin.{h,cpp} + the ui.cpp call site): the branch is
`cellItem == 0x17 && cellActive`, cellActive = cellItemAt(star,cell) >= 0
(the ACTIVE view == word2 bit0), and the tail is now an unconditional `else`
so the queued ship reaches 53/51 exactly like 0x3d506. Default `cellActive =
true` keeps every existing caller's answer identical.

PIN: tests/test_create_colony_t631.cpp
P9 queued_ship_cell_offers_only_abandon_and_cancel_t631shipinprog — orders a
Ship into a ring cell, asserts byte1 view == Ship AND bit0 view < 0, asserts
the popup is exactly [Abandon, Cancel] with no Leave Orbit / Refit / Automate,
asserts Abandon CLEARS the queue pair, and controls with the completed (ACTIVE)
cell where Leave Orbit returns. Suite 952 tests, 0 failed. MUTATION CHECK:
deleting `&& cellActive` fails EXACTLY 4 assertions in this pin (525/526/527/
529) and nothing else in the suite — the pin bites, and the old behaviour is
what it rejects.

## S7 — SUB-BUG (b) LOCATION: THE MEASURED ASYMMETRY (kept OPEN)

smship*.shp record bboxes (L,T,W,H) read with the repo's OWN dims law
(shp.cpp tA1, FUN_00061058: W = R-L+1, H = B-T+1), extracted/ascend01/data:
  smship00  class0 L=-39 T=-20 W=81  H=51   content centre (+1, +5)
            class1 L=-62 T=-38 W=105 H=60   content centre (+0.5, -8)
            class2 L=-77 T=-36 W=156 H=66   content centre (+1, -3)
            class3 L=-78 T=-49 W=157 H=90   content centre (0, -4.5)
  smship01  class0 (-33,-16,65,53) class1 (-54,-21,104,74)
            class2 (-79,-35,134,91) class3 (-78,-40,157,94)
  smship02  class0 (-25,-6,70,49)  class1 (-26,-21,79,65)
            class2 (-52,-23,103,61) class3 (-73,-32,141,76)
READ: every class's bbox is CENTRED ON THE ANCHOR (L ~ -(W/2), T ~ -(H/2)),
so under the vendor's blit law (dest = anchor + scale*(L,T), shp.h's verified
FUN_00061058/FUN_0005d5a1 law) all four classes draw centred ON THE SAME
ANCHOR POINT. The port instead CENTRES THE SCALED BITMAP IN THE 70 px SLOT
BOX (ui.cpp: o.x + (70 - W*0.5)/2), whose content centre is o.x + 35 - W/4 +
scale*centre — which MOVES WITH THE CLASS: class 0 centre lands ~+15 px right
of the slot origin, class 3 ~-4 px. So the port's ship sprite position is
class-dependent by ~19 px horizontally while the vendor's is not, AND class 3
(157 px wide -> 78 px at the half scale 0x8000 of 0x3c632) is WIDER THAN THE
70 px SLOT, which is the "apparently enormous" half of the report.
NOT YET CITED (why (b) stays open): the vendor's ANCHOR expression for the
orbital slot in the paint producer 0x3c614..0x3c790. 0x3c657 `imul ecx,ecx,
0x46` (slot index * 70) and the `add eax,0x23` (+35) / `sub eax,ebx` at
0x3c77c/0x3c784 show the vendor ALSO composes from the 70 px pitch and a
half-pitch 35, but the 0x394d8 call at 0x3c669 (ecx = slot*70, ebx = 0xff)
and the 0x76e30 fixed-point call at 0x3c6a1 (al = 0xf2 or 0x96, ebx = 0x100)
are unresolved, so I cannot yet state the anchor as a formula. The t254
witness (planitem record 23 blob x83..151 y127..183 inside box (83,119)+70x70)
justifies CENTRING FOR PLANITEMS; it does not transfer to the ship arm, whose
records carry their own negative anchors. NEXT ITERATION: resolve 0x394d8 and
0x76e30 (or measure the anchor from a screenshot of a class-0 vs class-3 ship
in one slot) and re-derive the ship arm's anchor; do NOT copy the planitem
centring.

## S8 — SUB-BUG (a) ALWAYS ENORMOUS: STILL BLOCKED ON STATE, NOT ON EVIDENCE
S4's chain stands (order-time record 0x3f84b->0x40de0, class writer 0x4953a,
paint reader 0x3c968, window binding 0x3b837/0x3b860/0x4da32 [win+0xab]).
The port has no record between ORDER and COMPLETION, so:
  - the paint arm's literal 3 has nothing correct to read;
  - designOrbiterIdx() (ui.cpp:1046) resolves the design window's target to
    the STAR'S ORBITER, returns -1 while a ship is pending, and the HULL
    button (ui.cpp:1527 arm) therefore does NOTHING for a new ship.
A paint-only fix would read state no TRIGGER can set — that is the seam the
EVIDENCE-ROLE LAW forbids filling. The minimal COMPLETE fix is one change:
carry the pending design on PlanetState (class at minimum, designSlots for
the grid to be honest), set it at orderProject, let the HULL button cycle it
through the SAME hullCycleNext gates, consume it at completion into
ShipInTransit::hullClass, read it in the paint arm. UNVERIFIED RESIDUE to
name in that commit: what class the vendor STAMPS at human order time (the AI
builder 0x40358's class count is measured; the human's creation value is not —
only the outcome distribution 534 class-3 / 20 class-1 of 554 kind-1 records,
tORBIT-CELL-C C3). Default 3 matches both the measured mode and the port's
current ShipInTransit default, so order-time behaviour is unchanged and only
the HULL button changes it.

## S9 — SUB-BUG (a) SHIPPED THIS ITERATION (mutation-tested)

THE CHAIN (all four roles on ONE vendor record — see S4):
  TRIGGER  HULL button msg 50 -> 0x4de1a -> 0x4e63c
  PREDICATE 0x4e67a (class 2 needs restree row 19, ds:0x74d1c) / 0x4e694
           (class 3 needs row 31, ds:0x750a0); writer assert 0x49540
           `cmp dl,4 / jl` -> domain 0..3
  RESOLVER 0x497a8 redesign -> 0x4953a `mov BYTE [rec+0xaa],dl`
  PRESENTATION 0x3c968 `movsx ax,BYTE [esi+0xaa]` in the orbital-slot producer
           0x3c8b0, esi = 0x396cc(cell)
The binding that makes the mid-build record editable at all: order path
0x3f84b -> 0x40de0 (get/create; 0x40e9c stamps kind BYTE[+0x58] := 1) +
0x3f87b -> 0x39760 (stamps the ring-slot marker; 440/440 kind-1 records carry
it), and the design-window open path 0x3b837 -> 0x3b860 -> 0x4da32 which
stores that record at [win+0xab].

PORT (three edits, one state field):
  PlanetState::pendingHullClass (campaign.h) — the queue's copy of [rec+0xaa],
    default 3, reset to 3 by orderProject (per-order, so a class chosen for a
    cancelled project cannot leak forward).
  Campaign::setPendingHullClass / pendingHullClassFor (campaign.h) — the
    HULL button's target when the star has no orbiter yet; domain-checked
    0..3 (0x49540), refuses with nothing queued.
  ui.cpp HULL button: the existing designOrbiterIdx() arm keeps editing an
    existing ship; a NEW else-if arm runs the SAME hullCycleNext gates over
    the queue's class when the star has no orbiter (filled = 0: the 0x497da
    capacity refuse cannot fire on a record that does not exist yet).
  ui.cpp orbital paint arm: `hull = shipIdx >= 0 ? orbs[shipIdx].hullClass
    : camp.pendingHullClassFor(planetStar)` — the literal 3 is GONE.
  campaign.cpp completion tail: the human's new ShipInTransit takes
    ps.pendingHullClass (clamped 0..3). The vendor needs no hand-off (0x49c14
    flips the SAME record's kind 1->3 at 0x49cd6 without touching +0xaa); the
    port's record springs into existence at completion, so without this a
    Large the player chose would silently become Enormous on completion.

UNVERIFIED RESIDUE, stated rather than filled: the class the vendor STAMPS at
human ORDER time is unmeasured. tORBIT-CELL-C C3 measured the OUTCOME
distribution only (human kind-1 records: class 3 in 534/554, class 1 in
20/554). 3 is the mode AND the port's pre-change completion value, so the
order-time default changes nothing observable; only the HULL button moves it,
and that leg is fully cited above. The design GRID still cannot be filled
mid-build (designHullClass resolves through the orbiter — OQ-019 unchanged):
a mid-build HULL press picks the hull the ship is born with but places no
modules. NAMED, NOT SHIPPED.

TESTS (rewrite/tests/test_pendinghull_t631shipinprog.cpp, 5 pins): order-time
default 3; setter domain 0..3 + refusal with nothing queued + hullCycleNext
1->2 through the row-19/31 gates; pendingHullClassFor == -1 with no queue;
THE HAND-OFF (choose class 1, build to completion, the born ship's hullClass
== 1 — the assertion the bug violated); no leak into the next order after
Abandon. Suite 957 tests, 0 failed.
MUTATION CHECKS (each mutant restored after): (i) completion tail back to the
literal 3 -> exactly 1 failure, test_pendinghull:203 `sh.hullClass == 1`;
(ii) orderProject's reset removed -> exactly 1 failure, test_pendinghull:224
`pendingHullClassFor(star) == 3`. Both pins bite on exactly the behaviour they
claim. The (c) mutant (`&& cellActive` removed) fails exactly 4 assertions in
test_create_colony_t631.cpp:525-529 and nothing else in the suite.
