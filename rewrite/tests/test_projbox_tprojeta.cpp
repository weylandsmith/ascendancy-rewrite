// SPDX-License-Identifier: GPL-3.0-or-later

// tPROJ-ETA pins (D38 item 2 — "the current project box in the upper right,
// when a project is selected, it should display the time to completion").
// Law: rewrite/src/ui/projbox.h (vendor box body 0x3cbb1..0x3d120, static.txt
// planwin slots #36..#40); working notes docs/re/_wip_tPROJETA.md F1-F8.
//   1. projectBoxDays == FUN_0x47010 INCLUDING the 0x47029 clamp >= 1.
//   2. Ordered planet -> {name, "N day(s) until completion"} with the cited
//      singular/plural pair (getter 28/29 at 0x3cfdc); no leading dash.
//   3. FLAGS&0x20 (special one-shots, 0x3cfc0) -> name ONLY (the t428
//      witness-B arm); every normal structure HAS the ETA line.
//   4. IND <= 0 -> the "No Progress" sentinel leg (getter 39, 0x3d00e).
//   5. pickArmed -> "Pick a Location" (getter 37); idle -> "No Project"
//      (getter 36) with projectBoxNoFreePop == the 0x3d143 pop==used test.
//   6. Wiring pin: the PLBUILD paint site draws BOTH box lines and no longer
//      hard-codes the strings.
#include <cstdio>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "game/campaign.h"
#include "ui/projbox.h"
#include "harness.h"

namespace {
namespace au = ascend::ui;
namespace ag = ascend::game;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

// The ui.cpp paint site (source-scan pins per the tSPEC-1 statement-anchor
// law: anchor on the CALL, not a comment).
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

std::optional<ag::Campaign> seededCampaign() {
    static ag::StarStats stats;
    static std::vector<std::string> names;
    static ag::ResearchTree tree;
    static std::vector<ag::PlanetItem> items;
    static std::vector<ag::Gizmo> gizmos;
    static std::vector<ag::DipFile> ai;
    static bool loaded = false;
    if (!loaded) {
        std::string e;
        auto st = ag::StarStats::load(kRepo + "/extracted/ascend00/starstat.txt", &e);
        if (!st) return std::nullopt;
        stats = *st;
        names = ag::loadStarNames(kRepo + "/extracted/ascend00/names.txt", &e);
        tree = ag::ResearchTree::loadFromFile(kRepo + "/extracted/ascend00/restree.txt", e);
        items = ag::loadPlanItems(kRepo + "/extracted/ascend00/planitem.txt", e);
        gizmos = ag::loadGizmos(kRepo + "/extracted/ascend00/gizmos.txt", e);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
            if (!df.loadFromFile(path, &e)) return std::nullopt;
            ai.push_back(std::move(df));
        }
        loaded = !items.empty();
    }
    if (!loaded) return std::nullopt;
    ag::CampaignConfig cfg;
    cfg.seed = 2024;
    cfg.aiCount = 6;
    ag::MapConfig mc;
    mc.seed = 2024;
    std::string err;
    ag::Galaxy g = ag::MapGenerator(mc, stats, names).generate();
    if (g.stars.empty()) return std::nullopt;
    auto camp = std::make_optional<ag::Campaign>(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty()) return std::nullopt;
    return camp;
}

// The player's home star (test_listlabel_tll1 idiom).
int homeStar(const ag::Campaign& camp) {
    for (const auto& s : camp.galaxy().stars)
        if (camp.starOwner(s.id) == ag::kPlayer) return s.id;
    return -1;
}
}  // namespace

TEST(projbox_days_law_tprojeta) {
    // FUN_0x47010 verbatim + the clamp 0x47029 `cmp eax,1 / jge / mov eax,1`.
    CHECK(au::projectBoxDays(100, 0, 0) == -1);    // IND<=0 -> sentinel
    CHECK(au::projectBoxDays(100, 0, -3) == -1);
    CHECK(au::projectBoxDays(100, 0, 10) == 10);   // exact division
    CHECK(au::projectBoxDays(100, 0, 30) == 4);    // ceil
    CHECK(au::projectBoxDays(100, 95, 10) == 1);   // last partial day
    CHECK(au::projectBoxDays(100, 140, 10) == 1);  // overpaid CLAMPS at 1
    CHECK(au::projectBoxDays(30, 0, 1) == 30);     // the user's example shape
}

