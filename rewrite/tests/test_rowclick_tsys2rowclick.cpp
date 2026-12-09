// SPDX-License-Identifier: GPL-3.0-or-later
// tSYS2-ROWCLICK (D44 item 6) — the system-view detail mode suppresses the
// BatControlWnd button faces ONLY, never the BatModeWnd console.
//
// USER DEFECT: "clicking a planet ROW in the system view navigates nowhere AND
// blanks ALL right-hand button art." Reproduced live
// (scripts/tSYS2ROWCLICK_witness.sh, /tmp/trowclick): the row click selected
// correctly but the rail before->after diff spanned y1..472 — the bottom
// console rows DIED (y403..433 lost 3844 px, y442..472 lost 3131 px, all to
// the (16,16,24) backdrop).
//
// THE VENDOR DOES NOT BLANK THEM. Banked witness pair
// work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/79_crell_after.png ->
// 81_row_after.png (a real vendor row click on Crell II, per-band changed px
// over x466..639, re-measured this iteration):
//     hdr  0-49    6146 | row1  55-85   5194 | row2 103-133  4885
//     list 142-394 16286 | gap 395-402 0 | row4 403-433 0 | row5 442-472 0
// and the console face art survives byte-identical: non-bg px 5394 before ==
// 5394 after in EACH console band (13746 == 13746 over y395..473).
//
// THE LAW: fn 0x16420's mode!=0 detail repaint covers the header body rect
// {466,0,639,[win+0x8c9]+8 = 94} plus the k19 frame record (174x141 at
// (466,0)) — it STRUCTURALLY cannot reach y>=403 (docs/re/_wip_tSYS2DETAIL.md
// F6 body rect, F13 black-fill x466..639 y0..141). The DISCRIMINATOR between
// the faces that vanish and the faces that survive is the windows.txt PARENT,
// not a pixel threshold: extracted/ascend00/windows.txt ln 1193..1420 puts
// Pass/Repeat/Auto (y55..85), My^Items/Other^Items and W/S/Z/I (y103..133)
// under BatControlWnd — the window whose frame the detail repaint replaces —
// while TogGrid/RotateLeft/RotateRight/ZoomIn/ZoomOut/TogElevation
// (y403..433) and Recenter/Abandon (y442..472) are children of BatModeWnd,
// the FIELD window (rect 7,7-465,472), which the repaint never touches.
#include "ui/sysview.h"

#include <cstdlib>
#include <fstream>
#include <string>

#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

// The windows.txt PARENT verbatim, per record, in table order.
struct Expect {
    const char* name;
    const char* parent;  // "BatModeWnd" | "BatControlWnd"
    int y0, y1;
};
const Expect kExpect[17] = {
    {"TOGGRID", "BatModeWnd", 403, 433},   {"BATROTLEFT", "BatModeWnd", 403, 433},
    {"BATROTRIGHT", "BatModeWnd", 403, 433}, {"BATZOOMIN", "BatModeWnd", 403, 418},
    {"BATZOOMOUT", "BatModeWnd", 419, 433}, {"RECENTER", "BatModeWnd", 442, 472},
    {"TOGELEV", "BatModeWnd", 403, 433},   {"ABANDON", "BatModeWnd", 442, 472},
    {"My^Items", "BatControlWnd", 103, 133}, {"Other^Items", "BatControlWnd", 103, 133},
    {"Repeat", "BatControlWnd", 55, 85},   {"Pass", "BatControlWnd", 55, 85},
    {"Auto", "BatControlWnd", 55, 85},     {"W", "BatControlWnd", 103, 133},
    {"S", "BatControlWnd", 103, 133},      {"Z", "BatControlWnd", 103, 133},
    {"I", "BatControlWnd", 103, 133},
};

TEST(rowclick_parent_partition_tsys2rowclick) {
    // The table's parent field must match windows.txt record-for-record.
    for (int i = 0; i < au::kSysCtlCount; ++i) {
        const au::SysCtlControl& cc = au::kSysCtl[i];
        CHECK(std::string(cc.name) == kExpect[i].name);
        CHECK(cc.rect.y0 == kExpect[i].y0 && cc.rect.y1 == kExpect[i].y1);
        const bool isMode = cc.parent == au::SysCtlParent::kBatMode;
        CHECK(isMode == (std::string(kExpect[i].parent) == "BatModeWnd"));
    }
}

