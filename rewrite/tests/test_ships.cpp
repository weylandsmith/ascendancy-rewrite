// SPDX-License-Identifier: GPL-3.0-or-later

// Ship-system data invariants: docs/re/ships.md (rows verified against
// extracted/ascend00/{planitem,gizmos}.txt).
#include "game/campaign.h"
#include "harness.h"
#include "human_clicks.h"

#include <cstdio>
#include <filesystem>

namespace {
namespace ag = ascend::game;

std::string repo() {
#ifdef ASCENDANCY_SOURCE_DIR
    return ASCENDANCY_SOURCE_DIR;
#else
    return ".";
#endif
}

// Shared table load (same pattern as test_campaign.cpp; abort on missing
// data so a broken checkout fails loudly rather than silently skipping).
struct Tables {
    ag::StarStats stats;
    std::vector<std::string> names;
    ag::ResearchTree tree;
    std::vector<ag::PlanetItem> items;
    std::vector<ag::Gizmo> gizmos;
    std::vector<ag::DipFile> ai;
};
Tables& tables() {
    static Tables t = [] {
        Tables x;
        std::string err;
        auto st = ag::StarStats::load(repo() + "/extracted/ascend00/starstat.txt", &err);
        if (!st) std::abort();
        x.stats = *st;
        x.names = ag::loadStarNames(repo() + "/extracted/ascend00/names.txt", &err);
        if (x.names.empty()) std::abort();
        x.tree = ag::ResearchTree::loadFromFile(repo() + "/extracted/ascend00/restree.txt", err);
        x.items = ag::loadPlanItems(repo() + "/extracted/ascend00/planitem.txt", err);
        if (x.items.size() != 39) std::abort();
        x.gizmos = ag::loadGizmos(repo() + "/extracted/ascend00/gizmos.txt", err);
        if (x.gizmos.size() != 76) std::abort();
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          repo().c_str(), i);
            if (!df.loadFromFile(path, &err)) std::abort();
            x.ai.push_back(std::move(df));
        }
        return x;
    }();
    return t;
}

ag::Campaign makeShipCampaign(unsigned seed, int aiCount = 6) {
    ag::CampaignConfig cfg;
    cfg.seed = seed;
    cfg.aiCount = aiCount;
    ag::MapConfig mc;
    mc.seed = seed;
    ag::Galaxy g = ag::MapGenerator(mc, tables().stats, tables().names).generate();
    std::string err;
    return ag::Campaign(cfg, g, &tables().tree, tables().items, tables().gizmos,
                        tables().ai, &err);
}
}  // namespace

TEST(ship_hull_rows_verified) {
    REQUIRE_DATA();
    std::string err;
    auto items = tables().items;
    int ship = -1, yard = -1;
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i].name == "Ship") ship = int(i);
        if (items[i].name == "Shipyard") yard = int(i);
    }
    CHECK(ship >= 0 && yard >= 0);
    CHECK(items[ship].cost == 20 && items[ship].reqByte == 1);
    CHECK(items[yard].cost == 240 && items[yard].reqByte == 0);
}

TEST(ship_drive_levels_verified) {
    REQUIRE_DATA();
    int drives = 0;
    for (const auto& g : tables().gizmos) {
        if (g.cat != ag::GizmoCat::Drive) continue;
        ++drives;
        // (level, resReq) pairs verified in ships.md §3
        if (g.name == "Tonklin Motor")         CHECK(g.level == 2 && g.resReq == 2);
        if (g.name == "Ion Banger")            CHECK(g.level == 4 && g.resReq == 10);
        if (g.name == "Graviton Projector")    CHECK(g.level == 6 && g.resReq == 23);
        if (g.name == "Inertia Negator")       CHECK(g.level == 6 && g.resReq == 46);
        if (g.name == "Nanowave Space Bender") CHECK(g.level == 10 && g.resReq == 54);
    }
    CHECK(drives == 5);
    // "Hypersphere Driver" is a WEAPON despite the name (ships.md §3).
    bool found = false;
    for (const auto& g : tables().gizmos)
        if (g.name == "Hypersphere Driver") {
            found = true;
            CHECK(g.cat == ag::GizmoCat::Weapon);
        }
    CHECK(found);
}

TEST(ship_drive_hops_gate_launches) {
    REQUIRE_DATA();
    // Early turns: drives gated (resReq row 7) -> grounded owners must have
    // driveHopsFor 0 or a researched ladder value; after enough turns owner
    // 0 must clear the gate and reach hops>=1.
    auto c = makeShipCampaign(7);
    // tPF-8: zero-mask start (vendor law) — row 7 must be RESEARCHED via
    // 2 -> 7 before any drive gizmo gates open; 40 turns sufficed only
    // under the retired free-rows-0/1/2 default.
    // tHUMANBUILD-1: human queue never auto-arms — fixture plays the clicks.
    ascend::test::HumanClicks clicks(c);
    clicks.click();
    for (int t = 0; t < 400 && c.driveHopsFor(0) == 0; t++) { c.advance(); clicks.click(); }
    CHECK(c.driveHopsFor(0) >= 1);
    CHECK(c.driveHopsFor(0) <= 3);  // clamp in ships.md §3
}

TEST(ship_expansion_survives_gates) {
    REQUIRE_DATA();
    // tAI-DIPFIX-R2 ADJUDICATION (docs/re/diplomacy.md §23.4/§23.5, doctrine
    // in _wip_tAI-dipfix.md): headless VICTORY requires player hostility —
    // under the cited drift law at the measured gov byte the AI drifts UP and
    // never declares war (corpus: 16/16 player-party wars, zero AI-initiated).
    // This guard's PURPOSE (per its own history) is anti-infinite-stall, and
    // under a peaceful galaxy "no victory" is NOT a stall signal — so it now
    // asserts expansion FACTS instead of Victory: ships LAUNCH and territory
    // CHANGES (a frozen galaxy stays red; the peaceful-but-alive galaxy the
    // port now produces stays green). The victory-producing headless shape is
    // the scripted-hostility campaign leg (gate 3l, --player-war-at).
    auto c = makeShipCampaign(2024);
    const int aiHome = 1;                      // every AI starts at 1 star
    bool sawLaunch = false;
    int aiStarsMax = aiHome;
    for (int t = 0; t < 2400 && !c.over(); ++t) {
        c.advance();
        if (!c.fleet().empty()) sawLaunch = true;
        for (int o = 1; o <= 6; ++o) aiStarsMax = std::max(aiStarsMax, c.starsOwned(o));
    }
    CHECK(sawLaunch);                                   // FUN_0003f758 channel alive
    CHECK(aiStarsMax > aiHome);                         // territory actually moved
    CHECK(c.turn() >= 2);
}
