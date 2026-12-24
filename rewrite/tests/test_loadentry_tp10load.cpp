// SPDX-License-Identifier: GPL-3.0-or-later
// tP10-LOAD (user ruling 2026-12-24, playtest-10 General-2): "When I load a
// save, it should go to the galaxy screen. In this build, it drops back to
// the title screen, and I can't actually access the saved game. When I click
// return to current game in the title screen, it returns to a different game
// that's at day 0 [with] no species selected."
//
// Two defects, two pin families (law doc docs/re/_wip_tP10LOAD.md):
//   F1 the title Load pick was a NAMED SEAM that never imported (title.cpp
//      returned to Title after printing the pick). Fixed: the pick names the
//      slot (loadPathOut) and main() restores it. PINS: source wiring.
//   F2 cold-title RESUME entered the PRE-BUILT default campaign (seed 1,
//      species -1) instead of the player's game. Fixed: RESUME prefers the
//      NEWEST LOADABLE port save. PIN: newestLoadableSave semantics.
//   F3 (the load machinery itself): loadCampaignSaveWithTablesFor must
//      reconstruct the dip set the save was written with from the save's own
//      cfg peek — otherwise the dip-fingerprint guard (camsave.h) refuses
//      every real save and F1's fix could never load anything.
#include "game/campaign.h"
#include "game/camsave.h"
#include "ui/menulaw.h"
#include "harness.h"

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace ag = ascend::game;
namespace au = ascend::ui;
namespace fs = std::filesystem;

const fs::path kRepo = ASCENDANCY_SOURCE_DIR;

// Source-text pin helpers (same shape as test_savetitle_tp9savetitle.cpp):
// stripComments first so a commented-out statement can never satisfy a
// substring scan (tPF-10 law).
std::string slurp(const std::string& rel) {
    std::ifstream f(kRepo / rel);  // path append (NOT kRepo / "/" / rel: an
                                   // absolute "/" resets the path — the bug
                                   // this comment exists to prevent)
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

// The table set EXACTLY the way main.cpp's buildCampaign assembles it: the
// dip files in speciesRosterDraw(seed, aiCount+1, playerSpecies) order
// (tSYSSCR-21 roster law). This is the set loadCampaignSaveWithTablesFor
// must reproduce from the save's peek for the fingerprint guard to pass —
// pin P3 fails if either side's order drifts.
struct RosterTables {
    ag::ResearchTree tree;
    std::vector<ag::PlanetItem> items;
    std::vector<ag::Gizmo> gizmos;
    std::vector<ag::DipFile> ai;
};

RosterTables& tables() {
    static RosterTables t = [] {
        RosterTables x;
        std::string err;
        x.tree = ag::ResearchTree::loadFromFile(
            (kRepo / "extracted/ascend00/restree.txt").string(), err);
        x.items = ag::loadPlanItems(
            (kRepo / "extracted/ascend00/planitem.txt").string(), err);
        if (x.items.size() != 39) std::abort();
        x.gizmos = ag::loadGizmos(
            (kRepo / "extracted/ascend00/gizmos.txt").string(), err);
        if (x.gizmos.size() != 76) std::abort();
        return x;
    }();
    return t;
}

// A campaign whose dip set is the roster-order set for ITS seed/species —
// i.e. exactly what a real buildCampaign would have written.
ag::Campaign makeSavedCampaign(unsigned seed, int playerSpecies,
                               std::vector<ag::DipFile>* dipOut) {
    const auto roster = ag::speciesRosterDraw(seed, 7, playerSpecies);
    std::vector<ag::DipFile> ai;
    for (int ri = 1; ri < int(roster.size()); ++ri) {
        ag::DipFile df;
        char path[256];
        std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                      ASCENDANCY_SOURCE_DIR, roster[size_t(ri)]);
        std::string err;
        if (!df.loadFromFile(path, &err)) std::abort();
        ai.push_back(std::move(df));
    }
    if (dipOut) *dipOut = ai;  // copy BEFORE the moved-into ctor consumes it
    std::string err;
    auto stats = ag::StarStats::load(kRepo / "extracted/ascend00/starstat.txt",
                                     &err);
    if (!stats) std::abort();
    auto names =
        ag::loadStarNames(kRepo / "extracted/ascend00/names.txt", &err);
    if (names.empty()) std::abort();
    ag::CampaignConfig cfg;
    cfg.seed = seed;
    cfg.aiCount = 6;
    cfg.playerSpecies = playerSpecies;
    cfg.freeForAll = true;
    ag::MapConfig mc;
    mc.seed = seed;
    ag::Galaxy g =
        ag::MapGenerator(mc, *stats, names).generate();
    return ag::Campaign(cfg, g, &tables().tree, tables().items,
                        tables().gizmos, std::move(ai), &err);
}

