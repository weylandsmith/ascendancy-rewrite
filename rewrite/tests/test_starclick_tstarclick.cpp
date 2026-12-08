// SPDX-License-Identifier: GPL-3.0-or-later

// tSTARCLICK (D38 item 6) — STATUS-ROW SUN/PLANET CLICK SPLIT pins.
// LAW (docs/re/_wip_tSTARCLICK.md F1/F7/F10): the vendor planets-list row
// click is KIND-TYPED (fn 0x51cc7 msg-0x1c01 arm 0x51f3b; the clicked item's
// kind byte [item+0x58] indexes the 5-dword table stored inline at restored
// file 0x51cb0..0x51cc4): kinds 1/2/3 -> 0x51fb5 (DAT_43508 := item, RING-A
// STATE 17 = planet screen); kind 4 -> 0x51ff6 (DAT_43504 := item — the SAME
// selected-star datum the galaxy-map star-click fn 0x28e70 stores, t308
// witnessed — then RING-A STATE 16 = SYSTEM screen); kind 5 -> 0x52037
// (STATE 3). help planet.txt info12 ln 288-292: "click on either the planet
// or the star to go directly to them".
// The vendor per-item hit rects are runtime-built (fn 0x56890 reads
// [win+0x67]) and NOT statically readable, so the port splits at the MEASURED
// sun-art bbox (t427 F5/F6 warm-pixel bbox x16..145, y rowTop+2..rowTop+127).
// STRICT RULE: only the measured sun bbox routes to the system screen; every
// other row point keeps the pre-existing planet route (t406).
// No vendor data is read: no REQUIRE_DATA() needed (t403 guard census).
#include "ui/statuslist.h"

#include <fstream>
#include <string>

#include "harness.h"

namespace {
namespace au = ascend::ui;
constexpr int kTop = au::kStatusRowsTop;  // 57 (t417b F3)
}  // namespace

// The measured sun bbox per row: x 16..145, y rowTop+2..rowTop+127.
TEST(starclick_sun_bbox_tstarclick) {
    // Row 0 (top 57): sun spans y 59..184, x 16..145.
    CHECK(au::statusSunHit(au::Pt{80, kTop + 64}, kTop));    // sun centre
    CHECK(au::statusSunHit(au::Pt{16, kTop + 2}, kTop));     // corner in
    CHECK(au::statusSunHit(au::Pt{145, kTop + 127}, kTop));  // corner in
    CHECK(!au::statusSunHit(au::Pt{15, kTop + 64}, kTop));   // left of art
    CHECK(!au::statusSunHit(au::Pt{146, kTop + 64}, kTop));  // right of art
    CHECK(!au::statusSunHit(au::Pt{80, kTop + 1}, kTop));    // above art
    CHECK(!au::statusSunHit(au::Pt{80, kTop + 128}, kTop));  // below art
    // Row 1 (top 57+141=198): the bbox MOVES with the row.
    CHECK(au::statusSunHit(au::Pt{80, kTop + 141 + 64}, kTop + 141));
    CHECK(!au::statusSunHit(au::Pt{80, kTop + 141 + 64}, kTop));
    // The PLANET sphere centre (215, row+53, t427 measured) is NOT the sun:
    // the planet leg keeps the t406 planet-view route.
    CHECK(!au::statusSunHit(au::Pt{au::kStatusPlanetCx, kTop + au::kStatusPlanetCy},
                            kTop));
    // The t405 witness click (580,60) and the t427 row click (300,100) are
    // RIGHT of the sun bbox -> both keep the planet route (witnesses stand).
    CHECK(!au::statusSunHit(au::Pt{580, 60}, kTop));
    CHECK(!au::statusSunHit(au::Pt{300, 100}, kTop));
}

// The sun hit is STILL a Row hit for the unified hit-map (the split happens
// INSIDE the row branch in ui.cpp; arrows/scroll-column precedence intact).
TEST(starclick_row_hitmap_intact_tstarclick) {
    using H = au::StatusHit;
    const auto h = au::statusHitFor(au::Pt{80, kTop + 64}, kTop);
    CHECK(h.kind == H::Row && h.row == 0);
    CHECK(au::statusHitFor(au::Pt{628, 60}, kTop).kind == H::ArrowUp);
    CHECK(au::statusHitFor(au::Pt{628, 200}, kTop).kind == H::None);
}

// WIRING: ui.cpp's status-row branch splits on statusSunHit BEFORE the t406
// planet route, and the sun leg pushes kScreenSystemView (state 16) with the
// selected-star datum set (the DAT_43504 analog, vendor 0x51ff6 arm).
TEST(starclick_wiring_tstarclick) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) +
                    "/rewrite/src/ui/ui.cpp");
    std::string src((std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());
    CHECK(!f.fail());
    const size_t split = src.find("if (statusSunHit(p, rowTop))");
    CHECK(split != std::string::npos);
    if (split == std::string::npos) return;
    // tSYS2-HOVER-PORT widened 700->800: the entry-reset line
    // `sysHover = SysHover{}` inserted in the sun leg pushed the else past
    // the old window (else now at ~753); the pin's INTENT (the planet leg
    // survives inside the else of THIS row branch) is unchanged.
    const std::string blk = src.substr(split, 800);
    // Sun leg: selected := row's star, push state 16, and the vendor-arm
    // citation string.
    CHECK(blk.find("selected = key.star;") != std::string::npos);
    CHECK(blk.find("stack.push(kScreenSystemView)") != std::string::npos);
    // The printf is split across two string literals ("... system view "
    // "(state 16)"), so match both fragments.
    CHECK(blk.find("ui status sun") != std::string::npos);
    CHECK(blk.find("(state 16)") != std::string::npos);
    // The planet leg (t406) survives INSIDE the else: push(kScreenPlanet)
    // appears after the split inside the window.
    CHECK(blk.find("else") != std::string::npos);
    const size_t planetLeg = src.find("stack.push(kScreenPlanet);  // t410",
                                      split);
    CHECK(planetLeg != std::string::npos);
    CHECK(planetLeg - split < 2500);  // same row branch, not a distant site
}
