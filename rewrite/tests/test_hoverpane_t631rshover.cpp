// SPDX-License-Identifier: GPL-3.0-or-later
// t631-RSHOVER — the research hover TRIGGER law (user note Research-1:
// "hovering over a circle should momentarily display that technology in the
// right-hand frame (without selecting it)").
//
// LAW (docs/re/_wip_t631RSHOVER.md F1/F1b/F2, all addresses LIVE save-46
// bytes B=0x1bf4d8 via scripts/t631RSHOVER_disasm.py, dumps
// work/t631RSHOVER_handler.asm + work/t631RSHOVER_router.asm):
//  TRIGGER    the WM mouse router 0x56890 posts msg 7 to the window under the
//             cursor (0x5697c), msg 6 to the focus it left (0x56962), msg 8
//             item-level (0x5694b); RESWIN's handler 0x47614 dispatches
//             msg 7 -> 0x47797, msg 6 -> 0x477e4, msg 8 -> 0x47b33 and ALL
//             THREE call the hover sub 0x47478 (0x477b4 / 0x477f8 / 0x47b33).
//             The pump msg 0x3a arm 0x47c88 does NOT call it (ends 0x47d3a
//             `ret`) — tPF-10 P1's "the pump drives the switch" is corrected.
//  PREDICATE  0x47478 hit-tests the projected table from the mouse globals
//             ds:0x28a4ec/f0, legality gate 0x46d3c, +-0x19 disc box.
//  RESOLVER   0x47548 `mov word [edx+0x9db],ax` ONLY on change (0x4753a
//             cmp/je); the miss leg 0x474b5/0x474c2 -> 0x47533 stores 0xffff,
//             so LEAVING the tree clears structurally — there is no separate
//             leave writer; the window-init arm 0x476f2 clears it outright.
//  COMMIT     msg 4/5 -> 0x47d99 calls 0x47478 (0x47da5) THEN READS
//             word[win+0x9db] (0x47daa) and bails on 0xffff (0x47db7): the
//             click consumes the hover row, it never latches it.
//  PRESENTATION pane row = hover ?? studied (0x4862b..0x4865f: start 0xffff,
//             studied overrides, hover overrides the studied); the
//             'Current Project' header + days line draw ONLY when the pane
//             row == studied (cmp 0x486ab / jne 0x4871e).
//
// THE PORT ANALOGUE is ui.cpp's resSel (the hover row) + paneRow. These pins
// guard the wiring the D46 evidence-role law demands: a click-LATCH writer
// reintroduced anywhere (the exact tPF-10 regression class) fails P3.
#include "ui/researchview.h"

#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;

au::ResHitResult hit(au::ResHit k, int row) {
    au::ResHitResult r;
    r.kind = k;
    r.row = row;
    return r;
}

std::string slurp(const std::string& p) {
    std::ifstream f(p);
    return std::string((std::istreambuf_iterator<char>(f)),
                       std::istreambuf_iterator<char>());
}

// P1 PANE-ROW PRECEDENCE (vendor 0x4862b..0x4865f): start 0xffff, the studied
// row overrides, then the HOVER row overrides the studied row. The port's
// single expression must keep that order — hover wins over studied.
TEST(hoverpane_row_precedence_t631rshover) {
    const std::string src = slurp(std::string(ASCENDANCY_SOURCE_DIR) +
                                  "/rewrite/src/ui/ui.cpp");
    CHECK(!src.empty());
    // hover-then-studied order, in that precedence, exactly once.
    const std::string law = "resSel >= 0 ? resSel : queued";
    CHECK(src.find(law) != std::string::npos);
    CHECK(src.find("queued >= 0 ? queued : resSel") == std::string::npos);
}

