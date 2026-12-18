// SPDX-License-Identifier: GPL-3.0-or-later
// tFLEETMAP — THE FLEET LIST'S HIGHLIGHTED ROW IS THE HOVER ROW, NOT A
// PERSISTENT SELECTION (docs/re/flowmap-fleetlist.md F1).
// LAW (work/ascend_restored.bin, linear-sweep disp32 census of +0x8cd/+0x8cf):
//   THE TWO WORDS. The list record's dword +0x8cd is TWO words with different
//   owners. LOW word [w+0x8cd] = the scroll offset: written only by the
//   init/reset stores 0x325cc/0x33033, the setter fn_0x32f6c (0x32f98,
//   bounded by the visible count [w+0x8cb] and the row count [w+0x8c7]) and
//   the pager roads 0x3280a/0x328a9 (-1/+1). HIGH word [w+0x8cf] = the HOVER
//   ROW: written only by the msg-8 MOUSE-MOVE road fn_0x33058 — 0x3326a
//   `mov word [esi+0x8cf],di` (di = the row under the cursor from the band
//   walk 0x3319c..0x33254) and 0x33132 := 0xffff when the cursor is outside
//   the row band — plus 0xffff clears at init (0x325d5), on MOUSE LEAVE
//   (msg 6 arm 0x326fa) and by the scroll setter (0x32f8f).
//   THE PAINT LOOP PROVES IT. 0x32a48 `di = word [w+0x8cd]` seeds the loop
//   at the FIRST VISIBLE ROW (loop bound [w+0x8c7] at 0x32ab1), and
//   0x32a81..0x32a9c computes the painter's third argument
//   `ecx = (di == word [w+0x8cf]) ? -1 : 0` before `call [w+0x8fa]`. The
//   FLEET painter installed at 0x51d86 is 0x50d10, which turns that flag
//   into white ink: 0x50d7e `test edi,edi; je 0x50d91; mov [esp+0x154],0xf3`
//   (the t434 pal[243] law). So the WHITE ROW IS THE ROW UNDER THE MOUSE.
//   THE CLICK ROADS FORWARD THE HOVER WORD. fn_0x33320 0x3337c
//   `mov ecx,[esi+0x8cd]; sar ecx,0x10` (gate 0x3334d `cmp ecx,-1; je
//   0x3344f`) posts 0x1c01 to FLEETWND with the HOVER row, and FLEETWND
//   resolves the ship record from it at 0x51f43. The gate is "cursor not
//   over a row -> post NOTHING", not "nothing is selected".
//   MSG 8 IS THE MOUSE-MOVE MESSAGE (the assignment's open question): poster
//   fn_0x56890, TARGETED through fn_0x56ca4 (never the fn_0x56b5c broadcast —
//   which is why the broadcast census found none), gated on the mouse-moved
//   changed-flag [ds:0x484e8] at 0x547b1, addressed to the captured window
//   [core+0x3002]; msg 7 = enter (0x56ab1), msg 6 = leave (0x569bb/0x326d6
//   clears the hover). STATSHIPLST's msg-8 arm is fn_0x32664 0x32720 ->
//   fn_0x33058.
// Pins: P1 the hover row is the row under the cursor, offset by the scroll
// (the [w+0x8cd] low + row arithmetic of 0x3319c..0x3321a); P2 off-row,
// arrow-column and out-of-range positions clear it to -1 (0x33132/0x326fa
// and the 0x331b6/0x331d8 row-count bounds); P3 the right-press row arm keys
// on the HOVER, not on a persistent selection (flowmap R5/R6).
// Mutation anchors: returning the scroll offset instead of scroll+row fails
// P1; clamping the out-of-range row instead of clearing it fails P2; gating
// the row arm on anything but the hover argument fails P3.
#include "ui/fleetlist.h"

#include "harness.h"

namespace {
namespace au = ascend::ui;

// Row geometry from the measured rect (fleetlist.h): rows x 7..605, top
// kFleetRowsTop, pitch kFleetRowPitch, kFleetVisibleRows visible.
constexpr int kTop = au::kFleetRowBandTop;
constexpr int kPitch = au::kFleetRowPitch;

// P1 — the hover row is the row under the cursor plus the scroll offset.
TEST(fleet_hover_row_is_the_cursor_row_tfleetmap) {
    const int rows = 10;
    // Row 0 at the top of the band, row 2 three pitches down.
    CHECK(au::fleetHoverRow(au::Pt{20, kTop}, kTop, 0, rows) == 0);
    CHECK(au::fleetHoverRow(au::Pt{20, kTop + 2 * kPitch}, kTop, 0, rows) ==
          2);
    // Scroll offsets the row index (the paint loop starts at the low word
    // [w+0x8cd], so the hover is an ABSOLUTE row index).
    CHECK(au::fleetHoverRow(au::Pt{20, kTop}, kTop, 4, rows) == 4);
    CHECK(au::fleetHoverRow(au::Pt{600, kTop + 3 * kPitch}, kTop, 3, rows) ==
          6);
    // Clamped scroll matches fleetWindow's own clamp (0x32f98 bounds).
    CHECK(au::fleetHoverRow(au::Pt{20, kTop}, kTop, 50, rows) ==
          rows - au::kFleetVisibleRows);
}

// P2 — everything outside a row band clears the hover (0x33132's 0xffff and
// the msg-6 mouse-leave clear 0x326fa; the 0x331b6/0x331d8 bounds refuse rows
// past the row count).
TEST(fleet_hover_clears_off_row_tfleetmap) {
    const int rows = 10;
    CHECK(au::fleetHoverRow(au::Pt{20, kTop - 1}, kTop, 0, rows) == -1);
    CHECK(au::fleetHoverRow(au::Pt{20, kTop + au::kFleetVisibleRows * kPitch},
                            kTop, 0, rows) == -1);
    // Outside the row x-extent (the STATSHIPLST interior starts at x=7; the
    // arrow column 606..635 is the pager, not a row).
    CHECK(au::fleetHoverRow(au::Pt{3, kTop}, kTop, 0, rows) == -1);
    CHECK(au::fleetHoverRow(au::Pt{620, kTop}, kTop, 0, rows) == -1);
    // Hover past the last row: the band walk seeds di at the scroll offset
    // and runs while di < [w+0x8c7] (0x331b6/0x331d8), so a cursor on a
    // phantom row below a short list leaves the hover unset (0xffff).
    CHECK(au::fleetHoverRow(au::Pt{20, kTop + 2 * kPitch}, kTop, 0, 2) == -1);
    CHECK(au::fleetHoverRow(au::Pt{20, kTop + 3 * kPitch}, kTop, 9, 10) == 9);
    // No rows at all.
    CHECK(au::fleetHoverRow(au::Pt{20, kTop}, kTop, 0, 0) == -1);
}

// P3 — the right press's row arm keys on the HOVER (the word fn_0x33320
// forwards), not on a persistent selection.
TEST(fleet_right_press_keys_on_hover_tfleetmap) {
    using RPA = au::FleetRightPress;
    au::FleetHitResult row;
    row.kind = au::FleetHit::Row;
    row.row = 1;
    CHECK(au::fleetRightPressAction(row, /*hasHover=*/true) ==
          RPA::OpenDesign);
    CHECK(au::fleetRightPressAction(row, /*hasHover=*/false) == RPA::None);
    // The pager arms ignore the hover entirely (0x333b4 precedes 0x3334d).
    au::FleetHitResult up;
    up.kind = au::FleetHit::ArrowUp;
    CHECK(au::fleetRightPressAction(up, false) == RPA::PageUp);
}

}  // namespace
