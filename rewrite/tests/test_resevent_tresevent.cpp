// SPDX-License-Identifier: GPL-3.0-or-later
// tRESEARCH-EVENT (D38 item 5) — THE VENDOR NEVER AUTO-PICKS RESEARCH FOR
// THE HUMAN PLAYER, AND COMPLETION POSTS THE event00 NOTICE.
// LAW (docs/re/_wip_tRESEVENT.md F1..F6):
//  1. PICK GATE (fn 0x3ea54, 0x3eaef..0x3eb1d): picker FUN_00040018 runs for
//     the player row ONLY when DAT_0x764ae == -1; the shipped scenario
//     MEASURES DAT_0x764ae == 0 (SELF-MANAGED; bank-t1086-preplay/50.sav,
//     pointer-law read with the t100 cadence-word control exact) => the human
//     target word DAT_0x76492 stays 0xffff (queuedTech -1) until the research
//     window writes it (0x47e34). The old cheapest-available auto-pick had NO
//     vendor counterpart.
//  2. IDLEGATE (FUN_0x46aec 0x46bb9/0x46bcb): target == 0xffff -> progress
//     := 0 (0x46b90), NO accrual; the RES bucket is a per-turn rebuild
//     (0x46af5 zeroes it) so an idle turn consumes it (res[o] = 0).
//  3. COMPLETION (0x46c36..0x46c9b): owned mask set, target := 0xffff (NO
//     re-pick), progress := 0, and event ring topic 0 posted IFF the
//     completing race is the player (gate 0x46c70). help.txt event00
//     (extracted help.txt lines 2513-2528): "%s Science Report: Our
//     researchers have discovered %s." buttons Go^to^Research + OK.
//  4. The AI branch is UNTOUCHED (t93 FUN_00040018 law).
#include "game/campaign.h"
#include "harness.h"
#include "human_clicks.h"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {

namespace ag = ascend::game;
namespace fs = std::filesystem;

const fs::path kRepo = ASCENDANCY_SOURCE_DIR;

struct Tables {
    ag::StarStats stats;
    std::vector<std::string> names;
    ag::ResearchTree tree;
    std::vector<ag::PlanetItem> items;
    std::vector<ag::Gizmo> gizmos;
    std::vector<ag::DipFile> ai;
};

Tables& tables() {
    static Tables x;
    static bool loaded = false;
    if (!loaded) {
        std::string err;
        auto st = ag::StarStats::load(kRepo / "extracted/ascend00/starstat.txt", &err);
        if (!st) return x;
        x.stats = *st;
        x.names = ag::loadStarNames(kRepo / "extracted/ascend00/names.txt", &err);
        x.tree = ag::ResearchTree::loadFromFile((kRepo / "extracted/ascend00/restree.txt").string(), err);
        x.items = ag::loadPlanItems((kRepo / "extracted/ascend00/planitem.txt").string(), err);
        x.gizmos = ag::loadGizmos((kRepo / "extracted/ascend00/gizmos.txt").string(), err);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
            if (!df.loadFromFile(path, &err)) return x;
            x.ai.push_back(std::move(df));
        }
        loaded = !x.items.empty();
    }
    return x;
}

ag::Campaign makeCampaign(unsigned seed) {
    ag::CampaignConfig cfg;
    cfg.seed = seed;
    cfg.aiCount = 6;
    cfg.freeForAll = true;
    ag::MapConfig mc;
    mc.seed = seed;
    ag::Galaxy g = ag::MapGenerator(mc, tables().stats, tables().names).generate();
    std::string err;
    return ag::Campaign(cfg, g, &tables().tree, tables().items, tables().gizmos,
                        tables().ai, &err);
}

}  // namespace

