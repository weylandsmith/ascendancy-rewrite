// SPDX-License-Identifier: GPL-3.0-or-later
// tLISTLABEL-1 BUILD-LIST FAILURE ATTRIBUTION + STALE PENDING pins.
//
// THE ROW-LABEL LAW (docs/re/_wip_tLISTLABEL.md L0): the vendor PLANLIST fill
// is msg-0x33 handler 0x3b6f3 inside fn 0x3aa0a, and per accepted row it
// writes ONLY `byte[edi+0xb2] := item; dword[edi+0xb3] := 0` (stride 5) — an
// item INDEX plus a zero u32. There is no string-building path in the fill, so
// NO gate class can render a reason suffix. Corroborated on the pre-existing
// vendor capture scratchpad/original-planet-screen-build-list.png: rows read
// bare "Factory" / "Agridlot" / "Laboratory" / "Outpost", uniform text colour,
// the selected row differing ONLY by the teal band.
//
// The gates therefore express themselves as MEMBERSHIP, not annotation:
//   REQUIRES-fail -> row ABSENT (checker LEG-A 0x3835d)
//   FREE-POP-fail -> row ABSENT (checker LEG-B 0x383b3)
//   placement     -> inert at list time (PLBUILD SENDPARAM1=1 forces cell -1,
//                    0x3843a jae bypass); refused at the tile-click leg
//   QUEUE-BUSY    -> rows shown UNCHANGED: the queue-empty gate 0x388e2 lives
//                    in the ORDER command fn 0x38840, NOT in checker 0x3830c,
//                    and that reject is silent (planets-ui.md:355-357).
// The pre-fix port painted `ok = projectOrderable(...)` (the ORDER gate) onto
// rows that had already passed the membership gate, so its only reachable
// failure was the queue-busy leg while its only string said "no free
// population" — a 100% misattribution (D36: free pop at day 50, every row
// labelled as a pop shortage, indicator still "Factory" = queue busy).
//
// Citations: docs/re/_wip_tPF6b.md P4/P5/P7 (fill + checker), docs/re/
// planets-ui.md:350-359 (cmd0 order law), docs/re/_wip_tLISTLABEL.md.
#include "ui/planetview.h"
#include "ui/statuslist.h"

#include <cstdio>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "game/campaign.h"
#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
namespace ag = ascend::game;

inline const std::string& kRepoDir() {
    static const std::string s = ASCENDANCY_SOURCE_DIR;
    return s;
}

// Fixture pattern verbatim from test_planetview_tplv2 (shared shape).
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
        auto st = ag::StarStats::load(kRepoDir() + "/extracted/ascend00/starstat.txt", &e);
        if (!st) return std::nullopt;
        stats = *st;
        names = ag::loadStarNames(kRepoDir() + "/extracted/ascend00/names.txt", &e);
        tree = ag::ResearchTree::loadFromFile(kRepoDir() + "/extracted/ascend00/restree.txt", e);
        items = ag::loadPlanItems(kRepoDir() + "/extracted/ascend00/planitem.txt", e);
        gizmos = ag::loadGizmos(kRepoDir() + "/extracted/ascend00/gizmos.txt", e);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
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

// The player's first owned star.
int firstPlayerStar(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return s.id;
    return -1;
}
// Reset one planet to a known state: empty queue, no items, chosen pop — so
// list membership is governed only by REQUIRES + FREE-POP.
ag::PlanetState& resetPlanet(ag::Campaign& c, int star, int pop) {
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));  // t204 idiom
    ps.pendingItem = -1;
    ps.buildAcc = 0;
    ps.items.clear();
    ps.itemCells.clear();
    ps.pop = static_cast<decltype(ps.pop)>(pop);
    return ps;
}

