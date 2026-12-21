// SPDX-License-Identifier: GPL-3.0-or-later
// t631-SHIPINPROG (a) — A SHIP UNDER CONSTRUCTION CARRIES THE HULL CLASS THE
// PLAYER CHOSE, AND IS BORN WITH IT.
//
// WHY THIS FILE EXISTS. The user report (t631 notes, Planet-5): "Wrong ship
// art drawn for ship project in progress (apparently always enormous)". The
// orbital paint arm drew the LITERAL class 3 for a queued ship
// (ui.cpp `hull = shipIdx >= 0 ? orbs[shipIdx].hullClass : 3`) because the
// port creates ShipInTransit at COMPLETION, so mid-build there was no record
// to read. The vendor has no such gap: it CREATES THE SHIP RECORD AT ORDER
// TIME (0x3f84b -> 0x40de0 get/create, kind BYTE[+0x58] := 1 at 0x40e9c, the
// ring-slot marker stamped at 0x3f87b — 440/440 kind-1 records carry it), the
// ship-design window BINDS that record (open path 0x3b837 get/create ->
// 0x3b860 call 0x39760(planet, cell) -> 0x4da32 stores it at [win+0xab]), the
// HULL button writes it (msg 50 -> 0x4de1a -> 0x4e63c cycle with the row-19 /
// row-31 research gates -> 0x497a8 redesign -> 0x4953a `mov [rec+0xaa],dl`),
// and the orbital paint arm READS that same byte (0x3c968 `movsx ax,BYTE
// [esi+0xaa]` off 0x396cc(cell)). TRIGGER -> PREDICATE -> RESOLVER ->
// PRESENTATION all on ONE kind-1 record, so the vendor draws the class the
// player chose (tORBIT-CELL-C C3: human kind-1 records span {1,2,3}
// 5643/627/5445 — a constant is wrong for ~40% of them).
//
// THE PORT ANALOG IS THE QUEUE PAIR'S THIRD FIELD: PlanetState::
// pendingHullClass, set at orderProject to 0 "Small" — the vendor's MEASURED
// creation seed (tP9-SHIPBUILD-B1, docs/re/_wip_tP9SHIPB1.md W6: the record
// creator chain 0x40de0 -> 0x24918 (edx zeroed by the slot scan) -> 0x4904c
// -> 0x49534 writes class 0 + cap 5 + name "Small"; the old default 3 was
// only the C3 outcome mode), written by the HULL button through the vendor's
// own hullCycleNext gates, CONSUMED at completion into
// ShipInTransit::hullClass, and READ by the mid-build paint arm.
//
// PINS (all game-model level; the paint arm is the same read):
//   P1 a queued Ship carries class 0 (the creation seed) — ordering
//      alone does not move it;
//   P2 the HULL target setter moves it, and refuses out-of-domain classes
//      (0x49540's `cmp dl,4 / jl` domain 0..3) and a planet with no queue;
//   P3 THE HAND-OFF: a ship built at a chosen class is BORN at that class,
//      not at 3 (this is the assertion the bug violated);
//   P4 the class does NOT leak into the next order (per-order reset);
//   P5 nothing queued -> pendingHullClassFor is -1 (the paint arm's guard).
#include "game/campaign.h"
#include "ui/shipdesign.h"
#include "harness.h"

#include <cstdio>
#include <optional>
#include <string>
#include <vector>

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

// The player's home star with pop at cap so the Ship's UPOP gate (0x38922)
// passes, and the ring cell the order takes.
bool armShipOrder(ag::Campaign& c, int& starOut, int& cellOut, int& shipOut) {
    const int star = playerHome(c);
    if (star < 0) return false;
    const int ship = c.itemByName("Ship");
    if (ship < 0) return false;
    c.setPopForTest(star, c.popCapAt(star));
    const int cell = int(c.planetAt(star).surfaceCells);  // first orbital slot
    if (!c.orderProject(star, ship, cell)) return false;
    starOut = star; cellOut = cell; shipOut = ship;
    return true;
}
}  // namespace

