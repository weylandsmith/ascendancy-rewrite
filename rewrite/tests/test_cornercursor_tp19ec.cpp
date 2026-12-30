// SPDX-License-Identifier: GPL-3.0-or-later
// tP19E-CORNERCURSOR pins — the corner affordance is an OS CURSOR SHAPE set on
// the corner-index CHANGE EDGE, not a painted overlay, and SHIFT-HELD suppresses
// it.
//
// MEASUREMENT (docs/re/_wip_tP19E_CORNERTRIG.md F1-F3 +
// docs/re/_wip_tP19E_SUPPRESSOR.md F1..F8; addresses PAYLOAD in save 51.sav,
// runtime = payload + 0x1aa928, decoded from the SAVE's runtime code bytes by
// scripts/tP19e_dump.py / tALTCHORDG_disp.py / tP19EC_callers.py):
//
//   TRIGGER  fn_0x54650 0x54788 `cmp eax,[core+0x24da8] / je 0x547ab` — the set
//            happens ONLY on the corner-index CHANGE EDGE inside the input pump;
//            there is no paint site anywhere (the old "PAINT TRIGGER UNKNOWN"
//            framing is retired).
//   SHAPE    0x54790 `xor edx,edx` / 0x54798 `cmp eax,-1` / 0x5479d
//            `lea edx,[eax+4]` -> shape index = corner index + 4, i.e. mouse.shp
//            k4..k7 (the cursor object's shape table [obj+0x733] is the library
//            whose name literal is DS+0x1764 = "DATA\MOUSE.SHP").
//   EFFECT   0x547a6 -> fn_0x5a1e4 -> fn_0x30a60 -> fn_0x64ea9: ONE
//            (cursor-object, shape-index) pair in globals 0x2e408c/0x2e4074,
//            re-applied ONLY on change (0x64ec1..0x64ece).
//   PREDICATE 0x5470e: while the SHIFT-HELD CURSOR LATCH [core+0x24da4] is set,
//            the corner index is FORCED to -1, so neither the glyph nor the
//            corner click can fire. The latch's input is the global word
//            DS+0x484ac, written by fn_0x2a5f0 = INT 16h AH=2 KEYBOARD SHIFT
//            FLAGS (0x2a611 bit0 right-shift / 0x2a61e bit1 left-shift ->
//            0x2a629 store -1, else 0x2a635 store 0). SDL's KMOD_SHIFT is the OR
//            of exactly those two bits.
//   CLICK LEG 0x549de `mov edi,[core+0x24da8] / cmp edi,-1 / je` — reads the
//            STORED index, which the latch forces to -1, so shift-held kills the
//            click too.
//
// These pins hold: (1) the shape-index law corner+4 against the REAL mouse.shp
// records, (2) the four corner records being ONE picture at four anchors whose
// hotspot placement reproduces the retired paint rect exactly, (3) the ui.cpp
// wiring (edge-only set, shift gate on both the cursor and the click leg,
// one-shared-slot corner priority, and the painted overlay being GONE).
#include "formats/shp.h"
#include "ui/exitpopup.h"

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

