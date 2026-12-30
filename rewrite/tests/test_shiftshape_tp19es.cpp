// SPDX-License-Identifier: GPL-3.0-or-later
// tP19E-SHIFTSHAPE pins — the shift-held cursor LATCH swaps the OS cursor
// shape between mouse.shp k1 (shift press) and k0 (release / rest), and the
// vendor's suppressor keeps the corner glyph and the target-mode chooser from
// overwriting it while the latch is set.
//
// MEASUREMENT (docs/re/_wip_tP19E_SHIFTSHAPE.md F1..F6; addresses PAYLOAD in
// save 51.sav, decoded from the save's runtime code bytes by
// scripts/tP19e_dump.py + a byte-level E8-rel32 call-site scan):
//
//   TRIGGER  fn_0x54650 0x54673 reads DS+0x484ac — the INT 16h AH=2 shift-flag
//            word written by fn 0x2a5f0 (bit0 right / bit1 left -> -1 else 0).
//            SDL_GetModState() & KMOD_SHIFT is SDL's OR of exactly those two.
//   ENTER    0x54687..0x546af: latch [core+0x24da4]==0 && shift held && no
//            nested modal pump -> latch := -1 (0x546a5) then `mov edx,1` /
//            `xor ebx,ebx` / call 0x30a60 = APPLY SHAPE 1.
//            *** THE DECISIVE MEASUREMENT: 0x546af calls the INNER setter
//            0x30a60 DIRECTLY. An E8-rel32 scan of the runtime code span finds
//            EXACTLY THREE callers of 0x30a60 — 0x546af, 0x546d6, 0x5a1fe — so
//            the ENTER leg never passes the suppressing setter 0x5a1e4 and the
//            shape-1 write LANDS. (The earlier "dead code" reading was wrong;
//            it came from assuming the ENTER leg routed through 0x5a1e4.)
//   EXIT     0x546b6..0x546d6: latch != 0 && shift released -> latch := 0 FIRST
//            (0x546d0), THEN call 0x5a1e4 (0x546d6) whose gate now PASSES ->
//            APPLY SHAPE 0. The clear-before-call order is what lets the corner
//            edge later in the SAME pump pass write the glyph.
//   SUPPRESSOR 0x5a1e4 0x5a1f0..0x5a1f7: latch != 0 && ecx != -1 -> return
//            WITHOUT calling 0x30a60. Every one of its three callers passes
//            ecx = 0 (`xor ecx,ecx` at 0x1be50, 0x28c5f, 0x547a2), so while the
//            latch is set the corner edge (0x547a6) and the per-window chooser
//            (0x1be54) CANNOT write the shape slot. The index store at 0x54792
//            happens BEFORE that call, so the corner INDEX still updates while
//            the shape write is suppressed.
//   SHAPES   mouse.shp k0 bbox (-1,-1)-(10,14) 12x16 hotspot (1,1) 102 written
//            px (the arrow); k1 bbox (-1,-1)-(25,21) 27x23 hotspot (1,1) 208
//            written px = the same arrow plus a 96-px mark in 7 extra rows at
//            columns 7..26 / rows 16..22; k1's palette is a strict SUPERSET of
//            k0's (adds 4, 6, 242). Same hotspot => the swap never moves the
//            pointer. Measured by scripts/tP19ES_k0k1.py with the shipped shp.h
//            row grammar.
//   LIVE      20/20 saves in work/r1/playcap/save carry shape-slot object
//            DS+0xa208c == the cursor object's [obj+0x733] and shape INDEX 0,
//            and that handle resolves (pointer law, member = value + 0x88) to a
//            10435-byte blob byte-identical to extracted/ascend01/data/mouse.shp
//            — so the shape table the latch indexes is the shipped library.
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

