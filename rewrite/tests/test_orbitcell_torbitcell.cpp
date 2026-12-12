// SPDX-License-Identifier: GPL-3.0-or-later
// tORBIT-CELL (OQ-PLNSCR orbitCell seam, docs/re/_wip_tORBITCELL.md) — THE
// CELL <-> SHIP BINDING IS CELL-KEYED ON BOTH ENDS, NOT FIRST-MATCH.
//
// VENDOR LAW (disasm work/r331_disasm.txt, all cited in _wip_tORBITCELL.md):
//  F1  The binding is a FIELD OF THE PLANET'S ORBITAL SLOT, not of the ship:
//      slot u32 = {byte0 class, byte1 item id, word2}; for an item-23 (Ship)
//      slot word2 = (ship record index << 8) | active bits.
//        getter 0x396cc  0x396f2 `mov ax,WORD[esi+eax*4+0x2]; sar 8; and 0x7f`
//                        -> idx; returns 0x3a095 + idx*0x162
//        setter 0x39760  0x397fa/0x39806 word2 = (word2 & 0xff) | (idx << 8),
//                        asserted ORBITAL-ONLY (0x39780 `cmp si,[ecx+0x18]`
//                        jae -> reporter 0x40f)
//      The ship record itself stores only kind +0x58 and parent +0x59.
//  F2  MEASURED (scripts/tORBITCELL1_vendor_binding.py, 220 banked saves +
//      20 live turn-1086 saves): every one of 1280 kind-3 (orbiting) ships is
//      named by its PARENT PLANET's item-23 slot marker (back-link 1280
//      found / 0 missing); marker!=0 && word2 bit0 set == 1280 == the kind-3
//      count; marker!=0 && bit0 clear == 440 == the kind-1 (under
//      construction) count; ZERO item-23 slots anywhere lack a marker.
//  F4  RELEASE IS CELL-KEYED. Leave-orbit 0x49d30 kind-3 leg: 0x49d6a reads
//      the CELL NUMBER, 0x49d8d resolves it back through 0x396cc, 0x49d92
//      ASSERTS it is this ship (reporter msg 0x297 @0x8517f), and only then
//      0x49de0 frees THAT cell's item byte. Abandon takes the same route:
//      0x3d856 loads the hovered cell, 0x3d862 call 0x396cc, 0x3d867 call
//      0x49d2c (the ship death handler) on THAT cell's ship.
//  MEASURED THAT FIRST-MATCH IS WRONG ON REAL DATA: work/r1/playcap/save/
//      41.sav (the user's turn-1086 game) planet member 0x26f095 hosts THREE
//      orbiters at cells 73/75/76 with markers 25/3/31, and
//      work/r1/bank-play-20261111/41.sav planet 0x270d69 hosts three at
//      73/74/75 (markers 32/33/5). A first-match release frees a DIFFERENT
//      ship's cell.
//
// PORT DEFECT THIS PIN REGRESSES: Campaign::shipLeaveOrbit freed the FIRST
// item-23 entry of the planet (ignoring ShipInTransit::orbitCell) and
// abandonCell erased the FIRST orbiter at the star. Both now key on the cell,
// like 0x49de0 / 0x3d862.
//
// MUTATION ANCHORS (scripts/tORBITCELL_mutate.sh):
//   M1 shipLeaveOrbit back to first-item-23-match        -> P1 FAILS
//   M2 abandonCell back to first-orbiter-at-star         -> P3 FAILS
//   M3 orbitalShipForCell ignores orbitCell (star only)  -> P2 FAILS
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
    cfg.freeForAll = false;
    ag::MapConfig mc;
    mc.seed = seed;
    ag::Galaxy g = ag::MapGenerator(mc, stats, names).generate();
    if (g.stars.empty()) return std::nullopt;
    std::string err;
    auto camp = std::make_optional<ag::Campaign>(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty()) return std::nullopt;
    return camp;
}

int playerHome(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return int(s.id);
    return -1;
}

// Stage the measured multi-orbiter state (the user's turn-1086 planet hosts
// three orbiters at three ring cells): two item-23 SLOT ENTRIES on distinct
// ring cells, plus the two orbiters whose orbitCell names them. Cell A is the
// LOW cell so that a first-match release takes A while the vendor's cell-keyed
// release takes the cell the departing ship actually names.
// The Campaign must OUTLIVE the fixture (the optional is the owner — handing
// back a pointer into a destroyed local is a use-after-free, which is exactly
// what the first draft of this pin did).
struct Fixture {
    int star = -1;
    int cellA = -1;   // orbiter A's cell (the first-match victim)
    int cellB = -1;   // the orbiter we release
    int shipId = 23;
};

