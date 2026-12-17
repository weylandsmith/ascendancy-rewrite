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

## S10 — SUB-BUG (b) CLOSED AT MEASUREMENT: THE VENDOR ANCHOR LAW + THE IN-PROGRESS GHOST/CLIP LAW (t631-SHIPINPROG-B, 2026-12-15)

RESOLVED THE TWO UNKNOWN HELPERS (task's stated blocker — no live RAM needed):
- 0x394d8 = COST PICKER, not geometry (decompile + disasm 0x394d8..0x39556):
  reads the CELL item byte (ecx=[PL+0x10]+cell*4, byte +1); item 0x17 ->
  0x396cc(cell) ship record -> 0x4a41c cost; item 0x23 (Automate) x3 the
  [eax*8+0x73e48] cost table; else table[cost@+62]. Same helper as tSYSSCR14
  (0x3bf78/0x3dd8b census). At 0x3c669 it is called ONLY on the build cell
  (guard 0x3c645 WORD[PL+0x52]==cell), result ebx = COST.
- 0x76e30 = flat 256-byte palette-table FILL (tSELGREY census already said
  "byte-fill, flat table, not a map builder" — LANDED-ARCHIVE 5895); at
  0x3c6a1 it is called with ebx=0x100 AFTER 0x394d8, i.e. it initialises the
  translation buffer the progress blit uses; 0x5cf77 (tSELGREY table-21
  loader) then loads it: 0x3c6bd push esp / call 0x5cf77 (blit #1) and
  0x3c761 push DAT_00048c33+0x1500 / call 0x5cf77 (blit #2, sel-grey table).

THE BLIT LAW (FUN_0005d5a1 scaled branch, decompiled this iteration — the
anchor composition in full): param_4/param_5 are the ANCHOR; the scaled path
computes local_40/local_44 = -(L),-(T) via FUN_0006108c (record bbox L,T at
rec+8/rec+0xc), does `param_4 += L; param_5 += T`, then the four-corner map
FUN_000604e9 gives corner(0,0) -> (param_4 + L*SX, param_5 + T*SY) [16.16].
=> dest = ANCHOR + scale*(L,T) — EXACTLY the port's blitShapeScaleF law
(ui_internal.h tRS-V2p). A record with anchor-centred bbox therefore draws
centred on the ANCHOR at any scale; NO bbox re-centring is done by the vendor.

THE ORBITAL-SLOT ANCHOR (FUN_0003b96c loop 2, Ghidra decompile + capstone
0x3c4d9..0x3c7b7, frame slots loop-top-esp-relative):
- X accum slot +0x324 seeded 13 (0x3c33a), Y accum slot +0x348 seeded 119
  (0x3c355), each +=70 per slot/row wrap (0x3c47e/0x3c4a5/0x3c4a8) — tPLV2 F1.
- Third accumulator slot +0x35c = X + 0x23 (seeded 0x3c3ad, +=70 at 0x3c4a5)
  = SLOT CENTRE X. Both ship blits push it as param_4 (0x3c6db/0x3c787 read
  it, Ghidra `*(puVar11+0x35c)` at both sites).
- Y anchor = slot +0x348 + 0x23 (0x3c6d7 `add eax,0x23`; Ghidra both sites
  `[0x348]+0x23`) = SLOT CENTRE Y.
=> ANCHOR LAW: the orbital ship sprite's anchor is the SLOT CENTRE
   (X_slot+35, Y_slot+35) for EVERY class, EVERY scale — dest =
   centre + 0.5*(L,T) per the blitter law above. The port's
   `o.x + (kOrbitalPitch - w*0.5)/2` centre-the-scaled-bitmap formula lands
   within ~1 px of this for every smship class (bbox is anchor-centred, S7),
   so the ~19 px class-dependent drift S7 feared does NOT exist in the
   current port formula; the port is re-expressed as the vendor's anchor
   form regardless (same pixels, cited law instead of inferred centring).

THE IN-PROGRESS LAW (the actual "wrong place" defect): for the build cell
(cell == WORD[PL+0x52], guard 0x3c645) the vendor does TWO blits:
  (1) GREY GHOST: full ship sprite at the slot-centre anchor, blitted
      THROUGH a translation table (flags=1 -> FUN_0005cf96 table path,
      table built by 0x5cf77 on a stack buffer after 0x76e30's flat fill;
      0x3c6c5..0x3c708 push (1, SX, SY, 0, 0x48c44, Y+35, X+35, sel, shape,
      0x4850c)) — always, regardless of hover.
  (2) THE REAL SHIP CLIPPED TO PROGRESS: the surface descriptor is COPIED
      (5 dwords widget+4..+0x14 -> esp+0x2c0, 0x3c619..0x3c620) with clip
      TOP patched: [esp+0x2c8] = Y_slot + 0x46 - edi (0x3c717..0x3c71c)
      where edi = (WORD[PL+0x50] * 70) / cost (0x3c653 imul 0x46 / 0x3c67a
      idiv ebx — acc*70/cost = progress in SLOT PIXELS). Blit #2 pushes
      (hover?1:0, SX, SY, 0, 0x48c44, (Y+35)-clipTop, X+35, sel, shape,
      &surface-copy) (0x3c769..0x3c7b6 -> 0x5d5a1 at 0x3c451/0x3c708).
      In FUN_0005d5a1 the copy's patched +0xc field is param_1[2] = clip
      TOP; the anchor arg (progress-35) is relative to the clip frame, so
      ABSOLUTE anchor = clipTop + (progress-35) = Y_slot+35 — SAME anchor,
      clipped to the bottom progress px. THE SHIP EMERGES KEEL-FIRST FROM
      THE SLOT FLOOR AS IT BUILDS; the grey ghost shows the full hull
      silhouette above the waterline.
  Non-build cells: [esp+0x2c8] is the UNPATCHED copy of widget+0xc (the 5-
      dword copy runs for every occupied cell at 0x3c619), clip = window
      default, single blit at the same centre anchor. The ghost (1) and the
      clip (2-patch) exist ONLY on the build cell.
PORT DEFECT (b) restated: the port draws the mid-build ship as a full-colour
sprite with NO ghost and NO progress clip, so the player sees a completed
ship where the vendor shows a grey silhouette with a keel rising from the
slot floor — the "wrong place" of the user report (the coloured part is the
bottom progress px of the sprite, not the whole hull).

EVIDENCE-ROLE TAGS: TRIGGER = paint loop FUN_0003b96c loop 2, gate 0x3c645
(build cell); PREDICATE = cell==[PL+0x52] (already ported: pendingCell);
RESOLVER/presentation = blits 0x3c708/0x3c451 (presentation-only roles —
no state mutation ported).

## S11 — S10 CORRECTIONS + THE FULL BLIT-COMPOSITION LAW (same iteration)

S10 wrote blit#2's y-param carelessly; corrected by esp-frame reconciliation
against the Ghidra stable frame (FUN_0003b96c decompile, frame slots: X
accumulator F+0x324 seed 13, X+35 F+0x35c, Y accumulator F+0x348 seed 119,
cell F+0x330, surface-descriptor copy F+0x2c0..0x2d4, clip patch F+0x2c8):

1. 0x76e30 (0x76e30..0x76e47 disasm): edx := pen byte replicated x4
   (mov dh,dl / shl 8 / mov dl,dh x2), ecx := ebx (=0x100), call 0x7a0c0 =
   fill. eax = esp (0x3c69f) = STACK BUFFER. So it FILLS 256 BYTES OF THE
   PEN COLOUR = a FLAT translation table (every source index -> pen).
   0x5cf77 (decompile: rep movsd 0x40 dwords into ds:0x8308) INSTALLS it as
   the ACTIVE screen translation map (tSELGREY F11 law re-confirmed).
2. BLIT #1 (build cell ONLY, guard 0x3c649 WORD[PL+0x52]==cell): full sprite
   at anchor (X+35, Y+35) = SLOT CENTRE, scale esi (0x8000 ship / 0x10000
   other), flags=1 -> table path (0x5cf96 law) THROUGH THE FLAT PEN TABLE
   (pen 0xf2=242, or 0x96=150 when the cell is hovered, 0x3c687..0x3c694).
   => A FLAT PEN SILHOUETTE of the whole in-progress ship at the slot
   centre. THE GHOST IS REAL AND MEASURED.
3. BLIT #2 (every occupied cell; build cell adds the clip patch): surface =
   COPY of widget+4..+0x14 (5 dwords, 0x3c619..0x3c620) with [+0xc] (clip
   TOP) patched to Y_slot + 0x46 - edi ONLY on the build cell (0x3c717).
   edi = WORD[PL+0x50] * 70 / cost (0x3c653 imul 0x46, 0x3c67a idiv ebx,
   ebx = 0x394d8 cell cost; cost for item 0x17 = 0x4a41c design cost).
   y-param = (Y_slot + 35) - clipTop = edi - 35; blitter law (decompile
   FUN_0005d5a1: local_18=param_6 base, corner = param_4/5 + scale*(L,T),
   clip = descriptor [1]/[2]/[3]/[4]) composes dest_abs = clipTop + y-param
   + scale*(L,T) => (Y+70-p) + (p-35) + s*(L,T) = Y+35 + s*(L,T).
   THE TWO EDI TERMS CANCEL: THE SHIP'S ANCHOR IS THE SLOT CENTRE AT EVERY
   PROGRESS; THE VISIBLE PART IS THE BOTTOM p PIXELS OF THE 70 px SLOT
   (clip top Y+70-p, widget bottom below). THE SHIP FILLS THE SLOT UPWARD
   FROM THE FLOOR AS ACCUMULATOR/COST GROWS; THE GHOST SHOWS THE REMAINDER
   AS A FLAT SILHOUETTE. Cross-check blit #1 on the UNPATCHED screen
   surface (clipTop = screen top 0): dest = 0 + (Y+35) + s*(L,T) — same
   anchor law, consistent.
4. HOVER LAW (same blit #2, flags = widget+0xac==cell ? 1 : 0, 0x3c769
   push edi with edi set 0/1 at 0x3c74b..0x3c751): hovered occupied cell
   blits THROUGH THE STICKY TABLE (tSELGREY F11: ds:0x8308 is global, no
   save/restore) = flat pen silhouette of the hovered sprite too. Named
   side-finding, NOT ported this iteration (scope = sub-bug (b)).
5. NON-BUILD OCCUPIED CELL: [F+0x2c8] is the UNPATCHED copy of widget+0xc
   (screen clip top 0), single blit, anchor = slot centre, scale 0.5 ship.
   The port's current centring formula o+(70-w*0.5)/2 lands within 1 px of
   centre+s*(L,T) for every smship bbox (S7 bboxes are anchor-centred), so
   the ~19 px drift S7 feared does NOT apply to the shipped formula — the
   real defect is the MISSING GHOST + PROGRESS CLIP on the build cell,
   which is what makes the user see the ship "in the wrong place" (a full
   colour hull where the vendor shows a grey ghost + bottom-p fill).

EVIDENCE ROLES: TRIGGER paint loop 0x3c4d9 cell loop + PREDICATE 0x3c649
(build cell) — both cited; 0x76e30/0x5cf77/0x5d5a1 = RESOLVER/presentation;
no state mutation ported. 0x394d8 = COST PICKER (cost of the cell's item;
item 0x17 -> 0x396cc record -> 0x4a41c = sum over design components,
decompile: FUN_0004a3d4 loop over [DAT_687c]+0xab != -1 summing table
[0x76552 + ([..+0xa8]>>24)*0x6a]) — geometry role NIL, S10's tag stands.

## S12 — THE COMPLETE BUILD-CELL PAINT LAW (t631-SHIPINPROG-B, closed at measurement)

Full arg mapping of the two build-cell blits (esp-frame reconciliation of
0x3c6c5..0x3c708 / 0x3c769..0x3c7b6 against the Ghidra frame of
FUN_0003b96c; FUN_0005d5a1 decompiled: param_1 = surface {pixels,clipL,
clipT,clipR,clipB}, dest = (param_4,param_5) + scale*(L,T), clip tested in
the SAME space as param_1[1..4]):

BLIT #1 GHOST (build cell ONLY, guard 0x3c649 WORD[PL+0x52]==cell):
  0x3c687..0x3c694 pen al = 0xf2 (242), or 0x96 (150) if widget+0xac == cell
  (hovered); 0x76e30 (0x76e30..0x76e47: pen byte replicated x4, ecx=0x100,
  call 0x7a0c0 fill) FILLS A 256-BYTE FLAT PEN TABLE on the stack; 0x5cf77
  installs it into the sticky global ds:0x8308 (tSELGREY F11 re-confirmed);
  blit flags=1 -> table path -> EVERY non-transparent pixel of the FULL
  sprite draws as the pen colour = SILHOUETTE at anchor (X+35, Y+35), scale
  0x8000 ship / 0x10000 other. 0x5cf77's body (decompile: rep movsd 0x40
  dwords -> 0x8308) = INSTALL, not draw.

BLIT #2 THE REAL SPRITE CLIPPED TO PROGRESS (every occupied cell; the clip
  patch is build-cell only): surface = 5-dword COPY of widget+4..+0x14
  (0x3c619..0x3c620) with clip TOP patched [copy+8] = Y_slot + 0x46 - edi
  (0x3c717..0x3c71c), edi = WORD[PL+0x50]*70 / cost (0x3c653 imul, 0x3c67a
  idiv; cost = 0x394d8 cell cost, item 0x17 -> 0x4a41c design sum). y-param
  = (Y+35) - clipTop (Ghidra `+0x23 - [0x2c8]`), x-param = X+35. Blitter
  composes dest_abs = clipTop + y-param + s*(L,T) = Y+35 + s*(L,T): THE
  ANCHOR TERMS CANCEL — ANCHOR = SLOT CENTRE AT EVERY PROGRESS; the visible
  part = rows >= Y+70-p = THE BOTTOM p PIXELS OF THE 70 px SLOT. The ship
  fills the slot upward from its keel as acc/cost grows; the ghost shows
  the rest as a flat silhouette. flags = hovered?1:0 (0x3c74b..0x3c751);
  when hovered the real sprite goes through TABLE 21 ([0x48c33]+0x1500
  installed 0x3c756..0x3c761, measured tSELGREY F12 partial-grey) — ported
  as the plain sprite, hover-grey NAMED SEAM.
  Non-build cells: [copy+8] = the unpatched widget clip top (0), single
  blit, no ghost. Anchor law identical.

ANCHOR LAW (sub-bug (b) answer): X = X-slot-accumulator + 0x23 (slot +0x35c,
seeded 0x3c3ad = X+35, +70 per column 0x3c4a5), Y = Y-accumulator + 0x23
(0x3c6d7/0x3c77c `add eax,0x23`). dest = anchor + scale*(L,T) (FUN_0005d5a1
corner map via FUN_000600604e9: corner(in) = (in+L,T)*S - (L,T) + anchor,
verified algebraically from the decompile). The port's o+(70-w*s)/2 centre
formula agrees within 1 px for every smship bbox (anchor-centred, S7), so
the POSITION was never the defect; the defect is the MISSING GHOST +
PROGRESS CLIP — the port paints a full-colour completed ship where the
vendor shows a flat-pen silhouette plus the hull emerging keel-first from
the slot floor. t631 note "greyed-out structure outline isn't always
displayed when a project has been queued" (Planet Screen #2) is the SAME
law for non-ship items (ghost scale 1.0) — one fix covers both notes.

## S13 — BLIT #2 CLIP-SPACE RESOLUTION (the last uncertain link, t631-SHIPINPROG-B)

FUN_0005d5a1's clip fields are param_1[1..4] = the SURFACE DESCRIPTOR's clip
rect, min'd against the SURFACE dims (decompile: piVar24 = *param_1 = the
surface's own shape record — piVar24[1]/[2] = width-1/height-1, piVar24[0] =
its pixel base which the dest pointer arithmetic uses as base + x + y*stride
+ param_6; param_6 = 0x48c44 = the screen pixel base at BOTH orbital blits).
So the clip rect is ABSOLUTE SCREEN SPACE (for the full-screen surface
0x4850c it is (0,0,639,479), and min(clipR, surfaceW-1) is a no-op) — NOT
record-local. The patched copy's clip TOP (Y_slot + 0x46 - p, an absolute
screen y) is therefore in the same absolute space as the slot coordinates,
and the y-parameter is passed RELATIVE to that clip top ((Y+35) - clipTop),
which the blitter resolves back to the absolute anchor Y+35. The only
self-consistent reading (the alternative — treating the y-param as absolute
— would draw the in-progress ship ~150 px ABOVE its slot, which the vendor
demonstrably does not do):

  IN-PROGRESS PAINT LAW (build cell only, 0x3c645 gate WORD[PL+0x52]==cell):
    p      = WORD[PL+0x50] * 70 / cost          (0x3c653/0x3c67a, cost 0x394d8)
    clipTop= Y_slot + 70 - p                    (0x3c717)
    ghost  = FULL sprite, flat pen (242, 150 when hovered), anchor (X+35,Y+35)
    real   = sprite at the SAME anchor, drawn through the clip -> only rows
             >= clipTop survive = THE BOTTOM p PIXELS OF THE 70 px SLOT.
  Scale 0x8000 for item 0x17 (ship), 0x10000 otherwise — the SAME scale for
  ghost and real (esi feeds both pushes), so the ghost is half-size for a
  ship and full-size for a structure (this is why the user's Planet-Screen
  note #2 "a greyed-out structure outline isn't always displayed when a
  project has been queued" is the SAME law as ship note #5).

## S14 — S13 CORRECTED: BLIT #2 CLIP-ORIGIN RESOLUTION + THE PORT'S DOUBLE-CENTRING DEFECT

S13's "clip is absolute and the anchor terms cancel trivially" was WRONG about
the mechanism; the decompile of FUN_0005d5a1 shows the clip ORIGIN is ADDED
BACK into the corner coordinates: the corner setup adds param_1[1] (clip L)
into corner1 (`DAT_0000841c = local_3c + param_4 + iVar3`) and param_1[2]
(clip T) into the y-corners (`_DAT_0008afd0 = local_38 + param_5 + piVar20`),
and the row loop starts at max(corner y, clip top) in the SAME surface space
as the destination address base + x + y*stride. So param_4/param_5 are
CLIP-RELATIVE: dest_abs_y = clipTop + param_5 + scale*(L,T).

  BLIT #1 (ghost, build cell only): surface = &DAT_0004850c (ambient clip
    0,0), y param = Y_slot+35 -> dest = Y_slot+35 + s*(L,T). Full sprite,
    flat-pen table (0x76e30 fill pen 242 / 150 hovered + 0x5cf77 install +
    flags=1 table path) = SILHOUETTE at the slot centre.
  BLIT #2 (every occupied cell; clip patch build-cell only): surface = the
    widget-descriptor COPY at esp+0x2c0 with clip TOP patched to
    Y_slot + 0x46 - p (0x3c717; p = WORD[PL+0x50]*70 / cost, idiv), y param
    = (Y_slot+35) - clipTop = p-35, x param = X_slot+35 (unpatched clip L=0).
    dest_abs = clipTop + (p-35) + s*(L,T) = Y_slot+35 + s*(L,T): THE CLIP
    ORIGIN AND THE p-TERM CANCEL — the sprite stays anchored at the SLOT
    CENTRE at every progress, and only rows >= Y_slot+70-p survive = THE
    BOTTOM p PIXELS OF THE 70 px SLOT. Ship fills the slot upward from its
    keel; the ghost shows the rest as a flat silhouette. p>=70 -> whole
    sprite + ghost (completion clears the build cell anyway).

