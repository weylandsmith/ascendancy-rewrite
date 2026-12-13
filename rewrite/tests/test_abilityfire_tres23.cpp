// SPDX-License-Identifier: GPL-3.0-or-later

// tRES23 — THE HUMAN SPECIAL-ABILITY FIRE PATH (D43 research item 3: the
// Chamachies' "finish current project in one day" did nothing for a human
// player). LAW: docs/re/ability-fire-tres23.md F1..F11. Cited anchors:
//  * FUN_00043b50 (ability body): gate 0x43b7c `cad > counter -> return 0
//    touching NOTHING`; edx==1 (0x43b93) runs the effect switch (jump table
//    file 0x43b10, FreeResearch case 0x4414e) and exit 0x4400a stores
//    row+0x19e := 0x441c9's pre-stored 0 — A FIRE CONSUMES THE CHARGE EVEN
//    WHEN THE BODY NO-OPPED (0x4414e's empty-queue leg jumps straight to
//    0x4400a).
//  * The turn tail 0x3e7cf/0x3e7db/0x3e7df increments row+0x19e for EVERY
//    ability row INCLUDING the player's; the body call at 0x3eb3c skips the
//    player row unless the autoplay toggle dword [0x10ba4] == -1 (measured 0
//    in 317/317 banked saves, scripts/tRES21_eventflag.py). At EXACT
//    equality 0x3e803 the player instead gets ring event TOPIC 24 (0x3e807
//    `call 0x55a60`, edx=0x18) = help.txt event24 2982..2991 "Your species
//    has amassed enough energy to use its special ability." (ONE button OK
//    msg 0, no goto).
//  * THE ONLY HUMAN FIRE: ABILITYWIN handler 0x37b6c (class record file
//    0x8893c). msg 50 && param1 1 -> 0x37cad `edx=1, call 0x43b50`, then
//    sprintf("abres%02d") + 0x33f40 swaps the panel to the abresNN RESULT
//    block (help.txt 2449..2463 for Chamachies: "Done.  Your research will
//    be complete in one day." + ONE button OK msg 0); the return value is
//    IGNORED (the "Done." panel shows even for an unready fire). Any other
//    message -> 0x33ff8 generic dismiss. Query leg 0x37bab (edx=0 probe)
//    rebuilds the "%d day%s" line ONLY on the not-ready branch 0x37bc5.
//  * The 14 `help abresNN` result blocks exist exactly for the CHARGED
//    ability indices {5..14,16,17,19,20} (help.txt grep; passives have no
//    Use^Ability button and no result panel).
#include "game/campaign.h"
#include "game/mapgen.h"
#include "game/research.h"
#include "game/species.h"
#include "game/diplomacy.h"
#include "game/economy.h"
#include "game/starstat.h"
#include "ui/abilitylaw.h"
#include "ui/layout.h"
#include "harness.h"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace ag = ascend::game;
namespace au = ascend::ui;
namespace fs = std::filesystem;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

struct Shared {
    ag::ResearchTree tree;
    std::vector<ag::PlanetItem> items;
    std::vector<ag::Gizmo> gizmos;
    ag::StarStats stats;
    std::vector<std::string> names;
};
Shared& shared() {
    static Shared s = [] {
        Shared x;
        std::string err;
        const fs::path d = fs::path(kRepo) / "extracted" / "ascend00";
        x.tree = ag::ResearchTree::loadFromFile((d / "restree.txt").string(), err);
        x.items = ag::loadPlanItems((d / "planitem.txt").string(), err);
        x.gizmos = ag::loadGizmos((d / "gizmos.txt").string(), err);
        auto st = ag::StarStats::load(d / "starstat.txt", &err);
        if (st) x.stats = *st;
        x.names = ag::loadStarNames((d / "names.txt").string(), &err);
        return x;
    }();
    return s;
}

