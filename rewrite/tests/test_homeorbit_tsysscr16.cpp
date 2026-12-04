// SPDX-License-Identifier: GPL-3.0-or-later
// tSYSSCR-16 HOME-ORBIT LAW pins (docs/re/income-law.md S-TSYSSCR16; working
// log docs/re/_wip_tSYSSCR16.md).
// LAW (banked disasm work/r331_disasm.txt, function 0x238e6..0x23dfc):
//   per star record the vendor draws nplanets = rng%5+1 (0x23da4, clamp
//   0x23dbd); a star that IS a race's home (join cmp ecx,[eax+0xd] @0x23970)
//   draws k = rng % nplanets (call 0x7824f @0x239af, idiv esi; the draw is
//   GATED — test ecx,ecx / jl 0x239c9 — non-home stars consume NO draw);
//   the CONSUMER 0x23aaa..0x23af1 compares k against the per-planet sub-loop
//   index and gives the MATCHING record the spec home size/row tables
//   (0x88f90/0x88fe4 by specnum — the tPL-D1 tables, 85/85 measured). So the
//   k-th planet RECORD of the home star is the home world: the home world is
//   NAMED "X <roman(k+1)>", k uniform over the star's planets (MEASURED chi2
//   1.7 < crit 13.28 df 4, n=29, scripts/tSYSSCR13_homeorbit.py) — NOT
//   always "X I" (the old port default planets[0]).
// PORT: pickHomeOrbits() draws homeNext() % nplanets(homeStar) per owner on
// the isolated homeLcg_ stream (draw LAW ported, stream position named
// non-port per the t295 precedent); colonisedOrbit(star) resolves the display
// record (home orbit on a home star, else record 0 — colonisation orbit is a
// NAMED non-port, the vendor colonisation path never draws an index).
#include <cstdio>
#include <fstream>
#include <optional>
#include <string>
#include <vector>

#include "game/campaign.h"
#include "game/starstat.h"
#include "ui/statuslist.h"
#include "ui/sysview.h"
#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace ag = ascend::game;
namespace au = ascend::ui;
ascend::game::Campaign makeCampaignForDemolish(unsigned seed);  // test_campaign.cpp
namespace {
const std::string kRepo = ASCENDANCY_SOURCE_DIR;
#define REQUIRE(cond)         \
    do {                      \
        CHECK((cond));        \
        if (!(cond)) return;  \
    } while (0)

std::optional<ag::Campaign> mk(unsigned seed) {
    static ag::StarStats stats;
    static std::vector<std::string> names;
    static ag::ResearchTree tree;
    static std::vector<ag::PlanetItem> items;
    static std::vector<ag::Gizmo> gizmos;
    static std::vector<ag::DipFile> ai;
    static bool loaded = false;
    if (!loaded) {
        std::string err;
        auto st = ag::StarStats::load(kRepo + "/extracted/ascend00/starstat.txt", &err);
        if (!st) return std::nullopt;
        stats = *st;
        names = ag::loadStarNames(kRepo + "/extracted/ascend00/names.txt", &err);
        tree = ag::ResearchTree::loadFromFile(kRepo + "/extracted/ascend00/restree.txt", err);
        items = ag::loadPlanItems(kRepo + "/extracted/ascend00/planitem.txt", err);
        gizmos = ag::loadGizmos(kRepo + "/extracted/ascend00/gizmos.txt", err);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
            if (!df.loadFromFile(path, &err)) return std::nullopt;
            ai.push_back(std::move(df));
        }
        loaded = !items.empty();
    }
    if (!loaded) return std::nullopt;
    ag::CampaignConfig cfg;
    cfg.seed = seed;
    cfg.aiCount = 6;
    cfg.playerSpecies = 0;
    ag::MapConfig mc;
    mc.seed = seed;
    ag::Galaxy g = ag::MapGenerator(mc, stats, names).generate();
    std::string err;
    return std::optional<ag::Campaign>(
        std::in_place, cfg, g, &tree, items, gizmos, ai, &err);
}
}  // namespace

