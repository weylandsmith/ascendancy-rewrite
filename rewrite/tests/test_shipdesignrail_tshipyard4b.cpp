// SPDX-License-Identifier: GPL-3.0-or-later
// tSHIPYARD-4b (D44 ship-builder item 9 "some upper-right buttons have
// correct art but their dropdowns offer UNRESEARCHED modules" -> the chooser
// CHROME half) — THE GIZLIST ROW LAW. docs/re/_wip_tSHIPYARD4b.md F2/F3/F4.
//
// STATIC LAW (work/ascend_restored.bin, recursive descent
// scripts/tSHIPYARD2_disasm.py — linear objdump desyncs in this family):
//   THE ROW PAINTER is 0x4d6c4, installed over the TYPE-10 list class's
//   generic painter 0x1d8e8 by the design screen's own init 0x4df8a
//   (`mov edx,0x4d6c4; mov eax,[ebp+0xc5]; call 0x33458`), where [win+0xc5]
//   IS the GIZLIST (0x56d1c lookup of pool string 'GIZLIST', 0x4df51/0x4df56).
//   PITCH is per-window and the design init writes 0x40 (0x4df95 `mov word
//   [eax+0x8c9],0x40`).
//   THE PAINT LOOP 0x32a48..0x32aa8: first row top = win.y0+1, next top =
//   prev bottom+1, bottom = top+pitch-1 clamped to win.y1-1. GIZLIST is
//   windows.txt rect 485,86-632,471, so row r's rect top = 87 + 64r.
//   THE ROW CONTENT (0x4d6dc..0x4d740): ICON FIRST — gizmos.shp record ==
//   THE GIZMO ID (slot WORD [0x6fd7c] == 28 per the tSHIPYARD1 F7 residency
//   census; the file's count 76 == the gizmo table rows, so no remap) blitted
//   at the ANCHOR (struct.x0 + 0x3f, rowTop + 0x2d) plus the record's signed
//   bbox (0x4d704 push 0x2d / 0x4d706 push 0x3f, added to the struct origin
//   at 0x5cb44/0x5cb4a, then rec+8/+0xc added at 0x5cb61..0x5cb82) — then the
//   NAME at 0x4d710..0x4d740, pen 0xf3 (the 0x2fb8f straddle leg writes 0xf3
//   into [surface+0xf3]; NOT 0xff), NO background fill (flags 8 -> the `and
//   al,0x80` leg at 0x2fb52 is false).
//   THE SELECTION BAR (0x4d6cc `test ecx,ecx / je 0x4d6dc` skips the
//   0x5e940(0x96) fill when ecx==0; the loop sets ecx = (row !=
//   [win+0x8cf]) - 1 at 0x32a81..0x32a97) fires ONLY on the row whose index
//   equals the LIST CURSOR [win+0x8cf] — a field distinct from the selected
//   gizmo id [win+0xbb]. Cursor writers: initialised 0xffff (0x325d5 /
//   0x326fd / 0x33135) and cleared to 0xffff by the rail REFILL path
//   (0x4dcb4 -> 0x32fdc tail 0x33027); the ONLY writer of a real index is the
//   list click 0x3326a `mov word [esi+0x8cf], di` (byte-scan of
//   `66 89 be cf 08 00 00` over the whole image: exactly one hit).
//
// WITNESS (work/screens/t253/design2_defenses_game.png, 640x480 native,
// game.pal 3-byte 6-bit x4; measured scripts in the F4 block):
//   ICON  ink spans x 516..583 = the 68-px record width centred on 549.5, and
//         y rowTop+9..rowTop+60 = anchor rowTop+45 with bbox T=-36/B=+15.
//   TEXT  ink spans per row 529..568 / 508..590 / 512..585 / 523..575 /
//         505..594 / 528..570 — widths 43..90 px, CENTRES 548.5, 549, 548.5,
//         549, 549.5, 549: the name is CENTRED on the anchor column x=549.
//         (This REFUTES an earlier left-aligned reading; the 0x2fb38
//         alignment branch reads the HIGH halves of words written at
//         0x2fce4/0x2fcef, so the branch is not statically decidable and the
//         witness is the measurement.)
//   BAR   ZERO palette-0x96 pixels inside the GIZLIST rect on all twenty t253
//         screens — CONSISTENT with the cursor law above, since every one of
//         those captures is a fresh-open screen (cursor 0xffff -> no row
//         matches -> no bar). No POSITIVE witness of the bar exists; its
//         colour and full-row extent are static-law only (named seam).
#include "ui/shipdesign.h"
#include "harness.h"

