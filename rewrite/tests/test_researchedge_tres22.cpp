// SPDX-License-Identifier: GPL-3.0-or-later

// tRES2-2 — D43 RESEARCH ITEM 2: "when scrolling down, the lines to the
// previous technologies disappear (they should stay as the previous circles
// scroll off the screen), and it often draws extraneous lines going straight
// down that connect to the top of the circle."
//
// THE LAW (docs/re/_wip_tRES22.md T1..T5, raw capstone of
// work/ascend_restored.bin in work/tRES22_edge.asm / tRES22_proj.asm /
// tRES22_line.asm):
//  T3  The projection 0x53374 STORES a 16-bit word (0x533b4 `mov word[ebx],ax`)
//      and EVERY consumer reads it back SIGNED — `mov edx,[ebp+2*i+0x6b9]` /
//      `sar edx,0x10` (draw path 0x48327/0x4832f, node blit 0x48496..0x484a5,
//      hit sub 0x474fd/0x47503). A node projected above the window is a
//      NEGATIVE coordinate, not a wrapped +65xxx one.
//  T5a The edge gate is the 0x46d3c DRAW SCOPE only (outer 0x48566, per-prereq
//      0x48298) — there is NO on-screen visibility gate on an endpoint.
//  T5b Line primitive 0x5bf71 clips PER PIXEL to the window rect
//      (0x5bf81..0x5bfe7 clamp; the ONLY reject 0x5bffb tests rect degeneracy,
//      never the segment) — 0x5c006..0x5c015 keeps the RAW endpoints.
//  T1  Endpoints (this.x, this.y-27) -> (prereq.x, prereq.y+27)
//      (0x48353 `sub eax,0x1b` / 0x48334 `add edx,0x1b`).
// The pre-tRES2-2 port read the word UNSIGNED and skipped edges whose prereq
// endpoint was off-screen, producing exactly the two reported symptoms.
#include "ui/researchview.h"

#include <cmath>
#include <string>
#include <vector>

#include "game/research.h"
#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
namespace ag = ascend::game;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

ag::ResearchTree loadedTree() {
    std::string err;
    return ag::ResearchTree::loadFromFile(kRepo + "/extracted/ascend00/restree.txt",
                                          err);
}

au::ResPoint3 pt(int x, int y, bool legal = true) {
    au::ResPoint3 p;
    p.x = x;
    p.y = y;
    p.legal = legal;
    p.visible = legal;
    return p;
}
}  // namespace

// 1. THE PROJECTED WORD IS SIGNED (T3). A row the camera has scrolled above
//    the window projects to NEGATIVE y. Worked example (focal 320/tan15 =
//    1194.2562, vZ = 150 at rest posZ = -150, Z = radius 23 -> vZ = 173 max,
//    127 min): world Y=0 at camera posY=100 gives chop(1194.2562*(-100)/150 +
//    0.5) + 240 = -796 + 240 = -556. The UNSIGNED reading would be 64980.
TEST(researchedge_signed_word_tres22) {
    REQUIRE_DATA();
    auto tree = loadedTree();
    if (tree.mainCount() != 66) { CHECK(tree.mainCount() == 66); return; }
    const auto G = au::researchTreeGeometry(tree);
    std::vector<au::TechNode> nodes;
    for (int r = 0; r < 66; ++r) {
        au::TechNode nd;
        nd.row = r;
        nd.state = au::TechNodeState::Available;
        nodes.push_back(nd);
    }
    au::ResCam cam;
    cam.posY = 100.0;  // scrolled DOWN the tree (the user's scroll action)
    const auto c = au::researchNodeScreen(G, nodes, 0, 0, cam);
    // Every projected coordinate is in int16 range AND any row above the
    // window is NEGATIVE (the vendor's sar-16 read-back), never +65xxx.
    int negatives = 0;
    for (size_t i = 0; i < c.size(); ++i) {
        CHECK(c[i].x >= -32768 && c[i].x <= 32767);
        CHECK(c[i].y >= -32768 && c[i].y <= 32767);
        if (c[i].y < 46) negatives++;  // above the RESWIN top (Y0=46)
    }
    CHECK(negatives > 0);  // a scrolled tree MUST have off-top rows
    // The row at world Y=0 (depth-0 root) is the extreme case; compute it
    // independently of the geometry helper.
    const double focal = au::resFocal();
    double vY = double(G.world[0].y) - cam.posY;
    double vZ = double(G.world[0].x) * 0.0 + double(G.world[0].z) * 1.0 + 150.0;
    const int expectY = au::resVendorRound(focal * vY / vZ + 0.5) + 240;
    CHECK(expectY < 0);  // above the top edge in SIGNED space
    CHECK(c[0].y == expectY);
}

