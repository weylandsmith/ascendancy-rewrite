// t631-PLANETCOUNT probe 2: end-to-end — build the Campaign exactly like
// main.cpp buildCampaign does, then ask the SYSTEM VIEW (systemOrbits) how
// many bodies it draws per star. If the galaxy has 1..5 planets but the view
// draws one, the defect is view-side, not mapgen-side.
#include "game/campaign.h"
#include "ui/sysview.h"
#include <cstdio>
#include <map>
namespace ag = ascend::game;
namespace au = ascend::ui;
int main() {
    std::string e;
    auto st = ag::StarStats::load("extracted/ascend00/starstat.txt", &e);
    auto names = ag::loadStarNames("extracted/ascend00/names.txt", &e);
    ag::ResearchTree tree = ag::ResearchTree::loadFromFile("extracted/ascend00/restree.txt", e);
    auto items = ag::loadPlanItems("extracted/ascend00/planitem.txt", e);
    std::vector<ag::DipFile> ai;
    for (int i = 0; i < 6; ++i) { ag::DipFile df; char p[256];
        std::snprintf(p, sizeof p, "extracted/ascend00/race%02d.dip", i);
        if (!df.loadFromFile(p, &e)) { std::printf("nodip %s\n", p); return 1; }
        ai.push_back(std::move(df)); }
    ag::CampaignConfig cfg; cfg.seed = 42; cfg.aiCount = 6; cfg.freeForAll = true;
    ag::MapConfig mc; mc.seed = 42;
    ag::Galaxy g = ag::MapGenerator(mc, *st, names).generate();
    std::string err;
    ag::Campaign c(cfg, g, &tree, items, {}, ai, &err);
    if (!err.empty()) { std::printf("campaign err: %s\n", err.c_str()); return 1; }
    au::SysFieldCam fc;
    std::map<int, std::map<int,int>> hist;  // nplanets -> ndots -> count
    int multi = 0, multiDots = 0;
    for (const auto& s : c.galaxy().stars) {
        auto dots = au::systemOrbits(c, int(s.id), fc);
        hist[(int)s.planets.size()][(int)dots.size()]++;
        if (s.planets.size() >= 3) { multi++; if ((int)dots.size() >= 3) multiDots++; }
    }
    for (auto& [np, m] : hist) {
        std::printf("nplanets=%d: ", np);
        for (auto& [nd, cnt] : m) std::printf("dots=%d in %d stars; ", nd, cnt);
        std::printf("\n");
    }
    std::printf("stars with >=3 planets: %d, drawing >=3 dots: %d\n", multi, multiDots);
    // sample a 5-planet star's dot screen positions (default camera)
    for (const auto& s : c.galaxy().stars) {
        if ((int)s.planets.size() == 5) {
            auto dots = au::systemOrbits(c, int(s.id), fc);
            std::printf("star %s (5 planets): ", s.name.c_str());
            for (auto& d : dots) std::printf("(pl%d @%d,%d) ", d.planetIndex, d.pos.x, d.pos.y);
            std::printf("\n");
            break;
        }
    }
    return 0;
}