fs::path tmpDir(const char* name) {
    fs::path p = fs::temp_directory_path() / ("tP10LOAD_" + std::string(name));
    std::error_code ec;
    fs::remove_all(p, ec);
    fs::create_directories(p, ec);
    return p;
}

void writeFile(const fs::path& p, const std::string& bytes,
               std::time_t mtime) {
    std::ofstream f(p, std::ios::binary | std::ios::trunc);
    f.write(bytes.data(), std::streamsize(bytes.size()));
    f.close();
    // Backdate so "newest" is deterministic regardless of write order.
    const auto ftime =
        std::filesystem::file_time_type(mtime * std::chrono::seconds(1));
    std::error_code ec;
    fs::last_write_time(p, ftime, ec);
}

}  // namespace

// P1 (F3): the ONE-CALL loader reconstructs the writer's dip set from the
// save's own cfg peek and the round-trip is full-inventory equal. This is
// the load path the title's Load pick now runs; if the peek or the roster
// order drifts, the dip-fingerprint guard refuses and this pin fails.
TEST(load_with_tables_for_roundtrip_tp10load) {
    REQUIRE_DATA();
    ag::Campaign a = makeSavedCampaign(0xC0FFEEu, 19, nullptr);
    for (int i = 0; i < 6; i++) a.advance();
    fs::path dir = tmpDir("p1");
    const fs::path p = dir / "01.sav";
    std::string err;
    CHECK(ag::writeCampaignSave(a, p.string(), &err));
    auto b = ag::loadCampaignSaveWithTablesFor(p.string(),
                                               kRepo.string(), &err);
    CHECK(b != nullptr);
    if (!b) {
        std::printf("  load refused: %s\n", err.c_str());
        fs::remove_all(dir);
        return;
    }
    std::string what;
    const bool eq = ag::campaignStateEqual(a, *b, &what);
    CHECK(eq);
    if (!eq) std::printf("  first differing field: %s\n", what.c_str());
    // The restored game carries the SAVED turn/species/seed, not a fresh
    // scenario's (the user's "different game at day 0, no species").
    CHECK(b->turn() == a.turn());
    CHECK(b->playerSpecies() == 19);
    CHECK(b->galaxy().seed == a.galaxy().seed);
    fs::remove_all(dir);
}

// P2 (F3): the cfg peek reads the save's own config, and a foreign file is
// refused with a NAMED reason (the same guard newestLoadableSave uses to
// decide "loadable").
TEST(peek_save_config_and_foreign_refusal_tp10load) {
    REQUIRE_DATA();
    ag::Campaign a = makeSavedCampaign(0xABCDu, 7, nullptr);
    fs::path dir = tmpDir("p2");
    const fs::path p = dir / "01.sav";
    std::string err;
    CHECK(ag::writeCampaignSave(a, p.string(), &err));
    std::ifstream f(p, std::ios::binary);
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(f)),
                               std::istreambuf_iterator<char>());
    ag::SaveCfgPeek peek;
    CHECK(ag::peekSaveConfig(bytes, &peek, &err));
    CHECK(peek.seed == 0xABCDu);
    CHECK(peek.aiCount == 6);
    CHECK(peek.playerSpecies == 7);
    CHECK(peek.day == uint32_t(a.turn()));
    // A foreign file (vendor ZIP magic, >= 4 bytes so not "torn") refuses by
    // NAME, not by crash.
    const std::string zip = std::string("PK\x03\x04") + std::string(64, '\0');
    ag::SaveCfgPeek junk;
    CHECK(!ag::peekSaveConfig(std::vector<uint8_t>(zip.begin(), zip.end()),
                              &junk, &err));
    CHECK(err.find("magic") != std::string::npos);
    fs::remove_all(dir);
}