// P2 HEADER/DAYS GATE (vendor 0x486ab cmp pane-row, studied / jne 0x4871e):
// 'Current Project:' and the days line draw ONLY in the studied case, while
// the ART + name + Allows legs run for BOTH. So the header string must sit
// inside a `paneRow == queued` guard, and the art leg must NOT.
TEST(hoverpane_header_gate_t631rshover) {
    const std::string src = slurp(std::string(ASCENDANCY_SOURCE_DIR) +
                                  "/rewrite/src/ui/ui.cpp");
    CHECK(!src.empty());
    const auto hdr = src.find("\"Current Project:\"");
    CHECK(hdr != std::string::npos);
    if (hdr != std::string::npos) {
        // the guard is the nearest preceding paneRow==queued test (window:
        // the header leg only — 700 chars back cannot reach the art leg,
        // which sits ~30 lines earlier and is asserted separately below).
        const auto back = hdr > 700 ? hdr - 700 : 0;
        const auto win = src.substr(back, hdr - back + 40);
        CHECK(win.find("if (paneRow == queued)") != std::string::npos);
    }
    // ART leg runs unconditionally for any pane row: between the paneRow>=0
    // guard and the header guard there must be NO second ==queued test.
    const auto guard = src.find("if (paneRow >= 0) {");
    CHECK(guard != std::string::npos);
    if (guard != std::string::npos && hdr != std::string::npos && hdr > guard) {
        const auto art = src.substr(guard, hdr - guard);
        CHECK(art.find("kLibs[9]") != std::string::npos);   // restree disc
        CHECK(art.find("resNodeFrame(") != std::string::npos); // ring frame
        // NO draw gate on the art leg: the only `paneRow == queued` guard in
        // the pane block before the header is the header's OWN guard, sitting
        // on the line immediately above the header string. (The resNodeFrame
        // call passes `paneRow == queued` as its studY ARGUMENT — the same
        // law expressed as data, not a gate.)
        const auto ownGuard = src.rfind("if (paneRow == queued)", hdr);
        CHECK(ownGuard != std::string::npos);
        CHECK(hdr - ownGuard < 80);
        const auto firstGuard = art.find("if (paneRow == queued)");
        CHECK(firstGuard == std::string::npos ||
              guard + firstGuard == ownGuard);
    }
}

// P3 WRITER CENSUS (the D46 regression guard). The vendor writes the hover
// word at EXACTLY two places: the on-change store 0x47548 (reached only from
// the hit-test sub 0x47478, i.e. a mouse/pump msg arm) and the window-init
// clear 0x476f2. The port's resSel must therefore be assigned ONLY by:
//   (a) the declaration initialiser -1            (== 0x476f2 init clear)
//   (b) `resSel = hv;`  x3  — motion leg, pump leg, and the tRESWINKEY-1
//       KEY arm (every msg-3 arm of 0x47614 calls paint [w+0xa7]+0xc THEN
//       the hover re-hit 0x47478 — 0x47a6c/0x47a93 — so a key press writes
//       the hover word through the SAME sub; docs/re/_wip_tRESWINKEY.md F2)
//   (c) `resSel = resHoverWord(resSel, h);`       (the click re-hit, 0x47da5)
//   (d) `resSel = -1;`                            (screen-exit, 0x476f2)
// ANY other assignment is a latch writer (the tPF-10 defect class: a click
// that keeps the row after the cursor leaves) and fails this pin.
TEST(hoverpane_writer_census_t631rshover) {
    const std::string src = slurp(std::string(ASCENDANCY_SOURCE_DIR) +
                                  "/rewrite/src/ui/ui.cpp");
    CHECK(!src.empty());
    std::vector<std::string> bad;
    int assigns = 0, inits = 0, hv = 0, rehit = 0, clear = 0;
    size_t pos = 0;
    while ((pos = src.find("resSel =", pos)) != std::string::npos) {
        // skip comparisons (==) and the declaration's initialiser form
        // "resSel" is 6 chars, so pos+7 is the '=' of "resSel ="; a
        // COMPARISON is "resSel ==" (pos+7 AND pos+8 are '='), a plain
        // assignment has a space at pos+8.
        const bool is_cmp = (pos + 8 < src.size() && src[pos + 7] == '=' &&
                             src[pos + 8] == '=');
        const bool is_decl = pos >= 4 && src.compare(pos - 4, 4, "int ") == 0;
        if (is_decl) ++inits;
        // skip prose inside comments (a "// resSel = the HOVER row ..." note
        // is not a write): the line containing pos must have no "//" before
        // the match.
        const auto lineStart = src.rfind('\n', pos) + 1;
        const bool in_comment =
            src.find("//", lineStart) < pos &&
            src.find("//", lineStart) != std::string::npos;
        if (!is_cmp && !is_decl && !in_comment) {
            ++assigns;
            const auto eol = src.find('\n', pos);
            const std::string line = src.substr(pos, eol - pos);
            // trim leading whitespace of the statement for classification
            if (line.find("resHoverWord(resSel, h)") != std::string::npos)
                ++rehit;
            else if (line.find("resSel = hv;") == 0)
                ++hv;
            else if (line.find("resSel = -1;") == 0)
                ++clear;
            else
                bad.push_back(line);
        }
        pos += 7;
    }
    const auto decl = src.find("int resSel = -1;");
    if (decl != std::string::npos) CHECK(inits == 1);  // one declaration init
    CHECK(bad.empty());                           // NO latch writer
    // x3: motion leg + camera pump leg + tRESWINKEY-1 key arm (the vendor
    // re-hits 0x47478 at the tail of EVERY msg-3 arm, 0x47a6c/0x47a93).
    CHECK(hv == 3);
    CHECK(rehit == 1);                            // the click re-hit only
    CHECK(clear == 1);                            // the screen-exit clear
    CHECK(assigns + inits == 6);                  // census closed
}

