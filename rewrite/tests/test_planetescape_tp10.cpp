// SPDX-License-Identifier: GPL-3.0-or-later
//
// tP10-PLANET-ESCAPE (2026-12-24) + tP10-ESCPLANET (2026-12-25).
//
// THE VENDOR LAW, restated after tP10-ESCPLANET corrected a mis-decoded jump
// table (docs/re/_wip_tP10PLANETESC.md F1..F13). Escape at state 17 (the planet
// screen) DEFERS the screen pop by one pump step so the planet window gets the
// key first; when nothing is open the deferred pop lands anyway:
//
//   TRIGGER   ESC -> hotkey dispatcher 0x54d18, ESC arm 0x54e96:
//             `cmp [core+0x4226]>>16, 0x11 / mov eax,-1 / jmp epilogue` — state
//             17 is gated out of the IMMEDIATE pop 0x57020 (raw 0x54ead:
//             b8 ff ff ff ff e9 61 01 00 00, a different epilogue from the pop
//             leg's 0x54ec3 `xor eax,eax`). The pump's consume test 0x54956
//             then falls through and ESC is broadcast as msg 3.
//   PREDICATE PLANETALLOC's key tree 0x3aea0, ESC arm 0x3ad05:
//             [PLANLIST+0x35] -> msg 2 hide the list  (0x3ad0e..0x3ad21), DONE
//             [PLSQUARE+0x35] -> msg 2 tear the popup (0x3ad32..0x3ad42), DONE
//             neither         -> QUEUE msg type 3 (0x3ad4c: `mov edx,3 /
//                                 mov eax,0x2bc35c / xor ecx,ecx / call 0x56ad4`)
//   RESOLVER  the queue runner's dispatch 0x55e77 `cmp dx,8 / ja` -> 0x55e86
//             `jmp dword cs:[eax*4+0x215220]`. The table base resolves at
//             payload 0x215220-P0 = 0x55dd0, where ALL NINE entries land on
//             instruction boundaries of a linear walk of the runner; the
//             one-slot-left base 0x55dd4 puts only 4/9 on boundaries and its
//             9th entry outside the code span. That shift is what made the
//             2026-12-24 pass read case 4 (0x55fcb, a message-string builder)
//             as case 3 and conclude the idle leg was inert.
//             THE REAL CASE 3 IS 0x55ead:
//               55ead mov edx,-1 / 55eb2 mov eax,ebp /
//               55eb4 call 0x57020 / 55eb9 jmp 0x56347
//             — the same pop, with the same edx=-1, that the hotkey arm 0x54ebe
//             runs for every non-17 state. Unguarded: five instructions, no
//             state test, no modal test.
//   Corroboration: queue TYPE 3 is the generic deferred screen-pop request —
//   0x35715, 0x36bbf and 0x52045 post it with the same argument shape, and the
//   arm reads none of the record's param fields (the zeroed scan code at
//   0x3ad56 is an unused parameter, not a re-dispatch trick).
//
// PORT LAW PINNED HERE: doEscape's planet arm closes the project list first,
// the square popup second, and on an IDLE planet screen pops ONE screen level
// (17 -> 16) exactly like every other screen. The inert leg the previous task
// shipped implemented a vendor behaviour that does not exist (user-reported
// game-breaker: "now I can't exit the planet screen at all").
#include "harness.h"

#include <fstream>
#include <sstream>
#include <string>

#include "ui/sysview.h"

namespace au = ascend::ui;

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

TEST(planet_escape_closes_list_then_popup_tP10) {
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
    // the list leg comes first, and neither leg may pop — the vendor's legs 1
    // and 2 jmp 0x3aef1 (repaint) WITHOUT queueing msg type 3.
    CHECK(list < popup);
    // The popup leg clears the popup CONTENT too (the msg-2 teardown 0x3d747
    // tears the window down; the port's popup paint reads planetPopup).
    CHECK(arm.find("planetPopup.clear()") < popup);
    // The pop belongs to the IDLE leg only: it must come AFTER both closes.
    const size_t pop = arm.find("stack.escape()");
    CHECK(pop != std::string::npos);
    CHECK(popup < pop);
}

TEST(planet_escape_idle_pops_the_screen_tP10ESCPLANET) {
    const std::string src = slurp("rewrite/src/ui/ui.cpp");
    const std::string arm = planetArm(src);
    CHECK(!arm.empty());
    if (arm.empty()) return;
    // THE DEFECT THIS PINS (user-reported game-breaker 2026-12-25): an idle
    // planet screen used to print "ui escape inert" and stay put. The vendor's
    // deferred pop 0x55ead -> 0x57020 pops one level, so the inert line must
    // be GONE and the pop present on the idle leg.
    CHECK(arm.find("ui escape inert on planet screen") == std::string::npos);
    // The pop is GUARDED by stack.escape()'s return, mirroring the vendor's
    // depth-0 no-op 0x5702f (depth 0 -> return 0, no pop, no quit).
    CHECK(onRealCode(arm, "if (stack.escape()) {"));
    CHECK(onRealCode(arm, "screen = stack.top();"));
    // and it announces the transition the way every other screen's pop does
    CHECK(arm.find("ui screen %s -> %s (esc)") != std::string::npos);
    // ONE pop per Escape (0x57020 pops exactly one level): the arm calls
    // stack.escape() exactly ONCE on real code — no unwind loop to the bottom.
    // Comment mentions don't count (the onRealCode trap, applied per line).
    size_t real = 0, at = 0;
    while ((at = arm.find("stack.escape()", at)) != std::string::npos) {
        const size_t ls = arm.rfind('\n', at);
        if (arm.substr(ls + 1, at - ls).find("//") == std::string::npos) ++real;
        at += 1;
    }
    CHECK(real == 1);
    // NOT a quit, and not a jump past one level: the arm pops through the
    // stack only (0x57020 edits the level stack and calls the set-state
    // 0x56e10; it never exits the process).
    CHECK(arm.find("quit = true") == std::string::npos);
    CHECK(arm.find("toTitle = true") == std::string::npos);
}

TEST(planet_escape_idle_pops_only_one_level_tP10ESCPLANET) {
    // Behavioural half: the vendor pop 0x57020 decrements the level stack by
    // one (0x57075/0x5707d `dec` + store) and sets state to the level beneath
    // (0x56e10), so Escape from the planet screen lands on the SYSTEM VIEW,
    // not on the map.
    au::ScreenStack st(au::kScreenMap);
    st.push(au::kScreenSystemView);
    st.push(au::kScreenPlanet);
    CHECK(st.top() == au::kScreenPlanet);
    CHECK(st.escape());
    CHECK(st.top() == au::kScreenSystemView);
    // Depth-guard parity with 0x5702f (depth 0 -> return 0, no pop): at the
    // bottom escape() reports false, so the planet arm can never empty the
    // stack or quit the campaign from the planet screen.
    CHECK(st.escape());
    CHECK(st.top() == au::kScreenMap);
    CHECK(!st.escape());
    CHECK(st.top() == au::kScreenMap);
}

TEST(planet_escape_keeps_the_other_states_popping_tP10) {
    const std::string src = slurp("rewrite/src/ui/ui.cpp");
    // The generic chain behind the planet arm is untouched: ship-design still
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