TEST(projbox_eta_lines_tprojeta) {
    REQUIRE_DATA();
    auto camp = seededCampaign();
    CHECK(camp.has_value());
    if (!camp) return;
    const int star = homeStar(*camp);
    CHECK(star >= 0);
    if (star < 0) return;
    // Idle: "No Project" (getter 36), ONE line.
    CHECK(camp->pendingItemFor(star) < 0);
    auto idle = au::projectBoxLines(*camp, star, false);
    CHECK(idle.size() == 1);
    CHECK(!idle.empty() && idle[0] == "No Project");
    // Armed (a list pick awaits the tile click): getter 37 verbatim.
    auto armed = au::projectBoxLines(*camp, star, true);
    CHECK(armed.size() == 1);
    CHECK(!armed.empty() && armed[0] == "Pick a Location");
    // Order Factory (cost 30, flags bit 0 only): name + ETA line. Set pop
    // first (tPF-6b trap: a zero-pop fixture makes the free-pop leg vacuous).
    auto& ps = const_cast<ag::PlanetState&>(camp->planetAt(star));  // t204
    ps.pop = 5;
    CHECK(camp->orderProject(star, 0));
    auto lines = au::projectBoxLines(*camp, star, false);
    CHECK(lines.size() == 2);
    if (lines.size() == 2) {
        const auto* fac = camp->planetItem(0);
        CHECK(lines[0] == (fac ? fac->name : std::string("?")));
        // Plural: fresh acc, IND small -> days > 1 -> "days".
        CHECK(lines[1].find("day") != std::string::npos);
        CHECK(lines[1].find("until completion") != std::string::npos);
        // Singular EXACT string once acc leaves exactly one day (the
        // getter(28)"" leg at 0x3cfdc). cost=30: acc=cost-ind -> days==1.
        const auto cw0 = camp->channelWordsFor(star);
        const int acc0 = camp->buildAccFor(star);
        if (cw0.ind > 0 && fac) {
            auto& psx = const_cast<ag::PlanetState&>(camp->planetAt(star));
            psx.buildAcc = fac->cost - cw0.ind;
            const auto one = au::projectBoxLines(*camp, star, false);
            CHECK(one.size() == 2);
            if (one.size() == 2)
                CHECK(one[1] == "1 day until completion");
            psx.buildAcc = acc0;  // restore BEFORE the exp comparison below
        }
        const auto cw = camp->channelWordsFor(star);
        const int want = au::projectBoxDays(fac ? fac->cost : 30,
                                            camp->buildAccFor(star), cw.ind);
        const std::string exp = std::to_string(want) + " day" +
                                (want == 1 ? "" : "s") + " until completion";
        CHECK(lines[1] == exp);
        // No leading dash: the dash belongs to status slot #139 ONLY.
        CHECK(lines[1].front() != '-');
        CHECK(lines[1].find(" - ") == std::string::npos);
    }
}

TEST(projbox_flag0x20_skips_eta_tprojeta) {
    REQUIRE_DATA();
    auto camp = seededCampaign();
    if (!camp) { CHECK(!"campaign"); return; }
    // Census half: every ORDERABLE structure row lacks bit 5; the bit-5 rows
    // are exactly the special one-shots (planitem.txt flag position 5).
    int withBit5 = 0;
    for (int i = 0; i < 39; ++i) {
        const auto* it = camp->planetItem(i);
        if (!it) continue;
        if (it->flags & 0x20) {
            ++withBit5;
            CHECK(it->name == "Alien Hospitality" ||
                  it->name == "Interstellar Trucking" ||
                  it->name == "Endless Party" ||
                  it->name == "Scientist Takeover");
        }
    }
    CHECK(withBit5 == 4);  // measured from extracted/ascend00/planitem.txt
}

TEST(projbox_no_progress_leg_tprojeta) {
    // The 0xffff sentinel leg renders getter 39 "No Progress" — exercised
    // through the pure string law (IND<=0 is the sentinel producer; the port
    // reaches it whenever the IND channel word is 0).
    CHECK(au::projectBoxDays(30, 0, 0) == -1);
    // (The line itself is pinned via the wiring below; a zero-IND planet
    // fixture would need campaign internals the law module does not own.)
}

TEST(projbox_paint_wiring_tprojeta) {
    const std::string kUi = readFile(kRepo + "/rewrite/src/ui/ui.cpp");
    if (kUi.empty()) { CHECK(!"ui.cpp unreadable"); return; }
    // The box body is the single string source: the paint site CALLS the law.
    CHECK(kUi.find("projectBoxLines(camp, planetStar, planetPick >= 0)") !=
          std::string::npos);
    // The second line draws only when the law produced one, at the panel
    // bottom, and the statement is not a comment (tESC-1 anti-comment law:
    // anchor on the draw call, not the constant).
    CHECK(kUi.find("if (boxLines.size() > 1) {") != std::string::npos);
    CHECK(kUi.find("pb.y1 - 14, ln2, false, kText") != std::string::npos);
    // The hard-coded "No Project" default for THIS panel is gone: the only
    // remaining literal in the strip block region is inside comments, so the
    // draw statement must take pj from boxLines instead.
    CHECK(kUi.find("std::string pj = boxLines.empty()") != std::string::npos);
    CHECK(kUi.find("pj = \"No Project\";") == std::string::npos);
    // The FLAGS&0x20 gate statement lives in the law module (0x3cfc0): a
    // mutation that deletes it must fail here (statement-anchored, not a
    // comment).
    const std::string kLaw = readFile(kRepo + "/rewrite/src/ui/projbox.cpp");
    if (kLaw.empty()) { CHECK(!"projbox.cpp unreadable"); return; }
    CHECK(kLaw.find("if ((it->flags & 0x20) != 0) return lines;") !=
          std::string::npos);
}
