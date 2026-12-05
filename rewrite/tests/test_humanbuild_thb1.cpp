// SPDX-License-Identifier: GPL-3.0-or-later
// tHUMANBUILD-1 (D37 item 1, 2026-11-29) — NO AUTO-BUILD FOR THE HUMAN
// PLAYER. Successor to the retired player_planet_queue_is_auto_kept_busy_
// tLISTLABEL1 pin (tests/test_listlabel_tll1.cpp) and to the kBuildOrder
// stand-in deleted from campaign.cpp.
// LAW (cited): the vendor's build selector never runs on human planets —
// caller FUN_0003ea54 gates the LOCAL race's planets on planet-record
// +0x5a != 0 and all owned human planets read 0 (docs/re/income-law.md
// S-T341, corpus-witnessed S-T342: 144,302 pending owner-0 rows over 3,324
// saves, ZERO complete-then-requeue transitions, AI positive control 180;
// docs/re/planets-ui.md:772; retractions.md:78). User law (D37 playtest 4):
// "it shouldn't auto-build for the human player ... Then I manually select
// the next project." The human queue arms ONLY via Campaign::orderProject
// (fn 0x38840 cmd0 — the UI build rows).
#include "game/campaign.h"
#include "harness.h"

#include <cstdio>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace ag = ascend::game;

inline const std::string& kRepo() {
    static const std::string s = ASCENDANCY_SOURCE_DIR;
    return s;
}

std::optional<ag::Campaign> seededCampaign() {
    static ag::StarStats stats;
    static std::vector<std::string> names;
    static ag::ResearchTree tree;
    static std::vector<ag::PlanetItem> items;
    static std::vector<ag::Gizmo> gizmos;
    static std::vector<ag::DipFile> ai;
    static bool loaded = false;
    if (!loaded) {
        std::string e;
        auto st = ag::StarStats::load(kRepo() + "/extracted/ascend00/starstat.txt", &e);
        if (!st) return std::nullopt;
        stats = *st;
        names = ag::loadStarNames(kRepo() + "/extracted/ascend00/names.txt", &e);
        tree = ag::ResearchTree::loadFromFile(kRepo() + "/extracted/ascend00/restree.txt", e);
        items = ag::loadPlanItems(kRepo() + "/extracted/ascend00/planitem.txt", e);
        gizmos = ag::loadGizmos(kRepo() + "/extracted/ascend00/gizmos.txt", e);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          kRepo().c_str(), i);
            if (!df.loadFromFile(path, &e)) return std::nullopt;
            ai.push_back(std::move(df));
        }
        loaded = !items.empty();
    }
    if (!loaded) return std::nullopt;
    ag::CampaignConfig cfg;
    cfg.seed = 2024;
    cfg.aiCount = 6;
    cfg.freeForAll = true;
    ag::MapConfig mc;
    mc.seed = 2024;
    std::string err;
    ag::Galaxy g = ag::MapGenerator(mc, stats, names).generate();
    if (g.stars.empty()) return std::nullopt;
    auto camp = std::make_optional<ag::Campaign>(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty()) return std::nullopt;
    return camp;
}

int playerHome(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return int(s.id);
    return -1;
}

