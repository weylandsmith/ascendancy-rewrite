// t631-PLANETCOUNT probe: how many planets per star does the shipped
// MapGenerator actually produce, and what does systemOrbits draw?
#include "game/mapgen.h"
#include "ui/sysview.h"
#include "game/campaign.h"
#include <cstdio>
#include <map>

int main() {
    using namespace ascend;
    for (unsigned seed : {1u, 2u, 42u, 2024u}) {
        game::MapConfig mc;
        mc.starCount = 50;
        mc.seed = seed;
        std::string err;
        auto stats = game::StarStats::load("extracted/ascend00/starstat.txt", &err);
        auto names = game::loadStarNames("extracted/ascend00/names.txt", &err);
        if (!stats || names.empty()) { std::printf("load fail: %s\n", err.c_str()); return 1; }
        game::Galaxy g = game::MapGenerator(mc, *stats, names).generate();
        std::map<int, int> hist;
        for (const auto& s : g.stars) hist[(int)s.planets.size()]++;
        std::printf("seed %u: hist nplanets->count: ", seed);
        for (auto& [k, v] : hist) std::printf("%d:%d ", k, v);
        std::printf("\n");
    }
    return 0;
}
