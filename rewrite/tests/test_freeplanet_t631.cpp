// SPDX-License-Identifier: GPL-3.0-or-later

// t631-FREEPLANET PIN (user defect General-4: "I somehow got two free planets
// after I finished researching Advanced Chemistry or Spacetime Surfing").
//
// VENDOR LAW (docs/re/_wip_t631FREEPLANET.md F2, disasm work/ascend_restored
// .bin 0x40178 verbatim this iteration): the per-ship auto-order pass forces
// the LOCAL PLAYER's idle ships to order 0 / target 0
//   0x401a3 mov edx,[ship+0x54] ; 0x401ab sar edx,0x10   (owner word)
//   0x401a6 mov al,[0x7458e]    ; 0x401ae cmp edx,eax    (== player race?)
//   0x401b0 jne 0x402c4         ; non-player -> auto-order chooser
//   0x401b6 mov edx,[0x10ba4]   ; 0x401bc test/jne 0x402c4 (autoplay flag,
//                               ;  MEASURED 0 in 317/317 banked saves)
//   0x401c4 mov byte [ship+0x5d],0 / 0x401c8 mov [ship+0x5e],edx(=0)
// The colonise-target chooser FUN_0x4105c (0x401d3 leg) is therefore
// unreachable for a human-owned ship: ownership changes ONLY at a transport
// ARRIVAL (owner store 0x41d64, tSYSSCR-17) or by conquest — NEVER by
// research. The port's bug: expansionPhase's launch loop iterated kPlayer,
// so completing the tech that flips driveHopsFor(0) 0->1 (gizmos.txt
// "Ion^Banger" cat 2 level 4, resReq restree row 10 = Advanced^Chemistry)
// auto-synthesised player coloniser launches (reproduced: seed 7 t343
// researched Advanced Chemistry -> t344/t345 colonised Bodkin + Nougat).
//
// PINS:
//  P1 the human NEVER auto-launches / auto-colonises with full tech + yards.
//  P2 the AI auto-launch leg SURVIVES the gate (vendor 0x402c4 chooser).
//  P3 the ARRIVAL claim stays owner-agnostic (a player ship fed to fleet_
//     by a future order path still claims; fleetPending law unaffected).
#include "game/campaign.h"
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

struct T631Tables {
    ag::StarStats stats;
    std::vector<std::string> names;
    ag::ResearchTree tree;
    std::vector<ag::PlanetItem> items;
    std::vector<ag::Gizmo> gizmos;
    std::vector<ag::DipFile> ai;
};

