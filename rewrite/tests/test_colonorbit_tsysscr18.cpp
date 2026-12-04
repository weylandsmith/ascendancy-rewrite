// SPDX-License-Identifier: GPL-3.0-or-later
// tSYSSCR-18 COLONISED-ORBIT ARGMAX pins (docs/re/income-law.md S-TSYSSCR17/18;
// working log docs/re/_wip_tSYSSCR17.md F0/F4/F6/F7).
// LAW (banked disasm work/r331_disasm.txt, chooser FUN_004105c 0x4105c..
// 0x411fe, score FUN_00039b28 0x39b28..0x39b69): the colonisation TARGET
// planet is chosen at LAUNCH (0x40228 stores it into transport+0x5e; the
// arrival handler 0x41ce3..0x41d7b only consumes it) by ARGMAX over the
// star's UNOWNED planet records (0x410e3..0x41116), ties keeping the LOWEST
// orbit index (0x4110d `jbe` skips equals).
// SCORE, read verbatim off the disasm (tSYSSCR-18 correction F4 — the
// tSYSSCR-17 banking misread 0x39b3a):
//   0x39b5d mov cl,[edx] / 0x39b5f cmp ecx,0x2 / 0x39b62 jl 0x39b3a
//   0x39b64 add eax,2          -> RAW byte0 >= 2 (rock bit INCLUDED, the read
//                                 is zero-extended so class|8 >= 2 too)  => +2
//   0x39b3a test cl,cl / je 0x39b41
//   0x39b3e inc eax             -> byte0 == 1  => +1 UNCONDITIONALLY
//   0x39b41 test ebp,ebp / je   ; 0x39b45 inc eax
//                               -> byte0 == 0 (BARREN) => +1 iff trait live
// The trait leg is therefore BARREN-ONLY, and ebp != 0 iff the coloniser's
// ability byte row+0x19d == 2 (0x410ca..0x410dd setne/dec) == SA_BuildOnBlack
// (species.h). ROW BASE 0x12e16 (aicode.md 8.2; diplomacy.md:667 pins
// 0x12fb3 == row+0x19d measured 20/20; identity dword[row+0x19a]>>24 ==
// row+0x19d verified 4881/4881 by scripts/tSYSSCR18_traitbase.py — the
// tSYSSCR-17 read used 0x12e10 = the turn counter, six bytes low, which is
// what produced the wrong "trait leg dead for every race" conclusion).
// MEASURED (scripts/tSYSSCR17_argmax_endstate.py T17_LAW=2, 1147 saves / 4182
// singleton targets, work/tSYSSCR18_argmax_law2_traitfix.out): end-state argmax
// match 4145/4182 = 99.1% OVERALL and 100.0% for EVERY AI race (ability 11
// 2973/2973, ability 2 838/838, ability 10 27/27, ability 13 27/27; ZERO AI
// strict misses), multi-planet greedy set match 1730/2568 = 67.4% (vs 34.7%
// under the stale law); the 37 strict misses are all human race-0 choice.
// PORT: per-orbit terrain drawn per PLANET RECORD (vendor 0x23a86 size%5 /
// 0x23a97 row%11 run inside the star sub-loop) on the isolated colonLcg_
// stream (draw LAW ported, stream POSITION named non-port per t295), argmax
// latched per star on first owned observation (the vendor fixes the target at
// LAUNCH, so conquest does not re-pick).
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

using OT = ag::Campaign::OrbitTerrain;
OT mk(int rich, int temperate, int barren) {
    OT t;
    t.rich = rich;
    t.temperate = temperate;
    t.barren = barren;
    return t;
}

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

