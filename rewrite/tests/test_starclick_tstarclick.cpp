// SPDX-License-Identifier: GPL-3.0-or-later

// tSTARCLICK (D38 item 6) + tP10-SYSROW-DCLICK-B — STATUS-ROW PRESS BRANCH
// pins (sun geometry + the LIVE-WITNESSED x>150 split + the hover gate).
//
// CURRENT LAW (tP10-SYSROW-DCLICK-B, docs/re/_wip_tP10SYSROW.md F13/F15/F18/
// F19, ledger OQ-P10-SYSROW clauses (4)-(7)): the STATUS-list row press
// branches on MOUSE X (STATUSWND fn 0x51834 arm 0x51a67, 0x51a78
// `cmp dword [DS 0x484ec], 0x96` / `jle` — STRICT: X > 150 = PLANET branch
// (DAT 0x43508 + msg 0x11 -> screen 17), X <= 150 = STAR branch (DAT 0x43504
// + msg 0x10 -> screen 16, the star-system view). LIVE-witnessed both ways:
// press x=300 -> fn 0x56ad4 ebx=0x11 ret0 0x51a9f, save axis 10->17 (run
// dbg-tP10SYSROWW2); press x=100 -> ebx=0x10 ret0 0x51ad6, axis 10->16 (runs
// dbg-tP10SYSROWW4/W5). HOVER GATE (fn 0x33320 0x33344..0x33350): with no
// hovered row the press POSTS NOTHING — inert.
//
// SUPERSEDED (the original tSTARCLICK framing): the split used to be the
// MEASURED SUN-ART BBOX (x16..145, t427 F5/F6), fitted to the fn 0x51cc7
// kind-jump-table reading. A whole-image dword scan (tP10SYSROW-DCLICK-B)
// finds EXACTLY ONE pointer to fn 0x51cc4 (DS 0x247fb8, a class-table msg
// slot) while the STATUS list's parent class carries fn 0x51834 (DS
// 0x247fc8) — the handler the live witness proves (ret0 0x51a9f / 0x51ad6
// are inside ITS 0x1c01 arm). The sun art (centre x=80, bbox 16..145) lies
// wholly inside the measured STAR half, so help planet.txt info12 ("click on
// either the planet or the star to go directly to them") still holds under
// the new split; only the boundary moved (art edge 145 -> measured 150) and
// the whole right half of a row is now the planet half.
// No vendor data is read: no REQUIRE_DATA() needed (t403 guard census).
#include "ui/statuslist.h"

#include <fstream>
#include <string>

#include "harness.h"

namespace {
namespace au = ascend::ui;
constexpr int kTop = au::kStatusRowsTop;  // 57 (t417b F3)
}  // namespace

// The measured sun ART bbox per row: x 16..145, y rowTop+2..rowTop+127
// (geometry reference — routing is statusRowBranch, below).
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
    // The PLANET sphere centre (215, row+53, t427 measured) is NOT the sun.
    CHECK(!au::statusSunHit(au::Pt{au::kStatusPlanetCx, kTop + au::kStatusPlanetCy},
                            kTop));
}

// tP10-SYSROW-B BRANCH LAW (0x51a78 `cmp [DS 0x484ec],150 / jle`, live-
// witnessed x=300 -> planet / x=100 -> star): X > 150 -> PLANET, X <= 150 ->
// STAR. STRICT jle: x == 150 is the STAR side.
TEST(sysrow_branch_split_tp10) {
    CHECK(au::kStatusBranchSplitX == 150);  // 0x96 at 0x51a78
    // The witness points themselves.
    CHECK(au::statusRowBranch(au::Pt{300, kTop + 48}) ==
          au::StatusRowBranch::Planet);  // W2 witness press (ebx=0x11)
    CHECK(au::statusRowBranch(au::Pt{100, kTop + 48}) ==
          au::StatusRowBranch::Star);    // W4/W5 witness press (ebx=0x10)
    // The strict boundary: jle takes the STAR arm AT 150.
    CHECK(au::statusRowBranch(au::Pt{150, kTop}) == au::StatusRowBranch::Star);
    CHECK(au::statusRowBranch(au::Pt{151, kTop}) ==
          au::StatusRowBranch::Planet);
    // The sun art (centre x=80, bbox 16..145) lies wholly in the STAR half:
    // "click the star to go to the system" (planet.txt info12) holds.
    CHECK(au::statusRowBranch(au::Pt{au::kStatusSunCx, kTop + 64}) ==
          au::StatusRowBranch::Star);
    // The t405/t427 witness click points (580,60) and (300,100) stay PLANET.
    CHECK(au::statusRowBranch(au::Pt{580, kTop + 5}) ==
          au::StatusRowBranch::Planet);
}