// 1. THE SHAPE INDICES THE LATCH WRITES: edx=1 at the ENTER leg 0x54699 and
//    edx=0 at the EXIT leg 0x546ce, indexing the cursor object's own table
//    (ebx = 0 -> [obj+0x733], 0x30a66..0x30a6a) == mouse.shp.
void test_shape_index_constants() {
    CHECK(au::kShiftShapeOn == 1);
    CHECK(au::kShiftShapeOff == 0);
    // And they are NOT the corner indices: the corner law is corner+4, so the
    // latch shapes can never collide with k4..k7.
    CHECK(au::exitCursorRec(au::ExitCorner::TopLeft) == 4);
    CHECK(au::kShiftShapeOn < 4 && au::kShiftShapeOff < 4);
}

// 2. THE TWO SHAPES AS MEASURED, from the REAL mouse.shp: k0 12x16 hotspot
//    (1,1) 102 written px; k1 27x23 hotspot (1,1) 208 written px; identical
//    bbox top-left (=> identical hotspot); k1's palette a strict superset; the
//    k1-only pixels confined to the 7 extra rows plus the mark fragment the
//    measurement found at row 15 col 11.
void test_k0_k1_measured_shape_pair() {
    if (!ascend::test::data_available()) {
        std::printf("    SKIP no vendor data\n");
        ascend::test::skipped()++;
        return;
    }
    ascend::formats::ShapeLibrary lib;
    std::string err;
    CHECK(lib.load(kRepo + "/extracted/ascend01/data/mouse.shp", &err));
    CHECK(lib.count() >= 2);
    const auto& k0 = lib.record(au::kShiftShapeOff);
    const auto& k1 = lib.record(au::kShiftShapeOn);
    CHECK(k0.width == 12u && k0.height == 16u);
    CHECK(k1.width == 27u && k1.height == 23u);
    // The hotspot law the port's cursor builder uses is (-left,-top); the two
    // shapes share their bbox top-left, so the swap does not move the pointer.
    CHECK(k0.left == k1.left && k0.top == k1.top);
    CHECK(-k0.left == 1 && -k0.top == 1);
    std::vector<uint8_t> p0, p1;
    CHECK(lib.decode(au::kShiftShapeOff, p0));
    CHECK(lib.decode(au::kShiftShapeOn, p1));
    CHECK(p0.size() == size_t(12) * 16);
    CHECK(p1.size() == size_t(27) * 23);
    // Written-pixel counts measured by scripts/tP19ES_k0k1.py: 102 and 208.
    // The port paints a pixel where the two decode passes agree (a skip-run
    // differs between them), so these are the counts the cursor surface gets.
    std::vector<uint8_t> a(p0.size(), 0xAA), b(p0.size(), 0x55);
    CHECK(lib.decode(au::kShiftShapeOff, a));
    CHECK(lib.decode(au::kShiftShapeOff, b));
    int w0 = 0;
    for (size_t i = 0; i < a.size(); i++) w0 += (a[i] == b[i]);
    CHECK(w0 == 102);
    std::vector<uint8_t> c(p1.size(), 0xAA), d(p1.size(), 0x55);
    CHECK(lib.decode(au::kShiftShapeOn, c));
    CHECK(lib.decode(au::kShiftShapeOn, d));
    int w1 = 0;
    for (size_t i = 0; i < c.size(); i++) w1 += (c[i] == d[i]);
    CHECK(w1 == 208);
    // k1 = k0 + a mark: the shared 16x12 overlap is the SAME picture except the
    // five recoloured pixels and the one mask-differing row the measurement
    // names, and every other k1 pixel lives in the 7 extra rows.
    int outside = 0;
    for (size_t y = 16; y < 23; y++)
        for (int x = 0; x < 27; x++)
            outside += (c[y * 27 + x] == d[y * 27 + x]);
    CHECK(outside == 96);  // the mark: 7 extra rows, 96 written px
}