std::string slurp(const std::string& rel) {
    std::ifstream f(kRepo + "/" + rel);
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

// ui.cpp with trailing `//` comments stripped, so a pin can never pass on
// comment prose (the tPF-10 / tESC-1 law: anchor on statements only).
std::string codeOnly(const std::string& src) {
    std::string out;
    std::istringstream in(src);
    for (std::string line; std::getline(in, line);) {
        const size_t c = line.find("//");
        out += c == std::string::npos ? line : line.substr(0, c);
        out += "\n";
    }
    return out;
}

// 1. THE SHAPE-INDEX LAW: 0x5479d `lea edx,[eax+4]` -> record = index+4, and
//    the enum order must match the vendor's index law (0x5473b..0x54783:
//    Y==0&&X==0 -> 0, Y==0&&X==639 -> 1, Y==479&&X==0 -> 2, both -> 3).
void test_shape_index_law() {
    CHECK(au::exitCursorRec(au::ExitCorner::None) == -1);
    CHECK(au::exitCursorRec(au::ExitCorner::TopLeft) == 4);
    CHECK(au::exitCursorRec(au::ExitCorner::TopRight) == 5);
    CHECK(au::exitCursorRec(au::ExitCorner::BottomLeft) == 6);
    CHECK(au::exitCursorRec(au::ExitCorner::BottomRight) == 7);
    // The enum order IS the vendor's corner-index order (exitCornerFor is the
    // port's 0x5473b..0x54783 chain), so the shape index is the enum value
    // shifted by 4-minus-1: the enum starts at None=0, so TopLeft is 1 and the
    // shape law corner+4 lands on 4..7 in enum order TL,TR,BL,BR.
    CHECK(int(au::ExitCorner::None) == 0 && int(au::ExitCorner::TopLeft) == 1 &&
          int(au::ExitCorner::TopRight) == 2 &&
          int(au::ExitCorner::BottomLeft) == 3 &&
          int(au::ExitCorner::BottomRight) == 4);
    CHECK(au::exitCursorRec(au::ExitCorner::None) + 4 != 4);  // None is NOT shape 0
}

// 2. THE FOUR CORNER RECORDS ARE ONE PICTURE AT FOUR ANCHORS, and the cursor
//    hotspot law (-left, -top) lands that picture exactly where the RETIRED
//    paint rect put it. Measured: k4 (0,0)-(77,46), k5 (-77,0)-(0,46),
//    k6 (0,-46)-(77,0), k7 (-77,-46)-(0,0); decoded planes byte-identical
//    (md5 232964623470c651 x4).
void test_corner_records_are_one_picture_at_four_anchors() {
    if (!ascend::test::data_available()) {
        std::printf("    SKIP no vendor data\n");
        ascend::test::skipped()++;
        return;
    }
    ascend::formats::ShapeLibrary lib;
    std::string err;
    CHECK(lib.load(kRepo + "/extracted/ascend01/data/mouse.shp", &err));
    CHECK(lib.count() >= 8);
    const int W = 640, H = 480;
    const au::ExitCorner corners[4] = {au::ExitCorner::TopLeft,
                                       au::ExitCorner::TopRight,
                                       au::ExitCorner::BottomLeft,
                                       au::ExitCorner::BottomRight};
    std::vector<uint8_t> firstPlane;
    for (int i = 0; i < 4; i++) {
        const int rec = au::exitCursorRec(corners[i]);
        const auto& r = lib.record(rec);
        CHECK(r.width == 78u);
        CHECK(r.height == 47u);
        // The pointer sits on the corner pixel; the cursor surface's top-left
        // lands at (px + left, py + top) because its hotspot is (-left,-top).
        // That must equal the rect the retired overlay painted.
        const int px = (i == 0 || i == 2) ? 0 : W - 1;
        const int py = (i < 2) ? 0 : H - 1;
        const au::Rect want = au::exitPopupRect(corners[i], W, H);
        CHECK(px + int(r.left) == want.x0);
        CHECK(py + int(r.top) == want.y0);
        std::vector<uint8_t> plane;
        CHECK(lib.decode(rec, plane));
        CHECK(plane.size() == size_t(78) * 47);
        if (i == 0) firstPlane = plane;
        else CHECK(plane == firstPlane);  // ONE picture, four anchors
    }
}

// 3. THE PAINTED OVERLAY IS GONE (the D46-correct shape: the vendor paints
//    nothing at the corner). Pinned on comment-stripped source so prose cannot
//    satisfy it.
void test_painted_overlay_is_retired() {
    const std::string s = codeOnly(slurp("rewrite/src/ui/ui.cpp"));
    // The retired block was the only blitShape() of kExitGlyphRec in ui.cpp.
    CHECK(s.find("kExitGlyphRec") == std::string::npos);
    CHECK(s.find("corner exit popup shown") == std::string::npos);
    CHECK(s.find("corner exit popup hidden") == std::string::npos);
}

// 4. THE WIRING: the shape is set on the CHANGE EDGE only (inside the
//    `c != exitCorner` block, never per frame); the shift latch gates BOTH the
//    cursor and the click leg; and the corner wins the ONE shared cursor slot.
void test_edge_only_and_shift_gate_and_shared_slot() {
    const std::string s = codeOnly(slurp("rewrite/src/ui/ui.cpp"));
    const size_t edge = s.find("if (c != exitCorner) {");
    CHECK(edge != std::string::npos);
    // The install must sit INSIDE the edge block. The first
    // `installedCursorRec = rec;` in the file is the tGIZMO-TARGETMODE writer
    // (a different block), so anchor the search AFTER the edge block opens and
    // bound it by the corner block's own close (the corner block is the only
    // writer of installedCursorRec between the edge and its closing brace at
    // the same indent).
    const size_t setrec = s.find("installedCursorRec = rec;", edge);
    CHECK(setrec != std::string::npos);
    const size_t blockEnd = s.find("\n        }", edge);
    CHECK(blockEnd != std::string::npos);
    CHECK(setrec > edge && setrec < blockEnd);
    // Shift latch on the cursor leg, before the edge test.
    const size_t modcur = s.find("if (SDL_GetModState() & KMOD_SHIFT) c = ExitCorner::None;");
    CHECK(modcur != std::string::npos);
    CHECK(modcur < edge);
    // Shift latch on the CLICK leg (the vendor reads the STORED index, which the
    // latch forces to -1): gate sits inside the corner-click condition, which is
    // the arm that calls doEscape("corner-exit-click").
    const size_t clickArm = s.find("exitCornerFor(p.x, p.y, kDisplayW, kDisplayH) != ExitCorner::None &&\n                           !(SDL_GetModState() & KMOD_SHIFT) &&");
    CHECK(clickArm != std::string::npos);
    const size_t clickFire = s.find("doEscape(\"corner-exit-click\")");
    CHECK(clickFire != std::string::npos && clickFire > clickArm);
    // ONE shape slot: both other writers of installedCursorRec defer to an
    // active corner (vendor globals 0x2e408c/0x2e4074 hold ONE pair).
    size_t guards = 0;
    for (size_t p = s.find("exitCorner == ExitCorner::None"); p != std::string::npos;
         p = s.find("exitCorner == ExitCorner::None", p + 1))
        guards++;
    CHECK(guards >= 2);  // target-mode install + the every-frame restore branch
}

// 5. THE CURSOR SIZE BOUND must admit 78x47. The old bound (64) silently
//    refused every corner record, which is how a "cursor shape" port can ship
//    while doing nothing. 128 is the measured-OK bound (SDL 2.32.4
//    SDL_CreateColorCursor accepts 78x47 and 128x128, and rejects only an
//    out-of-bounds hotspot).
void test_cursor_size_bound_admits_the_corner_records() {
    const std::string s = codeOnly(slurp("rewrite/src/ui/ui.cpp"));
    CHECK(s.find("r.width > 128 || r.height > 128") != std::string::npos);
    CHECK(s.find("r.width > 64 || r.height > 64") == std::string::npos);
}

}  // namespace

TEST(tP19EC_shape_index_law_corner_plus_4) { test_shape_index_law(); }
TEST(tP19EC_corner_records_one_picture_hotspot_eq_rect) {
    test_corner_records_are_one_picture_at_four_anchors();
}
TEST(tP19EC_painted_corner_overlay_retired) { test_painted_overlay_is_retired(); }
TEST(tP19EC_edge_only_shift_gate_shared_slot) {
    test_edge_only_and_shift_gate_and_shared_slot();
}
TEST(tP19EC_cursor_size_bound_admits_78x47) {
    test_cursor_size_bound_admits_the_corner_records();
}