// H1 + H2: NO CLICKS -> the human queue NEVER arms and the human home gains
// NO items over 200 turns; AI planets DO arm and DO gain items (the AI
// selector channel — t201/t202b/tAI-LAUNCH — must not regress).
TEST(human_never_auto_arms_thb1) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    CHECK(star >= 0);
    if (star < 0) return;
    const size_t items0 = c.planetAt(star).items.size();
    // AI homes at t0: nothing queued anywhere (fresh world).
    const size_t nstars = c.galaxy().stars.size();
    for (size_t s = 0; s < nstars; ++s)
        if (c.starOwner((int)s) >= 0) CHECK(c.pendingItemFor((int)s) < 0);

    int aiArmedTurns = 0, aiGained = 0;
    std::vector<size_t> aiItems0;
    for (size_t s = 0; s < nstars; ++s) aiItems0.push_back(c.planetAt((int)s).items.size());
    for (int t = 0; t < 200; ++t) {
        c.advance();
        if (c.over()) break;
        // H1 core: the human home queue stays empty EVERY turn.
        CHECK(c.pendingItemFor(star) < 0);
        if (c.starOwner(star) == ag::kPlayer && c.pendingItemFor(star) >= 0) break;
        bool anyArmed = false;
        for (size_t s = 0; s < nstars; ++s) {
            const int o = c.starOwner((int)s);
            if (o <= 0 || o == ag::kPlayer) continue;
            if (c.pendingItemFor((int)s) >= 0) anyArmed = true;
        }
        if (anyArmed) ++aiArmedTurns;
    }
    // H1: zero items gained on the human home (CB-only start stands).
    if (c.starOwner(star) == ag::kPlayer)
        CHECK(c.planetAt(star).items.size() == items0);
    // H2 positive control: the AI selector fired a substantial share of
    // turns (t274 pins AI homes queued from t1; a generous majority bound
    // keeps this pin about the CHANNEL, not trajectories).
    std::printf("  thb1 H2: AI-armed turns %d/200; human home items %zu -> %zu, "
                "pending stayed -1\n", aiArmedTurns, items0,
                c.starOwner(star) == ag::kPlayer ? c.planetAt(star).items.size() : items0);
    CHECK(aiArmedTurns > 100);
    for (size_t s = 0; s < nstars; ++s) {
        const int o = c.starOwner((int)s);
        if (o <= 0 || o == ag::kPlayer) continue;
        if (c.planetAt((int)s).items.size() > aiItems0[s]) ++aiGained;
    }
    CHECK(aiGained > 0);  // at least one AI planet BUILT something
}

// H3 + H4: the MANUAL path works and does NOT re-arm after completion.
// orderProject is the vendor's fn 0x38840 cmd0 (gates 0x388e2 one-pending,
// 0x388f7 free-pop); after the ordered item completes, the queue stays empty
// for 200 further turns with no second item (the complete-then-requeue
// transition count for owner 0 is ZERO per S-T342; the removed stand-in made
// it fire every cycle).
TEST(manual_order_arms_once_and_never_requeues_thb1) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    CHECK(star >= 0);
    if (star < 0) return;
    const int factory = 0;  // planitem.txt row 0, UPOP 1, ungated (REQ 255)
    // H4 baseline: item count BEFORE the order, so the 200-turn no-click
    // stretch asserts the count is EXACTLY unchanged from pre-order (the
    // factory completing is already pinned by `holds` above; anything
    // beyond that count is an auto-requeue — the kBuildOrder regression).
    const size_t items0 = c.planetAt(star).items.size();

    // H3: the click lands on t0 (pop 2, CB UPOP 1 -> free 1).
    CHECK(c.orderProject(star, factory));
    CHECK(c.pendingItemFor(star) == factory);
    // 0x388e2 ONE-PENDING gate: a concurrent second order REJECTS (the
    // queue holds one project; tbl1 law "the vendor's own 0x388e2 gate
    // rejects a CONCURRENT second order").
    CHECK(!c.orderProject(star, 2));  // Laboratory row 2
    // Completion within the cost-30-at-IND>=1 horizon (tbl1 law).
    int doneTurn = -1;
    for (int t = 0; t < 80; ++t) {
        c.advance();
        if (c.pendingItemFor(star) < 0) { doneTurn = t + 1; break; }
    }
    CHECK(doneTurn > 0);
    if (doneTurn <= 0) return;
    bool holds = false;
    for (int it : c.planetAt(star).items)
        if (it == factory) holds = true;
    CHECK(holds);  // the ordered item stands BUILT

    // H4: 200 further turns, NO clicks -> queue never re-arms, no further
    // items on the human home (pop growth alone must not buy structures).
    const size_t itemsAfter = c.planetAt(star).items.size();
    for (int t = 0; t < 200; ++t) {
        c.advance();
        if (c.over()) break;
        if (c.starOwner(star) != ag::kPlayer) break;  // conquered: channel gone
        CHECK(c.pendingItemFor(star) < 0);
    }
    if (c.starOwner(star) == ag::kPlayer) {
        // items0 (pre-order) + exactly the one factory; itemsAfter is the
        // same number re-read post-completion — both must hold.
        CHECK(c.planetAt(star).items.size() == itemsAfter);
        CHECK(c.planetAt(star).items.size() == items0 + 1);
    }
}

}  // namespace