// P4 CLICK ORDER (vendor msg 4/5 arm 0x47d99): call 0x47478 at 0x47da5, THEN
// read word[win+0x9db] at 0x47daa, THEN commit. The port must re-hit BEFORE
// setStudy, so a click on a disc commits the row under the cursor rather than
// a stale one. Source-text order pin (tPF-7 M4 lesson: pins are blind to
// ui.cpp without it).
TEST(hoverpane_click_order_t631rshover) {
    const std::string src = slurp(std::string(ASCENDANCY_SOURCE_DIR) +
                                  "/rewrite/src/ui/ui.cpp");
    CHECK(!src.empty());
    const auto rehit = src.find("resSel = resHoverWord(resSel, h);");
    const auto study = src.find("if (setStudy(camp, tree, ag::kPlayer, h.row))");
    CHECK(rehit != std::string::npos);
    CHECK(study != std::string::npos);
    if (rehit != std::string::npos && study != std::string::npos) {
        CHECK(rehit < study);
        CHECK(study - rehit < 400);   // same case arm, not a distant call
    }
}

// P5 THE HOVER WORD IS STATELESS (0x4753a's on-change store keeps the value
// identical to a plain assignment; what matters is that NOTHING latches):
// a hover-on / hover-on-again / hover-off sequence returns to -1 with no
// click involved, and a click never changes that.
TEST(hoverpane_no_latch_t631rshover) {
    int hov = -1;
    hov = au::resHoverWord(hov, hit(au::ResHit::Node, 3));
    CHECK(hov == 3);
    hov = au::resHoverWord(hov, hit(au::ResHit::Node, 3));  // unchanged
    CHECK(hov == 3);
    hov = au::resHoverWord(hov, hit(au::ResHit::Node, 9));  // new disc
    CHECK(hov == 9);
    hov = au::resHoverWord(hov, hit(au::ResHit::None, -1));  // off-tree: the
    CHECK(hov == -1);                                        // 0xffff miss leg
    // a non-Node hit of ANY kind clears (the vendor miss leg has no kind test)
    hov = au::resHoverWord(4, hit(au::ResHit::RotLeft, -1));
    CHECK(hov == -1);
}
}  // namespace
