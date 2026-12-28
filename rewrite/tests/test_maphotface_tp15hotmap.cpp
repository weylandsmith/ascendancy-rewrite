// SPDX-License-Identifier: GPL-3.0-or-later
// tP15-HOTFACE-MAP — THE STRATEGIC-MAP CONTROL ROW'S HOT FACE.
// Law source: docs/re/_wip_tP15HOTMAP.md F13..F16 plus
// docs/re/_wip_tP14PANEPIC.md F7..F12 (the system-console half of the SAME
// widget law). The vendor's paint pair FUN_000317bc (cold, plain blit
// FUN_0005caac) / FUN_00031a30 (hot, remap blit FUN_0005cf77/0x5cf96 through
// slot [pal_base+0xf2]) is the GENERIC widget vtable pair, dispatched by the
// mouse-over test at 0x317d4 (DAT_0007d35e == [win+0x41]). Every control in
// windows.txt is its own record, so the row on the strategic map
// (COSMOSWnd children ROTRIGHT..TOGCOLONIES, windows.txt ln223-400) is governed
// by it exactly like the system console — TRIGGER = the pointer, never a mode.
//
// THE NEW MEASUREMENT (F14, direct witness):
// work/r1/dbg-t434b-a1-20261120-034442 session.log `03:46:31 xsend click 572
// 418` lands inside TOGSHIPS' rect (557,403-587,433); frame
// 09_map_baseline.png -> 10_ships_screen.png diffs 1018 px, of which 739 are
// inside that rect and 279 in the field at x<470 where the ship-marker greens
// (35/33/24 px of three greens) go to ZERO — the click was consumed as a layer
// toggle, so TOGSHIPS is OFF in frame 10. Its face reads idx150 teal 637 px
// where frame 09 read idx80 maroon 708 px, and the pure-white mouse arrow
// appears inside the rect at (573,421)-(577,425) (15 px; ZERO white px in that
// band in frame 09). So:
//   cold ON  -> well renders idx 80 maroon   (t425c 900/900 + F11 + F14)
//   cold OFF -> well renders idx 242 navy    (t425c + F11 + F14)
//   hot  ON  -> well renders idx 202 purple  (t338 f27/28 TOGGRID, F9.2)
//   hot  OFF -> well renders idx 150 teal    (F14 — DIRECT, was [inferred])
// The teal in frame 10 cannot be the OFF face: the same frame's un-hovered
// TOGEMPIRE (BUTTONSTATE 0) reads navy 705 / teal 0.
//
// UNWITNESSED, stated plainly (F16): no frame in the 4241-PNG corpus holds a
// MAP-screen spin/zoom control, NEXTTURN or NEXTTURNCONT under the pointer.
// The sweep's 136 raw teal/purple hits in those rects are all system-view
// frames (the console's Pass/Repeat/Auto row sits inside the NEXTTURN /
// NEXTTURNCONT rects and the console's own art fills the CENTERHOLO rect) — the
// same-coordinate trap F12 recorded. Their hot face is a CLASS transfer from
// the witnessed rows (TYPE 0: t338 f29/f31 BATROTLEFT/BATZOOMIN -> teal;
// TYPE 25 OFF: F14 -> teal; TYPE 25 ON: t338 f27/28 -> purple), not a direct
// witness. NEXTTURNCONT is TYPE 25 with BUTTONSTATE 0, so it takes the 150 arm
// until its own state bit is set; the port has no model of that bit and paints
// 150 — a named seam, not an invented state.
//
// LIVE WITNESS (not pinned here): scripts/tP15HOTMAP_witness.sh +
// scripts/tP15HOTMAP_census.py — WARP-only steps over the four layer toggles
// and three spin/zoom controls: exactly one control is hot per frame and it is
// the hovered one, the default-ON toggles go PURPLE 706/708/638 px, the
// default-OFF TOGEMPIRE goes TEAL 705 px, and nothing is hot with the pointer
// parked. Cold counts equal the vendor refcap exactly: TOGLANES 707 / TOGEMPIRE
// 705 / TOGSHIPS 708 / TOGCOLONIES 638 (t425c's numbers, reproduced by the
// port's own frames).
#include "ui/mapchrome.h"
#include "ui/sysview.h"

