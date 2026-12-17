// SPDX-License-Identifier: GPL-3.0-or-later
// tSHIPYARD-6 (D44 ship-builder item 9 "the cost/stat readout") — THE DESIGN
// SCREEN'S BUILD-TIME SUFFIX AND THE COST FORMULA BEHIND IT.
//
// Vendor law docs/re/_wip_tSHIPYARD6.md F1..F4, read from the SHIPDESSCREEN
// repaint 0x4eb62..0x4ebe2 and the cost function 0x4a41c:
//   FUN_0004a41c(design): 0x4a424 copies the 4-dword per-HULL cost table at
//     obj1 intra 0x687c to the stack, indexes it by hull class [rec+0xa7]>>24
//     (0x4a436), then adds FUN_0004a3d4 = the sum of gizmo row +0x46 over the
//     OCCUPIED slots (0x4a3f0 stride 7, 0x4a3f5 skips 0xff, 0x4a3ec bound
//     `i < [rec+0x15a]` EXCLUSIVE — the phantom slot at index == cap adds
//     nothing). MEASURED: hull table {70,170,240,410}, ONE distinct value in
//     4141/4141 saves; gizmo +0x46 == the Industry column of gizmos.txt for
//     all 76 loaded rows, zero variation across the same 4141 saves
//     (scripts/tSHIPYARD6_cost.py).
//   FUN_00047010(cost, IND, acc) -> days: IND <= 0 -> 0xffff (no estimate);
//     else (cost-acc-1) idiv IND, +1, clamped to >= 1 (0x47029).
//   THE SUFFIX (0x4ebb6..0x4ebdd): days==1 -> pool[0x1c], else pool[0x1d],
//     sprintf'd through pool[0x87]. The pool is NOT relocated RAM:
//     FUN_000218b4 builds DAT 0x10ba8 by parsing "static.txt" (resource 0xa1f
//     = obj1 0x835cf), one entry per QUOTED RECORD (a record may span lines),
//     cap 200, terminated by the
//     record starting "end". Emulating that loader reproduces the runtime
//     count [0x12e0c] == 191 EXACTLY, and the pointer deltas in a banked save
//     match len(entry)+1 on 190/190 consecutive pairs (records are QUOTED and
//     may span lines — a line-per-record parse disagrees on the 4 multi-line
//     ones) — so
//     pool[0x87] == " (%d Day%s)", pool[0x1c] == "", pool[0x1d] == "s".
//     (This REFUTES tSHIPYARD-5 F5's "the pool indices do not compose": the
//     arena bytes are not stored in the save, so dereferencing the table's
//     pointers in a save reads garbage.)
//   0x4ebaf `cmp eax,0xffff / je 0x4ebe5` guards ONLY the suffix sprintf —
//   0x4ebe5 is the NAME sprintf, the jump TARGET, so the no-estimate case
//   paints the name with an empty suffix (tSHIPYARD-6 F3 correction).
//
// Pins are anchored statements (tSPEC-1 law): each CHECK cites the address.
#include "ui/shipdesign.h"
#include "ui/statuslist.h"
#include "harness.h"

#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace {
namespace au = ascend::ui;
}  // namespace

TEST(designdays_cost_table_tshipyard6) {
    // 0x4a424 table copy + 0x4a436 hull index, measured 4141/4141 saves.
    CHECK(au::kHullBuildCost[0] == 70);    // Small
    CHECK(au::kHullBuildCost[1] == 170);   // Medium
    CHECK(au::kHullBuildCost[2] == 240);   // Large
    CHECK(au::kHullBuildCost[3] == 410);   // Enormous
    // 0x4a43e: total = hull + sum(modules). Empty design -> hull alone.
    CHECK(au::designBuildCost(1, {}) == 170);
    // Mass Barrage Gun 15 + Fourier Missiles 25 (gizmos.txt Industry column,
    // == the loaded gizmo row +0x46, measured 76/76 rows).
    CHECK(au::designBuildCost(0, {15, 25}) == 70 + 40);
    // Out-of-domain hull contributes no base (the vendor's table has 4 rows;
    // the port clamps rather than reading past it).
    CHECK(au::designBuildCost(-1, {15}) == 15);
    CHECK(au::designBuildCost(4, {}) == 0);
}

TEST(designdays_days_law_tshipyard6) {
    // 0x47010 verbatim (statusDays is the already-pinned implementation; the
    // readout calls the SAME function the planet status line uses).
    CHECK(ascend::ui::statusDays(170, 0, 10) == 17);
    // exact division rounds DOWN by one day, not up: (170-170+... ) -> 1
    CHECK(ascend::ui::statusDays(170, 169, 10) == 1);
    CHECK(ascend::ui::statusDays(170, 170, 10) == 1);   // clamped, never 0
    CHECK(ascend::ui::statusDays(170, 999, 10) == 1);   // already paid: 1
    CHECK(ascend::ui::statusDays(170, 0, 0) == -1);     // IND<=0 -> 0xffff
    CHECK(ascend::ui::statusDays(170, 0, -5) == -1);
}

TEST(designdays_suffix_text_tshipyard6) {
    // pool[0x87] " (%d Day%s)" with pool[0x1c] "" / pool[0x1d] "s" chosen by
    // 0x4ebb6 `cmp eax,1`. MEASURED strings, not invented ones.
    CHECK(au::designBuildSuffix(1) == " (1 Day)");
    CHECK(au::designBuildSuffix(2) == " (2 Days)");
    CHECK(au::designBuildSuffix(17) == " (17 Days)");
    // 0x4ebaf: the 0xffff sentinel (statusDays' -1) suppresses the SUFFIX and
    // nothing else — the name line still paints.
    CHECK(au::designBuildSuffix(-1).empty());
}

TEST(designdays_wired_into_the_readout_tshipyard6) {
    // The paint site must actually USE the suffix and the cost, otherwise the
    // two pins above are dead code. Anchored-statement scan of ui.cpp.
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
    // tROSTERREADOUT moved the suffix call INSIDE designReadout() (the pool
    // 0x281e format verbatim), so the paint site's wiring pin is now the
    // whole-line call plus the cost; the suffix's text law stays pinned by
    // designdays_suffix_text_tshipyard6 above.
    CHECK(code.find("designReadout(") != std::string::npos);
    CHECK(code.find("designBuildCost(") != std::string::npos);
    // the module loop must respect the EXCLUSIVE cap (0x4a3ec), i.e. iterate
    // the cap bound and skip empty slots (0x4a3f5) — not the whole 25 array.
    // t631-SHIPINPROG-A2 moved the readout onto the design SLOTS VIEW (the
    // bound record is the kind-1 mid-build record too, so the cap comes from
    // designHullClass(), not from a hard orbiter read).
    CHECK(code.find("kHullCapTable[hc]") != std::string::npos);
    CHECK(code.find("gid == 0xff") != std::string::npos);
}