// P1 SCORE LAW TABLE (0x39b28 verbatim): the three legs and their gates, on
// synthetic class vectors, including values the corpus rarely produces.
// Kills: dropping the class-1 leg (M1), making class 1 trait-gated (M2, the
// tSYSSCR-17 misread), making barren unconditional (M3), dropping the rich
// +2 to +1 (M4), and the raw-byte rock reading (M5: class|8 must score +2).
TEST(colonorbit_score_law_table_tsysscr18) {
    auto V = [](std::initializer_list<int> v) { return std::vector<int>(v); };
    // class>=2 -> +2 each; class==1 -> +1; barren -> +0 when trait DEAD.
    CHECK(ag::Campaign::colonTerrainScore(V({2, 2, 2}), false) == 6);
    CHECK(ag::Campaign::colonTerrainScore(V({2, 3, 4}), false) == 6);
    CHECK(ag::Campaign::colonTerrainScore(V({1, 1, 1}), false) == 3);
    CHECK(ag::Campaign::colonTerrainScore(V({0, 0, 0}), false) == 0);
    CHECK(ag::Campaign::colonTerrainScore(V({2, 1, 0}), false) == 3);
    // trait LIVE (SA_BuildOnBlack, row+0x19d == 2): barren joins at +1 ONLY.
    CHECK(ag::Campaign::colonTerrainScore(V({2, 2, 2}), true) == 6);
    CHECK(ag::Campaign::colonTerrainScore(V({1, 1, 1}), true) == 3);
    CHECK(ag::Campaign::colonTerrainScore(V({0, 0, 0}), true) == 3);
    CHECK(ag::Campaign::colonTerrainScore(V({2, 1, 0}), true) == 4);
    // RAW byte0 read (0x39b5d mov cl,[edx] zero-extends; 0x39b5f cmp 2 / jl):
    // a rock cell is class|8, so it satisfies >=2 whatever its class — a rock
    // on a class-1 cell scores +2, NOT +1 (contrast FUN_00038ba4's strict
    // CMP 2/3/4, which forfeits the channel bonus on a |8 byte).
    CHECK(ag::Campaign::colonTerrainScore(V({9, 1, 1}), false) == 4);  // 8|1 + 1 + 1
    CHECK(ag::Campaign::colonTerrainScore(V({8, 0, 0}), false) == 2);  // rock on barren
    CHECK(ag::Campaign::colonTerrainScore(V({}), false) == 0);
    // The aggregate form must agree with the per-cell form (the seeded terrain
    // stores counts, the law is stated per cell).
    const std::vector<int> cls = {0, 1, 2, 3, 4, 9, 8, 1, 0};
    for (bool live : {false, true}) {
        OT u;
        for (int c : cls) {
            if (c >= 2) ++u.rich;
            else if (c == 1) ++u.temperate;
            else ++u.barren;
        }
        CHECK(ag::Campaign::colonTerrainScore(cls, live) ==
              ag::Campaign::colonTerrainScore(u, live));
    }
}

// P2 ARGMAX LAW TABLE (0x410e3..0x41116): strict-> wins, ties keep the LOWEST
// orbit index (0x4110d `jbe` skips equals). Hand-built terrains so the
// expectation is by construction, not by re-running the implementation.
TEST(colonorbit_argmax_law_table_tsysscr18) {
    // Strict best in the middle.
    CHECK(ag::Campaign::colonArgmaxOrbit(
              std::vector<OT>{mk(1, 0, 0), mk(5, 0, 0), mk(2, 0, 0)}, false) == 1);
    // Ties -> lowest index (three-way tie at the top, best not first).
    CHECK(ag::Campaign::colonArgmaxOrbit(
              std::vector<OT>{mk(1, 0, 0), mk(4, 0, 0), mk(4, 0, 0),
                              mk(4, 0, 0)}, false) == 1);
    CHECK(ag::Campaign::colonArgmaxOrbit(
              std::vector<OT>{mk(4, 0, 0), mk(4, 0, 0)}, false) == 0);
    // The trait leg must be ABLE to flip the argmax (barren-rich orbit wins
    // only for a BuildOnBlack coloniser) — this is what makes M3/M2 visible.
    const std::vector<OT> t = {mk(1, 4, 0), mk(0, 0, 9)};
    CHECK(ag::Campaign::colonArgmaxOrbit(t, false) == 0);  // 6 vs 0
    CHECK(ag::Campaign::colonArgmaxOrbit(t, true) == 1);   // 6 vs 9
    // Empty record list is degenerate but must not crash / return junk.
    CHECK(ag::Campaign::colonArgmaxOrbit(std::vector<OT>{}, false) == 0);
}