// Player (owner 0) has ability `ab`; AI owner 1..aiCount get Unknown unless
// aiAb given. freeForAll off keeps diplomacy from ending the run early.
ag::Campaign makePlayerAbility(ag::SpeciesAbility ab, unsigned seed = 7,
                               int aiCount = 2, int stars = 30) {
    Shared& s = shared();
    std::vector<ag::SpeciesAbility> abilities(aiCount, ag::SpeciesAbility::Unknown);
    ag::CampaignConfig cfg;
    cfg.seed = seed;
    cfg.aiCount = aiCount;
    cfg.playerSpecies = static_cast<int>(ab);
    cfg.freeForAll = false;
    ag::MapConfig mc;
    mc.seed = seed;
    mc.starCount = stars;
    ag::Galaxy g = ag::MapGenerator(mc, s.stats, s.names).generate();
    std::vector<ag::DipFile> dip;
    std::string err;
    for (int i = 0; i < aiCount; ++i) {
        ag::DipFile df;
        char p[256];
        std::snprintf(p, sizeof(p), "%s/extracted/ascend00/race%02d.dip",
                      kRepo.c_str(), i + 1);
        if (!df.loadFromFile(p, &err)) std::abort();
        dip.push_back(std::move(df));
    }
    ag::Campaign c(cfg, g, &s.tree, s.items, s.gizmos, std::move(dip),
                   abilities, &err);
    if (!err.empty()) std::abort();
    return c;
}

int countEvents(const ag::Campaign& c, const std::string& needle) {
    int n = 0;
    for (const auto& e : c.events())
        if (e.text.find(needle) != std::string::npos) ++n;
    return n;
}
}  // namespace

// ---- 1. the PLAYER row counts up but NEVER auto-fires ---------------------
TEST(tres23_player_row_counts_but_never_auto_fires) {
    REQUIRE_DATA();
    // Chamachies (SA_FreeResearch, cad 89) on the PLAYER. The vendor turn
    // tail increments row+0x19e for the player row too (0x3e7cf/0x3e7db —
    // gated only by the has-ability bit), but the body call at 0x3eb3c is
    // behind `cmp dh,[0x7458e]` + the autoplay toggle [0x10ba4]==-1, which
    // measures 0 in every captured game (317/317). So: counter keeps
    // climbing PAST cadence and the effect NEVER runs on its own.
    auto c = makePlayerAbility(ag::SpeciesAbility::FreeResearch);
    CHECK(c.abilityOf(0) == ag::SpeciesAbility::FreeResearch);
    CHECK(ag::abilityChargeTurns(ag::SpeciesAbility::FreeResearch) == 89);
    c.setAutoResearch(true);  // the player researches so a row is queued
    for (int t = 0; t < 130; ++t) c.advance();
    CHECK(c.chargeFor(0) == 130);  // counts up unbounded — never consumed
    CHECK(countEvents(c, "SA_FreeResearch") == 0);  // no auto-fire, ever
}

// ---- 2. the readiness NOTICE: topic 24, once per cycle, exact equality ----
TEST(tres23_player_gets_ready_notice_once_at_exact_maturity) {
    REQUIRE_DATA();
    // 0x3e803 `cmp cad, counter` is EXACT equality (the increment leg just
    // stored counter), so the notice posts on EXACTLY the cadence turn and
    // never repeats while the counter keeps climbing (the player never
    // consumes it). help.txt event24 text, topic 24, ONE OK button.
    auto c = makePlayerAbility(ag::SpeciesAbility::FreeResearch);
    int noticeTurn = -1, notices = 0;
    for (int t = 0; t < 130; ++t) {
        c.advance();
        for (const auto& e : c.events()) {
            if (e.topic != 24) continue;
            if (e.turn == t + 1) ++notices;  // count per-advance below
        }
    }
    // recount precisely: events carry their turn
    notices = 0;
    for (const auto& e : c.events())
        if (e.topic == 24) { ++notices; noticeTurn = e.turn; }
    CHECK(notices == 1);
    CHECK(noticeTurn == 89);  // cad[FreeResearch] == 89 exact (t100 table)
    CHECK(countEvents(c, "amassed enough energy") == 1);
    // help.txt event24 verbatim (2985): the notice text must match the vendor
    // block's single text paragraph.
    for (const auto& e : c.events())
        if (e.topic == 24)
            CHECK(e.text == "Your species has amassed enough energy to use "
                            "its special ability.");
}