// 1. THE IDLE LAW: with no player click, the queue NEVER self-arms — for any
//    number of turns, at any RES income (the old port auto-picked the
//    cheapest available row on turn 1; the vendor cannot: DAT_0x764ae==0).
TEST(resevent_player_queue_idle_until_clicked_tresevent) {
    REQUIRE_DATA();
    auto c = makeCampaign(5);
    CHECK(c.queuedTechFor(ag::kPlayer) == -1);
    ascend::test::HumanClicks clicks(c);
    clicks.setResearchClicks(false);  // build clicks only, NO research disk
    for (int t = 0; t < 60; ++t) { c.advance(); clicks.click(); }
    CHECK(c.queuedTechFor(ag::kPlayer) == -1);        // 0x76492 stays 0xffff
    CHECK(c.techProgressFor(ag::kPlayer) == 0.0);     // 0x46b90 progress := 0
    CHECK(c.techsOwned(ag::kPlayer) == 0);            // nothing researched idle
    // The AI rows DID pick (the AI branch of the same loop is untouched):
    // 0x3eb01..0x3eb1d runs for every non-player race.
    bool anyAiQueued = false;
    for (int o = 1; o < c.ownerCount(); ++o)
        if (c.queuedTechFor(o) >= 0) anyAiQueued = true;
    CHECK(anyAiQueued);
}

// 2. THE DISK CLICK IS THE ONLY PICK PATH + COMPLETION POSTS event00:
//    setStudy (the 0x47e34 analog) arms the row; on completion the queue
//    returns to IDLE (0x46c67 target:=0xffff, NO re-pick) and exactly ONE
//    topic-0 notice line exists, text VERBATIM from help.txt event00.
TEST(resevent_click_then_completion_posts_event00_tresevent) {
    REQUIRE_DATA();
    auto c = makeCampaign(5);
    const auto* tree = c.researchTree();
    if (!tree) { CHECK(false); return; }
    // cheapest legal row (rows 0..2 are prereq-free at start, restree.txt)
    int row = -1;
    for (int r = 0; r < tree->mainCount(); ++r)
        if (!c.techRowOwnedFor(ag::kPlayer, r)) { row = r; break; }
    if (row < 0) { CHECK(false); return; }
    c.setAutoResearch(false);  // the MEASURED default (0x764ae == 0)
    c.setQueuedTechFor(ag::kPlayer, row);  // the 0x47e34 disk-click analog
    ascend::test::HumanClicks clicks(c);
    clicks.setResearchClicks(false);  // a real player who does NOT re-click
    int completionTurn = -1;
    for (int t = 0; t < 400 && !c.over(); ++t) {
        c.advance();
        clicks.click();
        if (c.techRowOwnedFor(ag::kPlayer, row)) { completionTurn = t; break; }
    }
    CHECK(completionTurn >= 0);  // research completes while clicked (tRSV2w)
    if (completionTurn < 0) return;
    // IDLE AFTER COMPLETION (0x46c67): the vendor does NOT re-pick.
    CHECK(c.queuedTechFor(ag::kPlayer) == -1);
    // event00 NOTICE: exactly one topic-0 line, player text verbatim-shape.
    int notices = 0;
    for (const auto& ev : c.events()) {
        if (ev.topic == 0) {
            ++notices;
            CHECK(ev.text.find(" Science Report: Our researchers have discovered ") !=
                  std::string::npos);
            CHECK(ev.text.find(tree->all()[row].name) != std::string::npos);
            CHECK(ev.star == -1);  // 0x46c8f posts ecx=0 (no planet record)
        }
    }
    CHECK(notices == 1);
    // AI completions post NOTHING with topic 0 (0x46c70 player gate).
    int aiCompletions = 0;
    for (const auto& ev : c.events())
        if (ev.text.rfind("owner ", 0) == 0 &&
            ev.text.find(" researched ") != std::string::npos &&
            ev.topic == 0)
            ++aiCompletions;
    CHECK(aiCompletions == 0);
}

