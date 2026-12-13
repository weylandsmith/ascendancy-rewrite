// SPDX-License-Identifier: GPL-3.0-or-later
// tRES2-1 (D43 RESEARCH item 1) — THE TWO RESEARCH NOTICES THE PORT NEVER
// POSTED, and the EVENTWIN button/goto law that decides whether a posted
// notice is VISIBLE AT ALL.
//
// LAW SOURCE (work/r331_disasm.txt, docs/re/_wip_tRES2-1.md T5..T8):
//  1. RUINS-DISCOVERY GRANT NOTICE (ring topic 0x16 = help.txt event22).
//     FUN_00046e84 (the free-tech grant, sole caller 0x39173 = the Xeno Dig
//     completion tail) posts at 0x46f8e: eax=0x7a35c, edx=0x16, ebx=picked
//     ROW, ecx=the dig PLANET RECORD (the caller stashes esi in ebx at
//     0x39162; the callee saved it at [esp+0xc8], 0x46e98). Posted ONLY when
//     the owner is the player (0x46f71/0x46f77 cmp BYTE ds:0x7458e).
//     help.txt 2533..2551 event22: "%s Science Report: Excavation and
//     analysis of ruins on %s has led to the discovery of %s!" with buttons
//     Go^to^Research (msg 1) + OK (msg 0).
//     THE PORT DEFECT: freeTechGrantFor posted a placeholder line with
//     topic=-1/star=-1, and the ui drain admits only star>=0 || topic>=0
//     (ui.cpp noticeQueue admission) — so a ruins discovery showed NO MODAL.
//  2. FIRST-SHIP-READY NOTICE (ring topic 0x15 = help.txt event21).
//     FUN_0x46cac is called at 0x46c96 after EVERY player research
//     completion. Once-ever latch: test [state+0x1d6e] (0x46cb2), set
//     0xffffffff (0x46cdf). Gate FUN_0x46cf0 returns -1 only when ALL FOUR
//     ownership dwords [rec+0x47], +0x92, +0xdd, +0x128 (restree stride 0x4b
//     => ROWS 0,1,2,3) carry bit 1<<race: Orbital Structures, Interplanetary
//     Exploration, Tonklin Diary, Spacetime Surfing — exactly the
//     "generators, engines, and star lane drives" set event21's own text
//     names (help.txt 2935..2950). Post 0x46cda: edx=0x15, ebx=ecx=0 (NO
//     planet payload). help.txt event21 has ONE button ("OK" msg 0).
//     THE PORT DEFECT: no equivalent existed anywhere (no topic-21 poster).
//  3. EVENTWIN BUTTON/GOTO LAW (FUN_0x55ae8 pump: edi = goto msg type, 0 =
//     none, 0x55d9c `test ebx,ebx / je 0x55db1` skips the goto):
//       topic 0  -> 0x14 (0x55bae) RESEARCH screen, 2 buttons
//       topic 22 -> 0x14 via 0x55d12 `cmp ecx,0x16`, whose FLAGS SURVIVE the
//                   unconditional `jmp 0x55d69` into `je 0x55bae`; 2 buttons
//       topic 21 -> falls through to 0x55d69 with edi=0 = NO GOTO; 1 button
//       topics 1/2/15/16/17/18 -> 0x11 PLANET view
//     THE PORT DEFECT: ui.cpp titled the left button "Go to Research" for
//     topic 0 ONLY and routed every other topic to the planet view — so a
//     topic-22 notice offered "Go to Planet" and a topic-21 notice a DEAD
//     "Go to Planet" button (star = -1, the click did nothing).
#include "game/campaign.h"
#include "ui/layout.h"
#include "harness.h"
#include "human_clicks.h"

#include <string>

namespace ag = ascend::game;
namespace au = ascend::ui;

ag::Campaign makeCampaignForDemolish(unsigned seed);  // test_campaign.cpp

namespace {

int countTopic(const ag::Campaign& c, int topic) {
    int n = 0;
    for (const auto& e : c.events())
        if (e.topic == topic) ++n;
    return n;
}

const ag::CampaignEvent* lastTopic(const ag::Campaign& c, int topic) {
    const ag::CampaignEvent* found = nullptr;
    for (const auto& e : c.events())
        if (e.topic == topic) found = &e;
    return found;
}

}  // namespace

// 1. THE RUINS GRANT POSTS A VISIBLE NOTICE: topic 22, event22 text shape,
//    star = the dig's star. Before this change the line carried topic=-1 and
//    star=-1 and the UI drain dropped it — the defect the player reported as
//    "research completions sometimes notify NOT AT ALL".
TEST(research_notice_ruins_grant_posts_event22_tres21) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(202);
    const size_t before = c.events().size();
    const int pick = c.freeTechGrantFor(ag::kPlayer, /*digStar=*/3);
    CHECK(pick >= 0);
    bool posted = false;
    for (size_t i = before; i < c.events().size(); ++i) {
        const auto& e = c.events()[i];
        if (e.topic != 22) continue;
        posted = true;
        CHECK(e.text.find("Excavation and analysis of ruins on") !=
              std::string::npos);
        CHECK(e.text.find("has led to the discovery of") != std::string::npos);
        CHECK(e.text.find(c.researchTree()->all()[pick].name) !=
              std::string::npos);
        CHECK(e.star == 3);  // ecx = the dig planet record at 0x46f8e
    }
    CHECK(posted);
    // NO topic-21 side effect from the GRANT path: FUN_0x46e84..0x46f9d
    // contains exactly one 0x55a60 call (0x46f8e) and NO call to 0x46cac.
    CHECK(countTopic(c, 21) == 0);
}

