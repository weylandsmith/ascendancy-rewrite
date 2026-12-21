// SPDX-License-Identifier: GPL-3.0-or-later

// tP9-POPUPCHROME — the notice popup's button wells draw the way the vendor
// paints them: NO well chrome at all, and a pure-white label at band-top + 8
// (user note playtest-9: "the notice popup's button wells draw as single-pixel
// outlines and its text is not vertically centred").
// Law docs/re/_wip_tP9POPUPCHROME.md:
//  (a) THE VENDOR WELL IS FLAT. The EVENTWIN paint slot 0x2b3b4 is `jmp
//      0x34a04` (tEVENTBTN W2); the TYPE-0 class paint slot 0x30fb4 fills the
//      button rect with palette 0xf2 — the SAME colour as the dialog face
//      (0x34a13 fills the window rect 0xf2; 0x31053 fills the button rect
//      0xf2), so the well is invisible against the face — and the four bevel
//      lines at 0x310d0..0x31175 run ONLY when dword[win+0x5f] == -1 (gate
//      0x310c6). The window field-init 0x30bc0 writes dword[+0x5f]=0 and a
//      resyncing whole-code-segment write census finds the SOLE -1 writer at
//      0x558c3 — the dynamic 0x557xx bottom-right text-width button family
//      (alloc 0x78b4c 0xab bytes, name from string id 0x1e), NOT the
//      windows.txt EVENTBUTTON0/1. Pixel witness
//      work/r1/t298-run2-swallowed-popup/_raw_11_popup.png (scale 1.0, guest
//      = img-(80,100), palette game.pal x4): the whole button band guest
//      y337..367 x88..406 is uniformly 0xf2=(12,32,48) — rows 337/367 are
//      319/319 pure 0xf2, edge columns 88/89/246/247/248/405/406 over rows
//      337..367 are 31/31 pure 0xf2. The old port fill (8,32,49) + outline
//      (150,130,110) was invented chrome with no vendor support.
//  (b) LABEL PEN AND POSITION. 0x31096..0x310be calls the text fn 0x2fb38
//      with the button's OWN rect (copied to 0x7d3a2 at 0x31066..0x31070),
//      colour-int -1 -> default pen 0xf3 (0x2fb8f), flags bit0|bit1 (field
//      init 0x30bae/0x30bb4 leave +0x59/+0x5b = -1; 0x3107a..0x31094), bit0
//      = centre-X on the rect extent (0x2fc71..0x2fc8d — tEVENTBTN W7
//      witness label ink centres 167.0/327.0 vs predicted 167.75/327.25).
//      Pen 0xf3 = game.pal (63,63,63) x4 = (255,255,255) = the measured label
//      ink EXACTLY (kText 235,235,235 is NOT this site's pen). Witness label
//      ink rows 345..354 vs band top 337 -> ink top = band y0 + 8 (the
//      0x2fb38 vertical-leg selection for flags=3 is the named residue W5a;
//      the witness is the arbiter for presentation).
#include "harness.h"

#include <fstream>
#include <sstream>
#include <string>

#include "ui/layout.h"

namespace {
std::string slurp(const std::string& rel) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/" + rel);
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}
std::string stripComments(const std::string& s) {
    std::string out;
    std::istringstream f(s);
    std::string line;
    while (std::getline(f, line)) {
        const size_t c = line.find("//");
        if (c != std::string::npos) line.resize(c);
        out += line;
        out += '\n';
    }
    return out;
}
}  // namespace

TEST(noticeChrome_vendorDrawsNoWellBevel_tP9Popupchrome) {
    // (a) The notice-button paint block must contain NO well fill and NO
    // outline: the vendor well is fill 0xf2 == the dialog face (already
    // painted), and the bevel lines are gated OFF for windows.txt buttons
    // (gate 0x310c6 on dword[win+0x5f], sole -1 writer 0x558c3 is the
    // dynamic-button family). The removed invented chrome was
    // SDL_SetRenderDrawColor(ren, 8, 32, 49, 255) + RenderFillRect +
    // SDL_SetRenderDrawColor(ren, 150, 130, 110, 255) + RenderDrawRect.
    const std::string ui = stripComments(slurp("rewrite/src/ui/ui.cpp"));
    const size_t at = ui.find("noticeButtons(noticeQueue.front().topic)) {");
    CHECK(at != std::string::npos);
    if (at == std::string::npos) return;
    const size_t end = ui.find("SDL_RenderPresent", at);
    CHECK(end != std::string::npos);
    if (end == std::string::npos) return;
    const std::string blk = ui.substr(at, end - at);
    CHECK(blk.find("8, 32, 49") == std::string::npos);
    CHECK(blk.find("150, 130, 110") == std::string::npos);
    CHECK(blk.find("RenderFillRect") == std::string::npos);
    CHECK(blk.find("RenderDrawRect") == std::string::npos);
}

TEST(noticeChrome_labelWhiteAtBandTopPlus8_tP9Popupchrome) {
    // (b) label drawn with the pen-0xf3 white (255,255,255) at br.y0 + 8
    // (witness ink rows 345..354, band top 337), x centred per flags bit0.
    const std::string ui = stripComments(slurp("rewrite/src/ui/ui.cpp"));
    const size_t at = ui.find("noticeButtons(noticeQueue.front().topic)) {");
    CHECK(at != std::string::npos);
    if (at == std::string::npos) return;
    const size_t end = ui.find("SDL_RenderPresent", at);
    CHECK(end != std::string::npos);
    if (end == std::string::npos) return;
    const std::string blk = ui.substr(at, end - at);
    CHECK(blk.find("255, 255, 255") != std::string::npos);
    CHECK(blk.find("br.y0 + 8") != std::string::npos);
    CHECK(blk.find("kText") == std::string::npos);
    // x-centring law unchanged (0x2fc71 centre-on-rect-extent, tEVENTBTN W7).
    CHECK(blk.find("br.x1 - br.x0 + 1 - w) / 2") != std::string::npos);
}

TEST(noticeChrome_bandGeometryStillTheVendorBand_tP9Popupchrome) {
    // The well rects themselves stay the tEVENTBTN band columns (runtime rect
    // 80,120-415,375; band x 88..407, y 337..367): the geometry the witness
    // confirmed to <1 px is NOT touched by this task.
    using namespace ascend::ui;
    const auto b = noticeButtons(1);  // two-button event
    CHECK(b.size() == size_t(2));
    if (b.size() != 2) return;
    CHECK(b[0].first.x0 == 88);
    CHECK(b[0].first.y0 == 337);
    CHECK(b[0].first.x1 == 247);
    CHECK(b[1].first.x1 == 407);
    CHECK(b[1].first.y1 == 367);
}
