// SPDX-License-Identifier: GPL-3.0-or-later

// tAI-LAUNCH PIN — FUN_0003f758 BRANCH 1, the AI SHIPYARD CHANNEL.
// Law source: docs/re/_wip_tAI-launch.md S2 (verbatim disasm
// work/ai_3f758_disasm.txt 0x3f758..0x3f806, sole caller 0x3f159 via
// scripts/tPF6b_callscan.py E8-operand census) + S3 (corpus measurement,
// scripts/r3f758_globals_census.py over 2108/2108 in-game saves:
// ds:0x741b5==0 -> gate tech = restree row 0 "Orbital Structures";
// ds:0x13bc4==1 -> shipped path is the turn>0xaa leg; AI item-22 census
// 45,052 rows, first AI yard t=473 > 170). The need-class scorer bound
// [0x73e3c]==22 (income-law.md T271 item 3, live-measured 4/4) EXCLUDES
// item 22 from scoring, so this channel is the ONLY vendor path by which
// an AI queue ever holds a Shipyard — and a Shipyard at the source star is
// the cited launch precondition (ships.md S5). Without it the AI never
// launches (measured 2026-11-28: 0 launches, 1600t x 4 seeds).
#include "game/campaign.h"
#include "harness.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>

namespace ag = ascend::game;
namespace fs = std::filesystem;

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif
static const fs::path kRepo = ASCENDANCY_SOURCE_DIR;

// Exported shim (t291): fully-qualified, outside the anonymous namespace.
ascend::game::Campaign makeCampaignSized(unsigned seed, int aiCount, int starCount);
ascend::game::Campaign makeCampaignForAiLaunch(unsigned seed) {
    return makeCampaignSized(seed, 6, 50);  // same wiring as makeCampaign defaults
}

TEST(campaign_ai_shipyard_channel_tAIl) {
    REQUIRE_DATA();
    auto c = makeCampaignForAiLaunch(2);
    // Snapshot AI home stars at t0 (every AI owns exactly one star).
    const int owners = c.ownerCount();
    std::vector<int> aiHome(owners, -1);
    for (int s = 0; s < static_cast<int>(c.galaxy().stars.size()); ++s) {
        int o = c.starOwner(s);
        if (o > 0 && aiHome[o] < 0) aiHome[o] = s;
    }
    bool sawYardQueue = false;   // pendingItem==22 on an AI planet
    bool sawYardBuilt = false;   // item 22 in an AI planet's items
    int firstQueueTurn = -1;
    for (int t = 0; t < 320 && !c.over(); ++t) {
        c.advance();
        const int now = c.turn();
        for (int o = 1; o < owners; ++o) {
            // Scan EVERY star the owner holds (the channel may fire on a
            // later-acquired world; at t<320 that is still only homes).
            for (int s = 0; s < static_cast<int>(c.galaxy().stars.size()); ++s) {
                if (c.starOwner(s) != o) continue;
                const auto& ps = c.planetAt(s);
                if (ps.pendingItem == 22) {
                    sawYardQueue = true;
                    if (firstQueueTurn < 0) firstQueueTurn = now;
                }
                for (int it : ps.items)
                    if (it == 22) sawYardBuilt = true;
            }
        }
    }
    // (1) THE CHANNEL FIRES: an AI planet queued a Shipyard (0x3f7eb leg).
    CHECK(sawYardQueue);
    // (2) GATE C: queueing never happens at turn <= 0xaa (turn gate
    //     0x3f7a0; gov==1 shipped so the OR-leg is dead — census 2108/2108).
    CHECK(firstQueueTurn == -1 || firstQueueTurn > 0xaa);
    // (3) THE YARD COMPLETES: item 22 stands on an AI planet (cost 240,
    //     planitem row 22).
    CHECK(sawYardBuilt);
    // (4) LAUNCH FOLLOWS: with a yard, the cited expansionPhase gate
    //     (ships.md S5) lets the AI colonise — some AI owns >1 star.
    bool expanded = false;
    for (int s = 0; s < static_cast<int>(c.galaxy().stars.size()); ++s) {
        int o = c.starOwner(s);
        if (o > 0 && o != aiHome[o]) expanded = true;
    }
    CHECK(expanded);
}

TEST(campaign_ai_channel_gates_tAIl) {
    REQUIRE_DATA();
    // Gate A (yard PRESENT -> channel silent): seed 2 to 320, then the
    // yard-bearing AI planet must never RE-QUEUE a second Shipyard via the
    // channel. Count yards per planet: the vendor 0x3f766 absent-test means
    // one yard per planet forever (no second pendingItem==22 after the
    // first completion on the SAME planet).
    auto c = makeCampaignForAiLaunch(2);
    std::vector<int> yards(c.galaxy().stars.size(), 0);
    int secondQueues = 0;
    for (int t = 0; t < 400 && !c.over(); ++t) {
        c.advance();
        for (size_t s = 0; s < yards.size(); ++s) {
            if (c.starOwner(int(s)) <= 0) continue;
            const auto& ps = c.planetAt(int(s));
            int held = 0;
            for (int it : ps.items) if (it == 22) ++held;
            yards[s] = held;
            if (ps.pendingItem == 22 && held >= 1) ++secondQueues;
        }
    }
    CHECK(secondQueues == 0);
}

// Statement-anchored SOURCE pins (tSPEC-1 idiom: anchor the STATEMENT, skip
// comment lines) — these catch textual mutations of the gate operands that
// the behavioural legs above cannot separate on one seed.
TEST(campaign_ai_channel_source_tAIl) {
    const fs::path p = kRepo / "rewrite/src/game/campaign.cpp";
    std::ifstream f(p);
    CHECK(f.is_open());
    if (!f.is_open()) return;
    std::stringstream ss; ss << f.rdbuf();
    const std::string src = ss.str();
    auto codeHas = [&](const std::string& lit) {
        size_t pos = 0;
        while ((pos = src.find(lit, pos)) != std::string::npos) {
            size_t ls = src.rfind('\n', pos);
            std::string line = src.substr(ls + 1, pos - ls - 1);
            if (line.find("//") == std::string::npos) return true;  // not a comment
            pos += lit.size();
        }
        return false;
    };
    // Gate C verbatim operands: turn 0xaa boundary and the gov==2 OR-leg.
    CHECK(codeHas("turn_ > 0xaa || cfg_.govByte == 2"));
    // Gate B: the IND>=4 skip and the vacancy bound 5 (0x3f788/0x3f79e).
    CHECK(codeHas("gateB = ind0 >= 4"));
    CHECK(codeHas("gateB = vac < 5"));
    // Gate D: restree row 0 (ds:0x741b5 measured 0) must be the TESTED row.
    CHECK(codeHas("ownedTech[o][0]"));
    // The channel queues item id via itemId("Shipyard") and CONSUMES the
    // selector turn (0x3f162).
    CHECK(codeHas("itemId(\"Shipyard\")"));
}
