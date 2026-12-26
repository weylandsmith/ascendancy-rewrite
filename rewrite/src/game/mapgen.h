// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
// Galaxy generator. Model + citations: docs/re/mapgen.md section 4.
// Deterministic: the same Config/seed produces a byte-identical galaxy.

#include <cmath>
#include <cstdint>
#include <random>
#include <string>
#include <vector>

#include "game/starstat.h"

namespace ascend::game {

// tQ11-PLANETPOS W7 — THE VENDOR'S MEASURED PLANET-LAYOUT TABLE.
//
// docs/re/_wip_tQ11PLANETPOS.md W6/W7/W7b (332 saves / 17390 systems / 50290
// planet records read out of the vendor saves: stride 123, name at +0x24,
// field x at +0x00, field z at +0x08, y == 0 on every record; census script
// scripts/tQ11PLANETPOS_poolcensus.py). THE FINDING: the vendor does NOT
// generate planet positions, it LOOKS THEM UP. For each (family, planet-count)
// cell the whole 332-save corpus contains EXACTLY THREE distinct
// (radius, azimuth) sequences, and one GAME uses ONE of the three for every
// system of every family. No statistical model fits (uniform azimuth, uniform
// radius step, golden angle — all refuted by the census) because there is no
// draw to model.
//
//   FAMILY = the system's first-planet radius. Exactly three values occur:
//   544.0 / 672.0 / 896.0 (18.69 / 51.90 / 29.42 percent of 1081 systems over
//   21 fingerprint-distinct games).
//   RADIUS depends on (family, count) ONLY: the spread of any radius ACROSS
//   the three layout sets is <= 0.058 units = 0.0004 field cells (float
//   noise), so ONE radius table serves all three sets.
//   AZIMUTH depends on (set, family, count) — that is the only thing the sets
//   differ in. Set A is equiangular (n=4 gaps exactly {90,90,90,90}; n=5
//   {73.73,70.91,72.18,71.19,72.0} against 360/n=72); sets B and C are
//   irregular and are carried VERBATIM, not derived.
//
// Units: radius in the vendor's field units (kFieldWorldPerCell = 160 units
// per field cell at the record zoom); azimuth in DEGREES as atan2(z, x) in
// the vendor's field plane, exactly as read from the saves. Radius strictly
// increases with orbit index in 17390/17390 measured systems and in every row
// below. Max radius 2216.383 units = 13.85 cells, and every measured planet
// projects inside BatModeWnd at the port's rest camera — the finite table is
// WHY the vendor never overflows the panel.
//
// WHICH SET A GAME GETS IS TRIGGER: UNKNOWN. It is fixed at game creation and
// is NOT a function of the star-name/planet-count seed (W7b: capture dirs
// sharing one galaxy fingerprint use different sets; within one dir the set
// never changes across its 20 saves). The port therefore draws ONE set per
// game from its own seeded stream UNIFORMLY over the three sets — a NAMED
// SEAM, not a vendor-law claim (the corpus is re-saves of a handful of games,
// so its per-game set counts measure our capture habits, not the vendor's
// draw; W7b says so and a later iteration with fresh vendor games can
// re-weight). The FAMILY is likewise drawn per system over the measured mix
// kPlanetFieldFamilyWeights below.
//
// clang-format off

inline constexpr double kPlanetFieldRadiiUnits[3][5][5] = {
    {  // family 544 (first-planet radius)
        {544.000   , 0.0, 0.0, 0.0, 0.0},   // n=1
        {544.000   , 896.000   , 0.0, 0.0, 0.0},   // n=2
        {544.000   , 889.116   , 1218.524  , 0.0, 0.0},   // n=3
        {544.000   , 896.000   , 1216.000  , 1568.000  , 0.0},   // n=4
        {544.000   , 880.436   , 1216.421  , 1555.213  , 1882.296  },   // n=5
    },
    {  // family 672 (first-planet radius)
        {672.000   , 0.0, 0.0, 0.0, 0.0},   // n=1
        {672.000   , 992.000   , 0.0, 0.0, 0.0},   // n=2
        {672.000   , 1004.311  , 1333.675  , 0.0, 0.0},   // n=3
        {672.000   , 992.000   , 1344.000  , 1664.000  , 0.0},   // n=4
        {672.000   , 1011.929  , 1331.754  , 1670.449  , 1983.484  },   // n=5
    },
    {  // family 896 (first-planet radius)
        {896.000   , 0.0, 0.0, 0.0, 0.0},   // n=1
        {896.000   , 1216.000  , 0.0, 0.0, 0.0},   // n=2
        {896.000   , 1218.524  , 1547.953  , 0.0, 0.0},   // n=3
        {896.000   , 1216.000  , 1568.000  , 1888.000  , 0.0},   // n=4
        {896.000   , 1214.315  , 1555.213  , 1900.972  , 2216.332  },   // n=5
    },
};

inline constexpr double kPlanetFieldAzimuthDeg[3][3][5][5] = {
    {  // layout set A
        {  // family 544
            {0.000     , 0.0, 0.0, 0.0, 0.0},   // n=1
            {0.000     , 180.000   , 0.0, 0.0, 0.0},   // n=2
            {0.000     , -120.256  , 119.932   , 0.0, 0.0},   // n=3
            {0.000     , -90.000   , 180.000   , 90.000    , 0.0},   // n=4
            {0.000     , -70.907   , -144.638  , 143.366   , 72.181    },   // n=5
        },
        {  // family 672
            {0.000     , 0.0, 0.0, 0.0, 0.0},   // n=1
            {0.000     , 180.000   , 0.0, 0.0, 0.0},   // n=2
            {0.000     , -120.651  , 120.256   , 0.0, 0.0},   // n=3
            {0.000     , -90.000   , 180.000   , 90.000    , 0.0},   // n=4
            {0.000     , -71.565   , -144.782  , 143.569   , 72.150    },   // n=5
        },
        {  // family 896
            {0.000     , 0.0, 0.0, 0.0, 0.0},   // n=1
            {0.000     , 180.000   , 0.0, 0.0, 0.0},   // n=2
            {0.000     , -119.932  , 119.745   , 0.0, 0.0},   // n=3
            {0.000     , -90.000   , 180.000   , 90.000    , 0.0},   // n=4
            {0.000     , -71.565   , -143.366  , 143.902   , 72.350    },   // n=5
        },
    },
    {  // layout set B
        {  // family 544
            {-16.094   , 0.0, 0.0, 0.0, 0.0},   // n=1
            {-16.094   , 56.956    , 0.0, 0.0, 0.0},   // n=2
            {-16.094   , 19.698    , -15.631   , 0.0, 0.0},   // n=3
            {-16.094   , 146.956   , 30.440    , -148.523  , 0.0},   // n=4
            {-16.094   , -56.586   , 68.157    , -128.801  , 97.567    },   // n=5
        },
        {  // family 672
            {61.279    , 0.0, 0.0, 0.0, 0.0},   // n=1
            {61.279    , 126.850   , 0.0, 0.0, 0.0},   // n=2
            {61.279    , -49.743   , -177.520  , 0.0, 0.0},   // n=3
            {61.279    , -143.150  , -74.684   , 79.931    , 0.0},   // n=4
            {61.279    , 73.899    , -90.717   , 147.377   , -121.772  },   // n=5
        },
        {  // family 896
            {-123.044  , 0.0, 0.0, 0.0, 0.0},   // n=1
            {-123.044  , 30.440    , 0.0, 0.0, 0.0},   // n=2
            {-123.044  , 104.504   , -171.904  , 0.0, 0.0},   // n=3
            {-123.044  , 120.440   , -58.523   , 123.903   , 0.0},   // n=4
            {-123.044  , 129.456   , -55.534   , -163.065  , 132.046   },   // n=5
        },
    },
    {  // layout set C
        {  // family 544
            {81.150    , 0.0, 0.0, 0.0, 0.0},   // n=1
            {81.150    , 169.030   , 0.0, 0.0, 0.0},   // n=2
            {81.150    , 144.700   , 74.265    , 0.0, 0.0},   // n=3
            {81.150    , -100.970  , 122.201   , 123.170   , 0.0},   // n=4
            {81.150    , 85.161    , 159.604   , 147.376   , -73.892   },   // n=5
        },
        {  // family 672
            {100.518   , 0.0, 0.0, 0.0, 0.0},   // n=1
            {100.518   , 85.666    , 0.0, 0.0, 0.0},   // n=2
            {100.518   , -107.461  , -161.968  , 0.0, 0.0},   // n=3
            {100.518   , 175.666   , -64.874   , -38.826   , 0.0},   // n=4
            {100.518   , 6.244     , -74.076   , 26.776    , 48.014    },   // n=5
        },
        {  // family 896
            {-10.970   , 0.0, 0.0, 0.0, 0.0},   // n=1
            {-10.970   , 122.201   , 0.0, 0.0, 0.0},   // n=2
            {-10.970   , -165.600  , 106.869   , 0.0, 0.0},   // n=3
            {-10.970   , -147.799  , -146.830  , -48.690   , 0.0},   // n=4
            {-10.970   , -137.527  , -139.357  , 21.792    , -91.971   },   // n=5
        },
    },
};

// clang-format on

// Layout set index into kPlanetFieldAzimuthDeg (0=A equiangular, 1=B, 2=C).
enum class PlanetLayoutSet : int { kA = 0, kB = 1, kC = 2 };
inline constexpr int kPlanetLayoutSetCount = 3;
// The measured family MIX: 544 -> 202, 672 -> 561, 896 -> 318 of the 1081
// systems over the 21 fingerprint-distinct games (18.69 / 51.90 / 29.42 %).
// Integer weights so the port's draw is exact and reproducible.
inline constexpr int kPlanetFieldFamilyWeights[3] = {202, 561, 318};

// The measured radius ladder for (family, planet count): 5 entries, the first
// `planetCount` of which are the radii of orbits 0..planetCount-1. Returns
// nullptr for family outside 0..2 or count outside 1..5 (the census never
// exceeds 5 planets per system; MapConfig::maxPlanets is 5).
inline constexpr const double* planetFieldRadii(int family, int planetCount) {
    if (family < 0 || family > 2) return nullptr;
    if (planetCount < 1 || planetCount > 5) return nullptr;
    return kPlanetFieldRadiiUnits[family][planetCount - 1];
}
// The measured azimuth sequence (DEGREES, atan2(z,x)) for
// (layout set, family, planet count); nullptr for out-of-range indices.
inline constexpr const double* planetFieldAzimuthDeg(int set, int family,
                                                     int planetCount) {
    if (set < 0 || set > 2) return nullptr;
    if (family < 0 || family > 2) return nullptr;
    if (planetCount < 1 || planetCount > 5) return nullptr;
    return kPlanetFieldAzimuthDeg[set][family][planetCount - 1];
}


struct Planet {
    int index = 0;       // 0-based orbit slot
    std::string name;    // "<star base> <roman>", docs/re/mapgen.md §3
    // tQ11-PLANETPOS (docs/re/_wip_tQ11PLANETPOS.md W1/W2/W7): the vendor's
    // planet record (stride 123, name at +0x24) carries the SYSTEM-VIEW FIELD
    // POSITION as float x at rec+0x00 and float z at rec+0x08, with y == 0.0
    // on all 50290 census planets (planets lie exactly ON the field plane).
    // The system view projects THAT triple through the field camera at camera
    // height — verified 3/3 against the tP9SHIPGONE W3/W4 paint dump (see the
    // W1/W2 sections of the note); the port's golden-angle spiral is REFUTED.
    // fx/fz are the port's stand-in for rec+0x00/+0x08: mapgen fills them from
    // the MEASURED TABLE above (planetFieldRadii / planetFieldAzimuthDeg)
    // rather than generating them, because the vendor looks positions up
    // rather than drawing them (W7). The only random choices are WHICH of the
    // three layout sets the game uses and WHICH family a system gets — both
    // drawn from splitmix64(seed, star slot) rather than rng_, so the seeded
    // trajectory and gate 3l byte-identity are untouched (the t399 Star.z
    // precedent); the vendor's selector for both is TRIGGER: UNKNOWN.
    // Units: the vendor's field units, 160 per field cell at the record zoom
    // (kFieldWorldPerCell). Radius strictly increases with orbit index, as in
    // 17390/17390 measured vendor systems.
    double fx = 0.0;
    double fz = 0.0;
};

// tP10-SHIPCMD (docs/re/_wip_tP10SHIPCMD.md F3): the (layout set, family)
// pair for a (seed, star slot) — THE ONE DRAW SEQUENCE behind
// Planet::fx/fz, extracted from MapGenerator::generate so the LOAD path can
// re-derive the positions the save does not carry. Both draws are
// splitmix64 of (seed, slot) and consume NO other stream state, so the pair —
// and therefore every planet position — is a PURE FUNCTION of (seed, slot)
// for a fixed planet count. Draw (1) the layout set, once per game, uniformly
// over the three measured sets (W7b: fixed for a whole game; the corpus
// cannot estimate weights, so uniform is a NAMED SEAM not a vendor law).
// Draw (2) the family per system over the measured mix
// kPlanetFieldFamilyWeights {202,561,318} = 18.69/51.90/29.42 % of 1081
// systems (W7). Both keyed off seed/slot only, so the engine rng_ trajectory
// is untouched (gate 3l byte-identity; the t399 Star.z precedent).
inline void planetFieldLayoutFor(unsigned seed, size_t slot, int* layoutSet,
                                 int* family) {
    auto smx = [](uint64_t h) {
        h ^= h >> 30; h *= 0xBF58476D1CE4E5B9ull;
        h ^= h >> 27; h *= 0x94D049BB133111EBull;
        h ^= h >> 31;
        return h;
    };
    *layoutSet = static_cast<int>(
        smx(static_cast<uint64_t>(seed) * 0x9E3779B97F4A7C15ull ^
            0x4C4159u) %
        static_cast<uint64_t>(kPlanetLayoutSetCount));
    constexpr int kFamilyWeightTotal =
        kPlanetFieldFamilyWeights[0] + kPlanetFieldFamilyWeights[1] +
        kPlanetFieldFamilyWeights[2];
    const uint64_t sysmix =
        static_cast<uint64_t>(seed) * 0x9E3779B97F4A7C15ull +
        static_cast<uint64_t>(slot) * 0xD1B5BA8D4B2B2A1ull + 0x51ED7ull;
    const uint32_t famRoll =
        static_cast<uint32_t>(smx(sysmix ^ 0x46414Dull) %
                              static_cast<uint64_t>(kFamilyWeightTotal));
    *family = 1;
    if (famRoll < static_cast<uint32_t>(kPlanetFieldFamilyWeights[0]))
        *family = 0;
    else if (famRoll >=
             static_cast<uint32_t>(kPlanetFieldFamilyWeights[0] +
                                   kPlanetFieldFamilyWeights[1]))
        *family = 2;
}

// Fills p.fx/p.fz for every planet of ONE star from the measured table (the
// W7 lookup above) keyed by (seed, slot). THE LOAD PATH MUST CALL THIS: the
// save format stores a planet's index + name ONLY (camsave.cpp
// writeCampaignStateInto), so fx/fz are DERIVED state like scoreStars_ — a
// galaxy read back from a save carries 0/0 unless it is re-derived, and 0/0
// projects to the field's principal point, stacking every planet of every
// system ON the sun (tP10-SHIPCMD F2: the load path never called anything, so
// the mapgen.h "positions regenerate from the seed" claim was aspirational).
// Measured exact against the user's own save: re-deriving reproduces the
// generated positions bit-for-bit for the same (seed, slot, count) —
// probe_tp10shipcmd.cpp `regen` leg, 100/100 star slots / 313/313 planets.
// A planet count outside 1..5 falls back to the n=5 ladder row (the mapgen
// fallback, kept verbatim) and clamps to the row's 5 entries.
inline void applyPlanetFieldPositions(std::vector<Planet>& planets,
                                      unsigned seed, size_t slot) {
    int layoutSet = 0, family = 1;
    planetFieldLayoutFor(seed, slot, &layoutSet, &family);
    const int n = static_cast<int>(planets.size());
    const double* radii = planetFieldRadii(family, n);
    const double* azdeg = planetFieldAzimuthDeg(layoutSet, family, n);
    if (radii == nullptr || azdeg == nullptr) {  // the mapgen fallback
        radii = planetFieldRadii(family, 5);
        azdeg = planetFieldAzimuthDeg(layoutSet, family, 5);
        if (radii == nullptr || azdeg == nullptr) return;
    }
    for (int k = 0; k < n; ++k) {
        if (k >= 5) break;  // the measured table has 5 entries (W6)
        const double az = azdeg[k] * (3.14159265358979323846 / 180.0);
        planets[size_t(k)].fx = radii[k] * std::cos(az);  // vendor rec+0x00
        planets[size_t(k)].fz = radii[k] * std::sin(az);  // vendor rec+0x08
    }
}

struct Star {
    int id = 0;
    int x = 0, y = 0;    // logical map units (kMapSize grid, OQ-012)
    // t399: field depth. The ORIGINAL's star position is f32[x,y,z] on a
    // sphere (r1-savestate.md OQ-012(c): shell radius x random unit vector,
    // z uniform-marginal). z here is a PURE function of (seed, slot) —
    // splitmix64, NOT the engine rng_ — so adding it cannot shift any
    // seeded trajectory (gate 3l byte-identity law); sim consumers (lane
    // distance, combat) keep using x/y. Scaled to the star's shell radius.
    int z = 0;
    int type = 0;        // index into StarStats rows, docs/re/mapgen.md §1
    std::string name;    // base name, unnumbered (§2)
    std::vector<Planet> planets;
};

// Undirected star lane.
// tSYS2LANES-7 CONNECTOR FLAG (docs/re/_wip_tSYS2LANES6.md F2-F4,
// _wip_tSYS2LANES7.md): the vendor lane pool is BUILT AT MAP BUILD (0x234a4
// memsets the pool, generator 0x23e00 appends per-cluster lanes, then the
// group-connection pass 0x2446c appends the inter-cluster CONNECTOR edges
// LAST and sets lane+0x23 bit0 on each lane it creates (0x247f7); the flag
// is NEVER cleared — exhaustive byte sweep tSYS2LANES-5). Measured across
// 34 banks + the tutorial: the flagged tail set is exactly the edge set that
// merges the head graph to ONE component. AMENDED tSYS2LANES-9 (docs/re/
// _wip_tSYS2LANES9.md F3, flag byte read directly on both vendor maps): the
// tail is NOT purely the merge set — the campaign head has 6 components
// needing 5 merges but its tail carries 8 edges, 5 merges + 3 cycle-closers,
// and the tutorial's 6-edge tail has 5 merges + 1. Port
// analogue: `connector` = true on the lanes whose addition merged two
// components (union-find at build). Consequences wired at the two vendor
// flag readers: cosmos lane colour (0x29c81 mode-0 override -> red ramp
// 0x70+(c>>1), ui.cpp lane draw) and the system-view hover text 'Red Link'
// (0x1dd33/0x1dd45) + lanes.shp record selector lane+0x23&3 (0x1d612; live
// census {0:50,1:8} -> flagged lanes pick rec 1).
struct Lane {
    int a = 0, b = 0;
    bool connector = false;
};

// tSYS2LANES-8 (docs/re/_wip_tSYS2LANES8.md F1-F5): the vendor's per-CLASS
// lane cap, WORD table image 0x88f76 == data-segment 0x63c6 (0x88f76 -
// 0x82bb0 == 0x63c6 — the two disasm displacements are ONE table). Read at
// find-or-create 0x21ad8 (0x21b2c/0x21b45: refuse the lane when EITHER
// endpoint's lane count [star+0x44] equals cap[class]), in the generator
// 0x23e00 (0x23e96/0x23f1b skip saturated candidates) and in the group-
// connection pass 0x2446c (0x24558/0x24590 select bridge members BY REMAINING
// SLACK cap-count) — so the cap binds EVERYWHERE; the tSYS2LANES-7 premise
// "connectors bypass the cap" is REFUTED. Table VALUES measured in RAM:
// WORDs at DS+0x63c6 are byte-identical to the image in 643 banked saves
// (scripts/tSYS2LANES8_measure4.py), and the cap index — star record +0x00,
// record base = name-0x1c — spans exactly 0..12 across 32150 star samples,
// matching the 13 starstat types; observed per-class max degree never
// exceeds the table and saturates it (class 9 at 4 in 623 samples, class 11
// at 3 in 2532). Index identity vendor-class <-> starstat TYPE_ is tier-
// consistent (means 2.57-2.62 -> cap 6; 2.05-2.20 -> cap 4; 1.62-2.04 ->
// cap 3) — named inference, not measured identity.
inline int laneClassCap(int type) {
    static const int kCap[13] = {6, 6, 6, 6, 4, 4, 4, 4, 4, 4, 3, 3, 3};
    if (type < 0) return kCap[0];
    return type >= 13 ? kCap[12] : kCap[type];
}

struct Galaxy {
    int seed = 0;
    std::vector<Star> stars;
    std::vector<Lane> lanes;

