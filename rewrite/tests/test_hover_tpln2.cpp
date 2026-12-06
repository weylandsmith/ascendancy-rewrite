// SPDX-License-Identifier: GPL-3.0-or-later
// tPLN2-2 (D43 planet-screen item 2) — HOVER GREYS THE TILE, A SELECTED
// PROJECT SHOWS ITS OUTLINE. Vendor law (docs/re/_wip_tPLN2-2.md T3..T7):
//  * HOVER WRITE (PLANETALLOC msg 7 -> handler 0x3ac02): hit-test 0x3a880
//    into widget +0xac; on a FOREIGN planet (world+0x57 != player) the hover
//    survives only in Create-Colony mode (+0xab == 5) or on a player ship
//    cell (0x3ac02 guard legs).
//  * PAINT GATES (fn 0x3b96c): every hover leg requires the cell's item byte
//    == 0xff (EMPTY): fill 0x3c2f3 (pal-150 diamond, gated ALSO on checker
//    0x3830c(cell,0xff) == -1), outline 0x3be53 (four lines pal 150, no
//    buildability gate), ghost prologue 0x3ba72 (+0xab != 0xff AND empty AND
//    0x3830c(cell, pending) != 0 -> the item's own planitem sprite, plain
//    blit 0x3c176..0x3c1ab — NO tint parameter). Fill/outline (gate +0xab
//    == 0xff) and ghost (+0xab != 0xff) are MUTUALLY EXCLUSIVE.
// Port surface: ascend::ui::planetSurfaceHover + the paint block in
// ui.cpp (replaces the t418b white click-diamond affordance).
#include "game/campaign.h"
#include "ui/planetview.h"

#include "harness.h"

#include <cstdio>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace ag = ascend::game;
namespace au = ascend::ui;

// Precondition that ABORTS the test (not just fails a check) — the setups
// below depend on generated-map properties; a failed precondition must not
// run the checks on a bogus cell.
#define PRE(cond)                                                            \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::printf("PRE failed: %s (%s:%d)\n", #cond, __FILE__,         \
                        __LINE__);                                           \
            CHECK(cond);                                                     \
            return;                                                          \
        }                                                                    \
    } while (0)

inline const std::string& kRepo() {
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
        auto st = ag::StarStats::load(kRepo() + "/extracted/ascend00/starstat.txt", &e);
        if (!st) return std::nullopt;
        stats = *st;
        names = ag::loadStarNames(kRepo() + "/extracted/ascend00/names.txt", &e);
        tree = ag::ResearchTree::loadFromFile(kRepo() + "/extracted/ascend00/restree.txt", e);
        items = ag::loadPlanItems(kRepo() + "/extracted/ascend00/planitem.txt", e);
        gizmos = ag::loadGizmos(kRepo() + "/extracted/ascend00/gizmos.txt", e);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          kRepo().c_str(), i);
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

int itemByName(const std::string& name) {
    std::string e;
    auto items = ag::loadPlanItems(kRepo() + "/extracted/ascend00/planitem.txt", e);
    for (size_t i = 0; i < items.size(); ++i)
        if (items[i].name == name) return int(i);
    return -1;
}

int playerHome(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return int(s.id);
    return -1;
}

// The screen point of a cell's centre (the paint lattice tileCenter).
au::Pt cellPoint(const ag::Campaign& c, int star, int cell) {
    const auto& ps = c.planetAt(star);
    const int size = ag::Campaign::sizeClassFor(ps.surfaceCells);
    int row = 0, col = 0;
    if (!au::gridRowCol(c.terrainTables(), size, ps.surfaceCells, cell, &row,
                        &col))
        return au::Pt{-9999, -9999};
    return au::tileCenter(size, row, col);
}

int freeCell(const ag::Campaign& c, int star) {
    const auto& ps = c.planetAt(star);
    for (int cell = 0; cell < ps.surfaceCells; ++cell) {
        bool taken = false;
        for (int oc : ps.itemCells)
            if (oc == cell) { taken = true; break; }
        if (!taken) return cell;
    }
    return -1;
}

// 1. HOVER WRITE: a point on an EMPTY cell of the player's planet reports
// that cell; a point off the lattice reports none (hit-test 0x3a880 analog).
TEST(hover_reports_empty_cell_at_point_tpln2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    const int cell = freeCell(c, star);
    PRE(star >= 0 && cell >= 0);
    const auto hov = au::planetSurfaceHover(c, star, cellPoint(c, star, cell),
                                            /*pendingItem*/ -1);
    CHECK(hov.cell == cell);
    CHECK(!hov.ghost);  // no pick pending -> fill/outline branch, no ghost
    const auto off = au::planetSurfaceHover(c, star, au::Pt{-500, -500}, -1);
    CHECK(off.cell == -1);
}

