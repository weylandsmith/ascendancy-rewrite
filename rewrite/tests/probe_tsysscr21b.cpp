// tSYSSCR-21 tbl1 re-key probe: reproduce buildlock_is_pop_leg_not_requires_
// tbl1 legs per seed (factory completes; lock shape; growth 40..60; CB-
// adjacent free non-rock neighbour exists).
#include "game/campaign.h"
#include "ui/planetview.h"
#include <cstdio>
namespace ag = ascend::game;
namespace au = ascend::ui;
int main() {
    std::string e;
    auto st = ag::StarStats::load("extracted/ascend00/starstat.txt", &e);
    if (!st) { std::printf("nostats\n"); return 1; }
    auto names = ag::loadStarNames("extracted/ascend00/names.txt", &e);
    ag::ResearchTree tree = ag::ResearchTree::loadFromFile("extracted/ascend00/restree.txt", e);
    auto items = ag::loadPlanItems("extracted/ascend00/planitem.txt", e);
    std::vector<ag::DipFile> ai;
    for (int i = 0; i < 6; ++i) { ag::DipFile df; char p[256];
        std::snprintf(p, sizeof p, "extracted/ascend00/race%02d.dip", i);
        if (!df.loadFromFile(p, &e)) { std::printf("nodip\n"); return 1; }
        ai.push_back(std::move(df)); }
    for (int seed : {2024, 5, 12, 26, 31, 33, 35, 36, 43, 11, 1, 8, 15, 22}) {
        ag::CampaignConfig cfg; cfg.seed = seed; cfg.aiCount = 6; cfg.freeForAll = true;
        ag::MapConfig mc; mc.seed = seed;
        ag::Galaxy g = ag::MapGenerator(mc, *st, names).generate();
        std::string err;
        ag::Campaign c(cfg, g, &tree, items, {}, ai, &err);
        int star = -1;
        for (const auto& s : c.galaxy().stars) if (c.starOwner(s.id) == ag::kPlayer) star = int(s.id);
        int doneTurn = -1, grewTurn = -1, nb = -9;
        bool ordered = c.orderProject(star, 0);
        for (int t = 0; t < 80; ++t) {
            c.advance();
            if (c.pendingItemFor(star) < 0) {
                for (int it : c.planetAt(star).items) if (it == 0) { doneTurn = c.turn(); break; }
                if (doneTurn > 0) break;
            }
        }
        if (doneTurn > 0) {
            for (int t = 0; t < 80; ++t) {
                c.advance();
                if (int(c.planetAt(star).pop) >= 3) { grewTurn = c.turn(); break; }
            }
            const auto& ps = c.planetAt(star);
            int cbCell = -1;
            for (size_t i = 0; i < ps.items.size() && i < ps.itemCells.size(); ++i)
                if (ps.items[i] == 5) cbCell = ps.itemCells[i];
            if (cbCell >= 0) {
                int size = ag::Campaign::sizeClassFor(ps.surfaceCells);
                int row = 0, col = 0;
                if (au::gridRowCol(c.terrainTables(), size, ps.surfaceCells, cbCell, &row, &col)) {
                    const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, -1, 1};
                    for (int d = 0; d < 4 && nb < 0; ++d) {
                        const int n = au::gridCellFor(c.terrainTables(), size, row + dr[d], col + dc[d]);
                        if (n < 0 || n >= ps.surfaceCells) continue;
                        bool occ = false;
                        for (size_t i = 0; i < ps.items.size() && i < ps.itemCells.size(); ++i)
                            if (ps.itemCells[i] == n) occ = true;
                        if (!occ && !(ps.cellClasses[n] & 8)) nb = n;
                    }
                }
            }
        }
        std::printf("seed %4d ordered=%d doneTurn=%d grewTurn=%d nb=%d optsAfterGrowth=%d\n",
                    seed, int(ordered), doneTurn, grewTurn, nb,
                    grewTurn > 0 ? int(au::projectOptionsFor(c, star, -1).size()) : -1);
    }
    return 0;
}
