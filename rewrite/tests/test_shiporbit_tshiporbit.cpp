// SPDX-License-Identifier: GPL-3.0-or-later
// tSHIP-ORBIT — THE VENDOR TWO-STATE SHIP MODEL (D43 SHIPS-MODEL).
// LAW (docs/re/_wip_tSHIPORBIT.md W1, disasm work/r331_disasm.txt):
//   W1.1 BUILD COMPLETION 0x49cd6: completing item 23 (Ship) on a planet
//        sets BYTE [ship+0x58] := 3 (ORBIT kind) with [+0x59] = the BUILD
//        PLANET record (read at 0x49cd3; 0x49c5e asserts planet-owner ==
//        ship-owner) and stamps [+0x52] = turn (0x49c7c). A newly built
//        ship STAYS IN ORBIT around the planet it was built on.
//   W1.4 LIST FILTER 0x1d6bb: `cmp BYTE [ship+0x58],0x4; jne skip` — ONLY
//        kind-4 (in-system) ships get a system-screen clip; an orbiting
//        (kind-3) ship is ABSENT from the system object list.
//   W1.3 LEAVE-ORBIT 0x22127/0x22130 (inside FUN_000220a8): kind 3 -> 4 and
//        [+0x59] RE-POINTS PLANET -> STAR; 0x49de0 frees the planet's
//        item-23 slot.
//   CENSUS 0x40ec0 (0x40f0c..0x40f2a): the ship-count walk gates ONLY on
//        owner != 0xffff — NO kind filter — so kind-3 orbiters COUNT and
//        are fleet-list rows (LOCATION kind-1 leg 0x50dc5 "#143 Orbiting").
//   EVENT GATE 0x39117: `cmp BYTE [planet+0x54],0x17 / je 0x3913b` SKIPS
//        the event01 construction notice when the completed item is Ship.
// Pins: P1 build->orbit (absent from the system list, present in orbiters(),
// birth stamp, no event01); P2 leave-orbit -> enters the system list;
// P3 kind-agnostic census (fleetRows counts orbiters; systemRowList does
// not). Mutation anchors: dropping the orbiters_ push fails P1; pushing into
// fleet_ instead fails P1-absent + P3-system; skipping the 0x39117 skip
// fails P1-no-event01; a kind-filtered fleetRows fails P3-count.
#include "game/campaign.h"
#include "ui/fleetlist.h"
#include "ui/sysview.h"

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

int countShipEvents(const ag::Campaign& c, int star) {
    int n = 0;
    // "Construction of Ship is complete..." — the exact-item match, NOT the
    // "Construction of Ship..." prefix (Shipyard shares it).
    for (const auto& e : c.events())
        if (e.text.rfind("Construction of Ship is complete", 0) == 0 &&
            e.star == star)
            ++n;
    return n;
}
}  // namespace

// P1 — BUILD COMPLETION PUTS THE SHIP IN ORBIT AND NOT IN THE SYSTEM LIST
// (0x49cd6 + 0x1d6bb). Order item 23 on the player's home star, advance to
// completion, then: the record is in orbiters() with orbitStar == the build
// star, it is NOT in fleet(), the system object list shows NO ship row for
// that star, and NO event01 "Construction of Ship" notice fired (0x39117).
TEST(ship_build_completes_in_orbit_tshiporbit) {
    REQUIRE_DATA();
    for (int seed : {2024, 11, 7, 99}) {
        auto co = seededCampaign(seed);
        if (!co) continue;
        ag::Campaign& c = *co;
        const int star = playerHome(c);
        if (star < 0) continue;
        const int shipId = c.itemByName("Ship");
        if (shipId != 23) continue;  // table drift: skip, never fake
        // Ship row req byte 1 (planitem row 23 "0 0 0 0 1 20 1"): grant the
        // row so orderProject's requiresAvailable gate passes.
        c.setTechRowOnlyForTest(ag::kPlayer, 1);
        // The fixture must actually be able to order: one pending slot.
        if (c.pendingItemFor(star) >= 0) continue;
        if (!c.orderProject(star, shipId)) continue;
        // t631-SHIPINPROG-A2: the ship build now prices from the DESIGN
        // RECORD (0x394fd Ship leg -> 0x4a41c hull table {70,170,240,410}
        // + module industry), not the planitem table's launch cost 20. The
        // order-time default class is 3 (cost 410); the fixture picks Small
        // (70, the vendor's cheapest hull) so the 400-turn budget holds.
        c.setPendingHullClass(star, 0);
        int turns = 0;
        while (c.pendingItemFor(star) >= 0 && turns < 400) { c.advance(); ++turns; }
        if (c.pendingItemFor(star) >= 0) continue;  // never completed: skip seed
        // LAW CHECKS
        bool found = false;
        for (const auto& sh : c.orbiters())
            if (sh.owner == ag::kPlayer && sh.orbitStar == star) found = true;
        CHECK(found);  // 0x49cd6: kind 3, parent = the BUILD planet
        bool inFleet = false;
        for (const auto& sh : c.fleet())
            if (sh.owner == ag::kPlayer && sh.orbitStar >= 0) inFleet = true;
        CHECK(!inFleet);  // orbiters NEVER live in the kind-4/5 vector
        // 0x1d6bb: the system object list carries NO ship row for the star.
        const auto rows = au::systemRowList(c, star);
        for (const auto& r : rows) CHECK(!r.ship);
        // 0x39117: the Ship completion skips event01.
        CHECK(countShipEvents(c, star) == 0);
        return;
    }
    CHECK(false);  // no fixture seed completed a Ship build
}