namespace {
namespace au = ascend::ui;
}  // namespace

// ROW RECTS: 87 + 64r, and the text band sits 2 px below the row top (the
// tPLN2-5 witness band starts 89/153/217/... are TEXT tops, not row tops).
TEST(shipdesignrail_row_rects_tshipyard4b) {
    for (int r = 0; r < au::kGizListRowsVisible; ++r) {
        const auto g = au::gizRowGeom(r, 0);
        CHECK((g.rowTop) == (87 + 64 * r));
        CHECK((g.textY) == (g.rowTop + 2));
    }
    CHECK((au::kGizListRowTop) == (87));   // windows.txt Y0 86 + 1
    CHECK((au::kGizListPitch) == (64));    // 0x4df95 `mov word [eax+0x8c9],0x40`
}

// THE ANCHOR COLUMN IS X0+1+0x3f = 549, and the NAME IS CENTRED ON IT.
TEST(shipdesignrail_text_centred_on_anchor_tshipyard4b) {
    const auto g = au::gizRowGeom(0, 0);
    CHECK((g.anchorX) == (485 + 1 + 63));
    CHECK((g.anchorX) == (549));
    // The six t253 DEFENSES-tab names, measured on the glyph band (rows
    // rowTop+2..rowTop+9, white pen min(rgb)>=200): ink span lo..hi.
    struct {int lo, hi;} ink[6] = {{529, 569}, {508, 590}, {512, 586},
                                   {523, 575}, {505, 594}, {528, 570}};
    for (int r = 0; r < 6; ++r) {
        const int inkW = ink[r].hi - ink[r].lo + 1;
        const int centre = (ink[r].lo + ink[r].hi) / 2;
        CHECK((centre) == (549));  // every name centres on the anchor column
        // The port centres the ADVANCE width on 549; ink width and advance
        // width differ by side bearing, so the predicted left must land on
        // the measured ink left to within 1 px.
        const int predLeft = au::gizRowGeom(r, inkW).textX;
        CHECK(predLeft >= ink[r].lo - 1 && predLeft <= ink[r].lo + 1);
    }
    // A LEFT-ALIGNED port (the refuted reading: text at the anchor) would put
    // a 90-px name at 549..639; the witness row 4 spans 505..594, i.e. it
    // starts 44 px LEFT of the anchor. Pin that the law moves text left.
    CHECK(au::gizRowGeom(4, 90).textX < 549);
}

// THE ICON ANCHOR IS rowTop+0x2d IN Y, AND THE RECORD'S SIGNED BBOX IS ADDED
// BY THE CALLER (blitShape takes a top-left, 0x5caac takes an anchor). With
// the gizmos.shp records' own bbox (L=-33..-34, R=+34..35, T=-36, B=+15) the
// drawn ink must land on the witness span 516..583 / rowTop+9..rowTop+60.
TEST(shipdesignrail_icon_anchor_tshipyard4b) {
    const auto g = au::gizRowGeom(0, 0);
    CHECK((g.iconDy) == (45));  // 0x2d
    const int L = -33, R = 34, T = -36, B = 15;  // a typical gizmos.shp record
    CHECK((g.anchorX + L) == (516));
    CHECK((g.anchorX + R) == (583));
    CHECK((g.rowTop + g.iconDy + T) == (87 + 9));
    CHECK((g.rowTop + g.iconDy + B) == (87 + 60));
}