// P1 DOMAIN + NON-DEGENERACY: every owner's home orbit is a valid index into
// the home star's planet records, and across seeds it is NOT always 0 (the
// old port default) — the vendor draw is uniform over 1..n, so a 200-seed
// sweep must hit at least 3 distinct orbits (P(k=0..n-1) >= 1/5 each makes
// "fewer than 3 distinct" astronomically unlikely; this is an anti-vacuity
// fence, the distribution claim itself is the tSYSSCR13 chi2 measurement).
TEST(homeorbit_domain_and_spread_tsysscr16) {
    REQUIRE_DATA();
    int seen[5] = {0, 0, 0, 0, 0};
    int nonzero = 0, total = 0;
    for (unsigned seed = 1; seed <= 200; ++seed) {
        auto c = mk(seed);
        REQUIRE(bool(c));
        for (int o = 0; o < c->ownerCount(); ++o) {
            const int hs = c->homeStarFor(o);
            REQUIRE(hs >= 0);
            const int k = c->homeOrbitFor(o);
            const auto& pls = c->galaxy().stars[size_t(hs)].planets;
            REQUIRE(k >= 0 && k < int(pls.size()));  // domain law
            ++seen[k];
            nonzero += (k != 0);
            ++total;
        }
    }
    int distinct = 0;
    for (int i = 0; i < 5; ++i) distinct += seen[i] > 0;
    CHECK(distinct >= 3);
    // Uniform-over-n predicts P(k=0) well under 1: the OLD port (always 0)
    // fails this.
    CHECK(nonzero > total / 4);
}

// P2 DETERMINISM: same seed -> same drawn orbits (isolated homeLcg_ stream,
// seeded from cfg.seed; no wall-clock/iteration-order input).
TEST(homeorbit_determinism_tsysscr16) {
    REQUIRE_DATA();
    auto a = mk(2024u), b = mk(2024u), c = mk(2025u);
    REQUIRE(bool(a) && bool(b) && bool(c));
    for (int o = 0; o < a->ownerCount(); ++o)
        CHECK(a->homeOrbitFor(o) == b->homeOrbitFor(o));
    // Anti-vacuity: a different seed changes at least one owner's orbit.
    bool anyDiff = false;
    for (int o = 0; o < a->ownerCount(); ++o)
        if (a->homeOrbitFor(o) != c->homeOrbitFor(o)) anyDiff = true;
    CHECK(anyDiff);
}

// P3 NAMING + DISPLAY: the home world's NAME carries roman(k+1) where k is
// the drawn orbit (mapgen names records "<base> <roman(index+1)>"), and the
// display consumers resolve the SAME record: statusPlanets row key and
// systemRowList planetIndex == colonisedOrbit(home star); a NON-home owned
// star keeps record 0 (named non-port).
TEST(homeorbit_naming_and_rows_tsysscr16) {
    REQUIRE_DATA();
    // Sweep until a seed draws a NONZERO home orbit (P1 guarantees spread).
    for (unsigned seed = 1; seed <= 200; ++seed) {
        auto c = mk(seed);
        REQUIRE(bool(c));
        const int hs = c->homeStarFor(0);
        const int k = c->homeOrbitFor(0);
        if (k != 0) {
            const auto& pls = c->galaxy().stars[size_t(hs)].planets;
            REQUIRE(k < int(pls.size()));
            // Name law: record k is named "<base> <roman(k+1)>".
            const std::string base =
                c->galaxy().stars[size_t(hs)].name;
            const std::string want = base + " " + ag::roman(k + 1);
            CHECK(pls[size_t(k)].name == want);
            CHECK(pls[size_t(k)].index == k);
            // Status row for the home star carries the drawn orbit index.
            bool rowSeen = false;
            for (const auto& r : au::statusPlanets(*c, ag::kPlayer))
                if (r.star == hs) { rowSeen = true; CHECK(r.planetIndex == k); }
            CHECK(rowSeen);
            // System-view row list carries the same index.
            bool sysSeen = false;
            for (const auto& r : au::systemRowList(*c, hs))
                if (!r.ship) { sysSeen = true; CHECK(r.planetIndex == k); }
            CHECK(sysSeen);
            // A non-home owned star uses the COLONISATION ARGMAX record
            // (tSYSSCR-18 superseded the record-0 default: the vendor picks
            // the target at launch by argmax of FUN_00039b28, 0x410e3..
            // 0x41116 — docs/re/income-law.md S-TSYSSCR17/18). The fresh
            // campaign owns no non-home stars, so this loop is vacuously
            // true here; the argmax itself is pinned in
            // test_colonorbit_tsysscr18.cpp (P2 law table, P4 agreement,
            // P7 display). Kept as a domain fence: the index must stay a
            // valid record index.
            for (const auto& s : c->galaxy().stars)
                if (c->starOwner(s.id) == ag::kPlayer && s.id != hs)
                    CHECK(c->colonisedOrbit(s.id) >= 0 &&
                          c->colonisedOrbit(s.id) < int(s.planets.size()));
            return;  // found a discriminating seed
        }
    }
    CHECK(!"no seed in 1..200 drew a nonzero home orbit (spread broken)");
}

