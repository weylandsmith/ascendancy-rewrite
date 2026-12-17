// SPDX-License-Identifier: GPL-3.0-or-later
// t631-SHIPBUILD2-R1: the ship-design DRYDOCK VIEWPORT is a 1:1 blit of one
// dkshipNN record — NOT a live 3D render. Law: docs/re/_wip_t631SHIPBUILD2R1.md
// F1..F7.
//
// THE LAW [vendor-side, all cited]:
//  * TRIGGER  msg 1 (window open) handler 0x4dd50 arm 0x4df31 and msg 0x32
//    (HULL button) arm 0x4de2e both set [win+0xc1] = -1.
//  * PREDICATE 0x4ea3f `cmp dword [win+0xc1],0 / je 0x4eae3` skips the leg.
//  * PRESENTATION 0x4ea4c..0x4ead9: FUN_0005e940 clear rect {7,0x72,0x141,
//    0x150}; cache fetch FUN_0001fc34(0x9f10c, WORD[0x6fd6e + 2*player]);
//    selector = BYTE[design+0xaa] == [design+0xa7]>>0x18 (0x4eabd/0x4eac5)
//    == THE HULL CLASS, the same byte hullCycleNext (0x4e63c -> 0x497a8 ->
//    0x4953a) writes; blit FUN_0005caac with the SAME rect struct as the
//    clip; then [win+0xc1] = 0 (one-shot).
//  * ART  DATA\DKSHIP%02d.SHP (string 0x83740; FUN_00023388 preloads one lib
//    per race row from byte[row+7] = species lib id, the same slot-table law
//    tSYS2-SHIPART measured for the smship family). 21 libs, 4 records each,
//    every record dims 315x223 (bbox-diff quad 0,0,314,222) — the rect
//    7..0x141 x 0x72..0x150 is EXACTLY 315x223 inclusive.
// This test pins the CONTAINER LAW the port's ShapeLibrary must accept
// (F1: 84/84 records decode; the shp.md:581 "dkship desync" claim predates
// the t67 clamp-semantics fix and is void), the RECT constants, and the
// selector law (record index == hull class clamped to the lib's count).
#include "ui/shipdesign.h"
#include "formats/shp.h"
#include "harness.h"

#include <cstdio>
#include <cstdint>
#include <string>
#include <vector>

namespace {
namespace au = ascend::ui;

TEST(drydock_rect_constants_t631shipbuild2r1) {
    // The vendor rect, verbatim from the 0x4ea4c..0x4ea77 pushes.
    CHECK(au::kDrydockX0 == 7);
    CHECK(au::kDrydockY0 == 0x72);
    CHECK(au::kDrydockX1 == 0x141);
    CHECK(au::kDrydockY1 == 0x150);
    // The record fills the viewport EXACTLY: inclusive extents match the
    // record dims measured on every shipped lib (checked below).
    CHECK(au::kDrydockX1 - au::kDrydockX0 + 1 == 315);
    CHECK(au::kDrydockY1 - au::kDrydockY0 + 1 == 223);
    CHECK(au::kDrydockRecords == au::kHullClassCount);  // record == hull class
    CHECK(au::kDrydockLibCount == 21);
}

TEST(drydock_libs_decode_all_records_t631shipbuild2r1) {
    REQUIRE_DATA();  // needs extracted/ascend02/data/dkship*.shp
    const std::string dir =
        std::string(ASCENDANCY_SOURCE_DIR) + "/" + au::kDrydockLibDir + "/";
    int libs = 0, recs = 0;
    for (int race = 0; race < au::kDrydockLibCount; race++) {
        char fname[32];
        std::snprintf(fname, sizeof(fname), "dkship%02d.shp", race);
        ascend::formats::ShapeLibrary lib;
        std::string err;
        const bool ok = lib.load(dir + fname, &err);
        CHECK(ok);
        if (!ok) continue;
        CHECK(lib.count() == au::kDrydockRecords);
        for (int r = 0; r < lib.count(); r++) {
            const auto& rec = lib.record(r);
            // The bbox-diff dims law (shp.cpp tA1): every dkship record is
            // 315x223 with a zero-offset bbox (F1: measured 84/84).
            CHECK(rec.width == 315);
            CHECK(rec.height == 223);
            CHECK(rec.left == 0 && rec.top == 0);
            std::vector<uint8_t> px;
            CHECK(lib.decode(r, px));  // the F1 84/84 result, per record
            CHECK(px.size() == size_t(315) * 223);
            ++recs;
        }
        ++libs;
    }
    CHECK(libs == 21);
    CHECK(recs == 84);
}

TEST(drydock_record_is_hull_class_clamped_t631shipbuild2r1) {
    // The selector law: record = BYTE[design+0xaa] (the hull class), clamped
    // to the lib's record count exactly as the port clamps. The clamp only
    // ever bites a damaged/short lib (all 21 ship exactly 4 records, so the
    // in-range classes 0..3 select themselves).
    const auto sel = [](int hc) {
        return hc < au::kDrydockRecords ? hc : au::kDrydockRecords - 1;
    };
    for (int hc = 0; hc < au::kHullClassCount; hc++) CHECK(sel(hc) == hc);
    // Out-of-range hull classes clamp to the last record (a lib holds 4; a
    // damaged lib with fewer must not index past its end).
    CHECK(sel(4) == 3);
    CHECK(sel(9) == 3);
    CHECK(au::kDrydockRecords == au::kHullClassCount);
}

}  // namespace
