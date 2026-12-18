// SPDX-License-Identifier: GPL-3.0-or-later
// tFLEETROWCLICK — THE FLEET ROW CLICK IS KIND-TYPED, AND KIND 5 POPS THE
// SCREEN STACK (it opens no screen).
// LAW (docs/re/_wip_tFLEETROWCLICK.md F1..F6, disasm work/ascend_restored.bin):
//   fn_0x51cc4 (FLEETWND msg-0x1c01 handler) 0x51f3b resolves the clicked
//   row's SHIP RECORD through the STATSHIPLST row array ([rec+0xab] ->
//   fn_0x32fa4 -> [rec + idx*8 + 0xc7]), then 0x52059 dispatches on the
//   record's KIND BYTE [item+0x58] (`dec al; cmp al,4; ja ret0` -> domain
//   1..5) through the jump table at static 0x3d100. THE TABLE IS RELOCATED:
//   read out of save 41 of work/r1/t299-leg-20261104-195933 by
//   scripts/tFLEETROWCLICK_ring3.py it sits at guest 0x211100 holding
//   {P0+0x51fb5, P0+0x51fb5, P0+0x51fb5, P0+0x51ff6, P0+0x52037} (P0 =
//   B-0x88 = 0x1bf450), which also re-confirms tGATEOWNER F1's template.
//     kind 1/2/3 -> 0x51fb5 DAT_00043508 := [item+0x59] (parent PLANET) +
//                    ring-A code 1 param 17 (SET-STATE 17, the planet view)
//     kind 4     -> 0x51ff6 DAT_00043504 := [item+0x59] (the STAR) +
//                    ring-A code 1 param 16 (SET-STATE 16, the system view)
//     kind 5     -> 0x52037 ring-A CODE 3, param 0, NO datum
//   The ring-A consumer is fn_0x55df4; ITS code table is relocated too (the
//   file bytes at 0x41220 are garbage; the runtime operand at 0x55e86 is the
//   guest-linear 0x215220 in the same save). Resolved arms: code 1 -> 0x55e8e
//   SET-STATE(param), code 3 -> 0x55ead `mov edx,-1; call 0x57020` =
//   POP-STATE. fn_0x57020 pops the 16-deep history ring (core+0x4736) and
//   SET-STATEs the popped id; depth 0 returns 0 WITHOUT touching state
//   (0x57024..0x57035). SO KIND 5 OPENS NO SCREEN — it backs out one level.
// PORT MAPPING (the tSHIP-ORBIT record split): orbiters_ entry = kind-3
// analog; a fleet_ record with orderTarget < 0 is IN SYSTEM (kind-4 analog —
// shipLeaveOrbit clears orbitStar and sets target = from, then the HOLD law
// parks it); a fleet_ record with orderTarget >= 0 is IN TRANSIT (kind-5
// analog, the fn_0x22243 store).
// Pins: P1 the three-way kind table; P2 the two screen-entry side-effect
// invariants the resolvers imply (planet entry sets the planet datum + state
// 17; system entry sets the star datum + state 16); P3 pop-at-bottom is a
// NO-OP (0x5702f), NOT an exit. Mutation anchors: swapping the kind-3/kind-4
// arms fails P1; dropping the datum assignment fails P2; making a bottom-of
// -stack pop exit fails P3.
#include "game/campaign.h"
#include "ui/fleetlist.h"
#include "ui/statuslaw.h"
#include "ui/sysview.h"

#include "harness.h"

#include <cstdio>

