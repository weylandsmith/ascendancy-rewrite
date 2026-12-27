// SPDX-License-Identifier: GPL-3.0-or-later
// tGIZMO-TARGETMODE PINS (docs/re/_wip_tGIZMOTARGET.md F1..F4).
//
// THE VENDOR CHAIN these pins hold (every address cited in the WIP doc):
//   TRIGGER   the gizmo-row click arms map TARGET MODE 1 (rail 0x16076 stores
//             the row, msg 0x51 relay 0x16147, map arm 0x1b7dd [win+0xb7]=1)
//             — landed earlier in tP10-SHIPL6; NOT re-pinned here.
//   PRESENTATION F1  cursor chooser fn 0x1be10: id = [win+0xb8] (CURSORSHAPE
//             base, windows.txt says 2 for the only two windows carrying the
//             key: BatModeWnd L1186, cosmos L216) + (mode==1 ? 8 : mode 2/3
//             ? 6 : 0) + ([win+0xaf] != 0 ? 1 : 0) -> fn 0x5a1e4 -> 0x30a60
//             selects MOUSE.SHP record id. So target mode is k10 over empty
//             field and k11 over a clip. THE GLYPHS ARE MEASURED, not
//             inferred: decoding mouse.shp with the validated ShapeLibrary
//             law gives k10 = the light-blue ramp {105..107,109..111,151}
//             only, k11 = the SAME ramp PLUS reds {81,82,83} drawn as a
//             cross — the user's D48a witness "plain circle -> light-blue
//             ring + red cross", explained by data.
//   PRESENTATION F2  the HOVER leg 0x1b2d9..0x1b384 posts the SAME msg 0x322
//             validator the click posts and keeps ONLY the accept bit:
//             cmp eax,-1 -> palette 0xf3 (white), else 0x6b (dark slate),
//             written per pixel by the 0x5bf71 drawer. help.txt batlw p2
//             corroborates: "WHITE if you are IN RANGE, or DARK if you are
//             OUT of range". THE HOVER THEREFORE RUNS THE VALIDATOR WITHOUT
//             COMMITTING — which is why each Campaign::request* validator is
//             split into a const predicate + a commit tail, and why the
//             predicate must not mutate (a hover that closed a lane, spent
//             power or wrote a request block would be a rules change).
//   F4       the out-of-bounds hover arm 0x1b25b clears [win+0xaf], so the
//             0x1b2e6 je skips the line: NO LINE with no clip hovered.
#include "game/campaign.h"
#include "ui/sysview.h"
#include "harness.h"

#include <cstdlib>
#include <cstdio>
#include <filesystem>
#include <string>
#include <vector>

namespace ag = ascend::game;
namespace au = ascend::ui;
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
        auto st = ag::StarStats::load(
            (kRepo / "extracted/ascend00/starstat.txt").string(), &err);
        if (!st) std::abort();
        x.stats = *st;
        x.names =
            ag::loadStarNames((kRepo / "extracted/ascend00/names.txt").string(),
                              &err);
        if (x.names.empty()) std::abort();
        x.tree = ag::ResearchTree::loadFromFile(
            (kRepo / "extracted/ascend00/restree.txt").string(), err);
        x.items = ag::loadPlanItems(
            (kRepo / "extracted/ascend00/planitem.txt").string(), err);
        if (x.items.size() != 39) std::abort();
        x.gizmos = ag::loadGizmos(
            (kRepo / "extracted/ascend00/gizmos.txt").string(), err);
        if (x.gizmos.size() != 76) std::abort();
        for (int i = 0; i < 2; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path),
                          "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
            if (!df.loadFromFile(path, &err)) std::abort();
            x.ai.push_back(std::move(df));
        }
        return x;
    }();
    return t;
}

// Four stars on a line, lanes 0-1-2-3, player owns star 0 (mirrors the
// laneblock/attackreq fixtures). Lane 0 joins stars 0 (x=0) and 1 (x=100).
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
    cfg.seed = 4246;
    cfg.aiCount = 2;
    cfg.freeForAll = false;
    std::string err;
    ag::Campaign c(cfg, g, &t.tree, t.items, t.gizmos, {t.ai[0], t.ai[1]}, {},
                   &err);
    if (!err.empty()) std::abort();
    c.setStarOwnerForTest(0, ag::kPlayer);
    c.setStarOwnerForTest(3, 1);
    return c;
}

ag::ShipInTransit fieldShip(int owner, int star, float x = 0.f) {
    ag::ShipInTransit sh;
    sh.owner = owner;
    sh.from = star;
    sh.target = star;
    sh.orbitStar = -1;
    sh.posX = x;
    return sh;
}

int weaponGizmo(const ag::Campaign& c) {
    for (int i = 0; i < 76; ++i) {
        const auto* gz = c.gizmoAt(i);
        if (gz && gz->cat == ag::GizmoCat::Weapon && (gz->flags & 1)) return i;
    }
    return -1;
}

}  // namespace

// ---------------------------------------------------------------- F1 cursor
TEST(gizmotarget_cursorLawIsBasePlusModePlusHover) {
    // F1: base 2 (the ONLY value windows.txt ever writes for CURSORSHAPE).
    CHECK(au::sysCursorShape(au::SysCursorMode::kIdle, false) == 2);
    CHECK(au::sysCursorShape(au::SysCursorMode::kIdle, true) == 3);
    // TARGET MODE: the +8 leg. k10 = light-blue ring, k11 = ring + red cross.
    CHECK(au::sysCursorShape(au::SysCursorMode::kTarget, false) == 10);
    CHECK(au::sysCursorShape(au::SysCursorMode::kTarget, true) == 11);
    // Ship-select / z-drag share the +6 leg (0x1be34 tests bl==2 OR bl==3).
    CHECK(au::sysCursorShape(au::SysCursorMode::kShipSelected, false) == 8);
    CHECK(au::sysCursorShape(au::SysCursorMode::kShipSelected, true) == 9);
    CHECK(au::sysCursorShape(au::SysCursorMode::kHeightDrag, false) == 8);
    CHECK(au::sysCursorShape(au::SysCursorMode::kHeightDrag, true) == 9);
    // The +1 hover leg is the ONLY within-mode difference and it is the
    // reticle swap: k10 -> k11 adds reds {81,82,83} (measured glyph content).
    CHECK(au::sysCursorShape(au::SysCursorMode::kTarget, true) -
              au::sysCursorShape(au::SysCursorMode::kTarget, false) ==
          1);
}

