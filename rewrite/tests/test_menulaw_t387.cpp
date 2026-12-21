// SPDX-License-Identifier: GPL-3.0-or-later

// t387 menu-law pins: NEWGAMEWND geometry + hit-map (windows.txt L575-673
// verbatim) and the LOAD slot-list law over REAL files built in a temp dir
// (torn-tolerance law t366/t369; u32@0 game-day law, Observer::rawDay).
// Synthetic points + temp files — headless-safe by construction.
#include "ui/menulaw.h"

#include <filesystem>
#include <fstream>

#include "harness.h"

namespace {
namespace au = ascend::ui;
namespace fs = std::filesystem;
using au::Pt;

// Write a raw .SAV whose u32@0 == day (the game-day law).
void makeSav(const fs::path& p, uint32_t day) {
    uint8_t h[4] = {uint8_t(day), uint8_t(day >> 8), uint8_t(day >> 16),
                    uint8_t(day >> 24)};
    std::ofstream f(p, std::ios::binary);
    f.write(reinterpret_cast<char*>(h), 4);
    // Body bytes so the file is not header-only (slot files are MBs; the
    // listing law reads only the header).
    f << std::string(64, 'x');
}
}  // namespace

TEST(menulaw_newgame_geometry_windows_txt) {
    // Verbatim windows.txt values. If this fails, someone typed a number.
    CHECK(au::kNewgameWnd.x0 == 334);
    CHECK(au::kNewgameWnd.y0 == 12);
    CHECK(au::kNewgameWnd.x1 == 488);
    CHECK(au::kNewgameWnd.y1 == 364);
    CHECK(au::kRaceList.x0 == 502 && au::kRaceList.y0 == 45);
    CHECK(au::kRaceList.x1 == 632 && au::kRaceList.y1 == 372);
    CHECK(au::kNewgameControlCount == 3);

    struct Exp { const char* n; int x0, y0, x1, y1, msg; } exp[3] = {
        {"GALAXY_MORE", 7, 381, 122, 472, 501},
        {"PLAYERS_MORE", 131, 381, 246, 472, 503},
        {"DIFFICULTYMORE", 255, 381, 370, 472, 505},
    };
    for (int i = 0; i < 3; i++) {
        const au::NewgameControl& c = au::kNewgameControls[i];
        CHECK(std::string(c.name) == exp[i].n);
        CHECK(c.rect.x0 == exp[i].x0 && c.rect.y0 == exp[i].y0);
        CHECK(c.rect.x1 == exp[i].x1 && c.rect.y1 == exp[i].y1);
        CHECK(c.message == exp[i].msg);
    }
    // Bottom-row law [verified]: equal widths, 9-px gutters, disjoint.
    for (int i = 0; i < 3; i++) {
        CHECK(au::kNewgameControls[i].rect.x1 - au::kNewgameControls[i].rect.x0 == 115);
        CHECK(au::kNewgameControls[i].rect.y1 - au::kNewgameControls[i].rect.y0 == 91);
        if (i) CHECK(au::kNewgameControls[i].rect.x0 -
                         au::kNewgameControls[i - 1].rect.x1 == 9);
    }
    // Player^Color neighbour (PARENT NONE, msg 0 — not a control): the row
    // ends before its x0=379 with the same 9-px gutter.
    CHECK(au::kNewgameControls[2].rect.x1 + 9 == 379);
}

TEST(menulaw_newgame_hitmap) {
    using au::newgameControlAt;
    CHECK(newgameControlAt({7, 381}) == 0);      // top-left corner inclusive
    CHECK(newgameControlAt({122, 472}) == 0);    // bottom-right inclusive
    CHECK(newgameControlAt({131, 381}) == 1);
    CHECK(newgameControlAt({255, 420}) == 2);
    CHECK(newgameControlAt({126, 400}) == -1);   // gutter: dead space
    CHECK(newgameControlAt({379, 381}) == -1);   // Player^Color is not ours
    CHECK(newgameControlAt({400, 200}) == -1);   // inside NEWGAMEWND, no control
    CHECK(newgameControlAt({0, 0}) == -1);
    // No clamp law: an off-by-one past each edge misses.
    CHECK(newgameControlAt({6, 381}) == -1);
    CHECK(newgameControlAt({123, 472}) == -1);
}