TEST(rowclick_suppression_is_parent_bounded_tsys2rowclick) {
    // THE DEFECT: the old gate suppressed the WHOLE rail in detail mode, so
    // the console died. The law: BatModeWnd children paint in BOTH modes.
    int mode = 0, control = 0;
    for (int i = 0; i < au::kSysCtlCount; ++i) {
        const au::SysCtlControl& cc = au::kSysCtl[i];
        const bool suppressed = au::sysCtlSuppressedInDetail(cc.parent);
        if (cc.parent == au::SysCtlParent::kBatMode) {
            ++mode;
            CHECK(!suppressed);  // console survives detail mode
            CHECK(cc.rect.y0 >= 403);  // and it is the BELOW-FRAME group
        } else {
            ++control;
            CHECK(suppressed);  // the frame-replaced group
            CHECK(cc.rect.y1 <= 133);
        }
    }
    CHECK(mode == 8);      // grid, rot x2, zoom x2, elevation, recenter, abandon
    CHECK(control == 9);   // pass/repeat/auto + my/other items + W S Z I
    // The partition is EXACTLY the measured y boundary: no BatModeWnd control
    // sits inside the y0..141 repaint band and no BatControlWnd control sits
    // in the surviving console band. (This is why the parent field, not a
    // magic threshold, is the law.)
    CHECK(au::sysCtlSuppressedInDetail(au::SysCtlParent::kBatControl));
    CHECK(!au::sysCtlSuppressedInDetail(au::SysCtlParent::kBatMode));
}

TEST(rowclick_table_matches_windows_txt_tsys2rowclick) {
    // Vendor-data pin: parse the state-16 console records out of windows.txt
    // and confirm the table's PARENT field is verbatim, not inferred.
    REQUIRE_DATA();
    std::ifstream f(kRepo + "/extracted/ascend00/windows.txt", std::ios::binary);
    if (!f) { CHECK(!"windows.txt unreadable"); return; }
    std::string all((std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());
    for (size_t i = 0; i < all.size(); ++i)
        if (all[i] == '\r') all[i] = '\n';  // CRLF -> so field lines split clean
    for (int i = 0; i < au::kSysCtlCount; ++i) {
        const std::string name = au::kSysCtl[i].name;
        const std::string key = "NAME           " + name + "\n";
        const std::string want =
            au::sysCtlSuppressedInDetail(au::kSysCtl[i].parent) ? "BatControlWnd"
                                                                : "BatModeWnd";
        // Some names recur (W also appears under the WMGRDEBUG debug window),
        // so the pin is: at least one record with this NAME carries this
        // PARENT *and* this rect. That is the state-16 record.
        bool found = false;
        for (size_t at = all.find(key); at != std::string::npos;
             at = all.find(key, at + 1)) {
            const size_t p = all.find("PARENT         ", at);
            if (p == std::string::npos) continue;
            const size_t p0 = p + 15;
            const size_t p1 = all.find('\n', p0);
            std::string parent = all.substr(p0, p1 - p0);
            while (!parent.empty() && parent.back() == ' ') parent.pop_back();
            const size_t y0p = all.find("Y0             ", at);
            const size_t y1p = all.find("Y1             ", at);
            if (y0p == std::string::npos || y1p == std::string::npos) continue;
            const int y0 = std::atoi(all.substr(y0p + 15, 8).c_str());
            const int y1 = std::atoi(all.substr(y1p + 15, 8).c_str());
            if (parent == want && y0 == au::kSysCtl[i].rect.y0 &&
                y1 == au::kSysCtl[i].rect.y1)
                found = true;
        }
        CHECK(found);
    }
}

TEST(rowclick_wiring_tsys2rowclick) {
    // WIRING (tSPEC-1 statement-anchored law): the button-face draw loop in
    // ui.cpp must gate on the PARENT predicate, and must NOT retain the
    // whole-rail `!sysDetail` loop gate that caused the defect.
    std::ifstream f(kRepo + "/rewrite/src/ui/ui.cpp");
    std::string src((std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());
    CHECK(!f.fail());
    CHECK(src.find("if (sysDetail && sysCtlSuppressedInDetail(kSysCtl[i].parent))") !=
          std::string::npos);
    CHECK(src.find("for (int i = 0; !sysDetail && i < kSysCtlCount; i++)") ==
          std::string::npos);
}
}  // namespace