// ---- 3. the fire gate: 0x43b7c `cad > counter` returns touching NOTHING ---
TEST(tres23_fire_gate_not_ready_touches_nothing) {
    REQUIRE_DATA();
    auto c = makePlayerAbility(ag::SpeciesAbility::FreeResearch);
    c.setAutoResearch(true);
    for (int t = 0; t < 10; ++t) c.advance();
    int queued = -1;
    for (int r = 0; r < c.techCountTotal(); ++r)
        if (c.isTechQueuedFor(0, r)) queued = r;
    CHECK(queued >= 0);
    const int chg = c.chargeFor(0);
    const bool fired = c.fireAbilityFor(0);   // counter 10 < cad 89
    CHECK(!fired);                            // 0x43b82 return 0
    CHECK(c.chargeFor(0) == chg);             // gate touched NOTHING
    CHECK(!c.techRowOwnedFor(0, queued));     // no effect
    CHECK(countEvents(c, "SA_FreeResearch") == 0);
}

// ---- 4. tABILEVENT: a ready fire FILLS THE ACCUMULATOR; the TICK completes
//         it and posts the notice the NEXT turn (D44 item 2) ---------------
TEST(tres23_ready_fire_defers_completion_and_the_notice_arrives_next_turn) {
    REQUIRE_DATA();
    // 0x4414e IS EIGHT INSTRUCTIONS AND WRITES ONE WORD: progress := cost
    // (0x44182 `mov [ebx+0x764a0],ax`). It does NOT set the owned byte, the
    // seen byte, or clear the target, and it posts NO event — the completion
    // is the research tick FUN_00046aec (0x46c4d owned |= 1<<race, 0x46c5d
    // seen, 0x46c67 target := 0xffff, 0x46c75 progress := 0) and the NOTICE
    // lives on that tick behind the player gate 0x46c7e: 0x46c8f posts ring
    // TOPIC 0 = help.txt event00 "... Science Report: Our researchers have
    // discovered %s." docs/re/_wip_tABILEVENT.md W1/W2/W5. D44 ITEM 2 WAS
    // EXACTLY THIS DEFECT: the port completed at the fire site, so the tick
    // never ran the completion leg and the human got the abres19 "Done. Your
    // research will be complete in one day." panel and then NOTHING.
    auto c = makePlayerAbility(ag::SpeciesAbility::FreeResearch);
    c.setAutoResearch(true);
    for (int t = 0; t < 89; ++t) c.advance();
    CHECK(c.chargeFor(0) == 89);
    int queued = -1;
    for (int r = 0; r < c.techCountTotal(); ++r)
        if (c.isTechQueuedFor(0, r)) queued = r;
    CHECK(queued >= 0);
    const int cost = c.researchTree()->all()[queued].runtimeCost();
    CHECK(c.fireAbilityFor(0));               // 0x37cad leg: ready
    // THE FIRE ITSELF COMPLETES NOTHING (0x4414e writes only progress):
    CHECK(!c.techRowOwnedFor(0, queued));     // not owned at the fire site
    CHECK(!c.techRowSeenFor(0, queued));      // 0x46c5d has not run
    CHECK(c.queuedTechFor(0) == queued);      // target NOT cleared (0x46c67)
    CHECK(c.techProgressFor(0) == double(cost));  // 0x44182 progress := cost
    CHECK(c.chargeFor(0) == 0);               // 0x441c9 -> 0x4400a reset
    CHECK(countEvents(c, "SA_FreeResearch") == 1);
    int notices = 0;
    for (const auto& e : c.events())
        if (e.topic == 0) ++notices;
    CHECK(notices == 0);  // no notice at the fire site (0x46c8f not reached)
    // THE NEXT RESEARCH TICK COMPLETES IT AND POSTS THE NOTICE (D44's "the
    // next day"). The tick is the sole poster of topic 0 (player-gated).
    c.advance();
    CHECK(c.techRowOwnedFor(0, queued));      // 0x46c4d ran
    CHECK(c.techRowSeenFor(0, queued));       // 0x46c5d ran (NEW badge)
    CHECK(c.queuedTechFor(0) != queued);      // 0x46c67 target cleared/re-picked
    notices = 0;
    for (const auto& e : c.events()) {
        if (e.topic != 0) continue;
        ++notices;
        CHECK(e.text.find(" Science Report: Our researchers have discovered ") !=
              std::string::npos);
        CHECK(e.text.find(c.researchTree()->all()[queued].name) !=
              std::string::npos);
        CHECK(e.star == -1);                  // 0x46c8f posts ecx=0
        CHECK(e.turn == 90);                  // ONE turn after the fire
    }
    CHECK(notices == 1);                      // exactly once
    CHECK(c.chargeFor(0) == 1);               // counter restarted from 0
}

