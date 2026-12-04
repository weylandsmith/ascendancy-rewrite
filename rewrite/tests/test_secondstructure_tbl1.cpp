// SPDX-License-Identifier: GPL-3.0-or-later
// tBUILD-LOCK (D34) pins — the FREE-POP STARVATION law, measured end to end
// 2026-11-27 (docs/re/_wip_tBUILDLOCK.md):
//   (1) LOCK: after the first UPOP-1 structure completes on the pop-2 home
//       world (CB UPOP 1 + item UPOP 1 == pop), free-pop 0 => the vendor
//       order gate 0x388f7 and the fill-law leg B (0x38416) admit NOTHING:
//       projectOptionsFor(-1) is empty and every order rejects. The vendor
//       runs its own colonies at used==pop during a build (280/280 banked
//       pending samples: +0x4c == activeU + UPOP(pending)).
//       [verified corpus + replay probe_tbuildlock.cpp]
//   (2) UNLOCK: the growth pass (FUN_00038f68; counter += stored PROS word,
//       wrap DAT_000066e4=50) steps pop 2->3 at ~turn 50 on the word-1 home
//       (player +0x48 == 1 on 298/298 banked player samples; AI cadence +2
//       witnessed 4/4 transitions counter 48->0). The moment free-pop >= 1
//       the list re-arms and the second structure ORDERS.
//   (3) MITIGATION: an Agriplot first (PROS 2 -> word 3) pulls the pop step
//       in (replay: t=37 vs t=50) — the vendor's own early-game answer.
#include "ui/planetview.h"

#include <cstdio>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "game/campaign.h"
#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
namespace ag = ascend::game;

inline const std::string& kRepoDir() {
    static const std::string s = ASCENDANCY_SOURCE_DIR;
    return s;
}

std::optional<ag::Campaign> seededCampaign(int seed = 2024) {
    static ag::StarStats stats;
    static std::vector<std::string> names;
    static ag::ResearchTree tree;
    static std::vector<ag::PlanetItem> items;
    static std::vector<ag::Gizmo> gizmos;
    static std::vector<ag::DipFile> ai;
    static bool loaded = false;
    if (!loaded) {
        std::string e;
        auto st = ag::StarStats::load(kRepoDir() + "/extracted/ascend00/starstat.txt", &e);
        if (!st) return std::nullopt;
        stats = *st;
        names = ag::loadStarNames(kRepoDir() + "/extracted/ascend00/names.txt", &e);
        tree = ag::ResearchTree::loadFromFile(kRepoDir() + "/extracted/ascend00/restree.txt", e);
        items = ag::loadPlanItems(kRepoDir() + "/extracted/ascend00/planitem.txt", e);
        gizmos = ag::loadGizmos(kRepoDir() + "/extracted/ascend00/gizmos.txt", e);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          kRepoDir().c_str(), i);
            if (!df.loadFromFile(path, &e)) return std::nullopt;
            ai.push_back(std::move(df));
        }
        loaded = !items.empty();
    }
    if (!loaded) return std::nullopt;
    ag::CampaignConfig cfg;
    cfg.seed = seed;
    cfg.aiCount = 6;
    cfg.freeForAll = true;
    ag::MapConfig mc;
    mc.seed = seed;
    std::string err;
    ag::Galaxy g = ag::MapGenerator(mc, stats, names).generate();
    if (g.stars.empty()) return std::nullopt;
    auto camp = std::make_optional<ag::Campaign>(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty()) return std::nullopt;
    return camp;
}

int playerStar(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return int(s.id);
    return -1;
}

bool holdsItem(const ag::Campaign& c, int star, int item) {
    for (int it : c.planetAt(star).items)
        if (it == item) return true;
    return false;
}
}  // namespace