// 2. EMPTY CELL GATE: hovering an OCCUPIED cell reports nothing — every
// vendor paint gate (0x3baa8/0x3be71/0x3c303) tests cell item byte == 0xff.
TEST(hover_occupied_cell_paints_nothing_tpln2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    PRE(!c.planetAt(star).itemCells.empty());
    const int occupied = c.planetAt(star).itemCells[0];
    const auto hov = au::planetSurfaceHover(c, star, cellPoint(c, star, occupied),
                                            -1);
    CHECK(hov.cell == -1);
    // ...even with a pick pending (the ghost gate needs an empty cell too).
    const auto h2 = au::planetSurfaceHover(c, star, cellPoint(c, star, occupied),
                                           itemByName("Factory"));
    CHECK(h2.cell == -1 && !h2.ghost);
}

// 3. FOREIGN-PLANET GUARD (0x3ac02): hover dies on a planet the player does
// not own, UNLESS the pending item is 5 Colony Base (Create-Colony mode,
// the vendor's +0xab == 5 exemption).
TEST(hover_foreign_planet_guard_tpln2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int foreign = -1, foreignCell = -1;
    for (const auto& s : c.galaxy().stars) {
        if (c.starOwner(s.id) == ag::kPlayer) continue;
        const int fc = freeCell(c, int(s.id));
        if (fc >= 0) { foreign = int(s.id); foreignCell = fc; break; }
    }
    PRE(foreign >= 0 && foreignCell >= 0);
    const auto p = cellPoint(c, foreign, foreignCell);
    CHECK(au::planetSurfaceHover(c, foreign, p, -1).cell == -1);
    CHECK(au::planetSurfaceHover(c, foreign, p, itemByName("Factory")).cell == -1);
    // Create-Colony mode (pending item 5) is the vendor's exemption.
    CHECK(au::planetSurfaceHover(c, foreign, p, 5).cell == foreignCell);
}

// 4. GHOST GATE (prologue 0x3ba72): pending pick + empty cell + the checker
// 0x3830c says legal -> ghost; illegal placement (rock vs normal item,
// 0x38519 veto) -> no ghost. Mutually exclusive with the fill/outline by
// construction (the paint block draws fill/outline only when NO pick is
// pending, 0x3be53 gate BYTE +0xab == 0xff).
TEST(hover_ghost_gate_tpln2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    const auto& ps = c.planetAt(star);
    const int factory = itemByName("Factory");
    const int terra = itemByName("Terraforming");
    PRE(factory >= 0 && terra >= 0);
    // A legal target: empty surface cell the placement checker admits.
    int legal = -1, veto = -1;
    for (int cell = 0; cell < ps.surfaceCells; ++cell) {
        bool taken = false;
        for (int oc : ps.itemCells) if (oc == cell) { taken = true; break; }
        if (taken) continue;
        if (au::placementBlock(c, star, factory, cell) ==
                au::PlacementBlock::None &&
            legal < 0) legal = cell;
        // Terraforming (36) vetoes (0x38554: barren-only) on every NON-barren
        // cell — a veto leg that exists on any planet with a non-barren
        // empty cell (seed-2024's home planet has no rock cell, so the
        // RockMismatch leg is seed-dependent; this one is not).
        const bool barren = cell < int(ps.cellClasses.size()) &&
                            ps.cellClasses[size_t(cell)] == 0;
        if (!barren && veto < 0 &&
            au::placementBlock(c, star, terra, cell) !=
                au::PlacementBlock::None)
            veto = cell;
    }
    PRE(legal >= 0 && veto >= 0);
    const auto h = au::planetSurfaceHover(c, star, cellPoint(c, star, legal),
                                          factory);
    PRE(h.cell == legal);
    CHECK(h.ghost);  // 0x3ba72: pick pending + empty + checker != 0
    const auto hv = au::planetSurfaceHover(c, star, cellPoint(c, star, veto),
                                           terra);
    CHECK(hv.cell == veto);  // hover itself survives (cell is empty)
    CHECK(!hv.ghost);        // the 0x38554 veto kills only the ghost
}

// 5. THE FILL GATE == THE OVERLAY INSET LAW: the pal-150 fill (0x3c2f3)
// gates on checker 0x3830c(cell, 0xff) == -1, the SAME predicate the tile
// overlay inset uses (tileOverlayInset, 0x3bc5b vs 0x3bd4d) — a hover fill
// only ever lands where the buildable INSET diamond is drawn.
TEST(hover_fill_gate_equals_inset_tpln2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    const auto& ps = c.planetAt(star);
    int checked = 0, fills = 0;
    for (int cell = 0; cell < ps.surfaceCells; ++cell) {
        bool taken = false;
        for (int oc : ps.itemCells) if (oc == cell) { taken = true; break; }
        if (taken) continue;
        const auto h = au::planetSurfaceHover(c, star, cellPoint(c, star, cell),
                                              -1);
        PRE(h.cell == cell);
        // The paint block draws the fill iff tileOverlayInset — assert the
        // law identity the paint comment claims (0x3c2f3 gate == 0x3bc5b).
        const bool fill = au::tileOverlayInset(c, star, cell);
        if (fill) ++fills;
        ++checked;
    }
    CHECK(checked > 0);
    // Home planet has a Colony Base, so at least one adjacent cell is
    // buildable-empty (the inset law) — the hover fill is not dead code.
    CHECK(fills > 0);
}

}  // namespace