// ---- P1 THE MISATTRIBUTION WITNESS ------------------------------------------
// With free population PRESENT and a queue PENDING, the pre-fix paint path
// (projectOrderable on a row that already passed membership) fails on EVERY
// row, and the only reason it can fail is the queue leg 0x388e2 — never the
// pop leg. This is the user's D36 report reproduced from state.
TEST(queue_busy_fails_every_listed_row_via_the_queue_leg_only_tLISTLABEL1) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = firstPlayerStar(c);
    CHECK(star >= 0);
    if (star < 0) return;
    auto& ps = resetPlanet(c, star, 30);  // generous free population
    const auto bare = au::projectOptionsFor(c, star, -1);
    CHECK(bare.size() >= 2);  // a real list, not an empty one
    // The list must be non-trivial AND every row must be pop-legal, or the
    // witness proves nothing.
    const int freePop = int(c.planetAt(star).pop) - c.usedPopFor(star);
    for (const auto& o : bare) {
        const auto* pi = c.planetItem(o.item);
        CHECK(pi && freePop >= pi->upop);
    }

    // Arm a queue (Factory if present, else the first listed row).
    int factory = -1;
    for (const auto& o : bare)
        if (o.name == "Factory") { factory = o.item; break; }
    CHECK(factory >= 0);
    const int armItem = factory >= 0 ? factory : bare.front().item;
    CHECK(c.orderProject(star, armItem));
    CHECK(c.pendingItemFor(star) == armItem);

    // THE DEFECT: rows are still listed (vendor law — queue is not a checker
    // leg), yet the order gate is false for all of them. Pre-fix, the paint
    // site turned that falsity into "(no free population)" on every row.
    const auto withQueue = au::projectOptionsFor(c, star, -1);
    CHECK(withQueue.size() >= 2);
    int orderable = 0;
    for (const auto& o : withQueue)
        if (au::projectOrderable(c, star, o.item)) ++orderable;
    CHECK(orderable == 0);
    // ... and the pop leg is NOT what makes it false: free pop still covers
    // every row's UPOP, so the only failing leg is queue-empty 0x388e2.
    const int freePop2 = int(c.planetAt(star).pop) - c.usedPopFor(star);
    for (const auto& o : withQueue) {
        const auto* pi = c.planetItem(o.item);
        CHECK(pi && freePop2 >= pi->upop);
    }
    std::printf("  tLISTLABEL1 witness: pop=%d freePop=%d rows=%zu "
                "orderable=%d pending=%d -> D36 reproduced\n",
                int(ps.pop), freePop2, withQueue.size(), orderable,
                c.pendingItemFor(star));
}

// ---- P2 MEMBERSHIP IS INVARIANT TO THE QUEUE --------------------------------
// The queue-empty gate 0x388e2 lives in the ORDER command fn 0x38840, not in
// the row checker 0x3830c that the fill 0x3b6f3 calls, so arming a queue must
// not change the row set (not one row, not one order).
TEST(list_membership_is_invariant_to_a_pending_project_tLISTLABEL1) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = firstPlayerStar(c);
    CHECK(star >= 0);
    if (star < 0) return;
    resetPlanet(c, star, 30);
    const auto before = au::projectOptionsFor(c, star, -1);
    CHECK(c.pendingItemFor(star) < 0);
    const int arm = before.front().item;
    CHECK(c.orderProject(star, arm));
    const auto after = au::projectOptionsFor(c, star, -1);
    CHECK(after.size() == before.size());
    for (size_t i = 0; i < before.size() && i < after.size(); ++i) {
        CHECK(after[i].item == before[i].item);
        CHECK(after[i].name == before[i].name);
    }
}

// ---- P3 THE LABEL LAW: bare name, every gate class --------------------------
// projectRowLabel is the single home of the vendor row-label law so the
// paint site cannot reintroduce a reason string. REQUIRES-fail and pop-fail
// rows are ABSENT (so they have no label at all); a queue-busy row keeps its
// bare name.
TEST(row_label_is_the_bare_name_for_every_gate_tLISTLABEL1) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = firstPlayerStar(c);
    CHECK(star >= 0);
    if (star < 0) return;
    auto& ps = resetPlanet(c, star, 30);
    // Idle queue: labels are exactly the item names, no suffix.
    for (const auto& o : au::projectOptionsFor(c, star, -1)) {
        CHECK(au::projectRowLabel(o.name) == o.name);
        CHECK(au::projectRowLabel(o.name).find('(') == std::string::npos);
    }
    // Queue busy: same bare labels (the vendor shows no reason for a queued
    // planet either — the refusal is silent at the click).
    CHECK(c.orderProject(star, au::projectOptionsFor(c, star, -1).front().item));
    for (const auto& o : au::projectOptionsFor(c, star, -1))
        CHECK(au::projectRowLabel(o.name) == o.name);
    // The absence half of the law (why a suffix is unnecessary): drop free pop
    // to zero and EVERY pop-gated row leaves the list, so a row that is on
    // screen is by construction pop-legal — the string could only ever lie.
    // (usedPopFor counts ACTIVE items only, so with items cleared the budget
    // is exactly pop.)
    ps.pendingItem = -1;
    ps.items.clear();
    ps.itemCells.clear();
    ps.pop = 0;
    const auto broke = au::projectOptionsFor(c, star, -1);
    for (const auto& o : broke) {
        const auto* pi = c.planetItem(o.item);
        CHECK(pi && int(c.planetAt(star).pop) - c.usedPopFor(star) >= pi->upop);
    }
}