#include "harness.h"

#include <algorithm>
#include <array>
#include <cstdint>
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

// P0 — THE WELL TABLE ITSELF (the behaviour, not the plumbing). mapCtlWellIdx
// is the single table the map-cluster paint leg calls, so pinning all four
// (state, hot) cells pins what the pixel actually becomes. Deleting the hot arm
// or swapping the two hot indices fails here even if the paint leg still
// compiles — that is why the table is a function and not an inline ternary.
TEST(map_hotface_well_table_four_cells_tp15hotmap) {
    // cold column (t425c: 900/900 px bit-exact on all four refcap toggles)
    CHECK(au::mapCtlWellIdx(false, false) == 242);  // navy
    CHECK(au::mapCtlWellIdx(true, false) == 80);    // maroon
    // hot column
    CHECK(au::mapCtlWellIdx(false, true) == 150);   // teal — F14 direct witness
    CHECK(au::mapCtlWellIdx(true, true) == 202);    // purple — t338 f27/28
    // A TYPE-0 control passes on=false (it has no BUTTONSTATE), so its hot arm
    // is the teal one — the arm the seven spin/zoom controls must take.
    CHECK(au::mapCtlWellIdx(false, true) == au::kMapCtlWellHotIdx);
    // The cold column must be UNCHANGED by the hot work (t425c stays exact).
    CHECK(au::mapCtlWellIdx(true, false) == au::kToggleWellOnIdx);
    CHECK(au::mapCtlWellIdx(false, false) == au::kToggleWellIdx);
}

// P1 — the four well indices are what game.pal says, AND the map row's hot pair
// is the SAME pair the system console measures (one widget law, two surfaces:
// FUN_00031a30 serves both, so the values may never drift apart).
TEST(map_hotface_well_indices_match_game_pal_and_sysview_tp15hotmap) {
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
    CHECK(navy[0] == 12 && navy[1] == 32 && navy[2] == 48);       // cold
    const auto on = rgb(au::kToggleWellOnIdx);
    CHECK(on[0] == 89 && on[1] == 24 && on[2] == 56);              // ON cold
    const auto hot = rgb(au::kMapCtlWellHotIdx);                   // F14
    CHECK(hot[0] == 16 && hot[1] == 69 && hot[2] == 77);
    const auto onHot = rgb(au::kMapCtlWellOnHotIdx);               // t338 f27
    CHECK(onHot[0] == 77 && onHot[1] == 60 && onHot[2] == 85);
    // Same widget vtable as the console row (tP14-HOTFACE): identical values.
    CHECK(au::kMapCtlWellHotIdx == au::kSysCtlWellHotIdx);
    CHECK(au::kMapCtlWellOnHotIdx == au::kSysCtlWellOnHotIdx);
}

