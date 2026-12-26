// SPDX-License-Identifier: GPL-3.0-or-later
// tP10-SHIPORDER-G — THE ORBIT-SLOT STAMP (docs/re/_wip_tP10SHIPORDERG.md
// F1-F5, the playtest-10 item-5 fix).
//
// MEASURED LAW (census over the banked-save corpus, scripts/
// tP10SHIPORDERG_census.py / _orbit.py / _wide.py, 420/420 + 309/309 kind-3
// rows): every ORBITING (kind-3) ship record's position triple
// rec+0x9e/+0xa2/+0xa6 is y == 0 EXACT, x/z 32-aligned, at a radius from the
// star equal to its parent planet's field radius within 10.5 units (the
// 32-grid quantisation residual), at a per-ship azimuth (F5: deltas vs the
// parent planet's azimuth span the full circle). The triple is STABLE across
// turns (0/128 keys drift). Leave-orbit 0x22127 writes kind + parent ONLY
// (runtime code bytes re-verified this iteration), so the triple a
// just-launched ship shows IS this stamp — the vendor ship leaves orbit NEAR
// THE PLANET IT LEFT, which is exactly what playtest-10 item 5 asks for.
// The stamping write site is TRIGGER: UNKNOWN (D46); the invariant is what
// the port implements, at both orbit-entry points.
#include "harness.h"
#include "game/campaign.h"
#include "game/mapgen.h"

#include <cmath>
#include <cstdio>
#include <optional>

namespace ag = ascend::game;

namespace {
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

double planetRadius(const ag::Campaign& c, int star, int orbit) {
    const auto& pls = c.galaxy().stars[size_t(star)].planets;
    if (orbit < 0 || orbit >= int(pls.size())) return -1.0;
    const auto& p = pls[size_t(orbit)];
    return std::sqrt(p.fx * p.fx + p.fz * p.fz);
}
}  // namespace

// P1 — A SHIP BORN AT BUILD COMPLETION CARRIES THE ORBIT-SLOT STAMP: y == 0
// EXACT (census 420/420), x/z 32-aligned (S68 quantiser), radius == the
// parent planet's field radius within the quantiser residual (measured max
// 10.5, worst-case bound 16*sqrt(2)), and NOT the (0,0,0) default that drew
// the just-built ship ON THE SUN in playtest-10.
TEST(orbit_slot_stamp_at_build_tP10shiporderg) {
    REQUIRE_DATA();
    for (int seed : {2024, 11, 7, 99}) {
        auto co = seededCampaign(seed);
        if (!co) continue;
        ag::Campaign& c = *co;
        const int star = playerHome(c);
        if (star < 0) continue;
        const int shipId = c.itemByName("Ship");
        if (shipId != 23) continue;  // table drift: skip, never fake
        c.setTechRowOnlyForTest(ag::kPlayer, 1);
        if (c.pendingItemFor(star) >= 0) continue;
        if (!c.orderProject(star, shipId)) continue;
        c.setPendingHullClass(star, 0);
        int turns = 0;
        while (c.pendingItemFor(star) >= 0 && turns < 400) { c.advance(); ++turns; }
        if (c.pendingItemFor(star) >= 0) continue;  // never completed: skip seed
        for (const auto& sh : c.orbiters()) {
            if (sh.owner != ag::kPlayer || sh.orbitStar != star) continue;
            CHECK(sh.posY == 0.0f);
            CHECK(std::fmod(sh.posX, 32.0f) == 0.0f);
            CHECK(std::fmod(sh.posZ, 32.0f) == 0.0f);
            const double r = std::sqrt(double(sh.posX) * sh.posX +
                                       double(sh.posZ) * sh.posZ);
            const double pr = planetRadius(c, star, c.colonisedOrbit(star));
            CHECK(pr > 0.0);
            CHECK(std::fabs(r - pr) <= 22.7);
            CHECK(r > 100.0);  // NOT the sun
            return;
        }
    }
    CHECK(false);  // no fixture seed completed a Ship build
}

// P2 — LEAVE-ORBIT PRESERVES THE STAMP (0x22127 writes kind + parent ONLY,
// re-verified in runtime code bytes): the just-launched ship's triple IS the
// orbit-slot point it carried while orbiting — near the planet it left, NOT
// (0,0,0) at the sun, NOT re-seeded to the arrival jitter plane (y = -192 is
// the ARRIVAL seed, a lane-arrival-only position that the census shows NEVER
// surviving into kind 3).
TEST(leave_orbit_preserves_the_stamp_tP10shiporderg) {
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
    // Stamp it the way the build-completion tail does (public test seam,
    // seedShipFieldPos precedent).
    c.seedOrbitSlotPos(sh, star, c.colonisedOrbit(star));
    const float px = sh.posX, pz = sh.posZ;
    CHECK(sh.posY == 0.0f);
    CHECK(std::sqrt(double(px) * px + double(pz) * pz) > 100.0);
    c.setOrbitersForTest({sh});
    CHECK(c.shipLeaveOrbit(0));
    CHECK(c.fleet().size() == 1);
    CHECK(c.fleet()[0].posX == px);
    CHECK(c.fleet()[0].posY == 0.0f);
    CHECK(c.fleet()[0].posZ == pz);
}

// P3 — A LANE ARRIVAL THAT LANDS (the 4->3 drop) RE-STAMPS TO THE ORBIT
// SLOT: y == 0 exactly. The census shows NO kind-3 row carrying the arrival
// seed's y = -192 plane (420/420 y == 0, F2/F4c), so the arrival triple must
// NOT survive the landing; before this fix the arriving ship orbited below
// the field plane.
TEST(landing_restamps_to_orbit_slot_tP10shiporderg) {
    REQUIRE_DATA();
    auto co = seededCampaign(2024);
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    if (star < 0) return;
    // Stage an in-transit ship whose arrival lands this advance: order it
    // into the home system's orbit the same way the fleet-order path does
    // (target = own star, orbit latch set by the order leg). Simplest legal
    // staging available to a test: seed the arrival triple directly, place
    // the ship in the fleet already ordered to land, and advance once.
    ag::ShipInTransit sh;
    sh.owner = ag::kPlayer;
    sh.from = star;
    sh.target = star;
    sh.orbitStar = star;   // staged as LANDED: the advance's 4->3 drop runs
    sh.posX = 96.0f; sh.posY = -192.0f; sh.posZ = 64.0f;  // an arrival-seed triple
    c.setFleetForTest({sh});
    c.advance();
    // The drop loop must have RE-STAMPED the triple: no orbiters_ record may
    // carry the stale -192 arrival height (census: 420/420 kind-3 rows have
    // y == 0 EXACT).
    bool landed = false;
    for (const auto& o : c.orbiters()) {
        if (o.owner != ag::kPlayer || o.orbitStar != star) continue;
        landed = true;
        CHECK(o.posY == 0.0f);
        const double r = std::sqrt(double(o.posX) * o.posX +
                                   double(o.posZ) * o.posZ);
        CHECK(r > 100.0);
    }
    CHECK(landed);
}
