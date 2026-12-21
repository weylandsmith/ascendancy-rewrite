// SPDX-License-Identifier: GPL-3.0-or-later

// tP9-SHIPBUILD-B2 pins — the design screen's MIDDLE-TOP box shows the
// SELECTED device (art + name). Law: rewrite/src/ui/shipdesign.h
// "THE SELECTED-DEVICE BOX" block; working notes docs/re/_wip_tP9SHIPB2.md
// W1..W7 (vendor paint FUN_0004e6fc block 0x4e940..0x4ea3c).
//   1. The box rect is the vendor's 0x4e96a struct {0x13b,7,0x1dc,0x69}.
//   2. The icon anchor is (x0 + ((x1-x0)>>1), y0 + 0x3a) — the 0x4e9a0/0x4e9ab
//      args, NOT the rect centre (the two differ for any bbox that is not
//      symmetric about its own origin; gizmo 28's bbox -33,-33..34,15 lands
//      the ink at x 362..429 y 32..80, which is what the t688 witness measures
//      at 362.8..431.4 / 30.8..79.4).
//   3. The name line is centred on the box (x = x0 + (w_box - w)/2) and sits
//      at y0+3 (ebx=3 at 0x4ea1c, the same arg the tSTYLEBLOCK-calibrated
//      readout call passes at 0x4ec66).
//   4. The fill palette is 0xf2 (the 0x4e983 push), which converts to
//      (12,32,48) — the exact colour the witness measures over 81.4% of the box.
//   5. Wiring pin: the ui.cpp paint site draws fill + icon + name under the
//      [win+0xbb] != -1 predicate and no longer leaves the box empty.
#include <cstdio>
#include <string>

#include "ui/shipdesign.h"
#include "harness.h"

namespace {
namespace au = ascend::ui;

std::string readFile(const std::string& p) {
    std::FILE* f = std::fopen(p.c_str(), "rb");
    if (!f) return {};
    std::string s;
    char buf[4096];
    size_t n;
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) s.append(buf, n);
    std::fclose(f);
    return s;
}
}  // namespace

