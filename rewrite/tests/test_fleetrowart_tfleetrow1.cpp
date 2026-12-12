// SPDX-License-Identifier: GPL-3.0-or-later
// tFLEETROW-1 FLEET-WINDOW ROW ART RECORD INDEX LAW (docs/re/_wip_tFLEETROW1.md).
//
// THE LAW [verified work/r331_disasm.txt fn 0x50d12, the FLEET row painter —
// identity pinned by static #143's only arg-0x8f site at 0x50dc5]. Art arm
// 0x50d39..0x50d49, cdecl push order (first pushed = last param):
//   0x50d28 eax = 0x9f10c            shape-cache singleton
//   0x50d2d dx  = WORD ds:0x895c2    lib slot (NO owner index — per-race win)
//   0x50d34 call 0x1fc34             -> eax = payload/struct
//   0x50d39 push 0x32                p5 = y  (50)
//   0x50d3b edx = [esi+0xa7]         esi = the SHIP RECORD
//   0x50d41 push 0x41                p4 = x  (65)
//   0x50d43 sar edx, 0x18            byte 3 = the HULL CLASS
//   0x50d46 push edx                 p3 = RECORD INDEX
//   0x50d47/8 push eax, ebp          p2 = payload, p1 = dest struct
//   0x50d49 call 0x5caac
// So the record index handed to the player-race smship lib IS byte 3 of the
// ship record's design pointer == the hull class. t434 F5's "record 0x41=65
// cannot exist in a 4-record lib" was an X-coordinate misread (t434b F4;
// 0x5caac's own decompile work/combat_decomp/5caac.c:58 indexes the payload
// direction table with param_3, it is not a record count).
//
// THE ORIGIN IS NOT A CONSTANT: 0x5caac composes
//   x = arg_x + dest_struct[+4] + s32[rec+0x08]   (the record's signed L)
//   y = arg_y + dest_struct[+8] + s32[rec+0x0c]   (the record's signed T)
// (work/combat_decomp/5caac.c:58-64, live operands struct[+4]=8 struct[+8]=47,
// t434b F5). The t434b constants kFleetArtX=27 / kFleetArtDy=19 are that
// composition WITH THE CLASS-1 L/T folded in (65+8-46=27, 50+47-26=71), so
// they are the class-1 origin only. The per-record L/T differ by class in
// EVERY smship lib (P2 below), which is why the port drawing every row at
// 27/rowTop+19 was wrong for classes 0/2/3 as well as for the record index.
//
// WITNESS (scripts/tFLEETROW1_rows.py over work/screens/t253/fleet_open_game.png,
// 640x480 native, art column x8..157 so the chrome rule and the name column
// are excluded): rows 0,1,2 each measure ink x27..121 (95 px) at y
// rowTop+19..+60 (42 px) — the class-1 record's bbox-diff extent (96x42, one
// transparent edge column) at the class-1 composed origin. That also closes
// t434b's honest residual "record dims (49,15) != the t253 ink extent 95x42":
// 49x15 was the R,B HALF of the signed bbox quad re-read as a u16 pair; the
// dims law is the bbox DIFF (R-L+1, B-T+1), which the port's shp.cpp already
// implements.
#include "ui/fleetlist.h"
#include "formats/shp.h"
#include "harness.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