// ---- 5. THE CHARGE IS CONSUMED EVEN WHEN THE BODY NO-OPS (F5) -------------
TEST(tres23_empty_queue_fire_still_consumes_the_charge) {
    REQUIRE_DATA();
    // The vendor's FreeResearch body with an EMPTY queue (target == 0xffff)
    // jumps 0x44165 -> 0x4400a, and 0x4400a stores the 0 the edx==1 leg
    // pre-set at 0x441c9: pressing USE ABILITY with nothing queued WASTES
    // THE CHARGE and still shows the "Done." panel (0x37cad ignores eax).
    auto c = makePlayerAbility(ag::SpeciesAbility::FreeResearch);
    for (int t = 0; t < 89; ++t) c.advance();   // no setAutoResearch: queue idle
    CHECK(c.chargeFor(0) == 89);
    CHECK(c.queuedTechFor(0) < 0);              // nothing queued (0xffff)
    CHECK(c.fireAbilityFor(0));                 // READY -> body runs, no-ops
    CHECK(c.chargeFor(0) == 0);                 // WASTED (0x4400a store)
    CHECK(countEvents(c, "SA_FreeResearch") == 1);  // the no-op event line
    int owned = 0;
    for (int r = 0; r < c.techCountTotal(); ++r)
        if (c.techRowOwnedFor(0, r)) ++owned;
    CHECK(owned == 0);                          // nothing completed
}

// ---- 6. AI rows still auto-fire (the 0x3eb3c leg is unchanged) -------------
TEST(tres23_ai_rows_still_auto_fire) {
    REQUIRE_DATA();
    // The AI leg (0x3eb3c, edx=1 every turn past cadence) is the OLD port
    // behaviour and the t256 pin (test_species
    // species_free_research_completes_only_the_queued_row_t256) still covers
    // the effect; this pins the SPLIT: owner 1 fires at cad, owner 0 (the
    // player, same ability) never does.
    Shared& s = shared();
    std::vector<ag::SpeciesAbility> abilities(2, ag::SpeciesAbility::FreeResearch);
    ag::CampaignConfig cfg;
    cfg.seed = 34;
    cfg.aiCount = 2;
    cfg.playerSpecies = static_cast<int>(ag::SpeciesAbility::FreeResearch);
    cfg.freeForAll = true;
    ag::MapConfig mc;
    mc.seed = 34;
    mc.starCount = 50;
    ag::Galaxy g = ag::MapGenerator(mc, s.stats, s.names).generate();
    std::vector<ag::DipFile> dip;
    std::string err;
    for (int i = 0; i < 2; ++i) {
        ag::DipFile df;
        char p[256];
        std::snprintf(p, sizeof(p), "%s/extracted/ascend00/race%02d.dip",
                      kRepo.c_str(), i + 1);
        if (!df.loadFromFile(p, &err)) std::abort();
        dip.push_back(std::move(df));
    }
    ag::Campaign c(cfg, g, &s.tree, s.items, s.gizmos, std::move(dip),
                   abilities, &err);
    if (!err.empty()) std::abort();
    for (int t = 0; t < 95; ++t) c.advance();
    CHECK(c.chargeFor(1) == 95 - 89);   // AI fired at 89, counting again
    CHECK(c.chargeFor(0) == 95);        // player never consumed, never fired
    CHECK(countEvents(c, "SA_FreeResearch (owner 1)") >= 1);
    CHECK(countEvents(c, "SA_FreeResearch (owner 0)") == 0);
}

