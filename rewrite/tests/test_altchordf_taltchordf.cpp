// SPDX-License-Identifier: GPL-3.0-or-later
// tALTCHORD-F pins — Alt+'-' and Alt+'=' scale the pump, exactly like the bare
// keys. The measurement is docs/re/_wip_tALTCHORDF.md F1-F4 (decoded from SAVE
// runtime bytes; H=0x88, P0=0x1bf450 for save 51.sav; addresses PAYLOAD):
//
//   TRIGGER   Gate B 0x54939 (`cmp eax,[0x28a4a4]`, ALT held) is UPSTREAM of the
//             chord tree, so a chord is attempted for EVERY keypress while ALT
//             is down. Dispatcher 0x54d18 reads the scancode word [0x28a4c4]:
//             `cmp ax,0x20 / jb 0x54faf` -> `cmp ax,0x12 / jb 0x54ff1` ->
//             `cmp ax,1 / jb 0x54ead / jbe 0x54e96` -> `cmp ax,0x11 / je
//             0x54df2` -> 0x5500b `mov eax,0xffffffff / ret`. Scancodes 0x0c
//             ('-') and 0x0d ('=') take NO arm: the chord is UNCLAIMED.
//   THE ROAD  0x54956 `cmp eax,-1 / jne 0x5497b` does not jump on -1, so the
//             ALT-held path falls into the SAME msg-3 broadcast (0x5495b,
//             edx=3, ecx=scancode) that the non-ALT path reaches at 0x5494d.
//             Alt+'-' therefore arrives at the windows as a plain scancode.
//   RESOLVER  BatModeWnd '-' 0x1af85 / '=' 0x1afb5, COSMOSWnd '-' 0x275b0 /
//             '=' 0x275e4, research window '-' 0x479e1 / '=' 0x47a1c — all six
//             mutate the ONE global f32 DS+0x9f108 (runtime 0x2e1108) and touch
//             nothing else: HI 10.0 / MULT_UP 1.25 / LO 0.1 / MULT_DOWN 0.8,
//             guard evaluated BEFORE the multiply, in every arm. No arm reads
//             any shift/ALT state operand.
//
// So the vendor scales the pump with ALT HELD; the port's `!KMOD_ALT` guard was
// an invention with no vendor basis (OQ-ALTCHORD leg (f)). These pins hold the
// guard OUT. They are source pins rather than runtime pins because the pump
// scale is already the shared, separately-pinned law helper `pumpScaleStep`
// (tCOSPUMPSCALE-1 / tRESWINKEY-1): what leg (f) changes is WHICH key events
// reach that helper, and the thing that must not rot is the ABSENCE of the
// modifier test.
#include "harness.h"

#include <cstdio>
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

// ui.cpp with every trailing `//` comment stripped, so a pin can never pass on
// comment prose (the tPF-10 / tESC-1 law: anchor on statements only).
std::string codeOnly(const std::string& src) {
    std::string out;
    std::istringstream in(src);  // ONE stream; a temporary per iteration would
                                 // restart the read and never terminate.
    for (std::string line; std::getline(in, line);) {
        const size_t c = line.find("//");
        out += c == std::string::npos ? line : line.substr(0, c);
        out += "\n";
    }
    return out;
}

// The half-open text of an arm: from `anchor` up to the next `} else if (ev.type`
// (the next arm on the outer event chain). Returns "" when the anchor is gone.
std::string armOf(const std::string& src, const std::string& anchor) {
    const size_t head = src.find(anchor);
    if (head == std::string::npos) return "";
    const size_t end = src.find("} else if (ev.type", head + anchor.size());
    return src.substr(head, end == std::string::npos ? std::string::npos
                                                     : end - head);
}

// True when a KMOD_ALT test sits on the same STATEMENT as `needle_at` (the
// condition may wrap lines, so scan from the end of the PRECEDING statement to
// the terminating ';').
bool altGuardOnStatement(const std::string& code, size_t needle_at) {
    const size_t stmt = code.rfind(';', needle_at);  // end of PRECEDING stmt
    const size_t semi = code.find(';', needle_at);
    if (semi == std::string::npos) return false;
    const size_t from = stmt == std::string::npos ? 0 : stmt + 1;
    return code.substr(from, semi - from).find("KMOD_ALT") != std::string::npos;
}
}  // namespace

