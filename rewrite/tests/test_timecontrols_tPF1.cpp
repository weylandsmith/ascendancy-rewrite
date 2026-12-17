// SPDX-License-Identifier: GPL-3.0-or-later

// tPF-1 / tHALT-1 TIME CONTROLS (D28 P7 + D37 item 2) — the NEXTTURNCONT
// continuous-advance law and the harness turn-cap honesty rule.
//
// Vendor law (VERBATIM sources):
//  - window windows.txt ln556 NEXTTURNCONT: TYPE 25, rect 557,52-632,82,
//    SHAPEFRAME 66, SENDMESSAGE 8, BUTTONSTATE 0 (map STATE "1 1").
//  - help.txt "help 1next2" (ln496-509): "This button is used to advance
//    time continually until an event requiring your attention occurs. When
//    such an event occurs, time advancement will automatically stop, and you
//    will be notified of the event."
//  - tHALT-1 MEASURED (docs/re/_wip_tHALT1.md H4): the frame pump
//    FUN_00054650 posts ring-A command 7 (advance) each pass IFF the
//    continuance latch [core+0x24d9c]==-1 AND the NOTICE ring count is ZERO
//    AND no modal (0x54b79..0x54ba3 disassembly verbatim); the CONT button's
//    resolver case TOGGLES the latch (0x55fc0 `NOT dword [EBP+0x24d9c]`, the
//    only toggle write in the 7-reference census); the EVENTWIN runner
//    FUN_0005526c DISARMS the latch while its modal loop runs and its
//    restore is unreachable in normal play — motion stays stopped until the
//    player presses CONT again.
// The OLD TPF1-A seam (a text heuristic over event lines: "owner 0 " prefix,
// "player", sfx) is SUPERSEDED by that measurement: the vendor tests the
// RING, and ring membership is decided at the fire sites (tEVENTS S3 gates).
//
// D28 P7(b) MEASURED (scripts/tPF1_repro_exit.sh): the plain `--ui` launch
// (no --campaign => turns=0) survives 30 manual NEXT TURN presses — the
// "exits after 20 days" was the HARNESS cap (ui.cpp turns>0 && played>=
// turns) firing on a `--ui --campaign 20` launch, silently. The cap must
// announce itself; these pins pin that announcement.
#include "ui/mapchrome.h"
#include "ui/ui.h"

#include "game/campaign.h"

#include <fstream>
#include <sstream>
#include <string>

#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
namespace ag = ascend::game;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

ag::CampaignEvent ev(const std::string& text, int star = -1) {
    return ag::CampaignEvent{0, text, star};
}
}  // namespace

TEST(timecont_rect_matches_windows_txt_tPF1) {
    // NEXTTURNCONT ln556: X0 557 Y0 52 X1 632 Y1 82 (mapchrome.h).
    CHECK(au::kNextTurnCont.x0 == 557);
    CHECK(au::kNextTurnCont.y0 == 52);
    CHECK(au::kNextTurnCont.x1 == 632);
    CHECK(au::kNextTurnCont.y1 == 82);
    // Adjacent to NEXTTURN (474,52-548,82) with the 9-px gutter the vendor
    // draws between the two buttons — the hit maps must never overlap.
    CHECK(au::kNextTurnCont.x0 > au::kNextTurnBtn.x1);
    CHECK(au::kNextTurnCont.y0 == au::kNextTurnBtn.y0);
}

TEST(timehalt_ring_membership_tHALT1) {
    // H4/L2: the halt test is RING MEMBERSHIP, not text. The port's ring-B
    // entry analogue is the star-bearing line (tEVENTS-1: star>=0 is set
    // exactly at the FUN_00055a60 call-site analogues).
    CHECK(au::contAdvanceHalts(
        ev("Construction of Factory is complete on Procyon B.", 3)));
    CHECK(au::contAdvanceHalts(ev("Colony Vega has free population.", 7)));
    // A STARLESS line is not a ring entry — it never halts (the AI-noise
    // families: research/colonise ability lines carry no star).
    CHECK(!au::contAdvanceHalts(ev("owner 3 researched Xenobiology")));
    CHECK(!au::contAdvanceHalts(ev("Fludentri declared war on the player")));
    // VICTORY halts as GAME END (the pump's own over-leg), prefix-only:
    // mid-text "VICTORY" without star is not the producer line.
    CHECK(au::contAdvanceHalts(ev("VICTORY: Control (end-ctrl.txt)")));
    CHECK(!au::contAdvanceHalts(ev("the VICTORY of owner 3 celebrated")));
    // The star test is >=0: star 0 (the player's own) halts exactly like any
    // other; -1 (no star) never does. Kills an ">0" mutant.
    CHECK(au::contAdvanceHalts(ev("Colony Sol has free population.", 0)));
    CHECK(!au::contAdvanceHalts(ev("Colony Sol has free population.", -1)));
}

