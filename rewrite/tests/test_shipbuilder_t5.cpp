// SPDX-License-Identifier: GPL-3.0-or-later
// tPLN2-5 (D43 planet item 5) — PICKING "Ship" FROM THE PLANET BUILD LIST
// OPENS THE SHIP DESIGN SCREEN. Vendor law docs/re/_wip_tPLN2-5.md T1..T9:
//   ARM 0x3b44a (row pick, cell armed, checker 0x3830c AVAILABLE, item 23)
//   -> w+0xb0 := cell; tail 0x3b4ab sends msg 0x34; handler 0x3b80d opens
//   window NAME "SHIPDESSCREEN" (windows.txt ln 867, STATE 1 8) bound to the
//   cell's ship (0x39760 get/create). The CELL-LESS leg 0x3b3d6 NEVER arms.
// Pins: (1) the pure arm law; (2) the tab table vs windows.txt; (3) the
// GIZLIST rows vs the shipped gizmos.txt through the t264-pinned category
// map; (4) the ui.cpp wiring sites (the open fires on BOTH ship-order legs
// and NEVER on the cell-less leg; Escape clears the binding).
#include "ui/shipdesign.h"
#include "ui/statuslaw.h"
#include "game/economy.h"
#include "harness.h"

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
namespace ag = ascend::game;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

}  // namespace

TEST(shipbuilder_arm_law_t5) {
    // 0x3b43d jne 0x3b487: checker veto -> NO arm. 0x3b44a: item != 23 ->
    // NO arm. Only item 23 AND available arms (the order itself runs
    // either way; the OPEN rides the arm).
    CHECK(au::shipBuilderArm(23, true));
    CHECK(!au::shipBuilderArm(23, false));
    CHECK(!au::shipBuilderArm(0, true));
    CHECK(!au::shipBuilderArm(22, true));   // Shipyard arms NOTHING
    CHECK(!au::shipBuilderArm(38, true));   // Xeno Dig arms nothing
    CHECK(!au::shipBuilderArm(-1, true));
}

TEST(shipdesign_tabs_match_windows_txt_t5) {
    REQUIRE_DATA();
    // windows.txt ln 897..1002 verbatim: name, rect, SENDMESSAGE, file order.
    struct Want { const char* n; int x0, y0, x1, y1, msg; };
    const Want w[7] = {
        {"WEAPONS", 485, 7, 515, 37, 51},   {"HULL", 524, 7, 593, 37, 50},
        {"DEFENSES", 602, 7, 632, 37, 52},  {"ENGINES", 485, 46, 515, 76, 54},
        {"SENSORS", 524, 46, 554, 76, 53},  {"ENERGY", 563, 46, 593, 76, 55},
        {"SPECIAL", 602, 46, 632, 76, 57},
    };
    for (int i = 0; i < 7; ++i) {
        CHECK(std::string(au::kShipDesignTabs[i].name) == w[i].n);
        CHECK(au::kShipDesignTabs[i].rect.x0 == w[i].x0);
        CHECK(au::kShipDesignTabs[i].rect.y0 == w[i].y0);
        CHECK(au::kShipDesignTabs[i].rect.x1 == w[i].x1);
        CHECK(au::kShipDesignTabs[i].rect.y1 == w[i].y1);
        CHECK(au::kShipDesignTabs[i].sendMessage == w[i].msg);
    }
    // SHIPDESSCREEN window rect ln 871-874: 7,114-476,472.
    CHECK(au::kShipDesignPanel.x0 == 7 && au::kShipDesignPanel.y0 == 114);
    CHECK(au::kShipDesignPanel.x1 == 476 && au::kShipDesignPanel.y1 == 472);
    // Hit law: centres hit, HULL hits (a tab with no category), the gap
    // between rows (y 38..45) hits nothing, off-rect hits nothing.
    CHECK(au::shipDesignTabHit({500, 22}) != nullptr &&
          au::shipDesignTabHit({500, 22})->sendMessage == 51);
    CHECK(au::shipDesignTabHit({558, 22}) != nullptr &&
          au::shipDesignTabHit({558, 22})->sendMessage == 50);
    CHECK(au::shipDesignTabHit({617, 61}) != nullptr &&
          au::shipDesignTabHit({617, 61})->sendMessage == 57);
    CHECK(au::shipDesignTabHit({500, 41}) == nullptr);
    CHECK(au::shipDesignTabHit({400, 22}) == nullptr);
    CHECK(au::shipDesignTabHit({633, 22}) == nullptr);  // inclusive edges
    CHECK(au::shipDesignTabHit({632, 22}) != nullptr);
}

TEST(shipdesign_gizmo_rows_match_gizmos_txt_t5) {
    REQUIRE_DATA();
    // Load the shipped gizmos.txt through the same loader the game uses.
    std::string err;
    std::vector<ag::Gizmo> gizmos =
        ag::loadGizmos(kRepo + "/extracted/ascend00/gizmos.txt", err);
    CHECK(!gizmos.empty());
    // Category counts (t264: 10/6/5/6/5/44 file order 0..5).
    int catN[6] = {0, 0, 0, 0, 0, 0};
    for (const auto& g : gizmos) catN[int(g.cat)]++;
    // DEFENSES tab (msg 52) == category 1 == shields == 6 rows; the t253
    // witness shows SIX 64-px bands for exactly this tab.
    const auto def = au::shipDesignGizmoRows(
        gizmos, 52);
    CHECK(int(def.size()) == catN[1]);
    CHECK(int(def.size()) == 6);
    // HULL (50) has NO category (t264 law).
    CHECK(au::shipDesignGizmoRows(gizmos, 50).empty());
    // WEAPONS tab = category 0, file order within the group.
    const auto wep = au::shipDesignGizmoRows(gizmos, 51);
    CHECK(int(wep.size()) == catN[0]);
    for (size_t i = 1; i < wep.size(); ++i)
        CHECK(wep[i] > wep[i - 1]);
    // The ENGINES/SENSORS swap survives (t264: NOT derivable from msg order).
    CHECK(au::shipDesignGizmoRows(gizmos, 54).size() == size_t(catN[2]));
    CHECK(au::shipDesignGizmoRows(gizmos, 53).size() == size_t(catN[3]));
}

TEST(shipdesign_screen_is_known_t5) {
    // The msg-1 switch law (screenAfterRailPress) must accept state 8 or the
    // open is inert; and it must have NO rail button (no rail STATE lists 8
    // — windows.txt STATE census t405).
    CHECK(au::screenKnown(au::kScreenShipDesign));
    CHECK(au::screenAfterRailPress(au::kScreenPlanet, 1,
                                   au::kScreenShipDesign) ==
          au::kScreenShipDesign);
    for (int b = 0; b < au::kRailButtonCount; ++b)
        CHECK(!au::railActive(static_cast<au::RailButton>(b),
                              au::kScreenShipDesign));
    // help.txt ln809 name verbatim (no TEXTITEM on SHIPDESSCREEN).
    CHECK(std::string(au::screenName(au::kScreenShipDesign)) ==
          "Ship Design Screen");
}
