// SPDX-License-Identifier: GPL-3.0-or-later
// tSYS2LANES-7 (seam L1 port): THE CONNECTOR-LANE FLAG + THE VENDOR LANE
// COLOUR LAW.
//
// MEASURED LAW (docs/re/_wip_tSYS2LANES6.md F2-F4, _wip_tSYS2LANES7.md):
//  * The vendor lane pool is built at map build (0x234a4): the generator
//    0x23e00 appends per-cluster lanes, then the group-connection pass
//    0x2446c appends the inter-cluster CONNECTOR edges LAST and sets
//    lane+0x23 bit0 on every lane it creates (0x247f7); the flag is NEVER
//    cleared (exhaustive byte sweep, tSYS2LANES-5).
//  * Census (34 banks + tutorial): flagged lanes == the edges that MERGE the
//    head graph to ONE component, 0/8 and 0/6 redundant, and they form the
//    ARRAY TAIL (flag == index >= head count).
//  * Colour law 0x29c2f..0x29c92 (mode [obj+0x58a] == 0, the init default):
//    non-connector idx = 0x68 + c (blue depth ramp); the LAST override
//    0x29c81 (BYTE[lane+0x23] & 1) -> idx = 0x70 + (c>>1), the RED ramp
//    game.pal 0x70..0x73 = (18,0,0)/(24,0,0)/(30,0,0)/(35,0,0) — measured
//    from extracted/ascend01/data/game.pal; the t338 capture's red lane px
//    are pal 112 = 0x70 (_wip_tSYS2LANES.md F4).
//  * Depth band c (0x29bd5 ladder): d from (depthA+depthB)*ds:0xfd4 +
//    ds:0x105e with MEASURED constants ds:0xfd4 = 0.5f, ds:0x105e =
//    -1500.0f (banked saves 50-54.sav, _wip_tSYS2LANES7.md F1) — i.e. the
//    MIDPOINT of the endpoints' field-centred depth; thresholds
//    d>220->0, >147->1, >73->2, >0->3, >-73->4, >-147->5, >-220->6, else 7
//    (ecx pre-set 7 at 0x29bca).
//  * Hover text law 0x1dd33/0x1dd45: 'Star Lane' overwritten by 'Red Link'
//    when lane+0x23 bit0 is set (_wip_tSYS2HOVER.md F4).
//  * lanes.shp record selector lane+0x23 & 3 (producer 0x1d612..0x1d627);
//    the 56.sav census is {0: 50, 1: 8} -> flagged lanes pick rec 1.
#include "game/mapgen.h"
#include "game/starstat.h"
#include "ui/cam3d.h"
#include "ui/sysview.h"

#include <algorithm>
#include <functional>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <vector>

#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace fs = std::filesystem;
using ascend::game::Galaxy;
using ascend::game::Lane;
using ascend::game::MapConfig;
using ascend::game::MapGenerator;
using ascend::game::StarStats;
namespace ag = ascend::game;

// Seeded campaign factory (test_campaign.cpp shim, t202b/t291 precedent).
ag::Campaign makeCampaignSized(unsigned seed, int aiCount, int starCount);

namespace {

const fs::path kRepo = ASCENDANCY_SOURCE_DIR;

std::vector<std::vector<int>> components(const std::vector<Lane>& lanes,
                                         int n) {
    std::vector<std::vector<int>> adj(n);
    for (const auto& l : lanes) { adj[l.a].push_back(l.b); adj[l.b].push_back(l.a); }
    std::vector<char> seen(n, 0);
    std::vector<std::vector<int>> out;
    for (int s = 0; s < n; ++s) {
        if (seen[s]) continue;
        std::vector<int> comp{s}, st{s};
        seen[s] = 1;
        while (!st.empty()) {
            int x = st.back(); st.pop_back();
            for (int y : adj[x]) if (!seen[y]) { seen[y] = 1; comp.push_back(y); st.push_back(y); }
        }
        out.push_back(comp);
    }
    return out;
}

}  // namespace