// ---- P4 THE STALE-INDICATOR SEPARATION -------------------------------------
// D36's second symptom. The status row's key and the queue's key are the SAME
// star id, so a star-key mismatch is REFUTED as a mechanism; and completion
// clears pendingItem on the tick it pays out. So an indicator still reading
// "Factory" at day 50 means the build had NOT completed — the indicator was
// CORRECT and only the label lied. Pin both halves.
TEST(indicator_key_matches_the_queue_key_and_completion_clears_tLISTLABEL1) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = firstPlayerStar(c);
    CHECK(star >= 0);
    if (star < 0) return;
    resetPlanet(c, star, 30);
    int factory = -1;
    for (const auto& o : au::projectOptionsFor(c, star, -1))
        if (o.name == "Factory") { factory = o.item; break; }
    CHECK(factory >= 0);
    if (factory < 0) return;
    CHECK(c.orderProject(star, factory));

    // (i) KEY LAW: the status row for this planet carries the SAME star id the
    // queue lives on, so the indicator reads the right record.
    const auto rows = au::statusPlanets(c, ag::kPlayer);
    bool found = false;
    for (const auto& r : rows)
        if (r.star == star) { found = true; CHECK(c.pendingItemFor(r.star) == factory); }
    CHECK(found);

    // (ii) COMPLETION CLEARS: run turns until the accumulator pays out; the
    // indicator must then read the no-project line, not "Factory".
    const int cost = c.planetItem(factory) ? c.planetItem(factory)->cost : 1;
    int turns = 0;
    while (c.pendingItemFor(star) >= 0 && turns < 400) { c.advance(); ++turns; }
    CHECK(c.pendingItemFor(star) < 0);
    CHECK(c.planetAt(star).pendingItem < 0);
    std::printf("  tLISTLABEL1 completion: cost=%d turns_to_complete=%d "
                "built=%d indicator=%s\n",
                cost, turns,
                int(c.planetAt(star).items.size()),
                c.pendingItemFor(star) < 0 ? "No Project" : "STALE");
    // Indicator string law: with an empty queue the row reads the no-project
    // line (statusLine2NoProject), never the last built item's name.
    const std::string l2 = au::statusLine2NoProject(
        int(c.planetAt(star).pop) == c.usedPopFor(star));
    CHECK(l2.find("Factory") == std::string::npos);
}

// ---- P5 THE DAY-50 RATE WITNESS --------------------------------------------
// How long does a Factory actually take on the player's home world from a
// fresh campaign? This is what the user saw at "day 50". Printed, not pinned
// (rate facts depend on the seeded galaxy), so the loop has the number.
TEST(factory_completion_rate_witness_tLISTLABEL1) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = firstPlayerStar(c);
    CHECK(star >= 0);
    if (star < 0) return;
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
    const int cost = c.planetItem(0) ? c.planetItem(0)->cost : -1;
    // Order with whatever pop the fresh home world has (no fixture inflation).
    const bool ordered = c.orderProject(star, 0);
    std::printf("  tLISTLABEL1 rate: star=%d pop=%d freePop=%d item0_cost=%d "
                "ordered=%d ind/turn=%d\n",
                star, int(ps.pop), int(ps.pop) - c.usedPopFor(star), cost,
                ordered ? 1 : 0, c.channelWordsFor(star).ind);
    if (!ordered) return;
    int t = 0;
    while (c.pendingItemFor(star) >= 0 && t < 600) { c.advance(); ++t; }
    std::printf("  tLISTLABEL1 rate: turns_to_complete=%d (user report: "
                "still pending at ~50)\n", t);
}


// ---- P6 WHY THE LABEL BUG WAS PERMANENT (measured, not asserted) -----------
// The rewrite's build selector AUTO-QUEUES the PLAYER's planets (campaign.cpp
// `if (!aiPick)` over kBuildOrder — a DOCUMENTED PORT DEFAULT; the vendor's
// selector never runs on human planets: FUN_0003ea54 gates the LOCAL race on
// [p+0x5a]!=0, all owned planets read 0, and 144,302 pending owner-0 corpus
// rows show 0 complete-then-requeue transitions, income-law.md S-T341/S-T342).
// Consequence measured here: the player's queue is busy on most turns, so the
// pre-fix label was wrong on most turns of a normal game — which is why the
// user hit it at day 50 without doing anything unusual. This pin RECORDS the
// interaction (and the residue: whether the auto-queue should go is a separate
// user ruling, NOT decided here).
TEST(player_planet_queue_is_auto_kept_busy_tLISTLABEL1) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = firstPlayerStar(c);
    CHECK(star >= 0);
    if (star < 0) return;
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
    ps.pendingItem = -1;
    ps.buildAcc = 0;
    int busy = 0, total = 0;
    for (int t = 0; t < 60; ++t) {
        c.advance();
        if (c.over()) break;
        ++total;
        if (c.pendingItemFor(star) >= 0) ++busy;
    }
    std::printf("  tLISTLABEL1 auto-queue: player star=%d busy %d/%d turns "
                "(pop=%d items=%zu) -> mislabel fires on most turns\n",
                star, busy, total, int(ps.pop), ps.items.size());
    // Honest claim: the port keeps the player's queue busy a MAJORITY of turns
    // (that is the interaction; if this ever measures ~0, the port default was
    // removed and this pin must be retired, not patched to pass).
    CHECK(total > 0);
    CHECK(busy * 2 >= total);
}

}  // namespace