// 2. THE EDGE LAW (T1 + T5a): endpoints (cur.x, cur.y-27) -> (pre.x, pre.y+27);
//    the gate is legal&&legal (the 0x46d3c draw scope) and NOTHING else — an
//    endpoint far off-screen still draws.
TEST(researchedge_endpoint_and_gate_tres22) {
    const auto cur = pt(200, 300);
    const auto pre = pt(150, -556, /*legal=*/true);
    const auto e = au::resPrereqEdge(cur, pre);
    CHECK(e.draw);            // 0x48566 && 0x48298: scope only, NOT visibility
    CHECK(e.x0 == 200);
    CHECK(e.y0 == 300 - 27);  // 0x48353 sub eax,0x1b on the CURRENT node
    CHECK(e.x1 == 150);
    CHECK(e.y1 == -556 + 27);  // 0x48334 add edx,0x1b on the PREREQ
    // The defect shape: with the UNSIGNED reading the prereq end was +65011,
    // so the segment ran from the circle's top DOWNWARD. Assert the sign.
    CHECK(e.y1 < e.y0);  // runs UP toward the scrolled-off ancestor
    // A Blocked (out-of-scope) endpoint on either side kills the edge.
    CHECK(!au::resPrereqEdge(pt(1, 1, false), pre).draw);
    CHECK(!au::resPrereqEdge(cur, pt(1, 1, false)).draw);
}

// 3. THE LINE PRIMITIVE'S CLIP LAW (T5b, 0x5bf71 0x5bf81..0x5bfe7): the clamp
//    is max(rect.x0,0)/max(rect.y0,0) .. min(rect.x1,W-1)/min(rect.y1,H-1),
//    and the ONLY reject (0x5bffb) is RECT DEGENERACY — a segment whose
//    endpoint is far outside the window is never rejected, so the vendor keeps
//    drawing it up to the window edge. RESWIN rect 7,46-476,472
//    (extracted/ascend00/windows.txt NAME RESWIN) on the 640x480 surface.
TEST(researchedge_clip_law_tres22) {
    const au::ResClip c = au::resLineClipRect(7, 46, 476, 472, 640, 480);
    CHECK(c.lo_x == 7);
    CHECK(c.lo_y == 46);
    CHECK(c.hi_x == 476);
    CHECK(c.hi_y == 472);
    CHECK(!c.degenerate);
    // Clamp legs: rect origin below 0 clamps to 0; rect extent past W-1/H-1
    // clamps to W-1/H-1 (0x5bfba..0x5bfe7).
    const au::ResClip c2 = au::resLineClipRect(-40, -900, 900, 900, 640, 480);
    CHECK(c2.lo_x == 0 && c2.lo_y == 0);
    CHECK(c2.hi_x == 639 && c2.hi_y == 479);
    CHECK(!c2.degenerate);
    // Degeneracy is a PROPERTY OF THE RECT ONLY (0x5bfd9/0x5bfe9): an inverted
    // rect rejects; a segment far outside an upright rect does NOT.
    CHECK(au::resLineClipRect(300, 300, 100, 400, 640, 480).degenerate);
    CHECK(au::resLineClipRect(7, 472, 476, 46, 640, 480).degenerate);
}

