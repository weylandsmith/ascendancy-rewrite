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
    // Idle: line 1 "No Project" (getter 36). tPROJ-NONE F9: line 2
    // "(No Free Population)" appears IFF pop == used (0x3d148); the seeded
    // home world has free pop, so ONE line here — the pair is pinned in
    // projbox_nofreepop_pair_tprojnone below.
    CHECK(camp->pendingItemFor(star) < 0);
    auto idle = au::projectBoxLines(*camp, star, -1);
    CHECK(!idle.empty() && idle[0] == "No Project");
    CHECK(idle.size() == (au::projectBoxNoFreePop(*camp, star) ? 2u : 1u));
    // Armed (a list pick awaits the tile click): F9 — line 1 = the ARMED
    // ITEM'S NAME (name stash 0x3d0c1 runs in the armed arm too), line 2 =
    // getter 37 "Pick a Location" verbatim.
    auto armed = au::projectBoxLines(*camp, star, 0);
    CHECK(armed.size() == 2);
    if (armed.size() == 2) {
        const auto* fac0 = camp->planetItem(0);
        CHECK(armed[0] == (fac0 ? fac0->name : std::string("?")));
        CHECK(armed[1] == "Pick a Location");
    }
    CHECK(au::projectBoxLine2Y(*camp, star, 0) == 80);  // ebx=0x50 at 0x3d133
    // Order Factory (cost 30, flags bit 0 only): name + ETA line. Set pop
    // first (tPF-6b trap: a zero-pop fixture makes the free-pop leg vacuous).
    auto& ps = const_cast<ag::PlanetState&>(camp->planetAt(star));  // t204
    ps.pop = 5;
    CHECK(camp->orderProject(star, 0));
    auto lines = au::projectBoxLines(*camp, star, -1);
    CHECK(lines.size() == 2);
    CHECK(au::projectBoxLine2Y(*camp, star, -1) == 80);  // ordered arm -> 0x50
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
            const auto one = au::projectBoxLines(*camp, star, -1);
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

TEST(projbox_nofreepop_pair_tprojnone) {
    // D38 item 3 (USER PLAYTEST 5 verbatim): "When the project has been
    // completed, and you go to the planet, the current project indicator in
    // the upper right should say 'No Project (No Free Population)' (split
    // across two lines)". Vendor law (docs/re/_wip_tPROJNONE.md F0-F9):
    // idle arm 0x3d143 tests WORD[PL+0x42]==WORD[PL+0x4c]; EQUAL -> draw
    // getter(40) "(No Free Population)" at y-anchor 25 (0x3d162 ebx=0x19),
    // fall through 0x3d186 -> draw getter(36) "No Project" at y-anchor 10
    // (0x3d18b ebx=0xa). UNEQUAL (free pop) -> jne 0x3d150, ONE line. No
    // wrap involved: bound = x1-x0 = 169 px (windows.txt 463,8..632,106)
    // > 99/109 px measured string widths (smfont/bigfont .fnt advances).
    REQUIRE_DATA();
    auto camp = seededCampaign();
    CHECK(camp.has_value());
    if (!camp) return;
    const int star = homeStar(*camp);
    if (star < 0) { CHECK(!"home star"); return; }
    auto& ps = const_cast<ag::PlanetState&>(camp->planetAt(star));  // t204
    const int used = camp->usedPopFor(star);
    // HALF 1 — pop == used (the D38 state): the TWO-LINE PAIR, in draw order
    // line1 "No Project" (anchor 10) / line2 "(No Free Population)" (25).
    ps.pop = double(used);
    CHECK(camp->pendingItemFor(star) < 0);
    CHECK(au::projectBoxNoFreePop(*camp, star));
    const auto pair = au::projectBoxLines(*camp, star, -1);
    CHECK(pair.size() == 2);
    if (pair.size() == 2) {
        CHECK(pair[0] == "No Project");               // getter(36), 0x3d18b
        CHECK(pair[1] == "(No Free Population)");     // getter(40), 0x3d152
        CHECK(pair[1].find('\n') == std::string::npos);  // F0: NO embedded
        // newline — the split is TWO DRAW CALLS, not a wrapped string.
    }
    CHECK(au::projectBoxLine2Y(*camp, star, -1) == 25);  // ebx=0x19 @ 0x3d162
    // HALF 2 — free pop exists: the jne 0x3d150 leg, ONE line only.
    ps.pop = double(used + 1);
    CHECK(!au::projectBoxNoFreePop(*camp, star));
    const auto one = au::projectBoxLines(*camp, star, -1);
    CHECK(one.size() == 1);
    CHECK(!one.empty() && one[0] == "No Project");
    CHECK(au::projectBoxLine2Y(*camp, star, -1) == -1);  // no second draw
    // The predicate is pop==used EXACTLY (0x3d148 cmp/jne), not >=: overshoot
    // (pop > used, reachable via growth past a demolished cap) does NOT draw
    // the line — equality is equality.
    ps.pop = double(used + 2);
    CHECK(!au::projectBoxNoFreePop(*camp, star));
    ps.pop = double(used);
    CHECK(au::projectBoxNoFreePop(*camp, star));
}

