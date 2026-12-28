// SPDX-License-Identifier: GPL-3.0-or-later
// tP14-HOTFACE — THE SYSTEM-CONSOLE HOT-FACE LAW.
// docs/re/_wip_tP14PANEPIC.md F7/F8/F9 (40-frame census of the t338 capture
// work/r1/dbg-t338-20261107-224027, every console rect, palette-indexed
// against extracted/ascend01/data/game.pal).
//
// THE LAW (F9.1/F9.2): the console button UNDER THE POINTER repaints its
// SHAPEFRAME through the vendor's palette-TRANSLATION blitter so the face's
// well index 242 renders as palette 150 (navy (12,32,48) -> teal (16,69,77)).
// Byte-diff of the same rect cold->hot with the pane list held pixel-identical
// (frames 12_precheck -> 13_ewc0, both 912 green list px): 1127 of 2170 px
// change and EVERY change is 242 -> 150 (1025 px) plus the 102-px mouse-arrow
// bitmap; every other index in the face is byte-identical. hot->hot across an
// intervening mode switch (13 -> 33) is 0 px changed.
//
// IT IS NOT A PRESSED / PANE-MODE FACE (this refutes the task premise, F9.1).
// Exactly one rect is warm in every frame and it is always the rect containing
// the parked pointer: 13 (513,118) My^Items, 15 (591,118) Other^Items, 29
// (486,418) BATROTLEFT, 31 (533,410) BATZOOMIN, 45/47/49 Pass/Auto/Repeat in
// turn, 27/28 (572,418) TOGGRID. Decisive against a mode-keyed face: frames
// 25-32/39-40/43-44 hold pane mode 4 (the list is EMPTY at Icarus, whose three
// orbits are all the player's, so mode 4 has nothing to list; mode 1 there
// paints 912 green list px) with the pointer OFF the pane, and BOTH pane
// buttons are COLD. Decisive against a pressed-state face: BATROTLEFT (msg 50)
// and BATZOOMIN (msg 54) are momentary hold-axis buttons with no displayable
// state, and xsend leaves no button held — the face is warm ~60 s after the
// click, purely from where the pointer rests.
//
// A TYPE-25 toggle that is ON takes the OTHER hot arm: TOGGRID (BUTTONSTATE 1)
// is maroon idx 80 (89,24,56) 730 px cold in every frame whose pointer is
// elsewhere and idx 202 (77,60,85) 660 px in the only two frames whose pointer
// is inside its rect (27/28) — 0x31a30's `[win+0xab] == -1` arm, which remaps
// through [pal_base+0xf2] = 0xca instead of 0x96. OFF+hover is UNWITNESSED
// (both toggles were ON all session).
//
// EVIDENCE-ROLE: TRIGGER = the generic mouse-over dispatch 0x317d4
// (DAT_0007d35e == [win+0x41], the window-under-mouse global; every console
// button is its own windows.txt record, so exactly one is under the pointer).
// PRESENTATION = FUN_00031a30's remap blit FUN_0005cf77/0x5cf96; cold arm
// FUN_000317bc plain blit FUN_0005caac. Same widget family as the ship-design
// tab hover (_wip_t631SHIPBUILD2R2 F4/F5) and the t425c toggle-ON swap.
//
// LIVE WITNESS (not pinned here — capture, not unit-testable): scripts/
// tP14HOTFACE_witness.sh (WARP-only steps, so the pane mode never changes) +
// scripts/tP14HOTFACE_census.py. Port vs vendor well-pixel counts over the
// 70x31 Other^Items rect: cold navy 1476 = vendor 1476 EXACT; hot teal 1476 vs
// vendor 1383 (the 93-px difference is the mouse-arrow bitmap, whose bbox
// 590,117..601,132 sits inside the vendor's rect and which the port draws as a
// real cursor instead). TogGrid ON: cold maroon 730 = vendor 730 EXACT, hot
// purple 730 vs 660 (same arrow overlap).
#include "harness.h"
#include "ui/mapchrome.h"  // kToggleWellIdx / kToggleWellOnIdx (t425c)
#include "ui/sysview.h"

#include <fstream>
#include <string>

namespace {
namespace au = ascend::ui;

std::string readRepo(const char* rel) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/" + rel,
                    std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(f)),
                       std::istreambuf_iterator<char>());
}
}  // namespace

// P1 — the three well indices the law names are what game.pal says they are
// (6->8 bit conversion vendor-rounds: round(v*255/63)).
TEST(hotface_well_indices_match_game_pal_tp14hotface) {
    REQUIRE_DATA();
    const std::string pal = readRepo("extracted/ascend01/data/game.pal");
    CHECK(pal.size() == 768);
    if (pal.size() != 768) return;
    auto rgb = [&](int i) {
        return std::array<int, 3>{
            (uint8_t(pal[i * 3]) << 2) | (uint8_t(pal[i * 3]) >> 4),
            (uint8_t(pal[i * 3 + 1]) << 2) | (uint8_t(pal[i * 3 + 1]) >> 4),
            (uint8_t(pal[i * 3 + 2]) << 2) | (uint8_t(pal[i * 3 + 2]) >> 4)};
    };
    const auto navy = rgb(au::kToggleWellIdx);
    CHECK(navy[0] == 12 && navy[1] == 32 && navy[2] == 48);
    const auto teal = rgb(au::kSysCtlWellHotIdx);      // F9.2 hot well
    CHECK(teal[0] == 16 && teal[1] == 69 && teal[2] == 77);
    const auto onHot = rgb(au::kSysCtlWellOnHotIdx);   // F9.2 toggle-ON hot
    CHECK(onHot[0] == 77 && onHot[1] == 60 && onHot[2] == 85);
    // The cold toggle-ON well stays maroon idx 80 (t425c) — the hot arm
    // REPLACES it, it does not add a third state to the cold path.
    const auto on = rgb(au::kToggleWellOnIdx);
    CHECK(on[0] == 89 && on[1] == 24 && on[2] == 56);
}