// 4. SCROLL REGRESSION (the user's symptom, computed not screenshotted): with
//    the camera scrolled so an ANCESTOR projects above the window, the edge
//    from the visible child to that ancestor must (a) still be drawn and (b)
//    run UPWARD through the top edge, i.e. its y1 is negative and the segment
//    crosses the window top y=46. Under the pre-fix UNSIGNED reading y1 was
//    +65xxx (a stub running DOWN from the child's top) or the edge was skipped
//    entirely by the invented visibility gate.
TEST(researchedge_scrolled_line_survives_tres22) {
    REQUIRE_DATA();
    auto tree = loadedTree();
    if (tree.mainCount() != 66) { CHECK(tree.mainCount() == 66); return; }
    const auto G = au::researchTreeGeometry(tree);
    std::vector<au::TechNode> nodes;
    for (int r = 0; r < 66; ++r) {
        au::TechNode nd;
        nd.row = r;
        nd.state = au::TechNodeState::Available;
        nodes.push_back(nd);
    }
    au::ResCam cam;
    cam.posY = 100.0;
    const auto c = au::researchNodeScreen(G, nodes, 0, 0, cam);
    int surviving = 0, crossing = 0;
    for (size_t i = 0; i < nodes.size(); ++i) {
        for (int pr : tree.all()[nodes[i].row].prereqs) {
            if (pr < 0 || pr >= int(c.size())) continue;
            const auto e = au::resPrereqEdge(c[i], c[size_t(pr)]);
            if (!e.draw) continue;
            surviving++;
            // Runs from a visible end into an above-the-top end: the segment
            // must CROSS the window top edge (the vendor's clipped line).
            const bool childVisible = c[i].y >= 46 && c[i].y <= 472;
            const bool preAbove = e.y1 < 46;
            if (childVisible && preAbove) {
                crossing++;
                CHECK(e.y1 < e.y0);  // UP, never down (the defect was down)
            }
        }
    }
    CHECK(surviving > 0);   // edges are NOT skipped for being off-screen
    CHECK(crossing > 0);    // and at least one runs up through the top edge
}

// 5. WIRING PIN: the paint site uses the measured law (scope gate via
//    resPrereqEdge, endpoints from it) and keeps the RESWIN clip rect set
//    around the tree field (the 0x5bf71 window-rect clip).
TEST(researchedge_wiring_tres22) {
    REQUIRE_DATA();
    FILE* f = std::fopen((kRepo + "/rewrite/src/ui/ui.cpp").c_str(), "rb");
    CHECK(f != nullptr);
    if (!f) return;
    std::string ui;
    char buf[8192];
    size_t n;
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) ui.append(buf, n);
    std::fclose(f);
    CHECK(ui.find("resPrereqEdge(c, pc)") != std::string::npos);
    CHECK(ui.find("SDL_RenderDrawLine(ren, e.x0, e.y0, e.x1, e.y1)") !=
          std::string::npos);
    // The invented visibility gate must NOT come back.
    CHECK(ui.find("if (!centres[size_t(pr)].visible) continue;") ==
          std::string::npos);
    // The tree field stays clipped to the RESWIN rect (windows.txt 7,46-476,472
    // == SDL rect {7,46,470,427}).
    const auto at = ui.find("SDL_Rect clip{7, 46, 470, 427}");
    CHECK(at != std::string::npos);
    if (at != std::string::npos)
        CHECK(ui.find("SDL_RenderSetClipRect(ren, &clip)", at) !=
              std::string::npos);
    // The projected word is read back SIGNED (0x53374 store + sar-16 read).
    FILE* g =
        std::fopen((kRepo + "/rewrite/src/ui/researchview.cpp").c_str(), "rb");
    CHECK(g != nullptr);
    if (!g) return;
    std::string rv;
    while ((n = std::fread(buf, 1, sizeof(buf), g)) > 0) rv.append(buf, n);
    std::fclose(g);
    CHECK(rv.find("int16_t(v & 0xffff)") != std::string::npos);
    CHECK(rv.find("std::uint16_t(v & 0xffff)") == std::string::npos);
}
