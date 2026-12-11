// SPDX-License-Identifier: GPL-3.0-or-later
// tSYS2LANES-10 — THE VENDOR GROUP/CONNECTOR PASS 0x2446c IS TRANSCRIBED.
//
// MEASURED LAW (docs/re/_wip_tSYS2LANES10.md F4/F5, scripts/tSYS2LANES10_sim.py):
// the caller loop 0x234a4 runs the group pass 0x2446c REPEATEDLY until the
// lane graph is one component (the count word game+0x32dd1 is zeroed by the
// group builder's memset at 0x2402f — 0x30701+0x26d0 == 0x32dd1 — and inc'd
// per flood root, so the caller's `= 2` at 0x234cd only forces the first
// entry). ONE PASS emits ONE LANE PER GROUP (loop i = 0..n_groups-1, create
// at 0x247dd unconditional), so a pass can close a CYCLE: the adjacency
// matrix game+0x32ddb is memset only by the head generator (0x23e1b) and
// never inside the loop.
// VERIFIED EDGE-FOR-EDGE AND IN CREATION ORDER on both vendor maps:
//   campaign  bank-play-20261111/49.sav : tail 8 = pass(6 groups -> 2) +
//     pass(2 -> 1); cycle-closers Phoebe-Willy, Philadelphia-Shlupp,
//     Vernunft-Atropos
//   tutorial  bank-t273-tutorial645/48.sav : tail 6 = one pass of 6 groups;
//     cycle-closer Sarsaparilla-Icarus
// Per group: SOURCE = max-slack (cap-degree) member, first member wins ties
// (0x2458a jle, best starts 0); HUB GROUP = nearest by distance to the
// group CENTROID (0x245ff..0x24687); TARGET = nearest hub-group member by
// truncated 3-D distance skipping adjacent (0x246e4) and zero-slack (0x2479c)
// members, first member wins ties; create via the capped 0x21ad8.
#include "game/mapgen.h"
#include "game/starstat.h"

#include <algorithm>
#include <functional>
#include <vector>

#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
using ascend::game::Galaxy;
using ascend::game::Lane;
using ascend::game::MapConfig;
using ascend::game::MapGenerator;
using ascend::game::StarStats;
namespace ag = ascend::game;

std::vector<std::vector<int>> componentsOf(const std::vector<Lane>& lanes, int n) {
    std::vector<std::vector<int>> adj(static_cast<size_t>(n));
    for (const auto& l : lanes) { adj[size_t(l.a)].push_back(l.b); adj[size_t(l.b)].push_back(l.a); }
    std::vector<char> seen(size_t(n), 0);
    std::vector<std::vector<int>> out;
    for (int s = 0; s < n; ++s) {
        if (seen[size_t(s)]) continue;
        std::vector<int> c{s}, st{s};
        seen[size_t(s)] = 1;
        while (!st.empty()) {
            int x = st.back(); st.pop_back();
            for (int y : adj[size_t(x)]) if (!seen[size_t(y)]) { seen[size_t(y)] = 1; c.push_back(y); st.push_back(y); }
        }
        out.push_back(c);
    }
    return out;
}

// Counts tail edges that close a cycle against the head graph, replaying the
// tail in CREATION order (a closer is an edge whose endpoints are already
// connected by head + earlier tail edges).
int closersOf(const std::vector<Lane>& head, const std::vector<Lane>& tail, int n) {
    std::vector<int> uf(static_cast<size_t>(n));
    for (int i = 0; i < n; ++i) uf[size_t(i)] = i;
    std::function<int(int)> find = [&](int x) {
        while (uf[size_t(x)] != x) { uf[size_t(x)] = uf[size_t(uf[size_t(x)])]; x = uf[size_t(x)]; }
        return x;
    };
    for (const auto& l : head) { const int a = find(l.a), b = find(l.b); if (a != b) uf[size_t(a)] = b; }
    int closers = 0;
    for (const auto& l : tail) {
        const int a = find(l.a), b = find(l.b);
        if (a == b) ++closers; else uf[size_t(a)] = b;
    }
    return closers;
}
}  // namespace

