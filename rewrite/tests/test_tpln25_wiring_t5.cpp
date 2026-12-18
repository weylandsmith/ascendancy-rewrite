// SPDX-License-Identifier: GPL-3.0-or-later
// tPLN2-5 WIRING PINS (D43 planet item 5) — static-source law pins, the
// tPLN2-4 precedent: the open fires from the ui.cpp click path, which has no
// unit-testable surface (ui.cpp is not in run_tests), so the pins are the
// source-site greps; the pure-law pins live in test_shipbuilder_t5.cpp.
#include "harness.h"

#include <fstream>
#include <sstream>
#include <string>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
std::string slurp5(const std::string& rel) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/" + rel);
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}
}  // namespace

TEST(shipbuilder_wiring_sites_t5) {
    REQUIRE_DATA();
    const std::string ui = slurp5("rewrite/src/ui/ui.cpp");
    CHECK(!ui.empty());
    // 1. THE OPEN: one helper, called from the two ship-order legs (the
    // armed-popup order 0x3b44a twin and the tile-click order 0x3b324 twin)
    // AND from the tMSG45GESTURE fleet-row msg-5 leg (0x51f5d: the right
    // press on a SELECTED fleet row opens SHIPDESSCREEN bound to that row —
    // docs/re/_wip_tMSG45GESTURE.md F6; the port binds designShipStar to the
    // row's star right after the call).
    size_t opens = 0, pos = 0;
    while ((pos = ui.find("openShipDesign(", pos)) != std::string::npos) {
        ++opens; ++pos;
    }
    CHECK(opens == 3);  // the two order-leg call sites + the msg-5 fleet-row
                        // leg (the lambda definition is `openShipDesign = [`,
                        // no paren)
    size_t arms = 0, pos2 = 0;
    while ((pos2 = ui.find("shipBuilderArm(", pos2)) != std::string::npos) {
        ++arms; ++pos2;
    }
    CHECK(arms == 2);  // arm probed at both order legs before ordering
    // 2. The CELL-LESS leg never opens the builder (vendor 0x3b3d6 never
    // touches w+0xb0): between the cell-less guard and its closing else,
    // no open may appear.
    const size_t cellLess = ui.find("ordersWithoutCell(camp, item)) {");
    CHECK(cellLess != std::string::npos);
    const size_t nextElse = ui.find("} else {", cellLess);
    CHECK(nextElse != std::string::npos);
    CHECK(ui.find("openShipDesign", cellLess) > nextElse);
    // 3. Escape closes the window and clears the binding (the vendor ESC
    // pops the state stack; the binding dies with the window).
    CHECK(ui.find("designShipStar = -1;  // the vendor closes the window") !=
          std::string::npos);
    // 4. The design branch draws through the cited law, not invented art:
    // the windows.txt panel rect constant and the t264-pinned tab->category
    // gizmo list.
    CHECK(ui.find("kShipDesignPanel") != std::string::npos);
    // tSHIPYARD-3: the rail now draws through shipDesignRailRows, which IS
    // shipDesignGizmoRows filtered by the 0x4dcb4 research gate — the t264
    // tab->category pin lives inside it (hudlayout gizmoListForTab).
    CHECK(ui.find("shipDesignRailRows") != std::string::npos);
    // 5. The tab press re-fills the GIZLIST (t253 live: tab press repaints
    // the GIZLIST region).
    CHECK(ui.find("designTabMsg = tab->sendMessage;") != std::string::npos);
    // 6. state 8 is a known screen and names itself from help.txt ln809.
    const std::string law = slurp5("rewrite/src/ui/statuslaw.cpp");
    CHECK(law.find("case kScreenShipDesign:") != std::string::npos);
    CHECK(law.find("return \"Ship Design Screen\";") != std::string::npos);
}