// Returns the staged campaign, or nullopt when the vendor tables/galaxy are
// unavailable (the caller returns = SKIP, never a fake pass).
std::optional<ag::Campaign> makeFixture(Fixture& f, int seed = 2024) {
    auto co = seededCampaign(seed);
    if (!co) return std::nullopt;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    if (star < 0) return std::nullopt;
    const int shipId = c.itemByName("Ship");
    if (shipId != 23) return std::nullopt;  // table drift: skip, never fake
    const int surf = c.planetAt(star).surfaceCells;
    ag::ShipInTransit a;
    a.owner = ag::kPlayer; a.from = star; a.target = star;
    a.orbitStar = star; a.orbitCell = surf + 0;
    ag::ShipInTransit b = a;
    b.orbitCell = surf + 2;
    c.setOrbitersForTest({a, b});
    // The two ring slots the vendor would carry the markers in.
    c.addItemAtCellForTest(star, shipId, surf + 0);
    c.addItemAtCellForTest(star, shipId, surf + 2);
    f.star = star; f.cellA = surf + 0; f.cellB = surf + 2; f.shipId = shipId;
    return co;
}

int cellHolds(const ag::Campaign& c, int star, int cell) {
    return c.cellItemAt(star, cell);
}
}  // namespace

// P1 — LEAVE-ORBIT FREES THE CELL THE SHIP NAMES, NOT THE FIRST SHIP SLOT
// (0x49de0 keyed by the cell read at 0x49d6a, asserted by 0x49d92). With two
// orbiters on cells A and B, releasing the B-orbiter must free B and LEAVE A
// occupied: the pre-fix first-match code freed A.
TEST(leave_orbit_frees_the_named_cell_not_the_first_torbitcell) {
    REQUIRE_DATA();
    Fixture f;
    auto co = makeFixture(f);
    if (!co) return;
    ag::Campaign& c = *co;
    CHECK(c.orbiters().size() == 2);
    CHECK(cellHolds(c, f.star, f.cellA) == f.shipId);
    CHECK(cellHolds(c, f.star, f.cellB) == f.shipId);
    // index 1 = the orbiter on cellB (setOrbitersForTest preserved order).
    // If the fixture ever drifts, this CHECK fails and the mutation pin below
    // would test nothing — so assert the staging, then act on it.
    CHECK(c.orbiters()[1].orbitCell == f.cellB);
    if (c.orbiters()[1].orbitCell != f.cellB) return;
    CHECK(c.shipLeaveOrbit(1));
    // THE CELL THE SHIP NAMED IS THE ONE FREED (0x49de0).
    CHECK(cellHolds(c, f.star, f.cellB) == -1);
    // AND THE OTHER SHIP'S CELL SURVIVES — a first-match release frees this
    // one instead, orphaning the departed ship's own cell.
    CHECK(cellHolds(c, f.star, f.cellA) == f.shipId);
    CHECK(c.orbiters().size() == 1);
    CHECK(c.orbiters()[0].orbitCell == f.cellA);
    CHECK(c.fleet().size() == 1);
}

// P2 — THE PAINT RESOLVES THE ORBITER BY CELL (0x396cc: cell -> marker ->
// record), so after the B-orbiter departs cell B draws NO ship (falls to the
// item arm) and cell A still resolves its own orbiter. Before the fix both
// cells resolved the surviving orbiter only if its orbitCell matched, so this
// also pins that the surviving record keeps its own cell.
TEST(orbital_ship_for_cell_resolves_by_cell_torbitcell) {
    REQUIRE_DATA();
    Fixture f;
    auto co = makeFixture(f);
    if (!co) return;
    ag::Campaign& c = *co;
    const int kA = f.cellA - c.planetAt(f.star).surfaceCells;
    const int kB = f.cellB - c.planetAt(f.star).surfaceCells;
    CHECK(au::orbitalShipForCell(c, f.star, kA) == 0);
    CHECK(au::orbitalShipForCell(c, f.star, kB) == 1);
    // A third, EMPTY ring cell resolves to nothing (no first-match fallback).
    CHECK(au::orbitalShipForCell(c, f.star, kA + 1) == -1);
    CHECK(c.shipLeaveOrbit(1));
    CHECK(au::orbitalShipForCell(c, f.star, kB) == -1);
    CHECK(au::orbitalShipForCell(c, f.star, kA) == 0);
}

// P3 — ABANDON KILLS THE CELL'S OWN SHIP (0x3d856 loads the hovered cell,
// 0x3d862 call 0x396cc resolves THAT cell's ship, 0x3d867 runs the death
// handler 0x49d2c on it). Abandoning cell B must erase the B orbiter and keep
// the A orbiter alive; the pre-fix code erased the first orbiter at the star.
TEST(abandon_cell_kills_the_cells_own_ship_torbitcell) {
    REQUIRE_DATA();
    Fixture f;
    auto co = makeFixture(f);
    if (!co) return;
    ag::Campaign& c = *co;
    // Item 23's planitem MPOP is 0 (row 23 "0 0 0 0 1 20 1"), so the 0x389e1
    // refusal gate mpop > cap - pop cannot fire; no pop staging needed.
    CHECK(c.abandonCell(f.star, f.cellB));
    CHECK(c.orbiters().size() == 1);
    CHECK(c.orbiters()[0].orbitCell == f.cellA);   // the OTHER ship survives
    CHECK(cellHolds(c, f.star, f.cellB) == -1);
    CHECK(cellHolds(c, f.star, f.cellA) == f.shipId);
}