TEST(pending_hull_carries_the_order_default_t631shipinprog) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int star = -1, cell = -1, ship = -1;
    if (!armShipOrder(c, star, cell, ship)) return;
    CHECK(c.pendingItemFor(star) == ship);
    CHECK(c.pendingCellFor(star) == cell);
    // P1 the order-time default is 0 "Small" — the vendor's MEASURED
    // creation seed (tP9-SHIPBUILD-B1: the 0x40de0 -> 0x24918 -> 0x4904c ->
    // 0x49534 chain writes [rec+0xaa] := 0 with cap 5 and stamps the name
    // "Small"; docs/re/_wip_tP9SHIPB1.md W6). The old pin of 3 was the
    // tORBITCELLC outcome MODE, not the seed.
    CHECK(c.pendingHullClassFor(star) == 0);
}

TEST(pending_hull_setter_domain_t631shipinprog) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int star = -1, cell = -1, ship = -1;
    if (!armShipOrder(c, star, cell, ship)) return;
    // P2 the HULL button's target moves; the domain is the vendor's 0x49540
    // `cmp dl,4 / jl` (assert 0x2577 outside 0..3).
    CHECK(c.setPendingHullClass(star, 1));
    CHECK(c.pendingHullClassFor(star) == 1);
    CHECK(!c.setPendingHullClass(star, 4));
    CHECK(!c.setPendingHullClass(star, -1));
    CHECK(c.pendingHullClassFor(star) == 1);  // a refusal mutates nothing
    CHECK(!c.setPendingHullClass(-1, 2));
    // The cycle the HULL button runs (0x4e63c gates) moves it legally: with
    // both research rows on, 1 -> 2 (class 2 gated by restree row 19).
    const int nxt = ascend::ui::hullCycleNext(1, true, true, 0);
    CHECK(nxt == 2);
    CHECK(c.setPendingHullClass(star, nxt));
    CHECK(c.pendingHullClassFor(star) == 2);
}

TEST(pending_hull_no_queue_has_no_class_t631shipinprog) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    CHECK(star >= 0);
    if (star < 0) return;
    // P5 nothing queued -> -1, which is what the paint arm guards on
    // (`hull >= 0 && hull < 4 ? hull : 3`).
    CHECK(c.pendingItemFor(star) < 0);
    CHECK(c.pendingHullClassFor(star) == -1);
    CHECK(!c.setPendingHullClass(star, 1));  // 0x49540 needs a record to write
}

TEST(built_ship_is_born_at_the_chosen_class_t631shipinprog) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int star = -1, cell = -1, ship = -1;
    if (!armShipOrder(c, star, cell, ship)) return;
    // P3 THE HAND-OFF. Choose class 1 (the measured AI class, "Medium" — the
    // class the bug's literal 3 could never show), then run the build to
    // completion. The completion tail must carry the queue's class into the
    // new record; the vendor's equivalent is that no hand-off is needed
    // because completion 0x49c14 flips the SAME record's kind 1 -> 3 (0x49cd6)
    // without touching [rec+0xaa].
    CHECK(c.setPendingHullClass(star, 1));
    bool done = false;
    for (int t = 0; t < 200 && !c.over(); ++t) {
        c.advance();
        if (c.pendingItemFor(star) < 0) { done = true; break; }
    }
    CHECK(done);
    if (!done) return;
    bool found = false;
    for (const auto& sh : c.orbiters()) {
        if (sh.orbitStar != star || sh.orbitCell != cell) continue;
        found = true;
        CHECK(sh.owner == ag::kPlayer);
        // THE ASSERTION THE BUG VIOLATED: the pre-fix tail left this at 3
        // ("Enormous") no matter what the player chose.
        CHECK(sh.hullClass == 1);
    }
    CHECK(found);  // the ship completed into the cell the ORDER named
}

TEST(pending_hull_does_not_leak_into_the_next_order_t631shipinprog) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int star = -1, cell = -1, ship = -1;
    if (!armShipOrder(c, star, cell, ship)) return;
    CHECK(c.setPendingHullClass(star, 1));
    CHECK(c.pendingHullClassFor(star) == 1);
    // Cancel the order (the Abandon leg, abandonCell's 0x38a05 inactive path)
    // and re-order: the new order starts at the order-time default again, so
    // a class chosen for a cancelled project cannot leak forward.
    CHECK(c.abandonCell(star, cell));
    CHECK(c.pendingItemFor(star) < 0);
    CHECK(c.pendingHullClassFor(star) == -1);
    CHECK(c.orderProject(star, ship, cell));
    // tP9-SHIPBUILD-B1: the re-order restarts at the vendor creation seed 0
    // ("Small"), not the old 3 default.
    CHECK(c.pendingHullClassFor(star) == 0);
}
