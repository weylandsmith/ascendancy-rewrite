// SPDX-License-Identifier: GPL-3.0-or-later
// THROWAWAY t631-PLANETNAME probe (not wired into run_tests). Dumps the port's
// parsed planitem table (id, name, REQUIRES byte) and the PLANLIST membership
// before/after granting restree row 10 (Advanced^Chemistry), which is the
// vendor's REQUIRES byte for item 7 Artificial^Hydroponifer (planitem.txt
// row 7 = "0 0 3 0 1 100 10 255"). The user report (scratchpad/
// t631-build-notes.txt Planet Screen note 7) says the port shows
// "Fertilization Plant" (item 13, REQUIRES 52) in that slot.
#include "ui/planetview.h"

#include <cstdio>
#include <memory>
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

static void dumpList(const char* tag, ag::Campaign& c, int star) {
    const auto opts = au::projectOptionsFor(c, star, -1);
    std::printf("%s: n=%zu", tag, opts.size());
    for (const auto& o : opts)
        std::printf(" [%d:%s]", o.item, o.name.c_str());
    std::printf("\n");
}

int main() {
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
        std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                      ASCENDANCY_SOURCE_DIR, i);
        if (!df.loadFromFile(path, &e)) { std::printf("dip fail %s\n", e.c_str()); return 1; }
        ai.push_back(std::move(df));
    }
    std::printf("ITEM TABLE n=%zu\n", items.size());
    for (size_t i = 0; i < items.size(); ++i)
        std::printf("  %2zu %-28s req=%-3d flags=0x%02x cost=%d\n", i,
                    items[i].name.c_str(), items[i].reqByte, items[i].flags,
                    items[i].cost);
    std::printf("TECH TABLE n=%zu main=%d\n", tree.all().size(), tree.mainCount());
    for (int i = 0; i < tree.mainCount() && i < 66; ++i) {
        const int idx = tree.mainIndices()[i];
        std::printf("  %2d %s\n", idx, tree.all()[idx].name.c_str());
    }

    ag::CampaignConfig cfg;
    cfg.seed = 2024;
    cfg.aiCount = 6;
    ag::MapConfig mc;
    mc.seed = 2024;
    std::string err;
    ag::Galaxy g = ag::MapGenerator(mc, *stats, names).generate();
    if (g.stars.empty()) { std::printf("mapgen empty\n"); return 1; }
    auto camp = std::make_optional<ag::Campaign>(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty()) { std::printf("campaign fail %s\n", err.c_str()); return 1; }
    ag::Campaign& c = *camp;
    const int star = playerStar(c);
    std::printf("player star %d pop %d\n", star, int(c.planetAt(star).pop));
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
    ps.pop = 40;  // generous headroom so LEG-B never filters a row
    dumpList("BASELINE (start techs)", c, star);
    c.dbgSetSeenTech(ag::kPlayer, 10);  // Advanced^Chemistry
    dumpList("AFTER tech row 10 (Advanced Chemistry)", c, star);
    std::printf("items req==10:");
    for (size_t i = 0; i < items.size(); ++i)
        if (items[i].reqByte == 10) std::printf(" [%zu:%s]", i, items[i].name.c_str());
    std::printf("\nitems req==52:");
    for (size_t i = 0; i < items.size(); ++i)
        if (items[i].reqByte == 52) std::printf(" [%zu:%s]", i, items[i].name.c_str());
    std::printf("\n");
    return 0;
}
