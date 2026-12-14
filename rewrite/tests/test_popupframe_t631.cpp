// SPDX-License-Identifier: GPL-3.0-or-later

// t631-POPUPFRAME — the three frameless popups now paint the vendor frame
// (user note Planet-6/General-1, witness t631-ship-project-selection-
// rewrite-vs-original.png). Law docs/re/_wip_t631POPUPFRAME.md:
//  (a) GENERIC DIALOG (notice EVENTWIN + ability ABILITYWIN): paint slot
//      0x34a04 (EVENTWIN slot 0x2b3b4 = bare jmp 0x34a04; ABILITYWIN slot
//      0x37cf8 begins `call 0x34a04`) — FILL the window rect with palette
//      0xf2 (0x34a13 push 0xf2 / call 0x5e940), THEN blit the frame: gate
//      word[win+0x18] != -1, lib = slot-table word[0x6fd44+2*lo] (identity
//      for lo=37: 0x6fd44+74 == 0x6fd8e == 37 == 'data\help.shp', live-RAM
//      re-verified 2026-12-14 in playcap saves 41/55.sav), record =
//      hiword[win+0x1c] = 0 (composer 0x341c8), blit AT THE RECT ORIGIN
//      0x34a24..0x34a5b. The composer 0x34148 (opener 0x33f40 at 0x33fa1)
//      writes [win+0x18]=word[ds:0x6fd8e], [win+0x1e]=0 BEFORE the rect.
//      help.shp rec0 = 335x255 == kHelpDialogWin (80,120..415,375) minus one
//      (tPF-2d D8 parity; tEVENTBTN W10 pixel witness frame lines
//      80.5/408.5 x 120.5/369.5 == this blit's edges).
//  (b) TYPE-10 LISTBOX (PLANLIST project popup): paint slot 0x32950 (class
//      table imm 0x5c70, live-read from the PLANLIST save record +0xa7 =
//      guest 0x247c70 in 41/55.sav) draws NO shape: fill byte[win+0xc5]
//      then FOUR RECT EDGE LINES byte[win+0xc4] via the clipped line fn
//      0x5bf71 (calls 0x3299a/0x329b5/0x329d2/0x329ef). Witness (left half,
//      scale 1.284375): LIGHT line (116,102,88) ON the rect edge at guest
//      120/520 x 120/420 EXACTLY (the windows.txt PLANLIST rect verbatim)
//      and a DARK shadow line (67,58,49) one px OUTSIDE on all four sides.
//      The line colour byte byte[win+0xc4]=0x31 measures (36,56,60) in
//      game.pal but the witness reads tan — palette-bank residue, NAMED in
//      W9; the witness colours are the ported truth.
#include "harness.h"

#include <fstream>
#include <sstream>
#include <string>

#include "ui/layout.h"
#include "ui/planetview.h"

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

TEST(popupFrame_noticeDialog_blitsHelpFrameAtRuntimeRect_t631) {
    const std::string ui = stripComments(slurp("rewrite/src/ui/ui.cpp"));
    // The notice block: fill palette 0xf2 (12,32,48) THEN the help.shp k0
    // blit at the RUNTIME rect origin (kHelpDialogWin), inside the
    // noticeUp paint block.
    const size_t notice = ui.find("const Rect nw = kHelpDialogWin;");
    CHECK(notice != std::string::npos);
    const size_t blit = ui.find("blitShape(ren, indPopupFrameLib, 0, nw.x0, nw.y0)", notice);
    CHECK(blit != std::string::npos);
    if (notice == std::string::npos || blit == std::string::npos) return;
    const std::string block = ui.substr(notice, blit - notice);
    CHECK(block.find("12, 32, 48, 255") != std::string::npos);  // 0xf2 fill
    // fill BEFORE the frame blit (vendor order 0x34a13 fill then 0x34a56 blit)
    CHECK(block.find("SDL_RenderFillRect") != std::string::npos);
}

TEST(popupFrame_abilityModal_blitsHelpFrame_t631) {
    const std::string ui = stripComments(slurp("rewrite/src/ui/ui.cpp"));
    const size_t abl = ui.find("abilityResult ? panelForIndex(abilityResultPanels, ai)");
    CHECK(abl != std::string::npos);
    const size_t blit = ui.find(
        "blitShape(ren, indPopupFrameLib, 0, kAbilityWin.x0,", abl);
    CHECK(blit != std::string::npos);
    if (abl == std::string::npos || blit == std::string::npos) return;
    const std::string block = ui.substr(abl, blit - abl);
    CHECK(block.find("12, 32, 48, 255") != std::string::npos);
}

TEST(popupFrame_projectList_twoToneBevelAtVendorRect_t631) {
    // PLANLIST rect is the windows.txt verbatim 120,120..520,420 (kProjectListRect).
    CHECK(ascend::ui::kProjectListRect.x0 == 120);
    CHECK(ascend::ui::kProjectListRect.y0 == 120);
    CHECK(ascend::ui::kProjectListRect.x1 == 520);
    CHECK(ascend::ui::kProjectListRect.y1 == 420);
    const std::string ui = stripComments(slurp("rewrite/src/ui/ui.cpp"));
    // The projectOpen block draws the two-tone bevel: shadow line one px
    // OUTSIDE the rect (67,58,49), light line ON the rect (116,102,88),
    // in that order (shadow rect drawn first, edge rect over it).
    const size_t po = ui.find("if (projectOpen) {");
    CHECK(po != std::string::npos);
    if (po == std::string::npos) return;
    const size_t shadow = ui.find("67, 58, 49, 255", po);
    const size_t edge = ui.find("116, 102, 88, 255", po);
    CHECK(shadow != std::string::npos && edge != std::string::npos);
    if (shadow == std::string::npos || edge == std::string::npos) return;
    CHECK(shadow < edge);
    // The shadow rect is the rect grown by 1 on every side.
    const std::string srect = ui.substr(shadow, edge - shadow);
    CHECK(srect.find("lr.x0 - 1") != std::string::npos);
    CHECK(srect.find("lr.y0 - 1") != std::string::npos);
    CHECK(srect.find("lr.x1 - lr.x0 + 3") != std::string::npos);
    CHECK(srect.find("lr.y1 - lr.y0 + 3") != std::string::npos);
    // The old plain stroke color 150,130,110 is GONE from this block.
    CHECK(ui.substr(po, shadow - po).find("150, 130, 110, 255") ==
          std::string::npos);
}