THE PORT DEFECT (b) RESTATED (arithmetically, from the shipped formula):
blitShapeScaleF's x,y ARE the vendor anchor (it adds scale*L itself —
vendortext.cpp:226-230), but ui.cpp passes x = o.x + (70 - w*0.5)/2, which
ADDS a second centring: dest_left = o.x + 35 - w_scaled/2 + s*L. For the
anchor-centred smship bboxes (L=-W/2) that is o.x + 35 - w_scaled — i.e. the
sprite centre lands at the slot's LEFT EDGE, off by w_scaled/2 (~20 px class
0, ~39 px class 3 — the user's "drawn in the wrong place", worst for the
Enormous hull). FIX: pass the SLOT CENTRE (o.x+35, o.y+35) as the anchor and
let blitShapeScaleF apply scale*(L,T) — the vendor's own composition. The
planitem arm's top-left centring formula is KEPT (it is pixel-identical to
the anchor law for the anchor-centred planitem bboxes, t254 witness blob
x83..151 in box (83,119) => L=-W/2, anchor X+35 -> X+0).

PORT SHAPE (t631-SHIPINPROG-B):
  orbitalBuildProgressPx(camp, star, k) = -1 unless pendingCell ==
    surfaceCells+k && pendingItem >= 0 (vendor gate 0x3c649 WORD[PL+0x52]);
    else p = buildAcc*70/cost (idiv truncation), clamped [0,70].
  orbitalBlitAnchor(k) = origin(k) + (35,35).
  orbitalBuildPen(hovered) = 150 : 242 (0x3c687..0x3c694).
  Paint (build cell): ghost = blitShapeFlatPen(anchor, scale, pen) then real
  sprite at the SAME anchor clipped to {o.x, o.y+70-p, 70, p}; ghost first
  (0x3c6c5 precedes 0x3c7b7). Non-build cells: single blit, anchor law, no
  clip. Hover-grey of the REAL sprite through table 21 (0x3c756 install) =
  NAMED SEAM, not ported (partial-grey map tSELGREY F12).