// P3 SEEDED TERRAIN SHAPE + DOMAIN + NON-DEGENERACY: per-orbit terrain exists
// for every planet record of every NON-HOME star (and for no home star), the
// per-record cell counts are in the vendor size-class range, and across seeds
// the argmax is NOT always orbit 0 — the record-0 default this task replaces
// matched the argmax in only 2442/4182 = 58.4% of colonised non-home stars
// (work/tSYSSCR18_argmax_law2_traitfix.out T3), so a 60-seed sweep must find
// non-zero argmaxes.
TEST(colonorbit_terrain_domain_and_spread_tsysscr18) {
    REQUIRE_DATA();
    int nonzero = 0, total = 0, maxOrbitSeen = 0;
    for (unsigned seed = 1; seed <= 60; ++seed) {
        auto c = mk(seed);
        REQUIRE(bool(c));
        const auto& g = c->galaxy();
        for (const auto& s : g.stars) {
            const bool home = c->homeStarFor(0) == s.id ||
                              [&] {
                                  for (int o = 0; o <= 6; ++o)
                                      if (c->homeStarFor(o) == s.id) return true;
                                  return false;
                              }();
            const auto ter = c->colonTerrainFor(s.id);
            if (home) {
                // Home stars are owned by the 0x239af draw, not the argmax.
                CHECK(ter.empty());
                continue;
            }
            REQUIRE(int(ter.size()) == int(s.planets.size()));
            for (const auto& t : ter) {
                // Vendor size classes: surface cells 7..73 (tPL-D1 table
                // range, income-law S10); a class count can never exceed the
                // largest size class and the total must be non-zero.
                CHECK(t.rich + t.temperate + t.barren > 0);
                CHECK(t.rich + t.temperate + t.barren <= 73);
            }
            // The accessor only answers for an OWNED star (the vendor fixes
            // the target at launch; an uncolonised star has no pick), so
            // ownership is forced for the domain/spread sweep.
            c->setStarOwnerForTest(s.id, 0);
            const int oi = c->colonisedOrbit(s.id);
            CHECK(oi >= 0 && oi < int(s.planets.size()));
            ++total;
            if (oi != 0) ++nonzero;
            if (oi > maxOrbitSeen) maxOrbitSeen = oi;
        }
    }
    CHECK(total > 200);
    CHECK(nonzero > 0);
    CHECK(maxOrbitSeen >= 2);  // a record-0-only implementation cannot reach 2
}

