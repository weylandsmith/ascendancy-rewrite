// SPDX-License-Identifier: GPL-3.0-or-later
// tSYSSCR-12 S6 — THE RESEARCH-TREE NEW-BADGE LAW (rec+0x4b SEEN byte).
// LAW SOURCE: docs/re/research.md S18 (tSYSSCR-11 census, 4478 saves) +
// docs/re/_wip_tSYSSCR12.md F1-F4 (this session's disasm re-verification):
//  1. FRAME LAW (0x483fa..0x48470 VERBATIM): esi=1 default; 0 iff
//     studied && !owned (owned test 0x4841d reads rec+0x4a); 3 iff the SEEN
//     byte bit (0x4843d reads dword[0x7478c] top byte = rec+0x4b — NOT the
//     owned byte; ungated on owned); 2 hover override LAST (word win+0x9db).
//     Steady-state OWNED rows draw k1 dim; k3 warm red-brown = NEW badge
//     (acquired since the research window was last hidden). Census: B is a
//     STRICT SUBSET of A (0 B-only bits in 4478 saves); local race
//     A=11115 vs B=12.
//  2. WRITERS: completion 0x46c4d+0x46c5d sets BOTH bytes; free-tech grant
//     0x46f55..0x46f64 sets BOTH; StealResearch 0x43f2b..0x43f3c writes
//     rec+0x4a ONLY (the census's only B<A exceptions are steal-gate
//     holders). Port mirror: researchPhase completion + freeTechGrantFor +
//     the FreeResearch ability completion set seenTech; the steal loop does
//     NOT.
//  3. CLEAR (the msg-2 HIDE arm 0x47721..0x4776a): and~(1<<race) over all
//     count-word rows for the LOCAL race only, when RESWIN receives msg 2 =
//     the WINDOW-HIDE message (msg 1 = init 0x47679, msg 7 = show/child-
//     create 0x47797 — F1b dispatch re-read; the tSYSSCR-11 "msg 2/3"
//     wording is corrected: msg 3 routes to the 0x47aa1 sub-dispatch).
//     AI rows are NEVER cleared (census: B==A exactly for AI races — the
//     window is never opened for them). EDGE-triggered in the port:
//     completions land while the map screen is up, so a level-triggered
//     "clear while away" would wipe badges before the player returns.
//  4. BOOT: masks all-zero at turn<=1 (872/872 saves, S18 F4(i)) — the
//     port's zero-seed stands.
#include "game/campaign.h"
#include "harness.h"
#include "human_clicks.h"
#include "ui/researchview.h"

#include <fstream>
#include <string>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

// Exported shim from test_campaign.cpp (t202b precedent): seeded campaign
// with the shared table wiring. Declared at GLOBAL scope (external linkage).
namespace ag = ascend::game;
ag::Campaign makeCampaignForDemolish(unsigned seed);

namespace {
namespace au = ascend::ui;

// 1. FRAME LAW TABLE (0x483fa..0x48470 verbatim, 5 inputs). The tSYSSCR-11
//    correction is the (owned=1, seen=0) -> 1 leg: the OLD port mapped
//    owned->3; the vendor maps SEEN->3.
TEST(seenframe_law_tsysscr12) {
    CHECK(au::resNodeFrame(0, false, false, false, false) == 1);  // plain
    CHECK(au::resNodeFrame(0, true, false, false, false) == 0);   // studied-unowned k0
    CHECK(au::resNodeFrame(0, false, true, false, false) == 1);   // OWNED steady-state = k1 (THE S6 FIX)
    CHECK(au::resNodeFrame(0, false, true, true, false) == 3);    // owned+seen = NEW badge k3
    CHECK(au::resNodeFrame(0, false, false, true, false) == 3);   // seen ungated on owned (0x4843d reads ONLY rec+0x4b)
    CHECK(au::resNodeFrame(0, true, true, false, false) == 1);    // studied+owned unseen -> 1: 0x48412/0x4842c — the owned test JUMPS PAST the 0-set (0x4842e), so the 0-leg is studied-AND-NOT-owned only
    CHECK(au::resNodeFrame(0, true, true, true, false) == 3);     // studied+owned+seen -> 3 (0x48430 leg is UNCONDITIONAL)
    // seen-and-studied-but-not-owned cannot OCCUR in the vendor (B subset A
    // census, 0 B-only bits in 4478 saves) — but the CODE chain 0x48430 is
    // unconditional, so the frame law still returns 3:
    CHECK(au::resNodeFrame(0, true, false, true, false) == 3);
    // hover LAST:
    CHECK(au::resNodeFrame(0, false, true, true, true) == 2);
    CHECK(au::resNodeFrame(0, false, true, false, true) == 2);
}

// 2. WRITER LAW: completion sets BOTH; grant sets BOTH; steal sets KNOWN
//    ONLY; clearSeenTechFor clears SEEN for ONE owner and never touches
//    KNOWN (ownedTech untouched).
TEST(seen_writers_tsysscr12) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(77);
    const auto* tree = c.researchTree();
    if (!tree) { CHECK(false); return; }
    // (a) COMPLETION: arm a prereq-free row, advance to completion ->
    // owned AND seen both set (0x46c4d + 0x46c5d pair).
    int row = -1;
    for (int r = 0; r < tree->mainCount(); ++r)
        if (!c.techRowOwnedFor(ag::kPlayer, r)) { row = r; break; }
    if (row < 0) { CHECK(false); return; }
    CHECK(c.techRowSeenFor(ag::kPlayer, row) == false);  // boot: zero mask (S18 F4(i))
    c.setAutoResearch(false);
    c.setQueuedTechFor(ag::kPlayer, row);
    ascend::test::HumanClicks clicks(c);
    clicks.setResearchClicks(false);
    bool done = false;
    for (int t = 0; t < 400 && !c.over(); ++t) {
        c.advance();
        clicks.click();
        if (c.techRowOwnedFor(ag::kPlayer, row)) { done = true; break; }
    }
    CHECK(done);
    if (!done) return;
    CHECK(c.techRowOwnedFor(ag::kPlayer, row));
    CHECK(c.techRowSeenFor(ag::kPlayer, row));  // completion set BOTH bytes
    // (b) CLEAR (msg-2 arm): local race only, SEEN only.
    c.clearSeenTechFor(ag::kPlayer);
    CHECK(c.techRowSeenFor(ag::kPlayer, row) == false);
    CHECK(c.techRowOwnedFor(ag::kPlayer, row));  // KNOWN untouched (0x47756 and~ only)
    // AI rows keep SEEN (census B==A for AI: window never opened for them).
    // Find any AI-owned row (AI research runs every turn):
    int aiOwner = -1, aiRow = -1;
    for (int o = 1; o < c.ownerCount() && aiOwner < 0; ++o)
        for (int r = 0; r < tree->mainCount(); ++r)
            if (c.techRowOwnedFor(o, r)) { aiOwner = o; aiRow = r; break; }
    if (aiOwner >= 0) {
        CHECK(c.techRowSeenFor(aiOwner, aiRow));   // set at their completion, never cleared
        c.clearSeenTechFor(ag::kPlayer);           // clearing the LOCAL race changes nothing for AI
        CHECK(c.techRowSeenFor(aiOwner, aiRow));
    }
}

