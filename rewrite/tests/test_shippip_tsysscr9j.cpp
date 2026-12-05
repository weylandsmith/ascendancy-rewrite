// SPDX-License-Identifier: GPL-3.0-or-later
// tSYSSCR-9j SHIP-COLUMN PIP + OWNER-FLAG pins (S3b residue R3 CLOSED).
// LAW: docs/re/_wip_tSYSSCR9j.md F2/F5/F8/F10b/F11/F12/F13; bytes
// (work/ascend_restored.bin, capstone byte-trace this iteration):
//   PIP LOOP 0x14fba: 0x53e58(surface, shipicon lib [0x6fd8a], X=edi,
//     REC=ebx=0, Y=0x11 pushed) — 'rec 0x11' WAS THE Y ARGUMENT (F12:
//     callee prologue 3 push + sub esp,4 -> arg1=[E+4]=Y, X=ecx, REC=saved
//     ebx; the F20(5) 'lib-internal rec 0x11' reading was an arg-slot
//     misread). add edi,5 AFTER the ecx=edi read (0x14fd5) -> pitch 5 from
//     edi0=0x12 (0x14fe8). COUNT = 0x4a96c(rec): clamp((turn[ds:0x12e10] -
//     [rec+0x52]) idiv 100, 0, 10); loop bound 0x14ff8 + cap 0x14fdd.
//   RAMP 0x53e58: race read = [esp+0x16] sar 16 = HIGH HALF OF ARG1 = a
//     CONSTANT at both call sites (0x11 pip / 4 flag) -> c = byte[0x12e18]
//     = 0 -> template buf[16..19] = {16,17,18,19} IDENTITY (F5); the
//     template deref at [0x7d37e] is 256/256 identity in the banked save
//     (F10b) -> pip/flag paints are RAW (witness: flag 13->19 f2->242
//     observed UNTRANSLATED).
//   OWNER FLAG 0x53dd8: pushes (race, 4) -> Y=4, X=2, REC = ebx =
//     byte[0x12e17+494*race] = T17[race] (SAME table as the team-block
//     selector; race 0 -> rec 19).
// WITNESS (dbg-tSYSSCR9gA-a1/79_crell_after.png): raceflag rec19 fits
// 375/375 = 1.000 at (477,147)/(477,231)/(477,315) = (477, 147+84*row) —
// flags on EVERY row incl. planet rows (planet arm 0x14c97 same helper);
// shipicon rec0 (8x7, indices {16,17,19}) fits 0.824 at (492,328) row 2
// ONLY (all other rows 0.000 = ship-row-only gate 0x14fa9), pitch slot
// x=497 fits 0.000 -> COUNT 1, matching clamp((1086-970)/100)=1 from the
// run save (rec33 [rec+0x52]=970, turn 1086). Name text first column x494
// (flag occupies 477..491); paint order art->flag->name->pips.
#include "ui/sysview.h"

#include <cstdio>
#include <cstdint>

#include "formats/shp.h"
#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

// The count law 0x4a96c: clamp((turn - birth)/100, 0, 10). Witness point
// (1086-970)/100 = 1; clamp edges 0/99 -> 0, 1000 -> 10, negative -> 0.
TEST(pip_count_law_tsysscr9j) {
    CHECK(au::sysShipPipCount(1086, 970) == 1);   // the witnessed rec33
    CHECK(au::sysShipPipCount(99, 0) == 0);       // age < 100 -> no pip
    CHECK(au::sysShipPipCount(100, 0) == 1);      // first pip at age 100
    CHECK(au::sysShipPipCount(1000, 0) == 10);    // cap
    CHECK(au::sysShipPipCount(5000, 0) == 10);    // cap holds
    CHECK(au::sysShipPipCount(50, 100) == 0);     // negative age -> 0
}

// Anchor constants (F11 witness fits; pitch 0x14fd5; cap 0x4a96c/0x14fdd).
TEST(pip_anchor_constants_tsysscr9j) {
    CHECK(au::kSysShipFlagX == 477);   // flag fit 1.000 rows 0/1/2
    CHECK(au::kSysShipPipX0 == 492);   // pip0 fit 0.824 row 2, slot 497 = 0
    CHECK(au::kSysShipPipPitch == 5);  // 0x14fd5 add edi,5 AFTER the read
    CHECK(au::kSysShipPipCap == 10);   // 0x4a96c clamp 10
}

