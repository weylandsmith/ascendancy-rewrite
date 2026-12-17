// SPDX-License-Identifier: GPL-3.0-or-later
// t631-PLANETCOUNT (user note System-3: "All systems seem to have only one
// planet. There should be a range of possible numbers of planets per system,
// ranging I believe from 1-5." — scratchpad/t631-build-notes.txt).
//
// MEASURED 2026-12-17 (docs/re/_wip_t631PLANETCOUNT.md F1/F2): the note's
// premise does NOT hold at either layer of the port —
//   F1 THE GENERATOR ALREADY SPANS 1..5. mapgen.cpp's planet draw is
//      std::uniform_int_distribution<int> nplan(1, cfg_.maxPlanets) with
//      MapConfig::maxPlanets = 5 (mapgen.h), the CLOSED OQ-012(b) law
//      (docs/re/mapgen.md section 4.3), in-tree since 3b13baf9. Seeded
//      histograms are pinned below so a regression to a constant-1 draw
//      cannot return silently.
//   F2 THE SYSTEM VIEW DRAWS ONE DOT PER PLANET. systemOrbits iterates
//      s.planets with NO colonisation gate (colonised only picks the fallback
//      disc radius); the dots land at DISTINCT positions inside the BatModeWnd
//      field under the t631-SYSZOOM affine. Pinned below.
// The symptom the user saw is the t631-SYSARTFLICKER/SYSZOOM field-emptying
// defect (any held zoom ran the old screen-space gauge off the clip rect, so
// the sun survived and every planet sprite left the panel) — CLOSED
// 2026-12-17, OQ-SYSARTFLICKER. Live witness of a 5-planet home system:
// scripts/t631PLANETCOUNT_witness.sh (seed 2024 home Highbeam, 5 bodies).
#include "ui/sysview.h"

#include <cstdio>
#include <optional>
#include <set>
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
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

// Campaign fixture (same shape as test_sysview_t410).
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
        auto st = ag::StarStats::load(kRepo + "/extracted/ascend00/starstat.txt", &e);
        if (!st) return std::nullopt;
        stats = *st;
        names = ag::loadStarNames(kRepo + "/extracted/ascend00/names.txt", &e);
        tree = ag::ResearchTree::loadFromFile(kRepo + "/extracted/ascend00/restree.txt", e);
        items = ag::loadPlanItems(kRepo + "/extracted/ascend00/planitem.txt", e);
        gizmos = ag::loadGizmos(kRepo + "/extracted/ascend00/gizmos.txt", e);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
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
}  // namespace

// F1 — the planets-per-star SPAN, pinned across seeds. The measured histogram
// over seeds {1,2,42,2024} x 50 stars (probe tests/probe_planetcount.cpp,
// _wip F1) is 1:39 2:37 3:43 4:34 5:47 — every count 1..5 occurs and NONE of
// them dominates. A regression to a constant (the note's premise) fails here.
TEST(planetcount_spans_one_to_five_t631planetcount) {
    REQUIRE_DATA();
    const ag::MapConfig base;
    CHECK(base.maxPlanets == 5);  // mapgen.h: the vendor's 1..5 upper bound
    for (int seed : {1, 2, 42, 2024}) {
        auto camp = seededCampaign(seed);
        if (!camp) { CHECK(!"fixture failed"); return; }
        int seen[7] = {0, 0, 0, 0, 0, 0, 0};
        for (const auto& s : camp->galaxy().stars) {
            const int n = static_cast<int>(s.planets.size());
            CHECK(n >= 1 && n <= 5);           // OQ-012(b) U{1..5}
            if (n >= 1 && n <= 5) seen[n]++;
            // planet indices are contiguous 0..n-1 (mapgen section 4.3)
            for (int k = 0; k < n; ++k) CHECK(s.planets[size_t(k)].index == k);
        }
        for (int n = 1; n <= 5; ++n)
            CHECK(seen[n] > 0);                // no count is missing
        int majority = 0;
        for (int n = 1; n <= 5; ++n) majority = seen[n] > majority ? seen[n] : majority;
        CHECK(majority * 2 < int(camp->galaxy().stars.size()));  // none dominates
    }
}

// F2 — the system view draws EVERY body, not just the colonised one. The
// colonised flag must not gate the dot count, and under the t631-SYSZOOM
// affine the bodies of a multi-planet star must land at DISTINCT positions
// inside the BatModeWnd field rect (7,7..465,472) — i.e. a multi-planet
// system is a multi-body field on screen, which is exactly what the note
// reported as missing.
TEST(system_view_draws_every_body_t631planetcount) {
    REQUIRE_DATA();
    auto camp = seededCampaign(2024);
    if (!camp) { CHECK(!"fixture failed"); return; }
    au::SysFieldCam cam;  // the default camera (zs 1.0)
    int multiStars = 0, multiFields = 0;
    for (const auto& s : camp->galaxy().stars) {
        const auto dots = au::systemOrbits(*camp, int(s.id), cam);
        CHECK(dots.size() == s.planets.size());   // one dot per body, no gate
        if (s.planets.size() >= 3) {
            ++multiStars;
            std::set<std::pair<int, int>> pos;
            bool inside = true;
            for (const auto& d : dots) {
                pos.insert({d.pos.x, d.pos.y});
                if (d.pos.x < 7 || d.pos.x > 465 || d.pos.y < 7 || d.pos.y > 472)
                    inside = false;
            }
            if (pos.size() == dots.size() && inside) ++multiFields;
        }
    }
    CHECK(multiStars > 0);
    CHECK(multiFields == multiStars);  // every 3+ body system renders as such
}

// The witness seed: the player's home star in seed 2024 carries FIVE bodies
// (probe_planetcount2: "star Highbeam 5 planets"), so scripts/
// t631PLANETCOUNT_witness.sh has a real multi-planet field on screen.
TEST(witness_seed_home_star_is_multiplanet_t631planetcount) {
    REQUIRE_DATA();
    auto camp = seededCampaign(2024);
    if (!camp) { CHECK(!"fixture failed"); return; }
    int home = -1;
    for (const auto& s : camp->galaxy().stars)
        if (camp->starOwner(s.id) == ag::kPlayer) { home = int(s.id); break; }
    CHECK(home >= 0);
    if (home < 0) return;
    CHECK(camp->galaxy().stars[size_t(home)].planets.size() >= 3);
    au::SysFieldCam cam;
    CHECK(au::systemOrbits(*camp, home, cam).size() >= 3);
}