// ---- 7. the abresNN RESULT PANEL census (0x37cad's swap target) -----------
TEST(tres23_abres_result_panel_census) {
    REQUIRE_DATA();
    std::vector<au::AbilityPanel> res;
    std::string err;
    CHECK(au::loadAbilityResultPanels(kRepo + "/extracted/ascend00/help.txt",
                                      &res, &err));
    // normalised to 21 slots (absent index -> index -1); EXACTLY 14 filled.
    CHECK(res.size() == size_t(21));
    int filled = 0;
    for (const auto& p : res)
        if (p.index >= 0) ++filled;
    CHECK(filled == 14);
    // exactly the CHARGED indices (the abil blocks with Use^Ability);
    // passives have no result panel (no button to swap it in).
    for (int k : {5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 20})
        CHECK(au::panelForIndex(res, k) != nullptr);
    for (int k : {0, 1, 2, 3, 4, 15, 18})
        CHECK(au::panelForIndex(res, k) == nullptr);
    // abres19 verbatim (help.txt 2449..2463): the Chamachi result the D43
    // report says the player never saw.
    const au::AbilityPanel* r19 = au::panelForIndex(res, 19);
    CHECK(r19 != nullptr);
    if (r19) {
        CHECK(r19->title == "Chamachies Special Ability");
        CHECK(r19->body == "Done.  Your research will be complete in one day.");
        CHECK(r19->buttons.size() == size_t(1));
        if (!r19->buttons.empty()) {
            CHECK(r19->buttons[0].title == "OK");
            CHECK(r19->buttons[0].msg == 0);   // the dismiss leg (0x33ff8)
        }
        CHECK(r19->chargeLine.empty());  // result blocks carry no %d day%s line
    }
    // The abil panels keep their FIRE button: charged blocks are exactly
    // Use^Ability msg 1 + Cancel msg 0 (t409 census re-pins the shapes).
    std::vector<au::AbilityPanel> ab;
    CHECK(au::loadAbilityPanels(kRepo + "/extracted/ascend00/help.txt", &ab, &err));
    const au::AbilityPanel* a19 = au::panelForIndex(ab, 19);
    CHECK(a19 && a19->buttons.size() == size_t(2));
    if (a19 && a19->buttons.size() == 2) {
        CHECK(a19->buttons[0].title == "Use Ability");
        CHECK(a19->buttons[0].msg == 1);   // msg 1 -> the 0x37cad FIRE leg
        CHECK(a19->buttons[1].title == "Cancel");
        CHECK(a19->buttons[1].msg == 0);
    }
}

// ---- 8. the button-hit law: Use face -> msg 1, else dismiss, out inert ----
// tABILS1 (docs/re/_wip_tABILS1.md W2/W6): the geometry is the VENDOR'S layout
// pass 0x34a04 (called from the ABILITYWIN paint proc 0x37cf8 at 0x37cff, its
// only caller image-wide), NOT a text-width guess. tEVENTBTN
// (docs/re/_wip_tEVENTBTN.md W10) fixes the ANCHOR: the window rect is what
// the shared help-dialog opener 0x33f40 WRITES (0x33fa6..0x33fef: 80,120 ->
// 415,375), not the windows.txt row 60,100-395,355. Band x = X0+8 .. X0+0x147
// = 88..407, y = Y0+0xd9 .. Y0+0xf7 = 337..367, split into EQUAL columns by
// the signed idiv at 0x34b02. Two visible buttons -> 88..247 and 247..407.
TEST(tres23_ability_button_hit_routes_msgs) {
    namespace au2 = ascend::ui;
    std::vector<au2::AbilityButton> btns = {{"Use Ability", 1}, {"Cancel", 0}};
    auto widthOf = [](const std::string& s) { return (int)s.size() * 6; };
    // The band is TEXT-INDEPENDENT: the split must not move when a label is
    // renamed, so the widths fed to the law are irrelevant (mutation pin).
    CHECK(au2::abilityButtonBandX0() == 88);    // 80 + 8
    CHECK(au2::abilityButtonBandX1() == 407);   // 80 + 0x147 == X1 - 8
    CHECK(au2::abilityButtonBandY0() == 337);   // 120 + 0xd9
    CHECK(au2::abilityButtonBandY1() == 367);   // 120 + 0xf7
    const std::vector<int> e = au2::abilityButtonEdges(2);
    CHECK(e.size() == size_t(3));
    CHECK(e[0] == 88 && e[1] == 247 && e[2] == 407);
    const int y = au2::abilityButtonBandY0();
    // child[0] `Use^Ability` (msg 1) owns the LEFT column.
    CHECK(au2::abilityButtonHit(btns, widthOf, 88, y) == 1);
    CHECK(au2::abilityButtonHit(btns, widthOf, 246, y) == 1);
    // child[1] `Cancel` (msg 0) owns the RIGHT column.
    CHECK(au2::abilityButtonHit(btns, widthOf, 248, y) == 0);
    CHECK(au2::abilityButtonHit(btns, widthOf, 407, y) == 0);
    // The split is the idiv midpoint, NOT a text-width boundary: a rename that
    // changes the label width must not move the boundary.
    std::vector<au2::AbilityButton> wide = {{"A Very Long Ability Name", 1},
                                            {"Cancel", 0}};
    CHECK(au2::abilityButtonHit(wide, widthOf, 246, y) == 1);
    CHECK(au2::abilityButtonHit(wide, widthOf, 248, y) == 0);
    // Above/below the 30-px band inside the modal: no face -> the ABILBUTTON
    // msg-50-param1-0 full-rect dismiss (-1 = "inside, no face").
    CHECK(au2::abilityButtonHit(btns, widthOf, 200, 336) == -1);
    CHECK(au2::abilityButtonHit(btns, widthOf, 200, 368) == -1);
    CHECK(au2::abilityButtonHit(btns, widthOf,
                                au2::kAbilityWin.x0 + 160,
                                au2::kAbilityWin.y0 + 20) == -1);
    // outside the modal: inert (-2) — the vendor waits.
    CHECK(au2::abilityButtonHit(btns, widthOf, 10, 10) == -2);
}

