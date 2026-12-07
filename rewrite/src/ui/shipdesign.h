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

}  // namespace ascend::ui