TEST(lane_connector_flag_is_the_merge_set_tsys2lanes7) {
    REQUIRE_DATA();
    auto st = StarStats::load(kRepo / "extracted" / "ascend00" / "starstat.txt");
    CHECK(st.has_value());
    if (!st) return;
    std::string err;
    auto names = ascend::game::loadStarNames(kRepo / "extracted" / "ascend00" / "names.txt", &err);
    for (unsigned s = 1; s <= 25; ++s) {
        MapConfig cfg;
        cfg.seed = s * 7919u;
        Galaxy g = MapGenerator(cfg, *st, names).generate();
        const int n = int(g.stars.size());
        // (1) TAIL LAW (the 34-bank census invariant flag == index >= head
        // count): once a connector appears, every later lane is one.
        bool seenConn = false;
        int nConn = 0;
        for (const auto& l : g.lanes) {
            if (l.connector) { seenConn = true; ++nConn; }
            else CHECK(!seenConn);
        }
        // (2) VENDOR TAIL LAW (tSYS2LANES-10, docs/re/_wip_tSYS2LANES10.md
        // F4/F5). The old comment here claimed the vendor tail is the merge
        // set with "0/8 + 0/6 redundant" — REFUTED by tSYS2LANES-9 F3 (flag
        // byte lane+0x23 bit0 read directly: campaign 5 merges + 3
        // cycle-closers, tutorial 5 + 1). The generator pass 0x2446c is now
        // TRANSCRIBED, so the port reproduces the redundancy instead of
        // suppressing it: the CHECK below pins the structural law the pass
        // actually has (see (5)) and that tail edges are a superset of a
        // spanning completion, i.e. NEVER short of one.
        std::vector<Lane> head;
        std::vector<Lane> tail;
        for (const auto& l : g.lanes) { if (l.connector) tail.push_back(l); else head.push_back(l); }
        auto headComps = components(head, n);
        // (3) COMPLETION LAW: head + connectors is exactly ONE component
        // (head+tail = 1 component in both measured maps).
        CHECK(components(g.lanes, n).size() == 1u);
        // (3b) HEAD-DISCONNECTION LAW: the head set alone must be
        // DISCONNECTED (the vendor head graph is 7 components / 47 stars,
        // _wip_tSYS2LANES6 F4; a generator whose greedy set is already
        // connected has no connector pass to model — the mutant "flag
        // never set" passes (2)/(5) only by making head the whole graph).
        CHECK(headComps.size() >= 2u);
        CHECK(nConn >= 1);
        // (4) no duplicate edge anywhere (the allocator adjacency guard
        // 0x2486b: "no duplicate lane, ever" — 0 dupes in 34 banks).
        std::vector<uint64_t> keys;
        for (const auto& l : g.lanes)
            keys.push_back((uint64_t)std::min(l.a, l.b) << 16 |
                           (uint64_t)std::max(l.a, l.b));
        std::sort(keys.begin(), keys.end());
        CHECK(std::adjacent_find(keys.begin(), keys.end()) == keys.end());
        // (5) TAIL SHAPE LAW (tSYS2LANES-10): the group pass emits ONE LANE
        // PER GROUP PER PASS (0x244dc..0x24823 runs i = 0..n_groups-1 and the
        // create at 0x247dd is unconditional), so the tail is a spanning
        // completion PLUS cycle-closers and NEVER short of one:
        //     nConn >= headComps - 1
        // with equality only when every pass merged every group. Vendor
        // counts: campaign 8 lanes over a 6-component head (5 merges + 3
        // closers), tutorial 6 over 6 (5 merges + 1 closer) — reproduced
        // edge-for-edge and in creation order by scripts/tSYS2LANES10_sim.py.
        // The old CHECK here was `nConn == headComps - 1`, which is the
        // merge-only Kruskal law that tSYS2LANES-9 F3 refuted on the vendor
        // maps; it is replaced by the inequality plus the closer-existence
        // pin in lane_connector_tail_has_closers_tsys2lanes10.
        CHECK(nConn >= int(headComps.size()) - 1);
        // (6) the galaxy stays CONNECTED, and the density law is the
        // MEASURED HEAD LAW (tSYS2LANES-9 F4: the vendor generator 0x23e00
        // gives AT MOST ONE head lane per star — a star at cap at its own
        // turn gets none, 0x23e96 — so head <= n_stars, with equality on the
        // two vendor maps because no vendor star was capped at its own turn;
        // the tSYS2LANES-8 "head == n EXACTLY" was an observation on those
        // two maps, not the law). Mean degree = 2*(head+conn)/n exactly.
        // Port over 200 seeds WITH the transcribed group pass: head 47..50
        // (mean 49.77), tail mean 6.54 (min 2 max 12), mean degree 2.252 vs
        // the vendor's measured 2.32 (50+8) / 2.24 (50+6) — the gap that the
        // merge-only tail used to leave (mean 4.92 lanes, degree 2.19) is
        // closed to within the two-map sampling spread.
        int headN = 0;
        for (const auto& l : g.lanes) if (!l.connector) ++headN;
        CHECK(headN <= n);
        CHECK(headN >= n - 4);   // measured port floor 47 over 200 seeds
        CHECK(g.connected());
        CHECK(std::abs(g.meanDegree() -
                       (2.0 * (headN + nConn) / n)) < 1e-9);
        CHECK(g.meanDegree() >= 1.8 && g.meanDegree() < 2.8);
    }
}

