// SPDX-License-Identifier: GPL-3.0-or-later
// tFLEETLIST-R8 — THE FLEET-LIST GUTTER IS ONE SPLIT STEP COLUMN WITH AN
// ACCELERATING HOLD-REPEAT, AND THE "REPEAT RATE DIFFERS BY BUTTON" READING
// IS REFUTED (docs/re/_wip_tFLEETLISTR8.md F1..F10; corrects
// docs/re/flowmap-fleetlist.md rows R7/R8).
//
// LAW (all addresses re-disassembled from work/ascend_restored.bin this
// iteration; the STATSHIPLST handler is fn_0x32664, class slot 0x88828):
//   HIT MAP. fn_0x33320 0x33331/0x3333e `edx = [w+0x10] - [w+0xbf]`,
//   `cmp edx,X; jbe 0x333b4` — the gutter is x >= 632-28 = 604 ([w+0xbf] = 28
//   MEASURED live on STATSHIPLST, ships.md S43 run
//   work/r1/t299-leg-20261106-012002; the row band's own right edge
//   [w+0x8dd] = [w+0x10]-1-[w+0xbf] = 603 at 0x32cd4/0x32cdf agrees). Inside
//   the gutter the direction splits at the TROUGH MIDPOINT
//   0x333c1..0x333d2 `mid = [w+0xc] + ([w+0x14]-[w+0xc])/2` (truncating sar)
//   = 46 + 426/2 = 259, and 0x333da `cmp mid,Y; jbe 0x333fb` sends msg 0x192
//   (down) for Y >= 259 and 0x191 (up) for Y <= 258. THERE ARE NO ARROW HIT
//   BOXES: the glyphs at x 606..635 are the scrollbar painter's decoration
//   (fn_0x32af8 shapes 0x96/0x98 at 0x32b86/0x32bb5).
//   NO PAGE JUMP (refutes R8). fn_0x33058's track branch 0x332ad..0x33312
//   POSTS NOTHING — the only call is the scrollbar painter fn_0x32af8, whose
//   only consumer of the latch [w+0x8e5] is 0x32b94..0x32bb5 (latch 2 pulls
//   the thumb's BOTTOM edge to the trough midpoint 0x32baa, latch 3 its TOP
//   edge 0x32bb2). The latch is trough-half SHADING, presentation only.
//   REPEAT IS BUTTON-INDEPENDENT (refutes R7). Press arms the repeating timer
//   with `push 0x1e` at 0x333f2 (up) / 0x3340f (down) BEFORE the button test
//   at 0x3342f, so BOTH msg 4 and msg 5 install period 30. The
//   `cmp eax,5 / mov ebx,2` at 0x3342f..0x33434 is the ebx ARGUMENT TO A
//   DIFFERENT CALL — fn_0x5669c at 0x3344a, whose entry stores ebx at
//   [entry+0x4614] (0x566e5) and whose pump fn_0x56798 tests that field
//   against the INPUT-CHANGE mask built at 0x567a3..0x567e2 (bit1 = left
//   changed [ds:0x484dc], bit2 = right changed [ds:0x484e0]) before
//   delivering msg 0x193 (0x56822/0x56826). So the button picks WHICH RELEASE
//   CANCELS, never the rate.
//   THE RAMP. Each step arm re-reads its own timer slot (fn_0x5649c at
//   0x327be, 0xffff -> skip the rewrite) and stores back
//   max(floor(2p/3)-1, 0): 0x327ca `lea edx,[eax*2]`, `mov ebx,3`, `idiv ebx`,
//   0x327dd `lea edx,[eax-1]`, sign clamp 0x327e0/0x327e4, store via
//   fn_0x564d8 at 0x327f5. The pump re-arms by ADDING THE CURRENT period
//   (0x56638/0x5663b `add [e+0x12],[e+0xe]`), so the shortening lands on the
//   NEXT gap: 30, 19, 11, 6, 3, 1, 0, 0... A period of 0 NEVER stops —
//   0x5666c `cmp [0xa2044],[e+0x12]; jb skip` is never taken, so it fires
//   every pump pass until the release tears the slot down.
//   STOP. msg 0x193's arm 0x32786 clears the subscription (fn_0x56730,
//   0x56768) AND the window's timer slots (fn_0x56434 with cx=-1 = any msg,
//   0x5646c); MOUSE LEAVE (msg 6 arm 0x326d6, 0x32705/0x3270b) does the same
//   teardown plus clearing the latch [w+0x8e5] at 0x3270b.
//   TICK RATE 94.7 +-0.3 ticks/s is banked (docs/re/research.md TICK LAW),
//   so period 30 = ~317 ms. The installer's period gate 0x563a5 zeroes the
//   period only if [core+0x48a6] == -1 or [core+0x48aa] == -1; MEASURED 0/0
//   in 20/20 banked saves (work/r1/playcap/save/41..60.sav, core obj at guest
//   linear 0x242000+0x7a35c, mapping validated by the init canary
//   [core+0x4736] = the -1 ring fill written at 0x544d8) — normal play keeps
//   the 30-tick period.
// Mutation anchors: dropping the -1 in the ramp (p*2/3) fails P2; arming the
// right press with period 2*30 (the refuted R7 reading) fails P3; treating
// period 0 as "stopped" fails P4; cancelling on ANY release fails P5; moving
// the gutter boundary to the glyph edge 606 or the split to a glyph box fails
// P1.
#include "ui/fleetlist.h"

