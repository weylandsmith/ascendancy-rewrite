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
        // (2) MERGE LAW: no connector joins two stars already connected by
        // the HEAD lanes alone (the measured 0/8 + 0/6 redundancy law).
        std::vector<Lane> head;
        for (const auto& l : g.lanes) if (!l.connector) head.push_back(l);
        auto headComps = components(head, n);
        std::vector<int> compOf(n, -1);
        for (size_t ci = 0; ci < headComps.size(); ++ci)
            for (int s2 : headComps[ci]) compOf[s2] = int(ci);
        for (const auto& l : g.lanes)
            if (l.connector) CHECK(compOf[l.a] != compOf[l.b]);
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
        // (5) the connector set is the size of a spanning completion:
        // head components - 1 (each merge reduces the count by exactly one).
        CHECK(nConn == int(headComps.size()) - 1);
        // (6) the galaxy stays CONNECTED and mean degree stays in the
        // measured band (2.225 +- 0.35).
        CHECK(g.connected());
        CHECK(g.meanDegree() > 2.225 - 0.35 && g.meanDegree() < 2.225 + 0.35);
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