// ---- 9. event24's EVENTWIN buttons: ONE OK, no goto ------------------------
TEST(tres23_notice_topic24_one_ok_button) {
    CHECK(au::noticeButtons(24).size() == size_t(1));
    CHECK(au::noticeButtons(24)[0].second == "OK");
    CHECK(au::noticeGoto(24) == 0);   // event24 has no goto button (0x55d9c)
    // the tRES2-1 rows are unchanged
    CHECK(au::noticeButtons(21).size() == size_t(1));
    CHECK(au::noticeButtons(22).size() == size_t(2));
    CHECK(au::noticeGoto(22) == 20);
}

// ---- 10. wiring pins (grep-level): the fire path is WIRED, not a library ---
TEST(tres23_wiring_pins) {
    REQUIRE_DATA();
    auto slurp = [](const char* rel) {
        std::ifstream f(kRepo + rel, std::ios::binary);
        return std::string((std::istreambuf_iterator<char>(f)),
                           std::istreambuf_iterator<char>());
    };
    const std::string ui = slurp("/rewrite/src/ui/ui.cpp");
    // the click routes msg 1 to the fire, and swaps to the result panel
    CHECK(ui.find("camp.fireAbilityFor(ag::kPlayer)") != std::string::npos);
    CHECK(ui.find("abilityResult = true") != std::string::npos);
    CHECK(ui.find("panelForIndex(abilityResultPanels, ai)") != std::string::npos);
    // the charge line only draws while NOT ready (query leg 0x37bc5 leg)
    CHECK(ui.find("if (rem > 0)") != std::string::npos);
    const std::string cp = slurp("/rewrite/src/game/campaign.cpp");
    // the player row posts topic 24 and NEVER runs the body from the loop
    CHECK(cp.find("\" to use its special ability.\", -1, 24}") != std::string::npos);
    CHECK(cp.find("abilityBodyFor(o);") != std::string::npos);
    // the fire path: gate before body, reset after (0x43b7c then 0x4400a)
    const size_t gate = cp.find("if (cad > charge_[owner]) return false;");
    const size_t body = cp.find("abilityBodyFor(owner);");
    const size_t rst = cp.find("charge_[owner] = 0;");
    CHECK(gate != std::string::npos);
    CHECK(body != std::string::npos && gate != std::string::npos && body > gate);
    CHECK(rst != std::string::npos && rst > body);
}
