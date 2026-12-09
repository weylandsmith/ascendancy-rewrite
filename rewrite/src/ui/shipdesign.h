// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// tPLN2-5 (D43 planet item 5) — THE SHIP-ORDER -> SHIP-DESIGN SCREEN LAW.
//
// Vendor chain (docs/re/_wip_tPLN2-5.md T1..T9, all cited):
//   THE ARM (fn 0x3aa08 msg-0x1c01 row-pick handler, 0x3b425..0x3b45d):
//     after a build-list row pick with a CELL ARMED, the planet-window
//     checker 0x3830c(planet, item, cell) runs FIRST (0x3b43d); the arm
//     fires ONLY when the checker returns AVAILABLE (-1: the list fill at
//     0x3b786 tests `test eax,eax; je skip`, so -1 = offered) AND the picked
//     item is 23 (Ship): `cmp BYTE [w+0xab],0x17 / jne` at 0x3b44a, then
//     WORD[w+0xb0] := WORD[w+0xae] (the ship-arm cell). The order 0x38840
//     (cmd 2) runs UNCONDITIONALLY after the arm test (0x3b464), and the
//     popup-close tail 0x3b4ab opens the builder whenever w+0xb0 != 0xffff —
//     i.e. the builder opens on the ARM, not on the order's success.
//   THE NO-CELL LEG NEVER ARMS (0x3b3d6..0x3b419): a cell-less pick orders
//     via 0x38840(cmd2, item, cell=0xffff) gated on PLANITEM FLAGS bit1 and
//     never touches w+0xb0 — picking Ship with no cell armed does NOT open
//     the designer (0x3b419 just clears the pending item).
//   THE OPEN (msg 52 handler 0x3b80d, sent by the tail as
//     [vtable+8](w, 0x34, p1 = w+0xb0)): get/create the planet's ship record
//     (0x39760, cell must be an ORBITAL slot 0x39780), find the window by
//     NAME "SHIPDESSCREEN" (0x56d1c, string 0x84aa8), bind the ship
//     (0x4da1c), SHOW state 8 (0x56ad4(1, 8, 1)). windows.txt:867 SHIPDESSCREEN
//     TYPE 8 STATE "1 8" rect 7,114-476,472; help.txt ln809 title
//     "Ship Design Screen".
//   w+0xb0 is written at EXACTLY three sites in the planet window (0x3b324
//     msg-4 cell-click leg, 0x3b453 row-pick leg, 0x3b871 msg-52 p2!=0), so
//     these two order paths are the ONLY builder opens from the planet screen.
#include "ui/hudlayout.h"
#include "ui/layout.h"
#include "game/economy.h"

#include <vector>