// ---------------------------------------------------------------- F2 colour
TEST(gizmotarget_leaderLineColourIsTheVerdict) {
    // 0xf3 white accepted / 0x6b dark refused (hover leg 0x1b2d9..0x1b384,
    // cmp eax,-1 -> edi; the 0x5bf71 drawer writes edi as the palette index).
    CHECK(au::sysTargetLineColor(true) == 0xf3);
    CHECK(au::sysTargetLineColor(false) == 0x6b);
}

// ------------------------------------------- F2 predicate is side-effect free
// The hover PAINTS the line's colour by running the validator; it must never
// commit. Each request* was split into a const predicate + a commit tail;
// these pins prove the predicate agrees with the mutating form on ACCEPT and
// writes NOTHING on its own.
TEST(gizmotarget_shipPredicateAgreesAndNeverMutates) {
    REQUIRE_DATA();
    auto c = fixture();
    const int g = weaponGizmo(c);
    CHECK(g >= 0);
    if (g < 0) return;
    auto a = fieldShip(ag::kPlayer, 0, 0.0f);
    auto t = fieldShip(1, 0, 64.0f);  // enemy kind-4, same star, in range
    a.pointOrder = true;
    c.setFleetForTest({a, t});
    const auto before = c.fleet()[0];
    // The predicate alone must not write the request block (a hover painting
    // the line WHITE must not order an attack).
    const bool pred = c.attackShipPredicate(ag::kPlayer, 0, g, 1);
    const auto& mid = c.fleet()[0];
    CHECK(mid.attackGizmo == before.attackGizmo);
    CHECK(mid.attackTarget == before.attackTarget);
    CHECK(mid.attackTargetStar == before.attackTargetStar);
    CHECK(mid.attackSub == before.attackSub);
    CHECK(mid.orderTarget == before.orderTarget);
    CHECK(mid.pointOrder == before.pointOrder);
    // Where the request would ACCEPT, the predicate agrees (same verdict).
    CHECK(pred == c.requestAttack(ag::kPlayer, 0, g, 1));
    // Self-target: 0x4bae2 excludes it — predicate and request both refuse.
    auto c2 = fixture();
    c2.setFleetForTest({fieldShip(ag::kPlayer, 0, 0.0f)});
    CHECK(!c2.attackShipPredicate(ag::kPlayer, 0, g, 0));
}

TEST(gizmotarget_lanePredicateAloneNeverClosesALane) {
    REQUIRE_DATA();
    auto c = fixture();
    if (c.galaxy().lanes.empty()) return;
    // A Lane Blocker (cidx 0x20 = gizmos.txt row 32) is the gizmo whose
    // COMMIT closes the lane. Querying its predicate must NOT close it:
    // closing a lane on a HOVER would be a rules change the vendor never
    // makes (the hover leg reads the verdict, it never commits).
    constexpr int kBlocker = 0x20;
    // Park the shooter inside the lane-0 mouth budget (k = 25/22*100+2000).
    c.setFleetForTest({fieldShip(ag::kPlayer, 0, 1900.0f)});
    CHECK(!c.laneMarkerClosed(0));
    const bool pred = c.attackLanePredicate(ag::kPlayer, 0, kBlocker, 0);
    CHECK(!c.laneMarkerClosed(0));  // the query committed nothing
    // The mutating form on the SAME inputs commits when the predicate passes,
    // proving the split is query-vs-commit, not two different predicates.
    if (pred) {
        CHECK(c.requestAttackLane(ag::kPlayer, 0, kBlocker, 0));
        CHECK(c.laneMarkerClosed(0));
    } else {
        CHECK(!c.requestAttackLane(ag::kPlayer, 0, kBlocker, 0));
        CHECK(!c.laneMarkerClosed(0));
    }
}

TEST(gizmotarget_planetPredicateAloneNeverWritesAnOrder) {
    REQUIRE_DATA();
    auto c = fixture();
    c.setFleetForTest({fieldShip(ag::kPlayer, 0, 0.0f)});
    const auto before = c.fleet()[0];
    for (int giz = 0; giz < 76; giz++)
        (void)c.attackPlanetPredicate(ag::kPlayer, 0, giz, 0, 0);
    const auto& after = c.fleet()[0];
    CHECK(after.attackGizmo == before.attackGizmo);
    CHECK(after.attackTarget == before.attackTarget);
    CHECK(after.attackTargetStar == before.attackTargetStar);
    CHECK(after.orderTarget == before.orderTarget);
    CHECK(after.pointOrder == before.pointOrder);
}

// ---------------------------------------------------------------- F4 no-line
TEST(gizmotarget_noHoverMeansNoLine) {
    // The hover record's default is kind 0 == nothing hovered, which the
    // paint leg gates on (the vendor's 0x1b25b clears [win+0xaf] and the
    // 0x1b2e6 je skips the drawer). The struct default IS that state.
    au::SysTargetHover th;
    CHECK(th.kind == 0);
    CHECK(!th.accepted);
    CHECK(th.index == -1);
}
