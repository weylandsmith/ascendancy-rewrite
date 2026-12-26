// SPDX-License-Identifier: GPL-3.0-or-later
// tP10-SHIPCMD-L4 POINT-ORDER PIN (docs/re/_wip_tP10SHIPL4.md F5b/F7/F8/F11).
// THE VENDOR CHAIN this pins (all addresses cited in the WIP doc):
//   TRIGGER  msg-4 click arm 0x1b0d6 (mode 2 -> 3 first click) / 0x1b11d
//            (mode 3 -> commit, posts COSMOSWnd msg 0x326 action 5 with the
//            pending point block [win+0x1d0a]);
//   CONSUMER 0x1638f: [ship+0x5d]:=7, [ship+0x5e]:=0, point triple ->
//            [ship+0x6a/0x6e/0x72] via the 0x15d8f common tail;
//   TURN ENGINE case-7 arm 0x41c56: owner gate, kind-4 gate, the 0x41ca1
//            target-request interlock, then re-post as march queue kind 3.
// The MARCH STEP RATE lives in that queue consumer and is NOT decoded
// (named residue F8c) — this file pins the port's LABELLED step law (one
// lane-mouth |T| per turn, kPointMarchStep in campaign.cpp) plus every
// MEASURED gate: the refusals, the interlock, arrival snap-and-clear, and
// the transient (never-serialised) nature of the order.
// The UI legs (arm/commit/cancel/rubber-band) are ui.cpp wiring of the
// cited arms; the semantic content is here.
#include "game/campaign.h"
#include "game/camsave.h"
#include "harness.h"

#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

namespace ag = ascend::game;
namespace fs = std::filesystem;

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif
static const fs::path kRepo = ASCENDANCY_SOURCE_DIR;

namespace {

struct Tables {
    ag::StarStats stats;
    std::vector<std::string> names;
    ag::ResearchTree tree;
    std::vector<ag::PlanetItem> items;
    std::vector<ag::Gizmo> gizmos;
    std::vector<ag::DipFile> ai;
};

const Tables& tables() {
    static const Tables t = [] {
        Tables x;
        std::string err;
        auto st = ag::StarStats::load((kRepo / "extracted/ascend00/starstat.txt").string(), &err);
        if (!st) std::abort();
        x.stats = *st;
        x.names = ag::loadStarNames((kRepo / "extracted/ascend00/names.txt").string(), &err);
        if (x.names.empty()) std::abort();
        x.tree = ag::ResearchTree::loadFromFile((kRepo / "extracted/ascend00/restree.txt").string(), err);
        x.items = ag::loadPlanItems((kRepo / "extracted/ascend00/planitem.txt").string(), err);
        if (x.items.size() != 39) std::abort();
        x.gizmos = ag::loadGizmos((kRepo / "extracted/ascend00/gizmos.txt").string(), err);
        if (x.gizmos.size() != 76) std::abort();
        for (int i = 0; i < 2; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
            if (!df.loadFromFile(path, &err)) std::abort();
            x.ai.push_back(std::move(df));
        }
        return x;
    }();
    return t;
}

// A minimal chain so advance() has lanes to walk (the point march must NOT
// touch lane state, and the lane march must not touch point state).
ag::Campaign fixture() {
    const Tables& t = tables();
    ag::Galaxy g;
    const char* nm[4] = {"Home", "Mid", "Far", "Yard"};
    for (int i = 0; i < 4; ++i) {
        ag::Star st;
        ag::Planet pl;
        pl.index = 0;
        pl.name = std::string(nm[i]) + " I";
        st.id = i;
        st.x = 100 * i;
        st.y = 0;
        st.name = nm[i];
        st.planets.push_back(pl);
        g.stars.push_back(st);
    }
    for (int i = 0; i + 1 < 4; ++i) g.lanes.push_back({i, i + 1});
    ag::CampaignConfig cfg;
    cfg.seed = 4243;
    cfg.aiCount = 2;
    cfg.freeForAll = false;
    std::string err;
    ag::Campaign c(cfg, g, &t.tree, t.items, t.gizmos, {t.ai[0], t.ai[1]}, {}, &err);
    if (!err.empty()) std::abort();
    c.setStarOwnerForTest(0, ag::kPlayer);
    c.setStarOwnerForTest(1, -1);
    c.setStarOwnerForTest(2, -1);
    c.setStarOwnerForTest(3, 1);
    return c;
}

// A kind-4 in-system field ship at star 0 with a seeded field triple
// (the posX/Y/Z triple the L4 point order writes — tQ11SHIPARMPORT W0).
ag::ShipInTransit fieldShip(int owner, int star) {
    ag::ShipInTransit sh;
    sh.owner = owner;
    sh.from = star;
    sh.target = star;
    sh.orbitStar = -1;  // kind-4 analog (in-system, not orbiting)
    sh.posX = 100.0f;
    sh.posY = 0.0f;
    sh.posZ = 0.0f;
    return sh;
}

}  // namespace

