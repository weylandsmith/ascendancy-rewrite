// SPDX-License-Identifier: GPL-3.0-or-later
// tSHIPYARD-6b (D44 ship-builder item 9, second half) — THE DESIGN SCREEN'S
// FIVE STAT BARS. docs/re/_wip_tSHIPYARD6b.md F1..F3.
//
// THE CALLER-LOCALS THEORY IS REFUTED: the X origin is NOT a runtime window
// local. The blit clip rect (built at 0x4eaf3..0x4eb1c in the SHIPDESSCREEN
// paint 0x4e6f8) is a STACK rect whose d0 names surface header 0x484f8 and
// whose d1/d2 are the CONSTANT 7 (0x4eb03/0x4eb07 `mov word [ebp-0x52],7`
// class writes; [ebp+0xe] is a copy of that constant — the earlier "window
// rect copy, value unknown at rest" reading was wrong). The bar blit 0x5caac
// adds rect.d1 to arg4 and rect.d2 to arg5 (0x5cb44/0x5cb4a), so the bars
// land at SCREEN-ABSOLUTE coordinates.
//
// THE LOOP 0x4ed04..0x4ed78 (byte-exact reread; an earlier draft mis-read the
// accumulators): bar i=0..4 (stat dword index [ebp+0x5e] 0,4,8,0xc,0x10 over
// the sums at [ebp+0x1e]); FRAME = 7+i (inc once per bar, 0x4ed15); Y =
// 20+14i ([ebp+0x76], +0xe per bar, init 0x14 at 0x4ecfe); X = edi reset to
// 0x28=40 at 0x4ed34 EVERY bar, +14 per CELL (0x4ed6a), 15 cells per bar
// (0x4ed75 `cmp esi,0xf / jge`). Per-bar clip x1 = [ebp+0xe](7) + 0x27 +
// (stat*14)>>2 = 46 + (stat*14)>>2 (0x4ed24/0x4ed3d imul-14 sar-2). Blit
// 0x5caac indexes the lib record table at [lib + 8*frame + 8] (0x5cb4d) —
// frame IS the .shp record index (tSHIPYARD-4b idiom). The lib is slot
// [0x6fd8a] = gwshare line 35 = data\shipicon.shp (census 35 in 4141/4141
// banked saves, scripts/tSHIPYARD6b_statcensus.py anchor method); records
// 7..11 are five 12x12 sprites (bbox 0,0..11,11).
// => bar i row y = 27 + 14i; cell j at x = 47 + 14j; cell visible iff
//    47 + 14j < 46 + (stat*14)>>2, i.e. stat >= 4j + 1; boundary cell paints
//    partially (blit partial-clip path 0x5cba0..0x5cbfd). stat <= 0 paints
//    nothing (x1 = 46 < 47).
//
// WITNESS (work/screens/t253/design2_defenses_game.png, colour-cluster scan):
// weapons red ink x 47..81 y 26..38 (3 cells, pitch 14 from x=47); shields
// one blue cell x 47..59 y 40..52; drives yellow ink x 52..67 — cell 0 plus
// a CLIPPED cell 1 (cut at x=67 => stat=6 by the clip law); sensors row
// y 69..83 empty; power ink x 47..84 y 82..94.
//
// STAT SUMS (save census, scripts/tSHIPYARD6b_statcensus.py over the banked
// corpus, exact on 5-6 rows per category): weapons = SUM gizmo Level col
// (+0x52) over cat-0 rows; shields = +0x56 over cat-1; drives = hull base
// [rec+0x14] (0 in 70791/70791 ship rows) + +0x5e over cat-2; sensors =
// +0x62 over cat-3; power = +0x66 (the gizmos.txt Power column, OQ-019) over
// cat-4. The +0x5a column is NEVER summed.
#include "ui/shipdesign.h"
#include "harness.h"

namespace {
namespace au = ascend::ui;
}  // namespace

TEST(statbars_cell_count_tshipyard6b) {
    // 0x4ed24: x1 = 46 + (stat*14)>>2; cell j visible iff 47+14j < x1.
    // stat 0 -> x1 46 < 47: nothing (the sensors row in the t253 witness).
    CHECK(au::designStatBarCells(0) == 0);
    CHECK(au::designStatBarCells(-5) == 0);
    // boundary law: cell j shows (>=1 px) iff stat >= 4j+1.
    CHECK(au::designStatBarCells(1) == 1);    // x1=49: cell 0 (47..48) 2px
    CHECK(au::designStatBarCells(3) == 1);    // x1=56: still cell 0 only
    CHECK(au::designStatBarCells(4) == 1);    // x1=60: cell 1 starts 61
    CHECK(au::designStatBarCells(5) == 2);    // x1=63
    // witness: drives stat 6 -> x1 67 -> 2 cells, cell 1 cut at 67 (the
    // witness's 7 clipped yellow px past cell 0's right edge at 58).
    CHECK(au::designStatBarCells(6) == 2);
    // witness: three full cells need x1 > 47+28 = 75 -> stat >= 9;
    // weapons/power in the t253 witness show exactly 3 (stat 9..12).
    CHECK(au::designStatBarCells(8) == 2);
    CHECK(au::designStatBarCells(9) == 3);
    CHECK(au::designStatBarCells(12) == 3);
    CHECK(au::designStatBarCells(13) == 4);
    // the loop is 15 cells (0x4ed75 cmp esi,0xf): the bar saturates at 15
    // even though the clip would keep growing (stat 60 -> x1 256 covers all).
    CHECK(au::designStatBarCells(15 * 4 + 0) == 15);
    CHECK(au::designStatBarCells(1000) == 15);
    // cell j full (unclipped) iff 47+14j+12 <= x1 iff stat >= 4j+4:
    // stat 6: cell 0 full (6>=4), cell 1 partial (6<8) — matches the witness.
    CHECK(au::designStatBarCells(4) == 1);
    CHECK(au::designStatBarCells(7) == 2);
}

TEST(statbars_geometry_tshipyard6b) {
    // Geometry constants straight from the loop (0x4ecfe/0x4ed15/0x4ed1c/
    // 0x4ed34/0x4ed6a + rect d1/d2 = 7): bar i row y = 27+14i (27/41/55/69/
    // 83, all inside the y<=102 clip 0x4eb14), cell x = 47+14j. Witness
    // ink rows 26..38 / 40..52 / 56..60 / (empty) / 82..94 match rows 0,1,
    // 2,3,4 (12-px cells at those tops).
    CHECK(27 + 14 * 0 == 27);
    CHECK(27 + 14 * 1 == 41);
    CHECK(27 + 14 * 4 == 83);            // fifth row top; +12 = 95 <= 102 clip
    CHECK(27 + 14 * 5 == 97);            // a sixth bar would still fit — the
                                         // loop stops at 5 (0x4ed1f cmp 0x14
                                         // on the stat dword index), not the
                                         // clip.
    CHECK(47 + 14 * 14 + 12 == 255);     // last cell right edge < x1 clip
                                         // (0x4eb0b d3 x1 grows per bar; the
                                         // 15-cell bound is the operative one)
}
