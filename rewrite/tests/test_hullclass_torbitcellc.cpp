// SPDX-License-Identifier: GPL-3.0-or-later
// tORBIT-CELL-C PIN — THE HULL CLASS BYTE [ship+0xaa] IS AN OWNER-DEPENDENT
// CREATION VALUE: AI-OWNED RECORDS ARE CLASS 1 ("Medium"), NEVER 0.
// LAW (docs/re/_wip_tORBITCELLC.md C1..C5; scripts/tORBITCELLC_hullclass.py,
// 667 saves / 21626 live ship records / 3 rosters (19,2,11,0,9) x627,
// (19,9,10,13,11) x20, (20,4,18,0,9) x20):
//   C1 THE FIELD IS THE CLASS FOR EVERY OWNER: +0xaa == byte3(u32[rec+0xa7])
//      0 mismatches and cap[rec+0x15a] == u16[0x6844 + 2*class] 0 mismatches
//      over all 21626 records; cap table live == (5,10,15,25) in 667/667.
//      Writer 0x49534 0x4953a `mov BYTE[eax+0xaa],dl` + 0x49540 `cmp dl,4 /
//      jl` (assert 0x2577) -> domain 0..3. Reader 0x3c94e/0x3c968 asserts <4
//      and draws BYTE[+0xaa] as the smship record (tSYS2-SHIPART owner lib).
//   C2 CLASS 0 NEVER OCCURS: 0 of 21626 records (any owner, any kind).
//   C3 AI SHIPS ARE CLASS 1 IN 9811/9811 RECORDS (owners 1..4, species
//      2/9/10/11/13/20, kinds 1/4/5), corroborated INDEPENDENTLY by the hull
//      NAME field rec+0x34 == "Medium" (the 0x49534 copy from
//      DAT_00078484 + class*0x14, which 0x4956f skips ONLY for the player's
//      own designs). Human records span {1,2,3} (5643/627/5445). Human owner
//      is MEASURED, not assumed: BYTE ds:0x7458e == 0 in 667/667 and the
//      writer compares it against [rec+0x54]>>16 (the owner hi-16) at 0x4957b.
//   C4 CAUSE (static): the production builder 0x40358 (sole caller 0x3f86d)
//      derives the class by counting which of BYTE3[ds:0x747d6/0x74d1c/
//      0x750a0] carry bit BYTE[type+0] (0x40388..0x403c3), refuses 0 (0x403cb)
//      and >=4 (0x403e4), and passes the count to 0x49534. Measured triples:
//      (15,3,1) x627 (t0=3,t1=2,t2=1,t3=1) and (31,0,0)/(7,0,0) which map
//      EVERY type to class 1 — and those two banks hold ONLY class-1 records.
//      The AI builds the cheapest tier; the human chooses.
// THE PORT DEFECT THIS CLOSES: both record-creation sites left hullClass at
// the struct default 3 for EVERY owner, so AI ships painted the Enormous
// record where the vendor paints Medium (0/9811 agreement on the AI side).
#include "game/campaign.h"
#include "ui/shipdesign.h"
#include "harness.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace ag = ascend::game;
namespace au = ascend::ui;
namespace fs = std::filesystem;

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif
static const fs::path kRepo = ASCENDANCY_SOURCE_DIR;

// Exported shim from test_campaign.cpp (t291 pattern).
ascend::game::Campaign makeCampaignSized(unsigned seed, int aiCount, int starCount);

// P1 THE MEASURED CONSTANTS. Class 1 is the AI class; class 0 is unwitnessed
// (0 of 21626 records) and the cap table's measured value for class 1 is 10
// (u16[0x6844+2*1] == 10 in 667/667 saves) — pin both so a future "default 0"
// or a table edit has to argue with this file.
TEST(hullclass_ai_class_is_medium_torbitcellc) {
    CHECK(ag::ShipInTransit::kVendorAiHullClass == 1);
    CHECK(std::string(ag::kHullClassNames[ag::ShipInTransit::kVendorAiHullClass]) ==
          "Medium");
    CHECK(au::kHullCapTable[ag::ShipInTransit::kVendorAiHullClass] == 10);
    // The human default stays the tSYSSCR-9k witness class 3 ('Escutcheon B'
    // rec3) — the AI law does NOT move it.
    ag::ShipInTransit humanDefault;
    CHECK(humanDefault.hullClass == 3);
    CHECK(humanDefault.designName == "Enormous");
}

// P2 BEHAVIOURAL: every AI-owned record the campaign CREATES carries class 1
// and the matching class name; the human's keep 3. Both creation sites are
// exercised: the aggregate launch (expansionPhase -> fleet_) is the only one
// the AI reaches in the port (the AI scorer loops ids 0..21 and
// aiOrbitalBuildPick returns orbital structures only, so an AI planet never
// queues item 23 and the build-completion tail never runs for an AI owner).
TEST(hullclass_created_ai_records_are_class1_torbitcellc) {
    REQUIRE_DATA();
    auto c = makeCampaignSized(2, 6, 50);
    int aiRecords = 0, humanRecords = 0;
    for (int t = 0; t < 400 && !c.over(); ++t) {
        c.advance();
        for (const auto& sh : c.fleet()) {
            if (sh.owner == ag::kPlayer) {
                ++humanRecords;
                CHECK(sh.hullClass == 3);
                CHECK(sh.designName == "Enormous");
            } else {
                ++aiRecords;
                CHECK(sh.hullClass == ag::ShipInTransit::kVendorAiHullClass);
                CHECK(sh.designName == "Medium");
            }
        }
        for (const auto& sh : c.orbiters()) {
            if (sh.owner == ag::kPlayer) {
                ++humanRecords;
                CHECK(sh.hullClass == 3);
            } else {
                ++aiRecords;
                CHECK(sh.hullClass == ag::ShipInTransit::kVendorAiHullClass);
                CHECK(sh.designName == "Medium");
            }
        }
    }
    // The launch path must actually run, or this pin proves nothing
    // (tAI-LAUNCH's channel has to fire first; seed 2 is that seed).
    CHECK(aiRecords > 0);
}

// P3 SOURCE PINS (tSPEC-1 idiom: anchor the statement, skip comment lines).
// Catches a textual mutation that drops the AI leg at either creation site.
TEST(hullclass_creation_source_torbitcellc) {
    const fs::path p = kRepo / "rewrite/src/game/campaign.cpp";
    std::ifstream f(p);
    CHECK(f.is_open());
    if (!f.is_open()) return;
    std::stringstream ss;
    ss << f.rdbuf();
    const std::string src = ss.str();
    auto codeCount = [&](const std::string& lit) {
        int n = 0;
        size_t pos = 0;
        while ((pos = src.find(lit, pos)) != std::string::npos) {
            const size_t ls = src.rfind('\n', pos);
            const std::string line = src.substr(ls + 1, pos - ls - 1);
            if (line.find("//") == std::string::npos) ++n;
            pos += lit.size();
        }
        return n;
    };
    // BOTH creation sites assign the measured AI class (build-completion tail
    // + expansionPhase launch), and the class-name copy runs at all THREE
    // human/AI creation sites since t631-SHIPINPROG-A2 (AI tail + expansion
    // launch + the human completion hand-off, where the born record takes the
    // pending design's class name exactly as redesign 0x49838 re-copies it).
    CHECK(codeCount("ShipInTransit::kVendorAiHullClass") == 2);
    CHECK(codeCount("kHullClassNames[sh.hullClass]") == 3);
}