// P2 — LEAVE-ORBIT (0x22127 kind 3->4 + parent repoint PLANET->STAR, and the
// 0x49de0 planet-slot free): after shipLeaveOrbit the record is IN fleet_
// (kind-4 analog, orbitStar cleared, `from` = its system) and the system
// object list DOES show it (0x1d6bb admits kind 4).
TEST(ship_leave_orbit_enters_system_list_tshiporbit) {
    REQUIRE_DATA();
    auto co = seededCampaign(2024);
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    if (star < 0) return;
    ag::ShipInTransit sh;
    sh.owner = ag::kPlayer;
    sh.from = star;
    sh.target = star;
    sh.orbitStar = star;
    c.setOrbitersForTest({sh});
    CHECK(au::systemRowList(c, star).size() ==
          size_t(0) + (c.starOwner(star) == ag::kPlayer ? 1u : 0u));  // planet row only
    CHECK(c.shipLeaveOrbit(0));
    CHECK(c.orbiters().empty());
    CHECK(c.fleet().size() == 1);
    CHECK(c.fleet()[0].orbitStar == -1);          // kind-4 analog
    CHECK(c.fleet()[0].from == star);             // parent re-pointed to STAR
    bool shipRow = false;
    for (const auto& r : au::systemRowList(c, star))
        if (r.ship && r.shipOwner == ag::kPlayer) shipRow = true;
    CHECK(shipRow);                               // 0x1d6bb admits kind 4
    CHECK(!c.shipLeaveOrbit(0));                  // empty vector: no-op
}

// P3 — KIND-AGNOSTIC CENSUS (0x40f0c gates owner only, NO kind filter): the
// fleet list counts orbiting records too, in transit-then-orbit array order,
// each with its LOCATION leg key (orbitIndex >= 0 for kind-3 rows).
TEST(fleet_census_counts_orbiters_tshiporbit) {
    REQUIRE_DATA();
    auto co = seededCampaign(11);
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    if (star < 0) return;
    ag::ShipInTransit a; a.owner = ag::kPlayer; a.from = star; a.target = star;
    ag::ShipInTransit b = a; b.orbitStar = star;
    ag::ShipInTransit e; e.owner = 3; e.from = star; e.target = star;  // enemy
    ag::ShipInTransit f = e; f.orbitStar = star;
    c.setFleetForTest({a, e});
    c.setOrbitersForTest({b, f});
    const auto rows = au::fleetRows(c, ag::kPlayer);
    CHECK(rows.size() == 2);                       // owner gate only, kind-blind
    if (rows.size() == 2) {
        CHECK(rows[0].fleetIndex == 0 && rows[0].orbitIndex == -1);  // transit first
        CHECK(rows[1].fleetIndex == -1 && rows[1].orbitIndex == 0);  // then orbit
    }
    // The LOCATION legs: kind-1 "#143 Orbiting %s" vs kind-2 "#146 lane".
    CHECK(au::fleetOrbitLocation("Vega") == "Orbiting Vega");
}
