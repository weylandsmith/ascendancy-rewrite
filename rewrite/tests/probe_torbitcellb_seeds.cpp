// SPDX-License-Identifier: GPL-3.0-or-later
// tORBIT-CELL-B witness helper (NOT in the suite): the order WRITER's veto
// 0x38a72 (ACTIVE cell -> refuse unless item 35) now rejects orders the
// tplace1 terrain fixtures staged on own-ACTIVE cells (checker rule G 0x385ee
// exits LEGAL there, so the old frontier list included the occupied cells
// themselves). Sweep seeds and report, per item, the classes of cells the
// WRITER accepts: placementBlock None AND cellItemAt < 0 (inactive).
// Mirrors test_placecell_tplace1.cpp seededCampaign exactly (gizmos incl.).
#include "game/campaign.h"
#include "ui/planetview.h"
#include <cstdlib>
#include <cstdio>
#include <string>
#include <vector>
#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif
namespace ag = ascend::game;
namespace au = ascend::ui;

inline const std::string& kRepo() {
    static const std::string s = ASCENDANCY_SOURCE_DIR;
    return s;
}

std::optional<ag::Campaign> seededCampaign(int seed = 2024) {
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
    std::string err;
    ag::Galaxy g = ag::MapGenerator(mc, stats, names).generate();
    if (g.stars.empty()) return std::nullopt;
    auto camp = std::make_optional<ag::Campaign>(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty()) return std::nullopt;
    return camp;
}

int playerHome(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return int(s.id);
    return -1;
}

int main() {
    for (int seed = 1; seed <= 2100; ++seed) if (seed <= 120 || seed % 100 == 24 || seed == 2024 || seed == 11 || seed == 33) {
        auto co = seededCampaign(seed);
        if (!co) continue;
        ag::Campaign& c = *co;
        const int star = playerHome(c);
        if (star < 0) continue;
        const auto& ps = c.planetAt(star);
        // For items 0 (Factory), 1 (Agriplot), 2 (Laboratory): writer-legal
        // frontier classes {class@cell,...}
        std::printf("seed %3d:", seed);
        for (int item = 0; item <= 2; ++item) {
            std::printf(" item%d{", item);
            bool first = true;
            for (int cell = 0; cell < ps.surfaceCells; ++cell) {
                if (au::placementBlock(c, star, item, cell) != au::PlacementBlock::None)
                    continue;
                if (c.cellItemAt(star, cell) >= 0) continue;  // writer veto 0x38a72
                std::printf("%s%d@%d", first ? "" : ",", ps.cellClasses[size_t(cell)] & ~8, cell);
                first = false;
            }
            std::printf("}");
        }
        std::printf("\n");
    }
    return 0;
}
