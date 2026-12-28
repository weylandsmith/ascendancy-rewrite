// SPDX-License-Identifier: GPL-3.0-or-later
// tSYSSCR-8 SYSTEM-VIEW LIST-ROW PLANET SPHERE pins (S3 closure port). Law
// ui/sysview.h + docs/re/_wip_tSYSSCR8.md F7..F13 (BPLM run
// dbg-tSYSSCR8-a4-20261202-113706 rc=0 + t338 capture witness):
//   - RECORD LAW: planets.shp record 5*terrain+size (0x14c28..0x14c3f in
//     list-row painter fn 0x14bc0; fire ve#1 stack table 0x3d79bc rec 0xb,
//     base 0x3df6fe == table + FILE offset 0x7d42 of rec 11 EXACTLY).
//   - UNSCALED BLIT: the fire EIP is the unscaled blitter 0x5caac family
//     called 0x14c70; the 0x2cdcc 1/3-scale site NEVER fired (t3
//     "100px*0.38" numerology DEAD).
//   - DEST LAW: row rect {525,166+84i,562,203+84i} (fire stack
//     esp+0x74..0x80 = {203,562,166,525} == the t338 blob bbox); content
//     top-left = rect origin + sysRowCenterOff(dim), off = trunc-toward-
//     zero half of (37 - dim) (vendor 0x2ff3f form (dd-(dd>>31))>>1).
//   - WITNESS (offline vs t338 capture, palette bit-replication): rec11
//     (terr2 size1, 38x38) at (525,166) 0/1175 opaque-px mismatch; rec31
//     (terr6 size1) at (525,334) 0/1119.
//   - SIZE VARIATION = RECORD BBOX (24/38/52/70-72/95-96; +-1 per-record
//     deviations real — port reads the record's own w/h).
#include "ui/sysview.h"
#include "ui/statuslist.h"

#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "formats/shp.h"
#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

std::string readFile(const std::string& p) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return {};
    std::string s((std::istreambuf_iterator<char>(f)),
                  std::istreambuf_iterator<char>());
    return s;
}

TEST(rowplanet_centeroff_law_tsysscr8) {
    // Vendor arith halve (0x2ff3f..0x2ff54): off = (dd-(dd>>31))>>1 with
    // dd = 37 - dim. Measured values (F10/F13).
    CHECK(au::sysRowCenterOff(24) == 6);
    CHECK(au::sysRowCenterOff(38) == 0);
    CHECK(au::sysRowCenterOff(52) == -7);
    CHECK(au::sysRowCenterOff(72) == -17);
    CHECK(au::sysRowCenterOff(96) == -29);
    CHECK(au::sysRowCenterOff(71) == -17);  // odd deviant (rec3 71px)
    CHECK(au::sysRowCenterOff(95) == -29);  // rec4 95px
    CHECK(au::kSysRowRectX0 == 525);
    CHECK(au::kSysRowRectY0 == 166);
    CHECK(au::kSysRowPitch == 84);
    CHECK(au::kSysRowRectExtent == 37);
}

TEST(rowplanet_record_geometry_tsysscr8) {
    REQUIRE_DATA();
    ascend::formats::ShapeLibrary pl;
    std::string err;
    if (!pl.load(kRepo + "/extracted/ascend01/data/planets.shp", &err)) {
        std::printf("SKIP-FAIL planets.shp load: %s\n", err.c_str());
        CHECK(false);
        return;
    }
    CHECK(pl.count() == 55);  // 11 terrain x 5 size classes
    // FIRE RECORD (ve#1: table 0x3d79bc + file offset 0x7d42 == rec 11):
    // bbox (-19,-19,18,18) -> 38x38, and the BPLM-captured source row
    // (fire esi row = content row 11 cols 17..28 at surface x542..553) is
    // BYTE-EXACT in the decoded grid.
    const auto& r11 = pl.record(11);
    CHECK(int(r11.width) == 38);
    CHECK(int(r11.height) == 38);
    CHECK(r11.left == -19);
    CHECK(r11.top == -19);
    std::vector<uint8_t> px;
    CHECK(pl.decode(11, px));
    CHECK(px.size() == size_t(38) * 38);
    // The fire-captured run (ve#1 esi dump, surface x542..553 == content
    // cols 17..28 of row 11; docs/re/_wip_tSYSSCR8.md F10):
    static const int kFire[] = {183, 141, 34, 35, 75,  166, 171, 166,
                                184, 171, 8,  181};
    for (size_t i = 0; i < sizeof(kFire) / sizeof(kFire[0]); i++)
        CHECK(int(px[11 * 38 + 17 + i]) == kFire[i]);
    // Size-class bbox law: class c = k%5 nominal 24/38/52/72/96 with
    // per-record deviations MEASURED over the file (W sets {24,25},{38,39},
    // {52,53},{70,71,72},{95,96}; H sets {24},{38},{52,54},{70,71,72},
    // {94,95,96}) — the port MUST use the record's own dims (F13).
    static const int kNominal[5] = {24, 38, 52, 72, 96};
    for (int k = 0; k < 55; k++) {
        const auto& r = pl.record(k);
        CHECK(int(r.width) >= kNominal[k % 5] - 2 &&
              int(r.width) <= kNominal[k % 5] + 1);
        CHECK(int(r.height) >= kNominal[k % 5] - 2 &&
              int(r.height) <= kNominal[k % 5] + 2);
    }
}