// 3. THE AUTO TOGGLE: DAT_0x764ae == -1 IS a real vendor mode (the 0x3eaf8
//    fall-through runs the SAME 0x40018 picker for the player row). With the
//    flag on, the player row self-arms like an AI row.
TEST(resevent_auto_toggle_runs_picker_tresevent) {
    REQUIRE_DATA();
    auto c = makeCampaign(5);
    c.setAutoResearch(true);  // -1 analog
    ascend::test::HumanClicks clicks(c);
    clicks.setResearchClicks(false);
    for (int t = 0; t < 10 && c.queuedTechFor(ag::kPlayer) < 0; ++t) {
        c.advance();
        clicks.click();
    }
    CHECK(c.queuedTechFor(ag::kPlayer) >= 0);  // 0x3eaf8 fall-through
}

// 4. WIRING PINS (statement-anchored, the tESC-1/tWIN-1 discipline): the
//    completion site posts the topic-0 notice behind the kPlayer gate, and
//    the notice-queue drain admits topic>=0 (the modal cannot show a
//    star-less vendor notice without it).
TEST(resevent_wiring_tresevent) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/rewrite/src/game/campaign.cpp");
    std::string src((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    CHECK(!f.fail());
    // Completion posts topic 0 ONLY under the player gate (0x46c70).
    const size_t post = src.find("discovered \" + tq.name + \".\"");
    CHECK(post != std::string::npos);
    if (post != std::string::npos) {
        const std::string blk = src.substr(post > 900 ? post - 900 : 0, 1000);
        CHECK(blk.find("if (o == static_cast<size_t>(kPlayer))") != std::string::npos);
        CHECK(blk.find("-1, 0}") != std::string::npos);  // star=-1, topic=0
    }
    // The IDLE leg replaced the auto-pick: no cheapest-pick loop remains in
    // researchPhase, and the idle leg zeroes queue+progress+bucket.
    const size_t rp = src.find("void Campaign::researchPhase()");
    CHECK(rp != std::string::npos);
    if (rp != std::string::npos) {
        const std::string blk = src.substr(rp, 4200);
        CHECK(blk.find("mayPick") != std::string::npos);
        CHECK(blk.find("autoResearch_") != std::string::npos);
        // the retired port default must be GONE (statement form, not comment):
        CHECK(blk.find("runtimeCost() < tree_->all()[best].runtimeCost()") ==
              std::string::npos);
        // idle leg zeroes all three (0x46b90/0x46c75 + bucket rebuild):
        CHECK(blk.find("techProgress[o] = 0;") != std::string::npos);
        CHECK(blk.find("res[o] = 0;") != std::string::npos);
    }
    // ui.cpp drain admits topic>=0 (a topic-0 notice has no star).
    std::ifstream g(std::string(ASCENDANCY_SOURCE_DIR) + "/rewrite/src/ui/ui.cpp");
    std::string usrc((std::istreambuf_iterator<char>(g)), std::istreambuf_iterator<char>());
    CHECK(!g.fail());
    CHECK(usrc.find("allEv[noticeSeen].topic >= 0") != std::string::npos);
    // tRES2-1: the button/goto LAW moved to ui/layout.h (noticeButtons /
    // noticeGoto) so the unit pin can reach it; ui.cpp CONSUMES both.
    CHECK(usrc.find("noticeButtons(noticeQueue.front().topic)") !=
          std::string::npos);
    std::ifstream lh(std::string(ASCENDANCY_SOURCE_DIR) + "/rewrite/src/ui/layout.h");
    std::string lsrc((std::istreambuf_iterator<char>(lh)), std::istreambuf_iterator<char>());
    CHECK(!lh.fail());
    CHECK(lsrc.find("\"Go to Research\"") != std::string::npos);
    // contAdvanceHalts honours the topic leg (a topic-0 notice HALTS motion —
    // the vendor pump stops on ANY ring entry, tHALT-1 law).
    CHECK(usrc.find("return ev.star >= 0 || ev.topic >= 0;") != std::string::npos);
}
