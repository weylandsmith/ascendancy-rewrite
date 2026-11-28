// SPDX-License-Identifier: GPL-3.0-or-later
// THROWAWAY tBUILD-LOCK probe (not wired into run_tests). Replays the D34
// user sequence on the seed-5 campaign: home planet, factory ordered next to
// the Colony Base, advance to completion, then enumerate the popup buildable
// lambda + PLANLIST rows each turn; print the failing leg per item.
#include "ui/planetview.h"
#include "ui/planetwin.h"

#include <cstdio>
#include <memory>
#include <algorithm>
#include <cstdlib>
#include <string>
#include <vector>

#include "game/campaign.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace ag = ascend::game;
namespace au = ascend::ui;

static int playerStar(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return int(s.id);
    return -1;
}

int main(int argc, char** argv) {
    const int orderItem = argc > 1 ? std::atoi(argv[1]) : 0;
    const std::string dir = ASCENDANCY_SOURCE_DIR;
    std::string e;
    auto stats = ag::StarStats::load(dir + "/extracted/ascend00/starstat.txt", &e);
    if (!stats) { std::printf("stat load fail %s\n", e.c_str()); return 1; }
    auto names = ag::loadStarNames(dir + "/extracted/ascend00/names.txt", &e);
    auto tree = ag::ResearchTree::loadFromFile(dir + "/extracted/ascend00/restree.txt", e);
    auto items = ag::loadPlanItems(dir + "/extracted/ascend00/planitem.txt", e);
    auto gizmos = ag::loadGizmos(dir + "/extracted/ascend00/gizmos.txt", e);
    std::vector<ag::DipFile> ai;
    for (int i = 0; i < 6; ++i) {
        ag::DipFile df;
        char path[256];
        std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip", dir.c_str(), i);
        if (!df.loadFromFile(path, &e)) { std::printf("dip fail %s\n", e.c_str()); return 1; }
        ai.push_back(std::move(df));
    }
    ag::CampaignConfig cfg;
    cfg.seed = 2024; cfg.aiCount = 6; cfg.freeForAll = true;
    ag::MapConfig mc; mc.seed = 2024;
    ag::Galaxy g = ag::MapGenerator(mc, *stats, names).generate();
    std::string err;
    ag::Campaign camp(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty()) { std::printf("camp fail %s\n", err.c_str()); return 1; }

    const int star = playerStar(camp);
    auto& ps = const_cast<ag::PlanetState&>(camp.planetAt(star));
    std::printf("home star %d surf %d pop %d cap %d items %zu\n", star,
                ps.surfaceCells, int(ps.pop), int(ps.capBase), ps.items.size());
    for (size_t i = 0; i < ps.items.size(); ++i)
        std::printf("  item %s cell %d\n", items[ps.items[i]].name.c_str(),
                    i < ps.itemCells.size() ? ps.itemCells[i] : -99);

    // Find CB cell + a legal adjacent empty cell (tPF flow: popup Build arms it).
    int cbCell = -1;
    for (size_t i = 0; i < ps.items.size() && i < ps.itemCells.size(); ++i)
        if (ps.items[i] == 5) cbCell = ps.itemCells[i];
    std::printf("cb cell %d\n", cbCell);
    const int size = ag::Campaign::sizeClassFor(ps.surfaceCells);
    int armed = -1;
    bool unlocked = false;
    {
        int row = 0, col = 0;
        if (cbCell >= 0 && au::gridRowCol(camp.terrainTables(), size, ps.surfaceCells, cbCell, &row, &col)) {
            const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, -1, 1};
            for (int d = 0; d < 4 && armed < 0; ++d) {
                const int n = au::gridCellFor(camp.terrainTables(), size, row + dr[d], col + dc[d]);
                if (n < 0 || n >= ps.surfaceCells) continue;
                bool occ = false;
                for (size_t i = 0; i < ps.items.size() && i < ps.itemCells.size(); ++i)
                    if (ps.itemCells[i] == n) occ = true;
                if (!occ && !(ps.cellClasses[n] & 8)) armed = n;
            }
        }
    }
    std::printf("armed cell %d\n", armed);

    auto report = [&](const char* tag) {
        const int freePop = int(ps.pop) - camp.usedPopFor(star);
        std::printf("%s t=%d pop %d used %d free %d pending %d acc %d\n", tag,
                    camp.turn(), int(ps.pop), camp.usedPopFor(star), freePop,
                    ps.pendingItem, ps.buildAcc);
        const auto ch = camp.channelWordsFor(star);
        std::printf("  prosWord %d growthCnt %d\n", ch.pros, ps.growthCounter);
        // popup lambda (ui.cpp:1349 shape): empty cell 'armed'
        auto ids = au::popupButtonIds(0xff, [&](int item) {
            if (item != 0xff) {
                const auto* pi = camp.planetItem(item);
                if (!pi || freePop < pi->upop) return false;
                if (!ag::requiresAvailable(pi->reqByte, camp.techCountTotal(), camp.playerTechs()))
                    return false;
                if (item == 23 && !au::vendorShipLegAllowed(camp, star)) return false;
            }
            return au::placementBlock(camp, star, item, armed) == au::PlacementBlock::None;
        });
        std::printf("  popup ids:");
        for (int id : ids) std::printf(" %d", id);
        std::printf("  (54=Build present: %s)\n",
                    std::find(ids.begin(), ids.end(), au::kPbBuild) != ids.end() ? "YES" : "NO");
        // per-item failing leg for the cheap starters
        for (int item : {0, 1, 2, 22}) {
            const auto* pi = camp.planetItem(item);
            const bool reqOk = ag::requiresAvailable(pi->reqByte, camp.techCountTotal(), camp.playerTechs());
            const bool popOk = freePop >= pi->upop;
            const auto blk = au::placementBlock(camp, star, item, armed);
            std::printf("  item %2d %-12s req %s pop %s place %d\n", item, pi->name.c_str(),
                        reqOk ? "ok" : "LOCKED", popOk ? "ok" : "SHORT", int(blk));
        }
        auto opts = au::projectOptionsFor(camp, star, -1);
        std::printf("  planlist(-1) rows %zu:", opts.size());
        for (size_t i = 0; i < opts.size() && i < 8; ++i) std::printf(" %s", opts[i].name.c_str());
        std::printf("\n");
    };

    report("PRE");
    if (armed < 0 || !camp.orderProject(star, orderItem)) { std::printf("ORDER FACTORY FAILED\n"); return 2; }
    std::printf("order item %d on cell %d\n", orderItem, armed);

    for (int t = 0; t < 70; ++t) {
        camp.advance();
        report("POST");
        if (camp.pendingItemFor(star) < 0 && t < 3) break;
        if (ps.items.size() >= 2 && camp.pendingItemFor(star) < 0 &&
            !au::projectOptionsFor(camp, star, -1).empty() && t > 31 && !unlocked) {
            unlocked = true;
            std::printf("UNLOCK at t=%d (pop %d)\n", camp.turn(), int(ps.pop));
        }
    }
    // Second structure attempt at the same flow
    report("TRY2");
    return 0;
}