TEST(pointorder_issue_sets_the_record_t631l4) {
    REQUIRE_DATA();
    auto c = fixture();
    auto sh = fieldShip(ag::kPlayer, 0);
    c.setFleetForTest({sh});
    // The vendor consumer writes +0x5d=7, +0x5e=0, the triple +0x6a/6e/72;
    // the port's analog trio is pointOrder/orderX/Y/Z (campaign.h).
    const int idx = c.issueShipPointOrder(ag::kPlayer, 0, 1234.f, -56.f, 78.f);
    CHECK(idx == 0);
    const auto* s = c.fleetRowAt(0, -1);
    CHECK(s != nullptr);
    if (!s) return;
    CHECK(s->pointOrder);
    CHECK(s->orderX == 1234.f);
    CHECK(s->orderY == -56.f);
    CHECK(s->orderZ == 78.f);
    // The lane order target stays clear (the vendor's +0x5e := 0).
    CHECK(s->orderTarget == -1);
}

TEST(pointorder_refusals_t631l4) {
    REQUIRE_DATA();
    auto c = fixture();
    auto foreign = fieldShip(1, 3);
    auto orbiter = fieldShip(ag::kPlayer, 0);
    orbiter.orbitStar = 0;  // kind-3: the 0x41c78 kind gate refuses
    c.setFleetForTest({foreign, orbiter});
    // Foreign owner: the state-7 owner gate 0x41c56 ([ship+0x54]>>16 ==
    // player) refuses.
    CHECK(c.issueShipPointOrder(ag::kPlayer, 0, 10.f, 0.f, 0.f) == -1);
    // Orbiter (kind-3 analog): refuses (kind gate 0x41c78).
    CHECK(c.issueShipPointOrder(ag::kPlayer, 1, 10.f, 0.f, 0.f) == -1);
    // Out-of-range index.
    CHECK(c.issueShipPointOrder(ag::kPlayer, 7, 10.f, 0.f, 0.f) == -1);
    CHECK(!c.fleet()[0].pointOrder);
    CHECK(!c.fleet()[1].pointOrder);
}

TEST(pointorder_march_moves_and_arrives_t631l4) {
    REQUIRE_DATA();
    auto c = fixture();
    auto sh = fieldShip(ag::kPlayer, 0);
    sh.posX = 0.f;
    c.setFleetForTest({sh});
    // A point beyond one step: the march steps toward it once per turn
    // (the LABELLED step rate; the vendor's queue-consumer rate is the
    // named residue F8c).
    c.issueShipPointOrder(ag::kPlayer, 0, 10000.f, 0.f, 0.f);
    const float x0 = c.fleet()[0].posX;
    c.advance();
    const float x1 = c.fleet()[0].posX;
    CHECK(x1 > x0);              // moved toward the point
    CHECK(x1 < 10000.f);         // one step, not a teleport
    CHECK(c.fleet()[0].pointOrder);  // still marching
    // March to arrival: the order SNAPS to the point and CLEARS (the
    // case-7 arm's completion clears [+0x5d], the shared clear arm 0x41ded).
    for (int i = 0; i < 10 && c.fleet()[0].pointOrder; ++i) c.advance();
    CHECK(!c.fleet()[0].pointOrder);
    CHECK(c.fleet()[0].posX == 10000.f);
    CHECK(c.fleet()[0].posY == 0.f);
    CHECK(c.fleet()[0].posZ == 0.f);
    // Arrival does NOT change the ship's star/lane state (the vendor's
    // kind-7 ship is an IN-SYSTEM field ship, kind gate 0x41c78 — it never
    // hops a lane on a point order).
    CHECK(c.fleet()[0].target == 0);
    CHECK(c.fleet()[0].from == 0);
}