## S15 — S14 VERIFIED AT BYTE LEVEL + TWO CORRECTIONS (t631-SHIPINPROG-B2 port iteration)

Byte-level re-derivation of the blit-#2 stack slots (objdump work/ascend_restored.bin
0x3c5f3..0x3c7b7) CONFIRMS S14's cancellation. esp-slot bookkeeping (E0 = esp at
0x3c60d, the surface-copy site):
  * 0x3c60d lea 0x2c0(%esp),%edi + 5x movsl  -> copy = widget+4..+0x14 (5 dwords)
    at E0+0x2c0; the clip patch 0x3c71c `mov %eax,0x2c8(%esp)` writes copy+4.
  * blit #2 pushes 6 dwords before reading 0x2d8(%esp) (0x3c769 push edi/esi/esi,
    0x3c773 push 0) -> 0x2d8@(E0-0x10) == E0+0x2c8 == THE PATCHED COPY DWORD.
  * 0x3c76c reads 0x354@(E0-0x0c) == E0+0x348 == the SAME Y-accumulator slot the
    clip patch reads at 0x3c710; 0x3c787 reads 0x374@(E0-0x18) == E0+0x35c == the
    X-accumulator (seeded X+0x23 at 0x3c3b7). The jmp 0x3c451 lands on the ghost's
    own `call 0x5d5a1` with esp == E0-0x24 after 10 pushes, so `lea 0x2e4(%esp)`
    == E0+0x2c0 == the copy. y-param = (Y+0x23) - clipTop, dest_abs = clipTop +
    y-param + s*(L,T) = Y+35 + s*(L,T). CANCELLATION PROVEN, not inferred.