// HOVER GATE (fn 0x33320 0x33344..0x33350: [list+0x8cd]>>16 == -1 -> NO post
// at 0x3334f; the posted param IS the hover row, 0x3337c/0x33386). The port
// resolves the hover row from the press point; a press with NO row under it
// must be inert.
TEST(sysrow_hover_gate_tp10) {
    // A press inside a visible row yields that row (the hover word's value).
    CHECK(au::statusHoveredRow(au::Pt{300, kTop + 48}, kTop, 3) ==
          std::optional<int>(0));
    CHECK(au::statusHoveredRow(au::Pt{100, kTop + 141 + 5}, kTop, 3) ==
          std::optional<int>(1));
    // NO ROW HOVERED (the 0x3334f no-post leg): divider strip above row 0,
    // past the last row band, left of the table frame, on the scroll column,
    // and a row index past a SHORT window (fn 0x32fa4 has no row record
    // there — refuse-not-crash).
    CHECK(!au::statusHoveredRow(au::Pt{300, 50}, kTop, 3));              // strip
    CHECK(!au::statusHoveredRow(au::Pt{300, kTop - 1}, kTop, 3));        // above
    CHECK(!au::statusHoveredRow(au::Pt{300, kTop + 3 * au::kStatusRowPitch},
                                kTop, 3));                                // below
    CHECK(!au::statusHoveredRow(au::Pt{2, kTop + 10}, kTop, 3));         // frame
    CHECK(!au::statusHoveredRow(au::Pt{619, 200}, kTop, 3));             // scroll
    CHECK(!au::statusHoveredRow(au::Pt{300, kTop + 141 + 5}, kTop, 1));  // short
    CHECK(!au::statusHoveredRow(au::Pt{300, kTop + 5}, kTop, 0));        // empty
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

// WIRING: ui.cpp's status-row branch gates on statusHoveredRow THEN splits on
// statusRowBranch (the measured x>150 split): the star leg pushes
// kScreenSystemView (state 16, the msg-0x10 analog) with the selected-star
// datum set, and the planet leg (state 17) survives inside the else.
TEST(sysrow_wiring_tp10) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) +
                    "/rewrite/src/ui/ui.cpp");
    std::string src((std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());
    CHECK(!f.fail());
    const size_t gate = src.find("statusHoveredRow(p, kStatusRowsTop,");
    CHECK(gate != std::string::npos);
    const size_t split =
        src.find("statusRowBranch(p) == StatusRowBranch::Star");
    CHECK(split != std::string::npos);
    if (gate == std::string::npos || split == std::string::npos) return;
    CHECK(gate < split);  // hover gate first, then the branch
    // Window widened 900->1700: the tP10-SYSROW branch-citation comment in
    // the star leg pushed the `else` past the old window (same lesson the
    // tSYS2-HOVER-PORT note recorded for the 700->800 widening).
    const std::string blk = src.substr(split, 1700);
    // Star leg: selected := row's star, push state 16, witness line.
    CHECK(blk.find("selected = key.star;") != std::string::npos);
    CHECK(blk.find("stack.push(kScreenSystemView)") != std::string::npos);
    // The printf is split across two string literals ("... system view "
    // "(state 16)"), so match both fragments.
    CHECK(blk.find("ui status star") != std::string::npos);
    CHECK(blk.find("(state 16)") != std::string::npos);
    // The planet leg (t406) survives INSIDE the else: push(kScreenPlanet)
    // appears after the split inside the window.
    CHECK(blk.find("else") != std::string::npos);
    const size_t planetLeg = src.find("stack.push(kScreenPlanet);  // t410",
                                      split);
    CHECK(planetLeg != std::string::npos);
    CHECK(planetLeg - split < 2500);  // same row branch, not a distant site
    // The superseded sun-bbox SPLIT is gone from ui.cpp (statusSunHit stays
    // as art geometry + its geometry pin; routing must not use it).
    CHECK(src.find("if (statusSunHit(p, rowTop))") == std::string::npos);
}
