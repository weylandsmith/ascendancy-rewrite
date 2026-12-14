// SPDX-License-Identifier: GPL-3.0-or-later
// tROSTERREADOUT (the design-screen readout's race-name PREFIX).
//
// Vendor law docs/re/_wip_tROSTERREADOUT.md F1/F2 + docs/re/_wip_tSHIPYARD6.md
// F5, read from the SHIPDESSCREEN repaint 0x4ebe5..0x4ec30 (verified disasm
// this iteration, ascend_restored.bin):
//   0x4ebf7 mov  dl,[0x7458e]                 ; the player's dip-row index
//   0x4ec00 shl eax,5; sub edx; shl eax,3; sub edx  -> eax = 247*race
//   0x4ec0c mov  dl,[eax*2+0x12e17]           ; byte[0x12e16 + 0x1ee*r + 1]
//                                             ; 0x1ee = diplomacy row stride
//                                             ; (aicode.md 7.3); byte +1 of a
//                                             ; dip row IS its SPECNUM (roster
//                                             ; writer 0x3e6bc, income-law
//                                             ; S-TSYSSCR20/21)
//   0x4ec13 lea eax,[edx*4]; add eax,edx; shl eax,2 -> eax = 20*dl
//   0x4ec1f add  eax,0x74590                  ; stride-20 NAME TABLE
//   0x4ec24 push eax                          ; sprintf arg1
//   0x4ebe5 lea eax,[ebp-0x3e]; push eax      ; arg3 = suffix buffer
//   0x4ebe9 mov eax,[[ebp+0x46]+0xab]; add eax,0x34 ; arg2 = design NAME
//   0x4ec25 push 0x281e                       ; format "%s \"%s\"%s"
//                                             ; (obj1 0x853ce, pushed RAW —
//                                             ; not through pool table 0x21a20)
//   0x4ec2a lea eax,[ebp-0x72]; push eax
//   0x4ec30 call 0x76c79                      ; sprintf
//
// THE TABLE IS THE 21-RACE SPECNUM TABLE (MEASURED, not inferred:
// scripts/tROSTERREADOUT_names.py RC=0 over the banked save corpus):
//   (a) DAT 0x74590 slots 0..20 are byte-CONSTANT across every distinct
//       (race byte, index row, name table) combo;
//   (b) they equal static.txt's quoted race block (lines 302-323, the pool's
//       "// 101-121" block) in file order — Minions..Nimbuloids;
//   (c) every combo's PLAYER slot (byte +1 of dip row [0x7458e]) resolves to a
//       real race name — including the combo whose index is 20, which the
//       earlier 20-entry dump filed as "out of table" (tSHIPYARD-6 F5 counted
//       79/79; the 21st race Nimbuloids makes it all of them).
// The slot-0 witness: modal combo (player race byte 0, row
// [19,2,11,0,9,255,255,0,0,38,...]) resolves slot 0 -> names[19] =
// "Chamachies", and docs/re/selfplay.md records that scenario's roster as
// R0 = Chamachies — so the dip-row byte IS speciesRoster()[0].
//
// The SPELLING is the static.txt one, not the raceNN.dip header one
// ("SNOVEMDOMAS"/"KAMBUCHA"), which is why the pin asserts exact strings.
#include "game/campaign.h"
#include "ui/shipdesign.h"
#include "ui/statuslist.h"
#include "harness.h"

#include <fstream>
#include <sstream>
#include <string>

namespace {
namespace ag = ascend::game;
namespace au = ascend::ui;
}  // namespace

TEST(readoutrace_table_trosterreadout) {
    // DAT 0x74590 slots 0..20 == static.txt lines 302-323 (measured constant
    // across the corpus). Pinned by name AND by slot so a re-ordering of the
    // table cannot pass.
    CHECK(ag::kRaceNames[0] == std::string("Minions"));        // slot 0
    CHECK(ag::kRaceNames[1] == std::string("Snovemdomas"));    // race01 header
                                                                // spells this
                                                                // SNOVEMDOMAS
    CHECK(ag::kRaceNames[2] == std::string("Orfa"));
    CHECK(ag::kRaceNames[3] == std::string("Kambuchka"));      // header:
                                                                // KAMBUCHA
    CHECK(ag::kRaceNames[11] == std::string("Ungooma"));
    CHECK(ag::kRaceNames[19] == std::string("Chamachies"));    // slot-19
                                                                // witness
    CHECK(ag::kRaceNames[20] == std::string("Nimbuloids"));    // the 21st race
}

TEST(readoutrace_format_trosterreadout) {
    // pool 0x281e `%s "%s"%s` verbatim: race, space, QUOTED design name, then
    // the suffix with no extra separator (0x4ebe5..0x4ec30 push order).
    CHECK(au::designReadout("Chamachies", "Small", 3) ==
          "Chamachies \"Small\" (3 Days)");
    CHECK(au::designReadout("Minions", "Escutcheon B", 1) ==
          "Minions \"Escutcheon B\" (1 Day)");
    // 0x4ebaf `cmp eax,0xffff / je 0x4ebe5` jumps INTO the name sprintf, so
    // the no-estimate case keeps the prefix AND the name, losing only the
    // suffix (tSHIPYARD-6 F3).
    CHECK(au::designReadout("Orfa", "Large", -1) == "Orfa \"Large\"");
    // The empty-name case is the vendor's: an empty design name still quotes.
    CHECK(au::designReadout("Orfa", "", 2) == "Orfa \"\" (2 Days)");
}

TEST(readoutrace_wired_into_the_paint_trosterreadout) {
    // The paint site must actually USE the prefix from the roster, or the two
    // pins above are dead code. Anchored-statement scan of ui.cpp (same idiom
    // as designdays_wired_into_the_readout_tshipyard6).
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) +
                    "/rewrite/src/ui/ui.cpp");
    std::stringstream ss;
    ss << f.rdbuf();
    std::string s = ss.str();
    auto strip = [](std::string t) {
        std::string o;
        for (size_t i = 0; i < t.size();) {
            if (i + 1 < t.size() && t[i] == '/' && t[i + 1] == '/') {
                while (i < t.size() && t[i] != '\n') ++i;
                continue;
            }
            if (i + 1 < t.size() && t[i] == '/' && t[i + 1] == '*') {
                i += 2;
                while (i + 1 < t.size() && !(t[i] == '*' && t[i + 1] == '/'))
                    ++i;
                i += 2;
                continue;
            }
            o += t[i++];
        }
        return o;
    };
    const std::string code = strip(s);
    CHECK(code.find("designReadout(") != std::string::npos);
    CHECK(code.find("kRaceNames[pspec]") != std::string::npos);
    // The index must come from the ROSTER's player slot (the dip-row +1 law),
    // not from a hardcoded species.
    CHECK(code.find("camp.speciesRoster()") != std::string::npos);
}
