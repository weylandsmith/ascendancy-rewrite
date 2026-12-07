// SPDX-License-Identifier: GPL-3.0-or-later
// tPLN2-5 ship-design screen law — see shipdesign.h for the citations.
// Pure data + lookup, no SDL (hudlayout.cpp precedent).
#include "ui/shipdesign.h"

namespace ascend::ui {

const ShipDesignTab* shipDesignTabHit(Pt p) {
    // File-order scan; rects are disjoint (windows.txt ln 897..1002), so
    // order is irrelevant — last-hit == only-hit. Inclusive edges (inRect).
    for (const auto& t : kShipDesignTabs)
        if (inRect(t.rect, p)) return &t;
    return nullptr;
}

std::vector<int> shipDesignGizmoRows(
    const std::vector<ascend::game::Gizmo>& gizmos, int sendMessage) {
    // The t264-pinned tab->category map (hudlayout.cpp gizmoCatForShipTab:
    // WEAPONS 51=cat0 DEFENSES 52=1 ENGINES 54=2 SENSORS 53=3 ENERGY 55=4
    // SPECIAL 57=5; HULL 50 = no category) + the GIZLIST ORDER LAW (file
    // order within the category group). Re-using gizmoListForTab keeps ONE
    // table for both the t264 pin and this screen.
    return gizmoListForTab(gizmos, sendMessage);
}

}  // namespace ascend::ui