const T631Tables& t631Tables() {
    static const T631Tables t = [] {
        T631Tables x;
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

// 5-star chain Home(0,player) - Unlucky(1,UNOWNED) - Unlucky2(2,UNOWNED) -
// Yard3(3, owner 1) - HomeB(4, owner 2). Stars 1/2 sit 1 hop from the player
// home and 2 hops from owner 1's yard star; owner 2 keeps LastAlive out.
ag::Campaign fixture631() {
    const T631Tables& t = t631Tables();
    ag::Galaxy g;
    const char* nm[5] = {"Home", "Unlucky", "Unlucky2", "Yard3", "HomeB"};
    for (int i = 0; i < 5; ++i) {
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
    for (int i = 0; i + 1 < 5; ++i) g.lanes.push_back({i, i + 1});
    ag::CampaignConfig cfg;
    cfg.seed = 4243;
    cfg.aiCount = 2;
    cfg.freeForAll = false;
    std::string err;
    ag::Campaign c(cfg, g, &t.tree, t.items, t.gizmos,
                   {t.ai[0], t.ai[1]}, {}, &err);
    if (!err.empty()) std::abort();
    c.setStarOwnerForTest(0, ag::kPlayer);
    // stars 1,2 stay UNOWNED (the "free planets" of the user report).
    c.setStarOwnerForTest(3, 1);
    c.setStarOwnerForTest(4, 2);
    return c;
}

int itemId631(const std::string& name) {
    const T631Tables& t = t631Tables();
    for (size_t i = 0; i < t.items.size(); ++i)
        if (t.items[i].name == name) return static_cast<int>(i);
    std::abort();
}

bool anyPlayerColoniseEvent(const ag::Campaign& c) {
    for (const auto& e : c.events())
        if (e.text.find("owner 0 colonised") != std::string::npos) return true;
    return false;
}

bool playerShipInTransit(const ag::Campaign& c) {
    for (const auto& sh : c.fleet())
        if (sh.owner == ag::kPlayer && sh.target != sh.from) return true;
    return false;
}

}  // namespace

// P1 THE DEFECT: full tech + a Shipyard + industry at home, player idle.
// Pre-fix, the drive-tech flip made expansionPhase synthesise player
// launches and the arrival claim granted stars 1/2 within a few turns.
// Post-fix (0x40178 human-HOLD gate): the player owns ONLY the home star,
// no player transit record exists, and no colonise event names owner 0 —
// while driveHopsFor(player) > 0 proves the launch gate itself is OPEN
// (the pin discriminates the owner gate, not a dead drive gate).
TEST(player_never_auto_colonises_t631) {
    REQUIRE_DATA();
    auto c = fixture631();
    c.setAllTechs(ag::kPlayer, true);
    c.addItemForTest(0, itemId631("Shipyard"));
    c.setIndustryForTest(ag::kPlayer, 1000.0);
    CHECK(c.driveHopsFor(ag::kPlayer) > 0);  // gate OPEN: drive techs owned
    for (int t = 0; t < 20; ++t) c.advance();
    CHECK(c.starOwner(1) != ag::kPlayer);
    CHECK(c.starOwner(2) != ag::kPlayer);
    CHECK(c.starOwner(0) == ag::kPlayer);     // home untouched
    CHECK(!anyPlayerColoniseEvent(c));
    CHECK(!playerShipInTransit(c));           // 0x401c4 HOLD: no order issued
}

// P2 THE AI LEG STAYS: vendor 0x402c4 reaches the auto-order chooser for
// non-player owners, so an AI with tech + yard + industry still colonises
// an unowned neighbour (the port's BFS-vs-argmax divergence is DIVERGENT BY
// DESIGN, ai-dossier #8 — only the human leg was wrong).
TEST(ai_still_auto_colonises_t631) {
    REQUIRE_DATA();
    auto c = fixture631();
    c.setAllTechs(1, true);
    c.addItemForTest(3, itemId631("Shipyard"));
    c.setIndustryForTest(1, 1000.0);
    bool colonised = false;
    for (int t = 0; t < 20 && !colonised; ++t) {
        c.advance();
        colonised = (c.starOwner(1) == 1) || (c.starOwner(2) == 1);
    }
    CHECK(colonised);
}

// P3 THE HUMAN SHIP HOLDS, IT DOES NOT CLAIM. This pin originally read "the
// ARRIVAL CLAIM STAYS OWNER-AGNOSTIC (a player ship fed to fleet_ by a future
// order path still claims)" — an inference from the same misreading that made
// commit d665f08f treat arrival as the human colonize trigger, and D46
// refuted it: the 0x41cf9/0x41d64 arrival trio is the AI/aggregate chooser's
// SETTLEMENT RESOLVER (chooser 0x4105c is fed the carrier at 0x40228, so the
// LAUNCH implies the colonizer), while the human claim is the Create Colony
// button commit leg 0x3aff0 (docs/re/_wip_t631COLONIZE.md). The same 0x40178
// disasm this file rests on settles it: the mover forces the LOCAL PLAYER's
// idle ships to HOLD (0x401ae cmp owner,player / 0x401b0 jne chooser /
// 0x401c4-0x401c8 order 0 = HOLD), so a human ship sitting in fleet_ with no
// order neither moves nor claims. That state is now REACHABLE in the port via
// the Leave Orbit button (0x3d8b0, t631-COLONIZE-EXEC), which is why the HOLD
// guard is load-bearing: without it, pressing Leave Orbit would hand the
// player a colony for the star it sits in and then erase the ship.
TEST(player_ship_holds_and_never_claims_t631) {
    REQUIRE_DATA();
    auto c = fixture631();
    ag::ShipInTransit sh;
    sh.owner = ag::kPlayer;
    sh.from = 0;
    sh.target = 1;  // an UNOWNED neighbour the ship is sitting in
    sh.designSlots[0] = 0x47;  // Colonizer aboard: even a carrier holds
    sh.designFilled = 1;
    c.setFleetForTest(std::vector<ag::ShipInTransit>{sh});
    c.advance();
    CHECK(c.starOwner(1) != ag::kPlayer);  // HOLD: no claim (D46)
    CHECK(!anyPlayerColoniseEvent(c));
    // And the HOLDING ship is not destroyed by the aggregate resolve — the
    // vendor has no "vanish an idle own ship" path outside the no-landing
    // scatter, which is a named residue, not a cleanup.
    CHECK(c.fleet().size() == 1);
    CHECK(c.fleet()[0].owner == ag::kPlayer);
    // The AI's aggregate claim is UNTOUCHED (0x402c4 chooser: the launch is
    // the colonize decision for an AI).
    auto ai = fixture631();
    ag::ShipInTransit a;
    a.owner = 1;
    a.from = 0;
    a.target = 1;
    ai.setFleetForTest(std::vector<ag::ShipInTransit>{a});
    ai.advance();
    CHECK(ai.starOwner(1) == 1);  // aggregate AI claim still fires
    CHECK(ai.fleet().empty());    // and its record resolves as before
}