namespace {
namespace au = ascend::ui;
namespace fs = std::filesystem;

// P1 THE INDEX LAW: record index == the hull class, clamped to the smship
// record domain 0..3 (every vendor smship lib holds exactly 4 records —
// asserted in P2, so the clamp is defensive, never a silent substitution).
TEST(fleet_row_art_record_is_the_hull_class_tfleetrow1) {
    CHECK(au::fleetRowArtRecord(0) == 0);
    // The witnessed live class: t434b's live stop read SEL=1, and tORBIT-CELL-C
    // C3 measured AI records class 1 in 9811/9811 — the value the old fixed
    // constant happened to match.
    CHECK(au::fleetRowArtRecord(1) == 1);
    // The human classes tORBIT-CELL-C C3 measured (5643/627/5445 for 1/2/3):
    // these are the rows the fixed constant drew wrong.
    CHECK(au::fleetRowArtRecord(2) == 2);
    CHECK(au::fleetRowArtRecord(3) == 3);
    // Out-of-domain is clamped into the lib, never used as an index.
    CHECK(au::fleetRowArtRecord(-1) == 0);
    CHECK(au::fleetRowArtRecord(4) == 3);
    CHECK(au::fleetRowArtRecord(99) == 3);
    // Distinct per class: a constant-returning mutant fails here.
    CHECK(au::fleetRowArtRecord(1) != au::fleetRowArtRecord(2));
    CHECK(au::fleetRowArtRecord(2) != au::fleetRowArtRecord(3));
}

// P2 THE ANCHOR LAW, measured against the vendor libraries. The composed
// origin is the fixed anchor (0x41+8, 0x32+47) PLUS the record's own signed
// bbox corner, so: (a) the class-1 composition reproduces the witnessed
// 27 / rowTop+19, and (b) the L/T pair differs per class, so no single
// constant can serve all four.
TEST(fleet_row_art_origin_is_anchor_plus_record_lt_tfleetrow1) {
    REQUIRE_DATA();  // needs extracted/ascend01/data/smship*.shp
    const std::string path =
        std::string(ASCENDANCY_SOURCE_DIR) + "/extracted/ascend01/data/";
    ascend::formats::ShapeLibrary lib;
    std::string err;
    CHECK(lib.load(path + "smship19.shp", &err));  // race 19 = the witness
    if (lib.count() < 4) return;

    // Every smship lib holds EXACTLY 4 records -> the class domain 0..3 IS the
    // record domain (tFLEETROW-1 F0; the clamp in P1 can never substitute).
    for (int race : {0, 1, 9, 19, 20}) {
        ascend::formats::ShapeLibrary l;
        std::string e;
        const std::string f = path + "smship" +
                              (race < 10 ? "0" : "") + std::to_string(race) +
                              ".shp";
        CHECK(l.load(f, &e));
        CHECK(l.count() == 4);
    }

    // (a) THE WITNESSED CLASS-1 COMPOSITION. Live operands at the 0x50d49
    // stop (t434b F5): arg_x 0x41, dest_struct[+4] 8, rec+0x08 = -46;
    // arg_y 0x32, dest_struct[+8] 47, rec+0x0c = -26.
    const auto& r1 = lib.record(1);
    CHECK(r1.left == -46);
    CHECK(r1.top == -26);
    CHECK(au::kFleetArtAnchorX + r1.left == au::kFleetArtX);   // 73-46 = 27
    CHECK(au::kFleetArtAnchorDy + r1.top + au::kFleetRowsTop ==
          au::kFleetRowsTop + au::kFleetArtDy);  // 45-26 = 19 -> y 71
    // The t253 witness extent: the class-1 record's bbox-diff dims are the
    // ink extent measured on the screenshot (95x42 measured vs 96x42 record,
    // one transparent edge column).
    CHECK(r1.width == 96);
    CHECK(r1.height == 42);

    // (b) THE PER-CLASS VARIATION — the reason a constant origin is wrong.
    // Measured over all 21 libs (scripts/tFLEETROW1_dims.py); race 19:
    //   r0 L-27 T-17 60x27 | r1 L-46 T-26 96x42 | r2 L-66 T-41 116x59
    //   | r3 L-77 T-42 145x65
    const auto& r0 = lib.record(0);
    const auto& r2 = lib.record(2);
    const auto& r3 = lib.record(3);
    CHECK(r0.left == -27 && r0.top == -17);
    CHECK(r2.left == -66 && r2.top == -41);
    CHECK(r3.left == -77 && r3.top == -42);
    // Composed origins for race 19: (46,28) (27,19) (7,4) (-4,3) relative to
    // rowTop. Strictly leftward/upward with class, and class 3 lands OFF the
    // window's left edge — the vendor's own composition, clipped by SDL.
    CHECK(au::kFleetArtAnchorX + r0.left == 46);
    CHECK(au::kFleetArtAnchorDy + r0.top == 28);
    CHECK(au::kFleetArtAnchorX + r2.left == 7);
    CHECK(au::kFleetArtAnchorDy + r2.top == 4);
    CHECK(au::kFleetArtAnchorX + r3.left == -4);
    CHECK(au::kFleetArtAnchorDy + r3.top == 3);
    // A single shared origin would put classes 0/2/3 at the class-1 corner:
    // this is the defect the fixed kFleetArtX/kFleetArtRecord pair encoded.
    CHECK(au::kFleetArtAnchorX + r2.left != au::kFleetArtX);
    CHECK(au::kFleetArtAnchorX + r3.left != au::kFleetArtX);
    CHECK(au::kFleetArtAnchorDy + r3.top != au::kFleetArtDy);
}

// P3 SOURCE PIN: the draw site must take BOTH the record index and the origin
// from the row's hull class (tSPEC-1 idiom: anchor the statement, skip
// comments). Catches a revert to the fixed constant or the folded origin.
TEST(fleet_row_art_draw_site_is_class_driven_tfleetrow1) {
    const fs::path p =
        fs::path(ASCENDANCY_SOURCE_DIR) / "rewrite/src/ui/ui.cpp";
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
    // The row record comes from the row's own hullClass, and the origin adds
    // the record's signed L/T to the anchor.
    CHECK(codeCount("fleetRowArtRecord(sh.hullClass)") == 1);
    CHECK(codeCount("kFleetArtAnchorX + rowRecInfo.left") == 1);
    CHECK(codeCount("kFleetArtAnchorDy + rowRecInfo.top") == 1);
    // The fixed-constant draw is GONE (a revert reintroduces it).
    CHECK(codeCount("blitShape(ren, smshipLib, kFleetArtRecord") == 0);
}

}  // namespace
