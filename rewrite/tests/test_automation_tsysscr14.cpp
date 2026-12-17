// SPDX-License-Identifier: GPL-3.0-or-later
// tSYSSCR-14 — AUTOMATION x3 COST LAW (FUN_000394d8 0x39545..0x39550).
// LAW (docs/re/_wip_tSYSSCR14.md F0-F5, disasm work/r331_disasm.txt):
// the build-cost resolver returns the item-table COST word TRIPLED iff the
// priced item is 35 Automation:
//   0x39545 cmp bl,0x23 / 0x39548 jne / 0x3954a cmp si,WORD[ecx+0x52] /
//   0x3954e jne / 0x39550 imul eax,eax,0x3
// The slot-equality guard is SATISFIED AT EVERY CALL SITE of 0x394d8 (all
// six: 0x390a3 completion gate, 0x39573 days helper, 0x3bf78/0x3c669 paint
// gated on hovered==pending, 0x3dd8b status row, 0x3e08f "No progress" row
// where bl is preset 0xff so the leg cannot fire), so the port applies the
// x3 keyed on the PENDING ITEM ID (game::buildCostWord). Item 23 Ship takes
// the SEPARATE 0x394fd design-cost branch and is NEVER tripled. Automation
// table COST is 1 (planitem.txt row 35) -> the vendor charges 3 IND.
// The completion gate 0x390a3 compares the ACCUMULATOR against the resolver
// RESULT, so the x3 is behavioural (3 turns at IND 1), not display-only.
#include "game/campaign.h"
#include "ui/indpopups.h"
#include "ui/planetview.h"
#include "ui/projbox.h"
#include "ui/statuslist.h"

#include "harness.h"

#include <cstdio>
#include <fstream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace ag = ascend::game;
namespace au = ascend::ui;

inline const std::string& kRepo() {
    static const std::string s = ASCENDANCY_SOURCE_DIR;
    return s;
}

std::optional<ag::Campaign> seededCampaign(int seed) {
    static ag::StarStats stats;
    static std::vector<std::string> names;
    static ag::ResearchTree tree;
    static std::vector<ag::PlanetItem> items;
    static std::vector<ag::Gizmo> gizmos;
    static std::vector<ag::DipFile> ai;
    static bool loaded = false;
    if (!loaded) {
        std::string e;
        auto st = ag::StarStats::load(kRepo() + "/extracted/ascend00/starstat.txt", &e);
        if (!st) return std::nullopt;
        stats = *st;
        names = ag::loadStarNames(kRepo() + "/extracted/ascend00/names.txt", &e);
        tree = ag::ResearchTree::loadFromFile(kRepo() + "/extracted/ascend00/restree.txt", e);
        items = ag::loadPlanItems(kRepo() + "/extracted/ascend00/planitem.txt", e);
        gizmos = ag::loadGizmos(kRepo() + "/extracted/ascend00/gizmos.txt", e);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          kRepo().c_str(), i);
            if (!df.loadFromFile(path, &e)) return std::nullopt;
            ai.push_back(std::move(df));
        }
        loaded = !items.empty();
    }
    if (!loaded) return std::nullopt;
    ag::CampaignConfig cfg;
    cfg.seed = seed;
    cfg.aiCount = 6;
    cfg.freeForAll = true;
    ag::MapConfig mc;
    mc.seed = seed;
    ag::Galaxy g = ag::MapGenerator(mc, stats, names).generate();
    if (g.stars.empty()) return std::nullopt;
    std::string err;
    auto camp = std::make_optional<ag::Campaign>(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty()) return std::nullopt;
    return camp;
}

int playerHome(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return int(s.id);
    return -1;
}
}  // namespace

// P1 — THE LAW FN: item 35 triples; every OTHER item id passes the table
// word through UNCHANGED (the 0x39545 cmp is an equality on 0x23 — Ship 23
// takes the separate 0x17 design branch and is NOT tripled; 36 Terraforming
// and 38 Dig are the other special completion branches and are NOT tripled).
// Mutation anchors: passthrough mutant fails the 35 legs; an "all items x3"
// mutant and an id-swap mutant fail the non-35 legs.
TEST(automation_x3_cost_law_fn_tsysscr14) {
    CHECK(ag::buildCostWord(1, 35) == 3);      // Automation COST 1 -> 3
    CHECK(ag::buildCostWord(50, 35) == 150);   // generic table word triples
    CHECK(ag::buildCostWord(0, 35) == 0);      // 3*0 == 0 (no floor)
    CHECK(ag::buildCostWord(30, 0) == 30);     // Factory
    CHECK(ag::buildCostWord(20, 23) == 20);    // Ship: 0x17 branch, NOT x3
    CHECK(ag::buildCostWord(50, 36) == 50);    // Terraforming
    CHECK(ag::buildCostWord(50, 38) == 50);    // Xeno dig
    CHECK(ag::buildCostWord(1, 34) == 1);      // Scientist Takeover (34 != 35)
    CHECK(ag::buildCostWord(1, -1) == 1);      // no-pending sentinel
}

