// SPDX-License-Identifier: GPL-3.0-or-later
// tSYSSCR-21 — ROSTER-SHUFFLE LAW PORT (vendor fn 0x22ce4 tail 0x22f6c..
// 0x22ff6, docs/re/income-law.md S-TSYSSCR20/S-TSYSSCR21, disasm
// work/r331_disasm.txt). THE LAW: owner 0 = player species NO DRAW
// (0x22f8d); owners r=1..N-1 draw rng()%21 (FUN_0007824f LCG, modulus
// STAYS 21 — the player's spec is excluded by the collision scan against
// rows 0..r-1, a collision redraws the same owner 0x22ff4). Fisher-Yates
// and shuffle-all are REFUTED BY CONSTRUCTION (tSYSSCR-20 F2a). The vendor
// seed is the DOS clock re-seeded at every load (0x213fc/0x59aa9) — parity
// replay is a PROVEN NEGATIVE (tSYSSCR-20 F4), so the port pins the LAW +
// DISTRIBUTION on its own isolated stream (seed ^ kRosterStreamSalt), NOT
// vendor seed values.
//
// PINS:
//  P1 owner 0 == player species for every seed/player (no-draw leg).
//  P2 AI specs distinct, != player, domain 0..20 (collision-scan law).
//  P3 determinism: same seed -> same roster (one deterministic stream);
//     P3b stream GOLDEN vectors pin the port's own stream form (salt
//     0x5205, LCG constants, row-0 no-draw) — the salt/position is a NAMED
//     NON-PORT (vendor stream clock-seeded), so the golden guards the port
//     shape, not vendor parity.
//  P4 PREFIX property: roster(k owners) is a prefix of roster(k+1) (the
//     law draws owners in order from ONE stream — the port's dip-loading
//     clamp depends on this).
//  P5 COVERAGE: across seeds every non-player spec appears as some AI
//     owner (ascending stand-in could NEVER produce this — it always emits
//     the same subset {0..N-1}\{player}). THE distributional discriminator.
//  P6 ANTI-ASCENDING: across enough seeds the roster is NOT the ascending
//     stand-in (the old port behaviour) — the tSYSSCR-19 corpus measured
//     23 distinct maps / 28 runs, ascending 0/28.
//  P7 WIRING: Campaign::speciesOfOwner == speciesRosterDraw(seed, N, ps);
//     ui::speciesSpecnumOfOwner delegates to the campaign map (single
//     source of truth — UI/campaign desync was the F7 blast radius).
//  P8 WIRING: main.cpp loads the raceNN.dip files IN ROSTER ORDER (source
//     pin — the vendor's 0x44290 hook keys per-owner params off row+1 =
//     specnum; ascending dip order would desync dip params from the spec).
#include "game/campaign.h"
#include "ui/speciesmenu.h"

#include "harness.h"

#include <cstdio>
#include <fstream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace {
namespace ag = ascend::game;
namespace au = ascend::ui;

std::string slurp(const std::string& p) {
    std::ifstream f(p);
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}
}  // namespace

TEST(roster_law_owner0_is_player_tsysscr21) {
    // P1: row 0 = the player species, NO draw consumed (0x22f8d). Sweep
    // players and seeds; a draw-consuming row 0 would shift every later
    // draw and P3/P4 would also break, but name the leg directly.
    for (int ps : {-1, 0, 5, 19, 20})
        for (unsigned seed : {1u, 2u, 7u, 99u, 2024u, 424242u})
            for (int n : {2, 4, 7}) {
                const auto r = ag::speciesRosterDraw(seed, n, ps);
                CHECK(int(r.size()) == n);
                CHECK(r[0] == ps);
            }
}

TEST(roster_law_distinct_domain_tsysscr21) {
    // P2: AI rows distinct, never the player's spec, always inside 0..20
    // (the collision scan 0x22fd8 + idiv-21 domain). Row 0 is the player
    // SENTINEL (the -1 human case has no vendor analogue — the domain bound
    // is on the DRAWN rows 1..N-1; distinctness spans all rows).
    for (int ps : {-1, 0, 9, 19})
        for (unsigned seed = 1; seed <= 60; ++seed) {
            const auto r = ag::speciesRosterDraw(seed, 7, ps);
            std::set<int> seen;
            for (int i = 0; i < int(r.size()); ++i) {
                if (i > 0) {
                    CHECK(r[i] >= 0 && r[i] <= 20);
                    CHECK(r[i] != ps);
                }
                CHECK(seen.insert(r[i]).second);  // distinct incl. row 0
            }
        }
}

