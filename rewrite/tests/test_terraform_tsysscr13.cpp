// SPDX-License-Identifier: GPL-3.0-or-later
// tSYSSCR-13 TERRAFORMING COMPLETION (t271 reopen condition (a) satisfied:
// the human build-order UI shipped — t406 PROJECT SET + tPLACE-1 cell click —
// so the T39b branch table gets wired verbatim).
// LAW (income-law.md T39b, FUN_00038f68 completion chain, decompile-cited):
// item '$'=36 Terraforming completion -> slot word2:=0, byte1:=0xFF,
// byte0:=1: the slot STAYS EMPTY (nothing built — the build CONSUMES itself,
// same shape as the dig-38 consume at 0x39164) and the CELL'S CLASS BECOMES
// 1 (the S10 banked terrain-mutation observation at its source site).
// Cell = ordered +0x52 (tPLACE-1) else the picker; the picker's legality set
// follows the checker 0x38554 (cited in planetview.cpp): item 36 is legal
// ONLY on an EMPTY BARREN SURFACE cell (class 0), rule-G adjacency applies
// (0x385f6/0x385ff exemptions are items 5/35 only).
// AI NEVER BUYS 36: scorer loop 0x3f528..0x3f592 excludes rows >= 22
// (REFUTED-ROUTES t271 static leg) — the port selector already caps
// candidates at rows 0..21.
#include "game/campaign.h"
#include "ui/planetview.h"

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
    static std::vector<std::string> names2;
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

// First barren surface cell where the CHECKER accepts item 36 (0x38554 leg +
// adjacency) — returns -1 if the seed's home has none.
int legalBarrenCell(const ag::Campaign& c, int star) {
    const auto& ps = c.planetAt(star);
    for (int cell = 0; cell < ps.surfaceCells; ++cell) {
        if (ps.cellClasses[size_t(cell)] != 0) continue;
        if (au::placementBlock(c, star, 36, cell) == au::PlacementBlock::None)
            return cell;
    }
    return -1;
}
}  // namespace

// P1 — ORDERED TERRAFORM COMPLETION MUTATES THE CELL AND BUILDS NOTHING.
// Mutation anchors: dropping the `== 36` branch (item builds as a surface
// item, class unchanged), dropping items.pop_back() (item stands), and
// writing a class other than 1 all fail this pin.
TEST(terraform_ordered_completion_mutates_cell_tsysscr13) {
    REQUIRE_DATA();
    for (int seed : {2024, 11, 7, 3, 99, 5}) {
        auto co = seededCampaign(seed);
        if (!co) continue;
        ag::Campaign& c = *co;
        const int star = playerHome(c);
        if (star < 0) continue;
        const int cell = legalBarrenCell(c, star);
        if (cell < 0) continue;
        const int itemsBefore = int(c.planetAt(star).items.size());
        CHECK(c.orderProject(star, 36, cell));
        CHECK(c.pendingCellFor(star) == cell);  // +0x52 written at order time
        for (int t = 0; t < 500 && c.pendingItemFor(star) >= 0; ++t) c.advance();
        CHECK(c.pendingItemFor(star) < 0);  // completion ran
        const auto& ps = c.planetAt(star);
        // byte1 := 0xFF: the item was CONSUMED, not built.
        bool built = false;
        for (size_t k = 0; k < ps.items.size(); ++k)
            if (ps.items[k] == 36) built = true;
        CHECK(!built);
        CHECK(int(ps.items.size()) == itemsBefore);
        CHECK(int(ps.itemCells.size()) == int(ps.items.size()));  // 1:1 view
        // byte0 := 1: the barren cell BECAME class 1.
        CHECK(ps.cellClasses[size_t(cell)] == 1);
        return;  // first seed with a legal barren cell decides
    }
    CHECK(false);  // no fixture seed produced a legal barren cell
}

// P2 — PICKER PATH (cell-less order, +0x52 stays 0xffff): the picker's legal
// set for item 36 is BARREN cells only (checker 0x38554 legality). Mutation
// anchor: reverting drawItemCell's tfDraw leg lets the picker land on a
// non-barren cell, and the completion then mutates nothing -> P2 fails.
TEST(terraform_picker_path_lands_on_barren_tsysscr13) {
    REQUIRE_DATA();
    for (int seed : {2024, 11, 7, 3, 99, 5}) {
        auto co = seededCampaign(seed);
        if (!co) continue;
        ag::Campaign& c = *co;
        const int star = playerHome(c);
        if (star < 0) continue;
        if (legalBarrenCell(c, star) < 0) continue;
        // Snapshot barren cells BEFORE the order.
        std::vector<int> barrenBefore;
        {
            const auto& ps = c.planetAt(star);
            for (int cell = 0; cell < ps.surfaceCells; ++cell)
                if (ps.cellClasses[size_t(cell)] == 0) barrenBefore.push_back(cell);
        }
        CHECK(c.orderProject(star, 36));  // no cell -> picker
        CHECK(c.pendingCellFor(star) == -1);
        for (int t = 0; t < 500 && c.pendingItemFor(star) >= 0; ++t) c.advance();
        CHECK(c.pendingItemFor(star) < 0);
        const auto& ps = c.planetAt(star);
        bool built = false;
        for (size_t k = 0; k < ps.items.size(); ++k)
            if (ps.items[k] == 36) built = true;
        CHECK(!built);
        // EXACTLY ONE barren cell became class 1 (the mutated cell); every
        // other barren cell stays barren (no collateral class writes).
        int became = 0, stillBarren = 0;
        for (int cell : barrenBefore) {
            if (ps.cellClasses[size_t(cell)] == 1) ++became;
            else if (ps.cellClasses[size_t(cell)] == 0) ++stillBarren;
        }
        CHECK(became == 1);
        CHECK(stillBarren == int(barrenBefore.size()) - 1);
        return;
    }
    CHECK(false);
}

// P3 — WIRING STATEMENT PIN (source-text): the completion branch exists in
// campaign.cpp keyed on item 36, with the pop_back consume and the class-1
// write in that order within the branch window (pure law pins are blind to
// a dropped call site — tPF-7 M4 law).
TEST(terraform_completion_wiring_pin_tsysscr13) {
    const std::string R = ASCENDANCY_SOURCE_DIR;
    std::ifstream f(R + "/rewrite/src/game/campaign.cpp");
    const std::string src((std::istreambuf_iterator<char>(f)),
                          std::istreambuf_iterator<char>());
    const auto pos = src.find("} else if (ps.pendingItem == 36) {");
    CHECK(pos != std::string::npos);
    const size_t anchor = pos;
    if (anchor == std::string::npos) return;
    const std::string win = src.substr(anchor, 2200);
    CHECK(win.find("ps.pendingItem == 36") != std::string::npos);
    const size_t popPos = win.find("ps.items.pop_back()");
    const size_t clsPos = win.find("ps.cellClasses[cell] = 1");
    CHECK(popPos != std::string::npos);
    CHECK(clsPos != std::string::npos);
    CHECK(popPos < clsPos);  // slot freed, then byte0 := 1 (both inside branch)
    // The picker leg must gate item 36 on barren-only legality.
    const auto tf = src.find("tfDraw");
    CHECK(tf != std::string::npos);
    if (tf != std::string::npos) {
        const std::string w2 = src.substr(tf, 600);
        CHECK(w2.find("ps.pendingItem == 36") != std::string::npos);
        CHECK(w2.find("!= 0) continue") != std::string::npos);
    }
}