TEST(seldevice_tp9shipb2) {
    // 1. THE RECT (0x4e96a..0x4e97e: ebx=0x484f8 handle, ecx=0x13b, esi=7,
    // edi=0x1dc, eax=0x69 into the struct at [ebp+0x32]).
    CHECK(au::kSelDeviceBox.x0 == 0x13b);
    CHECK(au::kSelDeviceBox.y0 == 7);
    CHECK(au::kSelDeviceBox.x1 == 0x1dc);
    CHECK(au::kSelDeviceBox.y1 == 0x69);
    // 2. THE ANCHOR args.
    CHECK(au::kSelDeviceIconDx == ((au::kSelDeviceBox.x1 -
                                    au::kSelDeviceBox.x0) >> 1));
    CHECK(au::kSelDeviceIconDx == 80);
    CHECK(au::kSelDeviceIconDy == 0x3a);
    // Witness cross-check (docs/re/_wip_tP9SHIPB2.md W6): gizmo 28's record
    // bbox is L=-33 T=-33 R=34 B=15, so the ink lands at 362..429 x 32..80.
    const int l = -33, t = -33, r = 34, b = 15;
    CHECK(au::kSelDeviceBox.x0 + au::kSelDeviceIconDx + l == 362);
    CHECK(au::kSelDeviceBox.x0 + au::kSelDeviceIconDx + r == 429);
    CHECK(au::kSelDeviceBox.y0 + au::kSelDeviceIconDy + t == 32);
    CHECK(au::kSelDeviceBox.y0 + au::kSelDeviceIconDy + b == 80);
    // HONEST SCOPE OF THE WITNESS (docs/re/_wip_tP9SHIPB2.md W6): gizmo 28's
    // bbox is near-symmetric (L=-33 R=34 -> bbox centre +0.5; T=-33 B=15 ->
    // -9), so THREE placement hypotheses coincide for this record and the
    // witness cannot separate them:
    //   A  the vendor's anchor law  anchor (x0+80, y0+58)=(395,65), ink =
    //      anchor+bbox.TL = (362,32) -> ink box 362..429 x 32..80
    //   B  centre the sprite in the box: (315+(162-68)/2, 7+(99-49)/2)
    //      = (362, 32)  -> IDENTICAL
    //   C  put the bbox CENTRE on the rect centre: anchor = (395.5-0.5,
    //      56-(-9)) = (395, 65) -> IDENTICAL
    // The witness measures 362.8..431.4 x 30.8..79.4, agreeing with all three.
    // So the witness CONFIRMS the predicted ink box but does not pick the
    // hypothesis; the STATIC law A is primary (0x4e9a0 arg4 = (x1-x0)>>1 and
    // 0x4e9ab arg5 = 0x3a are explicit immediates, and 0x5caac adds the rect
    // corner then the record bbox) and is what the port implements. B and C are
    // recorded as indistinguishable alternatives, not as the law. The next
    // gizmo whose bbox is asymmetric in y discriminates them.
    const int boxW = au::kSelDeviceBox.x1 - au::kSelDeviceBox.x0 + 1;  // 162
    const int boxH = au::kSelDeviceBox.y1 - au::kSelDeviceBox.y0 + 1;  // 99
    const int sW = r - l + 1, sH = b - t + 1;
    CHECK(au::kSelDeviceBox.x0 + au::kSelDeviceIconDx + l ==
          au::kSelDeviceBox.x0 + (boxW - sW) / 2);   // A == B for THIS record
    CHECK(au::kSelDeviceBox.y0 + au::kSelDeviceIconDy + t ==
          au::kSelDeviceBox.y0 + (boxH - sH) / 2);   // A == B for THIS record
    // An ASYMMETRIC bbox is what separates them: with L=0, T=0 (bbox origin at
    // its top-left) the anchor law pins the ink to (395,65) while centring
    // would give (362,32) — 33 px apart. The laws are NOT interchangeable.
    CHECK(au::kSelDeviceBox.x0 + au::kSelDeviceIconDx !=
          au::kSelDeviceBox.x0 + (boxW - sW) / 2);
    CHECK(au::kSelDeviceBox.y0 + au::kSelDeviceIconDy !=
          au::kSelDeviceBox.y0 + (boxH - sH) / 2);
    // 3. THE NAME LINE: centred, y = y0 + 3. The box interior width x1-x0 is
    // ODD (161), so the vendor's integer halving loses a pixel — pin the
    // exact values rather than a parity-free identity.
    CHECK(au::selDeviceNameX(0) == 315 + 161 / 2);   // 395 (the box centre)
    const int wA = 60, wB = 90;
    CHECK(au::selDeviceNameX(wA) == 315 + (161 - wA) / 2);  // 365
    CHECK(au::selDeviceNameX(wB) == 315 + (161 - wB) / 2);  // 350
    CHECK(au::kSelDeviceNameY == 10);  // 7 + ebx(3)
    // 4. THE FILL PALETTE.
    CHECK(au::kSelDeviceFillPal == 0xf2);
}

TEST(seldevice_tp9shipb2_wiring) {
    const std::string ui = readFile(std::string(ASCENDANCY_SOURCE_DIR) +
                                    "/rewrite/src/ui/ui.cpp");
    CHECK(!ui.empty());
    // The paint site exists and is gated on the selection predicate.
    CHECK(ui.find("kSelDeviceBox") != std::string::npos);
    CHECK(ui.find("kSelDeviceFillPal") != std::string::npos);
    CHECK(ui.find("kSelDeviceIconDx") != std::string::npos);
    CHECK(ui.find("kSelDeviceIconDy") != std::string::npos);
    CHECK(ui.find("selDeviceNameX(") != std::string::npos);
    CHECK(ui.find("kSelDeviceNameY") != std::string::npos);
    // The predicate: draws only when a gizmo is selected (the 0x4e95d leg).
    CHECK(ui.find("if (designSelGizmo >= 0 && designSelGizmo < int(gizmoLib.count()))") !=
          std::string::npos);
    // PAINT ORDER: this leg sits between the grid loop and the drydock leg
    // (vendor order 0x4e93b -> 0x4e940 -> 0x4ea3f).
    const size_t sel = ui.find("tP9-SHIPBUILD-B2 THE SELECTED-DEVICE BOX");
    const size_t dry = ui.find("THE DRYDOCK VIEWPORT");
    const size_t grid = ui.find("THE HULL GRID (tSHIPYARD-3 geometry");
    CHECK(sel != std::string::npos && dry != std::string::npos &&
          grid != std::string::npos);
    CHECK(grid < sel && sel < dry);
    // The blit is clipped to the box (the vendor brackets the leg with
    // 0x55208 set / 0x55240 restore).
    const size_t clip = ui.find("SDL_RenderSetClipRect(ren, &box);", sel);
    CHECK(clip != std::string::npos && clip < dry);
}