CORRECTION 1 (clip SHAPE): the patched copy is the WIDGET's clip rect (PLANETALLOC
TYPE 7 = full screen 0,0-639,479, windows.txt ln1486) with ONLY the TOP dword
patched (0x3c71c writes copy+4 = Y_slot+0x46-p; copy+8/+0xc/+0x10 = the widget's
own right/bottom/left, untouched). The build-cell clip is therefore a TOP-ONLY
HALF-PLANE (rows >= Y_slot+70-p, x unclipped by the vendor), NOT the 70-px slot
box the NEXT ACTION row sketched ({o.x,o.y+70-p,70,p}). The port clips
{0, o.y+70-p, screen_w, screen_h-(o.y+70-p)} — the vendor's half-plane. (A
slot-box clip would chop wide Enormous-class hulls the vendor lets bleed into
the neighbouring column; the port follows the vendor.)

CORRECTION 2 (NEW GATE, named seam — NOT ported this iteration): the loop
maintains two visibility flags. 0x334 (per-PLANET, set once at 0x3c344..0x3c383):
0 iff planet owner ([PL+0x57]) == local player (ds:0x7458e) OR the planet's item
array contains item 0x19 (0x3958c(25) != 0xffff); else -1. 0x338 (per-CELL,
0x3c501/0x3c53b): -1 iff the cell's item byte == 0x17 (ship) AND the ship
record's owner ([ship+0x54]>>16) != local player. THE DRAW GATE at 0x3c6a6
(ghost) and 0x3c723 (real sprite, non-build path AND post-patch build path):
draw iff 0x334==0 OR 0x338==-1. On the PLAYER's own planet 0x334==0 always, so
every cell draws — the port's unconditional paint matches there (the only view
the port reaches in normal play). On a FOREIGN planet the vendor hides
structures and shows only foreign-owned ships; the port paints everything.
Pre-existing visibility gap, orthogonal to the build-paint law: NAMED SEAM
t631-SHIPINPROG-B2-VIS (needs the foreign-planet view exercised + item-0x19
identity measured before porting).