TEST(lane_connector_tail_carries_cycle_closers_tsys2lanes10) {
    REQUIRE_DATA();
    auto st = StarStats::load(ASCENDANCY_SOURCE_DIR "/extracted/ascend00/starstat.txt");
    CHECK(st.has_value());
    if (!st) return;
    std::string err;
    auto names = ascend::game::loadStarNames(ASCENDANCY_SOURCE_DIR "/extracted/ascend00/names.txt", &err);
    // THE DISTINGUISHING PIN: a merge-only tail can NEVER contain a
    // cycle-closer; the transcribed vendor pass emits them (vendor maps: 3 of
    // 8 campaign, 1 of 6 tutorial). Over 25 seeds at least one map must show
    // one, and no seed may ever exceed the vendor-law bound.
    int seeds_with_closers = 0;
    for (unsigned s = 1; s <= 25; ++s) {
        MapConfig cfg;
        cfg.seed = s * 7919u;
        Galaxy g = MapGenerator(cfg, *st, names).generate();
        const int n = int(g.stars.size());
        std::vector<Lane> head, tail;
        for (const auto& l : g.lanes) (l.connector ? tail : head).push_back(l);
        const auto hc = componentsOf(head, n);
        // One lane per group per pass: tail >= headComps-1 (each pass emits
        // exactly its group count; the last pass may close more than it
        // merges). Upper bound: two passes is enough here, so tail <= 2*(hc-1)
        // is NOT law; use the per-pass bound the loop enforces — tail is at
        // most headComps + (second-pass groups) and the second pass is at most
        // the first pass's group count, so tail <= 2*headComps.
        const int closers = closersOf(head, tail, n);
        CHECK(int(tail.size()) >= int(hc.size()) - 1);
        CHECK(int(tail.size()) <= 2 * int(hc.size()));
        // tail = merges + closers, and a connected tail merges exactly
        // headComps-1 components, so closers is the excess over a spanning
        // completion — the quantity a merge-only pass can never produce.
        CHECK(closers == int(tail.size()) - (int(hc.size()) - 1));
        if (closers > 0) ++seeds_with_closers;
        // CAP LAW STILL BINDS (tSYS2LANES-8): every creation goes through the
        // capped find-or-create 0x21ad8 (0x21b36/0x21b4d refuse at cap).
        std::vector<int> deg(size_t(n), 0);
        for (const auto& l : g.lanes) { ++deg[size_t(l.a)]; ++deg[size_t(l.b)]; }
        for (int i = 0; i < n; ++i)
            CHECK(deg[size_t(i)] <= ag::laneClassCap(g.stars[size_t(i)].type));
        CHECK(g.connected());
    }
    CHECK(seeds_with_closers > 0);  // a merge-only implementation FAILS this
}

TEST(lane_connector_pass_is_deterministic_tsys2lanes10) {
    REQUIRE_DATA();
    auto st = StarStats::load(ASCENDANCY_SOURCE_DIR "/extracted/ascend00/starstat.txt");
    CHECK(st.has_value());
    if (!st) return;
    std::string err;
    auto names = ascend::game::loadStarNames(ASCENDANCY_SOURCE_DIR "/extracted/ascend00/names.txt", &err);
    // The pass has no RNG input; same seed must give byte-identical tails
    // (the group order is flood discovery order over star index, and both
    // distance tie-breaks are first-wins — no iteration-order freedom).
    for (unsigned s : {1u, 42u, 123u}) {
        MapConfig cfg;
        cfg.seed = s * 7919u;
        Galaxy a = MapGenerator(cfg, *st, names).generate();
        Galaxy b = MapGenerator(cfg, *st, names).generate();
        CHECK(a.lanes.size() == b.lanes.size());
        for (size_t i = 0; i < a.lanes.size() && i < b.lanes.size(); ++i) {
            CHECK(a.lanes[i].a == b.lanes[i].a);
            CHECK(a.lanes[i].b == b.lanes[i].b);
            CHECK(a.lanes[i].connector == b.lanes[i].connector);
        }
    }
}
