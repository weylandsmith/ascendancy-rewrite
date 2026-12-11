// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
// Galaxy generator. Model + citations: docs/re/mapgen.md section 4.
// Deterministic: the same Config/seed produces a byte-identical galaxy.

#include <cstdint>
#include <random>
#include <string>
#include <vector>

#include "game/starstat.h"

namespace ascend::game {

struct Planet {
    int index = 0;       // 0-based orbit slot
    std::string name;    // "<star base> <roman>", docs/re/mapgen.md §3
};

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
