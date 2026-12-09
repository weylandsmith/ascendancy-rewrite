// SPDX-License-Identifier: GPL-3.0-or-later
// tSHIPYARD-2 (D44 ship-builder "NO hull-type selection at all") — THE HULL
// BUTTON CYCLES THE HULL SIZE. Vendor law docs/re/_wip_tSHIPYARD2.md F6/F7/F8:
// the SHIP-DESIGN window's message handler 0x4dd50 (class table file 0x88ac4,
// ..\shipwin.cpp) routes msg 50 (windows.txt HULL button) to the hull cycle
// 0x4e63c, verbatim:
//   ebx = current class ; esi = ebp = 0
//   0x4e665 test esi,esi / jne return            ; stop flag
//   0x4e66d inc ebx ; 0x4e66e cmp ebx,4 / 0x4e673 xor ebx,ebx   ; wrap 0..3
//   0x4e675 cmp ebx,2 -> gate bit(race) in ds:0x74d1c>>24 ; skip if clear
//   0x4e694 cmp ebx,3 -> gate bit(race) in ds:0x750a0>>24 ; skip if clear
//   0x4e6c2 cmp ebx,current -> 0x4e6c6 esi=-1, ebp=0: STOP, NO CHANGE
//   0x4e6cf call 0x497a8 redesign(ebx); refuse (eax==0) -> keep cycling;
//           success -> esi=ebp=-1, stop CHANGED (0x4e6e2 also sets [w+0xbd])
// The two gate datums ARE research rows: 0x74d1c-0x7478b = 75*19
// ('Advanced^Exploration'), 0x750a0-0x7478b = 75*31 ('Large^Scale^Construction')
// under the OQ-013 live-table row law. Class 1 is NEVER gated.
// Runtime witness: scripts/tSHIPYARD2_hullgate.py (4141 saves, hull domain is
// exactly 0..3) and scripts/tSHIPYARD2_hullgate2.py (397 saves / 2809
// player-owned rows, ZERO gate violations — every owned hull's gate bit is set
// for its owner).
//
// EVERY expectation below was produced by an instruction-by-instruction
// simulation of 0x4e63c..0x4e6f5 over the full input domain, not by hand.
#include "ui/shipdesign.h"
#include "harness.h"

#include <fstream>
#include <sstream>
#include <string>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;
std::string slurp2(const std::string& rel) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/" + rel);
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}
}  // namespace

// THE PLAIN WALK: with every class admissible the press steps one class up
// and wraps 3 -> 0. (Simulated: cur=0 always yields 1, since class 1 is
// ungated and its cap is never the binding constraint at filled <= 5.)
TEST(hull_cycle_plain_walk_tshipyard2) {
    CHECK(au::hullCycleNext(0, true, true) == 1);
    CHECK(au::hullCycleNext(1, true, true) == 2);
    CHECK(au::hullCycleNext(2, true, true) == 3);
    CHECK(au::hullCycleNext(3, true, true) == 0);  // 0x4e66e cmp 4 / 0x4e673 xor
}

// THE GATES (0x4e675 class 2 / 0x4e694 class 3). Class 1 is never gated, so
// from class 0 the press ALWAYS lands on 1 regardless of the gate bits.
TEST(hull_cycle_gates_tshipyard2) {
    CHECK(au::hullCycleNext(0, false, false) == 1);
    CHECK(au::hullCycleNext(0, true, false) == 1);
    CHECK(au::hullCycleNext(0, false, true) == 1);
    // From class 1 with both gates closed the walk skips 2 and 3 and wraps to
    // 0 (measured: cur=1 g2=0 g3=0 -> 0).
    CHECK(au::hullCycleNext(1, false, false) == 0);
    // Large only: 1 -> 2; Enormous only: 1 -> 3 (the skip lands on 3).
    CHECK(au::hullCycleNext(1, true, false) == 2);
    CHECK(au::hullCycleNext(1, false, true) == 3);
    // From the top of a closed domain the walk wraps to the only admissible
    // class below (measured: cur=2 g2=1 g3=0 -> 0 ; cur=3 g2=0 g3=1 -> 0).
    CHECK(au::hullCycleNext(2, true, false) == 0);
    CHECK(au::hullCycleNext(3, false, true) == 0);
}

// THE SAME-CLASS STOP (0x4e6c2 jne / 0x4e6c6 esi=-1, ebp=0). When the walk
// comes round to the class the design already holds it returns WITHOUT
// CHANGING — the vendor never re-applies the current hull. Measured: a design
// on class 1 carrying 10 gizmos (cap 10) with both gates closed cannot move,
// because 2 and 3 are gated, 0 is too small (cap 5 < 10), and 1 stops.
TEST(hull_cycle_same_class_is_noop_tshipyard2) {
    CHECK(au::hullCycleNext(1, false, false, /*filled=*/10) == 1);
    // Same shape one class up: class 2 (gates 1/0) at filled 12 > cap 10 of
    // class 1 and > cap 5 of class 0 stops on itself (measured f12->2).
    CHECK(au::hullCycleNext(2, true, false, /*filled=*/12) == 2);
    CHECK(au::hullCycleNext(3, false, true, /*filled=*/12) == 3);
}

