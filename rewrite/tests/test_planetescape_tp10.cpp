// SPDX-License-Identifier: GPL-3.0-or-later

// tP10-PLANET-ESCAPE (2026-12-24). Vendor Escape at state 17 (the planet
// screen) NEVER pops the screen stack: the hotkey dispatcher fn 0x54d18's ESC
// arm 0x54e96 tests `cmp [core+0x4226]>>16, 0x11` and returns -1 WITHOUT
// calling the pop 0x57020 (raw 0x54ead: b8 ff ff ff ff e9 61 01 00 00 — a
// different epilogue from the pop leg's 0x54ec3 `xor eax,eax`). The pump's
// consume test 0x54956 then falls through and ESC is broadcast as msg 3 to
// the state's windows; PLANETALLOC's key tree 0x3aea0 arm scan==1 (ESC arm
// 0x3ad05) hides the PLANLIST ([w+0x35], 0x3ad0e..0x3ad21), else the PLSQUARE
// popup (0x3ad32..0x3ad42), else queues msg 3 with the scan code zeroed
// (0x3ad4c) whose runner arm 0x55fcb contains no pop call at all.
// Full citations: docs/re/_wip_tP10PLANETESC.md F1..F10.
//
// Port law pinned here (the established ui.cpp source-scan pattern, cf.
// test_toTitle_tESC1.cpp): doEscape's state-17 arm closes the project list
// first, the square popup second, and NOTHING on an idle planet screen — and
// it never touches the screen stack from that arm.
#include "harness.h"

#include <fstream>
#include <sstream>
#include <string>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
const std::string kRepo = ASCENDANCY_SOURCE_DIR;
std::string slurp(const std::string& rel) {
    std::ifstream f(kRepo + "/" + rel);
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}
// The body of doEscape's planet arm: from the arm head to the next `} else
// if` at the same chain level.
std::string planetArm(const std::string& src) {
    const size_t head = src.find("auto doEscape = [&](const char* escCause)");
    if (head == std::string::npos) return "";
    const size_t arm = src.find("screen == kScreenPlanet", head);
    if (arm == std::string::npos || arm - head > 4000) return "";
    const size_t nxt = src.find("} else if (screen == kScreenShipDesign", arm);
    if (nxt == std::string::npos) return "";
    return src.substr(arm, nxt - arm);
}
bool onRealCode(const std::string& src, const std::string& stmt) {
    // anti-comment trap (tPF-10 law): the statement must not sit on a // line
    const size_t at = src.find(stmt);
    if (at == std::string::npos) return false;
    const size_t ls = src.rfind('\n', at);
    const std::string line = src.substr(ls + 1, at - ls);
    return line.find("//") == std::string::npos;
}
}  // namespace

TEST(planet_escape_arm_exists_and_is_first_after_modal_tP10) {
    const std::string src = slurp("rewrite/src/ui/ui.cpp");
    const std::string arm = planetArm(src);
    CHECK(!arm.empty());
    if (arm.empty()) return;
    // The arm sits AFTER the ability-modal dismiss (modal precedence, t409)
    // and BEFORE the ship-design pop — i.e. it is the first screen-level arm.
    CHECK(src.find("abilityResult = false;") < src.find("screen == kScreenPlanet"));
}

TEST(planet_escape_closes_list_then_popup_then_nothing_tP10) {
    const std::string src = slurp("rewrite/src/ui/ui.cpp");
    const std::string arm = planetArm(src);
    CHECK(!arm.empty());
    if (arm.empty()) return;
    const size_t list = arm.find("projectOpen = false;");
    const size_t popup = arm.find("planetPopupOpen = false;");
    CHECK(list != std::string::npos);
    CHECK(popup != std::string::npos);
    CHECK(onRealCode(arm, "projectOpen = false;"));
    CHECK(onRealCode(arm, "planetPopupOpen = false;"));
    // MEASURED PRECEDENCE (0x3ad0c tests PLANLIST +0x35 BEFORE PLSQUARE +0x35):
    // the list leg must come first.
    CHECK(list < popup);
    // The popup leg clears the popup CONTENT too (the msg-2 teardown 0x3d747
    // tears the window down; the port's popup paint reads planetPopup).
    CHECK(arm.find("planetPopup.clear()") < popup);
    // Idle leg: prints the inert line, mutates nothing else.
    CHECK(arm.find("ui escape inert on planet screen") != std::string::npos);
}

TEST(planet_escape_never_touches_the_screen_stack_tP10) {
    const std::string src = slurp("rewrite/src/ui/ui.cpp");
    const std::string arm = planetArm(src);
    CHECK(!arm.empty());
    if (arm.empty()) return;
    // THE DEFECT THIS PINS: ESC at state 17 must not pop. No stack call and
    // no screen assignment may appear inside the planet arm.
    CHECK(arm.find("stack.escape()") == std::string::npos);
    CHECK(arm.find("stack.pop") == std::string::npos);
    CHECK(arm.find("screen = ") == std::string::npos);  // not "screen == "
    CHECK(arm.find("quit = true") == std::string::npos);
    CHECK(arm.find("toTitle = true") == std::string::npos);
}

TEST(planet_escape_keeps_the_other_states_popping_tP10) {
    const std::string src = slurp("rewrite/src/ui/ui.cpp");
    // The generic chain behind the new arm is untouched: ship-design still
    // pops, and the generic stack-escape leg still exists after it.
    const size_t arm = src.find("screen == kScreenPlanet");
    const size_t design = src.find("screen == kScreenShipDesign", arm);
    const size_t generic = src.find("} else if (stack.escape())", design);
    CHECK(arm != std::string::npos);
    CHECK(design != std::string::npos);
    CHECK(generic != std::string::npos);
    if (arm == std::string::npos || design == std::string::npos) return;
    CHECK(arm < design && design < generic);
}