TEST(rowplanet_dest_law_tsysscr8) {
    // Witness geometry: rec11 (W=38) row 0 -> dest (525+off(38), 166+off(38))
    // == (525,166) == the t338 blob bbox top-left (fire-stack rect), and
    // rec31 row 2 -> (525, 166+168) = (525,334) (0/1119 witness).
    CHECK(au::kSysRowRectX0 + au::sysRowCenterOff(38) == 525);
    CHECK(au::kSysRowRectY0 + au::sysRowCenterOff(38) == 166);
    CHECK(au::kSysRowRectY0 + 2 * au::kSysRowPitch +
              au::sysRowCenterOff(38) == 334);
    // Selector law (statuslist.h, vendor 0x14c28..0x14c3f 5*terrain+size):
    CHECK(au::statusPlanetSelector(2, 1) == 11);  // the fired rec (terr2 s1)
    CHECK(au::statusPlanetSelector(6, 1) == 31);  // row-2 witness rec
    CHECK(au::statusPlanetSelector(11, 0) == -1);
    CHECK(au::statusPlanetSelector(0, 5) == -1);
}

TEST(rowplanet_paint_wiring_tsysscr8) {
    const std::string ui = readFile(kRepo + "/rewrite/src/ui/ui.cpp");
    CHECK(!ui.empty());
    // STATEMENT-anchored (tSPEC-1): the blit call live (not commented),
    // inside the BatListWnd block, BEFORE the row name text.
    const std::string stmt = "blitShape(ren, kLibs[4], srec,";
    const size_t pos = ui.find(stmt);
    CHECK(pos != std::string::npos);
    if (pos != std::string::npos) {
        const size_t ls = ui.rfind('\n', pos);
        const std::string line = ui.substr(ls + 1, pos - ls - 1);
        CHECK(line.find("//") == std::string::npos);
        const size_t list = ui.find("BatListWnd (TYPE 10 474,142-632,394)");
        const size_t name = ui.find("txt.draw(ren, 494, 147", pos);
        // tSYSSCR-9j X CORRECTION: the vendor name-text first column is
        // x494 (witness tSYSSCR9j F13: first text column 494 on rows 0/1;
        // the OWNER FLAG glyph occupies 477..491 — the old 477 was the
        // band start, not the text origin). y law 147+84*i UNCHANGED.
        CHECK(list != std::string::npos && list < pos);
        CHECK(name != std::string::npos && pos < name);
    }
    // Selector wired from terrainRow + sizeClassFor(surfaceCells), and the
    // dest uses the law constants (not literals). tSYSSCR-9h UPDATE: the
    // row block moved into the systemRowList loop (row index variable, the
    // F46 [ships..., planets...] list) — the pin tracks the rewired call.
    // tP10-OTHERITEMS F9 UPDATE: the selector call now branches on the row's
    // owner (own colony -> PlanetState pair; foreign/uncolonised orbit ->
    // camp.orbitArtRecord), so the pinned call text carries the planetAt arg.
    CHECK(ui.find("statusPlanetSelector(") != std::string::npos &&
          ui.find("camp.planetAt(selected).terrainRow") != std::string::npos);
    CHECK(ui.find("kSysRowRectX0 +") != std::string::npos);
    CHECK(ui.find("sysRowCenterOff(\n                                                      int(r.width))") !=
          std::string::npos);
    // Witness log statement present and live.
    const std::string logStmt = "\"ui sysview row%d sphere \"";
    const size_t lp = ui.find(logStmt);
    CHECK(lp != std::string::npos);
    if (lp != std::string::npos) {
        const size_t ls = ui.rfind('\n', lp);
        CHECK(ui.substr(ls + 1, lp - ls - 1).find("//") == std::string::npos);
    }
}

}  // namespace
