// scratch probe tAI-DIPFIX: replay the t204 T2 shape printing attitude each
// turn (mirrors test_diponattack_t204 buildFixture).
#include "game/campaign.h"
#include "game/diplomacy.h"
#include <cstdio>
#include <filesystem>
#include <vector>
namespace ag = ascend::game;
namespace fs = std::filesystem;
#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif
int main() {
    const fs::path kRepo = ASCENDANCY_SOURCE_DIR;
    std::string err;
    auto stats = ag::StarStats::load((kRepo/"extracted/ascend00/starstat.txt").string(), &err);
    auto names = ag::loadStarNames((kRepo/"extracted/ascend00/names.txt").string(), &err);
    auto tree = ag::ResearchTree::loadFromFile((kRepo/"extracted/ascend00/restree.txt").string(), err);
    auto items = ag::loadPlanItems((kRepo/"extracted/ascend00/planitem.txt").string(), err);
    auto gizmos = ag::loadGizmos((kRepo/"extracted/ascend00/gizmos.txt").string(), err);
    ag::DipFile df;
    if (!df.loadFromFile((kRepo/"extracted/ascend00/race00.dip").string(), &err)) return 2;
    ag::Galaxy g;
    g.seed = 1;
    const char* nm[5] = {"Alpha","Betel","Gamma","Cet","Delta"};
    for (int i = 0; i < 5; ++i) {
        ag::Star st; ag::Planet pl;
        pl.index = 0; pl.name = std::string(nm[i]) + " I";
        st.id = i; st.x = 100*i; st.y = 0; st.name = nm[i]; st.planets.push_back(pl);
        g.stars.push_back(st);
    }
    for (int i = 0; i + 1 < 5; ++i) g.lanes.push_back({i, i+1});
    ag::CampaignConfig cfg;
    cfg.seed = 4242; cfg.aiCount = 1; cfg.freeForAll = false;
    std::vector<ag::SpeciesAbility> ab{ag::SpeciesAbility::HealShips};
    ag::Campaign c(cfg, g, &tree, items, gizmos, {df}, ab, &err);
    if (!err.empty()) return 3;
    for (int s = 1; s < 5; ++s) c.setStarOwnerForTest(s, 1);
    printf("t0 att=%d knows=%d\n", c.dipStateAt(0).attitude, (int)c.playerKnows(1));
    for (int t = 1; t <= 12; ++t) {
        if (t >= 2) c.setWarForTest(ag::kPlayer, 1, true);
        c.advance();
        printf("t%d att=%d atWar=%d marks=%u\n", c.turn(),
               c.dipStateAt(0).attitude, (int)c.dipStateAt(0).atWar,
               c.attackedMarks());
    }
    return 0;
}