TEST(roster_law_determinism_and_prefix_tsysscr21) {
    // P3 + P4: one deterministic stream per seed; owners draw in order, so
    // a shorter roster is a prefix of a longer one (the main.cpp dip-load
    // clamp relies on this).
    for (unsigned seed : {3u, 11u, 2024u, 999983u}) {
        const auto big = ag::speciesRosterDraw(seed, 7, 4);
        for (int n : {1, 2, 3, 4, 5, 6}) {
            const auto small = ag::speciesRosterDraw(seed, n, 4);
            CHECK(int(small.size()) == n);
            for (int i = 0; i < n; ++i) CHECK(small[i] == big[i]);
        }
        CHECK(ag::speciesRosterDraw(seed, 7, 4) == big);  // deterministic
    }
}

TEST(roster_law_stream_golden_tsysscr21) {
    // P3b STREAM REGRESSION PIN (measured golden vectors, this port's stream
    // form: state := seed ^ 0x5205, s'=s*0x41C64E6D+0x3039, v=(s>>16)&0x7fff
    // %21, row0 NO DRAW). The salt/stream position is a NAMED NON-PORT (the
    // vendor stream is clock-seeded, S-TSYSSCR20) — this pin guards the
    // port's own stream shape: a row-0 draw, a salt edit, or an LCG-constant
    // edit shifts every roster and fails here (mutation M3/M7 catchers).
    const int g1[7] = {0, 20, 8, 7, 1, 4, 2};    // seed 1, player 0
    const int g2[7] = {0, 1, 5, 9, 11, 12, 4};   // seed 2024, player 0
    const int g3[7] = {19, 20, 8, 7, 1, 4, 2};   // seed 1, player 19 (row0
                                                 // no-draw: tail == g1 tail)
    const auto a = ag::speciesRosterDraw(1u, 7, 0);
    const auto b = ag::speciesRosterDraw(2024u, 7, 0);
    const auto c = ag::speciesRosterDraw(1u, 7, 19);
    for (int i = 0; i < 7; ++i) {
        CHECK(a[i] == g1[i]);
        CHECK(b[i] == g2[i]);
        CHECK(c[i] == g3[i]);
    }
}

TEST(roster_law_coverage_and_anti_ascending_tsysscr21) {
    // P5 THE DISCRIMINATOR: the ascending stand-in always emits the SAME
    // subset {0..5}\{ps}; the rejection law covers all 20 non-player specs
    // across seeds. P6: the drawn map must differ from ascending on enough
    // seeds (corpus: ascending 0/28 runs).
    const int ps = 0;
    std::set<int> covered;
    int nonAscending = 0, runs = 0;
    for (unsigned seed = 1; seed <= 400; ++seed) {
        const auto r = ag::speciesRosterDraw(seed, 7, ps);
        ++runs;
        for (size_t i = 1; i < r.size(); ++i) covered.insert(r[i]);
        bool asc = true;
        // ascending stand-in for player 0: rows 1..6 = 1,2,3,4,5,6
        for (int i = 1; i < int(r.size()); ++i)
            if (r[i] != i) asc = false;
        if (!asc) ++nonAscending;
    }
    // 6 AI slots x 400 seeds = 2400 draws over 20 specs; missing a spec
    // would be ~(19/20)^2400 ~ 0 — coverage is the distributional proof.
    for (int sp = 1; sp <= 20; ++sp) CHECK(covered.count(sp) == 1);
    CHECK(int(covered.size()) == 20);
    CHECK(nonAscending > runs / 2);  // overwhelmingly NOT the old stand-in
}