TEST(lane_ramp_index_law_tsys2lanes7) {
    // The 0x29c2f..0x29c92 index law (mode 0): non-connector 0x68+c over the
    // eight blue bands; connector 0x70+(c>>1) over the four red bands.
    for (int c = 0; c < 8; ++c) {
        CHECK(ascend::ui::laneRampIndex(false, c) == 0x68 + c);
        CHECK(ascend::ui::laneRampIndex(true, c) == 0x70 + (c >> 1));
        CHECK(ascend::ui::laneRampIndex(true, c) >= 0x70);
        CHECK(ascend::ui::laneRampIndex(true, c) <= 0x73);
    }
    // The vendor 8-band ladder 0x29bd5..0x29c2f (ecx pre-set 7):
    auto band = [](int d) { return ascend::ui::laneDepthBand(double(d)); };
    CHECK(band(221) == 0);
    CHECK(band(220) == 1);   // cmp/jle: 220 is band 1, NOT 0
    CHECK(band(148) == 1);
    CHECK(band(147) == 2);
    CHECK(band(74) == 2);
    CHECK(band(73) == 3);
    CHECK(band(1) == 3);
    CHECK(band(0) == 4);     // test edi,edi / jle: 0 is band 4
    CHECK(band(-72) == 4);
    CHECK(band(-73) == 5);
    CHECK(band(-146) == 5);
    CHECK(band(-147) == 6);
    CHECK(band(-219) == 6);
    CHECK(band(-220) == 7);  // ecx pre-set 7 at 0x29bca
    CHECK(band(-1000) == 7);
}

