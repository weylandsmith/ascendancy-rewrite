// SPDX-License-Identifier: GPL-3.0-or-later
// tSTYLEBLOCK (the design readout's DRAW POSITION).
//
// The vendor draws the readout line via FUN_0002fb38 with the draw struct
// written at 0x4eb0c..0x4eb1c (docs/re/_wip_tSTYLEBLOCK.md F7):
//   0x4eaf3 mov ecx,0x484f8 / esi=7 / eax=0x130 / edx=0x66 -> the
//           0x5e940 FILL leg (black) rect {7,7,304,102}
//   0x4ec51..0x4ec7f copies the same [ebp-0xa] struct to 0x7d3a2 and calls
//           0x2fb38 with ebx=3; the flags bit0 branch 0x2fc6b..0x2fc8d CENTRES
//           the line: x = x0 + (x1 - x0 - w)/2.
//   0x4ec6b push colour 2 -> ink 0x13 + 4*T18[race] (race-0 census T18=0 ->
//           game.pal[0x13]); face = the BIG face (witness ink height 11 px,
//           fnt.md bigfont h=11).
// WITNESS work/screens/t253/design2_defenses_game.png (640x480 native):
// ink x 85..226 CENTRE 155.5 == 7 + 297/2 exactly; ink rows 10..20 (h=11);
// ink RGB (0,170,82) == game.pal[0x13] scaled. Runner scripts/
// tSTYLEBLOCK_witness.py.
//
// The old port line drew at dp.x+8/dp.y+6 (the big design panel, small white
// face) — the tSHIPYARD-6 "anchor needs live RAM" placeholder. F5 REFUTED
// that premise: 0x6978 is a load-time FIXUP SITE (measured runtime immediate
// 0x248978 = P0+0x82bb0+0x6978, +0x242000 delta on 8 sites x 3 saves) whose
// target holds the orbiter state-name strings, not a style block.
#include "harness.h"

#include <fstream>
#include <sstream>
#include <string>

namespace {
std::string stripped() {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) +
                    "/rewrite/src/ui/ui.cpp");
    std::stringstream ss;
    ss << f.rdbuf();
    std::string s = ss.str(), o;
    for (size_t i = 0; i < s.size();) {
        if (i + 1 < s.size() && s[i] == '/' && s[i + 1] == '/') {
            while (i < s.size() && s[i] != '\n') ++i;
            continue;
        }
        if (i + 1 < s.size() && s[i] == '/' && s[i + 1] == '*') {
            i += 2;
            while (i + 1 < s.size() && !(s[i] == '*' && s[i + 1] == '/')) ++i;
            i += 2;
            continue;
        }
        o += s[i++];
    }
    return o;
}
}  // namespace

TEST(readout_anchor_tstyleblock) {
    const std::string ui = stripped();
    CHECK(!ui.empty());
    // The centred draw at the measured anchor: x = 7 + (297 - w)/2, y = 10,
    // BIG face, pal-0x13 green ink.
    CHECK(ui.find("7 + (297 - txt.width(nm, true)) / 2, 10, nm,") !=
          std::string::npos);
    CHECK(ui.find("SDL_Color{0, 170, 81, 255}") != std::string::npos);
    // The superseded placeholder must be gone.
    CHECK(ui.find("dp.x + 8, dp.y + 6, nm") == std::string::npos);
}
