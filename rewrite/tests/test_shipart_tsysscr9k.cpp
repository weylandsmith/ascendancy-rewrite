// SPDX-License-Identifier: GPL-3.0-or-later
// tSYSSCR-9k SHIP-ROW ART RECIDX = HULL CLASS pins (S3b residue R2 CLOSED).
// LAW (docs/re/_wip_tSYSSCR9k.md F4-F7):
//   CODE: ship-row arm 0x14d7a `mov ebx,[rec+0xa7]` + 0x14d84 `sar ebx,0x18`
//   -> the 0x2fed0 centering recidx ARG: byte3 of [rec+0xa7] IS THE ART
//   RECORD INDEX (capstone work/ascend_restored.bin, this iteration).
//   MEANING: byte3 == HULL SIZE CLASS — cap[rec+0x15a] ==
//   u16_live(0x6842 + 2*hull) holds 780/780 kind-4 rows across 5 banked save
//   dirs (scripts/tSYSSCR9k_crossval.py; t184 law re-verified), and AI-ship
//   names at rec+0x34 == hull-name table DAT_00078484 + hull*0x14
//   ('Small','Medium','Large','Enormous', zeros at hull 4+) hold 360/360
//   non-player rows. Cap table live [5,10,15,25] = exactly 4 classes.
//   DOMAIN: every smship*.shp lib holds EXACTLY 4 records with monotonically
//   growing dims (smship19 rec1 96x42 / rec2 116x59 / rec3 145x65 — rec3 =
//   the t9H witness blob at (471,320)) — art domain == hull domain == 0..3.
//   WITNESS: rec33 'Escutcheon B' byte3=3 -> smship19 rec 3 (t9G/t9H).
//   The t9G 'design [+0x10]=12' label was a FIELD MISREAD: +0x10 = HULL
//   POINTS (t184 recalc law [ship+0x10] := hull base [+0x14]).
#include "game/campaign.h"
#include "ui/sysview.h"

#include <cstdio>
#include <cstdint>
#include <string>

#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace ag = ascend::game;
namespace au = ascend::ui;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

// art recidx = hull class, domain 0..3 (4-record libs, 4-entry cap table
// [5,10,15,25]); out-of-domain -> -1 (never invent).
TEST(shipart_hullclass_law_tsysscr9k) {
    CHECK(au::sysShipArtRec(0) == 0);
    CHECK(au::sysShipArtRec(1) == 1);
    CHECK(au::sysShipArtRec(2) == 2);
    CHECK(au::sysShipArtRec(3) == 3);
    CHECK(au::sysShipArtRec(-1) == -1);
    CHECK(au::sysShipArtRec(4) == -1);
    CHECK(au::sysShipArtRec(255) == -1);
    // the witnessed hull class (rec33 byte3 = 3) stays the default constant
    CHECK(au::kSysShipArtRecIdx == 3);
}

// ShipInTransit carries the hull class paint-side (vendor [rec+0xa7] byte3
// analogue, same standing as birthTurn); default = the witness ship's class
// 3 so a default-built fleet paints EXACTLY what the t9H witness asserted
// (smship19 rec 3 at the law dest); hull 1 = 'Medium' (corpus majority).
TEST(shipart_witness_datum_tsysscr9k) {
    ag::ShipInTransit sh;
    CHECK(sh.hullClass == au::kSysShipArtRecIdx);
    CHECK(au::sysShipArtRec(sh.hullClass) == 3);
    ag::ShipInTransit medium;
    medium.hullClass = 1;
    CHECK(au::sysShipArtRec(medium.hullClass) == 1);
    ag::ShipInTransit bad;
    bad.hullClass = 7;  // out of the 4-class domain -> refuse, never invent
    CHECK(au::sysShipArtRec(bad.hullClass) == -1);
}

// WIRING (statement-anchored, tESC-1 law): ui.cpp draws via
// sysShipArtRec(sr.shipHull) (NOT the constant), and sysview.cpp threads
// ShipInTransit.hullClass -> SysRow.shipHull. Deleting either leg breaks it.
TEST(shipart_paint_wiring_tsysscr9k) {
    std::string ui;
    {
        FILE* f = std::fopen((kRepo + "/rewrite/src/ui/ui.cpp").c_str(), "rb");
        if (!f) { CHECK(!"ui.cpp unreadable"); return; }
        char buf[8192];
        size_t n;
        while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) ui.append(buf, n);
        std::fclose(f);
    }
    CHECK(ui.find("arec = sysShipArtRec(sr.shipHull)") != std::string::npos);
    CHECK(ui.find("arec, d.x,") != std::string::npos);
    std::string sv;
    {
        FILE* f =
            std::fopen((kRepo + "/rewrite/src/ui/sysview.cpp").c_str(), "rb");
        if (!f) { CHECK(!"sysview.cpp unreadable"); return; }
        char buf[8192];
        size_t n;
        while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) sv.append(buf, n);
        std::fclose(f);
    }
    CHECK(sv.find("sh.hullClass") != std::string::npos);
    // the constant must NOT re-enter the draw path (it is the DEFAULT, not
    // the draw argument)
    CHECK(ui.find("blitShapeIndexed(ren, smshipLibs[owner],\n"
                  "                                                     kSysShipArtRecIdx")
              == std::string::npos);
}

}  // namespace