// P2 — THE COMPLETION GATE IS TRIPLED (0x390a3 cmp ax,[+0x50] against the
// 0x394d8 RESULT): an ordered Automation (table COST 1) must NOT complete
// on the first tick at IND>=1 (acc 1 < 3); it completes once the accumulator
// reaches 3*cost. A non-35 item of table cost 1 would complete on tick 1 —
// the pin is the turn COUNT, so a passthrough mutant (gate back to pend->cost)
// completes on the first advance and fails the armed-after-tick-1 check.
TEST(automation_x3_completion_gate_tsysscr14) {
    REQUIRE_DATA();
    for (int seed : {2024, 11, 7, 3, 99, 5}) {
        auto co = seededCampaign(seed);
        if (!co) continue;
        ag::Campaign& c = *co;
        const int star = playerHome(c);
        if (star < 0) continue;
        if (c.pendingItemFor(star) >= 0) continue;
        const ag::PlanetItem* au35 = c.planetItem(35);
        if (!au35 || au35->cost != 1) continue;  // table row 35 COST==1
        if (!c.orderProject(star, 35)) continue;  // free-pop gate
        const int ind0 = c.channelWordsFor(star).ind;
        if (ind0 < 1 || ind0 > 2) continue;  // acc after 1 tick must stay < 3
        c.advance();
        // After ONE tick acc == IND (1..2) < 3 -> still armed. A
        // passthrough gate (cost 1) completes here -> FAIL.
        CHECK(c.pendingItemFor(star) == 35);
        int turns = 1;
        while (c.pendingItemFor(star) >= 0 && turns < 40) { c.advance(); ++turns; }
        CHECK(c.pendingItemFor(star) < 0);       // it DOES complete
        CHECK(turns >= (3 + ind0 - 1) / ind0);   // ceil(3*cost / IND)
        // The 3x is behaviour, not display: at IND 1 completion is turn 3.
        if (ind0 == 1) CHECK(turns == 3);
        return;
    }
    CHECK(false);  // no fixture seed armed an Automation order
}

// P3 — THE DISPLAY SEAMS READ THE TRIPLED COST. Three readouts price the
// PENDING item through 0x394d8 in the vendor (status row 0x5080d->0x39558,
// KEY-1 popup 0x3dd8b, project box 0x3cfa6->0x39558): while an Automation is
// pending they must show ceil((3*COST - acc)/IND), NOT the table-cost days.
// Expected values use the LITERAL 3*COST (not the fn under test), so any
// dropped per-site wiring fails its own leg.
TEST(automation_x3_display_seams_tsysscr14) {
    REQUIRE_DATA();
    for (int seed : {2024, 11, 7, 3, 99, 5}) {
        auto co = seededCampaign(seed);
        if (!co) continue;
        ag::Campaign& c = *co;
        const int star = playerHome(c);
        if (star < 0) continue;
        if (c.pendingItemFor(star) >= 0) continue;
        const ag::PlanetItem* au35 = c.planetItem(35);
        if (!au35 || au35->cost != 1) continue;
        if (!c.orderProject(star, 35)) continue;
        const int acc = c.buildAccFor(star);
        const int ind = c.channelWordsFor(star).ind;
        if (ind < 1) continue;
        // ceil((3*COST - acc)/IND) computed LITERALLY (not via the fn under
        // test), plus the table-cost expectation for the same acc/ind: the
        // fixture must DISCRIMINATE (x3-days != table-days at this acc).
        const int d1 = (au35->cost - acc - 1) / ind + 1;
        const int want = (3 * au35->cost - acc - 1) / ind + 1;
        const int wantClamped = want < 1 ? 1 : want;
        CHECK((d1 < 1 ? 1 : d1) != wantClamped);  // discriminating fixture
        // SEAM 1: planet-view status line days (vendor 0x5080d FUN_0x39558).
        const auto v = au::planetViewFor(c, star, "Home I");
        CHECK(v.pendingItem == 35);
        CHECK(v.days == want);
        // SEAM 2: the INDUSTRY popup KEY-1 (vendor 0x3dd17 body -> 0x3dd8b).
        const auto lines =
            au::popupLinesFor(c, star, au::PlanetPanel::PlInd, "Home I");
        bool foundDays = false;
        for (const auto& l : lines)
            if (l.text.find(" in " + std::to_string(want) + " day") !=
                std::string::npos)
                foundDays = true;
        CHECK(foundDays);
        // SEAM 3: the project box ordered arm (vendor 0x3cfa6 -> 0x39558).
        const auto box = au::projectBoxLines(c, star, -1);
        bool boxDays = false;
        for (const auto& l : box)
            if (l.find(std::to_string(want) + " day") != std::string::npos)
                boxDays = true;
        CHECK(boxDays);
        return;
    }
    CHECK(false);  // no fixture seed armed an Automation order
}

