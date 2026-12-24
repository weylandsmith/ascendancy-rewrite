// scratch probe (tP10-LANE-FRAME): re-measure the control-flood seed sweep
// under the SPHERE star law (docs/re/_wip_tP10LANEFRAME.md F2). The
// control_end_to_end_flood_wins_t291 pin needs a seed whose full-reveal
// flood V >= floor(2T/3)+1 = 34 at T=50; the sphere law changed lane
// topology (lane distances now include z), so the old sweep values (V=60 for
// seed 1) are stale. Prints V per seed for the pin's seed list.
#include "game/campaign.h"
#include "game/mapgen.h"
#include "game/starstat.h"
#include <cstdio>
#include <filesystem>
namespace ag = ascend::game;
namespace fs = std::filesystem;
static const fs::path kRepo = "/home/hrethric/projects/ascendancy";
int main() {
    std::string err;
    auto st = ag::StarStats::load(kRepo / "extracted/ascend00/starstat.txt", &err);
    if (!st) { std::printf("no starstat\n"); return 1; }
    auto names = ag::loadStarNames(kRepo / "extracted/ascend00/names.txt", &err);
    auto tree = ag::ResearchTree::loadFromFile((kRepo / "extracted/ascend00/restree.txt").string(), err);
    auto items = ag::loadPlanItems((kRepo / "extracted/ascend00/planitem.txt").string(), err);
    auto gizmos = ag::loadGizmos((kRepo / "extracted/ascend00/gizmos.txt").string(), err);
    std::vector<ag::DipFile> ai;
    for (int i = 0; i < 6; ++i) {
        ag::DipFile df;
        char path[512];
        std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                      kRepo.c_str(), i);
        if (!df.loadFromFile(path, &err)) { std::printf("dip fail %s\n", err.c_str()); return 1; }
        ai.push_back(std::move(df));
    }
    const unsigned seeds[] = {1, 3, 7, 11, 42, 99, 777, 1234, 5555, 2024, 2026, 2};
    for (unsigned s : seeds) {
        ag::CampaignConfig cfg; cfg.seed = s; cfg.aiCount = 1; cfg.freeForAll = true;
        ag::MapConfig mc; mc.seed = s; mc.starCount = 50;
        ag::Galaxy g = ag::MapGenerator(mc, *st, names).generate();
        ag::Campaign c(cfg, g, &tree, items, gizmos, ai, &err);
        for (size_t i = 0; i < g.stars.size(); ++i)
            c.setStarSelVisForTest(int(i), ag::kPlayer);
        ag::Victory v = c.advance();
        std::printf("seed %5u: V=%3d thr=34 victory=%d\n", s, c.scoreStars(), int(v));
    }
    return 0;
}