    int degree(int starId) const;
    std::vector<int> neighbours(int starId) const;
    // BFS reachability from any star; used by tests (connectivity invariant).
    bool connected() const;
    double meanDegree() const;
};

struct MapConfig {
    // starCount: FRESH campaigns measured 50 systems exactly, 5/5 runs
    // (docs/re/r1-savestate.md 2026-10-06p star battery). The original's
    // GALAXY_MORE density cycle is MEASURED 2026-10-12 (mapgen.md
    // OQ-012(a)): Average 50 -> Dense 75 -> Very Dense 100 -> Vacuous 15
    // -> Sparse 25 -> wrap; default here = Average. Shell populations for
    // any size follow the MEASURED halving law (mapgen.md §OQ-025 t79;
    // shellRadiiFor in mapgen.cpp) — exact at all five densities.
    // minSeparation no longer gates placement (shells allow
    // overlap) but still pads the fit-to-map scale below.
    int starCount = 50;
    int mapSize = 1024;   // OQ-012 (snapshot bounds <= 639x479)
    int minSeparation = 60;
    int maxPlanets = 5;   // orbit numerals never exceed V in the snapshot
    unsigned seed = 1;
};

// Measured shell-population law (mapgen.md §OQ-025 t79): per-slot shell
// radius table for ANY galaxy size (shell0 = n/2+1 at 440, halving
// remainder through 365/290/215/140/65, tail at 50). tNGS P4: also drives
// the newgame preview starfield (docs/re/_wip_tNGS.md S15/S22).
std::vector<int> shellRadiiFor(int n);

class MapGenerator {
  public:
    MapGenerator(MapConfig cfg, const StarStats& stats, std::vector<std::string> names);

    // Throws std::logic_error only for impossible configs (too many stars for
    // the separation grid, fewer than 2 names). Normal use is fine.
    Galaxy generate() const;

  private:
    MapConfig cfg_;
    const StarStats* stats_;
    std::vector<std::string> names_;
};

}  // namespace ascend::game
