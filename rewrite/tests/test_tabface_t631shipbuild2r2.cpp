// SPDX-License-Identifier: GPL-3.0-or-later
// t631-SHIPBUILD2-R2 (OQ-SHIPBUILD2 R2) — THE SHIP-DESIGN TAB FACE LAW.
// docs/re/_wip_t631SHIPBUILD2R2.md F1..F6.
//
// F2 (windows.txt ln 897..1002 + the record census): the seven tab faces are
// SHAPEFRAME record n (WEAPONS SF2 -> rec2 ... SPECIAL SF8 -> rec8), NOT
// t+1 — the wide record (rec3, 70x31) is the wide HULL rect (524..593), and
// rec0/rec1 are the hull-grid EMPTY diamond (0x4e903) / HOVER frame
// (0x4e886), which the old mapping drew INTO the WEAPONS tab. MEASURED on
// the t253 native 640x480 corpus: 21/21 inactive tab states match their
// SHAPEFRAME record pixel-exactly (tol<=4, game.pal 6->8)
// (scripts/t631SHIPBUILD2R2_padcensus.py).
//
// F4 (scripts/t631SHIPBUILD2R2_wellswap.py + _hoverscan.py): the tab under
// the MOUSE re-blits through the vendor's palette-TRANSLATION blitter with
// slot [pal_base+0xf2]=0x96: well 242 (12,32,48) renders as 150 (16,69,77).
// Seven hovered-tab states match the swap render with the mouse arrow as the
// ONLY residual (0 px outside its 102-px box); reopen_game.png (ENERGY
// selected, mouse off-pad) shows the selected tab COLD-PLAIN — selection
// paints NOTHING on the face. NO availability dim exists in the art (F1: no
// greyed record) or in any of the 10 design-screen captures.
//
// F5 (restored image): hot-paint arm FUN_00031a30 remap blit
// 0x31a95..0x31ab2 (FUN_0005cf77/0x5cf96, steady slot 0x96 restore at
// 0x31aa4); cold arm plain blit 0x31897/0x3189f in FUN_000317bc; TRIGGER =
// mouse-over dispatch 0x317d4 (DAT_0007d35e == win+0x41).
#include "formats/shp.h"
#include "harness.h"
#include "ui/shipdesign.h"

#include <fstream>
#include <string>
#include <vector>

namespace {
namespace af = ascend::formats;
namespace au = ascend::ui;

std::string slurp(const std::string& p) {
    std::ifstream f(p, std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(f)),
                       std::istreambuf_iterator<char>());
}

std::string readRepo(const char* rel) {
    return slurp(std::string(ASCENDANCY_SOURCE_DIR) + "/" + rel);
}

af::ShapeLibrary shipdes() {
    af::ShapeLibrary lib;
    std::string err;
    lib.load(std::string(ASCENDANCY_SOURCE_DIR) +
                 "/extracted/ascend01/data/8shipdes.shp",
             &err);
    return lib;
}
}  // namespace

// P1 — the SHAPEFRAME n -> record n mapping is geometrically forced: the
// seven tab rect widths (windows.txt, pinned by test_shipbuilder_t5) match
// records 2..8 IN ORDER, and rec1 (the only 74x37 twin of the rec0 diamond)
// matches NO tab rect. t+1 would put the HOVER FRAME in WEAPONS and ENERGY's
// art in SPECIAL.
TEST(tab_faces_are_shapecframe_records_2_to_8_t631shipbuild2r2) {
    REQUIRE_DATA();
    const auto lib = shipdes();
    CHECK(lib.count() == 9);
    if (lib.count() != 9) return;
    // windows.txt tab rect widths (inclusive spans): 31,70,31,31,31,31,31.
    const int w[7] = {31, 70, 31, 31, 31, 31, 31};
    for (int t = 0; t < 7; ++t) {
        CHECK(int(lib.record(t + 2).width) == w[t]);
        CHECK(int(lib.record(t + 2).height) == 31);
    }
    // rec0/rec1 are the hull-grid diamond + hover frame (74x37, bbox
    // (-36,-18)) — NOT tab faces (t631-SHIPBUILD2-A F2 / 0x4e886-0x4e903).
    CHECK(lib.record(0).width == 74);
    CHECK(lib.record(1).width == 74);
    CHECK(lib.record(1).left == -36 && lib.record(1).top == -18);
}

// P2 — the hover well indices: game.pal 242 = (12,32,48) navy, 150 =
// (16,69,77) teal (the measured inactive/hover well colours), and the
// constants the paint site uses are those indices.
TEST(tab_hover_well_indices_match_game_pal_t631shipbuild2r2) {
    REQUIRE_DATA();
    const std::string pal = readRepo("extracted/ascend01/data/game.pal");
    CHECK(pal.size() == 768);
    if (pal.size() != 768) return;
    auto rgb = [&](int i) {
        return std::array<int, 3>{
            (uint8_t(pal[i * 3]) << 2) | (uint8_t(pal[i * 3]) >> 4),
            (uint8_t(pal[i * 3 + 1]) << 2) | (uint8_t(pal[i * 3 + 1]) >> 4),
            (uint8_t(pal[i * 3 + 2]) << 2) | (uint8_t(pal[i * 3 + 2]) >> 4)};
    };
    const auto navy = rgb(au::kTabWellIdx);
    const auto teal = rgb(au::kTabWellHoverIdx);
    CHECK(navy[0] == 12 && navy[1] == 32 && navy[2] == 48);
    CHECK(teal[0] == 16 && teal[1] == 69 && teal[2] == 77);
}

// P3 — WIRING: the design-tab paint leg blits record t+2, swaps the well
// under the mouse (blitShapePalSwap with the two well constants), and draws
// NO selection rectangle on the faces (F4: reopen_game shows the selected
// tab cold-plain).
TEST(tab_paint_wiring_hover_swap_no_selection_box_t631shipbuild2r2) {
    REQUIRE_DATA();
    const std::string ui = readRepo("rewrite/src/ui/ui.cpp");
    const size_t leg = ui.find("const int faceRec = t + 2;");
    CHECK(leg != std::string::npos);
    if (leg == std::string::npos) return;
    const std::string seg = ui.substr(leg, 1200);
    CHECK(seg.find("blitShapePalSwap(ren, shipdesLib, faceRec") !=
          std::string::npos);
    CHECK(seg.find("kTabWellIdx, kTabWellHoverIdx") != std::string::npos);
    CHECK(seg.find("blitShape(ren, shipdesLib, faceRec") != std::string::npos);
    // the removed selection box must stay removed from this leg
    CHECK(seg.find("selection box") == std::string::npos);
    CHECK(seg.find("designTabMsg)\n                        SDL_RenderDrawRect") ==
          std::string::npos);
}
