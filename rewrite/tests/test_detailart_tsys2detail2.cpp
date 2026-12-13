// SPDX-License-Identifier: GPL-3.0-or-later

// tSYS2-DETAIL-2 system-screen detail-row ITEM ART law pins.
// Law source: vendor row painter fn 0x15428 0x1543d..0x154d3
// (docs/re/_wip_tSYS2DETAIL2_F3.md / _F5.md): lib = planitem.shp (loader
// cache slot 30), record index == BYTE[row entry+1] == the planitem ITEM ID,
// centred in the row rect by helper 0x2fed0 (content top-left =
// rect.xy + (rectWH - bboxWH)/2, arithmetic-shift rounding), blit anchor =
// content-corner MINUS the record's signed bbox offset (the blitShape
// anchor law, FUN_0005d5a1). Row rect = (BatListWnd.x0+1, y0+1+84*i,
// (x1-1)-(x0+1), 84); pitch 84 = installer `mov word [list+0x8c9],0x54`
// at 0x16ac0 (the build-slot arm 0x16aba that installs painter 0x15428).
// WITNESS (Vega II after-frame work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/
// 13_row_after.png): item 28 art ink x518..586 y158..210 = rec28 content
// (69x54, bbox -34,-25,34,28) at predicted content corner (518,158);
// exact-colour fit 1.0000 at that anchor vs 0.2175 runner-up
// (scripts/tSYS2D2_rowartfit.py).
#include "formats/shp.h"
#include "ui/sysview.h"

#include <cmath>
#include <string>

#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
const std::string kA01 =
    std::string(ASCENDANCY_SOURCE_DIR) + "/extracted/ascend01/data/";

// The port's centring law, verbatim from ui.cpp's detail-row loop.
struct Anchor { int x, y; };
Anchor detailArtAnchor(const ascend::formats::ShapeLibrary& lib, int rec,
                       int row) {
    const auto& r = lib.record(rec);
    constexpr int kRowRectX = ascend::ui::kBatListWnd.x0 + 1;
    constexpr int kRowRectW = (ascend::ui::kBatListWnd.x1 - 1) - kRowRectX;
    const int cx = kRowRectX + (kRowRectW - int(r.width)) / 2;
    const int cy = ascend::ui::kBatListWnd.y0 + 1 + 84 * row +
                   (84 - int(r.height)) / 2;
    return {cx - r.left, cy - r.top};
}
}  // namespace

TEST(detailart_tsys2detail2_rec28_witness_anchor) {
    REQUIRE_DATA();  // loads planitem.shp (tPUSH6 data-less census)
    ascend::formats::ShapeLibrary lib;
    std::string err;
    bool ok = lib.load(kA01 + "planitem.shp", &err);
    CHECK(ok);
    if (!ok) return;  // vendor corpus absent: nothing to pin against
    CHECK(lib.count() == 40);
    // Record 28 = item 28 "Orbital Missile Base" (the single Vega II detail
    // row in the witness): bbox law gives content 69x54 at offset (-34,-25).
    const auto& r = lib.record(28);
    CHECK(int(r.width) == 69);
    CHECK(int(r.height) == 54);
    CHECK(r.left == -34);
    CHECK(r.top == -25);
    const Anchor a = detailArtAnchor(lib, 28, 0);
    // Content corner = anchor + (left,top) must be the measured ink corner.
    CHECK(a.x + r.left == 518);
    CHECK(a.y + r.top == 158);
}

TEST(detailart_tsys2detail2_centres_every_record_in_the_row_rect) {
    REQUIRE_DATA();  // loads planitem.shp (tPUSH6 data-less census)
    ascend::formats::ShapeLibrary lib;
    std::string err;
    bool ok = lib.load(kA01 + "planitem.shp", &err);
    CHECK(ok);
    if (!ok) return;
    constexpr int kX = ascend::ui::kBatListWnd.x0 + 1;
    constexpr int kW = (ascend::ui::kBatListWnd.x1 - 1) - kX;
    int checked = 0;
    for (int rec = 0; rec < lib.count(); ++rec) {
        const auto& r = lib.record(rec);
        if (r.width == 0 || r.width > 4096 || r.height == 0 ||
            r.height > 4096)
            continue;  // decode-reject class, painter would skip the blit
        const Anchor a = detailArtAnchor(lib, rec, 3);
        const int cx = a.x + r.left, cy = a.y + r.top;
        const int rowTop = ascend::ui::kBatListWnd.y0 + 1 + 84 * 3;
        // Centred within 1 px on both axes (sar rounding), and the content
        // stays inside the row rect for every record the loader accepts.
        const int dx = (kX + kW / 2) - (cx + int(r.width) / 2);
        const int dy = (rowTop + 42) - (cy + int(r.height) / 2);
        CHECK(std::abs(dx) <= 1);
        CHECK(std::abs(dy) <= 1);
        CHECK(cx >= kX - 1 && cx + int(r.width) <= kX + kW + 1);
        CHECK(cy >= rowTop && cy + int(r.height) <= rowTop + 84);
        ++checked;
    }
    CHECK(checked == 40);  // every planitem record participates
}