// P4 LAW AGREEMENT + DETERMINISM + HOME STAR UNTOUCHED: for an owned non-home
// star the accessor returns exactly the argmax of the star's seeded terrain
// under the OWNER's trait leg, and repeats are stable (the launch-time latch:
// the vendor fixes the target at 0x40228, so re-reading never re-picks). A
// home star keeps the tSYSSCR-16 drawn orbit.
TEST(colonorbit_argmax_agreement_and_latch_tsysscr18) {
    REQUIRE_DATA();
    int checked = 0, checkedTraitLive = 0;
    for (unsigned seed = 1; seed <= 40; ++seed) {
        auto c = mk(seed);
        REQUIRE(bool(c));
        const auto& g = c->galaxy();
        for (const auto& s : g.stars) {
            int homeOwner = -1;
            for (int o = 0; o <= 6; ++o)
                if (c->homeStarFor(o) == s.id) homeOwner = o;
            if (homeOwner >= 0) {
                // tSYSSCR-16 law owns this star: the drawn orbit, untouched by
                // the argmax path (P5 of the homeorbit pins keep the naming).
                CHECK(c->colonisedOrbit(s.id) == c->homeOrbitFor(homeOwner));
                continue;
            }
            // Force ownership so the latch fires (harness idiom, t204).
            c->setStarOwnerForTest(s.id, 0);
            const int oi = c->colonisedOrbit(s.id);
            const int expect = ag::Campaign::colonArgmaxOrbit(
                c->colonTerrainFor(s.id),
                c->abilityOf(0) == ag::SpeciesAbility::BuildOnBlack);
            CHECK(oi == expect);
            CHECK(c->colonisedOrbit(s.id) == oi);  // latch stable
            ++checked;
        }
        // Trait-leg agreement for a BuildOnBlack owner (ability 2, the race
        // the corpus shows with the leg LIVE: 838/838 end-state matches).
        auto c2 = mk(seed);
        REQUIRE(bool(c2));
        c2->setAbilityForTest(0, ag::SpeciesAbility::BuildOnBlack);
        for (const auto& s : c2->galaxy().stars) {
            bool home = false;
            for (int o = 0; o <= 6; ++o)
                if (c2->homeStarFor(o) == s.id) home = true;
            if (home) continue;
            c2->setStarOwnerForTest(s.id, 0);
            const int oi = c2->colonisedOrbit(s.id);
            CHECK(oi == ag::Campaign::colonArgmaxOrbit(c2->colonTerrainFor(s.id), true));
            ++checkedTraitLive;
        }
    }
    CHECK(checked > 100);
    CHECK(checkedTraitLive > 100);
}

// P5 CONQUEST DOES NOT RE-PICK: the vendor fixes the target planet at LAUNCH
// (0x40228 -> transport+0x5e; the arrival handler only consumes it), so a
// captured star keeps the record the FIRST coloniser picked. A recomputing
// implementation with a different-owner trait leg would move the name.
TEST(colonorbit_conquest_keeps_latched_orbit_tsysscr18) {
    REQUIRE_DATA();
    int cases = 0;
    for (unsigned seed = 1; seed <= 40; ++seed) {
        auto c = mk(seed);
        REQUIRE(bool(c));
        for (const auto& s : c->galaxy().stars) {
            bool home = false;
            for (int o = 0; o <= 6; ++o)
                if (c->homeStarFor(o) == s.id) home = true;
            if (home || s.planets.size() < 2) continue;
            // Owner 0 = player species (trait leg per cfg), then flip to an
            // owner whose trait leg DIFFERS; the orbit must not move.
            c->setStarOwnerForTest(s.id, 0);
            const int first = c->colonisedOrbit(s.id);
            c->setStarOwnerForTest(s.id, 1);
            CHECK(c->colonisedOrbit(s.id) == first);
            c->setStarOwnerForTest(s.id, 3);
            CHECK(c->colonisedOrbit(s.id) == first);
            ++cases;
            break;  // one star per seed is enough; sweep seeds for coverage
        }
    }
    CHECK(cases > 10);
}