TEST(menulaw_load_list_real_files) {
    namespace fs = std::filesystem;
    const fs::path dir = fs::temp_directory_path() / "t387_saves";
    std::error_code ec;
    fs::remove_all(dir, ec);
    fs::create_directories(dir);
    makeSav(dir / "42.sav", 1086);
    makeSav(dir / "7.sav", 300);
    makeSav(dir / "41.SAV", 44);            // uppercase extension too
    { std::ofstream f(dir / "43.sav"); f << "ab"; }  // 2 bytes: TORN
    { std::ofstream f(dir / "notes.txt"); f << "ignore me"; }  // not a slot

    const auto slots = au::listSaveSlots(dir.string());
    CHECK(slots.size() == 4);  // name-ascending: 41.SAV 42.sav 43.sav 7.sav
    if (slots.size() == 4) {
        CHECK(slots[0].name == "41.SAV" && slots[0].day == 44 && !slots[0].torn);
        CHECK(slots[1].name == "42.sav" && slots[1].day == 1086);
        CHECK(slots[2].name == "43.sav" && slots[2].torn);   // listed + marked
        CHECK(slots[3].name == "7.sav" && slots[3].day == 300);
    }
    fs::remove_all(dir, ec);
}

TEST(menulaw_load_list_missing_dir_is_honest_zero) {
    const auto slots = au::listSaveSlots("/nonexistent/t387/nowhere");
    CHECK(slots.empty());
}

TEST(menulaw_load_row_geometry_and_refusal) {
    // tP9-SAVETITLE MEASURED ROW LAW (docs/re/_wip_tP9SAVETITLE.md W5/W7,
    // numpy over the banked vendor save-screen shots; the +40 capture
    // letterbox t426 named for the map refcaps applies — law is stated in
    // screen coords): pitch 86 from LOADLIST.y0=46, row band 68, gutter 18.
    // (Supersedes the [inferred] RACE-census pitch 39 this test used to pin.)
    CHECK(au::kLoadRowH == 68 && au::kLoadRowPitch == 86);
    CHECK(au::kLoadRowCap == 5);  // five rows visible in the vendor shot
    CHECK(au::loadRowAt({100, 46}, 3) == 0);       // first row top edge
    CHECK(au::loadRowAt({100, 113}, 3) == 0);      // row 0 bottom (46+67)
    CHECK(au::loadRowAt({100, 114}, 3) == -1);     // gutter starts
    CHECK(au::loadRowAt({100, 131}, 3) == -1);     // gutter ends (46+85)
    CHECK(au::loadRowAt({100, 132}, 3) == 1);      // row 1 top (46+86)
    CHECK(au::loadRowAt({100, 218}, 3) == 2);      // row 2 top (46+172)
    CHECK(au::loadRowAt({100, 285}, 3) == 2);      // row 2 bottom (rel 239)
    CHECK(au::loadRowAt({100, 305}, 5) == 3);      // row 3 top (46+258)
    CHECK(au::loadRowAt({100, 392}, 5) == 4);      // row 4 top (46+344)
    CHECK(au::loadRowAt({100, 305}, 3) == -1);     // row 3 past a 3-slot list
    CHECK(au::loadRowAt({100, 470}, 5) == -1);     // rel 424 -> idx 4, past band
    CHECK(au::loadRowAt({100, 46 + 5 * 86}, 8) == -1);  // past the 5th pitch step
    CHECK(au::loadRowAt({100, 45}, 3) == -1);      // above LOADLIST
    CHECK(au::loadRowAt({6, 100}, 3) == -1);       // left of LOADLIST (x0=7)
    CHECK(au::loadRowAt({633, 100}, 3) == -1);     // right of LOADLIST (x1=632)
    CHECK(au::loadRowAt({100, 50}, 0) == -1);      // empty list: no rows
    CHECK(au::loadRowAt({100, 500}, 3) == -1);     // below last row / frame

    // Refusal-not-clamp law.
    std::vector<au::SaveSlot> slots(2);
    slots[0].name = "a.sav";
    slots[1].name = "b.sav";
    slots[1].torn = true;
    std::string why;
    CHECK(au::loadPickAccepts(slots, 0, &why) == true);
    CHECK(au::loadPickAccepts(slots, 1, &why) == false);  // torn
    CHECK(why.find("torn") != std::string::npos);
    CHECK(au::loadPickAccepts(slots, 2, &why) == false);  // past end: no clamp
    CHECK(au::loadPickAccepts(slots, -1, &why) == false);
}

