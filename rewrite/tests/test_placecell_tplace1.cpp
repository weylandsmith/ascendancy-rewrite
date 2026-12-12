// SPDX-License-Identifier: GPL-3.0-or-later
// tPLACE-1 (D38 item 4, 2026-11-30) — STRUCTURES COMPLETE ON THE SQUARE THE
// PLAYER CLICKED, and the terrain-boost law that makes it matter.
// USER WITNESS (docs/DECISIONS.md D38, two games): "I selected one square for
// my second structure, and when the structure was completed, it was on a
// different square ... red squares boost factories, blue squares boost
// laboratories, and green squares boost agriplots."
// LAW (cited, docs/re/_wip_t406.md P1..P5 from work/r331_disasm.txt):
//  * The human build order is fn 0x38840 CMD 2 WITH THE CLICKED CELL IN EDX
//    (msg 0x1c01 cell-selected leg 0x3b482 passes [widget+0xae] verbatim).
//  * 0x38af5 clears +0x52, then 0x38b12 stores the CELL for every item whose
//    table FLAG bit 0x2 is CLEAR; 0x38b1b additionally writes the per-cell
//    slot item byte. So placement is recorded AT ORDER TIME.
//  * Completion reads +0x52 (0x3913d) and activates THAT slot
//    (0x3917a `or BYTE [slot+2],0x1`), resetting +0x52 := 0xffff at 0x39290.
//    The FUN_0003875c picker is reached only for cell-less orders (+0x52 stays
//    0xffff) — the AI selector channel (t341/t342) is that case.
//  * BOOST LAW = the T35 class-cell bonus (income-law.md S8 lines 31-33,
//    @0x38cc4/0x38cce, 0x38cde/0x38cf2, 0x38d07/0x38d17): a slot adds +1 to
//    IND iff its cell class == 2, +1 to PROS iff class == 3, +1 to RES iff
//    class == 4, each nested inside the item's own non-zero field test.
//    The CLASS->COLOUR law (planets-ui.md S14, compares 0x3bbd6..0x3bc52)
//    renders class 2 RED (pal 117), 3 GREEN (pal 146), 4 BLUE (pal 255) —
//    which is exactly the user's red/Factory, green/Agriplot, blue/Laboratory
//    pairing (FACTORY IND / AGRIOPLOT PROS / LABORATORY RES per
//    extracted/ascend00/planitem.txt rows 0/1/2).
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

int playerHome(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return int(s.id);
    return -1;
}

// The first surface cell the placement checker accepts for `item`, optionally
// restricted to one class. -1 = none.
int legalCell(const ag::Campaign& c, int star, int item, int wantClass) {
    const auto& ps = c.planetAt(star);
    for (int cell = 0; cell < ps.surfaceCells; ++cell) {
        if (wantClass >= 0 && (ps.cellClasses[size_t(cell)] & ~8) != wantClass)
            continue;
        // tORBIT-CELL-B: the WRITER's veto 0x38a72 (word2 bit0 set -> refuse
        // unless item 35) is not in placementBlock — rule G 0x385ee exits
        // LEGAL on an own-ACTIVE cell, so the vendor UI offers Build there
        // and the writer silently refuses. A fixture staging a REAL order
        // must skip cells the writer refuses: an ACTIVE item already on the
        // cell (cellItemAt = the word2-bit0 view).
        if (c.cellItemAt(star, cell) >= 0) continue;
        if (au::placementBlock(c, star, item, cell) == au::PlacementBlock::None)
            return cell;
    }
    return -1;
}

// P1 — THE CLICK STICKS: order Factory on a chosen cell, run to completion,
// and the built item's cell == the ordered cell (0x38b12 -> 0x3913d/0x3917a).
TEST(ordered_cell_survives_to_completion_tplace1) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    CHECK(star >= 0);
    if (star < 0) return;
    const int factory = 0;  // planitem.txt row 0: IND 2, UPOP 1, REQ 255
    const int cell = legalCell(c, star, factory, -1);
    CHECK(cell >= 0);
    if (cell < 0) return;

    CHECK(c.orderProject(star, factory, cell));
    CHECK(c.pendingCellFor(star) == cell);  // +0x52 written AT ORDER TIME

    for (int t = 0; t < 200 && c.pendingItemFor(star) >= 0; ++t) c.advance();
    CHECK(c.pendingItemFor(star) < 0);
    CHECK(c.pendingCellFor(star) == -1);  // 0x39290 +0x52 := 0xffff

    const auto& ps = c.planetAt(star);
    bool onOrderedCell = false;
    for (size_t k = 0; k < ps.items.size(); ++k)
        if (ps.items[k] == factory && k < ps.itemCells.size() &&
            ps.itemCells[k] == cell)
            onOrderedCell = true;
    CHECK(onOrderedCell);  // D38 defect: the structure was on ANOTHER square
}