TEST(lane_connector_hover_and_wiring_tsys2lanes7) {
    REQUIRE_DATA();
    // FUNCTIONAL: the hover text law 0x1dd33/0x1dd45 — 'Star Lane' is
    // OVERWRITTEN by 'Red Link' when the lane's flag bit is set (port field
    // Lane::connector). Seed 2 (makeCampaignSized) has connectors (the
    // tSYS2LANES-7 seed sweep: conn 3..11 over 12 seeds, seed 2 -> 3).
    ag::Campaign camp = makeCampaignSized(2, 1, 50);
    const auto& g = camp.galaxy();
    int connLane = -1, plainLane = -1;
    for (size_t i = 0; i < g.lanes.size(); ++i) {
        if (g.lanes[i].connector && connLane < 0) connLane = int(i);
        if (!g.lanes[i].connector && plainLane < 0) plainLane = int(i);
    }
    CHECK(connLane >= 0);   // the default 50-star map always has connectors
    if (connLane < 0 || plainLane < 0) return;
    const auto& lc = g.lanes[size_t(connLane)];
    const int star = lc.a, far = lc.b;
    auto ht = ascend::ui::sysHoverText(
        camp, star,
        ascend::ui::SysHover{ascend::ui::SysHoverKind::Lane, connLane, false, far},
        "");
    // Connector lane: 'Red Link' (the overwrite wins; the ' to <star>'
    // appendage follows only when the endpoint star is viewer-visible,
    // gate 0x1dd9a — unforced here, so the prefix check is the law arm).
    CHECK(ht.line1.rfind("Red Link", 0) == 0);
    const auto& lp = g.lanes[size_t(plainLane)];
    auto hp = ascend::ui::sysHoverText(
        camp, lp.a,
        ascend::ui::SysHover{ascend::ui::SysHoverKind::Lane, plainLane, false, lp.b},
        "");
    CHECK(hp.line1.rfind("Star Lane", 0) == 0);

    // WIRING PINS (ui.cpp): the cosmos lane draw takes its colour through
    // the ramp law with the connector flag, and the system-view marker
    // selects its lanes.shp record by the flag (lane+0x23 & 3 law).
    std::ifstream f(kRepo / "rewrite/src/ui/ui.cpp");
    std::string src((std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());
    CHECK(!f.fail());
    CHECK(src.find("laneRampIndex(ln.connector, laneDepthBand(midZ))") !=
          std::string::npos);
    CHECK(src.find("ld.connector ? kLaneShapeRecordFlagged") != std::string::npos);
}

// tSYS2LANES-8 (docs/re/_wip_tSYS2LANES8.md): THE VENDOR PER-CLASS LANE-CAP
// TABLE. Image 0x88f76 == data-segment 0x63c6 (0x88f76-0x82bb0 == 0x63c6: the
// "two tables" of the disasm are ONE table seen through the two module
// windows). WORDS MEASURED in RAM: byte-identical to the image at DS+0x63c6
// in 643 banked saves (scripts/tSYS2LANES8_measure4.py). Index = star record
// +0x00 (record base = name-0x1c), domain 0..12 measured over 32150 star
// samples == the 13 starstat types. THE CAP BINDS EVERYWHERE: find-or-create
// 0x21ad8 refuses when EITHER endpoint's count equals cap (0x21b36/0x21b45),
// the generator 0x23e00 skips saturated candidates (0x23e96/0x23f1b), and the
// group-connection pass 0x2446c selects bridge members by REMAINING SLACK
// cap-count (0x24558/0x24590) — the tSYS2LANES-7 "connectors bypass the cap"
// premise is REFUTED. Measured maxima never exceed the table and saturate it
// (class 9 degree 4 in 623 star-samples, class 11 degree 3 in 2532).
TEST(lane_class_cap_table_tsys2lanes8) {
    // The measured table, verbatim.
    const int want[13] = {6, 6, 6, 6, 4, 4, 4, 4, 4, 4, 3, 3, 3};
    for (int t = 0; t < 13; ++t) CHECK(ascend::game::laneClassCap(t) == want[t]);
    // Tier law (the starstat mean-lanes tiers align exactly): types 0-3 cap
    // 6, 4-9 cap 4, 10-12 cap 3.
    for (int t = 0; t <= 3; ++t) CHECK(ascend::game::laneClassCap(t) == 6);
    for (int t = 4; t <= 9; ++t) CHECK(ascend::game::laneClassCap(t) == 4);
    for (int t = 10; t <= 12; ++t) CHECK(ascend::game::laneClassCap(t) == 3);
    // Out-of-domain clamps (the port's type index is bounded by StarStats at
    // 13 anyway; the clamp is defensive, pinned so it cannot silently drift).
    CHECK(ascend::game::laneClassCap(-1) == 6);
    CHECK(ascend::game::laneClassCap(13) == 3);
    CHECK(ascend::game::laneClassCap(99) == 3);
}

TEST(lane_class_cap_binds_generated_galaxies_tsys2lanes8) {
    REQUIRE_DATA();
    auto st = StarStats::load(kRepo / "extracted" / "ascend00" / "starstat.txt");
    CHECK(st.has_value());
    if (!st) return;
    std::string err;
    auto names = ascend::game::loadStarNames(kRepo / "extracted" / "ascend00" / "names.txt", &err);
    bool anySaturated = false;
    for (unsigned s = 1; s <= 40; ++s) {
        MapConfig cfg;
        cfg.seed = s * 104729u;
        Galaxy g = MapGenerator(cfg, *st, names).generate();
        // (1) NO star exceeds its class cap — total degree, connectors
        // included (the vendor gate is on the creation counter, which counts
        // EVERY lane: 0x21b77/0x21b85 inc both endpoints on every creation,
        // measured count == pool degree on 32150 stars).
        for (const auto& star : g.stars) {
            const int d = g.degree(star.id);
            CHECK(d <= ascend::game::laneClassCap(star.type));
            if (d == ascend::game::laneClassCap(star.type)) anySaturated = true;
        }
        // (2) THE CAP NEVER BLOCKS CONNECTIVITY (the vendor's assert path
        // 0x245a4 never fires on vendor maps; if the port's capped connector
        // pass ever needed its uncapped fallback, the galaxy would still be
        // connected but this simulation would find >1 component). Re-run the
        // capped Kruskal from the head set here and require 1 component.
        std::vector<int> uf(g.stars.size());
        for (size_t i = 0; i < uf.size(); ++i) uf[i] = int(i);
        std::function<int(int)> find = [&](int x) {
            while (uf[x] != x) { uf[x] = uf[uf[x]]; x = uf[x]; }
            return x;
        };
        std::vector<int> deg(g.stars.size(), 0);
        for (const auto& l : g.lanes) {
            if (l.connector) continue;
            ++deg[l.a]; ++deg[l.b];
            const int ra = find(l.a), rb = find(l.b);
            if (ra != rb) uf[ra] = rb;
        }
        // walk ALL pairs (the port walks distance order; connectivity itself
        // is order-independent as long as SOME capped bridge exists per cut)
        for (size_t i = 0; i < g.stars.size() && [&] {
                 int c = 0;
                 for (size_t k = 0; k < uf.size(); ++k) if (find(int(k)) == int(k)) ++c;
                 return c > 1;
             }(); ++i)
            for (size_t j = i + 1; j < g.stars.size(); ++j) {
                const int ra = find(int(i)), rb = find(int(j));
                if (ra == rb) continue;
                if (deg[i] >= ascend::game::laneClassCap(g.stars[i].type)) continue;
                if (deg[j] >= ascend::game::laneClassCap(g.stars[j].type)) continue;
                uf[ra] = rb; ++deg[i]; ++deg[j];
            }
        int comps = 0;
        for (size_t k = 0; k < uf.size(); ++k) if (find(int(k)) == int(k)) ++comps;
        CHECK(comps == 1);
        // (3) connectivity + the HEAD-LAW density identity (tSYS2LANES-9 F4:
        // the generator gives AT MOST one head lane per star, so
        // head <= n and mean == 2*(head+conn)/n; head == n only when no star
        // hits its cap before its own turn — see test 6 above).
        CHECK(g.connected());
        int headN = 0;
        for (const auto& l : g.lanes) if (!l.connector) ++headN;
        CHECK(headN <= int(g.stars.size()));
        CHECK(headN >= int(g.stars.size()) - 4);  // measured port floor 47/200
        CHECK(std::abs(g.meanDegree() -
                       (2.0 * int(g.lanes.size()) / int(g.stars.size()))) < 1e-9);
        CHECK(g.meanDegree() >= 1.8 && g.meanDegree() < 2.8);
    }
    // (4) THE CAP BITES (measured saturation in the vendor corpus: class 9 at
    // 4, class 11/12 at 3). A gate looser than the cap (e.g. the retired
    // mean gate, or cap+1) makes saturation unreachable for the low-cap
    // classes; this check fails if the generator can never saturate a class
    // cap. (Mutation: revert the gate to deg+1<=mean -> no star ever reaches
    // cap 4/3 -> anySaturated stays false -> CAUGHT.)
    CHECK(anySaturated);
}