// P3 (F2): the RESUME store picks the NEWEST loadable slot and SKIPS
// foreign/torn files — the cold-title "Return to Current Game" must not
// offer the 4-byte autosave stubs the capture ring leaves around, and must
// prefer the player's latest write over an older one.
TEST(newest_loadable_save_picks_newest_skips_foreign_tp10load) {
    REQUIRE_DATA();
    ag::Campaign a = makeSavedCampaign(0x1234u, 2, nullptr);
    fs::path dir = tmpDir("p3");
    std::string err;
    std::vector<uint8_t> bytes = ag::serializeCampaign(a);
    // 01.sav is the OLDER port save; 02.sav the newer one (mtime, not name).
    writeFile(dir / "01.sav", std::string(bytes.begin(), bytes.end()), 1000);
    writeFile(dir / "02.sav", std::string(bytes.begin(), bytes.end()), 2000);
    // Foreign (not CSAV) and NEWER than both — must be skipped, not picked.
    const std::string zip = std::string("PK\x03\x04") + std::string(80, '\0');
    writeFile(dir / "03.sav", zip, 3000);
    // Torn (<4 bytes) and newest — skipped by the t366 torn law.
    writeFile(dir / "04.sav", std::string("\x01\x02", 2), 4000);
    const std::string got = au::newestLoadableSave(dir.string());
    CHECK(got == (dir / "02.sav").string());
    // Only foreign/torn files -> empty (the caller keeps its fallback).
    fs::remove(dir / "01.sav");
    fs::remove(dir / "02.sav");
    CHECK(au::newestLoadableSave(dir.string()).empty());
    // Missing directory -> empty, never a crash.
    CHECK(au::newestLoadableSave((dir.parent_path() /
                                  "tP10LOAD_no_such_dir").string())
              .empty());
    fs::remove_all(dir);
}

// P4 (F1, source pin): the title Load branch must HAND THE PICK TO main()
// and leave for the campaign — the pre-fix code returned to Title after
// printing the pick (the playtest-10 defect). Pin the wiring, not pixels:
// the branch sets loadPathOut and exits Campaign.
TEST(title_load_pick_routes_to_restore_tp10load) {
    const std::string raw = slurp("rewrite/src/ui/title.cpp");
    const std::string src = stripComments(raw);
    const size_t branch = src.find("} else if (st == BootState::Load) {");
    CHECK(branch != std::string::npos);
    if (branch == std::string::npos) return;
    const std::string body = src.substr(branch, 1600);
    CHECK(body.find("*loadPathOut = savesDir") != std::string::npos);
    const size_t pick = body.find("runLoadScreen(ren, txt, dataRoot, slots,");
    const size_t assign = body.find("*loadPathOut = savesDir");
    const size_t leave = body.find("st = BootState::Campaign;");
    CHECK(pick != std::string::npos);
    CHECK(assign != std::string::npos);
    CHECK(leave != std::string::npos);
    if (pick != std::string::npos && assign != std::string::npos &&
        leave != std::string::npos)
        CHECK(pick < assign && assign < leave);
    // The pre-fix dead-end comment ("returns to Title with the pick banked
    // on stdout") must be GONE from the file (checked on the raw text — the
    // phrase only ever lived in a comment).
    CHECK(raw.find("banked on stdout") == std::string::npos);
    // Cold-title RESUME consults the loadable-save store (F2).
    CHECK(src.find("newestLoadableSave(savesDir)") != std::string::npos);
    // main() restores the named slot before entering play (F1/F2).
    const std::string main_src = stripComments(slurp("rewrite/src/main.cpp"));
    CHECK(main_src.find("loadCampaignSaveWithTablesFor(") !=
          std::string::npos);
    // The mid-game Alt-L leg hands the pick out too (ui.cpp).
    const std::string ui = stripComments(slurp("rewrite/src/ui/ui.cpp"));
    CHECK(ui.find("*outLoadPath = savesDir") != std::string::npos);
}