// P2 — GEOMETRY + STATE: the eleven COSMOSWnd controls are the hot-test set,
// the TYPE-25 subset is exactly the four layer toggles (windows.txt ln342-400;
// the seven spin/zoom records ln223-325 are TYPE 0 with no BUTTONSTATE, so they
// can never take the 202 arm), and the rects are disjoint except for the two
// documented shared edges at y379/380 — so at most one control is hot at a
// time, which is the vendor's one-hot-rect census falling out of the geometry.
TEST(map_hotface_toggle_set_and_disjoint_rects_tp15hotmap) {
    // The TYPE-25 subset (windows.txt BUTTONSTATE lines ln347/365/382/400 =
    // 1/0/1/1) is exactly the enum tail from TogLanes on.
    CHECK(int(au::MapCtl::TogLanes) == 7);
    CHECK(int(au::MapCtl::TogColonies) == au::kMapCtlCount - 1);
    // Default states are the windows.txt BUTTONSTATE values, so the census can
    // predict which face a hover must show: three ON (202), TOGEMPIRE OFF (150).
    CHECK(au::kCtlDefaultLanes);
    CHECK(au::kCtlDefaultShips);
    CHECK(au::kCtlDefaultColonies);
    CHECK(!au::kCtlDefaultEmpire);
    // Rects: no overlap except the shared y379/380 edges (ROTUP/ROTDOWN,
    // ZOOMIN/ZOOMOUT), which inclusive edges resolve to the LATER record.
    for (int i = 0; i < au::kMapCtlCount; ++i) {
        for (int j = i + 1; j < au::kMapCtlCount; ++j) {
            const auto& a = au::kMapCtl[i].rect;
            const auto& b = au::kMapCtl[j].rect;
            const int ox = std::min(a.x1, b.x1) - std::max(a.x0, b.x0) + 1;
            const int oy = std::min(a.y1, b.y1) - std::max(a.y0, b.y0) + 1;
            if (ox <= 0 || oy <= 0) continue;
            // A real overlap must be a one-pixel shared edge, and mapCtlFor
            // must resolve it to exactly one control.
            CHECK(ox == 1 || oy == 1);
            const int px = std::max(a.x0, b.x0);
            const int py = std::max(a.y0, b.y0);
            CHECK(au::mapCtlFor(au::Pt{px, py}).has_value());
        }
    }
    // The four layer toggles are the only controls whose face is state-painted,
    // and each occupies its own 30x30 cell in the y403..433 band.
    for (int i = int(au::MapCtl::TogLanes); i < au::kMapCtlCount; ++i) {
        CHECK(au::kMapCtl[i].rect.y0 == 403 && au::kMapCtl[i].rect.y1 == 433);
    }
}

// P3 — WIRING: the map-cluster paint leg reads the POINTER at paint time and
// routes every control (including the seven TYPE-0 ones) through
// blitShapePalSwap with the well taken from mapCtlWellIdx. The predicate is the
// pointer only — no mode/screen state may enter it (D46: the hot face is
// PRESENTATION whose TRIGGER is the pointer; a mode-keyed face is refuted by
// tP14PANEPIC F9.1). The BEHAVIOUR half of the law is pinned in P0 against
// mapCtlWellIdx itself, so this pin only guards the plumbing.
TEST(map_hotface_paint_wiring_is_pointer_keyed_tp15hotmap) {
    REQUIRE_DATA();
    const std::string ui = readRepo("rewrite/src/ui/ui.cpp");
    const size_t leg = ui.find("tP15-HOTFACE-MAP: the pointer position for the");
    CHECK(leg != std::string::npos);
    if (leg == std::string::npos) return;
    const std::string seg = ui.substr(leg, 2400);
    CHECK(seg.find("SDL_GetMouseState(&hfmx, &hfmy)") != std::string::npos);
    // The hot predicate must be the pointer test ITSELF, not a constant that
    // happens to leave the test text lying around (mutation C: `hot = false`
    // plus a `(void)inRect(...)` line survived a substring grep, so the pin
    // demands the exact assignment).
    CHECK(seg.find("const bool hot = inRect(mc.rect, Pt{hfmx, hfmy});") !=
          std::string::npos);
    CHECK(seg.find("mapCtlWellIdx(isToggle && on, hot)") != std::string::npos);
    CHECK(seg.find("blitShapePalSwap(ren, kLibs[iconLib], mc.shapeFrame") !=
          std::string::npos);
    // Every control must route through the swap: a plain blitShape for the
    // TYPE-0 controls would strand them cold (the exact gap this task closed).
    CHECK(seg.find("blitShape(ren, kLibs[iconLib], mc.shapeFrame") ==
          std::string::npos);
    // No mode/screen-state may key the hot face on this leg.
    CHECK(seg.find("sysPaneMode") == std::string::npos);
    CHECK(seg.find("screen ==") == std::string::npos);
}