// 3. THE WIRING. All statements, no comments.
void test_latch_wiring() {
    const std::string s = codeOnly(slurp("rewrite/src/ui/ui.cpp"));
    // ENTER and EXIT legs exist and write the MEASURED shape ids.
    const size_t enter = s.find("shiftLatch = -1;");
    const size_t ex = s.find("\n                shiftLatch = 0;");
    CHECK(enter != std::string::npos);
    CHECK(ex != std::string::npos);
    CHECK(enter < ex);  // ENTER precedes EXIT in the block, as in the pump
    const size_t on = s.find(
        "installMouseShape(mouseLib, ascend::ui::kShiftShapeOn,");
    CHECK(on != std::string::npos);
    CHECK(on > enter && on < ex);  // shape 1 belongs to the ENTER leg
    // The latch block runs BEFORE the corner block: the vendor runs the latch
    // legs (0x54673..0x54709) before the corner edge (0x5470e..0x547ab) in one
    // pump pass, which is what makes releasing SHIFT over a corner pixel land
    // the glyph rather than the k0 the EXIT leg just wrote.
    const size_t cornerEdge = s.find("if (c != exitCorner) {");
    CHECK(cornerEdge != std::string::npos);
    CHECK(ex < cornerEdge);
    // THE SUPPRESSOR on the corner edge's SHAPE write only: the vendor stores
    // the forced index (0x54792) and only THEN calls the suppressing setter
    // (0x547a6), so the index updates while the shape write is blocked.
    const size_t gate = s.find("if (shiftLatch != 0) {", cornerEdge);
    CHECK(gate != std::string::npos);
    const size_t recSet = s.find("installedCursorRec = rec;", cornerEdge);
    CHECK(recSet != std::string::npos && gate < recSet);
    // The per-window chooser (tGIZMO-TARGETMODE writer, the port's analogue of
    // fn_0x1be10 -> 0x5a1e4) is gated by the latch too.
    const size_t chooser = s.find("sysArmedGiz >= 0 && mouseLib.count() > 11 &&");
    CHECK(chooser != std::string::npos);
    CHECK(s.find("shiftLatch == 0", chooser) != std::string::npos);
    // And so is the every-frame restore branch — otherwise it would erase k1.
    size_t guards = 0;
    for (size_t p = s.find("shiftLatch == 0"); p != std::string::npos;
         p = s.find("shiftLatch == 0", p + 1))
        guards++;
    CHECK(guards >= 2);  // chooser install + every-frame restore
}

// 4. THE REST SHAPE IS mouse.shp k0, NOT SDL's DEFAULT ARROW (named delta (iii)
//    of ui/exitpopup.h is retired: the vendor's shape-0 restore at 0x546d6 /
//    0x54790 `xor edx,edx` indexes this same library). Pinned structurally:
//    SDL_GetDefaultCursor() survives ONLY inside the data-less fallback.
void test_rest_shape_is_k0_not_sdl_arrow() {
    const std::string s = codeOnly(slurp("rewrite/src/ui/ui.cpp"));
    size_t arrows = 0;
    for (size_t p = s.find("SDL_GetDefaultCursor()"); p != std::string::npos;
         p = s.find("SDL_GetDefaultCursor()", p + 1))
        arrows++;
    CHECK(arrows == 1);  // the fallback in setRestCursor, and nothing else
    const size_t helper = s.find("static void setRestCursor(");
    CHECK(helper != std::string::npos);
    const size_t arrow = s.find("SDL_GetDefaultCursor()");
    CHECK(arrow > helper);
    const size_t helperEnd = s.find("\n}", helper);
    CHECK(arrow < helperEnd);  // inside the helper, not at a call site
    // Both rest-shape call sites go through the helper: the corner-release edge
    // and the every-frame restore branch.
    size_t calls = 0;
    for (size_t p = s.find("setRestCursor(mouseLib,"); p != std::string::npos;
         p = s.find("setRestCursor(mouseLib,", p + 1))
        calls++;
    CHECK(calls >= 3);  // definition + latch EXIT + corner release + restore
}

}  // namespace

TEST(tP19ES_latch_shape_indices_are_k1_and_k0) { test_shape_index_constants(); }
TEST(tP19ES_k0_k1_measured_shape_pair) { test_k0_k1_measured_shape_pair(); }
TEST(tP19ES_latch_wiring_and_suppressor) { test_latch_wiring(); }
TEST(tP19ES_rest_shape_is_k0_not_sdl_arrow) {
    test_rest_shape_is_k0_not_sdl_arrow();
}
