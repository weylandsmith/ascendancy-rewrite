// SPDX-License-Identifier: GPL-3.0-or-later
// tPLN2-4 D43-4 XENO DIG RUINS GATE (D43 planet item 4: "Xeno
// Archeological Dig is offered ORBITAL but is a PLANET project gated on
// Xenoarchaeological Ruins present").
//
// VENDOR LAW (checker FUN_0003830c, work/r331_disasm.txt, cited
// docs/re/_wip_tPLN2-4.md T3..T5):
//  - RULE C 0x384db guard `cmp dl,0x1e / ja 0x38519`: items > 30 SKIP the
//    surface/orbital XOR — dig (38) is NOT forced orbital by rule C, and the
//    slot-cap exit 0x3843a (bx >= WORD[rec+0x1a]) runs rules A..G for RING
//    slot indices too (ring = [surf, surf+10) of the same stride-4 array).
//  - RULE D 0x38519: veto iff (slot byte0 & 8) != (item == 0x26). MEASURED
//    (scripts/tPLN24_dig_offer.py, 48 saves / 5790 ring slots): ring byte0
//    == class 1 (bit3 CLEAR) in every slot of every save, so rule D VETOES
//    dig on EVERY orbital slot and is a no-op for every other item there.
//    Corpus witness: the only 3 item-38 records (t340-shieldc slot 62 of a
//    73-cell planet) sit on byte0 == 9 (class 1 + RUINS bit) on a SURFACE
//    slot. Ruins bit writer: 0x37f77 (1/7 planet draw, port
//    campaign.cpp cls[..] |= 8).
//  - CELL-LESS LIST OPEN (bx == 0xffff, PLBUILD param1==1 law 0x3b70d): the
//    slot-cap exit skips rules A..G entirely — dig shows on the REQUIRES(6)
//    + free-pop legs alone, ruins or not (the port's armedCell < 0 path).
//  - RULE G adjacency applies to dig (exemptions 0x385f6/0x385ff are items
//    5/35 only), so a dig cell needs an ACTIVE neighbour like any structure.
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

constexpr int kDig = 38;        // Xeno^Archeological^Dig (planitem.txt row 38)
constexpr int kFactory = 0;     // adjacency neighbour
constexpr int kOrbitalDocks = 24;  // orbital item (>= 22, ring-legal)

inline const std::string& kRepoDir() {
    static const std::string s = ASCENDANCY_SOURCE_DIR;
    return s;
}

std::optional<ag::Campaign> seededCampaign(int seed) {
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

int playerHome(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return int(s.id);
    return -1;
}

// First player-home ruins cell (byte0 & 8) whose 4-neighbourhood holds at
// least one valid NON-ruins surface cell for the adjacency partner. Scans
// seeds 1..200; terrain draw is deterministic per seed, so the caller
// re-derives the same fixture from the seed it got back.
struct RuinsFixture {
    int seed = -1, star = -1, ruinsCell = -1, neighbour = -1, surface = 0;
};

bool scanRuins(ag::Campaign& c, RuinsFixture& f) {
    const int star = playerHome(c);
    if (star < 0) return false;
    const auto& ps = c.planetAt(star);
    const int surf = ps.surfaceCells;
    const int size = ag::Campaign::sizeClassFor(surf);
    if (size < 0) return false;
    for (int cell = 0; cell < surf && cell < int(ps.cellClasses.size()); ++cell) {
        if (!(ps.cellClasses[size_t(cell)] & 8)) continue;
        int row = 0, col = 0;
        if (!au::gridRowCol(c.terrainTables(), size, surf, cell, &row, &col))
            continue;
        const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, -1, 1};
        for (int d = 0; d < 4; ++d) {
            const int nb =
                au::gridCellFor(c.terrainTables(), size, row + dr[d], col + dc[d]);
            if (nb >= 0 && nb < surf && nb != cell &&
                !(ps.cellClasses[size_t(nb)] & 8)) {
                f.star = star;
                f.ruinsCell = cell;
                f.neighbour = nb;
                f.surface = surf;
                return true;
            }
        }
    }
    return false;
}

// Scan seeds 1..200 for a player home with a usable ruins cell; the terrain
// draw is deterministic per seed, so the caller rebuilds the winning seed and
// re-derives the fixture on its OWN campaign (Campaign is not movable).
// Returns the seed (-1 none); f is filled from the rebuilt campaign.
int findRuinsSeed() {
    for (int seed = 1; seed <= 200; ++seed) {
        auto co = seededCampaign(seed);
        if (!co) return -2;  // data missing
        RuinsFixture probe;
        if (scanRuins(*co, probe)) return seed;
    }
    return -1;
}

