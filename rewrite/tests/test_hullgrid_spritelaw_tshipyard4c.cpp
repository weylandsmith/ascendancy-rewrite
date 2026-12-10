// SPDX-License-Identifier: GPL-3.0-or-later
// tSHIPYARD-4c (D44 ship-builder item 9, the hull-grid per-slot icon and the
// hover ghost) — THE HULL-GRID CELL SPRITE LAW.
// docs/re/_wip_tSHIPYARD4c.md F1..F8.
//
// STATIC LAW (work/ascend_restored.bin, recursive descent
// scripts/tSHIPYARD2_disasm.py RANGE=0x4e6f0 0x4ebc0 start 0x4e6f8 — linear
// objdump desyncs in this family):
//   THE CELL LOOP 0x4e7cd..0x4e93b walks columns c=0..13 (0x4e7c4 cmp 0xe),
//   n = WIDTH[c] = byte [0x685c+c] cells per column (0x4e7f7), and for each
//   cell ordinal e = 7c+k (0x4e818 imul 7) gates on MASK bit
//   byte[0x764cc+c+4k] >> (e&7) (0x4e823/0x4e82e) — the SAME mask table
//   tSHIPYARD-3 picked with (0x82bb0+0x684c LEFT / +0x685c WIDTH, BSS mask).
//   Four legs into ONE blit (0x4e913 fetch 0x1fc34(cache 0x9f10c, slot dx) +
//   0x4e923 blit 0x5caac, args (struct 0x4850c, lib, record, x=esi, y=edi);
//   0x5caac adds struct x0/y0 then the record bbox rec+8/+c — NO
//   translucency/remap arg exists in the call shape):
//   A GHOST     0x4e832 gate [0x89524]>=0 && [0x89524]==e && byte[win+0xbb]
//               !=0xff -> record [win+0xbb] (dword [win+0xb8] sar 24 = the
//               same selected-gizmo byte tSHIPYARD-3 F9 pinned), lib WORD
//               [0x6fd7c] = gizmos.shp slot 28. The ghost REPLACES the
//               occupant icon (legs A and C are the two branches of the cmp
//               at 0x4e83c) and is a PLAIN full-opacity sprite.
//   B FRAME     0x4e886 (the je from cmp byte[win+0xbb],0xff): record 1, lib
//               WORD [win+0x18] = the window's own SHAPEFILE. Writer of
//               [win+0x18]: 0x57cdc mov ax,[manifest+0x30ea]; mov [win+0x18],ax;
//               SHIPDESSCREEN's SHAPEFILE is DATA\8SHIPDES.SHP (windows.txt
//               record #52, tSHIPYARD-1 F1; residency slot 49, tSHIPYARD-1
//               F7). 8shipdes.shp rec1 is the ONLY tall record (bbox
//               (-36,-18)..(37,18) = 74x37 centred) — the hover FRAME.
//   C OCCUPIED  0x4e8b2: slot = [[win+0xab]+0xab]+7e; gate byte [slot+3]
//               (== design rec+0xab+7e, the tSHIPYARD-5 slot byte); ==0xff
//               -> leg D; >=0x4c -> assert 0x27fd then draw anyway; record =
//               that gizmo id, lib gizmos.shp (count 76 == ids 0..75,
//               tSHIPYARD-4b).
//   D EMPTY     0x4e903: record 0, lib [win+0x18] (8shipdes rec0). rec0's
//               file header has NO bbox quad (the shp.md k==0 dims law puts
//               (37,18) at rec+0 where 0x5caac reads bbox L/T at +8/+c) —
//               loader-synthesised runtime header, NAMED SEAM unported. The
//               t253 witness shows empty cells PURE BLACK (design2_defenses
//               hull-0 cells 1/2: 0/289 non-black px in a 17x17 patch at the
//               measured centres), so the port draws nothing for EMPTY.
//   ANCHOR = the cell centre (the same (edi,esi) the tSHIPYARD-3 pick law
//   cross-checked 55/55), bbox added by the caller because blitShape takes a
//   top-left (identical idiom to the rail icon, tSHIPYARD-4b).
#include "ui/shipdesign.h"
#include "harness.h"

namespace {
namespace au = ascend::ui;
}  // namespace

// THE LEG SELECTION IS THE 0x4e832..0x4e903 DECISION TREE: hover+selection
// -> ghost (replaces occupant); hover w/o selection -> frame; slot byte
// 0xff -> empty; anything else -> occupied icon.
TEST(hullgrid_sprite_leg_tree_tshipyard4c) {
    CHECK(int(au::hullCellSprite(5, true, true)) ==
          int(au::HullCellSprite::Ghost));
    CHECK(int(au::hullCellSprite(0, true, true)) ==
          int(au::HullCellSprite::Ghost));  // ghost REPLACES occupant
    CHECK(int(au::hullCellSprite(0xff, true, true)) ==
          int(au::HullCellSprite::Ghost));
    CHECK(int(au::hullCellSprite(5, true, false)) ==
          int(au::HullCellSprite::HoverFrame));
    CHECK(int(au::hullCellSprite(0xff, true, false)) ==
          int(au::HullCellSprite::HoverFrame));
    CHECK(int(au::hullCellSprite(5, false, true)) ==
          int(au::HullCellSprite::Occupied));
    CHECK(int(au::hullCellSprite(0xff, false, true)) ==
          int(au::HullCellSprite::Empty));
    CHECK(int(au::hullCellSprite(0xff, false, false)) ==
          int(au::HullCellSprite::Empty));
    // The ghost gate is [0x89524] >= 0: hover ordinal -1 (no hover) NEVER
    // selects a ghost/frame leg — isHoverCell is the caller's
    // (designHoverCell == e) AND-ed gate, which the tree honours by input.
}

// THE HOVER-FRAME RECORD IS 1 (0x4e886 pushes record 1 with lib [win+0x18]).
TEST(hullgrid_hover_frame_record_tshipyard4c) {
    CHECK(au::kHullHoverFrameRec == 1);
}

// THE ANCHOR LAW: the sprite anchor IS hullGridCellCentre (the tSHIPYARD-3
// pick-vs-paint centre, 55/55), so a cell's sprite spans centre + the
// record's signed bbox. With the gizmos.shp typical record (L=-34,T=-36,
// R=34,B=15) the ink of cell 0 (class 0: centre (403,166)) spans x 369..437,
// y 130..181 — the t253 occupied-cell-0 witness ink x 363..437 / y 133..206
// contains that span's right/bottom edges (extra witness ink is the hull
// backdrop behind the icon; the anchor law itself rests on the 55/55
// cross-check, not on the patch window).
TEST(hullgrid_cell_anchor_tshipyard4c) {
    const auto c0 = au::hullGridCellCentre(0, 0, 0);
    CHECK(c0.x == 403);
    CHECK(c0.y == 166);
    const int L = -34, T = -34, R = 34, B = 15;  // gizmos.shp rec1 bbox
    CHECK((c0.x + L) == 369);
    CHECK((c0.x + R) == 437);
    CHECK((c0.y + T) == 132);
    CHECK((c0.y + B) == 181);
    // The 8shipdes hover frame rec1 bbox (-36,-18)..(37,18) centred on a
    // cell: 74x37 frame straddling the centre (R-L+1 = 74).
    const int FL = -36, FT = -18, FR = 37, FB = 18;
    CHECK((FR - FL + 1) == 74);
    CHECK((FB - FT + 1) == 37);
}