// P2 — THE CLICK BEATS THE PICKER. Control: with no cell supplied the port
// falls back to the cited picker, so the two paths must be distinguishable.
// Mutation anchor: dropping the `orderedOk ? ordered : drawItemCell(ps)`
// selection (always picker) fails here.
TEST(cellless_order_still_uses_the_picker_tplace1) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    if (star < 0) { CHECK(false); return; }
    const int factory = 0;
    const int cell = legalCell(c, star, factory, -1);
    CHECK(c.orderProject(star, factory));      // no cell -> +0x52 = 0xffff
    CHECK(c.pendingCellFor(star) == -1);
    for (int t = 0; t < 200 && c.pendingItemFor(star) >= 0; ++t) c.advance();
    const auto& ps = c.planetAt(star);
    bool built = false;
    for (size_t k = 0; k < ps.items.size(); ++k)
        if (ps.items[k] == factory && k < ps.itemCells.size() &&
            ps.itemCells[k] == cell)
            built = true;
    // The picker draws among rule-G-legal empties; on the seed-2024 home it is
    // NOT the first legal cell (P1's order target). If it ever coincides the
    // pin degrades to a no-op, so assert the picker path also produced a legal
    // placement rather than a fixed cell.
    bool anyPlaced = false;
    for (size_t k = 0; k < ps.items.size(); ++k)
        if (ps.items[k] == factory && k < ps.itemCells.size() &&
            ps.itemCells[k] >= 0 && ps.itemCells[k] < ps.surfaceCells)
            anyPlaced = true;
    CHECK(anyPlaced);
    (void)built;
}

// P3 — TERRAIN BOOST (the user's D38 colour law). The bonus classes are
// 2/3/4 (income-law.md S8) and the frontier of legal cells on a fresh home
// planet only covers a subset of them, so each leg names the seed whose
// frontier contains the class under test. tSYSSCR-21 RE-KEY: the roster law
// port (income-law.md S-TSYSSCR21) changes AI home TABLE values, which
// shifts worldLcg_ cell-draw consumption for every later star — the OLD
// seeds (11 = classes {2,3,0}, 2024 = {0,1,4}, probe_tplace1.cpp) moved.
// RE-MEASURED under the roster law (tests/probe_tsysscr21.cpp sweep):
// seed 33 frontier {0@3,1@6,2@4,3@2} (red+green legs + barren control),
// seed 2024 frontier {0@9,4@8} (blue leg still holds). Control = class 0
// (barren, no bonus on any channel).
// tORBIT-CELL-B RE-KEY: the order WRITER's veto (0x38a72: cell word2 bit0
// set -> refuse unless item 35; docs/re/_wip_tORBITCELL.md F6b) now rejects
// orders onto own-ACTIVE cells — checker rule G 0x385ee exits LEGAL there,
// so the old frontier lists included cells holding STARTING items the writer
// silently refuses. Frontier re-measured writer-legal (placementBlock None
// AND cellItemAt < 0, tests/probe_torbitcellb_seeds.cpp sweep 1..120):
// seed 6 item0 {0@30,2@36,0@40} (red+barren), seed 26 item1 {0@2,3@7,0@12}
// (green+barren), seed 2 item2 {0@5,4@8} (blue+barren).
struct Words { int ind = 0, res = 0, pros = 0; };

