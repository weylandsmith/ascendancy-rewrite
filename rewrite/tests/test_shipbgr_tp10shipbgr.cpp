// SPDX-License-Identifier: GPL-3.0-or-later
// tP10-SHIPBGR — THE GIZLIST RAIL PAINTS ITS OWN BACKGROUND AND FRAME.
// Law doc: docs/re/_wip_tP10SHIPBGR.md (F2 witness, F3 static, F4 why the
// port was wrong). EVIDENCE ROLE: PRESENTATION only (D46) — no state
// mutation is ported here, only the TYPE-10 list window class's paint
// prologue.
//
// STATIC LAW (work/ascend_restored.bin, scripts/t399_disasm.py):
//   The TYPE-10 list window class (the GIZLIST's class, table file 0x88820
//   per tSHIPYARD-4b F1) paints its own chrome in its paint prologue 0x32950,
//   BEFORE the row loop at 0x32a48:
//     0x3295c  mov al,[esi+0xc5]  -> BACKGROUND colour byte
//     0x32966  push ebp(=win+4); 0x32967 call 0x5e940  = clipped FULL-WINDOW
//              rect fill (0x5e940's colour is the STACK arg = a palette
//              INDEX — the same helper tP9-SHIPBUILD-B3 W2 reads for the
//              design screen's black fills).
//     0x3297d  mov al,[esi+0xc4]  -> BORDER colour byte, then FIVE
//              0x5bf71 calls at 0x32983/0x32998/0x329b5/0x329d2/0x329ef, all
//              passed the same [win+0xc4] colour, drawing the rect's edges
//              (0x5bf71 is the plain clipped line primitive per
//              REFUTED-ROUTES 2026-12-11 tSYS2FOCAL-5 — NOT a ramped line).
//   Both colour bytes are TYPE-10 CONSTRUCTOR CONSTANTS, each written once
//   (byte-wide scans of the whole image for `c6 /8 disp32=c4|c5 imm8`:
//   [win+0xc4] has exactly ONE writer 0x32589 = 0x31; [win+0xc5] has four
//   (0x157cf, 0x32596=0xf2, 0x518fa, 0x51da1) and 0x32596 is the one in the
//   same ctor block as 0x32589 — the GIZLIST's, which the witness pins):
//     0x32589  mov byte ptr [ecx+0xc4], 0x31
//     0x32596  mov byte ptr [ecx+0xc5], 0xf2
//
// WITNESS (work/screens/t253/design2_defenses_game.png, 640x480 native,
// game.pal raw 6-bit x4): rail rect 485,86-632,471 holds 43788/57128 px
// (76.6%) of palette 0xf2 (12,32,48) — the interior is navy THROUGH the rows
// (row0 80.4%, row1 74.8%), so the fill sits UNDER the row content; and
// EVERY one of the 1060 perimeter samples of that rect is palette 0x31
// (33,56,57). The navy extent is EXACTLY x 486..631 / y 87..470, i.e. the
// rect inset by a 1-px frame, and the frame's edge lengths are H+1 = 386-px
// columns at x=485 and x=632 and W+1 = 148-px rows at y=86 and y=471 —
// exactly the four-edges-of-the-rect shape.
#include "ui/shipdesign.h"
#include "harness.h"

namespace {
namespace au = ascend::ui;
}  // namespace

// THE COLOUR BYTES ARE THE CONSTRUCTOR'S, NOT THE PORT'S TASTE.
TEST(shipbgr_palette_bytes_t_p10_shipbgr) {
    CHECK((au::kGizListBgPal) == (0xf2));      // 0x32596 [win+0xc5]
    CHECK((au::kGizListBorderPal) == (0x31));  // 0x32589 [win+0xc4]
    // The two bytes are DISTINCT: background 0xf2 navy and border 0x31 teal
    // are different palette entries (the witness measures both, in place).
    CHECK((au::kGizListBgPal) != (au::kGizListBorderPal));
}

// THE FILLED RECT IS THE WINDOW'S OWN RECT (windows.txt GIZLIST), and the
// frame is its boundary: the witness's navy inset and frame edge lengths
// follow arithmetically, so pin the arithmetic the port must reproduce.
TEST(shipbgr_rect_and_frame_geometry_t_p10_shipbgr) {
    CHECK((au::kGizListRect.x0) == (485));  // windows.txt GIZLIST X0
    CHECK((au::kGizListRect.y0) == (86));
    CHECK((au::kGizListRect.x1) == (632));
    CHECK((au::kGizListRect.y1) == (471));
    const int w = au::kGizListRect.x1 - au::kGizListRect.x0;  // 147
    const int h = au::kGizListRect.y1 - au::kGizListRect.y0;  // 385
    // Witness: the frame columns at x0 and x1 are 386 px tall, the frame rows
    // at y0 and y1 are 148 px wide (measured teal counts).
    CHECK((h + 1) == (386));
    CHECK((w + 1) == (148));
    // Witness: the navy interior is the rect inset by the 1-px frame.
    CHECK((au::kGizListRect.x0 + 1) == (486));
    CHECK((au::kGizListRect.x1 - 1) == (631));
    CHECK((au::kGizListRect.y0 + 1) == (87));
    CHECK((au::kGizListRect.y1 - 1) == (470));
    // The row law sits INSIDE the fill: the first row rect top (87) is the
    // inset top, so the fill cannot cover the rows it sits under.
    CHECK((au::kGizListRowTop) == (au::kGizListRect.y0 + 1));
}

// THE FILL IS NOT THE SELECTION BAR AND NOT THE BLACK FILLS: three distinct
// palette indices over three distinct rects (0xf2 rail interior, 0x96 the
// cursor row's bar, palette 0 the design screen's two black fields). Pinning
// the distinctness is what stops a future edit from "simplifying" the rail
// background into one of the others.
TEST(shipbgr_fill_is_distinct_from_bar_and_black_fields_t_p10_shipbgr) {
    CHECK((au::kGizSelBarPal) == (0x96));
    CHECK((au::kGizListBgPal) != (au::kGizSelBarPal));
    // The rail rect lies entirely RIGHT of the design screen's black fields
    // (right column x1 = 476), so the fills cannot stand in for each other.
    CHECK(au::kDesignRightColBox.x1 < au::kGizListRect.x0);
    CHECK(au::kDesignHullBox.x1 < au::kGizListRect.x0);
    // ... and entirely BELOW the tab pad (tabs end at y 76), so the tab faces
    // are not repainted by the rail fill either.
    CHECK(au::kGizListRect.y0 > 76);
}
