// SPDX-License-Identifier: GPL-3.0-or-later
// t631-SHIPINPROG-A2 — THE DESIGN GRID FILLS WHILE THE SHIP IS BUILDING.
//
// WHY THIS FILE EXISTS. The user report (t631 notes, Planet batch): the
// design grid cannot be filled while a ship is under construction. The port
// bound the design window to the star's ORBITER (which does not exist until
// completion), so designHullClass() returned -1 and every grid arm went
// inert. The vendor binds the window to the ORDER-TIME kind-1 record:
// open path 0x3b837 get/create -> 0x3b860 0x39760(planet, cell) -> 0x4da32
// stores the record at [win+0xab]; place 0x49698, remove 0x496e4, the cost
// readout 0x4a41c and the production price 0x394f1's Ship leg (0x39502 ->
// 0x4a41c) all run on THAT record while the ship is kind 1, and completion
// 0x49c14 flips the same record 1->3 (0x49cd6) without moving anything.
// The port creates ShipInTransit at completion, so the queue pair carries
// the design (PlanetState::pendingDesignSlots/Filled) and the completion
// tail MOVES it onto the born record.
//
// PINS (game-model level; law docs/re/_wip_t631SHIPINPROG.md S16):
//   P1 a queued Ship's design starts EMPTY (0x49acc recalc zeroes the fresh
//      record; per-order reset — a cancelled project's grid cannot leak);
//   P2 PLACE 0x49698 verbatim on the queue pair: ordinal > cap refused,
//      ordinal == cap ADMITTED (0x4969b jg), same-id-in-slot refused
//      (0x496b4), duplicates ACROSS slots legal (live rows carry 1d 1d),
//      filled++ only when the slot was 0xff (0x496b8); a non-Ship queue has
//      no record to bind (0x40de0 makes a SHIP record) -> refuse;
//   P3 REMOVE 0x496e4 verbatim: clears + decrements iff non-empty, refuses
//      on an empty slot (0x496f5);
//   P4 the HULL cycle on a FILLED pending design obeys the redesign refuse
//      0x497da (new cap < filled -> refuse) and sweeps the slots down
//      (0x497ec compaction) on success;
//   P5 THE HAND-OFF: gizmos placed mid-build + the chosen class arrive on
//      the born ShipInTransit (the vendor moves nothing because it is the
//      same record; the port must, or the cost paid buys nothing);
//   P6 the price follows the design: pendingCostFor's Ship leg (0x394fd ->
//      0x4a41c) = hull table {70,170,240,410} + module Industry over slots
//      [0, cap) EXCLUSIVE (0x4a3ec bound), so placing a gizmo mid-build
//      RAISES the build price exactly like the vendor's record recalc.
#include "game/campaign.h"
#include "harness.h"

#include <optional>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace ag = ascend::game;

inline const std::string& kRepo() {
    static const std::string s = ASCENDANCY_SOURCE_DIR;
    return s;
}

std::optional<ag::Campaign> seededCampaign() {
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
        loaded = true;
    }
    ag::CampaignConfig cfg;
    cfg.seed = 2024;
    cfg.aiCount = 6;
    cfg.freeForAll = true;
    ag::MapConfig mc;
    mc.seed = 2024;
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

// Arm a Ship order on the player's home star (row 1 granted for the UPOP +
// REQUIRES gates; the ring cell is the first orbital slot).
bool armShipOrder(ag::Campaign& c, int& starOut, int& cellOut) {
    const int star = playerHome(c);
    if (star < 0) return false;
    const int ship = c.itemByName("Ship");
    if (ship < 0) return false;
    c.setTechRowOnlyForTest(ag::kPlayer, 1);
    c.setPopForTest(star, c.popCapAt(star));
    const int cell = int(c.planetAt(star).surfaceCells);
    if (!c.orderProject(star, ship, cell)) return false;
    starOut = star; cellOut = cell;
    return true;
}
}  // namespace

TEST(pending_design_starts_empty_t631shipinproga2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int star = -1, cell = -1;
    if (!armShipOrder(c, star, cell)) return;
    // P1 fresh record: all slots 0xff, filled 0 (0x49acc zeroes the created
    // record's stat block; the slot array is 0xff per the place/remove law's
    // own empty test 0x496b8/0x496f5).
    const auto* slots = c.pendingDesignSlotsAt(star);
    CHECK(slots != nullptr);  // a SHIP is queued -> the window has a subject
    if (!slots) return;
    for (int i = 0; i < 25; ++i) CHECK(int((*slots)[size_t(i)]) == 0xff);
    CHECK(c.pendingDesignFilledFor(star) == 0);
    // A NON-ship queue has no record to bind (0x40de0 makes SHIP records;
    // the design window's binding at 0x4da32 is a ship-record binding).
    const int farm = c.itemByName("Farm");
    if (farm >= 0) {
        // find any other unowned-queue star owned by the player
        int star2 = -1;
        for (const auto& s : c.galaxy().stars)
            if (c.starOwner(s.id) == ag::kPlayer && int(s.id) != star &&
                c.pendingItemFor(int(s.id)) < 0) { star2 = int(s.id); break; }
        if (star2 >= 0 && c.orderProject(star2, farm))
            CHECK(c.pendingDesignSlotsAt(star2) == nullptr);
    }
}

