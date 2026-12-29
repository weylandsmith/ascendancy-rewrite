// SPDX-License-Identifier: GPL-3.0-or-later
// tALTCHORD-X pins — the vendor's campaign-rail ALT-X QUITS THE PROCESS, and
// that is the ONE bit separating it from Escape. Law + every address citation:
// docs/re/_wip_tALTCHORDX.md F1-F5 (decoded from SAVE runtime bytes with
// scripts/tALTCHORDX_dis.py / _exit.py / _exitscan.py; H=0x88, P0=0x1bf450).
//
// WHAT IS MEASURED (vendor, save-runtime code bytes):
//  TRIGGER   Gate B 0x54939 `cmp eax,[0x28a4a4]` (ALT held) sits UPSTREAM of the
//            whole chord tree, so the chord is live on EVERY screen. Dispatcher
//            fn 0x54d18 reads scancode word [0x28a4c4]; `cmp ax,0x31 / jb
//            0x2143cb` falls to the second-level dispatcher at payload 0x54f7b,
//            whose first test is `cmp ax,0x2d / je 0x214217` — sc 0x2d is 'X'.
//  PREDICATE none: arm 0x54dc7 is `xor ecx,ecx; mov [0x24860c],ecx; mov eax,0;
//            ret`. Its four neighbouring arms (0x54d5c/0x54dd7/0x54df2/0x54f4f)
//            all gate on `cmp [0x252ba0],-1`; this one does not (named delta).
//  RESOLVER  clearing [0x24860c] makes the pump guard 0x217d5 (`cmp
//            [0x24860c],-1 / je <pump>`) fall through to the exit tail:
//            ascend.cfg save 0x59810@0x217e3, resume.gam write
//            0x53fe8@0x217ef (filename immediate 0x2429ea == "resume.gam", its
//            ONLY reference in the code), file-blob close 0x20778@0x217fb, ret.
//  TERMINUS  caller 0x7b817 -> 0x780ba -> fn-pointer table DS+0x9724/+0x9728 ->
//            tail-jump 0x785d8 -> `mov ah,0x4c / int 0x21` at 0x785eb. Census:
//            74 int-0x21 sites in the code span, EXACTLY ONE preceded by a 0x4C
//            AX/AH loader. The pump's return IS the process exit.
// Escape is the OTHER exit (tESC-1): the vendor ESC arm 0x54e96 calls only the
// pop FUN_00057020 and has no exit syscall anywhere in its chain, so it ejects
// to the title with the campaign alive. The port must keep those two exits
// distinct — which is what these pins hold.
#include "harness.h"

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

#include "ui/ui.h"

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
// The arm body: from the `letter == 'x'` branch up to the next else-if.
std::string altXArm(const std::string& src) {
    const size_t head = src.find("} else if (letter == 'x') {");
    if (head == std::string::npos) return "";
    const size_t next = src.find("} else if (letter == 'l') {", head);
    return src.substr(head, next == std::string::npos ? std::string::npos
                                                      : next - head);
}
}  // namespace

// THE LAW AS DATA: only 'x' ends the process. Everything else (including the
// other chords the port implements) leaves the loop alone.
TEST(altchordx_only_x_quits_the_process) {
    using E = ascend::ui::AltChordExit;
    CHECK(ascend::ui::altChordExit('x') == E::kQuitProcess);
    // Every other letter the ALT chain knows, plus letters it does not: none
    // may quit. A mutation that widens the predicate must die here.
    for (char c : std::string("abcdefghijklm nopqrstuvwxyz")) {
        if (c == 'x') continue;
        CHECK(ascend::ui::altChordExit(c) == E::kNone);
    }
    // Case-sensitivity is the vendor's: the arm dispatches on the PC SCANCEDE
    // (0x2d), and the port's chain derives a lowercase letter from SDLK_a..z,
    // so an uppercase 'X' is not a chord the vendor dispatches either.
    CHECK(ascend::ui::altChordExit('X') == E::kNone);
}

// THE ARM IS WIRED, QUITS, AND DOES NOT EJECT. The eject flag is the single
// bit that separates Alt-X (process exit) from Escape (title eject, tESC-1),
// so the arm must set quit WITHOUT raising toTitle.
TEST(altchordx_arm_sets_quit_and_never_toTitle) {
    const std::string src = slurp("rewrite/src/ui/ui.cpp");
    CHECK(!src.empty());
    const std::string arm = altXArm(src);
    CHECK(!arm.empty());
    if (arm.empty()) return;
    CHECK(arm.find("quitCause = \"alt-x-quit\";") != std::string::npos);
    CHECK(arm.find("quit = true;") != std::string::npos);
    // THE DISTINCTION PIN: no eject on this leg. Escape keeps that leg alone.
    CHECK(arm.find("toTitle = true") == std::string::npos);
    // Anti-comment trap (tPF-10 law): the assignments must be live statements,
    // not comment text.
    for (const std::string needle : {"quit = true;", "quitCause = \"alt-x-quit\";"}) {
        const size_t at = arm.find(needle);
        if (at == std::string::npos) continue;
        const size_t ls = arm.rfind('\n', at);
        const std::string line = arm.substr(ls + 1, needle.size() + 12);
        const size_t t = line.find_first_not_of(" \t");
        CHECK(t != std::string::npos && line.compare(t, 2, "//") != 0);
    }
    // NOT a `continue`: this event loop re-fetches its event at its TAIL, so
    // skipping the body would re-process the same event forever.
    CHECK(arm.find("continue;") == std::string::npos);
    // The cause must be printed by the tPF-1d instrument (cause line before
    // "ui ok"), so a real run names which exit fired.
    const size_t print = src.find("ui quit cause=%s turn=%d");
    CHECK(print != std::string::npos);
}

