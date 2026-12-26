// tP10-SHIPCMD golden capture: the planet fx/fz mapgen produces for a few
// seeds, captured BEFORE the applyPlanetFieldPositions refactor so the
// refactor can be pinned as a NO-OP for generation (the derivation must move,
// not change). Prints one line per (seed, star slot) for the first 6 stars
// plus a checksum over all stars/planets.
#include <cstdio>
#include <string>

#include "game/mapgen.h"

namespace ag = ascend::game;

int main() {
    auto st = ag::StarStats::load("extracted/ascend00/starstat.txt");
    auto names = ag::loadStarNames("extracted/ascend00/names.txt");
    for (unsigned seed : {5u, 2139630524u, 2024u}) {
        ag::MapConfig mc;
        mc.seed = seed;
        mc.starCount = 100;
        ag::Galaxy g = ag::MapGenerator(mc, *st, names).generate();
        unsigned long long sum = 1469598103934665603ull;
        auto mix = [&sum](long long v) {
            sum ^= static_cast<unsigned long long>(v + 0x9e3779b97f4a7c15ull);
            sum *= 1099511628211ull;
        };
        for (const auto& s : g.stars)
            for (const auto& p : s.planets) {
                mix(static_cast<long long>(p.fx * 1000.0));
                mix(static_cast<long long>(p.fz * 1000.0));
            }
        std::printf("seed %u stars %zu checksum %016llx\n", seed,
                    g.stars.size(), sum);
        for (size_t k = 0; k < 4 && k < g.stars.size(); ++k)
            for (size_t j = 0; j < g.stars[k].planets.size(); ++j)
                std::printf("  seed %u slot %zu planet %zu fx %.4f fz %.4f\n",
                            seed, k, j, g.stars[k].planets[j].fx,
                            g.stars[k].planets[j].fz);
    }
    return 0;
}