#include "harness.h"

namespace {
namespace au = ascend::ui;

// P1 — the gutter split: one column at x >= 604, direction split at the
// trough midpoint 259 (0x3333e / 0x333da), NOT the two arrow glyph boxes.
TEST(fleet_gutter_is_one_split_column_tfleetlistr8) {
    using H = au::FleetHit;
    constexpr int kTop = au::kFleetRowBandTop;
    CHECK(au::kFleetGutterX0 == 604);    // 0x3333e: 632 - [w+0xbf](28)
    CHECK(au::kFleetGutterMidY == 259);  // 0x332c9: 46 + (472-46)/2
    CHECK(au::kFleetRowsRight == 603);   // 0x32cd4/0x32cdf: [w+0x10]-1-[w+0xbf]
    // The whole column steps: the old "inert trough" between the glyph boxes
    // and the strip at 604/605 left of them are all step targets now.
    CHECK(au::fleetHitFor(au::Pt{604, 200}, kTop).kind == H::ArrowUp);
    CHECK(au::fleetHitFor(au::Pt{605, 200}, kTop).kind == H::ArrowUp);
    CHECK(au::fleetHitFor(au::Pt{620, 200}, kTop).kind == H::ArrowUp);
    CHECK(au::fleetHitFor(au::Pt{632, 470}, kTop).kind == H::ArrowDown);
    // 603 is still a ROW (the art clip's x1 the tFLEETROW-BITE law measured).
    CHECK(au::fleetHitFor(au::Pt{603, 200}, kTop).kind == H::Row);
    // The split is the midpoint, not a glyph box: 258 up, 259 down.
    CHECK(au::fleetHitFor(au::Pt{620, 258}, kTop).kind == H::ArrowUp);
    CHECK(au::fleetHitFor(au::Pt{620, 259}, kTop).kind == H::ArrowDown);
    // Outside the window rect (0x32730..0x3274e, inclusive bounds) is the
    // generic handler, not a step.
    CHECK(au::fleetHitFor(au::Pt{633, 200}, kTop).kind == H::None);
    CHECK(au::fleetHitFor(au::Pt{620, 45}, kTop).kind == H::None);
    CHECK(au::fleetHitFor(au::Pt{620, 473}, kTop).kind == H::None);
}

// P2 — the ramp law f(p) = max(floor(2p/3)-1, 0) from 0x327ca..0x327e4, and
// the installed start period 30 (0x333f2 `push 0x1e`).
TEST(fleet_repeat_ramp_law_tfleetlistr8) {
    CHECK(au::kFleetRepeatStartTicks == 30);
    // The exact ramp the step arm writes, step by step.
    int p = au::kFleetRepeatStartTicks;
    const int expect[] = {19, 11, 6, 3, 1, 0, 0, 0};
    for (int e : expect) {
        p = au::fleetNextRepeatTicks(p);
        CHECK(p == e);
    }
    // The -1 matters: floor(2p/3) alone would give 20/13/8 (a different ramp).
    CHECK(au::fleetNextRepeatTicks(30) != 20);
    // Never negative (0x327e0/0x327e4 clamp the sign).
    CHECK(au::fleetNextRepeatTicks(0) == 0);
    CHECK(au::fleetNextRepeatTicks(1) == 0);
    // 94.7 ticks/s (docs/re/research.md TICK LAW) -> ~317 ms for 30 ticks.
    CHECK(au::fleetRepeatPeriodMs(30) == 316);
    CHECK(au::fleetRepeatPeriodMs(19) == 200);
    CHECK(au::fleetRepeatPeriodMs(0) == 0);
}

// P3 — BOTH buttons arm the SAME start period (refutes the flow-map R7
// "repeat rate differs by button" reading of 0x3342f: that ebx is the
// release-subscription mask, not a rate, and `push 0x1e` at 0x333f2/0x3340f
// runs before the button test on both paths).
TEST(fleet_repeat_period_is_button_independent_tfleetlistr8) {
    au::FleetRepeat left, right;
    au::fleetRepeatArm(left, -1, /*button=*/1, 1000);
    au::fleetRepeatArm(right, +1, /*button=*/2, 1000);
    CHECK(left.periodTicks == right.periodTicks);
    CHECK(left.periodTicks == au::kFleetRepeatStartTicks);
    CHECK(left.dueMs == right.dueMs);
    // The direction and the cancelling button DO differ (0x333de/0x333fb pick
    // the msg id; fn_0x5669c's ebx picks the release mask).
    CHECK(left.dir == -1 && right.dir == 1);
    CHECK(left.button == 1 && right.button == 2);
}

// P4 — the pump fires on the ramp and a period of 0 keeps firing (0x5666c is
// never taken), re-arming by ADDING the current period (0x5663b).
TEST(fleet_repeat_pump_ramps_and_zero_keeps_firing_tfleetlistr8) {
    au::FleetRepeat r;
    au::fleetRepeatArm(r, +1, 1, 0);
    CHECK(r.armed);
    CHECK(r.dueMs == unsigned(au::fleetRepeatPeriodMs(30)));
    // Not due yet.
    CHECK(!au::fleetRepeatFire(r, 100));
    // Due at the first period: fires, period shortens, due advances by the
    // NEW period (0x5663b adds the value the step arm just wrote).
    const unsigned d0 = r.dueMs;
    CHECK(au::fleetRepeatFire(r, d0));
    CHECK(r.periodTicks == 19);
    CHECK(r.dueMs == d0 + unsigned(au::fleetRepeatPeriodMs(19)));
    // Walk the rest of the ramp by always arriving exactly at the due time.
    CHECK(au::fleetRepeatFire(r, r.dueMs)); CHECK(r.periodTicks == 11);
    CHECK(au::fleetRepeatFire(r, r.dueMs)); CHECK(r.periodTicks == 6);
    CHECK(au::fleetRepeatFire(r, r.dueMs)); CHECK(r.periodTicks == 3);
    CHECK(au::fleetRepeatFire(r, r.dueMs)); CHECK(r.periodTicks == 1);
    CHECK(au::fleetRepeatFire(r, r.dueMs)); CHECK(r.periodTicks == 0);
    // Period 0: dueMs no longer advances, so EVERY pass fires (the vendor's
    // `cmp tick,[e+12]; jb skip` is never taken at period 0). Treating 0 as
    // "stopped" is the mutation this kills.
    const unsigned dEnd = r.dueMs;
    CHECK(au::fleetRepeatFire(r, dEnd));
    CHECK(au::fleetRepeatFire(r, dEnd));
    CHECK(au::fleetRepeatFire(r, dEnd + 1));
    CHECK(r.dueMs == dEnd);
    CHECK(r.armed);  // still armed: only the release tears it down
}

// P5 — release cancels ONLY for the arming button (fn_0x5669c stores ebx at
// [entry+0x4614] and pump fn_0x56798 tests it against that button's change
// flag at 0x56826), and a mouse-leave cancels either (msg 6 arm 0x326d6).
TEST(fleet_repeat_release_cancels_by_button_tfleetlistr8) {
    au::FleetRepeat r;
    au::fleetRepeatArm(r, +1, /*button=*/2, 0);   // RIGHT press armed it
    au::fleetRepeatCancel(r, 1);                  // a LEFT release: no effect
    CHECK(r.armed);
    au::fleetRepeatCancel(r, 2);                  // the arming button: down
    CHECK(!r.armed);
    CHECK(!au::fleetRepeatFire(r, 1u << 30));     // disarmed never fires
    au::fleetRepeatArm(r, -1, 1, 0);
    au::fleetRepeatCancel(r, 0);                  // mouse leave: either
    CHECK(!r.armed);
}

}  // namespace