// P4 — WIRING STATEMENT PINS (source-text): every vendor 0x394d8 call site
// has a port consumer routed through buildCostWord; pure law pins are blind
// to a dropped call site (tPF-7 M4 law).
TEST(automation_x3_wiring_pin_tsysscr14) {
    const std::string R = ASCENDANCY_SOURCE_DIR;
    auto slurp = [&R](const char* p) {
        std::ifstream f(R + p);
        return std::string((std::istreambuf_iterator<char>(f)),
                           std::istreambuf_iterator<char>());
    };
    const std::string camp = slurp("/rewrite/src/game/campaign.cpp");
    // The completion gate routes the gate comparison, not a display copy.
    // tPLN2-6: the gate now calls Campaign::pendingCostFor (fn 0x394d8's
    // COST-OPERAND law: the x3 rides the QUEUE CELL'S item byte 0x394f1/
    // 0x39545, so a popup Automate of a Factory costs 30 not 3; the
    // pending-item-keyed buildCostWord x3 is the MODE-0 shape, where
    // 0x38948 wrote byte1 := 35 at order time — pendingCostFor delegates to
    // it for every non-35 pending item and for the cell-less/empty-cell
    // case). The mutation anchor MOVES with the gate: kill pendingCostFor
    // in the gate and the P2 turn-count leg fails.
    CHECK(camp.find("ps.buildAcc >= pendingCostFor(int(s))") !=
          std::string::npos);
    // The law fn itself: 35 -> x3 (mutation anchor lives in campaign.cpp).
    const size_t fn = camp.find("int buildCostWord(int tableCost, int item)");
    CHECK(fn != std::string::npos);
    if (fn != std::string::npos) {
        const std::string win = camp.substr(fn, 400);
        CHECK(win.find("kAutomationItem ? tableCost * 3 : tableCost") !=
              std::string::npos);
    }
    // pendingCostFor delegates non-35 pendings through buildCostWord and
    // prices mode-2 automates from the CELL'S item (0x394f1 operand).
    // t631-SHIPINPROG-A2 widened the window and ADDED a pin: the Ship leg
    // (0x394fd `cmp bl,0x17` -> 0x4a41c on the bound design record) now
    // precedes the delegation, so the pinned window spans it.
    {
        const size_t pc = camp.find("int Campaign::pendingCostFor(int star) const");
        CHECK(pc != std::string::npos);
        if (pc != std::string::npos) {
            const std::string win = camp.substr(pc, 3200);
            CHECK(win.find("pendingItem == itemId(\"Ship\")") !=
                  std::string::npos);  // 0x394fd Ship leg -> hull table
            CHECK(win.find("buildCostWord") != std::string::npos);
            CHECK(win.find("cellItemAt(star, ps.pendingCell)") !=
                  std::string::npos);
            CHECK(win.find("priced == kAutomationItem ? base * 3 : base") !=
                  std::string::npos);
        }
    }
    // t631-SHIPINPROG-A2: the planet-screen days estimate moved onto the
    // SAME picker as the tick gate (the vendor's days path 0x39558 calls
    // 0x394d8 too), so the Ship leg's 0x4a41c design cost prices both. The
    // old buildCostWord(pi->cost, ...) literal is retired here.
    CHECK(slurp("/rewrite/src/ui/planetview.cpp").find(
              "statusDays(camp.pendingCostFor(star)") != std::string::npos);
    CHECK(slurp("/rewrite/src/ui/ui.cpp").find(
              "buildCostWord(") != std::string::npos);
    CHECK(slurp("/rewrite/src/ui/indpopups.cpp").find(
              "buildCostWord(") != std::string::npos);
    CHECK(slurp("/rewrite/src/ui/projbox.cpp").find(
              "buildCostWord(it->cost, item)") != std::string::npos);
}
