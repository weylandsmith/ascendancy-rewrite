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

std::vector<int> shipDesignRailRows(
    const std::vector<ascend::game::Gizmo>& gizmos, int sendMessage,
    const std::vector<bool>& ownedTech) {
    // F9 (0x4dcb4): category filter AND the research gate
    // (entry[+0x3]==0xff OR owner bit on restree row entry[+0x3]). The port's
    // requiresAvailable is exactly that predicate over Gizmo::resReq (OQ-014;
    // all shipped gizmo rows carry a real row or 255, so no 254 edge exists
    // in shipped data).
    std::vector<int> out;
    for (int gi : shipDesignGizmoRows(gizmos, sendMessage))
        if (ascend::game::requiresAvailable(gizmos[size_t(gi)].resReq,
                                            int(ownedTech.size()), ownedTech))
            out.push_back(gi);
    return out;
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

// THE PICK 0x4d748 (tSHIPYARD-3, docs/re/_wip_tSHIPYARD3.md F3/F6/F7). The
// two signed divisions are the vendor's `(v - (v>>31)) >> 1` + `idiv 18`
// pairs verbatim (0x4d76f..0x4d7a2 for ROW, 0x4d7a8..0x4d7d2 for COL): a
// divide-by-2 then a divide-by-18, both truncating toward zero. Verified
// against the paint lattice cell-for-cell (55/55) by
// scripts/tSHIPYARD3_picklaw.py.
namespace {
// (v - (v>>31)) >> 1  == trunc(v/2) for every int32 v.
inline int sdiv2(int v) { return (v - (v >> 31)) >> 1; }
}  // namespace

int hullGridPick(int hullClass, int x, int y, int* outRow, int* outBit) {
    if (outRow) *outRow = -1;
    if (outBit) *outBit = -1;
    if (hullClass < 0 || hullClass >= kHullClassCount) return -1;
    // Vendor arg wiring (0x4deb8 caller + handler prologue 0x4dd5d/0x4dd61):
    // the pick gets edx = window Y, eax = window X, so esi = Y-0x94 (the
    // 18-pitch axis) and ecx = X-0x16f (the 36-pitch axis). The two signed
    // divisions are `(v - (v>>31)) >> 1` + `idiv 18` pairs verbatim
    // (0x4d76f..0x4d7a2 ROW, 0x4d7a8..0x4d7d2 COL); nested trunc divisions
    // compose, so /2 then /18 == /36 with C++17 truncation.
    const int u = y - 0x94;   // 0x4d75b
    const int v = x - 0x16f;  // 0x4d761
    if (u <= 0) return -1;    // 0x4d767
    const int h = sdiv2(v);
    const int row = (u - h + 18) / 36;   // 0x4d77c..0x4d7a2
    const int col = (u + h - 18) / 36;   // 0x4d7a8..0x4d7d2
    if (row >= kHullGridRows) return -1;      // 0x4d7e2
    if (row < 0) return -1;                   // vendor: negative row falls to
                                              // the LEFT test (col left as-is);
                                              // the rect clip makes it
                                              // unreachable — port clamps.
    const int left = kHullGridLeft[row];
    if (col < left) return -1;                // 0x4d7f3
    if (col >= left + kHullGridWidth[row]) return -1;  // 0x4d807
    const int bit = col - left;
    if (((kHullGridMask[hullClass][row] >> bit) & 1) == 0) return -1;  // 0x4d834
    // THE CELL INDEX IS THE ROW-MAJOR ORDINAL AMONG THE HULL'S VALID CELLS:
    // seed -1 (0x4d756), add every earlier row's mask popcount bounded by
    // WIDTH[r] (0x4d840..0x4d88c), then this row's bits 0..bit INCLUSIVE
    // (0x4d88c..0x4d8bf). The paint's slot counter (0x4e934, incremented ONLY
    // on drawn cells) agrees with this ordinal on all 55 valid cells.
    int idx = -1;
    for (int r = 0; r < row; ++r)
        for (int b = 0; b < kHullGridWidth[r]; ++b)
            if ((kHullGridMask[hullClass][r] >> b) & 1) ++idx;
    for (int b = 0; b <= bit; ++b)
        if ((kHullGridMask[hullClass][row] >> b) & 1) ++idx;
    if (outRow) *outRow = row;
    if (outBit) *outBit = bit;
    return idx;
}

}  // namespace ascend::ui
