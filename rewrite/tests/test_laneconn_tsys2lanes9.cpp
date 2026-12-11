// SPDX-License-Identifier: GPL-3.0-or-later
// tSYS2LANES-9 — the vendor lane generator 0x23e00 TRANSCRIBED.
//
// Evidence: docs/re/_wip_tSYS2LANES9.md F1 (static read of 0x23e00..0x24015)
// and F2 (scripts/tSYS2LANES9_sim.py + tSYS2LANES9_metric.py reproducing BOTH
// vendor maps' head-edge sets EXACTLY — 50/50 campaign
// bank-play-20261111/49.sav, 50/50 tutorial bank-t273-tutorial645/48.sav —
// including the vendor's pool CREATION ORDER and its 6 head components on
// both maps).
//
// THE LAW: for A in star-INDEX order, A picks its TRUNCATED-3D-DISTANCE
// nearest admissible partner B once (skip B if a lane A-B exists or
// count[B] == cap[class[B]]; skip A entirely if count[A] == cap[class[A]]),
// strict < so the LOWEST star index wins a tie.
//
// THE DECISIVE VARIABLE IS THE ROUNDING MODE. 0x76e08 does
//   fnstcw / push / mov BYTE [esp+0x1],0x1f / fldcw / frndint
// so control-word bits 8..11 = 0b1111: PC=11 (extended) and RC=0b11 =
// TRUNCATE TOWARD ZERO. Measured (tSYS2LANES9_metric.py over both vendor
// maps, 100 picks): truncation 100/100; round-to-nearest-even 99/100; raw
// float 99/100; squared distance 99/100; manhattan-3D 83/100; chebyshev-3D
// 83/100; 2-D xy 33/100. The single 49/50 divergence under every non-trunc
// metric is campaign Oslo (idx 25): Mukwonago at 218.411569 vs Vega at
// 218.873133 truncate to a 218/218 TIE, and the strict `jle` at 0x23fbc
// keeps the earlier-scanned Vega — which is the edge the vendor's save
// contains. So truncation both defines the metric AND manufactures the ties
// the scan order then breaks; a port that rounds instead of truncating picks
// a different lane on a near-tie like this one.
//
// These pins reproduce the vendor's DECISION RULE on port maps (the port's
// star positions differ from the vendor's, so edge identity cannot be
// pinned here — the vendor-map reproduction lives in the scripts above).

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <set>
#include <string>
#include <vector>

#include "harness.h"
#include "game/mapgen.h"
#include "game/starstat.h"

namespace fs = std::filesystem;
using namespace ascend::game;

namespace {
const fs::path kRepo = ASCENDANCY_SOURCE_DIR;

// The vendor's metric, restated independently of mapgen.cpp's helper so a
// mutation of the production metric is caught by THIS pin rather than
// silently agreeing with itself.
int vendorDist(const Star& a, const Star& b) {
    const double dx = double(a.x) - double(b.x);
    const double dy = double(a.y) - double(b.y);
    const double dz = double(a.z) - double(b.z);
    return int(std::sqrt(dx * dx + dy * dy + dz * dz));  // truncates (RC=11)
}
}  // namespace