// P1 — DIG IS LEGAL ON A RUINS SURFACE CELL (with the rule-G active
// neighbour) AND REFUSED ON EVERY NON-RUINS SURFACE CELL (rule D XOR).
TEST(dig_ruins_gate_surface_tpln24) {
    REQUIRE_DATA();
    const int seed = findRuinsSeed();
    CHECK(seed > 0);
    auto co = seed > 0 ? seededCampaign(seed) : std::nullopt;
    if (!co) return;
    ag::Campaign& c = *co;
    RuinsFixture f;
    CHECK(scanRuins(c, f));  // deterministic: same seed, same fixture
    if (f.ruinsCell < 0) return;
    c.addItemAtCellForTest(f.star, kFactory, f.neighbour);  // rule-G partner
    CHECK(au::placementBlock(c, f.star, kDig, f.ruinsCell) ==
          au::PlacementBlock::None);  // 0x38519 pass: ruins == (item==38)
    const auto& ps = c.planetAt(f.star);
    for (int cell = 0; cell < f.surface; ++cell) {
        if (cell == f.ruinsCell || cell == f.neighbour) continue;
        if (ps.cellClasses[size_t(cell)] & 8) continue;  // other ruins cells
        CHECK(au::placementBlock(c, f.star, kDig, cell) !=
              au::PlacementBlock::None);  // rule D vetoes non-ruins cells
    }
}

// P2 — THE D43-4 DEFECT PIN: dig is REFUSED ON EVERY ORBITAL SLOT. Ring
// byte0 == class 1 bit3-CLEAR (measured 5790/5790), so rule D vetoes dig
// there; rule C does NOT skip it away (item 38 > 30 skips only rule C).
// Pre-fix the port skipped rule D for ring cells and OFFERED dig orbital.
TEST(dig_refused_on_every_ring_slot_tpln24) {
    REQUIRE_DATA();
    const int seed = findRuinsSeed();
    CHECK(seed > 0);
    auto co = seed > 0 ? seededCampaign(seed) : std::nullopt;
    if (!co) return;
    ag::Campaign& c = *co;
    RuinsFixture f;
    CHECK(scanRuins(c, f));  // deterministic: same seed, same fixture
    if (f.ruinsCell < 0) return;
    const auto& ps = c.planetAt(f.star);
    int checked = 0;
    for (int cell = f.surface;
         cell < f.surface + 10 && cell < int(ps.cellClasses.size()); ++cell) {
        CHECK(au::placementBlock(c, f.star, kDig, cell) ==
              au::PlacementBlock::RockMismatch);
        ++checked;
    }
    CHECK(checked == 10);
}

// P3 — NON-DIG ITEMS UNCHANGED BY THE RULE-D WIDENING: an orbital item on a
// ring slot still passes rule D (bit3 clear == item!=38) and rule C (item >=
// 22 on ring), while EVERY item is refused on a ruins cell (bit3 set !=
// item!=38) and a surface item still hits rule C on a ring slot.
TEST(non_dig_items_unaffected_tpln24) {
    REQUIRE_DATA();
    const int seed = findRuinsSeed();
    CHECK(seed > 0);
    auto co = seed > 0 ? seededCampaign(seed) : std::nullopt;
    if (!co) return;
    ag::Campaign& c = *co;
    RuinsFixture f;
    CHECK(scanRuins(c, f));  // deterministic: same seed, same fixture
    if (f.ruinsCell < 0) return;
    const int ring = f.surface;  // ring byte0 == 1 (class 1, bit3 clear)
    CHECK(au::placementBlock(c, f.star, kOrbitalDocks, ring) ==
          au::PlacementBlock::None);
    CHECK(au::placementBlock(c, f.star, kFactory, ring) ==
          au::PlacementBlock::SurfaceVsRing);  // rule C still vetoes
    CHECK(au::placementBlock(c, f.star, kFactory, f.ruinsCell) ==
          au::PlacementBlock::RockMismatch);   // rule D: ruins refuse non-dig
}

// P4 — LIST LEVEL (projectOptionsFor == the vendor 0x3b76a loop with the
// armed cell): cell-less open (bx=0xffff, the PLBUILD param1==1 law) shows
// dig on the REQUIRES+free-pop legs alone; a RING-armed open must NOT list
// dig (the user's defect); a RUINS-armed open (with rule-G partner) must.
TEST(dig_offer_list_arms_tpln24) {
    REQUIRE_DATA();
    const int seed = findRuinsSeed();
    CHECK(seed > 0);
    auto co = seed > 0 ? seededCampaign(seed) : std::nullopt;
    if (!co) return;
    ag::Campaign& c = *co;
    RuinsFixture f;
    CHECK(scanRuins(c, f));  // deterministic: same seed, same fixture
    if (f.ruinsCell < 0) return;
    c.setAllTechs(ag::kPlayer, true);  // dig REQUIRES row 6 (planitem row 38)
    c.setPopForTest(f.star, 8);        // free-pop leg clear for every row
    auto hasDig = [&](int armed) {
        for (const auto& o : au::projectOptionsFor(c, f.star, armed))
            if (o.item == kDig) return true;
        return false;
    };
    CHECK(hasDig(-1));                    // cell-less open: rules A..G skipped
    CHECK(!hasDig(f.surface));            // ring-armed: rule D vetoes (D43-4)
    c.addItemAtCellForTest(f.star, kFactory, f.neighbour);
    CHECK(hasDig(f.ruinsCell));           // ruins-armed: offered (rule G ok)
    for (int cell = 0; cell < f.surface; ++cell) {
        if (cell == f.ruinsCell || cell == f.neighbour) continue;
        if (c.planetAt(f.star).cellClasses[size_t(cell)] & 8) continue;
        CHECK(!hasDig(cell));             // non-ruins surface: vetoed
    }
}

}  // namespace
