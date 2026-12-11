// SPDX-License-Identifier: GPL-3.0-or-later

#include "game/mapgen.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <numeric>
#include <queue>
#include <stdexcept>
#include <unordered_set>

namespace ascend::game {

// Measured shell-population law (docs/re/mapgen.md §OQ-025, t79): build the
// per-slot shell-radius table for ANY galaxy size: shell0 = n/2+1 stars at
// r=440, each next shell (365,290,215,140,65) takes half the remainder
// (a remainder of 1 keeps it), shell6 (r=50) takes the final tail. At
// n=50 this reproduces the k0..k49 battery table exactly (26/12/6/3/1/1/1).
// tNGS P4: PUBLIC — the newgame preview starfield draws each slot at its
// shell radius (docs/re/_wip_tNGS.md S15; the vendor generator FUN_00022878
// scales the normalized direction by the shell accumulator).
std::vector<int> shellRadiiFor(int n) {
    static const int kRadii[7] = {440, 365, 290, 215, 140, 65, 50};
    std::vector<int> out;
    out.reserve(static_cast<size_t>(n));
    int rem = n;
    for (int j = 0; j < 7 && rem > 0; ++j) {
        const int c = (j == 0) ? rem / 2 + 1
                      : (j == 6) ? rem
                      : (rem >= 2 ? rem / 2 : rem);
        for (int i = 0; i < c; ++i) out.push_back(kRadii[j]);
        rem -= c;
    }
    return out;
}

namespace {

uint64_t dist2(const Star& a, const Star& b) {
    const int64_t dx = a.x - b.x, dy = a.y - b.y;
    return static_cast<uint64_t>(dx * dx + dy * dy);
}

// tSYS2LANES-9 (docs/re/_wip_tSYS2LANES9.md F1/F2): the vendor lane generator
// 0x23e00 measures candidates by TRUNCATED 3-D DISTANCE, not squared distance
// and not round-to-nearest. 0x23f3b..0x23fa5 computes dx^2+dy^2+dz^2 as a
// double, 0x76da0 takes the sqrt, 0x76e08 rounds it with an x87 control word
// whose high byte is 0x1f — bits 8..11 = 0b1111, so PC=11 (extended) and
// RC=0b11 = TRUNCATE TOWARD ZERO — and 0x23fb2 fistp's it to an int. The
// truncation is LOAD-BEARING, measured on both vendor maps
// (scripts/tSYS2LANES9_metric.py): campaign Oslo's two nearest candidates are
// 218.411569 and 218.873133, which truncate to a 218/218 TIE that the strict
// `jle` at 0x23fbc breaks toward the lower star index — the vendor's pick.
// Round-to-nearest or raw-float comparison reproduces only 49/50 of that
// map's head lanes; truncation reproduces 50/50 (and 50/50 on the tutorial).
// z is included because the vendor reads the star's f32 triple at
// star+0x8/0xc/0x10 (0x23f3b/0x23f44/0x23f4e); a 2-D metric scores 17/50.
int distTrunc3(const Star& a, const Star& b) {
    const double dx = double(a.x) - double(b.x);
    const double dy = double(a.y) - double(b.y);
    const double dz = double(a.z) - double(b.z);
    return static_cast<int>(std::sqrt(dx * dx + dy * dy + dz * dz));  // trunc
}

}  // namespace

int Galaxy::degree(int starId) const {
    int d = 0;
    for (const auto& l : lanes)
        if (l.a == starId || l.b == starId) ++d;
    return d;
}

std::vector<int> Galaxy::neighbours(int starId) const {
    std::vector<int> out;
    for (const auto& l : lanes) {
        if (l.a == starId) out.push_back(l.b);
        else if (l.b == starId) out.push_back(l.a);
    }
    std::sort(out.begin(), out.end());
    return out;
}

bool Galaxy::connected() const {
    if (stars.empty()) return true;
    std::vector<char> seen(stars.size(), 0);
    std::vector<int> stack{0};
    seen[0] = 1;
    size_t count = 1;
    while (!stack.empty()) {
        const int s = stack.back();
        stack.pop_back();
        for (const auto& l : lanes) {
            int other = -1;
            if (l.a == s) other = l.b;
            else if (l.b == s) other = l.a;
            if (other >= 0 && !seen[other]) {
                seen[other] = 1;
                ++count;
                stack.push_back(other);
            }
        }
    }
    return count == stars.size();
}

double Galaxy::meanDegree() const {
    if (stars.empty()) return 0.0;
    double s = 0;
    for (size_t i = 0; i < stars.size(); ++i) s += degree(static_cast<int>(i));
    return s / static_cast<double>(stars.size());
}

MapGenerator::MapGenerator(MapConfig cfg, const StarStats& stats, std::vector<std::string> names)
    : cfg_(cfg), stats_(&stats), names_(std::move(names)) {}

Galaxy MapGenerator::generate() const {
    if (cfg_.starCount < 2) throw std::logic_error("mapgen: need >= 2 stars");
    if (cfg_.minSeparation <= 0 || cfg_.mapSize <= 2 * cfg_.minSeparation)
        throw std::logic_error("mapgen: bad separation/mapSize");
    // (Shell placement has no capacity limit — the original overlaps stars on
    // a shell freely — so the old rejection-grid capacity check is gone.)
    if (static_cast<int>(names_.size()) < cfg_.starCount)
        throw std::logic_error("mapgen: not enough star names for starCount (names.txt has 101)");

    Galaxy g;
    g.seed = static_cast<int>(cfg_.seed);
    std::mt19937 rng(cfg_.seed);

    // --- 1. positions: measured SHELL law (docs/re/mapgen.md §4.1 +
    //        §OQ-025). Star at table slot k sits at shell radius SHELL[k]
    //        x a random direction. The ORIGINAL's law is on the 3D radius
    //        name-0x14 f32[x,y,z] over a sphere (OQ-012(d)+(c)); this 2D
    //        engine maps that 3D radius onto the plane radius directly —
    //        the v1 hybrid model choice that reproduces the measured mean
    //        degree 2.225 (§4.4b) — so shell rings here, sphere there.
    //        SHELL POPULATIONS for any total n follow the MEASURED halving
    //        law (OQ-025 t79, scripts/r1_t79_pos.py: fits T = 15/25/50/75/
    //        100 exactly — shell0 = n/2+1, each next shell halves the
    //        remainder (rem 1 keeps it), shell6 (r=50) takes the tail):
    //        50 -> 26/12/6/3/1/1/1 (identical to the k0..k49 battery table
    //        of 2026-10-06p), 75 -> 38/18/9/5/2/1/2, 100 -> 51/24/12/6/3/
    //        2/2, 15 -> 8/3/2/1/1, 25 -> 13/6/3/1/1/1. This REPLACES the
    //        old i%50 wrap-around, which was measured WRONG for T>50 (the
    //        original keeps slot 50+ on shell 440, not back on 365). No
    //        min-separation is enforced (closest observed pair 24.4 units).
    const std::vector<int> shellR = shellRadiiFor(cfg_.starCount);
    const double kOuterR = 440.0;  // outermost measured shell (original units)
    // Default mapSize (1024) keeps the ORIGINAL radii untouched (scale 1.0);
    // smaller maps scale the whole shell system down to fit
    // (docs/re/mapgen.md §4.1 scale note).
    const double scale =
        static_cast<double>(cfg_.mapSize) >= 2.0 * (kOuterR + cfg_.minSeparation)
            ? 1.0
            : (cfg_.mapSize / 2.0 - cfg_.minSeparation) / kOuterR;
    const double cx = cfg_.mapSize / 2.0, cy = cfg_.mapSize / 2.0;
    const double kTau = 6.283185307179586;
    std::uniform_real_distribution<double> uang(0.0, kTau);
    g.stars.reserve(cfg_.starCount);
    for (int i = 0; i < cfg_.starCount; ++i) {
        Star s;
        s.id = i;
        const double a = uang(rng);
        const double r = shellR[static_cast<size_t>(i)] * scale;
        s.x = static_cast<int>(std::llround(cx + r * std::cos(a)));
        s.y = static_cast<int>(std::llround(cy + r * std::sin(a)));
        // t399 field depth (Star.z): splitmix64(seed, slot) — NOT rng_, so
        // the seeded trajectory stream is untouched (gate 3l byte identity).
        // Uniform-marginal over [-r, r] like the measured sphere z law
        // (r1-savestate OQ-012(c)); xy stays the documented 2D hybrid.
        uint64_t h = static_cast<uint64_t>(cfg_.seed) * 0x9E3779B97F4A7C15ull +
                     static_cast<uint64_t>(i) * 0xD1B5BA8D4B2B2A1ull + 0x7A5B6C3Dull;
        h ^= h >> 30; h *= 0xBF58476D1CE4E5B9ull;
        h ^= h >> 27; h *= 0x94D049BB133111EBull;
        h ^= h >> 31;
        s.z = static_cast<int>(std::llround(r * (double(h) / 18446744073709551616.0 * 2.0 - 1.0)));
        g.stars.push_back(std::move(s));
    }

    // --- 2. star types: weighted by the percent column (§4.2)
    std::uniform_real_distribution<double> u01(0.0, 1.0);
    for (auto& s : g.stars) s.type = stats_->pickType(u01(rng));

    // --- 3. planets: uniform count 1..maxPlanets, names "<base> <roman>"
    //        (§4.3; orbit numerals I..V verified, docs/re/mapgen.md §3)
    std::uniform_int_distribution<int> nplan(1, cfg_.maxPlanets);
    for (auto& s : g.stars) {
        const int n = nplan(rng);
        s.planets.reserve(n);
        for (int k = 0; k < n; ++k) {
            Planet p;
            p.index = k;
            s.planets.push_back(std::move(p));
        }
    }

    // Names: shuffle the pool once, hand out unique bases (§2, §4.5).
    std::vector<std::string> pool = names_;
    std::shuffle(pool.begin(), pool.end(), rng);
    for (size_t i = 0; i < g.stars.size(); ++i) {
        g.stars[i].name = pool[i];
        for (auto& p : g.stars[i].planets) p.name = pool[i] + " " + roman(p.index + 1);
    }

    // --- 4. lanes (§4.4, tSYS2LANES-7 VENDOR-ORDER RESTRUCTURE):
    //   THE VENDOR ORDER IS INTRA-CLUSTER FIRST, CONNECTORS LAST: map build
    //   0x234a4 memsets the lane pool then calls the generator 0x23e00
    //   (per-cluster lanes, flag CLEAR), and the group-connection pass
    //   0x2446c appends the inter-cluster CONNECTOR edges last, flagging
    //   each lane it creates (lane+0x23 bit0 at 0x247f7, never cleared).
    //   Census (docs/re/_wip_tSYS2LANES6.md F4, amended by tSYS2LANES-9 F3):
    //   flagged lanes are exactly the ARRAY TAIL (flag == index >= head count
    //   in 34 banks) and they merge the head graph to ONE component — but
    //   they are NOT purely merges: the campaign tail is 8 edges over a
    //   6-component head = 5 merges + 3 cycle-closers, the tutorial's 6-edge
    //   tail is 5 merges + 1. The port mirrors that with
    //   (a) THE VENDOR GENERATOR 0x23e00 TRANSCRIBED (see the block below),
    //   unflagged;
    //   (b) the connectivity completion LAST via union-find, flagging every
    //   edge that MERGES two components (the port analogue of the group
    //   pass; Kruskal order = the port's distance order, and a merge edge is
    //   never a duplicate so the vendor adjacency guard 0x2486b holds).
    //   THE CAP BINDS BOTH PASSES (tSYS2LANES-8: the group pass selects by
    //   remaining slack and every creation goes through the capped find-or-
    //   create 0x21ad8; the earlier "connectors bypass the cap" premise is
    //   REFUTED — see the gate comment below). The old spine-first order
    //   made every spine edge a merge edge and every greedy extra redundant
    //   - the INVERTED provenance the flag now corrects. Mean degree stays
    //   in the §4.4b band (target 2.225 +-0.35).
    //   (a) HEAD PASS — THE VENDOR GENERATOR 0x23e00 TRANSCRIBED
    //   (tSYS2LANES-9, docs/re/_wip_tSYS2LANES9.md F1/F2). It reproduces BOTH
    //   vendor maps' head-edge sets EXACTLY — 50/50 campaign
    //   (bank-play-20261111/49.sav) and 50/50 tutorial
    //   (bank-t273-tutorial645/48.sav) — AND in the vendor's pool creation
    //   order, and it reproduces the vendor head graph's component count (6
    //   on both maps). It is NOT a distance-sorted greedy set:
    //     for A in star-INDEX order:                       (0x23e69)
    //       if count[A] == cap[class[A]]: A gets NO lane   (0x23e96)
    //       best = -1; bestd = 5000                        (0x23ea0/0x23eb7)
    //       for B in star-INDEX order:
    //         skip if A == B or a lane A-B exists          (0x23f04; the
    //                                                       adjacency matrix
    //                                                       has its diagonal
    //                                                       pre-set at 0x23e3a)
    //         skip if count[B] == cap[class[B]]            (0x23f1b)
    //         d = TRUNC(sqrt(dx^2+dy^2+dz^2))              (0x76da0 sqrt +
    //                                                       0x76e08 frndint
    //                                                       RC=11 truncate)
    //         if d < bestd: bestd = d; best = B            (0x23fba STRICT:
    //                                                       the LOWEST star
    //                                                       index wins a tie —
    //                                                       measured, the >=
    //                                                       variant scores
    //                                                       48/50)
    //       if best < 0: A gets no lane                    (0x23fd5)
    //       else create lane A-best                        (0x21ad8 -> 0x24834,
    //                                                       incs both counts
    //                                                       0x21b77/0x21b85)
    //   Consequences the port now inherits: AT MOST ONE head lane per star
    //   (so head lanes <= n_stars, and head == n_stars only when no star is
    //   cap-saturated at its own turn — the vendor maps land exactly n, which
    //   is an OUTCOME of this loop plus the cap table, not a separate law);
    //   the head graph's component count is an EMERGENT property of mutual
    //   nearest picks (A->B and B->A form a 2-cycle component), which is what
    //   tSYS2LANES-8 guessed and tSYS2LANES-9 measured. The 5000 initial
    //   bestd is a real ceiling on head-lane length (0x23ea0); neither vendor
    //   map exercises it, so it is a static-only reading kept verbatim.
    std::vector<Lane> edges;
    std::vector<int> deg(g.stars.size(), 0);
    std::vector<std::vector<bool>> adj(g.stars.size(),
                                       std::vector<bool>(g.stars.size(), false));
    for (size_t A = 0; A < g.stars.size(); ++A) {
        if (deg[A] >= laneClassCap(g.stars[A].type)) continue;  // 0x23e96
        int best = -1;
        int bestd = 5000;                                       // 0x23ea0
        for (size_t B = 0; B < g.stars.size(); ++B) {
            if (A == B || adj[A][B]) continue;                  // 0x23f04
            if (deg[B] >= laneClassCap(g.stars[B].type)) continue;  // 0x23f1b
            const int d = distTrunc3(g.stars[A], g.stars[B]);
            if (d < bestd) { bestd = d; best = int(B); }         // 0x23fba
        }
        if (best < 0) continue;                                  // 0x23fd5
        adj[A][size_t(best)] = adj[size_t(best)][A] = true;      // 0x248db/0x248fc
        edges.push_back(Lane{int(A), best});
        ++deg[A];
        ++deg[size_t(best)];                                     // 0x21b77/0x21b85
    }

    //   Candidate list for the connector pass below (the port's Kruskal
    //   analogue of the vendor group pass 0x2446c, whose own nearest-member
    //   selection law is NOT yet measured — named seam, so it keeps the 2-D
    //   squared distance it has always used rather than an unmeasured one).
    std::vector<std::pair<uint64_t, Lane>> cand;
    cand.reserve(g.stars.size() * g.stars.size());
    for (size_t i = 0; i < g.stars.size(); ++i)
        for (size_t j = i + 1; j < g.stars.size(); ++j)
            cand.push_back({dist2(g.stars[i], g.stars[j]), Lane{static_cast<int>(i), static_cast<int>(j)}});
    std::sort(cand.begin(), cand.end(), [](const auto& x, const auto& y) {
        if (x.first != y.first) return x.first < y.first;
        if (x.second.a != y.second.a) return x.second.a < y.second.a;
        return x.second.b < y.second.b;
    });

    //   (b) CONNECTORS (tSYS2LANES-7, cap law tSYS2LANES-8): Kruskal
    //   completion in the same distance order. Each edge that merges two
    //   components is appended LAST with connector = true (the vendor's
    //   0x247f7 provenance bit); edges inside one component are NOT added
    //   (the measured 0/N redundancy law). Guarantees Galaxy::connected().
    //   THE CAP BINDS HERE TOO (tSYS2LANES-8 F5 — the tSYS2LANES-7 premise
    //   "connectors bypass the cap" is REFUTED): the group pass 0x2446c
    //   SELECTS bridge members by remaining slack cap-count (0x24558/0x24590)
    //   and every creation still goes through the capped find-or-create
    //   0x21ad8. If capping would leave the galaxy DISCONNECTED the vendor
    //   asserts (0x245a4 0x2a428(0x614,0xc4a)) — it never happens on vendor
    //   maps; the port mirrors that with a second uncapped pass that must
    //   never fire (pinned by test_lane_class_cap_tsys2lanes8 over 40 seeds).
    std::vector<int> uf(g.stars.size());
    for (size_t i = 0; i < uf.size(); ++i) uf[i] = int(i);
    std::function<int(int)> find = [&](int x) {
        while (uf[x] != x) { uf[x] = uf[uf[x]]; x = uf[x]; }
        return x;
    };
    for (const auto& e : edges) {
        const int ra = find(e.a), rb = find(e.b);
        if (ra != rb) uf[ra] = rb;
    }
    int comps = 0;
    for (size_t i = 0; i < uf.size(); ++i)
        if (find(int(i)) == int(i)) ++comps;
    for (const auto& c : cand) {
        if (comps <= 1) break;
        const Lane& l = c.second;
        const int ra = find(l.a), rb = find(l.b);
        if (ra == rb) continue;          // already connected: never added
        if (deg[l.a] >= laneClassCap(g.stars[l.a].type)) continue;  // 0x24590 slack
        if (deg[l.b] >= laneClassCap(g.stars[l.b].type)) continue;  // 0x21b36 refuse
        uf[ra] = rb;
        --comps;
        ++deg[l.a];
        ++deg[l.b];
        Lane conn = l;
        conn.connector = true;
        edges.push_back(conn);
    }
    // Vendor assert analogue: the capped pass must already have connected
    // the map. Fallback keeps the connected() invariant at all costs (the
    // vendor would assert instead); the test pins that it never fires.
    for (const auto& c : cand) {
        if (comps <= 1) break;
        const Lane& l = c.second;
        const int ra = find(l.a), rb = find(l.b);
        if (ra == rb) continue;
        uf[ra] = rb;
        --comps;
        ++deg[l.a];
        ++deg[l.b];
        Lane conn = l;
        conn.connector = true;
        edges.push_back(conn);
    }

    // tSYS2LANES-7: NO final sort. The vendor appends generator lanes first
    // and connectors LAST, and the census law "flag == index >= head count"
    // is ARRAY-POSITION structure (tSYS2LANES6 F4); the port keeps the same
    // tail layout, so connectors stay the tail of g.lanes. Order remains
    // deterministic: the candidate list is distance-sorted and both passes
    // walk it in order.
    g.lanes = std::move(edges);
    return g;
}

}  // namespace ascend::game
