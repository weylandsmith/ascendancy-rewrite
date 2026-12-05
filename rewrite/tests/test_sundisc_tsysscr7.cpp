// SPDX-License-Identifier: GPL-3.0-or-later
// tSYSSCR-7c SYSTEM-VIEW HEADER SUN DISC pins (S2b closure port). Law
// ui/sysview.h + docs/re/_wip_tSYSSCR7.md F13..F17 (BPLM runs
// dbg-tSYSSCR7b-a1 + dbg-tSYSSCR7b2-a1, rc=0): the header disc is suns.shp
// RECORD [star sun-type] drawn RAW at scale 0.2 (0x3333/0x10000) through
// the canvas-anchor law, LAST after the band fill + backdrop.
//   - RECORD LAW: suns.shp rec11 (the b2-measured Vega record, [star+0]=11)
//     decodes 86x89 at bbox (-45,-45), and its row 10 cols 29..56 are
//     BYTE-EXACT the fire-captured source row at esi (F15).
//   - CANVAS-ANCHOR LAW (F17): every suns k>=1 record carries the canvas
//     header u16 quad (149,149,75,75); the signed bbox is canvas-relative
//     anchor coords; dest = rect.origin + scale*anchor + scale*(L,T).
//     FIT: rec11 lands content top-left screen (482,20) size 17x18 and the
//     core source (col 37, row 10) value 87 lands screen (489,22) ==
//     surface (487,15) == the BPLM-armed core pixel (F14/F16).
//   - WIRING: ui.cpp paints the disc via blitShapeScaleF (statement-
//     anchored, tSPEC-1/tESC-1 pin law).
#include "ui/sysview.h"
#include "ui/statuslist.h"

#include <cmath>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "formats/shp.h"
#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

std::string readFile(const std::string& p) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return {};
    std::string s((std::istreambuf_iterator<char>(f)),
                  std::istreambuf_iterator<char>());
    return s;
}

TEST(sundisc_record11_row_tsysscr7) {
    REQUIRE_DATA();
    ascend::formats::ShapeLibrary suns;
    std::string err;
    if (!suns.load(kRepo + "/extracted/ascend01/data/suns.shp", &err)) {
        std::printf("SKIP-FAIL suns.shp load: %s\n", err.c_str());
        CHECK(false);
        return;
    }
    CHECK(suns.count() == 13);  // '1.10' count 13 == star-type domain (F16)
    const auto& r = suns.record(11);
    CHECK(int(r.width) == 86);   // bbox-diff dims (R-L+1), F15 header
    CHECK(int(r.height) == 89);
    CHECK(r.left == -45);        // canvas-relative anchor bbox
    CHECK(r.top == -45);
    std::vector<uint8_t> px;
    CHECK(suns.decode(11, px));
    CHECK(px.size() == size_t(86) * 89);
    // THE CAPTURED FIRE ROW (F15, b2 run esi dump == walk_rows row 10 cols
    // 29..56 EXACT): the first true corpus sprite match.
    static const int kFire[] = {9, 10, 11, 11, 12, 11, 12, 238, 87, 87, 15, 15,
                                15, 15, 15, 15, 15, 15, 87, 238, 12, 11, 11, 10,
                                9,  8,  173, 173, 6, 176};
    for (size_t i = 0; i < sizeof(kFire) / sizeof(kFire[0]); i++)
        CHECK(int(px[10 * 86 + 29 + i]) == kFire[i]);
    // The core pixel the BPLM armed: row 10 col 37 == 87 (the blitted byte
    // bl at fire EIP 0x5ddb3, F14).
    CHECK(int(px[10 * 86 + 37]) == 87);
}

TEST(sundisc_canvas_anchor_law_tsysscr7) {
    REQUIRE_DATA();
    const std::string img =
        readFile(kRepo + "/extracted/ascend01/data/suns.shp");
    CHECK(img.size() > 0x100);
    if (img.size() <= 0x100) return;
    // Directory law (shp.h): starts[0] = 0x10+tsz, starts[k] = entry k-1.
    const auto rd32 = [&](size_t o) {
        return uint32_t(uint8_t(img[o])) | uint32_t(uint8_t(img[o + 1])) << 8 |
               uint32_t(uint8_t(img[o + 2])) << 16 |
               uint32_t(uint8_t(img[o + 3])) << 24;
    };
    const auto rd16 = [&](size_t o) {
        return uint16_t(uint8_t(img[o])) | uint16_t(uint8_t(img[o + 1])) << 8;
    };
    const auto rd32s = [&](size_t o) { return int32_t(rd32(o)); };
    const uint32_t count = rd32(4);
    CHECK(count == 13);
    // tsz (table slot size, dword at +8) is INTENTIONALLY NOT READ here:
    // starts[0] is read straight from the directory, so the pad arithmetic
    // below is documentation, not a computation.
    // Directory (shp.h): starts[0] = 0x10+tsz, starts[k] = ENTRY k-1 at
    // 0x10+8*(k-1); there are N-1 ENTRIES (tsz = 8*(N+1) pads two slots —
    // reading entry N-1 reads padding: the k-loop must stop at count-1).
    // Canvas header u16 quad (149,149,75,75) on EVERY record k>=1 (F17:
    // verified over the whole suns.shp file this iteration).
    for (uint32_t k = 1; k < count; k++) {
        const size_t e = 0x10 + size_t(8) * (k - 1);
        const size_t rec = size_t(rd32(e)) | size_t(rd32(e + 4)) << 32;
        CHECK(int(rd16(rec + 0)) == 149);
        CHECK(int(rd16(rec + 2)) == 149);
        CHECK(int(rd16(rec + 4)) == 75);   // canvas anchor (75,75)
        CHECK(int(rd16(rec + 6)) == 75);
        // CLIP CONTAINMENT (sysview.h claim): every record at scale 0.2 from
        // the anchor lands inside the vendor dest rect {474,7,632,37}
        // surface = screen {476,14,634,44}.
        const int L = rd32s(rec + 8), T = rd32s(rec + 12);
        const int W = rd32s(rec + 16) - L + 1, H = rd32s(rec + 20) - T + 1;
        const au::Pt an = au::sysSunDiscAnchor();
        const int dx = an.x + int(std::lround(au::kSysSunScale * L));
        const int dy = an.y + int(std::lround(au::kSysSunScale * T));
        CHECK(dx >= 476 && dy >= 14);
        CHECK(dx + int(std::lround(au::kSysSunScale * W)) <= 634);
        CHECK(dy + int(std::lround(au::kSysSunScale * H)) <= 44);
    }
}