// P5 BEHAVIOURAL name pin: the free-population NOTICE (event15, "Colony <name>
// has free population.") must carry the DRAWN home-orbit name on the home star
// — the user-visible consequence of the 0x239af law. Sweeps for a seed whose
// player home orbit is nonzero, stages the growth edge (tEVENTS staging: pop ==
// used-pop + growthCounter 49), and requires the roman(k+1) name AND the
// ABSENCE of the orbit-I name (kills a wiring mutant that reverts the event
// name to planets[0]).
TEST(homeorbit_freepop_event_names_drawn_orbit_tsysscr16) {
    REQUIRE_DATA();
    // Campaign is move-CONSTRUCTIBLE but not assignable (user dtor +
    // unique_ptr member): find the discriminating seed on throwaways, then
    // construct the final campaign ONCE (deterministic per seed).
    unsigned seed = 0;
    for (unsigned s = 1; s <= 200 && seed == 0; ++s) {
        auto probe = makeCampaignForDemolish(s);
        const int hs = probe.homeStarFor(0);
        if (hs >= 0 && probe.homeOrbitFor(0) != 0) seed = s;
    }
    REQUIRE(seed != 0);  // sweep found no discriminating seed
    auto c = makeCampaignForDemolish(seed);
    const int hs = c.homeStarFor(0);
    const int k = c.homeOrbitFor(0);
    REQUIRE(hs >= 0);
    REQUIRE(k != 0);
    const auto& pls = c.galaxy().stars[size_t(hs)].planets;
    REQUIRE(k < int(pls.size()));
    const std::string base = c.galaxy().stars[size_t(hs)].name;
    const std::string drawn = pls[size_t(k)].name;
    const std::string orbitOne = pls[0].name + " has";  // exact-name match
    CHECK(drawn == base + " " + ag::roman(k + 1));
    CHECK(pls[size_t(k)].name != pls[0].name);
    // Stage the free-pop edge on the home star and advance one tick.
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(hs));
    ps.pop = c.usedPopFor(hs);
    ps.growthCounter = 49;  // wraps next tick (tEVENTS staging)
    c.advance();
    bool sawDrawn = false, sawWrong = false;
    for (const auto& e : c.events()) {
        if (e.text.find(" has free population.") == std::string::npos) continue;
        if (e.text.find(drawn) != std::string::npos) sawDrawn = true;
        if (e.text.find(orbitOne) != std::string::npos) sawWrong = true;
    }
    CHECK(sawDrawn);
    CHECK(!sawWrong);
}

// P4 WIRING TEXT-PINS: the draw site, the per-owner draw law, and the four
// display consumers reference colonisedOrbit()/homeOrbit_ (the old
// planets[0]/planets.front() naming sites are gone).
TEST(homeorbit_wiring_tsysscr16) {
    auto slurp = [](const char* p) {
        std::ifstream f(std::string(kRepo) + p);
        return std::string((std::istreambuf_iterator<char>(f)),
                           std::istreambuf_iterator<char>());
    };
    const std::string camp = slurp("/rewrite/src/game/campaign.cpp");
    CHECK(camp.find("pickHomeOrbits();") != std::string::npos);
    CHECK(camp.find("homeOrbit_[o] = homeNext() % n;") != std::string::npos);
    CHECK(camp.find("0x239af") != std::string::npos);
    // Both event-name sites use the colonised-orbit record.
    size_t first = camp.find("colonisedOrbit(int(s))");
    CHECK(first != std::string::npos);
    CHECK(camp.find("colonisedOrbit(int(s))", first + 1) != std::string::npos);
    // No stale planets[0] naming SITES remain (the old code pattern; the
    // phrase in prose comments is fine).
    CHECK(camp.find("&galaxy_.stars[s].planets[0]") == std::string::npos);
    CHECK(slurp("/rewrite/src/ui/statuslist.cpp").find(
              "camp.colonisedOrbit(s.id)") != std::string::npos);
    CHECK(slurp("/rewrite/src/ui/sysview.cpp").find(
              "camp.colonisedOrbit(star)") != std::string::npos);
    CHECK(slurp("/rewrite/src/ui/ui.cpp").find(
              "camp.colonisedOrbit(st)") != std::string::npos);
}