TEST(roster_campaign_wiring_tsysscr21) {
    // P7: the Campaign map IS the law fn on (cfg.seed, ownerCount,
    // playerSpecies) — no independent re-derivation anywhere.
    REQUIRE_DATA();
    ag::StarStats stats;
    std::string e;
    auto st = ag::StarStats::load(ASCENDANCY_SOURCE_DIR "/extracted/ascend00/starstat.txt", &e);
    if (!st) { std::printf("    (data unavailable)\n"); return; }
    auto names = ag::loadStarNames(ASCENDANCY_SOURCE_DIR "/extracted/ascend00/names.txt", &e);
    ag::ResearchTree tree =
        ag::ResearchTree::loadFromFile(ASCENDANCY_SOURCE_DIR "/extracted/ascend00/restree.txt", e);
    auto items = ag::loadPlanItems(ASCENDANCY_SOURCE_DIR "/extracted/ascend00/planitem.txt", e);
    auto gizmos = ag::loadGizmos(ASCENDANCY_SOURCE_DIR "/extracted/ascend00/gizmos.txt", e);
    std::vector<ag::DipFile> ai;
    for (int i = 0; i < 6; ++i) {
        ag::DipFile df;
        char p[256];
        std::snprintf(p, sizeof p, ASCENDANCY_SOURCE_DIR "/extracted/ascend00/race%02d.dip", i);
        if (!df.loadFromFile(p, &e)) { std::printf("    (data unavailable)\n"); return; }
        ai.push_back(std::move(df));
    }
    for (unsigned seed : {5u, 2024u}) {
        for (int ps : {-1, 19}) {
            ag::CampaignConfig cfg;
            cfg.seed = seed;
            cfg.aiCount = 6;
            cfg.freeForAll = true;
            cfg.playerSpecies = ps;
            ag::MapConfig mc;
            mc.seed = seed;
            ag::Galaxy g = ag::MapGenerator(mc, *st, names).generate();
            std::string err;
            ag::Campaign c(cfg, g, &tree, items, gizmos, ai, &err);
            const auto want = ag::speciesRosterDraw(seed, 7, ps);
            CHECK(int(c.speciesRoster().size()) == 7);
            for (int o = 0; o < 7; ++o) {
                CHECK(c.speciesOfOwner(o) == want[o]);
                CHECK(c.speciesOfOwner(o) == c.speciesRoster()[size_t(o)]);
            }
            // UI mirror = the SAME map (speciesmenu delegates; the old
            // ascending mirror desynced flags/names — F7 blast radius).
            const auto ui = au::speciesSpecnumOfOwner(c, nullptr);
            CHECK(ui == c.speciesRoster());
        }
    }
}

TEST(roster_dip_order_wiring_tsysscr21) {
    // P8 SOURCE PIN: main.cpp buildCampaign must load the raceNN.dip files
    // and abilities IN ROSTER ORDER (speciesRosterDraw before the dip loop;
    // snprintf on rosterSpecs[ri]) — the vendor keys each owner's dip
    // params off row+1 = specnum (0x44290 hook, S-TSYSSCR20 F2a), so an
    // ascending dip loop desyncs params from the owner's spec. Mutation
    // anchor: reverting the loop to `for (const SpeciesInfo& si : roster)`
    // drops the rosterSpecs token and fails this pin.
    const std::string src = slurp(ASCENDANCY_SOURCE_DIR "/rewrite/src/main.cpp");
    if (src.empty()) { std::printf("    (source unavailable)\n"); return; }
    const auto rosterCall = src.find("speciesRosterDraw(gameSeed");
    const auto dipLoop = src.find("/race%02d.dip\"");
    CHECK(rosterCall != std::string::npos);
    CHECK(dipLoop != std::string::npos);
    CHECK(rosterCall != std::string::npos && dipLoop != std::string::npos &&
          rosterCall < dipLoop);  // roster BEFORE the dip loop
    CHECK(src.find("rosterSpecs[size_t(ri)]") != std::string::npos);
    // The UI mirror must not re-derive ascending order (delegation pin).
    const std::string menu = slurp(ASCENDANCY_SOURCE_DIR "/rewrite/src/ui/speciesmenu.cpp");
    CHECK(menu.find("camp.speciesRoster()") != std::string::npos);
}