// THE REDESIGN REFUSE EDGE (0x497da: refuse iff cap[new] < filled, then keep
// cycling). Cap table u16@0x6842+2*hull = {5,10,15,25} (docs/re/ships.md S18,
// 1234/1234 against runtime). Measured table at filled=12 with both gates
// open: 0->2 (Small and Medium too small), 1->2, 2->3, 3->2.
TEST(hull_cycle_capacity_refuse_tshipyard2) {
    CHECK(au::kHullCapTable[0] == 5 && au::kHullCapTable[1] == 10 &&
          au::kHullCapTable[2] == 15 && au::kHullCapTable[3] == 25);
    CHECK(au::hullCycleNext(0, true, true, /*filled=*/12) == 2);
    CHECK(au::hullCycleNext(1, true, true, /*filled=*/12) == 2);
    CHECK(au::hullCycleNext(2, true, true, /*filled=*/12) == 3);
    CHECK(au::hullCycleNext(3, true, true, /*filled=*/12) == 2);
    // filled == cap is ADMITTED (the vendor refuses on `<`, not `<=`): from
    // class 0 at filled=10 the walk takes Medium (cap 10).
    CHECK(au::hullCycleNext(0, true, true, /*filled=*/10) == 1);
    // And at filled=25 only Enormous fits, so from class 3 the walk stops on
    // itself rather than shrinking (measured cur=3 g2=1 g3=1 f25 -> 3).
    CHECK(au::hullCycleNext(3, true, true, /*filled=*/25) == 3);
}

// THE VENDOR'S SPIN (F8, a real defect, reproduced by simulation over all
// 4*4*40 = 640 states): the loop's ONLY exits are "candidate == current" and
// "redesign succeeded". If the design's CURRENT class is itself gated off
// (you hold a Large/Enormous hull whose tech gate bit is clear) AND no
// admissible class can hold the gizmo count, neither exit is reachable and
// 0x4e665 spins forever. 96 of the 640 states hang; all 96 violate a state
// invariant the game maintains (a design never exceeds its own hull's cap, so
// `filled <= cap[current]` always admits the current class), which is why the
// spin is unreachable in play. The port keeps a 4-step bound instead of
// reproducing the hang, and agrees with the vendor on all 152 legal states
// (0 mismatches — scripts/tSHIPYARD2_hulllaw.py).
TEST(hull_cycle_port_bounds_the_vendor_spin_tshipyard2) {
    // Current class gated off + nothing fits: the vendor spins, the port
    // returns the design unchanged.
    CHECK(au::hullCycleNext(2, false, false, /*filled=*/30) == 2);
    CHECK(au::hullCycleNext(3, false, false, /*filled=*/30) == 3);
    // Current class gated off but something DOES fit: both terminate, and the
    // port matches the vendor (measured cur=2 g2=0 g3=1 f5 -> 3).
    CHECK(au::hullCycleNext(2, false, true, /*filled=*/5) == 3);
}

// THE GATE ROWS ARE THE RESEARCH ROWS THE VENDOR'S DATUM ADDRESSES NAME.
TEST(hull_gate_rows_are_research_rows_tshipyard2) {
    // 0x74d1c - 0x7478b = 0x591 = 75*19 ; 0x750a0 - 0x7478b = 0x915 = 75*31
    // (OQ-013 RESTREE live-table law: row base 0x7478b + 0x4b*k, ownership
    // mask at byte +3). Pinned as arithmetic so a restree reindex trips here.
    CHECK((0x74d1c - 0x7478b) == 75 * au::kHullGateRowLarge);
    CHECK((0x750a0 - 0x7478b) == 75 * au::kHullGateRowEnormous);
    REQUIRE_DATA();
    std::ifstream f(kRepo + "/extracted/ascend00/restree.txt");
    if (!f) return;  // REQUIRE_DATA already counted the skip
    std::string line;
    std::getline(f, line);  // the count line ("66")
    std::getline(f, line);  // blank line between the count and row 0
    // Row k is file line 3+k (grep -n: row 19 'Advanced^Exploration' is line
    // 22, row 31 'Large^Scale^Construction' is line 34).
    for (int i = 0; i <= au::kHullGateRowLarge; ++i) std::getline(f, line);
    CHECK(line.find("Advanced^Exploration") != std::string::npos);
    for (int i = au::kHullGateRowLarge + 1; i <= au::kHullGateRowEnormous; ++i)
        std::getline(f, line);
    CHECK(line.find("Large^Scale^Construction") != std::string::npos);
}

// WIRING: the HULL tab press runs the CYCLE, not the category selector.
TEST(hull_cycle_wiring_tshipyard2) {
    REQUIRE_DATA();
    const std::string ui = slurp2("rewrite/src/ui/ui.cpp");
    CHECK(!ui.empty());
    CHECK(ui.find("ascend::ui::hullCycleNext(") != std::string::npos);
    CHECK(ui.find("kHullGateRowLarge") != std::string::npos);
    CHECK(ui.find("kHullGateRowEnormous") != std::string::npos);
    // The msg-50 arm precedes the category-selector assignment, so HULL no
    // longer just re-points the gizmo list.
    const size_t hull = ui.find("tab->sendMessage == 50");
    const size_t assign = ui.find("designTabMsg = tab->sendMessage");
    CHECK(hull != std::string::npos && assign != std::string::npos);
    CHECK(hull < assign);
}
