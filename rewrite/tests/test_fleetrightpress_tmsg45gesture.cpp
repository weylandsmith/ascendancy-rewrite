// SPDX-License-Identifier: GPL-3.0-or-later
// tMSG45GESTURE — THE FLEET LIST'S RIGHT PRESS IS msg 5, AND msg 5 OPENS
// THE DESIGN SCREEN ON THE SELECTED ROW (it never deselects inside the list).
// LAW (docs/re/_wip_tMSG45GESTURE.md F1..F6, disasm work/ascend_restored.bin):
//   THE GESTURE. The frame pump fn_0x54650 posts msg 5 at 0x54b23 gated on
//   [ds:0x484e0]==-1 AND [ds:0x484d4]!=0 AND [core+0x24da4]!=-1. The two ds
//   words are the MOUSE BUTTON STATES: the driver sampler fn_0x650ec
//   (0x65128..0x65198) samples the button byte at guest 0x4f0 — bit0 ->
//   [0xa20f8] -> [ds:0x484d0] LEFT, bit1 -> [0xa2120] -> [ds:0x484d4] RIGHT
//   (fn_0x2a744 0x2a7a4..0x2a7eb maintains the changed-flags [0x484dc]/
//   [0x484e0]: -1 iff the sampled state CHANGED since the last pass; the
//   event arm fn_0x2a838 type-2 0x2a8a6 picks the button by record field
//   +0xc, 0 -> left, !=0 -> right). msg 5 therefore fires ONCE per
//   RIGHT-BUTTON PRESS EDGE (changed AND state down; a release changes the
//   state to 0 and 0x54af9 refuses it), and msg 4 is the LEFT-HELD repeat
//   (0x549d1 tests the state word with no changed-flag test — t319's live
//   "27/27 stops edx=4 under click traffic" is that repetition).
//   THE LEG (D46 chain). TRIGGER 0x54b23 broadcast msg 5 -> STATSHIPLST
//   handler fn_0x32664 JOINT 4/5 arm 0x328e0 -> in-rect 0x32730 -> 0x32754
//   (only msg 0xc is special-cased; msg 5 takes the emit road) -> fn_0x33320
//   row-body gate X < [w+0x10]-[w+0xbf] = 604 (tFLEETROWCLICK F4) ->
//   SELECTION GATE 0x3334d ([rec+0x8cd]>>16 != -1: NO selection -> return
//   0x3344f, NOTHING posts) -> posts 0x1c01 to FLEETWND with the SELECTED
//   row (0x3337c [rec+0x8cd]) + the msg id. PREDICATE fn_0x51cc4 0x51f54
//   cmp ecx,5. RESOLVER 0x51f5d: find "SHIPDESSCREEN", fn_0x4da1c binds
//   [win+0xab] = the SELECTED row's ship record (0x51f43 resolves the ROW
//   FROM THE SELECTION, not the click point), ring code 1 param 8 =
//   SET-STATE 8, [win+0xaf] := selected row (0x51f9f).
//   THE GUTTER IS MSG-FAMILY INDEPENDENT: fn_0x33320 0x33342 sends X >= 604
//   to the pager branch 0x333b4 BEFORE the selection gate, for BOTH msg 4
//   and msg 5 — a right press on the pager arrows pages too.
//   OUTSIDE THE LIST RECT (7,46-632,472 windows.txt ln1744-1747) msg 5 falls
//   to the generic button handler fn_0x336b4 (t321 F1: no DAT stores there);
//   the port keeps the t407 testimony DESELECT as the fallback there.
// Pins: P1 the hit-zone dispatch table incl. the no-selection inert row;
// P2 the design-star binding of the selected row (kind 3 -> orbitStar,
// kind 4/5 -> target); P3 the pager arms fire regardless of selection (the
// 0x333b4 branch precedes the 0x3334d gate). Mutation anchors: making the
// row arm deselect fails P1; binding the CLICKED row's kind instead of the
// selected row's star is a ui.cpp concern; dropping the no-selection inert
// arm fails P1; making the gutter arm depend on selection fails P3.
#include "game/campaign.h"
#include "ui/fleetlist.h"

#include "harness.h"

namespace {
namespace ag = ascend::game;
namespace au = ascend::ui;

// P1 — hit-zone dispatch for the right press (msg 5) on the FLEET list.
TEST(fleet_right_press_dispatch_tmsg45gesture) {
    using RPA = au::FleetRightPress;
    // Row body WITH a selection -> open design on the SELECTED row (0x51f5d).
    au::FleetHitResult row;
    row.kind = au::FleetHit::Row;
    row.row = 2;
    CHECK(au::fleetRightPressAction(row, true) == RPA::OpenDesign);
    // Row body WITHOUT a selection: 0x3334d returns without posting — inert,
    // NOT a deselect and NOT an open.
    CHECK(au::fleetRightPressAction(row, false) == RPA::None);
    // Gutter arrows page regardless of selection (0x333b4 precedes 0x3334d).
    au::FleetHitResult up;
    up.kind = au::FleetHit::ArrowUp;
    au::FleetHitResult down;
    down.kind = au::FleetHit::ArrowDown;
    CHECK(au::fleetRightPressAction(up, true) == RPA::PageUp);
    CHECK(au::fleetRightPressAction(up, false) == RPA::PageUp);
    CHECK(au::fleetRightPressAction(down, true) == RPA::PageDown);
    CHECK(au::fleetRightPressAction(down, false) == RPA::PageDown);
    // Outside the list rect -> the port's t407 deselect fallback (vendor:
    // generic button handler fn_0x336b4, no DAT stores — t321 F1).
    au::FleetHitResult none;
    CHECK(au::fleetRightPressAction(none, true) == RPA::Deselect);
    CHECK(au::fleetRightPressAction(none, false) == RPA::Deselect);
}

// P2 — the design binding resolves the row's STAR (the port's analogue of
// fn_0x4da1c storing the record at [win+0xab]; the design screen binds by
// star via designOrbiterIdx). Kind 3 orbiting -> orbitStar; kind 4 in-system
// -> target (leave-orbit sets target = from); kind 5 in-transit -> target
// (the destination star, the [item+0x59]-adjacent anchor the kind dispatch
// already uses).
TEST(fleet_row_design_star_binding_tmsg45gesture) {
    ag::ShipInTransit orbit;
    orbit.owner = ag::kPlayer;
    orbit.orbitStar = 3;
    orbit.orderTarget = -1;
    orbit.from = 3;
    orbit.target = 3;
    CHECK(au::fleetRowDesignStar(orbit) == 3);

    ag::ShipInTransit insystem;  // leave-orbit: target = from
    insystem.orbitStar = -1;
    insystem.from = 2;
    insystem.target = 2;
    insystem.orderTarget = -1;
    CHECK(au::fleetRowDesignStar(insystem) == 2);

    ag::ShipInTransit transit;  // kind-5: target = destination star
    transit.orbitStar = -1;
    transit.from = 2;
    transit.target = 5;
    transit.orderTarget = 5;
    CHECK(au::fleetRowDesignStar(transit) == 5);

    // An orbiting record binds its PARENT star even if target drifts (the
    // vendor binds the record itself; orbitStar is the port's orbit anchor).
    ag::ShipInTransit orbitDrift = orbit;
    orbitDrift.target = 9;
    CHECK(au::fleetRowDesignStar(orbitDrift) == 3);
}

}  // namespace
