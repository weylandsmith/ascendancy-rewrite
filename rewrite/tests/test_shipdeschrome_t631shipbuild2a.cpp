// SPDX-License-Identifier: GPL-3.0-or-later
// t631-SHIPBUILD2-A (D44 shipbuilder "still just mostly wrong", sub-task A) —
// THE EMPTY-CELL DIAMOND AND THE STATE-8 CHROME BACKDROP.
// docs/re/_wip_t631SHIPBUILD2.md F1..F4.
//
// F1/F2 (witness + decode): the user's t631 comparison screenshot
// (scratchpad/t631-shipbuilder-screen-rewrite-vs-original.png, right half =
// the original, calibration 821 img px / 640 guest px fixed by the
// SHIPDESSCREEN manifest rect) shows the hull grid's EMPTY cells as HOLLOW
// DIAMONDS at exactly the tSHIPYARD-3 cell centres (403,166) (367,292)
// (439,436) (151,400) (43,454) — fill RGB(12,32,48), edge RGB(68,108,160),
// 74x37 guest px, +-2 px, negative controls (an invalid-cell point and a
// between-cells point) at ZERO fill px. The sprite is 8shipdes.shp rec0,
// blitted by paint leg D (0x4e903) at the cell centre through the 0x5caac
// anchor. tSHIPYARD-4c F8-D's "empty cells are PURE BLACK" reading came from
// a 17x17 patch AT THE CENTRE — blind to an outline 36 px off-centre — and
// is REFUTED. The port's OWN bbox-diff law decodes rec0 to 74x37 at bbox
// (-36,-18): the "loader-synthesised header, unported" seam was a misread.
//
// F3: 8shipdes.TMP rec0 is the state-8 full-screen CHROME (N=1, dims
// 639x479 = 640x480 content by the slot-N bbox law; loader.md:87 lists it,
// datafiles.md:67 names referrer 0x5a305). Its long frame lines (rows
// 0..3/106..110/473..478, cols 0..3/480/636..638) match the user's original
// screenshot within +-2 img px at 1.283 scale, 5/5 lines, while the port
// previously drew a vector rect stand-in.
#include "formats/shp.h"
#include "harness.h"

#include <fstream>
#include <string>
#include <vector>

namespace {
namespace af = ascend::formats;

std::string slurp(const std::string& p) {
    std::ifstream f(p, std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(f)),
                       std::istreambuf_iterator<char>());
}
}  // namespace

// P1 — 8shipdes.shp rec0 decodes through the port's bbox-diff law as the
// 74x37 diamond at bbox (-36,-18): the dims the F2 witness measures, from
// the file, with NO special-casing. A loader that kept treating k0 dims as
// garbage (the pre-F2 reading) fails this.
TEST(shipdes_rec0_is_the_74x37_empty_cell_diamond_t631shipbuild2a) {
    REQUIRE_DATA();
    const std::string path =
        std::string(ASCENDANCY_SOURCE_DIR) +
        "/extracted/ascend01/data/8shipdes.shp";
    af::ShapeLibrary lib;
    std::string err;
    CHECK(lib.load(path, &err));
    CHECK(lib.count() == 9);  // t391 census: 9 records
    const auto& r0 = lib.record(0);
    CHECK(r0.width == 74);    // the witness diamond width (F2)
    CHECK(r0.height == 37);   // the witness diamond height
    CHECK(r0.left == -36);    // centred-on-anchor bbox, same quad as rec1
    CHECK(r0.top == -18);
    // The record DECODES (walk completes inside the file): the 37x18 read
    // walks short (324 non-zero px, span unconsumed), the 74x37 walk is the
    // one that completes — the walkRows law, not a guess.
    std::vector<uint8_t> px;
    bool swapped = false;
    CHECK(lib.decode(0, px, &swapped));
    CHECK(!swapped);
    CHECK(px.size() == size_t(74) * 37);
    int nonzero = 0;
    for (uint8_t v : px)
        if (v) ++nonzero;
    CHECK(nonzero == 1370);  // the outline pixels (measured decode census)
    // A DIAMOND TILE: interior palette index 242 == game.pal RGB(12,32,48)
    // — EXACTLY the fill colour measured in the user's screenshot — edge
    // index 107 == RGB(68,108,160) — EXACTLY the measured edge colour. The
    // t253 "pure black" reading was index 242 (nearly black at that
    // palette) plus a 17x17 patch blind to the outline 36 px off-centre.
    CHECK(px[0] == 0);                                 // corner transparent
    CHECK(px[size_t(18) * 74 + 0] == 107);             // left corner = edge
    CHECK(px[size_t(18) * 74 + 37] == 242);            // interior = fill
}

// P2 — 8shipdes.tmp loads as the state-8 chrome: N=1, rec0 content 640x480
// by the slot-N bbox law (dims words 639x479, bbox quad (0,0,639,479)).
// Refusal of this file is what kept the design screen frame-less.
TEST(shipdes_tmp_is_the_fullscreen_state8_chrome_t631shipbuild2a) {
    REQUIRE_DATA();
    const std::string path =
        std::string(ASCENDANCY_SOURCE_DIR) +
        "/extracted/ascend01/data/8shipdes.tmp";
    af::ShapeLibrary lib;
    std::string err;
    CHECK(lib.load(path, &err));
    CHECK(lib.count() == 1);
    const auto& r0 = lib.record(0);
    CHECK(r0.width == 640);
    CHECK(r0.height == 480);
    CHECK(r0.left == 0);
    CHECK(r0.top == 0);
    std::vector<uint8_t> px;
    CHECK(lib.decode(0, px));
    CHECK(px.size() == size_t(640) * 480);
    // The chrome is SPARSE frame art, not a filled screen: the F3 census
    // measured 275480 of 307200 px at palette index 0, so a filled or
    // shifted decode fails this shape check.
    int zero = 0;
    for (uint8_t v : px)
        if (v == 0) ++zero;
    CHECK(zero == 275480);
}

// P3 — THE PORT WIRES BOTH (source pin): the design screen blits the .tmp
// backdrop (the vector rect survives only as the refusal fallback), and the
// Empty hull-cell leg blits shipdesLib record 0 instead of drawing nothing.
TEST(shipdesign_paints_the_backdrop_and_the_empty_cell_diamond_t631shipbuild2a) {
    const std::string ui = slurp(std::string(ASCENDANCY_SOURCE_DIR) +
                                 "/rewrite/src/ui/ui.cpp");
    CHECK(ui.find("8shipdes.tmp") != std::string::npos);
    CHECK(ui.find("blitShape(ren, shipdesTmpLib, 0, 0, 0)") !=
          std::string::npos);
    // The Empty leg blits rec 0 (the diamond) — the old "break; // witness:
    // empty cells are black" must be GONE.
    const size_t leg = ui.find("case ascend::ui::HullCellSprite::Empty:");
    CHECK(leg != std::string::npos);
    const size_t seg_end = ui.find("++cell;", leg);
    CHECK(seg_end != std::string::npos);
    const std::string seg = ui.substr(leg, seg_end - leg);
    CHECK(seg.find("shipdesLib.record(0)") != std::string::npos);
    CHECK(seg.find("blitShape(ren, shipdesLib, 0,") != std::string::npos);
    CHECK(ui.find("witness: empty cells are black") == std::string::npos);
}
