// SPDX-License-Identifier: GPL-3.0-or-later
// tSYSSCR-10 SYSTEM-VIEW HEADER OWNER EMBLEM pins (S2 CLOSED BY
// MEASUREMENT). LAW (docs/re/_wip_tSYSSCR10.md F1-F7):
//   CODE: window proc fn 0x16420 msg-0x1c01 tail 0x165b8..0x16672
//   (capstone + hexdump, work/ascend_restored.bin): owner loop accepts the
//   race idx iff star owner-mask byte[star+0x14] == (1<<idx) (sole owner) or
//   (race-rec ptr == star AND mask&(1<<idx)); no owner -> NO EMBLEM
//   (0x1663a je 0x16677) AND the name ink stays 0xf3 WHITE (0x165b8 default,
//   0x16669 override only when an owner was found).
//   EMBLEM: call 0x53dd8(rect{474,7,632,37}, X=0x8d, race, Y=3) ->
//   raceflag.shp (lib slot word[0x6fd84], SAME lib+table as the t9J row
//   flags) rec T17[race] (byte[0x12e17+494*race]) through the team ramp
//   TABLE[0x10..0x13] = (c-3,c-2,c-1,c), c = 0x13+4*T18[race]; race 0
//   (T18=0, t9M census 622/622) -> IDENTITY on the glyph indices 16..19.
//   DEST = rect origin + (X,Y) = (474+141, 7+3) = (615,10) SCREEN
//   (0x5d02b/0x5d034; flag-record bbox L=T=0).
//   WITNESS: dbg-tSYSSCR9gA-a1 79_crell_after.png — raceflag rec19 identity
//   fits (615,10) 375/375 non-transparent px EXACT, glyph bbox x615..629
//   y10..34 == 15x25 EXACT, sweep max (next best 0.560 at +-1 px); save
//   60.sav Crell owner-mask 0x1 = sole race 0 -> rec T17[0]=19.
#include "game/campaign.h"
#include "ui/sysview.h"

#include <cstdio>
#include <string>

#include "harness.h"

namespace {
namespace au = ascend::ui;
#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

// Law constants: dest = rect(474,7) + (X 0x8d=141, Y 3) = (615,10).
TEST(sysheader_emblem_law_tsysscr10) {
    CHECK(au::kSysHeaderEmblemX == 615);
    CHECK(au::kSysHeaderEmblemY == 10);
}

// Record selection = T17[owner] (the SAME table as the row flags, t9J);
// no owner -> -1 (0x1663a: NO EMBLEM without an owner); non-human T17 slots
// (255/254/205) -> -1 (never invent, same rule as the row flag).
TEST(sysheader_emblem_rec_tsysscr10) {
    CHECK(au::sysHeaderEmblemRec(0) == 19);  // T17[0] = 19 (witness rec)
    CHECK(au::sysHeaderEmblemRec(1) == 2);
    CHECK(au::sysHeaderEmblemRec(2) == 11);
    CHECK(au::sysHeaderEmblemRec(-1) == -1);  // unowned star: NO EMBLEM
    CHECK(au::sysHeaderEmblemRec(5) == -1);   // T17 slot 255 non-human
    CHECK(au::sysHeaderEmblemRec(11) == -1);  // T17 slot 254
    CHECK(au::sysHeaderEmblemRec(16) == -1);  // T17 slot 205
    CHECK(au::sysHeaderEmblemRec(21) == -1);
}

// Name ink law: unowned -> 0xf3 WHITE (0x165b8 default; the pre-t10 port
// drew green ALWAYS — wrong for unowned stars); owned -> 0x13 pal19 green
// (race-0 census value; the t9M CLOSED-INELIGIBLE ramp keeps the port at
// the census default, baking the per-race vector is REFUTED).
TEST(sysheader_name_ink_tsysscr10) {
    CHECK(au::sysHeaderNameInk(-1) == 0xf3);
    CHECK(au::sysHeaderNameInk(0) == 0x13);
    CHECK(au::sysHeaderNameInk(3) == 0x13);
}

// Wiring pin (statement-anchored, tPF-10 law): ui.cpp draws the emblem via
// sysHeaderEmblemRec at the law constants and names the name via
// sysHeaderNameInk — neither constant may re-enter the draw path directly.
TEST(sysheader_paint_wiring_tsysscr10) {
    std::string ui;
    {
        FILE* f = std::fopen((kRepo + "/rewrite/src/ui/ui.cpp").c_str(), "rb");
        if (!f) { CHECK(!"ui.cpp unreadable"); return; }
        char buf[8192];
        size_t n;
        while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) ui.append(buf, n);
        std::fclose(f);
    }
    CHECK(ui.find("erec = sysHeaderEmblemRec(owner)") != std::string::npos);
    CHECK(ui.find("blitShape(ren, raceflagLib, erec, kSysHeaderEmblemX,") !=
          std::string::npos);
    CHECK(ui.find("nink = sysHeaderNameInk(owner)") != std::string::npos);
    CHECK(ui.find("txt.draw(ren, 515, 10, s.name, false, nameCol)") !=
          std::string::npos);
    // the law constants must NOT be hard-coded into the draw call
    CHECK(ui.find("blitShape(ren, raceflagLib, 19") == std::string::npos);
}

}  // namespace