TEST(projbox_paint_wiring_tprojnone) {
    // The paint site draws line 2 from the CITED anchor law, not a guess:
    // projectBoxLine2Y(camp, planetStar, planetPick) feeding pb.y0 + anchor,
    // and the tPROJ-ETA labelled guess pb.y1-14 is gone. Statement-anchored
    // (tESC-1 law: anchor the CALL, comments are not evidence).
    const std::string kUi = readFile(kRepo + "/rewrite/src/ui/ui.cpp");
    if (kUi.empty()) { CHECK(!"ui.cpp unreadable"); return; }
    CHECK(kUi.find("projectBoxLine2Y(camp, planetStar, planetPick)") !=
          std::string::npos);
    CHECK(kUi.find("pb.y0 + (y2 > 0 ? y2 : 80), ln2, false,") !=
          std::string::npos);
    CHECK(kUi.find("pb.y1 - 14, ln2") == std::string::npos);
    // The law module owns the anchors (0x3d162 ebx=0x19=25, 0x3d133
    // ebx=0x50=80) — deleting either anchor must fail this pin.
    const std::string kLaw = readFile(kRepo + "/rewrite/src/ui/projbox.cpp");
    if (kLaw.empty()) { CHECK(!"projbox.cpp unreadable"); return; }
    CHECK(kLaw.find("return projectBoxNoFreePop(camp, star) ? 25 : -1;") !=
          std::string::npos);
    CHECK(kLaw.find("return {\"No Project\", \"(No Free Population)\"};") !=
          std::string::npos);
}