namespace {
namespace ag = ascend::game;
namespace au = ascend::ui;

// P1 — the kind table (0x52059 domain 1..5 mapped onto the port's record
// split). No vendor data needed: this is pure record-shape -> action.
TEST(fleet_row_click_kind_table_tfleetrowclick) {
    ag::ShipInTransit orbit;  // kind-3 analog: orbitStar set
    orbit.owner = ag::kPlayer;
    orbit.orbitStar = 3;
    orbit.orderTarget = -1;
    CHECK(au::fleetRowKindAction(orbit) == au::FleetRowAction::PlanetView);

    ag::ShipInTransit insystem;  // kind-4 analog: in fleet_, no order
    insystem.owner = ag::kPlayer;
    insystem.orbitStar = -1;
    insystem.orderTarget = -1;
    insystem.from = 2;
    insystem.target = 2;  // shipLeaveOrbit's target = from (in system)
    CHECK(au::fleetRowKindAction(insystem) == au::FleetRowAction::SystemView);

    ag::ShipInTransit transit;  // kind-5 analog: marching to an orderTarget
    transit.owner = ag::kPlayer;
    transit.orbitStar = -1;
    transit.from = 2;
    transit.target = 5;
    transit.orderTarget = 5;
    CHECK(au::fleetRowKindAction(transit) == au::FleetRowAction::PopScreen);

    // The kind-3 arm WINS over an order: the vendor tests the kind byte, not
    // the order, so an orbiting record with a stale orderTarget still reads
    // kind 3 (0x52059 reads [item+0x58] only).
    ag::ShipInTransit orbitStale = orbit;
    orbitStale.orderTarget = 7;
    CHECK(au::fleetRowKindAction(orbitStale) == au::FleetRowAction::PlanetView);
}

// P2 — THE DATUM each resolver stores (0x51fb5 DAT_00043508 := [item+0x59]
// parent planet; 0x51ff6 DAT_00043504 := [item+0x59] star; 0x52037 stores NO
// datum — it posts ring code 3 with ebx=0/ecx=0). fleetRowDatumStar is the
// port's [item+0x59] analog; ui.cpp feeds it into planetStar / `selected`.
TEST(fleet_row_click_datum_tfleetrowclick) {
    ag::ShipInTransit orbit;  // kind-3 analog
    orbit.owner = ag::kPlayer;
    orbit.orbitStar = 3;
    orbit.from = 3;
    orbit.target = 3;
    orbit.orderTarget = -1;
    CHECK(au::fleetRowDatumStar(orbit) == 3);  // parent planet's star

    ag::ShipInTransit insystem;  // kind-4 analog (leave-orbit: target = from)
    insystem.owner = ag::kPlayer;
    insystem.orbitStar = -1;
    insystem.from = 2;
    insystem.target = 2;
    insystem.orderTarget = -1;
    CHECK(au::fleetRowDatumStar(insystem) == 2);  // the star it sits in

    ag::ShipInTransit transit;  // kind-5 analog: NO datum (0x52037)
    transit.owner = ag::kPlayer;
    transit.orbitStar = -1;
    transit.from = 2;
    transit.target = 5;
    transit.orderTarget = 5;
    CHECK(au::fleetRowDatumStar(transit) == -1);  // kind 5 stores nothing
}

// P2b — the two state pushes the resolvers post (ring code 1, param 17 for
// kind 3 / param 16 for kind 4) land as screen-stack levels; kind 5 pops.
TEST(fleet_row_click_pushes_state_tfleetrowclick) {
    au::ScreenStack stack(au::kScreenFleet);
    stack.push(au::kScreenSystemView);  // kind-4 resolver: SET-STATE 16
    CHECK(stack.top() == au::kScreenSystemView);
    stack.push(au::kScreenPlanet);      // kind-3 resolver: SET-STATE 17
    CHECK(stack.top() == au::kScreenPlanet);
    CHECK(stack.depth() == 3);
}

// P3 — KIND 5 POPS, AND A POP AT THE BOTTOM IS A NO-OP (fn_0x57020
// 0x57024..0x57035: depth word [core+0x4754]>>16 == 0 -> return 0, state
// untouched). The port's ScreenStack::escape() returns false at the bottom;
// the caller must then leave the screen alone (NOT quit, NOT wrap).
TEST(fleet_row_click_kind5_pops_and_bottom_is_noop_tfleetrowclick) {
    au::ScreenStack stack(au::kScreenMap);
    stack.push(au::kScreenFleet);
    stack.push(au::kScreenSystemView);
    CHECK(stack.top() == au::kScreenSystemView);
    // kind-5 row click: pop one level -> back to the fleet screen.
    CHECK(stack.escape());
    CHECK(stack.top() == au::kScreenFleet);
    // Pop again -> map (the bottom).
    CHECK(stack.escape());
    CHECK(stack.top() == au::kScreenMap);
    // At the bottom the vendor pop returns 0 and changes NOTHING; the port's
    // escape() is false and the screen stays the map (never an exit).
    CHECK(!stack.escape());
    CHECK(stack.top() == au::kScreenMap);
    CHECK(stack.depth() == 1);
}

}  // namespace
