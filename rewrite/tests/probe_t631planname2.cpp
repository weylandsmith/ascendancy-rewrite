// SPDX-License-Identifier: GPL-3.0-or-later
// THROWAWAY t631-PLANETNAME probe 2 (not wired into run_tests). Question: can
// the port ever put item 13 (Fertilization Plant, REQUIRES restree row 52) in
// the player's project list WITHOUT item 7 (Artificial Hydroponifer, REQUIRES
// row 10 = Advanced Chemistry)?  Runs real campaigns turn by turn, marks the
// player's research queue at row 10 the way the research screen does, and
// dumps the list at every membership change.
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

int main(int argc, char** argv) {
    const int turns = argc > 1 ? std::atoi(argv[1]) : 120;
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
    ag::CampaignConfig cfg;
    cfg.seed = 2024;
    cfg.aiCount = 6;
    ag::MapConfig mc;
    mc.seed = 2024;
    std::string err;
    ag::Galaxy g = ag::MapGenerator(mc, *stats, names).generate();
    auto camp = std::make_optional<ag::Campaign>(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty()) { std::printf("campaign fail %s\n", err.c_str()); return 1; }
    ag::Campaign& c = *camp;
    // The port's human research queue is IDLE by default (the vendor's
    // self-managed toggle DAT_0x764ae measures 0, so the human queue only
    // advances when the research window writes it). setQueuedTechFor alone is
    // cleared by researchPhase's IDLE leg unless auto-research is on; turn it
    // on so the queue we set actually accrues.
    c.setAutoResearch(true);
    const int star = playerStar(c);
    std::printf("player star %d\n", star);

    // Walk the prerequisite chain to Advanced Chemistry (row 10 <- row 5 <- 2)
    // the way the research screen does: queue an available row, advance turns
    // until it completes, repeat. Chain: 2 (Tonklin Diary) -> 5
    // (Environmental Encapsulation) -> 10 (Advanced Chemistry).
    const int chain[3] = {2, 5, 10};
    std::string lastSig;
    for (int step = 0; step < 3; ++step) {
        const int row = chain[step];
        c.setQueuedTechFor(ag::kPlayer, row);
        int t = 0;
        while (!c.techRowOwnedFor(ag::kPlayer, row) && t < turns) {
            c.advance();
            ++t;
            if (t % 100 == 0)
                std::printf("   t%d queued=%d prog=%.0f res=%.0f planets=%d\n", t,
                            c.queuedTechFor(ag::kPlayer),
                            c.techProgressFor(ag::kPlayer), 0.0, 0);
        }
        std::printf("turn %d: researched row %d (%s); owned rows:", t, row,
                    tree.all()[row].name.c_str());
        for (int r = 0; r < tree.mainCount(); ++r)
            if (c.techRowOwnedFor(ag::kPlayer, r)) std::printf(" %d", r);
        std::printf("\n");
        // list membership with generous pop (the report is about REQUIRES, not
        // population): the port's LEG-B is pop-gated, so pin pop high.
        auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
        ps.pop = 60;
        const auto opts = au::projectOptionsFor(c, star, -1);
        std::printf("   list n=%zu:", opts.size());
        for (const auto& o : opts) std::printf(" [%d:%s]", o.item, o.name.c_str());
        std::printf("\n");
        bool has7 = false, has13 = false;
        for (const auto& o : opts) {
            if (o.item == 7) has7 = true;
            if (o.item == 13) has13 = true;
        }
        std::printf("   item7(Hydroponifer)=%s item13(Fertilization)=%s  %s\n",
                    has7 ? "YES" : "no", has13 ? "YES" : "no",
                    (has13 && !has7) ? "*** ANOMALY: 13 without 7 ***" : "");
    }
    return 0;
}