ALSO CONFIRMED: single blit site 0x3c73b draws EVERY occupied cell (build and
non-build alike) at the anchor law — the clip patch at 0x3c71c only runs on the
build path — so the anchor fix applies to COMPLETED ships too (the port's
double-centring o+(70-w*0.5)/2 is wrong for every occupied cell, worst for the
Enormous class, exactly the user's report). Ghost scale == real scale (esi:
0x8000 ship / 0x10000 other, 0x3c628..0x3c632, feeds both blits' push pairs).

## S16 — A2 THE MID-BUILD DESIGN GRID: THE VENDOR'S SUBJECT IS ONE RECORD, THE PORT'S IS THE QUEUE PAIR (t631-SHIPINPROG-A2, 2026-12-17)

THE QUESTION (STATE.md NEXT): while a ship is under construction the vendor's
design window edits the ORDER-TIME kind-1 record (S4/S9 binding 0x3b837 ->
0x3b860 -> 0x4da32 [win+0xab]), so its grid, HULL cycle, cost readout and
stats are all LIVE mid-build. The port binds the star's ORBITER
(designOrbiterIdx, ui.cpp:1106) which does not exist until completion, so
designHullClass() returns -1 and the grid pick goes inert. What EXACTLY must
the queue carry, and which arms change?

MEASURED (payload disasm, work/r331_disasm.txt; all roles on the ONE record
at [win+0xab]):
  PLACE 0x49698 (TRIGGER click arm 0x4e3bb: rect clip 0x4e3c6..0x4e3e8 then
    the CACHED hover cell ds:0x6974 — the click does not re-pick):
      0x4969b `cmp ebx,[eax+0x15a]; jg refuse`   ordinal > cap refused,
                                                 ordinal == cap ADMITTED
      0x496ae/0x496cc slot stride 7, gizmo byte at +0xab
      0x496b4 `cmp cl,ch; je refuse`             same id in same slot refused;
                                                 duplicates ACROSS slots legal
      0x496b8 `cmp ch,0xff; jne skip; inc [eax+0x15e]`  filled++ iff was empty
      0x496d3 call 0x49acc                        RECALC after every write
  REMOVE 0x496e4: `cmp BYTE [slot],0xff; je refuse` 0x496f5, `dec [eax+0x15e]`
    0x496f7, slot:=0xff 0x496fd, recalc 0x49acc 0x49704.
  RECALC 0x49acc (PREDICATE for the cost readout AND the build): zeroes the
    record's stat block [rec+0x00..0x30], then for every occupied slot adds
    the gizmo row's stats (0x49b36 skip 0xff, 0x49b3f `[slot+0xa8]>>24` gizmo
    id -> 0x6a-stride gizmo row at 0x7650c, sums +0x52/+0x56/+0x5e ...).
  COST 0x4a41c (PREDICATE +0x52 industry term): hull table {70,170,240,410}
    indexed by class + FUN_0004a3d4's per-slot sum of gizmo +0x46 (Industry)
    over slots [0, cap) EXCLUSIVE. The production tick prices through
    0x394f1 -> item 0x17 (Ship) leg 0x4a41c on the SAME record — so gizmos
    placed mid-build RAISE the build cost the accumulator is measured
    against. The port's pendingCostFor uses the table COST for item 23
    (buildCostWord) — the pending-design module sum is the missing term.
  HULL CYCLE 0x4e63c -> redesign 0x497a8: refuses when new cap < [rec+0x15e]
    (0x497da), sweeps occupied slots down (0x497ec), re-copies the class NAME
    (0x49838). The SAME redesign runs on a mid-build record — with slots now
    placeable on the port's queue pair, the port's setPendingHullClass must
    apply the SAME refuse+sweep (S9 shipped it with filled hard-wired 0,
    which was correct only while nothing could be aboard).
  NAME LAW: 4141-save census (tSHIPYARD5 F3) — rec+0x34 is the class name in
    40608 rows verbatim, player names in the rest; 0x49838 re-copies the class
    name on EVERY successful redesign. The port's completion tail sets
    designName only for AI ships, so a human ship is born named "Small"
    (struct default) whatever its class — fixed by the handoff below.

