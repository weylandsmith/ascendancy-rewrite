// tRESWINKEY-1 — the research window's msg-3 KEY ARMS (2026-12-18).
// Law docs/re/_wip_tRESWINKEY.md F0..F3 (vendor tree 0x47aa1, arms
// 0x479e1/0x47a1c/0x47a53/0x47a7a, pump legs 0x47cac/0x47cf4):
//  * [win+0xe3] is camera POSITION Y (tRS-SC); the key arms write the
//    sentinels -100.0f (Kp7/HOME 0x47, Kp9/PGUP 0x49) and +1.0e6
//    (Kp1/END 0x4f, Kp3/PGDN 0x51 — 0x49742400 == 1000000.0f, the earlier
//    "1e15/994684" prose was a decode slip) which the per-paint clamp
//    0x47ef1..0x47fbd saturates to the frontier's Y extent: scroll to top /
//    bottom.
//  * [0x9f108] is the PUMP DELTA SCALE: '-' (AT 0x0c) v*=0.8 while v>0.1,
//    '=' (0x0d) v*=1.25 while v<10.0 — constants MEASURED at the runtime
//    pool the fixup-patched immediates point at (scripts/tRESWINKEY_f4.py,
//    40/40 saves; HI f32 10.0, MULT_UP 1.25, LO 0.1, MULT_DOWN 0.8). The
//    scale multiplies BOTH pump legs (0x47cac rot +-3.0, 0x47cf4 scroll
//    +-1.0); default measured 1.0 EXACT 40/40.
#include "harness.h"
#include "ui/researchview.h"

#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

namespace au = ascend::ui;
using au::ResearchGeom;
using au::ResWorld;
using au::TechNode;
using au::TechNodeState;

namespace {
ResearchGeom fixtureGeom(std::vector<TechNode>& nodes) {
    ResearchGeom G;
    G.depth = {0, 0, 1, 1, 2, 2};
    G.slot = {0, 1, 0, 1, 0, 1};
    G.esi = 3;
    G.C = {2, 2, 2};
    G.world.resize(6);
    for (int r = 0; r < 6; ++r) {
        G.world[size_t(r)].x = (r & 1) ? 23.0f : 4.0f;
        G.world[size_t(r)].y = float(15 * r);
        G.world[size_t(r)].z = (r & 1) ? -4.0f : 23.0f;
        TechNode nd;
        nd.row = r;
        nd.state = TechNodeState::Available;
        nodes.push_back(nd);
    }
    return G;
}
}  // namespace

TEST(pump_scale_step_law_tRESWINKEY) {
    // 0x479e1 ('-'): guard v > 0.1 THEN multiply 0.8; 0x47a1c ('='): guard
    // v < 10.0 THEN multiply 1.25 (guards evaluated BEFORE the multiply,
    // verbatim). tCOSPUMPSCALE-1: the law lives in ui/pumpscale.h now — the
    // SAME arms exist on the cosmos (0x275b0/0x275e4) and system-view
    // (0x1af85/0x1afb5) handlers with IDENTICAL measured constants, on ONE
    // global (scripts/tCOSPUMPSCALE_f4.py, 40/40 saves).
    CHECK(au::pumpScale() == 1.0);  // measured default 40/40 saves
    CHECK(au::pumpScaleStep(1.0, false) == 0.8);
    CHECK(au::pumpScaleStep(1.0, true) == 1.25);
    // Guard edges: at the bound the multiply SKIPS (jbe/jae taken).
    CHECK(au::pumpScaleStep(0.1, false) == 0.1);
    CHECK(au::pumpScaleStep(0.05, false) == 0.05);
    CHECK(au::pumpScaleStep(10.0, true) == 10.0);
    CHECK(au::pumpScaleStep(20.0, true) == 20.0);
    // Reachable extremes from the 1.0 default (repeated presses). The guard
    // is evaluated BEFORE the multiply (fld;fcomp;jbe/fld;fmul verbatim), so
    // the last press can CROSS the bound: finer floor = 0.8^11 (the press
    // from 0.8^10=0.10737>0.1 fires, the next is skipped); coarser ceiling
    // = 1.25^11 (the press from 1.25^10=9.3132<10 fires).
    double v = 1.0;
    for (int i = 0; i < 40; ++i) v = au::pumpScaleStep(v, false);
    CHECK(v > 0.0858 && v < 0.0860);  // 0.8^11 = 0.08589934592
    v = 1.0;
    for (int i = 0; i < 40; ++i) v = au::pumpScaleStep(v, true);
    CHECK(v > 11.64 && v < 11.65);    // 1.25^11 = 11.640625
}