// The pip glyph IS shipicon.shp rec 0: 8x7 content, indices {16,17,19}
// ONLY (the green ramp band — the same family the t9I F4(b) witness strip
// measured; identity template F5/F10b means RAW paint is correct).
TEST(pip_glyph_shipicon_rec0_tsysscr9j) {
    REQUIRE_DATA();  // tPUSH4: loads extracted/ascend01/data/shipicon.shp
    ascend::formats::ShapeLibrary lib;
    std::string err;
    if (!lib.load(kRepo + "/extracted/ascend01/data/shipicon.shp", &err)) {
        CHECK(!"shipicon.shp failed to load");
        return;
    }
    CHECK(lib.count() == 12);  // the '0x11 not in 12 recs' seam is DEAD:
                               // 0x11 was the Y arg (F12), rec 0 exists.
    std::vector<uint8_t> a, b;
    CHECK(lib.decode(0, a));
    CHECK(lib.decode(0, b));
    const auto& r = lib.record(0);
    CHECK(r.width == 8);
    CHECK(r.height == 7);
    // decode writes 0 for transparent (skip-run) pixels; the opaque index
    // census is over NON-ZERO pixels only (the blitShapeIndexed a/b trick
    // is for stream-nondeterminism, not needed here).
    bool saw16 = false, saw17 = false, saw19 = false, other = false;
    for (size_t k = 0; k < a.size(); k++) {
        if (a[k] == 0) continue;  // transparent
        if (a[k] == 16) saw16 = true;
        else if (a[k] == 17) saw17 = true;
        else if (a[k] == 19) saw19 = true;
        else other = true;
    }
    CHECK(saw16 && saw17 && saw19);
    CHECK(!other);  // indices {16,17,19} ONLY — the witness-family match
}

// The flag record is T17[race] in raceflag.shp (0x53dd8 ebx = byte
// [0x12e17+494*race]); race 0 -> rec 19, and rec 19 is the flag the witness
// fit 1.000 at (477, 147+84*row). Non-human T17 slots (255/254/205) are out
// of the 21-record lib domain -> the ui guard draws nothing.
TEST(flag_rec_t17_raceflag_domain_tsysscr9j) {
    REQUIRE_DATA();  // tPUSH4: loads extracted/ascend01/data/raceflag.shp
    ascend::formats::ShapeLibrary lib;
    std::string err;
    if (!lib.load(kRepo + "/extracted/ascend01/data/raceflag.shp", &err)) {
        CHECK(!"raceflag.shp failed to load");
        return;
    }
    CHECK(lib.count() == 21);
    CHECK(au::sysShipT17(0) == 19);  // the witnessed flag record
    CHECK(au::sysShipT17(0) < int(lib.count()));
    CHECK(au::sysShipT17(5) == 255);  // non-human slot: >= count, ui skips
    CHECK(au::sysShipT17(21) == -1);  // out of table domain
}

// WIRING (statement-anchored, tESC-1 law): the ship row draws the flag at
// (kSysShipFlagX, 147+84*row) AFTER the team-block blit, the pip loop runs
// kSysShipPipX0 + kSysShipPipPitch*i, and the name text moved 477 -> 494
// (F13 first-text-column measurement). Deleting any leg must break this pin.
TEST(pip_flag_paint_wiring_tsysscr9j) {
    std::string ui;
    {
        FILE* f = std::fopen((kRepo + "/rewrite/src/ui/ui.cpp").c_str(), "rb");
        if (!f) { CHECK(!"ui.cpp unreadable"); return; }
        char buf[8192];
        size_t n;
        while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) ui.append(buf, n);
        std::fclose(f);
    }
    CHECK(ui.find("blitShape(ren, raceflagLib, frec,") != std::string::npos);
    CHECK(ui.find("kSysShipFlagX,") != std::string::npos);
    CHECK(ui.find("sysShipPipCount(") != std::string::npos);
    CHECK(ui.find("blitShape(ren, shipiconLib, 0,") != std::string::npos);
    CHECK(ui.find("kSysShipPipX0 +") != std::string::npos);
    CHECK(ui.find("kSysShipPipPitch * pi,") != std::string::npos);
    CHECK(ui.find("txt.draw(ren, 494, 147 + kSysRowPitch * row,") !=
          std::string::npos);  // F13 name-x correction
    CHECK(ui.find("txt.draw(ren, 477, 147 + kSysRowPitch * row,") ==
          std::string::npos);  // the old band-start x is GONE
    // The count input is the vendor [rec+0x52] analogue: birthTurn flows
    // ShipInTransit -> SysRow -> sysShipPipCount(camp.turn(), sr.shipBirth).
    CHECK(ui.find("camp.turn(), sr.shipBirth") != std::string::npos);
}

}  // namespace