// tNG-F2 SCROLL-ARROW GLYPH LAW pins (D20 F3). Values are the refcap
// measured grid (docs/re/_wip_tNGF.md F3; scripts/tNGF_arrow_map.py):
// cell x616..631, UP rows y47..63, DOWN rows y356..372, six exact families.
TEST(menulaw_arrow_glyph_law) {
    using au::arrowGlyphColourAt;
    using au::arrowGlyphCovers;
    // Coverage: exactly the measured 16x17 cells, nothing else.
    CHECK(arrowGlyphCovers(true, 616, 47) && arrowGlyphCovers(true, 631, 63));
    CHECK(!arrowGlyphCovers(true, 615, 47) && !arrowGlyphCovers(true, 632, 47));
    CHECK(!arrowGlyphCovers(true, 616, 46) && !arrowGlyphCovers(true, 616, 64));
    CHECK(arrowGlyphCovers(false, 616, 356) && arrowGlyphCovers(false, 631, 372));
    CHECK(!arrowGlyphCovers(false, 616, 355) && !arrowGlyphCovers(false, 616, 373));
    // UP: frame row y48 dark slate; top rim y49 cyan; base y62 full cyan run;
    // triangle apex column x623..624 rows y51..58 carry the bright families.
    CHECK(arrowGlyphColourAt(true, 617, 48).r == 34 &&
          arrowGlyphColourAt(true, 617, 48).g == 60 &&
          arrowGlyphColourAt(true, 617, 48).b == 74);
    CHECK(arrowGlyphColourAt(true, 617, 49).r == 190 &&
          arrowGlyphColourAt(true, 617, 49).b == 255);   // highlight corner
    CHECK(arrowGlyphColourAt(true, 618, 62).r == 123 &&
          arrowGlyphColourAt(true, 618, 62).g == 171 &&
          arrowGlyphColourAt(true, 618, 62).b == 177);   // base run cyan
    CHECK(arrowGlyphColourAt(true, 622, 59).r == 168 &&
          arrowGlyphColourAt(true, 622, 59).b == 229);   // base-body bright
    // Navy well inside the frame (recessed, not a filled box colour).
    CHECK(arrowGlyphColourAt(true, 618, 51).r == 12 &&
          arrowGlyphColourAt(true, 618, 51).g == 32 &&
          arrowGlyphColourAt(true, 618, 51).b == 48);
    // DOWN: mirror-ish top rim mid slate + white row y360.
    CHECK(arrowGlyphColourAt(false, 617, 357).r == 79 &&
          arrowGlyphColourAt(false, 617, 357).b == 126);
    CHECK(arrowGlyphColourAt(false, 621, 360).r == 190 &&
          arrowGlyphColourAt(false, 621, 360).b == 255);
    // The D20 defect colour (blue box 26,87,146) must be ABSENT everywhere
    // in both cells.
    for (int pass = 0; pass < 2; pass++) {
        const bool up = pass == 0;
        for (int y = up ? 47 : 356; y <= (up ? 63 : 372); y++)
            for (int x = 616; x <= 631; x++) {
                const ascend::ui::RGB c = arrowGlyphColourAt(up, x, y);
                const bool isBlueBox = c.r == 26 && c.g == 87 && c.b == 146;
                CHECK(!isBlueBox);
            }
    }
}