PORT (subject = the queue pair, mirroring the vendor's one-record model):
  PlanetState.pendingDesignSlots[25] + pendingDesignFilled — the queue's copy
    of [rec+0xab slots]/[rec+0x15e]; reset per-order next to pendingHullClass.
  placePendingGizmo/removePendingGizmo — 0x49698/0x496e4 verbatim on the
    queue pair, gated on pendingItem == Ship (only a SHIP record exists for
    the window to bind — 0x4da32 binds what 0x40de0 made, kind 1).
  setPendingHullClass — now runs the 0x497da refuse + 0x497ec sweep on the
    pending slots (S9's filled=0 assumption is retired by this task).
  Completion handoff (campaign.cpp ~1950): the born ShipInTransit takes
    pendingDesignSlots/Filled/designName=kHullClassNames[class] alongside
    hullClass (vendor: same record kind 1->3 at 0x49cd6, nothing copied
    because nothing moved — the port MOVES the record into orbiters_, so the
    slots move with it).
  ui.cpp: designHullClass falls back to pendingHullClassFor (the window's
    subject); a new designSlotsView() returns orbiter slots or the queue's;
    the five record-reading arms (place 1729, remove 3062, cost readout 6944,
    stat rows 7014, grid paint 7064) all take the fallback. Grid pick was
    already routed through designHullClass so it goes live with the fallback.

## S17 — A2 SHIPPED (t631-SHIPINPROG-A2, 2026-12-17; suite 1023/0, gate green)

WHAT LANDED (all four legs of S16's port):
  campaign.h PlanetState: pendingDesignSlots[25] + pendingDesignFilled,
    reset per-order in orderProject; accessors pendingDesignSlotsAt (SHIP-
    gated: 0x40de0 makes a SHIP record, a queued Farm has no [win+0xab]),
    pendingDesignFilledFor, placePendingGizmo (0x49698 verbatim: >cap
    refuse / ==cap ADMITTED / same-id refuse / filled++ iff 0xff),
    removePendingGizmo (0x496e4), setPendingHullClass now runs the 0x497da
    refuse + 0x497ec sweep on the pending slots (S9's filled-hardwired-0
    premise retired), pendingHullClassFor now gates on pendingItem == Ship.
  campaign.cpp completion tail: the born ShipInTransit MOVES the pending
    slots/filled onto itself + designName = kHullClassNames[class] (the
    0x49838 re-copy law; rename UI is named residue).
  campaign.cpp pendingCostFor: NEW Ship leg 0x394fd -> 0x4a41c — a Ship
    queue prices from the DESIGN RECORD (hull table {70,170,240,410} +
    module Industry over [0,cap) exclusive), NOT the planitem table's 20.
    MEASURED consequence: a default Enormous queue costs 410 IND, not 20
    (probe: seed 2024 completes at t410 at IND 1). planetview.cpp's days
    estimate now uses the same picker (0x39558 calls 0x394d8 too), so the
    planet-screen estimate and the tick gate agree again.
  ui.cpp: designHullClass falls back to pendingHullClassFor; NEW
    designSlotsView/designNameView resolve the BOUND record (orbiter else
    queue pair); place (0x4e3bb arm), remove (0x4e485 arm), cost readout,
    stat bars, grid paint, and the HULL-cycle filled count all route through
    it — the grid is LIVE while a ship builds.
TESTS: rewrite/tests/test_pendingdesign_t631shipinproga2.cpp, 5 pins (fresh
  record empty + Farm has no subject; place/remove law incl. phantom-slot
  admitted + cross-slot duplicates + overwrite-no-double-count; hull cycle
  refuse 0x497da + sweep 0x497ec compaction {0,2,5}->{0,1,2}; hand-off onto
  the born ship incl. designName "Small"; price law 70 -> 70+Industry ->
  phantom slot free -> Medium re-sweep prices both). Suite 1023 tests 0
  failed (was 1018; 5 new).
MUTATION CHECKS: (i) hand-off line removed -> exactly the hand-off test
  fails (2 assertions); (ii) Ship cost leg disabled -> exactly the price
  test fails (4 assertions) — each pin bites its own law.
WIRING PINS MOVED (legitimately, all annotated in place): test_designdays
  kHullCapTable[orb.hullClass] -> [hc]; test_hullclass_torbitcellc name-copy
  count 2 -> 3; test_automation_tsysscr14 pendingCostFor window widened +
  planetview pin now statusDays(camp.pendingCostFor(star); the two ship-build
  fixtures (test_shiporbit, test_orbitalship_tpln23) pick Small (70) so the
  400-turn budget holds at IND 1 under the REAL 0x4a41c price — they passed
  before only because the port priced a Ship at the planitem's launch-cost 20.
NAMED RESIDUES (open, honest): (a) the vendor's mid-build record also carries
  the per-slot STRIDE-7 stat bytes and [rec+0xa8] gizmo-dword identity; the
  port models slot-id + filled only (OQ-019's remaining scope). (b) rename:
  the port has no design-rename UI; the hand-off copies the class name per
  0x49838 (40608/43304 census rows are class names anyway). (c) the AI's
  0x40358 builder never queues Ship in the port (arm lists are shield/weapon
  only), so the Ship cost leg only moves human queues — matches the corpus
  (AI ships are builder-created kind-1 class 1, tORBIT-CELL-C C3).