namespace ascend::ui {

// The SHIPDESSCREEN window rect, windows.txt ln 871-874 (X0 7 Y0 114 X1 476
// Y1 472 — the panel occupies the LEFT 476 px; the right rail 474..632 keeps
// its own chrome, tSYS2-FRAME precedent).
inline constexpr Rect kShipDesignPanel{7, 114, 476, 472};

// THE ARM LAW (0x3b43d..0x3b45d): arm iff the checker said the item is
// available on that cell AND the item is 23 (Ship). Pure so the law is
// pinned; the ui.cpp click path calls it BEFORE ordering (the vendor arms
// before 0x38840 runs and opens on the arm, not the order result).
inline bool shipBuilderArm(int item, bool checkerAvailable) {
    return item == 23 && checkerAvailable;
}

// THE SEVEN TABS (windows.txt ln 897..1002, VERBATIM rects + SENDMESSAGE;
// file order row 1 WEAPONS HULL DEFENSES, row 2 ENGINES SENSORS ENERGY
// SPECIAL). The tab->gizmo-category map is ALREADY pinned (t264,
// hudlayout.h gizmoCatForShipTab — the 53/54 swap is NOT derivable).
struct ShipDesignTab {
    Rect rect;
    int sendMessage;
    const char* name;
};
inline constexpr ShipDesignTab kShipDesignTabs[7] = {
    {{485, 7, 515, 37}, 51, "WEAPONS"},    {{524, 7, 593, 37}, 50, "HULL"},
    {{602, 7, 632, 37}, 52, "DEFENSES"},   {{485, 46, 515, 76}, 54, "ENGINES"},
    {{524, 46, 554, 76}, 53, "SENSORS"},   {{563, 46, 593, 76}, 55, "ENERGY"},
    {{602, 46, 632, 76}, 57, "SPECIAL"},
};
// The tab whose rect contains p (inclusive edges, layout.h inRect); nullptr
// off-grid. HULL hits too — it is a tab, it just has NO gizmo category
// (t264: pressing it left the GIZLIST unchanged, 0 px).
const ShipDesignTab* shipDesignTabHit(Pt p);

// ---- GIZLIST rows (windows.txt NAME GIZLIST TYPE 10 rect 485,86-632,471,
// SHAPEFRAME 7). CONTENT LAW = the t264-pinned gizmoListForTab (gizmos.txt
// category groups in file order). ROW GEOMETRY [MEASURED tPLN2-5 on the
// t253 witness work/screens/t253/design2_defenses.png: six 46-px icon bands
// at pitch 64 +- 1, band starts 89/153/217/281/345/409] — the DEFENSES tab
// (6 gizmos, t264 category count) fills SIX bands, so the window shows six
// rows (kGizListRowsVisible below). NAMED SEAM: the per-row gizmo ICON art
// record is unmeasured (t253 names icon rows, not record indices); the port
// draws NAME text only, at the measured row origin.
inline constexpr int kGizListTop = 89;      // measured first-row text top
inline constexpr int kGizListPitch = 64;    // measured band pitch
inline constexpr int kGizListX = 485;       // windows.txt GIZLIST X0

// Rows for tab `sendMessage` as gizmo indices (file order within the
// category in file order — the t264 GIZLIST ORDER LAW, same table as
// gizmoListForTab). Empty for HULL (50) / non-tabs.
std::vector<int> shipDesignGizmoRows(const std::vector<ascend::game::Gizmo>& gizmos,
                                     int sendMessage);
// Rows visible in the window: the t253 DEFENSES witness (6 gizmos, category
// count 6 per t264) fills SIX bands 89..473 at pitch 64 — so the window shows
// six rows and the 7th+ need the scroll arrows (SEAM: the GIZLIST arrow rects
// are not separable in the witness; rows past 5 are simply not drawn).
inline constexpr int kGizListRowsVisible = 6;

// ---- THE HULL BUTTON IS A HULL-SIZE CYCLE (tSHIPYARD-2, D44 ship-builder
// item: "NO hull-type selection at all"). Law docs/re/_wip_tSHIPYARD2.md F6,
// read instruction-by-instruction out of the SHIP-DESIGN window's message
// handler 0x4dd50 (class table file 0x88ac4, ctor installer 0x4d8e4
// `mov [edx+0xa7],0x5f14`; source file ..\shipwin.cpp at pool 0x27b2):
//   msg 50 (windows.txt HULL button, SENDMESSAGE 50) -> arm 0x4de1a ->
//   hull cycle 0x4e63c:
//     ebx = [[win+0xab]+0xa7]>>24            ; the design's CURRENT hull class
//     if [win+0xc9] != 0: return 0           ; a bound-in-progress state blocks
//     loop: ebx++ ; if ebx >= 4: ebx = 0     ; DOMAIN 0..3, WRAPS
//           if ebx==2 && !bit(race, ds:0x74d1c>>24): continue
//           if ebx==3 && !bit(race, ds:0x750a0>>24): continue
//           if ebx == current: continue       ; never re-picks the same class
//           call 0x497a8 REDESIGN(design, ebx) ; refuses (returns 0) iff
//                                            cap(new) < filled[design+0x15e]
//           on REFUSE  -> keep cycling to the NEXT class
//           on SUCCESS (-1) -> set [win+0xbd] = -1 (dirty) and STOP
//           candidate == current -> STOP WITHOUT CHANGING
//     return -1 = the hull CHANGED, 0 = no acceptable class found (the caller
//     0x4de29 repaints either way; it stamps [win+0xbd] = -1 when eax != 0).
// The two gate datums are RESTREE RUNTIME ROWS, not opaque scenario words:
// 0x74d1c-0x7478b = 0x591 = 75*19 and 0x750a0-0x7478b = 0x915 = 75*31, and the
// OQ-013 live-table law says row base 0x7478b + 0x4b*k with byte +3 = the
// per-race ownership mask (bit = race index ds:0x7458e). So LARGE needs
// research row 19 'Advanced^Exploration' and ENORMOUS needs row 31
// 'Large^Scale^Construction' (restree.txt row order); class 1 (Medium) is
// NEVER gated — the cycle tests only ebx==2 (0x4e675) and ebx==3 (0x4e694).
// The build-side caller 0x4047d uses the SAME three datums for class 0..3
// (tSYSSCR-23 W3), so the UI cycle and the AI build gate share one research
// gate. RUNTIME WITNESS (scripts/tSHIPYARD2_hullgate.py RC=0, 4141 saves:
// owned-row hull histogram {1:64912, 2:46, 3:5852}, ZERO outside the 0..3
// domain; tSHIPYARD2_hullgate2.py RC=0, 397 saves / 2809 PLAYER-owned rows:
// gate bits (0,0) -> {1:4}, gate bits (1,1) -> {1:2259, 2:4, 3:542}, ZERO
// gate violations).
// Capacity refuse side (ships.md S18 cap law, 1234/1234 runtime):
// cap = u16 at 0x6842 + 2*hull = {5,10,15,25} for hull 0..3.
inline constexpr int kHullClassCount = 4;
inline constexpr int kHullCapTable[kHullClassCount] = {5, 10, 15, 25};
// restree rows gating the gated classes (0 Small / 1 Medium: ungated).
inline constexpr int kHullGateRowLarge = 19;      // 'Advanced^Exploration'
inline constexpr int kHullGateRowEnormous = 31;   // 'Large^Scale^Construction'

// THE CYCLE from 0x4e63c. Returns the NEXT acceptable hull class, or `current`
// unchanged when no class is acceptable. The vendor returns eax=ebp: -1 on a
// successful redesign (0x4e6db) and 0 for the no-change stop (0x4e6c6) — the
// port collapses both to "return `current`", since a no-change and a
// same-class re-apply are indistinguishable to the caller. `filled` is the
// design's gizmo count (vendor [design+0x15e]); the port has no gizmo
// inventory (OQ-019), so callers pass 0 and the capacity refuse never fires —
// the parameter keeps the vendor's refusal edge expressible and pinned.
// The scan is bounded to one turn of the 4-class domain; see the .cpp for why
// that bound is a port decision and not the vendor's (F8: the vendor has no
// bound and spins on states the game itself never reaches).
int hullCycleNext(int current, bool largeUnlocked, bool enormousUnlocked,
                  int filled = 0);

}  // namespace ascend::ui
