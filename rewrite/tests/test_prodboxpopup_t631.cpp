// SPDX-License-Identifier: GPL-3.0-or-later

// t631-PRODBOXPOPUP — the planet production-box popup (user report Planet-1:
// "the OK button is missing, and clicking that empty space, while it does
// correctly close the popup, selects something on the planet screen under the
// popup. The popop is also not centered on the screen as it should be, but
// appears to be drawn relative to the production box that was clicked.").
//
// LAW docs/re/_wip_t631PRODBOXPOPUP.md (W1..W9). The three defects and the
// cited vendor law behind each fix:
//
//  (a) MISSING OK. The msg-1 button leg 0x3d397 branches on the stored
//      indicator key `mov esi,[0x74528]; cmp esi,3; jne 0x3d6c1`. EVERY key
//      other than 3 — i.e. every indicator panel PLRES 0 / PLIND 1 / PLPRO 2 /
//      PLPOP 4 — takes 0x3d6c1, which builds EXACTLY ONE button with no
//      predicate guarding it: rect x 160..479 y 337..367 (rec+4=0xa0, +8=0x151,
//      +0xc=0x1df, +0x10=0x16f at 0x3d6c9/0x3d6d0/0x3d6da/0x3d6e4), label
//      getter(30) "OK" (0x3d6eb call 0x21a20), send-id 51 (0x3d71a). The port
//      drew no button for indicator popups at all.
//
//  (b) CLICK SELECTS THROUGH. While the popup is up the window flags
//      [win+0x35]/[win+0x39] are -1 (msg 1 sets them 0x3d3a1/0x3d3a7; msg 2
//      clears them 0x3d75e/0x3d765) and the popup window's mouse arms return
//      -1 (consumed) instead of chaining to the generic handler 0x336b4:
//      msg 4/5 -> 0x3d7e0 repaint + `eax=-1` at 0x3d800; msg 6/7 -> 0x3d7b5
//      repaint + `eax=-1` at 0x3d7d5. The parent PLANETALLOC's own click arm
//      0x3af0c tests the same flags (0x3af0f/0x3af1c/0x3af40) and, when set,
//      posts the msg-2 teardown and jumps to the shared tail 0x3b36a — a HOVER
//      refresh — never reaching the cell-select leg at 0x3af60. So a click
//      while a popup is up closes it and selects NOTHING.
//
//  (c) NOT CENTRED. The popup's rect comes from the record of the window that
//      PAINTS it, and that window is PLSQUARE, not the clicked panel: the
//      builder's prologue 0x3db7c reads [win+8]/[win+0xc] at 0x3dbe5/0x3dbf9/
//      0x3dc0a/0x3dc24 and it is a PAINT SLOT (class descriptor file 0x88a00:
//      ctor 0x3d25c, msg 0x3d2fc, paint 0x3db7c — same slot layout as
//      ABILITYWIN at 0x88934), reached because PLANETALLOC forwards the
//      panel's SENDMESSAGE 50 to PLSQUARE's window index (0x3b6a4
//      edx=[PLSQUARE+0x41]) and then posts msg 1 (0x3b6d3) to repaint it.
//      PLSQUARE is windows.txt:1519 X0 152 Y0 120 X1 487 Y1 375, so the popup
//      frame is 152..487 x 120..375 — fixed, and within ~6 px of screen centre
//      on 640x480. Ref caps agree: the popup frame border rows span x
//      152..487-488 (scratchpad/original-planet-screen-*.png rows y 133/334/
//      371 at 512x398 -> 640x480).
#include "harness.h"

#include <fstream>
#include <sstream>
#include <string>

#include "ui/indpopups.h"
#include "ui/layout.h"
#include "ui/planetwin.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
const std::string kRepo = ASCENDANCY_SOURCE_DIR;
std::string slurp(const std::string& rel) {
    std::ifstream f(kRepo + "/" + rel);
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}
// Drop // comments so a commented-out statement cannot false-satisfy a scan.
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