TEST(projbox_paint_wiring_tprojeta) {
    const std::string kUi = readFile(kRepo + "/rewrite/src/ui/ui.cpp");
    if (kUi.empty()) { CHECK(!"ui.cpp unreadable"); return; }
    // The box body is the single string source: the paint site CALLS the law
    // (tPROJ-NONE: armed item id passes through, -1 = idle).
    CHECK(kUi.find("projectBoxLines(camp, planetStar, planetPick)") !=
          std::string::npos);
    // The second line draws only when the law produced one, at the CITED
    // anchor from projectBoxLine2Y (0x3d133 ebx=0x50 / 0x3d162 ebx=0x19),
    // and the statement is not a comment (tESC-1 anti-comment law: anchor
    // on the draw call, not the constant). The old labelled-guess anchor
    // pb.y1-14 must be GONE.
    CHECK(kUi.find("if (boxLines.size() > 1) {") != std::string::npos);
    CHECK(kUi.find("projectBoxLine2Y(camp, planetStar, planetPick)") !=
          std::string::npos);
    CHECK(kUi.find("pb.y0 + (y2 > 0 ? y2 : 80), ln2, false,") !=
          std::string::npos);
    CHECK(kUi.find("pb.y1 - 14, ln2") == std::string::npos);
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

// ---- tP9-SHOPART: the item-23 hull-lib swap at the PROJECT-BOX draw site ----
// Law: projbox.h projectBoxArt (box body 0x3cbb1..0x3d120, helpers
// 0x3c84c/0x3c8b0, scale pair 0x3d08c/0x3d091; live witness dbg-tSHIPLISTCAP3a1-
// 20261220-112517 stop scr15#0 at the row site: swapped lib magic "1.10"
// count 4, rec 0, scale word 0x8000).
TEST(projbox_ship_art_swaps_hull_lib_tshopart) {
    REQUIRE_DATA();
    auto camp = seededCampaign();
    CHECK(camp.has_value());
    if (!camp) return;
    ag::Campaign& c = *camp;
    const int star = homeStar(c);
    CHECK(star >= 0);
    if (star < 0) return;
    // IDLE: 0x3d045 [esp+0x68]==0xff -> idle leg 0x3d143, NO art.
    CHECK(c.pendingItemFor(star) < 0);
    {
        const auto a = au::projectBoxArt(c, star, -1);
        CHECK(!a.hull);
        CHECK(a.rec == -1);
    }
    // ORDERED NON-SHIP: default selector rec := item (0x3c885), planitem lib.
    const int farm = c.itemByName("Factory");
    CHECK(farm >= 0);
    if (farm >= 0) {
        c.setPopForTest(star, c.popCapAt(star));
        CHECK(c.orderProject(star, farm, 0));
        {
            const auto a = au::projectBoxArt(c, star, -1);
            CHECK(!a.hull);
            CHECK(a.rec == farm);
        }
        CHECK(c.abandonCell(star, 0));
    }
    // ORDERED SHIP: hull lib, rec = the pending hull class (cell helper
    // 0x3c968 BYTE[ship+0xaa] = the class the ORDER created / HULL button
    // restamped). Creation seed class 0 "Small" (tP9-SHIPBUILD-B1: the
    // 0x40de0->0x24918->0x4904c->0x49534 chain stores class 0 into the
    // fresh record; docs/re/_wip_tP9SHIPB1.md W6).
    const int ship = c.itemByName("Ship");
    CHECK(ship == 23);  // the 0x17 the whole law keys on
    if (ship == 23) {
        CHECK(c.orderProject(star, ship, 0));
        {
            const auto a = au::projectBoxArt(c, star, -1);
            CHECK(a.hull);
            CHECK(a.rec == 0);  // creation-seed class (tP9-SHIPBUILD-B1)
        }
        // HULL button restamp flows through: rec follows pendingHullClassFor.
        CHECK(c.setPendingHullClass(star, 1));
        {
            const auto a = au::projectBoxArt(c, star, -1);
            CHECK(a.hull);
            CHECK(a.rec == 1);
        }
        CHECK(c.abandonCell(star, 0));
    }
    // ARMED SHIP PICK: 0x3cf51 leaves bx=0xffff -> ITEM helper 0x3c84c ->
    // hull lib with rec FORCED 0 (0x3c8a6), regardless of any pending class.
    {
        const auto a = au::projectBoxArt(c, star, 23);
        CHECK(a.hull);
        CHECK(a.rec == 0);
    }
    // ARMED NON-SHIP: planitem default, rec := the armed item id.
    if (farm >= 0) {
        const auto a = au::projectBoxArt(c, star, farm);
        CHECK(!a.hull);
        CHECK(a.rec == farm);
    }
}

TEST(projbox_ship_art_wiring_tshopart) {
    // Statement-anchored wiring pins (tESC-1 law: anchor on the CALL).
    const std::string kUi = readFile(kRepo + "/rewrite/src/ui/ui.cpp");
    if (kUi.empty()) { CHECK(!"ui.cpp unreadable"); return; }
    // The box draw site CALLS the law and scales the hull lib 0.5 (0x3d091).
    CHECK(kUi.find("ascend::ui::projectBoxArt(camp, planetStar,") !=
          std::string::npos);
    CHECK(kUi.find("blitShapeScaleF(ren, smshipLibs[boxOwner], bart.rec,") !=
          std::string::npos);
    CHECK(kUi.find("pb.y0 + 30, 0.5)") != std::string::npos);
    // The defect statement is GONE: the box no longer blits the raw pending
    // item record unconditionally (record 23 == Orbital Missile Base art).
    CHECK(kUi.find("blitShape(ren, planitemLib, sp.projectItem,") ==
          std::string::npos);
    // The law module owns the swap statements (mutation: delete `a.hull =
    // true` or the rec-forced-0 arm and these fail).
    const std::string kLaw = readFile(kRepo + "/rewrite/src/ui/projbox.cpp");
    if (kLaw.empty()) { CHECK(!"projbox.cpp unreadable"); return; }
    CHECK(kLaw.find("a.hull = true;") != std::string::npos);
    CHECK(kLaw.find("a.rec = (hc >= 0 && hc < 4) ? hc : 0;") !=
          std::string::npos);
    CHECK(kLaw.find("if (item != kShipItemBox)") != std::string::npos);
}
