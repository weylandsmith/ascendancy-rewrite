// tSYSSCR-21 fixture re-key probe. The roster port changes AI home TABLE
// values (T1 size idx keyed by spec), shifting worldLcg_ cell-draw
// consumption for every LATER star, so terrain-keyed fixtures moved:
//  - tplace1 red   (seed 11): item-0 frontier needs class 2 + control class 0
//  - tplace1 green (seed 11): item-1 frontier needs class 3 + control class 0
//  - tplace1 blue  (seed 2024): item-2 frontier needs class 4 + control 0
//  - tbl1 buildlock (seed 2024): after the factory completes on the CB-
//    adjacent cell, a FREE non-rock CB-neighbour must exist (the anti-
//    vacuity walk). Sweep and report which seeds satisfy each leg.
#include "game/campaign.h"
#include "ui/planetview.h"
#include <cstdio>
#include <set>
namespace ag = ascend::game;
namespace au = ascend::ui;
struct Tables {
    ag::StarStats stats; std::vector<std::string> names; ag::ResearchTree tree;
    std::vector<ag::PlanetItem> items; std::vector<ag::DipFile> ai;
};
ag::Campaign mk(Tables& t, int seed) {
    ag::CampaignConfig cfg; cfg.seed = seed; cfg.aiCount = 6; cfg.freeForAll = true;
    ag::MapConfig mc; mc.seed = seed;
    ag::Galaxy g = ag::MapGenerator(mc, t.stats, t.names).generate();
    std::string err;
    return ag::Campaign(cfg, g, &t.tree, t.items, {}, t.ai, &err);
}
int main() {
    Tables t; std::string e;
    auto st = ag::StarStats::load("extracted/ascend00/starstat.txt", &e);
    if (!st) { std::printf("nostats %s\n", e.c_str()); return 1; }
    t.stats = *st;
    t.names = ag::loadStarNames("extracted/ascend00/names.txt", &e);
    t.tree = ag::ResearchTree::loadFromFile("extracted/ascend00/restree.txt", e);
    t.items = ag::loadPlanItems("extracted/ascend00/planitem.txt", e);
    for (int i = 0; i < 6; ++i) { ag::DipFile df; char p[256];
        std::snprintf(p, sizeof p, "extracted/ascend00/race%02d.dip", i);
        if (!df.loadFromFile(p, &e)) { std::printf("nodip\n"); return 1; }
        t.ai.push_back(std::move(df)); }
    std::printf("seed cells | frontier(item0) frontier(item1) frontier(item2) | tbl1-nb\n");
    for (int seed = 1; seed <= 40; ++seed) {
        auto c = mk(t, seed);
        int star = -1;
        for (const auto& s : c.galaxy().stars) if (c.starOwner(s.id) == ag::kPlayer) star = int(s.id);
        const auto& ps = c.planetAt(star);
        int fr[3][8]; for (int i = 0; i < 3; i++) for (int k = 0; k < 8; k++) fr[i][k] = -1;
        for (int item = 0; item < 3; ++item)
            for (int cell = 0; cell < ps.surfaceCells; ++cell) {
                int cl = ps.cellClasses[size_t(cell)]; cl = cl - (cl / 8) * 8;
                if (au::placementBlock(c, star, item, cell) == au::PlacementBlock::None &&
                    fr[item][cl] < 0) fr[item][cl] = cell;
            }
        // tbl1 anti-vacuity: order factory, run to completion, walk the CB
        // cell's grid neighbours for a free non-rock cell.
        auto c2 = mk(t, seed);
        int nb = -9;
        if (c2.orderProject(star, 0)) {
            for (int tt = 0; tt < 80; ++tt) {
                c2.advance();
                if (c2.pendingItemFor(star) < 0) break;
            }
            const auto& ps2 = c2.planetAt(star);
            int cbCell = -1;
            for (size_t i = 0; i < ps2.items.size() && i < ps2.itemCells.size(); ++i)
                if (ps2.items[i] == 5) cbCell = ps2.itemCells[i];
            if (cbCell >= 0) {
                int size = ag::Campaign::sizeClassFor(ps2.surfaceCells);
                int row = 0, col = 0;
                if (au::gridRowCol(c2.terrainTables(), size, ps2.surfaceCells, cbCell, &row, &col)) {
                    const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, -1, 1};
                    for (int d = 0; d < 4 && nb < 0; ++d) {
                        const int n = au::gridCellFor(c2.terrainTables(), size, row + dr[d], col + dc[d]);
                        if (n < 0 || n >= ps2.surfaceCells) continue;
                        bool occ = false;
                        for (size_t i = 0; i < ps2.items.size() && i < ps2.itemCells.size(); ++i)
                            if (ps2.itemCells[i] == n) occ = true;
                        if (!occ && !(ps2.cellClasses[n] & 8)) nb = n;
                    }
                }
            }
        } else nb = -8;
        std::printf("%4d %3d |", seed, ps.surfaceCells);
        for (int item = 0; item < 3; ++item) {
            std::printf(" [");
            for (int k = 0; k < 5; ++k) if (fr[item][k] >= 0) std::printf(" %d@%d", k, fr[item][k]);
            std::printf(" ]");
        }
        std::printf(" | nb=%d\n", nb);
    }
    return 0;
}
