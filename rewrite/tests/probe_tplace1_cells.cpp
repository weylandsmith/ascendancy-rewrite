// SPDX-License-Identifier: GPL-3.0-or-later
// tPLACE-1 witness helper (NOT in the suite): print the seed's player-home
// legal cells with their on-screen tile centres, so the click script can pick
// a cell by CLASS (the user's red/blue/green law) rather than by index.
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
int main(int argc, char** argv) {
    const std::string R = ASCENDANCY_SOURCE_DIR;
    const int SEED = argc > 1 ? std::atoi(argv[1]) : 5;
    std::string e;
    auto stats = ag::StarStats::load(R + "/extracted/ascend00/starstat.txt", &e);
    if (!stats) { std::printf("stats fail %s\n", e.c_str()); return 1; }
    auto names = ag::loadStarNames(R + "/extracted/ascend00/names.txt", &e);
    auto tree = ag::ResearchTree::loadFromFile(R + "/extracted/ascend00/restree.txt", e);
    auto items = ag::loadPlanItems(R + "/extracted/ascend00/planitem.txt", e);
    auto gizmos = ag::loadGizmos(R + "/extracted/ascend00/gizmos.txt", e);
    std::vector<ag::DipFile> ai;
    for (int i = 0; i < 6; ++i) {
        ag::DipFile df; char p[256];
        std::snprintf(p, sizeof(p), "%s/extracted/ascend00/race%02d.dip", R.c_str(), i);
        if (!df.loadFromFile(p, &e)) { std::printf("dip fail\n"); return 1; }
        ai.push_back(std::move(df));
    }
    ag::CampaignConfig cfg; cfg.seed = SEED; cfg.aiCount = 6; cfg.freeForAll = true;
    ag::MapConfig mc; mc.seed = SEED;
    ag::Galaxy g = ag::MapGenerator(mc, *stats, names).generate();
    std::string err;
    ag::Campaign c(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty()) { std::printf("camp fail %s\n", err.c_str()); return 1; }
    int star = -1;
    for (const auto& s : g.stars) if (c.starOwner(s.id) == ag::kPlayer) { star = int(s.id); break; }
    const auto& ps = c.planetAt(star);
    const int sz = ag::Campaign::sizeClassFor(ps.surfaceCells);
    std::printf("seed %d star %d surf %d size %d cb_cell %d\n", SEED, star,
                ps.surfaceCells, sz, ps.itemCells.empty() ? -1 : ps.itemCells[0]);
    for (int cell = 0; cell < ps.surfaceCells; ++cell) {
        const bool legal = au::placementBlock(c, star, 0, cell) == au::PlacementBlock::None;
        int row = -1, col = -1;
        au::gridRowCol(c.terrainTables(), sz, ps.surfaceCells, cell, &row, &col);
        const au::Pt p = au::tileCenter(sz, row, col);
        std::printf("cell %2d class %d row %2d col %2d xy %4d,%4d %s\n", cell,
                    ps.cellClasses[cell], row, col, p.x, p.y,
                    legal ? "LEGAL" : "");
    }
    const auto opts = au::projectOptionsFor(c, star, -1);
    std::printf("options:");
    for (size_t i = 0; i < opts.size(); ++i)
        std::printf(" [%zu]%d=%s", i, opts[i].item, opts[i].name.c_str());
    std::printf("\nlistrect %d,%d-%d,%d pitch %d visible %d\n",
                au::kProjectListRect.x0, au::kProjectListRect.y0,
                au::kProjectListRect.x1, au::kProjectListRect.y1,
                au::kProjectRowPitch, au::kProjectVisibleRows);
    return 0;
}