// 1. THE THREE PUMP ARMS CARRY NO ALT GUARD. Both bools in the research arm and
//    the guard clause of the map/system-view arm must be free of KMOD_ALT.
TEST(altchordf_pump_arms_have_no_alt_guard) {
    const std::string code = codeOnly(slurp("rewrite/src/ui/ui.cpp"));
    CHECK(!code.empty());
    // The research screen's two bools (tRESWINKEY-1 arms).
    const size_t finer = code.find("const bool finer = k == SDLK_MINUS");
    const size_t coarser = code.find("const bool coarser = k == SDLK_EQUALS");
    CHECK(finer != std::string::npos);
    CHECK(coarser != std::string::npos);
    if (finer == std::string::npos || coarser == std::string::npos) return;
    CHECK(!altGuardOnStatement(code, finer));
    CHECK(!altGuardOnStatement(code, coarser));
    // The map / system-view pump arm: its condition must end at the SDLK_EQUALS
    // paren, so no `&& ... KMOD_ALT` may survive inside the condition.
    const size_t arm = code.find(
        "(screen == kScreenMap || screen == kScreenSystemView) &&");
    CHECK(arm != std::string::npos);
    if (arm == std::string::npos) return;
    const size_t brace = code.find('{', arm);
    CHECK(brace != std::string::npos);
    if (brace == std::string::npos) return;
    CHECK(code.substr(arm, brace - arm).find("KMOD_ALT") ==
          std::string::npos);
}

// 2. THE ARMS STILL STEP THE SHARED GLOBAL. Dropping the guard must not have
//    dropped the mutation: both arms call the pinned law helper.
TEST(altchordf_arms_still_step_the_shared_global) {
    const std::string code = codeOnly(slurp("rewrite/src/ui/ui.cpp"));
    // Exactly two stepping sites, same count as before this change
    // (test_pumpscale_tcospumpscale pins the count too).
    size_t n = 0, at = 0;
    while ((at = code.find("pumpScaleStep(pumpScale(), coarser)", at)) !=
           std::string::npos) {
        ++n;
        ++at;
    }
    CHECK(n == 2);
    // The research arm's pump leg is still reachable from its own bools.
    const size_t finer = code.find("const bool finer = k == SDLK_MINUS");
    const size_t step = code.find("pumpScaleStep(pumpScale(), coarser)", finer);
    CHECK(finer != std::string::npos && step != std::string::npos);
    if (finer == std::string::npos || step == std::string::npos) return;
    CHECK(step - finer < 4000);  // same arm, not the other one across the file
}

// 3. THE ALT-LETTER CHAIN KEEPS ITS GUARD. The 13-arm vendor table IS an
//    ALT-gated CLAIMED table (OQ-ALTCHORD, closed): letters must still require
//    ALT, so a mutation that deletes EVERY KMOD_ALT test dies here rather than
//    turning Alt-S/Alt-L/Alt-M/Alt-X into bare keys.
TEST(altchordf_letter_chain_still_requires_alt) {
    const std::string code = codeOnly(slurp("rewrite/src/ui/ui.cpp"));
    const size_t gate = code.find("(ev.key.keysym.mod & KMOD_ALT) &&");
    CHECK(gate != std::string::npos);
    if (gate == std::string::npos) return;
    // The letter chain follows the pump arms in the same event chain, and the
    // pump arms must therefore sit BEFORE it (an Alt+'-' event must not be
    // swallowed by the letter branch: the letter branch derives its letter from
    // SDLK_a..SDLK_z, so '-' could never match a letter, but the ordering still
    // has to keep the pump arm reachable).
    CHECK(gate > code.find("(screen == kScreenMap || screen == kScreenSystemView) &&"));
    const std::string chain = armOf(code, "(ev.type == SDL_KEYDOWN && (ev.key.keysym.mod & KMOD_ALT) &&");
    CHECK(!chain.empty());
    CHECK(chain.find("letter") != std::string::npos);
    // At least the four shipped chords are still reached from that ALT gate.
    for (const char* l : {"'m'", "'x'", "'l'", "'s'"}) {
        CHECK(chain.find(std::string("letter == ") + l) != std::string::npos);
    }
}

// 4. THE TITLE SCREEN IS UNTOUCHED. The title has no pump (the pump global
//    belongs to the campaign's camera/research windows), so its ALT chain must
//    still be ALT-gated and must not have gained a '-'/'=' arm.
TEST(altchordf_title_screen_gains_no_pump_arm) {
    const std::string code = codeOnly(slurp("rewrite/src/ui/title.cpp"));
    CHECK(!code.empty());
    CHECK(code.find("(e.key.keysym.mod & KMOD_ALT)") != std::string::npos);
    CHECK(code.find("pumpScaleStep") == std::string::npos);
    CHECK(code.find("SDLK_MINUS") == std::string::npos);
    CHECK(code.find("SDLK_EQUALS") == std::string::npos);
}
