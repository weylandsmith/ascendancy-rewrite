// SPDX-License-Identifier: GPL-3.0-or-later
// tFLEETLIST-R9 F5 — THE FLEET ROW BAND TOP IS 47, NOT THE TEXT-INK TOP 52
// (docs/re/_wip_tFLEETLISTR9.md F5). The vendor hover/hit walk (fn_0x33058)
// seeds the first band at [w+0x8d9] = [w+0xc]+1 = 46+1 = 47 (0x3319c/0x331ad/
// 0x331b0), each band bottom = top + height - 1 with height = the [w+0x8f6]
// width callback or the pitch tag [w+0x8c9] = 0x6a = 106 (0x3321a; FLEETWND
// installs painter+comparator only, 0x51d72..0x51d96, and [w+0x8f6] has a
// single zero writer 0x32620), and the cursor test is
// `band_top <= y <= band_bottom` (0x33242/0x3324e) walking bands at 0x331c3.
// Bands therefore tile [47,152][153,258][259,364][365,470]. Pixel-confirmed on
// work/screens/t253/fleet_open_game.png: the black row field is exactly
// y[47,471] over x[8,603] (chrome ink ends at 46), and the NAME ink tops
// 52/158/264/370 = bandTop+5 — the TEXT sits 5 px INSIDE its band, which is
// why the t407 pixel measure (52) was the paint origin, not the hit top.
// The old port used 52 for BOTH: y 47..51 of row 0 was dead and every row
// boundary shifted by 5 (vendor y=153 is row 1; the old port said row 0).
#include "ui/fleetlist.h"

#include "harness.h"

namespace {
namespace au = ascend::ui;

// P1 — the two constants are distinct and measured: band top 47 (0x331b0 +
// the t253 pixel field), text-ink top 52 = bandTop + 5 (paint origin only).
TEST(fleet_band_top_is_47_text_top_52_tfleetlistr9) {
    CHECK(au::kFleetRowBandTop == 47);
    CHECK(au::kFleetRowsTop == au::kFleetRowBandTop + 5);
}

// P2 — the band edges: y=46 is chrome (no row), y=47 is row 0, y=152 is still
// row 0 (band bottom = top+pitch-1, 0x3321a), y=153 is row 1 (the boundary
// the old 52 origin got wrong).
TEST(fleet_band_edges_47_and_153_tfleetlistr9) {
    constexpr int kBand = au::kFleetRowBandTop;
    using H = au::FleetHit;
    CHECK(au::fleetHitFor(au::Pt{20, kBand - 1}, kBand).kind == H::None);
    CHECK(au::fleetHitFor(au::Pt{20, kBand}, kBand).kind == H::Row);
    CHECK(au::fleetHitFor(au::Pt{20, kBand}, kBand).row == 0);
    CHECK(au::fleetHitFor(au::Pt{20, kBand + au::kFleetRowPitch - 1}, kBand)
              .row == 0);
    CHECK(au::fleetHitFor(au::Pt{20, kBand + au::kFleetRowPitch}, kBand).row ==
          1);
    // Last visible band [365,470]: 470 is row 3, 471 is past the bands.
    CHECK(au::fleetHitFor(au::Pt{20, kBand + 4 * au::kFleetRowPitch - 1},
                          kBand)
              .row == 3);
    CHECK(au::fleetHitFor(au::Pt{20, kBand + 4 * au::kFleetRowPitch},
                          kBand)
              .kind == H::None);
}

// P3 — the hover walk uses the BAND top: the text-ink line y=52 hovers row 0
// exactly like y=47 does (both inside band 0), and a cursor at the OLD dead
// strip 47..51 now hovers instead of clearing.
TEST(fleet_hover_uses_band_top_tfleetlistr9) {
    constexpr int kBand = au::kFleetRowBandTop;
    const int rows = 10;
    CHECK(au::fleetHoverRow(au::Pt{20, kBand}, kBand, 0, rows) == 0);
    CHECK(au::fleetHoverRow(au::Pt{20, kBand + 5}, kBand, 0, rows) == 0);
    CHECK(au::fleetHoverRow(au::Pt{20, kBand - 1}, kBand, 0, rows) == -1);
    // Band boundary with scroll: y = bandTop + pitch is absolute row
    // scroll+1.
    CHECK(au::fleetHoverRow(au::Pt{20, kBand + au::kFleetRowPitch}, kBand, 2,
                            rows) == 3);
}
}  // namespace