// THE GENERATOR LAW, replayed against the port's own galaxies: every head
// lane must be exactly what the transcribed 0x23e00 loop would have picked,
// and no head lane may be missing. Fails if the metric changes, if the scan
// order changes, if the tie-break flips, or if the cap gate moves.
TEST(lane_head_pass_is_the_vendor_nearest_neighbour_law_tsys2lanes9) {
    REQUIRE_DATA();
    auto st = StarStats::load(kRepo / "extracted" / "ascend00" / "starstat.txt");
    CHECK(st.has_value());
    if (!st) return;
    std::string err;
    auto names = ascend::game::loadStarNames(
        kRepo / "extracted" / "ascend00" / "names.txt", &err);

    int pinnedLanes = 0, tieWins = 0;
    for (unsigned s = 1; s <= 25; ++s) {
        MapConfig cfg;
        cfg.seed = s * 7919u;
        Galaxy g = MapGenerator(cfg, *st, names).generate();
        const int n = int(g.stars.size());

        // Replay the vendor loop.
        std::vector<int> count(size_t(n), 0);
        std::vector<std::vector<bool>> adj(size_t(n),
                                           std::vector<bool>(size_t(n), false));
        std::vector<std::pair<int, int>> want;
        for (int A = 0; A < n; ++A) {
            if (count[size_t(A)] >= laneClassCap(g.stars[size_t(A)].type)) continue;
            int best = -1, bestd = 5000;
            for (int B = 0; B < n; ++B) {
                if (A == B || adj[size_t(A)][size_t(B)]) continue;
                if (count[size_t(B)] >= laneClassCap(g.stars[size_t(B)].type))
                    continue;
                const int d = vendorDist(g.stars[size_t(A)], g.stars[size_t(B)]);
                // A tie is when an equal distance is SKIPPED because the
                // incumbent was scanned earlier (strict < at 0x23fbc). Count
                // it before the comparison, not inside the strict branch.
                if (best >= 0 && d == bestd) ++tieWins;
                if (d < bestd) { bestd = d; best = B; }
            }
            if (best < 0) continue;
            adj[size_t(A)][size_t(best)] = adj[size_t(best)][size_t(A)] = true;
            want.emplace_back(A, best);
            ++count[size_t(A)];
            ++count[size_t(best)];
        }

        // The port's head lanes must be exactly that set.
        std::vector<std::pair<int, int>> got;
        for (const auto& l : g.lanes)
            if (!l.connector) got.emplace_back(std::min(l.a, l.b), std::max(l.a, l.b));
        for (auto& e : want)
            e = {std::min(e.first, e.second), std::max(e.first, e.second)};
        std::sort(want.begin(), want.end());
        std::sort(got.begin(), got.end());
        CHECK(want.size() == got.size());
        CHECK(want == got);
        pinnedLanes += int(want.size());
    }
    // The replay must actually have pinned lanes (a vacuous pin passes for a
    // generator that produces nothing).
    CHECK(pinnedLanes > 1000);
    // Ties under the truncating metric must actually occur, or the tie-break
    // half of this pin tests nothing (the vendor's own maps contain ties:
    // Oslo/Vega-Mukwonago 218/218).
    CHECK(tieWins > 0);
}

// The head pass adds AT MOST ONE lane per star (0x23e96 skips a capped A
// outright, 0x23fd5 skips an A with no admissible candidate; the inner loop
// creates at most one lane). So head <= n_stars, and a star never has two
// HEAD lanes. tSYS2LANES-8's "head == n_stars EXACTLY" was an observation on
// the two vendor maps (where no star was capped at its own turn), not the law
// — F4 in the doc.
TEST(lane_head_pass_adds_at_most_one_lane_per_star_tsys2lanes9) {
    REQUIRE_DATA();
    auto st = StarStats::load(kRepo / "extracted" / "ascend00" / "starstat.txt");
    CHECK(st.has_value());
    if (!st) return;
    std::string err;
    auto names = ascend::game::loadStarNames(
        kRepo / "extracted" / "ascend00" / "names.txt", &err);

    int shortRuns = 0, total = 0;
    for (unsigned s = 1; s <= 25; ++s) {
        MapConfig cfg;
        cfg.seed = s * 7919u;
        Galaxy g = MapGenerator(cfg, *st, names).generate();
        const int n = int(g.stars.size());
        std::vector<int> headDeg(size_t(n), 0);
        int headN = 0;
        for (const auto& l : g.lanes)
            if (!l.connector) { ++headDeg[size_t(l.a)]; ++headDeg[size_t(l.b)]; ++headN; }
        // A star CREATES at most one head lane but may RECEIVE many — up to
        // its class cap, since every creation goes through the cap gate
        // (0x21b36/0x21b45 refuse at cap). Measured vendor head-degree
        // histogram (both maps): {1:18, 2:17, 3:12, 4:3} campaign,
        // {1:18, 2:16, 3:14, 4:2} tutorial — max 4, never above the cap.
        for (int i = 0; i < n; ++i)
            CHECK(headDeg[size_t(i)] <= laneClassCap(g.stars[size_t(i)].type));
        CHECK(headN <= n);
        ++total;
        if (headN < n) ++shortRuns;
    }
    // head < n must actually happen on port maps (measured: 43 of 200 seeds,
    // head 47..50) or this pin cannot catch a forced head == n regression.
    CHECK(shortRuns > 0);
    CHECK(shortRuns < total);
}
