// SPDX-License-Identifier: GPL-3.0-or-later
// tEVENTS-1 probe: dump the event stream for the E3 staging (party item
// pending + growth wrap) to name WHICH notice fires on WHICH tick and why
// (IND/cost arithmetic). Table wiring mirrors tests/test_campaign.cpp.
#include "game/campaign.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif
namespace ag = ascend::game;
namespace fs = std::filesystem;
static const fs::path kRepo = ASCENDANCY_SOURCE_DIR;
struct Tables {
    ag::StarStats stats; std::vector<std::string> names; ag::ResearchTree tree;
    std::vector<ag::PlanetItem> items; std::vector<ag::Gizmo> gizmos;
    std::vector<ag::DipFile> ai;
};
static Tables& tables() {
    static Tables t = [] {
        Tables x; std::string err;
        auto st = ag::StarStats::load(kRepo / "extracted/ascend00/starstat.txt", &err);
        if (!st) std::abort(); x.stats = *st;
        x.names = ag::loadStarNames(kRepo / "extracted/ascend00/names.txt", &err);
        if (x.names.empty()) std::abort();
        x.tree = ag::ResearchTree::loadFromFile((kRepo / "extracted/ascend00/restree.txt").string(), err);
        x.items = ag::loadPlanItems((kRepo / "extracted/ascend00/planitem.txt").string(), err);
        if (x.items.size() != 39) std::abort();
        x.gizmos = ag::loadGizmos((kRepo / "extracted/ascend00/gizmos.txt").string(), err);
        if (x.gizmos.size() != 76) std::abort();
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df; char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
            if (!df.loadFromFile(path, &err)) std::abort();
            x.ai.push_back(std::move(df));
        }
        return x; }();
    return t;
}
int main() {
    ag::CampaignConfig cfg; cfg.seed = 7; cfg.aiCount = 6; cfg.freeForAll = true;
    ag::MapConfig mc; mc.seed = 7;
    ag::Galaxy g = ag::MapGenerator(mc, tables().stats, tables().names).generate();
    std::string err;
    ag::Campaign c(cfg, g, &tables().tree, tables().items, tables().gizmos, tables().ai, &err);
    if (!err.empty()) { std::printf("ctor err %s\n", err.c_str()); return 3; }
    const int home = c.homeStarFor(0);
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(home));
    std::printf("home %d pop %g used %d counter %d cap %d items %zu pending %d\n",
        home, ps.pop, c.usedPopFor(home), ps.growthCounter, c.popCapAt(home),
        ps.items.size(), ps.pendingItem);
    // E3 staging: wrap next tick + party pending (Endless Party 33, COST 1,
    // FLAGS 0x22 per planitem.txt row @156 "0 0 0 0 0 1 41 1 5 255").
    ps.pop = c.usedPopFor(home);
    ps.growthCounter = 49;
    ps.pendingItem = 33;
    size_t seen = 0;
    for (int t = 1; t <= 3; ++t) {
        c.advance();
        const auto& all = c.events();
        for (; seen < all.size(); ++seen)
            std::printf("t%d EVENT star=%d: %s\n", t, all[seen].star, all[seen].text.c_str());
        std::printf("t%d pop %g used %d counter %d cap %d pending %d items %zu\n",
            t, ps.pop, c.usedPopFor(home), ps.growthCounter, c.popCapAt(home),
            ps.pendingItem, ps.items.size());
    }
    return 0;
}