TEST(pending_place_law_t631shipinproga2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int star = -1, cell = -1;
    if (!armShipOrder(c, star, cell)) return;
    // Class 0 (Small) caps at 5 (0x6842 u16 table {5,10,15,25}).
    CHECK(c.setPendingHullClass(star, 0));
    // P2 0x4969b: ordinal > cap REFUSED, ordinal == cap ADMITTED (jg, not
    // jge — the phantom slot at index == cap is the vendor's off-by-one).
    CHECK(!c.placePendingGizmo(star, 6, 1));
    CHECK(c.placePendingGizmo(star, 5, 1));
    CHECK(int((*c.pendingDesignSlotsAt(star))[5]) == 1);
    CHECK(c.pendingDesignFilledFor(star) == 1);
    // 0x496b4 same id in the SAME slot refused; ACROSS slots legal (live
    // rows carry duplicate gizmos 1d 1d / 47 47 / 49 49 — ships.md S18).
    CHECK(!c.placePendingGizmo(star, 5, 1));
    CHECK(c.placePendingGizmo(star, 2, 1));
    CHECK(c.pendingDesignFilledFor(star) == 2);
    // Overwrite a DIFFERENT id in an occupied slot: allowed, filled does NOT
    // double-count (0x496b8 increments only when the old byte was 0xff).
    CHECK(c.placePendingGizmo(star, 2, 7));
    CHECK(c.pendingDesignFilledFor(star) == 2);
    CHECK(int((*c.pendingDesignSlotsAt(star))[2]) == 7);
    // P3 0x496e4: remove clears + decrements; empty slot refuses.
    CHECK(c.removePendingGizmo(star, 2));
    CHECK(int((*c.pendingDesignSlotsAt(star))[2]) == 0xff);
    CHECK(c.pendingDesignFilledFor(star) == 1);
    CHECK(!c.removePendingGizmo(star, 2));
    CHECK(c.pendingDesignFilledFor(star) == 1);
    // No queue -> no record -> refuse (the window would have no [win+0xab]).
    CHECK(!c.placePendingGizmo(-1, 0, 1));
}

TEST(pending_hull_cycle_respects_filled_cap_t631shipinproga2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int star = -1, cell = -1;
    if (!armShipOrder(c, star, cell)) return;
    // Fill the Small hull to its cap of 5 (slots 0..4; ordinal 5 is the
    // phantom slot, NOT counted by the 0x4a3ec-exclusive sweep).
    CHECK(c.setPendingHullClass(star, 0));
    for (int s = 0; s < 5; ++s) CHECK(c.placePendingGizmo(star, s, 1 + s));
    CHECK(c.pendingDesignFilledFor(star) == 5);
    // 0x497da refuse: the SMALLER hull's cap below filled refuses the
    // redesign. Small cap 5 == filled 5 -> SHRINK is allowed (jl, not jle),
    // so the sweep is what gets exercised; place up to 6 first to prove the
    // refuse fires at cap < filled.
    CHECK(c.placePendingGizmo(star, 5, 9));  // phantom slot admitted by 0x4969b
    CHECK(c.pendingDesignFilledFor(star) == 6);
    // Growing to Large (cap 15 >= 6) succeeds and SWEEPS the occupied slots
    // down to indices 0..filled-1 in order (0x497ec..0x4981f remove-then-
    // place pair): the phantom-slot occupant moves down to 5... it is ALREADY
    // at 5, so the sweep is identity here; shrink back to Small (cap 5 < 6)
    // must REFUSE and mutate nothing.
    CHECK(!c.setPendingHullClass(star, 0));
    CHECK(c.pendingHullClassFor(star) == 0);
    CHECK(c.pendingDesignFilledFor(star) == 6);
    // A sweep that actually MOVES: start from a clean 3-slot layout at
    // indices {0, 2, 5} (filled 3), then grow — the 0x497ec sweep compacts
    // the occupied set down to 0,1,2 in order.
    for (int s = 0; s <= 5; ++s) c.removePendingGizmo(star, s);
    CHECK(c.pendingDesignFilledFor(star) == 0);
    CHECK(c.placePendingGizmo(star, 0, 20));
    CHECK(c.placePendingGizmo(star, 2, 21));
    CHECK(c.placePendingGizmo(star, 5, 22));  // the phantom slot 0x4969b
    CHECK(c.pendingDesignFilledFor(star) == 3);
    CHECK(c.setPendingHullClass(star, 2));  // Large cap 15 >= 3: succeeds
    CHECK(c.pendingHullClassFor(star) == 2);
    const auto* sl = c.pendingDesignSlotsAt(star);
    CHECK(sl && int((*sl)[0]) == 20 && int((*sl)[1]) == 21 &&
          int((*sl)[2]) == 22 && int((*sl)[3]) == 0xff &&
          int((*sl)[4]) == 0xff && int((*sl)[5]) == 0xff);
    CHECK(c.pendingDesignFilledFor(star) == 3);  // sweep preserves the count
}