// P6 WIRING TEXT-PINS: the argmax law is wired (seed site + the isolated
// stream + the accessor), and the display consumers still go through
// colonisedOrbit (tSYSSCR-16 wiring, unchanged).
TEST(colonorbit_wiring_tsysscr18) {
    auto slurp = [](const char* p) {
        std::ifstream f(std::string(kRepo) + p);
        return std::string((std::istreambuf_iterator<char>(f)),
                           std::istreambuf_iterator<char>());
    };
    const std::string camp = slurp("/rewrite/src/game/campaign.cpp");
    const std::string hdr = slurp("/rewrite/src/game/campaign.h");
    CHECK(!camp.empty() && !hdr.empty());
    // Seed site wired into the ctor after home stars/abilities exist.
    CHECK(camp.find("seedColonisationOrbits();") != std::string::npos);
    CHECK(camp.find("void Campaign::seedColonisationOrbits()") != std::string::npos);
    // Isolated stream (worldLcg_ must NOT serve the per-record draws).
    CHECK(camp.find("colonLcg_ = static_cast<uint32_t>(cfg.seed) ^ 0xc012u;") !=
          std::string::npos);
    CHECK(camp.find("colonLcg_ = colonLcg_ * 0x41C64E6Du + 0x3039u;") !=
          std::string::npos);
    const size_t seedSite = camp.find("void Campaign::seedColonisationOrbits()");
    CHECK(seedSite != std::string::npos);
    if (seedSite != std::string::npos) {
        const std::string body = camp.substr(seedSite, 4000);
        CHECK(body.find("colonNext() % 5") != std::string::npos);   // 0x23a86
        CHECK(body.find("colonNext() % 11") != std::string::npos);  // 0x23a97
        CHECK(body.find("worldNext()") == std::string::npos);       // isolated
    }
    // Law citations present.
    CHECK(hdr.find("FUN_004105c") != std::string::npos);
    CHECK(hdr.find("0x39b3a") != std::string::npos);
    CHECK(hdr.find("SA_BuildOnBlack") != std::string::npos);
    CHECK(camp.find("0x23a86") != std::string::npos);
    // Display consumers unchanged (tSYSSCR-16 wiring still routes through the
    // accessor, so the argmax reaches every name site for free).
    CHECK(slurp("/rewrite/src/ui/statuslist.cpp").find("camp.colonisedOrbit(s.id)") !=
          std::string::npos);
    CHECK(slurp("/rewrite/src/ui/sysview.cpp").find("camp.colonisedOrbit(star)") !=
          std::string::npos);
    CHECK(slurp("/rewrite/src/ui/ui.cpp").find("camp.colonisedOrbit(st)") !=
          std::string::npos);
    size_t first = camp.find("colonisedOrbit(int(s))");
    CHECK(first != std::string::npos);
    CHECK(camp.find("colonisedOrbit(int(s))", first + 1) != std::string::npos);
}

// P7 BEHAVIOURAL DISPLAY PIN: a colonised NON-HOME star's status-list row and
// system-view row name the ARGMAX record, not record 0. Sweeps for a seed with
// an argmax != 0, forces ownership, and requires the row index to match the
// argmax (kills a wiring mutant that reverts the non-home branch to 0).
TEST(colonorbit_display_names_argmax_tsysscr18) {
    REQUIRE_DATA();
    int cases = 0;
    for (unsigned seed = 1; seed <= 60 && cases < 5; ++seed) {
        auto c = mk(seed);
        REQUIRE(bool(c));
        for (const auto& s : c->galaxy().stars) {
            bool home = false;
            for (int o = 0; o <= 6; ++o)
                if (c->homeStarFor(o) == s.id) home = true;
            if (home) continue;
            // The accessor answers ONLY for an owned star (the vendor fixes
            // the target at LAUNCH; an uncolonised star has no pick), so
            // ownership comes first, then the read.
            c->setStarOwnerForTest(s.id, ag::kPlayer);
            const int oi = c->colonisedOrbit(s.id);
            if (oi == 0) continue;  // need a discriminating star
            bool rowSeen = false;
            for (const auto& r : au::statusPlanets(*c, ag::kPlayer))
                if (r.star == s.id) { rowSeen = true; CHECK(r.planetIndex == oi); }
            CHECK(rowSeen);
            bool sysSeen = false;
            for (const auto& r : au::systemRowList(*c, s.id))
                if (!r.ship) { sysSeen = true; CHECK(r.planetIndex == oi); }
            CHECK(sysSeen);
            // The named record is the argmax record, and it is NOT record 0.
            const auto& pls = c->galaxy().stars[size_t(s.id)].planets;
            CHECK(oi < int(pls.size()));
            CHECK(pls[size_t(oi)].name != pls[0].name);
            ++cases;
            break;
        }
    }
    CHECK(cases >= 3);  // discriminating seeds exist (58.4% argmax!=0 measured)
}
