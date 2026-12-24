// SPDX-License-Identifier: GPL-3.0-or-later

#include "game/mapgen.h"

#include <algorithm>
#include <array>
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
int distTrunc3f(const Star& a, const float c[3]) {
    // The connector pass's metric (0x24707..0x24798): float32 differences
    // against the group centroid, summed as doubles, sqrt, TRUNCATE.
    const double dx = double(float(float(a.x) - c[0]));
    const double dy = double(float(float(a.y) - c[1]));
    const double dz = double(float(float(a.z) - c[2]));
    return int(std::sqrt(dx * dx + dy * dy + dz * dz));
}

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
        // tP10-LANE-FRAME SPHERE FIX (docs/re/_wip_tP10LANEFRAME.md F2): the
        // vendor star triple sits EXACTLY on the shell SPHERE — |v| equals
        // the shell radius on 50/50 stars of 56.sav (max deviation 4.87e-05,
        // scripts/tP10LANE_stubframe.py; OQ-012(c) "shell radius x random
        // unit vector"). The old CYLINDER hybrid (xy at full radius r, z an
        // INDEPENDENT uniform on [-r,r]) is what put lane droplines through
        // the system-view sun in playtest-10 (system items (a)+(c)): with
        // independent z, 3.6% of port lanes have |dz|/|d| > 0.9, so the
        // lane-stub direction (unit(far-cur)*kLaneStubCells, sysview
        // systemLaneDrops) collapses onto the sun's screen column; the
        // vendor's 58/58 real lanes keep a plane fraction >= 0.322 and NEVER
        // do this. THE FIX IS AT THE DATA LAYER (the cylinder was the
        // artifact; the drawer law is the vendor's): z keeps the SAME
        // splitmix64 draw (values per seed unchanged, rng_ stream untouched —
        // gate 3l byte-identity law, the t399 precedent) and the xy radius
        // becomes sqrt(r^2 - z^2): star = r * unit vector, the measured law.
        const double r = shellR[static_cast<size_t>(i)] * scale;
        uint64_t h = static_cast<uint64_t>(cfg_.seed) * 0x9E3779B97F4A7C15ull +
                     static_cast<uint64_t>(i) * 0xD1B5BA8D4B2B2A1ull + 0x7A5B6C3Dull;
        h ^= h >> 30; h *= 0xBF58476D1CE4E5B9ull;
        h ^= h >> 27; h *= 0x94D049BB133111EBull;
        h ^= h >> 31;
        s.z = static_cast<int>(std::llround(r * (double(h) / 18446744073709551616.0 * 2.0 - 1.0)));
        const double zc = std::min(std::max(double(s.z), -r), r);
        const double rxy = std::sqrt(r * r - zc * zc);
        // Azimuth stays the rng_ draw (draw ORDER unchanged: azimuth is still
        // the single rng_ draw per star, z stays on the splitmix stream).
        const double a = uang(rng);
        s.x = static_cast<int>(std::llround(cx + rxy * std::cos(a)));
        s.y = static_cast<int>(std::llround(cy + rxy * std::sin(a)));
        g.stars.push_back(std::move(s));
    }

    // --- 2. star types: weighted by the percent column (§4.2)
    std::uniform_real_distribution<double> u01(0.0, 1.0);
    for (auto& s : g.stars) s.type = stats_->pickType(u01(rng));

    // --- 3. planets: uniform count 1..maxPlanets, names "<star base> <roman>"
    //        (§4.3; orbit numerals I..V verified, docs/re/mapgen.md §3)
    std::uniform_int_distribution<int> nplan(1, cfg_.maxPlanets);
    // tQ11-PLANETPOS (docs/re/_wip_tQ11PLANETPOS.md W1/W2/W7): THE VENDOR'S
    // PLANET RECORD CARRIES ITS FIELD POSITION (rec+0x00 x, rec+0x08 z, y == 0
    // on all 50290 census planets) and the system view projects THAT triple
    // through the field camera at camera height (0x1c404 forces the item's
    // world y to the camera plane, tSYSZOOM F5). Verified 3/3 against the
    // tP9SHIPGONE W3/W4 paint dump: predicted screen == observed + (7,7) (the
    // line renderer's rect-origin add) and depth EXACT for Atropos I/II/III.
    // The port's golden-angle spiral this replaces is REFUTED as vendor law.
    //
    // POSITION IS LOOKED UP, NOT GENERATED (W7): the layout comes from the
    // measured table in mapgen.h — planetFieldRadii(family, count) and
    // planetFieldAzimuthDeg(set, family, count). Only TWO random choices
    // remain, and BOTH are the vendor's unknown selector (TRIGGER: UNKNOWN):
    //   (1) WHICH of the three layout sets the game uses — drawn ONCE per
    //       game, uniformly. Measured: the set is fixed for a whole game and
    //       is not a function of the star-name/count seed (W7b); the corpus
    //       cannot estimate its weights (re-saves of a few games), so the
    //       draw is uniform and that is a NAMED SEAM, not a vendor law.
    //   (2) WHICH family (first radius 544/672/896) a system gets — drawn per
    //       system over the measured mix kPlanetFieldFamilyWeights
    //       {202,561,318} = 18.69/51.90/29.42 % of 1081 systems.
    // Both draws are splitmix64(seed, star slot) so the engine rng_ trajectory
    // is untouched (gate 3l byte-identity; the t399 Star.z precedent).
    // Positions are stable across saves because they regenerate from the seed.
    auto smx = [](uint64_t h) {
        h ^= h >> 30; h *= 0xBF58476D1CE4E5B9ull;
        h ^= h >> 27; h *= 0x94D049BB133111EBull;
        h ^= h >> 31;
        return h;
    };
    // One layout set per game (draw (1) above).
    const int layoutSet = static_cast<int>(
        smx(static_cast<uint64_t>(cfg_.seed) * 0x9E3779B97F4A7C15ull ^
            0x4C4159u) %
        static_cast<uint64_t>(kPlanetLayoutSetCount));
    constexpr int kFamilyWeightTotal =
        kPlanetFieldFamilyWeights[0] + kPlanetFieldFamilyWeights[1] +
        kPlanetFieldFamilyWeights[2];
    for (size_t si = 0; si < g.stars.size(); ++si) {
        auto& s = g.stars[si];
        const int n = nplan(rng);
        s.planets.reserve(n);
        const uint64_t sysmix =
            static_cast<uint64_t>(cfg_.seed) * 0x9E3779B97F4A7C15ull +
            static_cast<uint64_t>(si) * 0xD1B5BA8D4B2B2A1ull + 0x51ED7ull;
        // Draw (2): the family, over the measured mix.
        const uint32_t famRoll =
            static_cast<uint32_t>(smx(sysmix ^ 0x46414Dull) %
                                  static_cast<uint64_t>(kFamilyWeightTotal));
        int family = 1;
        if (famRoll < static_cast<uint32_t>(kPlanetFieldFamilyWeights[0]))
            family = 0;
        else if (famRoll >= static_cast<uint32_t>(kPlanetFieldFamilyWeights[0] +
                                                  kPlanetFieldFamilyWeights[1]))
            family = 2;
        const double* radii = planetFieldRadii(family, n);
        const double* azdeg = planetFieldAzimuthDeg(layoutSet, family, n);
        for (int k = 0; k < n; ++k) {
            Planet p;
            p.index = k;
            // A short count (maxPlanets < 5) still indexes the measured row
            // for THAT count, so the ladder stays the vendor's for the
            // shorter system rather than a truncation of the n=5 ladder
            // (W6: the vendor's ladder is per-COUNT, family 544 runs
            // {544,896} at n=2 but {544,889.1,1218.5} at n=3).
            if (radii == nullptr || azdeg == nullptr) {
                // n outside 1..5 cannot happen (nplan is bounded by
                // maxPlanets; MapConfig::maxPlanets is 5). Fall back to the
                // n=5 row's leading entries rather than emitting 0/0, which
                // would stack every planet on the star.
                radii = planetFieldRadii(family, 5);
                azdeg = planetFieldAzimuthDeg(layoutSet, family, 5);
                if (radii == nullptr || azdeg == nullptr) break;
            }
            const double az = azdeg[k] * (3.14159265358979323846 / 180.0);
            p.fx = radii[k] * std::cos(az);   // field x (vendor rec+0x00)
            p.fz = radii[k] * std::sin(az);   // field z (vendor rec+0x08; y=0)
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

    //   Candidate list for the emergency fallback below (kept only to hold
    //   Galaxy::connected() if the vendor pass could not finish; it must
    //   never fire, and test_laneconn_tsys2lanes7 pins that).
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

    //   (b) CONNECTORS — THE VENDOR GROUP PASS 0x2446c TRANSCRIBED
    //   (tSYS2LANES-10, docs/re/_wip_tSYS2LANES10.md F4/F5). It reproduces
    //   BOTH vendor maps' tail edge sets AND their creation order exactly:
    //   campaign 8/8 (bank-play-20261111/49.sav) and tutorial 6/6
    //   (bank-t273-tutorial645/48.sav) — including the cycle-closing extras
    //   that made the old merge-only Kruskal tail provably short (tSYS2LANES-9
    //   F3: campaign 5 merges + 3 redundant, tutorial 5 + 1).
    //   CALLER LOOP 0x234a4: after the head generator, `WORD[game+0x32dd1] = 2`
    //   (0x234cd) then LOOP { exit if the count <= 1; clear every star's owner
    //   word; rebuild groups (0x24018, which MEMSETS the count word — 0x30701 +
    //   0x26d0 == 0x32dd1 — and incs it once per flood root at 0x24070); run
    //   ONE pass }. So the pass count is DATA, not a parameter: K = the number
    //   of rebuilds until the lane graph is one component, and the `= 2` only
    //   forces the first entry. MEASURED: campaign K=2 (6 groups -> 2 groups),
    //   tutorial K=1 (6 groups -> 1) — scripts/tSYS2LANES10_sim.py.
    //   ONE PASS emits EXACTLY n_groups lanes (outer loop i = 0..n-1 with the
    //   create at 0x247dd unconditional), NOT n_groups-1: that extra lane is
    //   why the vendor tail contains cycle-closers. The adjacency matrix
    //   game+0x32ddb is memset only by the head generator (0x23e1b) and never
    //   inside the loop, so a later group in the SAME pass can close a cycle an
    //   earlier group just opened.
    //   PER GROUP i (0x244dc..0x24823):
    //     SOURCE  = the member of group i with MAXIMUM SLACK cap(class)-deg
    //               (0x24590/0x24597), strictly greater than the running best
    //               which starts at 0 (0x2458a `jle`) so the FIRST member wins
    //               ties; a group with no slack asserts 0x245a4.
    //     HUB     = argmin over groups j != i of TRUNC(sqrt(|pos(src) -
    //               centroid(j)|^2)) (0x245ff..0x24687), ties -> lowest group
    //               index. Centroid = float32 sum in MEMBER order * (1/count)
    //               (0x240e5..0x2419b). NOTE the hub GROUP is chosen by
    //               distance to a CENTROID while the target below is chosen by
    //               distance to a MEMBER: two different metrics in one pass.
    //     TARGET  = argmin over the HUB GROUP's members m (in member order) of
    //               TRUNC(sqrt(|pos(src)-pos(m)|^2)), skipping m with an
    //               existing lane (0x246e4 ADJ) or with slack EXACTLY ZERO
    //               (0x2479c `je`), ties -> first member (0x247a4 `jge`).
    //     CREATE  via 0x21ad8: refuses if either endpoint is at cap (0x21b36/
    //               0x21b4d) or the 148-lane pool is full (0x2485f); sets the
    //               adjacency matrix both ways and INCs both degrees, and the
    //               caller flags the lane lane+0x23 |= 1 (0x247f7) — the
    //               connector bit the colour law 0x29c81 reads.
    //   GROUPS: components of the CURRENT lane graph, group index = flood
    //   discovery order over star-index order (0x2404b..0x2407f), member order
    //   = the DFS PRE-ORDER of 0x241fc walking each star's lane slots in
    //   CREATION order (0x2423a..0x2426c). Member order is load-bearing: it is
    //   the tie-break for both selections.
    std::vector<std::vector<int>> incident(g.stars.size());
    for (const auto& e : edges) {
        incident[size_t(e.a)].push_back(e.b);
        incident[size_t(e.b)].push_back(e.a);
    }
    auto groupsInVendorOrder = [&]() {
        // 0x24018 + 0x241fc. Members are appended on FIRST visit (0x24400 is
        // called at flood entry), neighbours in lane-slot == creation order.
        std::vector<std::vector<int>> groups;
        std::vector<char> owned(g.stars.size(), 0);
        for (size_t s = 0; s < g.stars.size(); ++s) {
            if (owned[s]) continue;
            groups.emplace_back();
            const int gi = int(groups.size()) - 1;
            owned[s] = 1;
            std::vector<int> stack{int(s)};
            while (!stack.empty()) {
                const int v = stack.back();
                stack.pop_back();
                groups[size_t(gi)].push_back(v);
                // Recursion order matters: push in reverse so the DFS visits
                // slot 0's neighbour first, exactly as the vendor's slot loop.
                for (size_t k = incident[size_t(v)].size(); k-- > 0;) {
                    const int w = incident[size_t(v)][k];
                    if (!owned[size_t(w)]) { owned[size_t(w)] = 1; stack.push_back(w); }
                }
            }
        }
        return groups;
    };
    auto centroidOf = [&](const std::vector<int>& grp) {
        // 0x240e5..0x2419b: float32 accumulate in member order, then * (1/n)
        // (0x2413a fild / 0x24140 fld1 / 0x24142 fdivrp = the REVERSE divide).
        std::array<float, 3> c{0.f, 0.f, 0.f};
        for (int m : grp) {
            c[0] += float(g.stars[size_t(m)].x);
            c[1] += float(g.stars[size_t(m)].y);
            c[2] += float(g.stars[size_t(m)].z);
        }
        const float inv = 1.0f / float(grp.size());
        c[0] *= inv; c[1] *= inv; c[2] *= inv;
        return c;
    };
    int passes = 0;
    for (std::vector<std::vector<int>> groups = groupsInVendorOrder();
         groups.size() > 1; groups = groupsInVendorOrder()) {
        const int ng = int(groups.size());
        for (int i = 0; i < ng; ++i) {                    // 0x244dc
            const std::vector<int>& grp = groups[size_t(i)];
            int bestSlack = 0, src = -1;                  // 0x24525/0x24532
            for (int m : grp) {
                const int slack = laneClassCap(g.stars[size_t(m)].type) - deg[size_t(m)];
                if (slack > bestSlack) { bestSlack = slack; src = m; }   // 0x2458a jle
            }
            if (src < 0) continue;                        // 0x245a4 assert site
            int hub = -1, hubD = 99999;                   // 0x2451d/0x245d2
            for (int j = 0; j < ng; ++j) {
                if (j == i) continue;                     // 0x245d7
                const auto c = centroidOf(groups[size_t(j)]);
                const int d = distTrunc3f(g.stars[size_t(src)], c.data());
                if (d < hubD) { hubD = d; hub = j; }      // 0x24683 jge
            }
            if (hub < 0) continue;                        // 0x2469d assert site
            int tgt = -1, tgtD = 99999;                   // 0x24521/0x246b2
            for (int m : groups[size_t(hub)]) {
                if (adj[size_t(src)][size_t(m)]) continue;             // 0x246e4
                if (laneClassCap(g.stars[size_t(m)].type) - deg[size_t(m)] == 0)
                    continue;                                            // 0x2479c
                const int d = distTrunc3(g.stars[size_t(src)], g.stars[size_t(m)]);
                if (d < tgtD) { tgtD = d; tgt = m; }                     // 0x247a4
            }
            if (tgt < 0) continue;                        // 0x247c0 assert site
            if (deg[size_t(src)] >= laneClassCap(g.stars[size_t(src)].type))
                continue;                                 // 0x21b36 refuse
            if (deg[size_t(tgt)] >= laneClassCap(g.stars[size_t(tgt)].type))
                continue;                                 // 0x21b4d refuse
            if (edges.size() >= 148) continue;            // 0x2485f pool full
            adj[size_t(src)][size_t(tgt)] = adj[size_t(tgt)][size_t(src)] = true;  // 0x248db/0x24902
            incident[size_t(src)].push_back(tgt);
            incident[size_t(tgt)].push_back(src);
            ++deg[size_t(src)];
            ++deg[size_t(tgt)];
            Lane conn{src, tgt};
            conn.connector = true;                        // 0x247f7 lane+0x23 |= 1
            edges.push_back(conn);
        }
        if (++passes >= int(g.stars.size())) break;       // cannot happen; no infinite loop
    }
    // The vendor guarantees one component only as far as its asserts go; the
    // port holds the connected() invariant unconditionally.
    {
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
        for (size_t i = 0; i < uf.size(); ++i) if (find(int(i)) == int(i)) ++comps;
        for (const auto& c : cand) {                      // NEVER EXPECTED to fire
            if (comps <= 1) break;
            const Lane& l = c.second;
            const int ra = find(l.a), rb = find(l.b);
            if (ra == rb) continue;
            uf[ra] = rb;
            --comps;
            Lane conn = l;
            conn.connector = true;
            edges.push_back(conn);
        }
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
