// SPDX-License-Identifier: GPL-3.0-or-later

// tP9-SAVETITLE (D49, ledger OQ-P9-SAVETITLE, 2026-12-21). Two laws pinned:
//
// (1) THE TITLE-SCREEN SAVE WRITER. The title SAVE screen writes the LIVE
// campaign (the tESC-1 eject keeps it alive in RAM — t285 witness) through
// the SAME writer the in-campaign Alt-S seam uses (game/camsave.h
// writeCampaignSave), and a successful write returns to the campaign
// (help.txt `help savescr`: "Clicking on an entry will save the current game
// in that slot, and take you to the Galactic Display"). A COLD title (no game
// ever entered play) keeps the honest refusal — the vendor's cold-title SAVE
// behaviour was never witnessed, so no state is invented (D46). Source-scan
// pins (the established tESC1/tPF1d pattern): the wiring statements, their
// ORDER, and the anti-comment trap.
//
// (2) THE MEASURED SAVE/LOAD SCREEN CHROME (docs/re/_wip_tP9SAVETITLE.md
// W5/W7, numpy over the banked vendor shots tTITLE-w-20261130-061828/
// 20_save.png + tTITLE-wl-20261130-063600/10_load_t1.png): mode band =
// LOADSCREEN rect solid game.pal 115 (142,0,0) save / 16 (0,85,40) load;
// row law top=LOADLIST.y0, height 68, pitch 86, cap 5; body navy 242. The
// geometry constants live in ui/menulaw.h and are pinned directly; the paint
// wiring is pinned by source scan.
//
// Runtime counterpart: scripts/tP9SAVETITLE_witness.sh (live eject -> title
// SAVE -> file on disk -> resume leg).
#include "harness.h"

#include <fstream>
#include <sstream>
#include <string>

#include "ui/menulaw.h"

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
// Drop // comments (line-wise) so commented-out statements cannot
// false-satisfy a substring scan (tPF-10 law).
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

// P1: the title Save branch WRITES the live campaign through camsave, and a
// successful pick RETURNS TO THE CAMPAIGN (help savescr law).
TEST(title_savescreen_writes_live_campaign_tP9SAVETITLE) {
    const std::string src = stripComments(slurp("rewrite/src/ui/title.cpp"));
    const size_t branch = src.find("} else if (st == BootState::Save) {");
    CHECK(branch != std::string::npos);
    if (branch == std::string::npos) return;
    const std::string body = src.substr(branch, 4000);
    // The writer is the SAME camsave call the in-campaign seam uses.
    CHECK(body.find("ascend::game::writeCampaignSave(*liveCampaign,") !=
          std::string::npos);
    // The pick runs through the same runLoadScreen(saveMode=true) path.
    CHECK(body.find("/*saveMode=*/true, saveWriter") != std::string::npos);
    // Writer gated on a LIVE campaign: a cold title (nullptr) gets no writer
    // and the named refusal path stays (vendortext prints it; the branch
    // keeps the empty saveWriter for that case).
    CHECK(body.find("if (liveCampaign && !savesDir.empty())") !=
          std::string::npos);
    // A successful write returns Campaign (help savescr "take you to the
    // Galactic Display"), and the return sits AFTER the pick.
    const size_t pick = body.find("runLoadScreen(ren, txt, dataRoot, slots,");
    const size_t ret = body.find("st = BootState::Campaign;");
    CHECK(pick != std::string::npos);
    CHECK(ret != std::string::npos);
    if (pick != std::string::npos && ret != std::string::npos)
        CHECK(pick < ret);
    // The live-campaign parameter exists on the signature (ui.h + title.cpp).
    const std::string hdr = slurp("rewrite/src/ui/ui.h");
    CHECK(hdr.find("const ascend::game::Campaign* liveCampaign = nullptr") !=
          std::string::npos);
}

// P2: main.cpp arms the writer ONLY on the eject leg. liveForTitle starts
// null (a cold title can never save), and is set AFTER runCampaignUi returns
// on the eject leg (after `if (!toTitle) break;`) — the same ordering law as
// the tESC1 window handoff. A stale/null handoff can therefore never exist
// before the first game was in play.
TEST(main_arms_live_save_writer_only_on_eject_tP9SAVETITLE) {
    const std::string src = stripComments(slurp("rewrite/src/main.cpp"));
    const size_t init = src.find("ascend::game::Campaign* liveForTitle = nullptr;");
    const size_t call = src.find("const BootState exit = ascend::ui::runTitleScreen(");
    const size_t brk = src.find("if (!toTitle) break;");
    const size_t arm = src.find("liveForTitle = camp.get();");
    CHECK(init != std::string::npos);
    CHECK(call != std::string::npos);
    CHECK(brk != std::string::npos);
    CHECK(arm != std::string::npos);
    if (init == std::string::npos || call == std::string::npos ||
        brk == std::string::npos || arm == std::string::npos)
        return;
    CHECK(init < call);   // cold title: null before the first title visit
    CHECK(brk < arm);     // armed only past the eject-leg break
    // The handoff reaches the runTitleScreen call (the tP10-LOAD out-param
    // &loadReq is now LAST; liveForTitle sits right before it).
    const size_t arg = src.find("handedWindow,\n            liveForTitle,");
    CHECK(arg != std::string::npos);
    if (arg != std::string::npos)
        CHECK(src.find("&loadReq)", arg) != std::string::npos &&
              src.find("&loadReq)", arg) - arg < 80);
}

// P3: the MEASURED chrome geometry (menulaw.h constants are the single source
// of truth for paint AND hit-testing — vendortext.cpp must paint from them,
// never re-hardcode).
TEST(savechrome_measured_geometry_tP9SAVETITLE) {
    namespace au = ascend::ui;
    // Mode band == the windows.txt LOADSCREEN rect, palette 115/16.
    CHECK(au::kLoadBandTop == au::kLoadScreen.y0);
    CHECK(au::kLoadBandBottom == au::kLoadScreen.y1);
    CHECK(au::kLoadBandPalSave == 115);  // rgb(142,0,0) measured 20_save.png
    CHECK(au::kLoadBandPalLoad == 16);   // rgb(0,85,40) measured 10_load_t1.png
    // Row law: top = LOADLIST.Y0, measured pitch/height/cap (W5/W7).
    CHECK(au::kLoadRowTop == au::kLoadList.y0);
    CHECK(au::kLoadRowH == 68);
    CHECK(au::kLoadRowPitch == 86);
    CHECK(au::kLoadRowCap == 5);
    // The paint code reads the constants (no re-hardcoded band rect).
    const std::string vt = stripComments(slurp("rewrite/src/ui/vendortext.cpp"));
    CHECK(vt.find("kLoadBandPalSave") != std::string::npos);
    CHECK(vt.find("kLoadBandPalLoad") != std::string::npos);
    CHECK(vt.find("kLoadBandTop") != std::string::npos);
    CHECK(vt.find("kLoadRowTop + i * kLoadRowPitch") != std::string::npos);
    // The palette band comes from game.pal, not a hardcoded RGB.
    CHECK(vt.find("chromePaletteArgb(kLoadBandPalSave") == std::string::npos ||
          vt.find("palCol(saveMode ? kLoadBandPalSave") != std::string::npos);
    // Cold-title refusal replaced the stale "no live campaign" t382 string.
    CHECK(vt.find("no game in progress to save") != std::string::npos);
    CHECK(vt.find("title screen has no live campaign") == std::string::npos);
}