// 2. AI GRANTS POST NOTHING (0x46f77 player gate).
TEST(research_notice_ruins_grant_ai_is_silent_tres21) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(202);
    const size_t before = c.events().size();
    CHECK(c.freeTechGrantFor(1, 3) >= 0);
    for (size_t i = before; i < c.events().size(); ++i)
        CHECK(c.events()[i].topic != 22);
}

// 3. FIRST-SHIP-READY (event21): completing the FOURTH of restree rows 0..3
//    posts topic 21 exactly ONCE; three of the four post nothing, and a later
//    completion never re-posts (the 0x1d6e latch).
TEST(research_notice_first_ship_once_tres21) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(7);
    const auto* tree = c.researchTree();
    if (!tree) { CHECK(false); return; }
    c.setAutoResearch(false);  // the MEASURED human default (0x764ae == 0)
    ascend::test::HumanClicks clicks(c);
    clicks.setResearchClicks(false);
    // Rows 0..3 in prereq order (restree.txt: row 1 prereq 0; row 3 prereqs
    // 1,2). Queue each, advance until owned.
    for (int row = 0; row <= 3; ++row) {
        c.setQueuedTechFor(ag::kPlayer, row);
        for (int t = 0; t < 600 && !c.over() && !c.techRowOwnedFor(ag::kPlayer, row);
             ++t) {
            c.advance();
            clicks.click();
        }
        if (!c.techRowOwnedFor(ag::kPlayer, row)) {
            CHECK(false);  // row never completed within 600 turns
            return;
        }
        // THE GATE: three of four (rows 0..2 done) must NOT post event21.
        if (row < 3) CHECK(countTopic(c, 21) == 0);
    }
    // Fourth drive-row complete -> exactly one topic-21 notice, event21 text,
    // NO planet payload (0x46cda posts ebx=ecx=0).
    CHECK(countTopic(c, 21) == 1);
    const auto* e = lastTopic(c, 21);
    if (e) {
        CHECK(e->text.find("We now have all technology") != std::string::npos);
        CHECK(e->text.find("generators, engines, and star lane drives") !=
              std::string::npos);
        CHECK(e->text.find("Shipyard") != std::string::npos);
        CHECK(e->star == -1);
    }
    // LATCH: a FIFTH completion never re-posts (0x46cb2 test / 0x46cdf set).
    for (int row = 4; row < tree->mainCount(); ++row) {
        if (c.techRowOwnedFor(ag::kPlayer, row)) continue;
        c.setQueuedTechFor(ag::kPlayer, row);
        for (int t = 0; t < 600 && !c.over() && !c.techRowOwnedFor(ag::kPlayer, row);
             ++t) {
            c.advance();
            clicks.click();
        }
        break;
    }
    CHECK(countTopic(c, 21) == 1);
}

// 4. EVENTWIN BUTTON + GOTO LAW (FUN_0x55ae8 arm table + the help.txt button
//    blocks). Topic 21 has NO goto button at all; topic 22 goes to RESEARCH.
TEST(research_notice_eventwin_buttons_tres21) {
    // event00 / event22 -> Go^to^Research + OK, goto RESEARCH (0x14 = 20).
    for (int t : {0, 22}) {
        const auto b = au::noticeButtons(t);
        CHECK(b.size() == 2);
        CHECK(b[0].second == "Go to Research");
        CHECK(b[1].second == "OK");
        CHECK(au::noticeGoto(t) == 20);
    }
    // event21 -> OK ONLY, no goto armed (edi stays 0 -> 0x55d9c skips it).
    const auto b21 = au::noticeButtons(21);
    CHECK(b21.size() == 1);
    CHECK(b21[0].second == "OK");
    CHECK(au::noticeGoto(21) == 0);
    // Planet-record topics (event01 etc.) keep Go^to^Planet (0x11 = 17).
    for (int t : {1, 2, 15, 16, 17, 18, -1}) {
        const auto b = au::noticeButtons(t);
        CHECK(b.size() == 2);
        CHECK(b[0].second == "Go to Planet");
        CHECK(au::noticeGoto(t) == 17);
    }
    // tEVENTBTN: the wells are BAND COLUMNS, not the windows.txt static rects.
    // The band is the RUNTIME rect's (80,120-415,375 — what 0x33f40 writes at
    // 0x33fa6..0x33fef) x0+8 .. x0+0x147 = 88..407, y0+0xd9 .. y0+0xf7 =
    // 337..367, split by the 0x34b02 idiv; MEASURED on the vendor EVENTWIN
    // grab work/r1/t298-run2-swallowed-popup/_raw_11_popup.png (bar ink one
    // continuous run guest x 87..407 rows 337..367, label centroids 167.0 /
    // 327.0 vs predicted centres 167.5 / 327.0; docs/re/_wip_tEVENTBTN.md
    // W10). The old static rects 70,320-180,345 / 275,320-385,345 are REFUTED:
    // they predict a 95-px gap at x 180..275 the witness does not have.
    const auto b = au::noticeButtons(0);
    CHECK(b[0].first.x0 == 88 && b[0].first.y0 == 337 &&
          b[0].first.x1 == 247 && b[0].first.y1 == 367);
    CHECK(b[1].first.x0 == 247 && b[1].first.y0 == 337 &&
          b[1].first.x1 == 407 && b[1].first.y1 == 367);
    // ONE `button` record arms ONE child -> divisor 1 -> the whole band
    // (0x34b02 with ecx=1; the t298 witness's one-button blocks span it).
    const auto b21b = au::noticeButtons(21);
    CHECK(b21b[0].first.x0 == 88 && b21b[0].first.x1 == 407);
}