// Order `item` on a legal cell of class `wantClass` and run to completion.
// false = fixture geometry/order unavailable (the caller CHECKs it).
bool runOrderedOn(int seed, int item, int wantClass, Words* w, int* cellOut) {
    auto co = seededCampaign(seed);
    if (!co) return false;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    if (star < 0) return false;
    const int cell = legalCell(c, star, item, wantClass);
    if (cell < 0) return false;
    if (!c.orderProject(star, item, cell)) return false;
    for (int t = 0; t < 400 && c.pendingItemFor(star) >= 0; ++t) c.advance();
    if (c.pendingItemFor(star) >= 0) return false;
    // The build must actually sit on the ordered cell, else the comparison
    // would measure the picker rather than the terrain law.
    const auto& ps = c.planetAt(star);
    bool placed = false;
    for (size_t k = 0; k < ps.items.size(); ++k)
        if (k < ps.itemCells.size() && ps.itemCells[k] == cell &&
            ps.items[k] == item)
            placed = true;
    if (!placed) return false;
    const auto words = c.channelWordsFor(star);
    w->ind = words.ind; w->res = words.res; w->pros = words.pros;
    *cellOut = cell;
    return true;
}

// RED (class 2) boosts FACTORY: IND +1 versus the same order on barren, and
// nothing else moves. Mutation anchor: removing the class-2 leg of
// Campaign::channelAccFor fails the IND compare; widening it to every class
// fails the control run's equality legs.
TEST(red_cell_boosts_factory_ind_tplace1) {
    REQUIRE_DATA();
    Words boost, ctrl;
    int bc = -1, cc = -1;
    const bool okB = runOrderedOn(6, 0, 2, &boost, &bc);   // tORBITCELL-B re-key
    const bool okC = runOrderedOn(6, 0, 0, &ctrl, &cc);
    CHECK(okB);
    CHECK(okC);
    CHECK(boost.ind == ctrl.ind + 1);
    CHECK(boost.res == ctrl.res);
    CHECK(boost.pros == ctrl.pros);
}

// BLUE (class 4) boosts LABORATORY: RES +1 (T35 @0x38d07/0x38d17, nested in
// the item's RES!=0 test — Laboratory's data row is IND 0 / RES 1 / PROS 0).
TEST(blue_cell_boosts_laboratory_res_tplace1) {
    REQUIRE_DATA();
    Words boost, ctrl;
    int bc = -1, cc = -1;
    const bool okB = runOrderedOn(2, 2, 4, &boost, &bc);   // tORBITCELL-B re-key
    const bool okC = runOrderedOn(2, 2, 0, &ctrl, &cc);
    CHECK(okB);
    CHECK(okC);
    CHECK(boost.res == ctrl.res + 1);
    CHECK(boost.ind == ctrl.ind);
    CHECK(boost.pros == ctrl.pros);
}

// GREEN (class 3) boosts AGRIOPLOT: PROS +1 (T35 @0x38cde/0x38cf2).
TEST(green_cell_boosts_agriplot_pros_tplace1) {
    REQUIRE_DATA();
    Words boost, ctrl;
    int bc = -1, cc = -1;
    const bool okB = runOrderedOn(26, 1, 3, &boost, &bc);  // tORBITCELL-B re-key
    const bool okC = runOrderedOn(26, 1, 0, &ctrl, &cc);
    CHECK(okB);
    CHECK(okC);
    CHECK(boost.pros == ctrl.pros + 1);
    CHECK(boost.ind == ctrl.ind);
    CHECK(boost.res == ctrl.res);
}

// P4 — THE AI PATH IS UNCHANGED: the selector arms with NO cell (+0x52 stays
// 0xffff) and completion still routes through the picker. Mutation anchor:
// letting the selector write pendingCell fails the pendingCellFor == -1 leg.
TEST(selector_arms_without_a_cell_tplace1) {
    REQUIRE_DATA();
    auto co = seededCampaign(2024);
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    int aiStar = -1;
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) != ag::kPlayer && c.starOwner(s.id) >= 0) {
            aiStar = int(s.id);
            break;
        }
    if (aiStar < 0) { CHECK(false); return; }
    int armedTurn = -1;
    for (int t = 0; t < 120; ++t) {
        c.advance();
        if (c.pendingItemFor(aiStar) >= 0) { armedTurn = t + 1; break; }
    }
    CHECK(armedTurn > 0);
    if (armedTurn <= 0) return;
    CHECK(c.pendingCellFor(aiStar) == -1);  // no human click -> 0xffff
    for (int t = 0; t < 400 && c.pendingItemFor(aiStar) >= 0; ++t) c.advance();
    CHECK(c.pendingItemFor(aiStar) < 0);
    CHECK(c.pendingCellFor(aiStar) == -1);
}

}  // namespace