TEST(sundisc_anchor_geom_tsysscr7) {
    // Anchor constant: rect origin (474,7) surface + round(0.2*75) = (489,22)
    // surface + screen offset (2,7) = (491,29) (F15/F17 fit to the b2-
    // measured core pixel).
    const au::Pt an = au::sysSunDiscAnchor();
    CHECK(an.x == 491);
    CHECK(an.y == 29);
    // Scale constant == the 16.16 pair 0x3333 measured at the 0x165b3 push
    // (0x3333/0x10000 = 0.199996 — the vendor fixed-point value, NOT 0.2
    // exactly; the port rounds per-edge so the two agree at this scale).
    CHECK(std::abs(au::kSysSunScale - double(0x3333) / 65536.0) < 1e-3);
    CHECK(au::kSysSunRectX0 == 474);  // dest rect surface origin (F15)
    CHECK(au::kSysSunRectY0 == 7);
    CHECK(au::kSysSunCanvasAnchor == 75);
    CHECK(au::kSysSunScreenDx == 2 && au::kSysSunScreenDy == 7);
    // rec11 landing geometry (F17 fit check): content top-left screen
    // (482,20), size 17x18, core src (37,10) -> dest screen (489,22).
    const int L = -45, T = -45, W = 86, H = 89;
    const int dx = an.x + int(std::lround(au::kSysSunScale * L));
    const int dy = an.y + int(std::lround(au::kSysSunScale * T));
    CHECK(dx == 482);
    CHECK(dy == 20);
    CHECK(int(std::lround(au::kSysSunScale * W)) == 17);
    CHECK(int(std::lround(au::kSysSunScale * H)) == 18);
    // Nearest-sample core landing (SDL downscale src = floor((d+0.5)/s)):
    // dest col 7 samples src col 37, dest row 2 samples src row 12; the
    // VENDOR step law lands src (37,10) at dest (482+7, 20+2) = (489,22) ==
    // the BPLM core surface (487,15) + (2,7) (F16 exact).
    CHECK(482 + int(std::lround(au::kSysSunScale * 37)) == 489);
    CHECK(20 + int(std::lround(au::kSysSunScale * 10)) == 22);
    // Selector domain: star type 0..12 -> record index (statuslist.h law,
    // census F16: 15 stars span 0..12 < 13); out of domain refuses.
    CHECK(au::statusSunSelector(11) == 11);
    CHECK(au::statusSunSelector(12) == 12);
    CHECK(au::statusSunSelector(13) == -1);
}

TEST(sundisc_paint_wiring_tsysscr7) {
    const std::string ui = readFile(kRepo + "/rewrite/src/ui/ui.cpp");
    CHECK(!ui.empty());
    // STATEMENT-anchored (tSPEC-1): the blit call itself, not a comment or
    // a log line, and the line is not commented out (tESC-1).
    const std::string stmt =
        "blitShapeScaleF(ren, kLibs[sunLib], sunRec, an.x,";
    const size_t pos = ui.find(stmt);
    CHECK(pos != std::string::npos);
    if (pos != std::string::npos) {
        const size_t ls = ui.rfind('\n', pos);
        const std::string line = ui.substr(ls + 1, pos - ls - 1);
        CHECK(line.find("//") == std::string::npos);
        // Inside the system-view header block (between the header comment
        // and the BatListWnd block), and BEFORE the name/class text draws
        // (vendor order: fill -> backdrop -> SUN last; text order
        // unobservable, kept vendor-side).
        const size_t hdr = ui.find("tSYSSCR-7c SUN DISC");
        const size_t list = ui.find("BatListWnd (TYPE 10 474,142-632,394)");
        const size_t name = ui.find("txt.draw(ren, 515, 10, s.name", pos);
        CHECK(hdr != std::string::npos && hdr < pos);
        CHECK(list != std::string::npos && pos < list);
        CHECK(name != std::string::npos && pos < name);
    }
    // Witness log statement present and live.
    const std::string logStmt = "\"ui sysview sun rec %d anchor %d,%d \"";
    const size_t lp = ui.find(logStmt);
    CHECK(lp != std::string::npos);
    if (lp != std::string::npos) {
        const size_t ls = ui.rfind('\n', lp);
        CHECK(ui.substr(ls + 1, lp - ls - 1).find("//") ==
              std::string::npos);
    }
    // The scale constant used at the call site is the cited 0.2 law, not a
    // literal.
    CHECK(ui.find("an.y, kSysSunScale)") != std::string::npos);
}

}  // namespace