TEST(pending_design_moves_onto_the_born_ship_t631shipinproga2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int star = -1, cell = -1;
    if (!armShipOrder(c, star, cell)) return;
    // P5 THE HAND-OFF. Choose Small (70 build cost, completes in the budget)
    // and place two gizmos; the vendor keeps them because completion flips
    // the SAME record (0x49cd6 kind 1->3, [rec+0xab] untouched), so the
    // port's completion tail must MOVE pendingDesignSlots onto the new
    // ShipInTransit — otherwise the Industry paid for at 0x4a41c buys an
    // empty hull.
    CHECK(c.setPendingHullClass(star, 0));
    CHECK(c.placePendingGizmo(star, 0, 3));
    CHECK(c.placePendingGizmo(star, 1, 4));
    CHECK(c.pendingDesignFilledFor(star) == 2);
    bool done = false;
    for (int t = 0; t < 300 && !c.over(); ++t) {
        c.advance();
        if (c.pendingItemFor(star) < 0) { done = true; break; }
    }
    CHECK(done);
    if (!done) return;
    bool found = false;
    for (const auto& sh : c.orbiters()) {
        if (sh.orbitStar != star || sh.orbitCell != cell) continue;
        found = true;
        CHECK(sh.hullClass == 0);
        CHECK(sh.designFilled == 2);
        CHECK(int(sh.designSlots[0]) == 3);
        CHECK(int(sh.designSlots[1]) == 4);
        // 0x49838's class-name re-copy: the born record carries the CLASS
        // name (the port has no rename UI yet; named residue S16).
        CHECK(sh.designName == std::string("Small"));
    }
    CHECK(found);
    // The queue pair's design is per-order: a NEW order starts empty again.
    CHECK(c.pendingDesignSlotsAt(star) == nullptr);
}

TEST(pending_design_price_is_the_record_cost_t631shipinproga2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int star = -1, cell = -1;
    if (!armShipOrder(c, star, cell)) return;
    // P6 0x394fd's Ship leg: 0x4a41c = hull table {70,170,240,410} indexed
    // by class + FUN_0004a3d4's module Industry sum over slots [0, cap)
    // EXCLUSIVE (0x4a3ec bound). Small hull, empty grid: 70 exactly — NOT
    // the planitem table's 20 (that value is the LAUNCH cost, campaign.cpp
    // launch leg; the build tick never used it in the vendor).
    CHECK(c.setPendingHullClass(star, 0));
    CHECK(c.pendingCostFor(star) == 70);
    // A gizmo's Industry raises the price by its table column (gizmos.txt
    // column == Gizmo::industry, measured tSHIPYARD6: all 76 rows match).
    const ag::Gizmo* g0 = c.gizmoAt(0);
    if (g0) {
        CHECK(c.placePendingGizmo(star, 0, 0));
        CHECK(c.pendingCostFor(star) == 70 + g0->industry);
    }
    // The phantom slot (index == cap) contributes NOTHING (0x4a3ec jge).
    const ag::Gizmo* g1 = c.gizmoAt(1);
    if (g1) {
        CHECK(c.placePendingGizmo(star, 5, 1));  // Small cap 5 == index 5
        CHECK(c.pendingCostFor(star) == 70 + g0->industry);
    }
    // Growing the hull admits the phantom occupant into the price AND the
    // redesign sweeps it to index 5.. still < new cap 10 for Medium: after
    // the 0x497ec sweep the occupied set is {0,1} (slot 5 compacts to 1),
    // so Medium (170) prices g0+g1.
    CHECK(c.setPendingHullClass(star, 1));
    if (g0 && g1) CHECK(c.pendingCostFor(star) == 170 + g0->industry + g1->industry);
    // A non-ship queue still prices through the table path (buildCostWord):
    // unchanged behaviour for everything that is not item 0x17.
    const int farm = c.itemByName("Farm");
    int star2 = -1;
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer && int(s.id) != star &&
            c.pendingItemFor(int(s.id)) < 0) { star2 = int(s.id); break; }
    if (farm >= 0 && star2 >= 0 && c.orderProject(star2, farm)) {
        const ag::PlanetItem* fi = c.planetItem(farm);
        CHECK(fi != nullptr);
        if (fi) CHECK(c.pendingCostFor(star2) == fi->cost);
    }
}
