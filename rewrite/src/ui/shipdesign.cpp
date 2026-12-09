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

int hullCycleNext(int current, bool largeUnlocked, bool enormousUnlocked,
                  int filled) {
    // 0x4e63c verbatim (docs/re/_wip_tSHIPYARD2.md F6/F8). MEASURED SHAPE
    // (0x4e66d..0x4e6cd): ebx++ ; wrap at 4 (0x4e66e cmp / 0x4e673 xor) ;
    // gate class 2 at 0x4e675 and class 3 at 0x4e694 (class 1 is NEVER
    // gated); candidate == current -> STOP WITHOUT CHANGING (0x4e6c6 sets
    // esi=-1 and leaves ebp=0, so the return at 0x4e6ed is 0 = no change);
    // redesign 0x497a8 REFUSE (eax==0) -> `jmp 0x4e665` KEEP CYCLING
    // (0x4e6d7); SUCCESS -> esi=ebp=-1, stop CHANGED (0x4e6db).
    //
    // THE LOOP BOUND IS A PORT DECISION, NOT THE VENDOR'S (F8, measured by
    // instruction-by-instruction simulation over all 4*2*2*40 = 640 input
    // states): the vendor's only exits are the same-class stop and the
    // redesign success. A gate-skip or a capacity refuse sets NO stop flag, so
    // when the design's CURRENT class is itself gated off AND no admissible
    // class can hold its gizmo count, neither exit is reachable and the vendor
    // spins at 0x4e665 forever (96 of 640 states). All 96 violate the
    // invariant the game itself maintains (a design never exceeds its own
    // hull's cap, and an owner's hull gate is always set — 0 violations in
    // 2809 player-owned rows across 397 saves), so the spin is unreachable in
    // play. One full turn of the 4-class domain is enough to reach every
    // admissible class exactly once, so the port bounds the scan to 4 steps
    // and returns `current` unchanged where the vendor would spin. It agrees
    // with the verbatim vendor loop on all 152 legal states (0 mismatches);
    // pinned by tests/test_hullcycle_tshipyard2.cpp.
    int hull = current;
    for (int step = 0; step < kHullClassCount; ++step) {
        ++hull;
        if (hull >= kHullClassCount) hull = 0;  // 0x4e66e cmp ebx,4 / xor
        if (hull == 2 && !largeUnlocked) continue;    // 0x4e675 gate ds:0x74d1c
        if (hull == 3 && !enormousUnlocked) continue; // 0x4e694 gate ds:0x750a0
        if (hull == current) return current;          // 0x4e6c2 STOP, no change
        if (kHullCapTable[hull] < filled) continue;   // 0x497da redesign refuse
        return hull;                                  // 0x4e6cf redesign OK
    }
    return current;  // the vendor's no-change return (ebp=0 at 0x4e6ed)
}

}  // namespace ascend::ui