TEST(pointorder_lane_order_interlock_t631l4) {
    REQUIRE_DATA();
    // The vendor's state-7 arm 0x41ca1: a pending target request CLEARS the
    // point order. The port's analog: a LANE order (orderTarget set) issued
    // while a point order stands wins; the march leg clears pointOrder.
    auto c = fixture();
    auto sh = fieldShip(ag::kPlayer, 0);
    c.setFleetForTest({sh});
    c.issueShipPointOrder(ag::kPlayer, 0, 5000.f, 0.f, 0.f);
    CHECK(c.fleet()[0].pointOrder);
    const int idx = c.issueShipOrder(ag::kPlayer, 0, -1, 2);
    CHECK(idx >= 0);
    c.advance();
    // Lane order wins: the ship is marching the 0->2 chain (one hop per
    // turn, so it sits at star 1 mid-march with orderTarget still 2 —
    // target 1 would be a ONE-HOP arrival, and arrival consumes
    // orderTarget in expansionPhase), and the point order is dead.
    CHECK(!c.fleet()[0].pointOrder);
    CHECK(c.fleet()[0].orderTarget == 2);
    CHECK(c.fleet()[0].target == 1);
}

TEST(pointorder_is_transient_across_save_t631l4) {
    REQUIRE_DATA();
    // The order is TRANSIENT BY DESIGN (campaign.h pointOrder note): a save
    // keeps the ship's POSITION (posX/Y/Z serialise) but drops the pending
    // order — the ship resumes idle where it stood. No kSaveVersion bump
    // (the F2 lesson: a bump refuses every existing save). REAL round-trip
    // through the save format, not a field-copy stand-in.
    const Tables& t = tables();
    auto c = fixture();
    auto sh = fieldShip(ag::kPlayer, 0);
    sh.posX = 321.f;
    sh.posY = 12.f;
    sh.posZ = -45.f;
    c.setFleetForTest({sh});
    c.issueShipPointOrder(ag::kPlayer, 0, 5000.f, 10.f, -20.f);
    CHECK(c.fleet()[0].pointOrder);
    const std::vector<uint8_t> bytes = ag::serializeCampaign(c);
    ag::CampaignSaveTables tabs;
    tabs.tree = &t.tree;
    tabs.items = &t.items;
    tabs.gizmos = &t.gizmos;
    ag::DipFile d0, d1;
    std::string err;
    char path[256];
    std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race00.dip",
                  ASCENDANCY_SOURCE_DIR);
    if (!d0.loadFromFile(path, &err)) std::abort();
    std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race01.dip",
                  ASCENDANCY_SOURCE_DIR);
    if (!d1.loadFromFile(path, &err)) std::abort();
    tabs.aiDip.push_back(std::move(d0));
    tabs.aiDip.push_back(std::move(d1));
    auto back = ag::deserializeCampaign(bytes, tabs, &err);
    CHECK(back != nullptr);
    if (!back) return;
    CHECK(back->fleet().size() == 1);
    if (back->fleet().size() != 1) return;
    const auto& s = back->fleet()[0];
    // The POSITION persists (posX/Y/Z serialise); the ORDER does not — the
    // default-constructed pointOrder field is false after the load.
    CHECK(s.posX == 321.f);
    CHECK(s.posY == 12.f);
    CHECK(s.posZ == -45.f);
    CHECK(!s.pointOrder);
    CHECK(s.orderX == 0.f && s.orderY == 0.f && s.orderZ == 0.f);
}