// 3. GRANT SETS BOTH (0x46f55..0x46f64 read-modify-write pair) and the
//    STEAL loop stays A-ONLY (0x43f3c writes rec+0x4a only — the census's
//    only B<A exceptions). Pin shape mirrors test_freetech_t203.
TEST(seen_grant_both_steal_knownonly_tsysscr12) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(202);
    const int owner = 1;
    for (int k = 0; k < 30; ++k) {
        const int g = c.freeTechGrantFor(owner);
        if (g < 0) break;
        CHECK(c.techRowOwnedFor(owner, g));
        CHECK(c.techRowSeenFor(owner, g));  // the grant writes BOTH bytes
    }
    // STEAL: run until some row is owned that the owner neither researched
    // nor was granted is not separable here by construction; the STEAL
    // WRITER law is pinned at the frame level instead: a stolen row is
    // owned-but-UNSEEN -> frame 1 (k1 dim), the census B<A signature.
    // (The steal loop campaign.cpp:2310 sets ownedTech ONLY — no seenTech
    // write; grep-pinned below in the wiring test.)
}

// 4. WIRING (source-text; tPF-7 M4 lesson — statement-anchored):
//    (a) researchNodes propagates seen from the campaign;
//    (b) ui.cpp passes nd.seen into resNodeFrame (NOT owned twice);
//    (c) the ui loop clears SEEN on the research->away EDGE (resWasOpen),
//        never as a level;
//    (d) the steal loop does NOT write seenTech.
TEST(seen_wiring_tsysscr12) {
    const std::string R = ASCENDANCY_SOURCE_DIR;
    auto slurp = [&](const char* rel) {
        std::ifstream f(R + rel);
        return std::string((std::istreambuf_iterator<char>(f)),
                           std::istreambuf_iterator<char>());
    };
    const std::string rv = slurp("/rewrite/src/ui/researchview.cpp");
    CHECK(rv.find("nd.seen = camp.techRowSeenFor(owner, r);") !=
          std::string::npos);
    const std::string ui = slurp("/rewrite/src/ui/ui.cpp");
    CHECK(ui.find("nd.seen, nd.row == resSel);") != std::string::npos);
    // the frame call must NOT pass owned in the seen slot:
    CHECK(ui.find("nd.state == TechNodeState::Owned,\n                            nd.seen") !=
          std::string::npos);
    CHECK(ui.find("camp.clearSeenTechFor(ag::kPlayer);") != std::string::npos);
    // EDGE-triggered: the clear sits behind resWasOpen, not the bare level.
    const size_t clr = ui.find("camp.clearSeenTechFor(ag::kPlayer);");
    CHECK(clr != std::string::npos);
    if (clr != std::string::npos) {
        const size_t guard = ui.rfind("if (resWasOpen)", clr);
        CHECK(guard != std::string::npos);
        CHECK(guard != std::string::npos && clr - guard < 200);
    }
    const std::string cp = slurp("/rewrite/src/game/campaign.cpp");
    // TWO seenTech sites: the research completion (0x46c5d) and the free-tech
    // grant (0x46f64). tABILEVENT CORRECTION (docs/re/_wip_tABILEVENT.md W1):
    // this pin used to count THREE, crediting the FreeResearch ability body
    // 0x4414e with a seen-byte write. The full body re-read shows 0x4414e is
    // eight instructions writing EXACTLY ONE WORD (0x44182 progress := cost) —
    // its completion (owned 0x46c4d + seen 0x46c5d + target clear 0x46c67)
    // happens on the NEXT research tick like any other, so the ability is NOT
    // an independent B-writer. The steal loop 0x43f3c stays A-ONLY.
    size_t n = 0, p = 0;
    while ((p = cp.find("seenTech[", p)) != std::string::npos) { ++n; ++p; }
    CHECK(n == 2);  // completion 0x46c5d + grant 0x46f64, nothing else
    CHECK(cp.find("ownedTech[o][t] = true;\n                        ++n;") !=
          std::string::npos);  // steal loop: ownedTech only, ++n (no seenTech line between)
}

}  // namespace