// THE ARM SITS IN THE SHARED ALT CHAIN, NOT IN A SCREEN BRANCH. Gate B is
// upstream of the whole chord tree, so the vendor's Alt-X is live on every
// screen; a per-screen arm would be a fidelity bug.
TEST(altchordx_arm_is_in_the_shared_alt_chain) {
    const std::string src = slurp("rewrite/src/ui/ui.cpp");
    const size_t gate = src.find("(ev.key.keysym.mod & KMOD_ALT) &&");
    const size_t arm = src.find("} else if (letter == 'x') {");
    CHECK(gate != std::string::npos);
    CHECK(arm != std::string::npos);
    if (gate == std::string::npos || arm == std::string::npos) return;
    CHECK(gate < arm);
    // ... and between that guard and this arm sit ONLY the sibling
    // letter-chord branches (Alt-M / Alt-L / Alt-S) — no `else if
    // (ev.type ==` may intervene, or the arm has fallen OUT of the ALT-gated
    // block onto the outer event chain. (A distance window was the first
    // attempt and is wrong: the citation comments are long.)
    const std::string between = src.substr(gate, arm - gate);
    CHECK(between.find("} else if (ev.type ==") == std::string::npos);
    CHECK(between.find("letter == 'm'") != std::string::npos);  // same chain
    // And it is governed by the modal guard the chain already has: the arm body
    // must not carve its own modal exception (named delta 1 — the vendor's arm
    // has no [0x252ba0] test, and that guard's meaning is UNMEASURED, so the
    // port keeps the chain-wide `!abilityOpen` rather than inventing one).
    const std::string gateWindow =
        src.substr(gate, arm - gate + 10);
    CHECK(gateWindow.find("!abilityOpen") != std::string::npos);
}

// THE EXIT LEG PERSISTS ascend.cfg BEFORE THE PROCESS GOES. The vendor writes
// ascend.cfg at 0x59810@0x217e3 ON THE EXIT PATH (tALTCHORD-M F1: read once at
// boot, written once at exit, never on the keypress), so the port's cfg guard
// must be in scope BEFORE the title<->campaign loop opens and must therefore
// also cover an Alt-X exit.
TEST(altchordx_exit_still_writes_ascend_cfg) {
    const std::string src = slurp("rewrite/src/main.cpp");
    CHECK(!src.empty());
    const size_t guard = src.find("AudioCfgGuard audioCfgGuard{audio.get()};");
    const size_t loop = src.find("if (!toTitle) break;");
    CHECK(guard != std::string::npos);
    CHECK(loop != std::string::npos);
    if (guard == std::string::npos || loop == std::string::npos) return;
    CHECK(guard < loop);  // guard declared before the loop -> covers every exit
    // The guard's dtor is the ONLY ascend.cfg writer and it is a SAVE, matching
    // the vendor's write-once-at-exit timing (no write per keypress).
    const size_t dtor = src.find("~AudioCfgGuard()");
    CHECK(dtor != std::string::npos && dtor < guard);
    const std::string body = src.substr(dtor, guard - dtor);
    CHECK(body.find("saveVendorCfg()") != std::string::npos);
    CHECK(src.find("saveVendorCfg()", guard) == std::string::npos);
}

// THE TWO EXITS STAY DISTINCT IN main(). Alt-X (toTitle false) breaks the
// title<->campaign loop and returns; Escape (toTitle true) re-enters the title
// with the campaign alive. If both legs set the same flag the distinction is
// gone, which is exactly the D46-shaped error this pin guards.
TEST(altchordx_quit_and_eject_are_different_exits) {
    const std::string main_src = slurp("rewrite/src/main.cpp");
    const size_t brk = main_src.find("if (!toTitle) break;");
    const size_t reentry = main_src.rfind("entryState = BootState::Title;");
    CHECK(brk != std::string::npos);
    CHECK(reentry != std::string::npos);
    if (brk == std::string::npos || reentry == std::string::npos) return;
    // The break precedes the re-entry: only the eject leg can reach the title.
    CHECK(brk < reentry);
    // ui.cpp: exactly TWO toTitle setters remain (the escape eject and the
    // sanctioned tP10-LOAD load-pick). Alt-X must NOT have added a third.
    const std::string ui = slurp("rewrite/src/ui/ui.cpp");
    size_t n = 0, at = 0;
    while ((at = ui.find("toTitle = true;", at)) != std::string::npos) {
        // count live statements only (skip commented-out mentions)
        const size_t ls = ui.rfind('\n', at);
        const std::string line = ui.substr(ls + 1, 40);
        const size_t t = line.find_first_not_of(" \t");
        if (t != std::string::npos && line.compare(t, 2, "//") != 0) ++n;
        at += 1;
    }
    CHECK(n == 2);
}