// P2 — GEOMETRY: the hot test is a per-control rect test, and the two painted
// control sets are DISJOINT (object mode paints My^Items/Other^Items, ship
// detail paints W/S/Z/I), so at most ONE painted control can ever be hot — the
// vendor's one-warm-rect-per-frame census result (F9.1) falls out of the
// geometry rather than needing a mode test.
TEST(hotface_painted_control_sets_are_disjoint_tp14hotface) {
    // The spans the vendor overlaps: W/S/Z/I sit INSIDE the My/Other spans
    // (windows.txt file order; last-match-wins hit law, t264).
    CHECK(au::inRect(au::kSysCtl[int(au::SysCtl::MyItems)].rect,
                     {int(au::kSysCtl[int(au::SysCtl::W)].rect.x0) + 1, 118}));
    CHECK(au::inRect(au::kSysCtl[int(au::SysCtl::OtherItems)].rect,
                     {int(au::kSysCtl[int(au::SysCtl::I)].rect.x0) + 1, 118}));
    // Object mode paints the two wide controls and skips the four narrow ones
    // (ui.cpp: `ctl == W || S || Z || I -> continue` before blitFace, with the
    // wide composite covering their spans); ship detail paints the four narrow
    // ones and suppresses the BatControlWnd wide pair (sysCtlSuppressedInDetail).
    // So the painted set is {MyItems, OtherItems} XOR {W,S,Z,I} per mode.
    CHECK(au::sysCtlSuppressedInDetail(
        au::kSysCtl[int(au::SysCtl::MyItems)].parent));
    // ... and in that same detail mode the narrow tabs paint (the ship-context
    // branch runs BEFORE the suppression test), so no mode paints both.
    // Rects must not overlap ACROSS that boundary: narrow rects lie inside the
    // wide rects, which is exactly why the two sets are mutually exclusive.
    for (auto narrow : {au::SysCtl::W, au::SysCtl::S, au::SysCtl::Z,
                        au::SysCtl::I}) {
        const auto& nr = au::kSysCtl[int(narrow)].rect;
        const bool inWide =
            au::inRect(au::kSysCtl[int(au::SysCtl::MyItems)].rect,
                       {nr.x0, nr.y0}) ||
            au::inRect(au::kSysCtl[int(au::SysCtl::OtherItems)].rect,
                       {nr.x0, nr.y0});
        CHECK(inWide);
    }
    // The BatModeWnd row (rotate/zoom/grid/elevation/abandon/recenter) never
    // overlaps the BatControlWnd rows, so those controls can never share a hot
    // point with the pane buttons.
    for (int i = 0; i < au::kSysCtlCount; ++i) {
        if (au::kSysCtl[i].parent != au::SysCtlParent::kBatMode) continue;
        for (int j = 0; j < au::kSysCtlCount; ++j) {
            if (au::kSysCtl[j].parent != au::SysCtlParent::kBatControl)
                continue;
            const auto& a = au::kSysCtl[i].rect;
            const auto& b = au::kSysCtl[j].rect;
            const bool overlap = a.x0 <= b.x1 && b.x0 <= a.x1 &&
                                 a.y0 <= b.y1 && b.y0 <= a.y1;
            CHECK(!overlap);
        }
    }
}

// P3 — WIRING: the console paint leg reads the pointer and swaps the well via
// blitShapePalSwap, with the toggle-ON hot index on the TYPE-25 pair; and the
// predicate is the POINTER, not the pane mode (the refuted premise must stay
// out of the code path).
TEST(hotface_paint_wiring_is_pointer_keyed_tp14hotface) {
    REQUIRE_DATA();
    const std::string ui = readRepo("rewrite/src/ui/ui.cpp");
    const size_t leg = ui.find("tP14-HOTFACE: the pointer position for the");
    CHECK(leg != std::string::npos);
    if (leg == std::string::npos) return;
    const std::string seg = ui.substr(leg, 2600);
    CHECK(seg.find("SDL_GetMouseState(&hfmx, &hfmy)") != std::string::npos);
    CHECK(seg.find("inRect(kSysCtl[int(c)].rect, Pt{hfmx, hfmy})") !=
          std::string::npos);
    CHECK(seg.find("kSysCtlWellHotIdx") != std::string::npos);
    CHECK(seg.find("kSysCtlWellOnHotIdx") != std::string::npos);
    CHECK(seg.find("blitShapePalSwap(") != std::string::npos);
    // THE REFUTED PREMISE STAYS REFUTED: nothing in the hot-face predicate may
    // key off the pane mode (F9.1 frames 25-32/39-40/43-44).
    CHECK(seg.find("sysPaneMode") == std::string::npos);
    // The wide-row composite frame blit takes the same swap (F9.3: cold navy
    // 1476 -> hot 0 over the Other rect). Anchor on the F9.3 comment, not the
    // older tSYSSCR-1 composite comment that also mentions "k9 frame".
    const size_t comp = ui.find("F9.3: when the pointer is inside this");
    CHECK(comp != std::string::npos);
    if (comp != std::string::npos)
        CHECK(ui.substr(comp, 1200).find("kSysCtlWellHotIdx") !=
              std::string::npos);
}