// THE LAW: factory completes -> free-pop 0 -> NOTHING orderable (lock shape);
// growth steps pop 2->3 -> the second structure orders in the same session.
TEST(second_structure_growth_law_tbl1) {
    REQUIRE_DATA();
    auto copt = seededCampaign();
    CHECK(copt.has_value());
    if (!copt) return;
    ag::Campaign& c = *copt;
    const int star = playerStar(c);
    CHECK(star >= 0);
    if (star < 0) return;
    const int factory = 0;  // planitem.txt row 0 (work/planitem_file_rows.json)
    const int lab = 2;    // row 2

    // Premise (anti-vacuity): pop 2, CB UPOP 1 -> free 1 -> factory legal.
    CHECK(int(c.planetAt(star).pop) == 2);
    CHECK(c.usedPopFor(star) == 1);
    CHECK(!au::projectOptionsFor(c, star, -1).empty());
    CHECK(c.orderProject(star, factory));

    // Build to completion (cost 30 at IND >= 1).
    int doneTurn = -1;
    for (int t = 0; t < 80; ++t) {
        c.advance();
        if (c.pendingItemFor(star) < 0 && holdsItem(c, star, factory)) {
            doneTurn = c.turn();
            break;
        }
    }
    CHECK(doneTurn > 0);
    if (doneTurn <= 0) return;

    // LOCK SHAPE at free 0: used == pop, list EMPTY, every order rejects.
    CHECK(int(c.planetAt(star).pop) == 2);
    CHECK(c.usedPopFor(star) == 2);
    CHECK(au::projectOptionsFor(c, star, -1).empty());
    CHECK(!c.orderProject(star, factory));
    CHECK(!c.orderProject(star, lab));

    // UNLOCK at the growth step: pop 2->3 (word-1 cadence: replay t=50;
    // window 40..60 tolerates channel-word drift). The list RE-ARMS: used
    // counts ACTIVE items only, and since tHUMANBUILD-1 the human queue
    // never auto-arms at all (kBuildOrder deleted; D37 item 1), so the
    // free-pop >= 1 rows below are ordered by the TEST, not the engine.
    int grewTurn = -1;
    for (int t = 0; t < 80; ++t) {
        c.advance();
        if (int(c.planetAt(star).pop) >= 3) {
            grewTurn = c.turn();
            break;
        }
    }
    CHECK(grewTurn > doneTurn);
    CHECK(grewTurn >= 40 && grewTurn <= 60);
    if (grewTurn <= doneTurn) return;
    CHECK(!au::projectOptionsFor(c, star, -1).empty());
    // The SECOND structure is ordered: manually when the queue is free, or
    // already queued by the port's documented pick policy (the vendor's own
    // 0x388e2 gate rejects a CONCURRENT second order either way).
    CHECK(c.pendingItemFor(star) >= 0 || c.orderProject(star, lab));
    // Witness it BUILT: CB + two structures on the home world, same session.
    bool completed = false;
    for (int t = 0; t < 120; ++t) {
        c.advance();
        if (c.planetAt(star).items.size() >= 3) {
            completed = true;
            break;
        }
    }
    CHECK(completed);
}

// ANTI-VACUITY / DIRECTION: the lock is the POP leg, not REQUIRES — at the
// locked moment the cheap items are REQUIRES-legal (req 255) and placement-
// legal on a CB-adjacent cell; only free-pop refuses. (Refutes the D34
// assignment's slot-law and adjacency-law suspects at the mechanism.)
TEST(buildlock_is_pop_leg_not_requires_tbl1) {
    REQUIRE_DATA();
    // tSYSSCR-21 RE-KEY (seed 2024 -> 33): the roster law port
    // (income-law.md S-TSYSSCR21) changes AI home TABLE values, shifting
    // worldLcg_ cell-draw consumption for every later star; under the new
    // terrain seed 2024's CB has no free non-rock grid neighbour at the
    // locked moment (the anti-vacuity walk finds none), so the leg moved to
    // seed 33 — MEASURED (probe_tsysscr21b.cpp): factory completes t30,
    // growth step t50 (inside the 40..60 cadence window), CB-neighbour free
    // cell exists, and the option list is empty at the lock / 5 rows after
    // growth. Same law, same legs; only the witness terrain moved.
    auto copt = seededCampaign(33);
    CHECK(copt.has_value());
    if (!copt) return;
    ag::Campaign& c = *copt;
    const int star = playerStar(c);
    if (star < 0) return;
    const int factory = 0;  // planitem.txt row 0
    CHECK(c.orderProject(star, factory));
    for (int t = 0; t < 80; ++t) {
        c.advance();
        if (c.pendingItemFor(star) < 0 && holdsItem(c, star, factory)) break;
    }
    CHECK(c.usedPopFor(star) == 2);
    // REQUIRES-legal and placement-legal at the locked moment:
    CHECK(ag::requiresAvailable(255, c.techCountTotal(), c.playerTechs()));
    int cbCell = -1;
    const auto& ps = c.planetAt(star);
    for (size_t i = 0; i < ps.items.size() && i < ps.itemCells.size(); ++i)
        if (ps.items[i] == 5) cbCell = ps.itemCells[i];
    CHECK(cbCell >= 0);
    if (cbCell < 0) return;
    const int size = ag::Campaign::sizeClassFor(ps.surfaceCells);
    int nb = -1;
    {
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
    CHECK(nb >= 0);
    if (nb < 0) return;
    CHECK(au::placementBlock(c, star, factory, nb) == au::PlacementBlock::None);
    // ...and the factory's OWN cell is active, so neighbours stay legal:
    CHECK(holdsItem(c, star, factory));
    // Yet the order gate rejects: the refusal is the pop leg alone.
    CHECK(int(ps.pop) - c.usedPopFor(star) == 0);
    CHECK(!c.orderProject(star, factory));
}
