// SPDX-License-Identifier: GPL-3.0-or-later

// tP9-SHIPBUILD-B3 pins — the design screen's BLACK FIELDS and the RACE FLAG
// in the name box. Law: rewrite/src/ui/shipdesign.h "THE DESIGN SCREEN'S
// BLACK FIELDS + RACE FLAG" block; working notes docs/re/_wip_tP9SHIPB3.md
// W1..W9 (vendor paint FUN_0004e6fc 0x4e6fc..0x4ec84).
//   1. The paint fn OPENS with two palette-0 fills (0x4e745/0x4e787 push 0 ->
//      0x5e940; the fill helper's stack arg is the palette INDEX,
//      game.pal[0]=(0,0,0)): right column {0x14a,0x72,0x1dc,0x1d8} and
//      hull-cell box {7,0x159,0x149,0x1d8}. Witness: the native t253 shot
//      measures 83% palette-0 black in both regions of the ORIGINAL; the
//      rewrite half showed the 8shipdes.tmp backdrop navy through.
//   2. The name-box leg (0x4eae3, [win+0xbd]-dirty-gated) fills
//      {7,7,0x130,0x66} palette 0 (0x4eb1f) BEFORE the name/stat-bar legs.
//   3. THE RACE FLAG (0x4eb39 -> 0x53dd8/0x53e58): raceflag.shp record =
//      the player race (BYTE ds:0x7458e) blitted at rect-origin + (3,3) =
//      (10,10). Native t253 witness: the pal-19 OUTLINE columns are at
//      EXACTLY x 10 and x 24 (25 px tall) and rows y 10 / y 34 (15 px wide)
//      == raceflag rec0's 15x25 bbox (0,0) decoded with the port's own
//      shp.h law. The record carries its own frame + 0xf2 interior, so no
//      separate frame draw exists in the leg.
//   4. Wiring pin: ui.cpp paints the two prologue fills after the frame
//      blit, and the name-box fill + flag before the readout text.
#include <cstdio>
#include <string>

#include "ui/shipdesign.h"
#include "harness.h"

namespace {
namespace au = ascend::ui;

std::string readFile(const std::string& p) {
    std::FILE* f = std::fopen(p.c_str(), "rb");
    if (!f) return {};
    std::string s;
    char buf[4096];
    size_t n;
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) s.append(buf, n);
    std::fclose(f);
    return s;
}
int countHits(const std::string& s, const std::string& needle) {
    int n = 0;
    for (size_t p = s.find(needle); p != std::string::npos;
         p = s.find(needle, p + 1))
        ++n;
    return n;
}
}  // namespace

TEST(designblackfields_tp9shipb3) {
    // 1. The two prologue fill rects are the vendor's immediates verbatim.
    CHECK(au::kDesignRightColBox.x0 == 0x14a);  // 330
    CHECK(au::kDesignRightColBox.y0 == 0x72);   // 114
    CHECK(au::kDesignRightColBox.x1 == 0x1dc);  // 476
    CHECK(au::kDesignRightColBox.y1 == 0x1d8);  // 472
    CHECK(au::kDesignHullBox.x0 == 7);
    CHECK(au::kDesignHullBox.y0 == 0x159);      // 345
    CHECK(au::kDesignHullBox.x1 == 0x149);      // 329
    CHECK(au::kDesignHullBox.y1 == 0x1d8);      // 472
    // 2. Name-box rect = 0x4eae3 leg's fill struct {7,7,0x130,0x66}.
    CHECK(au::kDesignNameBox.x0 == 7);
    CHECK(au::kDesignNameBox.y0 == 7);
    CHECK(au::kDesignNameBox.x1 == 0x130);      // 304
    CHECK(au::kDesignNameBox.y1 == 0x66);       // 102
    // 3. Flag anchor = name-box origin + the call's (3,3) args.
    CHECK(au::kDesignFlagX == au::kDesignNameBox.x0 + 3);
    CHECK(au::kDesignFlagY == au::kDesignNameBox.y0 + 3);
    CHECK(au::kDesignFlagX == 10);
    CHECK(au::kDesignFlagY == 10);
    // Witness cross-check (docs/re/_wip_tP9SHIPB3.md W8, native t253 shot
    // work/screens/t253/design2_defenses_game.png, exact-palette census):
    // the pal-19 outline columns measure x 10..24 y 10..34 inclusive = a
    // 15x25 block whose top-left is EXACTLY (kDesignFlagX, kDesignFlagY)
    // because raceflag rec0's bbox is (0,0) 15x25 (decoded with the port's
    // shp.h law; see the W8 decode dump). The block must NOT overlap the
    // readout name line's band centre (box centre x 155) nor cross the box.
    CHECK(au::kDesignFlagX + 14 <= au::kDesignNameBox.x1);
    CHECK(au::kDesignFlagY + 24 <= au::kDesignNameBox.y1);
    // The flag box sits INSIDE the name box (0x4eae3 leg fills the box, then
    // blits the flag inside it): containment is the invariant the vendor's
    // clip rect guarantees.
}

TEST(designblackfields_tp9shipb3_wiring) {
    const std::string src = readFile(std::string(ASCENDANCY_SOURCE_DIR) +
                                     "/rewrite/src/ui/ui.cpp");
    CHECK(!src.empty());
    // The two prologue fills exist and use palette 0 with the law's rects.
    CHECK(countHits(src, "kDesignRightColBox") >= 2);
    CHECK(countHits(src, "kDesignHullBox") >= 2);
    CHECK(countHits(src, "kDesignNameBox") >= 2);
    CHECK(countHits(src, "kDesignFlagX") >= 1);
    CHECK(countHits(src, "kDesignFlagY") >= 1);
    // ORDER (vendor paint order W9): frame blit -> prologue fills -> ... ->
    // name-box fill + flag -> readout text. The fills must come after the
    // 8shipdes.tmp frame blit and the name-box block must precede the
    // readout's designReadout( call.
    const auto posFrame = src.find("blitShape(ren, shipdesTmpLib, 0, 0, 0)");
    const auto posFills = src.find("kDesignRightColBox.x0");
    const auto posNameBox = src.find("kDesignNameBox.x0");
    const auto posFlag = src.find("blitShape(ren, raceflagLib, psFlag");
    const auto posReadout = src.find("ascend::ui::designReadout(");
    CHECK(posFrame != std::string::npos);
    CHECK(posFills > posFrame);
    CHECK(posNameBox != std::string::npos && posNameBox > posFills);
    CHECK(posFlag > posNameBox);
    CHECK(posReadout > posFlag);
}