// (c) THE POPUP RECT IS PLSQUARE'S, NOT THE CLICKED PANEL'S.
TEST(prodboxpopup_rectIsPlSquareForEveryPanel_t631) {
    // The vendor computes the rect from the record of the window that PAINTS
    // (0x3dbe5 [win+8]+0xa / 0x3dbf9 [win+0xc]+0xa / 0x3dc10 [win+8]+0x145 /
    // 0x3dc2a [win+0xc]+0xcf), and that window is PLSQUARE for every indicator
    // panel: PLANETALLOC forwards the panel's SENDMESSAGE 50 to PLSQUARE's
    // window index (0x3b6a4 edx=[PLSQUARE+0x41]) and posts msg 1 (0x3b6d3) to
    // repaint it. So the popup must sit at ONE place however the panel was
    // clicked — the defect was the port passing the CLICKED PANEL's rect,
    // which put PLRES's popup at 17,17 and PLPOP's at 365,17.
    const ascend::ui::Rect sq = ascend::ui::kPlSquareRect;
    CHECK(sq.x0 == 152 && sq.y0 == 120 && sq.x1 == 487 && sq.y1 == 375);
    const auto r = ascend::ui::indicatorPopupRect(sq);
    CHECK(r.x0 == 162 && r.y0 == 130);
    CHECK(r.x1 == 152 + 0x145 && r.y1 == 120 + 0xcf);  // 477, 327
    // The frame derived from it is PLSQUARE's own rect == the help.shp k0
    // extents (tPF5A P4), which is what the ref caps measure (frame border
    // rows spanning x 152..487-488 in scratchpad/original-planet-screen-*.png).
    const auto fr = ascend::ui::indicatorPopupFrameRect(r);
    CHECK(fr.x0 == 152 && fr.y0 == 120 && fr.x1 == 487 && fr.y1 == 375);
    // And the WIRING: the indicator arm must pass kPlSquareRect, never the
    // clicked panel's rect. A panel-rect call there is the defect.
    const std::string ui = stripComments(slurp("rewrite/src/ui/ui.cpp"));
    const size_t arm = ui.find("planetPopup = popupLinesFor(");
    CHECK(arm != std::string::npos);
    if (arm == std::string::npos) return;
    const std::string win = ui.substr(arm, 400);
    CHECK(win.find("indicatorPopupRect(kPlSquareRect)") != std::string::npos);
    CHECK(win.find("indicatorPopupRect(\n kPlanetPanels") == std::string::npos);
    CHECK(win.find("indicatorPopupRect(kPlanetPanels") == std::string::npos);
}

// (a) EVERY INDICATOR POPUP CARRIES EXACTLY ONE "OK".
TEST(prodboxpopup_indicatorPopupHasOneOkButton_t631) {
    const std::string ui = stripComments(slurp("rewrite/src/ui/ui.cpp"));
    // The indicator (msg-50 panel) arm must arm the button array with the
    // single send-id 51 and mark the popup as carrying buttons — the vendor's
    // key != 3 leg 0x3d6c1 builds one button unconditionally, so the old
    // "no buttons here" is refuted.
    const size_t arm = ui.find("planetPopup = popupLinesFor(");
    CHECK(arm != std::string::npos);
    if (arm == std::string::npos) return;
    const std::string win = ui.substr(arm, 1200);
    CHECK(win.find("planetPopupIds = {ascend::ui::kPbCancel}") !=
          std::string::npos);
    CHECK(win.find("planetPopupOpen = true") != std::string::npos);
    // The single-button label really is "OK": getter(30) via the n==1 special
    // path 0x3d684, and the one-button rect is the vendor's full band
    // 160..479 x 337..367 (0x3d6c9 / 0x3d6d0 / 0x3d6da / 0x3d6e4).
    CHECK(std::string(ascend::ui::popupButtonText({ascend::ui::kPbCancel},
                                                  0)) == "OK");
    const auto r = ascend::ui::popupButtonRects(1);
    CHECK(r.size() == 1u);
    if (!r.empty()) {
        CHECK(r[0].x0 == 160 && r[0].y0 == 337);
        CHECK(r[0].x1 == 479 && r[0].y1 == 367);
    }
}

// (b) AN OPEN POPUP CONSUMES THE CLICK: a click while a popup is up must be
// handled by the modality arm, never fall through to the tile-select arm.
TEST(prodboxpopup_openPopupConsumesClick_t631) {
    const std::string ui = stripComments(slurp("rewrite/src/ui/ui.cpp"));
    const size_t modal = ui.find("screen == kScreenPlanet && "
                                 "planetPopupOpen &&");
    CHECK(modal != std::string::npos);
    if (modal == std::string::npos) return;
    // The arm must branch on the popup FRAME (inside -> consume, outside ->
    // teardown) rather than only on the button band, or a click on the empty
    // part of the frame falls through to the tile under it — the reported bug.
    const std::string win = ui.substr(modal, 3000);
    CHECK(win.find("indicatorPopupFrameRect(planetPopupRect)") !=
          std::string::npos);
    CHECK(win.find("inRect(popupFrame, p)") != std::string::npos);
    // It must precede the tile-select arm in the click chain, so a click
    // inside the popup can never reach it. (Match CODE, not comments — this
    // file strips comments before scanning.) The tile-select arm is the
    // `planetPick < 0 && !inRect(kPlanetPanels[4].rect, p)` chain.
    const size_t tile = ui.find("planetPick < 0");
    CHECK(tile != std::string::npos && tile > modal);
}

// The outside-frame teardown must not select: it clears popup state only
// (0x3af0c -> msg 2 teardown -> tail 0x3b36a re-dispatches a HOVER and never
// reaches the cell-select leg at 0x3af60).
TEST(prodboxpopup_teardownSelectsNothing_t631) {
    const std::string ui = stripComments(slurp("rewrite/src/ui/ui.cpp"));
    const size_t modal = ui.find("screen == kScreenPlanet && "
                                 "planetPopupOpen &&");
    CHECK(modal != std::string::npos);
    if (modal == std::string::npos) return;
    const size_t teardown = ui.find("ui planet popup dismissed ", modal);
    CHECK(teardown != std::string::npos);
    if (teardown == std::string::npos) return;
    const std::string body = ui.substr(modal, teardown - modal);
    CHECK(body.find("planetCell =") == std::string::npos);
    CHECK(body.find("planetPick =") == std::string::npos);
}