TEST(timehalt_wiring_tHALT1) {
    // The pump gates on the NOTICE QUEUE (the ring analogue); the CONT press
    // TOGGLES; NEXT TURN does NOT touch the latch; the modal runner's
    // arrival DISARMS (the user's report: press CONT again to resume).
    std::ifstream f(kRepo + "/rewrite/src/ui/ui.cpp");
    std::stringstream ss;
    ss << f.rdbuf();
    const std::string src = ss.str();

    const size_t click = src.find("inRect(kNextTurnCont, p)");
    CHECK(click != std::string::npos);
    if (click == std::string::npos) return;
    const std::string arm = src.substr(click, 900);
    // TOGGLE (0x55fc0 NOT), not always-on: the assignment must be the
    // negation form.
    CHECK(arm.find("contMode = !contMode;") != std::string::npos);
    CHECK(arm.find("contMode = true;") == std::string::npos);
    CHECK(arm.find("nextAuto = SDL_GetTicks()") != std::string::npos);
    // The t394 inert seam printf is GONE (superseded, not kept alongside).
    CHECK(src.find("next-turn-cont seam") == std::string::npos);

    // NEXT TURN must NOT cancel: no contMode write inside the manual arm.
    const size_t manual = src.find("ui click next-turn\\n");
    CHECK(manual != std::string::npos);
    if (manual != std::string::npos) {
        const std::string mArm = src.substr(manual, 400);
        CHECK(mArm.find("contMode") == std::string::npos);
    }

    // The pump: armed AND ring empty (0x54b82 analogue).
    const size_t pump =
        src.find("if (contMode && !autoplay && noticeQueue.empty() &&");
    CHECK(pump != std::string::npos);
    if (pump != std::string::npos) {
        const std::string pBlock = src.substr(pump, 1400);
        CHECK(pBlock.find("ui cont advance t") != std::string::npos);
        // t631-ADVSPD: the cadence is the MEASURED vendor pass period
        // (kContAdvanceTickMs, ui.h), NOT the inherited autoplay 250 ms.
        CHECK(pBlock.find("kContAdvanceTickMs") != std::string::npos);
        CHECK(pBlock.find("+ 250") == std::string::npos);
        CHECK(pBlock.find("camp.over()") != std::string::npos);  // no spin
        // The superseded text predicate must NOT be back in the pump.
        CHECK(pBlock.find("contAdvanceHalts") == std::string::npos);
    }
    // t631-ADVSPD: the AUTOPLAY leg keeps the 250 ms harness cadence — it is
    // a harness instrument, not game law, and must not drift with the
    // player-facing constant.
    const size_t autoLeg = src.find("autoplay ? SDL_GetTicks() + 250");
    CHECK(autoLeg != std::string::npos);
    // Cadence self-consistency against the two MEASURED witnesses
    // (docs/re/_wip_t631ADVSPD.md W4): the vendor's pump pass rate is
    // 29.25 +-0.5 passes/s (azimuth integration / the 2.0 deg pump step) and
    // its save-ring burst PEAK is 34.8 turns/s (346 turns in 9.9 s). The
    // port's period must land in [28.75, 34.8] turns/s. Mutants: 250 ms ->
    // 4.0 (the reported defect), 16 ms -> 62.5 — both fail.
    CHECK(1000.0 / au::kContAdvanceTickMs >= 28.75);
    CHECK(1000.0 / au::kContAdvanceTickMs <= 34.8);

    // The halt leg: notice drained -> modal up -> latch disarms ONCE
    // (printed), motion does NOT continue.
    const size_t halt = src.find("if (contMode && !noticeQueue.empty()) {");
    CHECK(halt != std::string::npos);
    if (halt != std::string::npos) {
        const std::string hBlock = src.substr(halt, 500);
        CHECK(hBlock.find("contMode = false;") != std::string::npos);
        CHECK(hBlock.find("ui cont advance halt t%d notice: %s") !=
              std::string::npos);
        // Order law: the halt leg runs BEFORE the pump leg, so the pass a
        // notice arrives on can never advance again (counter freezes ON the
        // notice turn — 0x54b51 precedes 0x54b98 in the vendor pump).
        CHECK(halt < pump);
    }
    // The old superseded seam name is gone from the whole tree's UI law.
    CHECK(src.find("nextTurnContAttends") == std::string::npos);

    const size_t cap = src.find("if (turns > 0 && played >= turns)");
    CHECK(cap != std::string::npos);
    if (cap != std::string::npos) {
        const std::string cBlock = src.substr(cap, 1200);
        // tPF-1b REPRO A/B law: the cap LATCHES (capFired) instead of
        // printing mid-run, so the announcement can only appear as the
        // FINAL line after "ui ok: turn N" with the HARNESS-CAP: prefix.
        CHECK(cBlock.find("capFired = turns;") != std::string::npos);
        CHECK(cBlock.find("quit = true;") != std::string::npos);
    }
    const size_t ok = src.find("ui ok: turn %d");
    CHECK(ok != std::string::npos);
    if (ok != std::string::npos) {
        const std::string tail = src.substr(ok, 700);
        CHECK(tail.find("HARNESS-CAP:") != std::string::npos);
        CHECK(tail.find("capFired > 0") != std::string::npos);
        CHECK(tail.find("txt.release()") != std::string::npos);
    }
    // tPF-1b: no second cap print may exist in-loop (single announcement).
    CHECK(src.find("HARNESS-CAP") == src.rfind("HARNESS-CAP"));
}