TEST(pump_scale_scales_both_legs_tRESWINKEY) {
    // 0x47cac fmul [0x9f108] on the +-3.0 rot delta; 0x47cf4 fmul on the
    // +-1.0 scroll delta — BOTH legs, not just the scroll. tCOSPUMPSCALE-1:
    // the scale is the ONE global (vendor ds:0x9f108), not a ResCam member;
    // PumpScaleScope restores it so sibling tests see the measured default.
    au::PumpScaleScope scope(2.0);
    au::ResCam c;
    c.pressRot(false);
    c.pressMove(false);
    c.tick();
    CHECK(c.yawDeg == 6.0);    // 3.0 * 2.0
    CHECK(c.posY == -2.0);     // 1.0 * 2.0 (move pair A = -1)
    au::pumpScale() = 0.5;
    c.tick();
    CHECK(c.yawDeg == 7.5);
    CHECK(c.posY == -2.5);
    // Default scale leaves the tRS-SC pace EXACTLY (regression guard).
    au::pumpScale() = 1.0;
    au::ResCam d;
    d.pressMove(false);
    d.tick();
    CHECK(d.posY == -1.0);
}

TEST(scroll_to_end_sentinels_clamp_tRESWINKEY) {
    // The arms write the sentinels; the clamp (0x47ef1..0x47fbd, runs every
    // paint) turns them into top/bottom. Fixture Y-extent [0, 75].
    std::vector<TechNode> nodes;
    const auto G = fixtureGeom(nodes);
    CHECK(au::ResCam::kScrollToTop == -100.0);      // 0xc2c80000
    CHECK(au::ResCam::kScrollToBottom == 1000000.0);  // 0x49742400
    CHECK(au::resClampPosY(G, nodes, au::ResCam::kScrollToTop) == 0.0);
    CHECK(au::resClampPosY(G, nodes, au::ResCam::kScrollToBottom) == 75.0);
    // Top/bottom must agree with a deep manual scroll (the sentinels are
    // saturating, not a different law).
    CHECK(au::resClampPosY(G, nodes, -1e9) ==
          au::resClampPosY(G, nodes, au::ResCam::kScrollToTop));
    CHECK(au::resClampPosY(G, nodes, 1e9) ==
          au::resClampPosY(G, nodes, au::ResCam::kScrollToBottom));
}

TEST(key_arms_wired_tRESWINKEY) {
    // Source law (anchor on statements, comments excluded — tESC-1/tSPEC-1):
    // the key handler writes the sentinels through resClampPosY and steps
    // pumpScale through resPumpScaleStep, gated on the research screen.
    FILE* f = fopen("src/ui/ui.cpp", "rb");
    if (!f) f = fopen("../src/ui/ui.cpp", "rb");
    if (!f) f = fopen("rewrite/src/ui/ui.cpp", "rb");
    CHECK(f != nullptr);
    if (!f) return;
    std::string src;
    {
        fseek(f, 0, SEEK_END);
        const long n = ftell(f);
        fseek(f, 0, SEEK_SET);
        src.resize(size_t(n > 0 ? n : 0));
        if (n > 0 && fread(src.data(), 1, size_t(n), f) != size_t(n))
            src.clear();
    }
    fclose(f);
    for (const char* needle :
         {"screen == kScreenResearch &&",
          "ResCam::kScrollToTop",
          "ResCam::kScrollToBottom",
          "resClampPosY(g, nds, resCam.posY)",
          "pumpScaleStep(pumpScale(), coarser)",
          "SDLK_KP_7", "SDLK_KP_9", "SDLK_KP_1", "SDLK_KP_3"}) {
        const size_t at = src.find(needle);
        CHECK(at != std::string::npos);
        if (at == std::string::npos) return;
        const size_t bol = src.rfind('\n', at);
        const std::string line = src.substr(bol + 1, at - bol - 1);
        CHECK(line.find("//") == std::string::npos);  // statement, not comment
    }
}
