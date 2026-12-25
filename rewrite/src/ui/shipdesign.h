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

#include <string>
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
//
// THE TAB FACE WELL LAW (t631-SHIPBUILD2-R2 F4/F5, docs/re/
// _wip_t631SHIPBUILD2R2.md): the face is the SHAPEFRAME record (rec n for
// SHAPEFRAME n — WEAPONS rec2 ... SPECIAL rec8; MEASURED pixel-exact 21/21
// inactive tab-states on the t253 native corpus) blitted PLAIN, EXCEPT the
// face under the MOUSE, which the vendor re-blits through the palette-
// TRANSLATION blitter (FUN_0005cf77/0x5cf96) with translation slot
// [pal_base+0xf2] = 0x96 — well index 242 renders as palette 150 (navy
// (12,32,48) -> teal (16,69,77)); hot-paint arm 0x31a30 0x31a95..0x31ab2,
// cold arm plain blit 0x31897/0x3189f, TRIGGER mouse-over dispatch 0x317d4
// (DAT_0007d35e == win+0x41). Measured: hover face = record with 242->150
// swap, residual = mouse arrow only (0 px outside it, 7/7 tabs);
// reopen_game.png (ENERGY selected, mouse OFF the pad) shows the selected
// tab COLD-PLAIN — selection paints nothing on the face, and NO
// availability dim exists anywhere in the corpus or the art (F1: no greyed
// record in 8shipdes.shp). The same mechanism's sibling (slot 242->0x50=80
// maroon) is the t425c TYPE-25 toggle-ON law.
inline constexpr int kTabWellIdx = 242;       // navy well (12,32,48)
inline constexpr int kTabWellHoverIdx = 150;  // teal hover (16,69,77)
const ShipDesignTab* shipDesignTabHit(Pt p);

// ---- GIZLIST rows (windows.txt NAME GIZLIST TYPE 10 rect 485,86-632,471,
// SHAPEFRAME 7). CONTENT LAW = the t264-pinned gizmoListForTab (gizmos.txt
// category groups in file order). ROW GEOMETRY [MEASURED tSHIPYARD-4b F3: the
// TYPE-10 list paint loop 0x32a48..0x32aa8 (first row top = win.y0+1, next
// top = prev bottom+1, bottom = top+pitch-1 clamped to win.y1-1) with the
// GIZLIST pitch written by the design init 0x4df95 `mov word
// [gizlist+0x8c9],0x40`]: first ROW RECT top = Y0+1 = 87, pitch 64. The
// tPLN2-5 witness band starts 89/153/... are the TEXT tops (rowTop+2).
// ROW CONTENT (row painter 0x4d6c4, installed over the generic 0x1d8e8 by
// the design init 0x4df8a; tSHIPYARD-4b F2..F4, witness-audited):
//   ICON FIRST (0x4d704..0x4d70b): gizmos.shp RECORD == THE GIZMO ID (slot
//     WORD [0x6fd7c] == 28 per the tSHIPYARD1 F7 residency census; count 76
//     == gizmo rows, no remap) at ANCHOR (rowX+0x3f, rowTop+0x2d) plus the
//     record's signed bbox; records are centred (L=-33..-34, T=-36) so the
//     68x52 sprite lands x 516..583 / y rowTop+9..+60 — the witness icon ink
//     spans exactly that (design2_defenses_game.png, F4d).
//   NAME SECOND (0x4d710..0x4d740): pen 0xf3 white (the 0x2fb8f straddle leg
//     writes 0xf3 to [surface+0xf3] — NOT 0xff), NO background fill (flags 8
//     -> `and al,0x80` false at 0x2fb52), glyph band at rowTop+2, CENTRED ON
//     THE ANCHOR COLUMN x = X0+1+63 = 549 (F4c: the six witness names span
//     43..90 px with centres 548.5/549/548.5/549/549.5/549 — REFUTES the
//     left-aligned reading; the 0x2fb38 alignment branch reads stack-high
//     halves, statically undecidable, so the witness IS the measurement).
//   SELECTION: 0x4d6cc `test ecx,ecx / je 0x4d6dc` SKIPS the 0x5e940(0x96)
//     fill unless the paint loop's ecx != 0; the loop sets ecx = -1 ONLY on
//     the row index == [win+0x8cf] (0x32a81..0x32a97 setne/dec). [win+0x8cf]
//     inits 0xffff (0x325d5/0x326fd/0x33135) and is written ONLY by the list
//     click path 0x3326a — so the bar is a SOLID palette-0x96 row fill that
//     appears ONLY AFTER A RAIL CLICK; a fresh-open screen shows none (F4a:
//     zero 0x96 px in the GIZLIST rect across all twenty t253 screens; the
//     corpus's only 0x96 region is the map RACES window 474,286-632,316).
//     The port mirrors this with a separate rail cursor (designRailCursor,
//     -1 = never clicked). WHY the vendor's pre-click fill never lands on
//     screen stays an OPEN SEAM (F4b) — the bar is ported from the static
//     law (0x96 over the row rect), not from a witness.
inline constexpr int kGizListTop = 89;      // first-row TEXT top (rowTop+2)
inline constexpr int kGizListRowTop = 87;   // first-row RECT top (Y0+1)
inline constexpr int kGizListPitch = 64;    // [win+0x8c9]=0x40, init 0x4df95
inline constexpr int kGizListX = 485;       // windows.txt GIZLIST X0
inline constexpr int kGizTextDx = 63;       // icon/text anchor x offset (0x3f)
inline constexpr int kGizIconDy = 45;       // icon anchor y offset (0x2d)
inline constexpr int kGizSelBarPal = 0x96;  // selection bar palette (0x4d6ce)

// THE RAIL'S OWN BACKGROUND + FRAME (tP10-SHIPBGR, docs/re/
// _wip_tP10SHIPBGR.md F2/F3). The TYPE-10 list window class paints these
// ITSELF in its paint prologue 0x32950, BEFORE the row loop:
//   0x3295c mov al,[win+0xc5] / 0x32967 call 0x5e940  = fill the WHOLE
//     window rect 485,86-632,471 with the window's BACKGROUND colour byte;
//   0x3297d mov al,[win+0xc4] / 0x32983..0x329ef five 0x5bf71 line calls =
//     the four rect edges in the window's BORDER colour byte.
// Both bytes are TYPE-10 ctor constants, written ONCE (byte-wide scans find
// exactly one [win+0xc4] writer and four [win+0xc5] writers in the image;
// the GIZLIST's ctor is the one that sets them):
//   0x32589 mov byte [ecx+0xc4], 0x31   -> border palette 0x31
//   0x32596 mov byte [ecx+0xc5], 0xf2   -> background palette 0xf2
// WITNESS (t253 design2_defenses_game.png, F2): the rail interior IS palette
// 0xf2 navy (43788/57128 px = 76.6%) and EVERY one of the 1060 perimeter
// samples of rect 485,86-632,471 is palette 0x31 (33,56,57); the navy extent
// is EXACTLY x 486..631 / y 87..470 = the rect inset by the 1-px frame. The
// frame's edge lengths match the 0x5bf71 rect arithmetic exactly (H+1 = 386
// px columns at x=485 and x=632; W+1 = 148 px rows at y=86 and y=471).
// The port never ported this prologue, so the rail showed the app backdrop
// (16,16,24) through the 8shipdes.tmp chrome, which writes ZERO pixels inside
// the rail rect (F4). EVIDENCE ROLE: PRESENTATION only (D46).
inline constexpr int kGizListBgPal = 0xf2;      // 0x32596 [win+0xc5]
inline constexpr int kGizListBorderPal = 0x31;  // 0x32589 [win+0xc4]
inline constexpr Rect kGizListRect{485, 86, 632, 471};  // windows.txt GIZLIST

// THE ROW GEOMETRY LAW as one pure function (tSHIPYARD-4b F2/F3/F4c; pinned
// test_shipdesignrail_tshipyard4b). Row r's RECT is [Y0+1 + r*pitch,
// +pitch-1] (paint loop 0x32a48: first top = win.y0+1, next top = prev
// bottom+1, bottom = top+pitch-1 clamped to Y1-1). Inside the row the vendor
// paints at the ANCHOR COLUMN x = X0+1+0x3f (0x4d706 push 0x3f, added to the
// paint struct's x0 at 0x5cb44): the ICON at anchor y = rowTop+0x2d plus the
// record's signed bbox (0x4d704 push 0x2d + rec+8/+0xc), and the NAME CENTRED
// on the same anchor column at y = rowTop+2 (0x4d710..0x4d740; the centring
// is the WITNESS's, not the static path's — 0x2fb38's alignment branch reads
// stack-high halves and is statically undecidable, while the six t253 names
// span 43..90 px with centres 548.5..549.5 = anchor 549 +- half-width).
struct GizRowGeom {
    int rowTop;    // rect top
    int anchorX;   // icon/text anchor column
    int iconDy;    // icon anchor y = rowTop + iconDy (bbox added by caller)
    int textY;     // name glyph-band top
    int textX;     // name left x for a name of width textW (centred)
};
inline GizRowGeom gizRowGeom(int row, int textW) {
    GizRowGeom g;
    g.rowTop = kGizListRowTop + row * kGizListPitch;
    g.anchorX = kGizListX + 1 + kGizTextDx;
    g.iconDy = kGizIconDy;
    g.textY = g.rowTop + 2;
    g.textX = g.anchorX - textW / 2;
    return g;
}

// Rows for tab `sendMessage` as gizmo indices (file order within the
// category in file order — the t264 GIZLIST ORDER LAW, same table as
// gizmoListForTab). Empty for HULL (50) / non-tabs.
std::vector<int> shipDesignGizmoRows(const std::vector<ascend::game::Gizmo>& gizmos,
                                     int sendMessage);
// THE RAIL LIST IS RESEARCH-GATED (tSHIPYARD-3 F9, 0x4dcb4 called from the
// category selector 0x4e5e4): it walks the runtime gizmo table and lists an
// entry iff entry[+0x0] == the selected CATEGORY **AND** (entry[+0x3] == 0xff
// **OR** restree row entry[+0x3] carries the owner's bit at byte +3 — the
// OQ-013 ownership byte, which the port models as requiresAvailable /
// techRowOwnedFor). Placement itself (0x49698) has NO research gate:
// availability is enforced at the RAIL, never at the slot.
std::vector<int> shipDesignRailRows(const std::vector<ascend::game::Gizmo>& gizmos,
                                    int sendMessage,
                                    const std::vector<bool>& ownedTech);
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

// THE DRYDOCK VIEWPORT (t631-SHIPBUILD2-R1, docs/re/_wip_t631SHIPBUILD2R1.md
// F2..F7). The state-8 paint FUN_0004e6fc paints the DESIGN SCREEN's 3D-view
// box as ONE 1:1 SHAPE BLIT, not a live render:
//   TRIGGER  msg 1 (window open, handler 0x4dd50 arm 0x4df31) and msg 0x32
//            (the HULL button, arm 0x4de2e) both set [win+0xc1] = -1;
//   PREDICATE 0x4ea3f `cmp dword [win+0xc1],0 / je 0x4eae3` (skip the leg);
//   PRESENTATION 0x4ea4c..0x4ead9: clear rect {7,0x72,0x141,0x150}
//            (FUN_0005e940), fetch cache 0x9f10c slot WORD[0x6fd6e +
//            2*player-owner] (0x4ea81..0x4ea98 — the roster-keyed slot law,
//            the same shape as the smship WORD[0x6fd60+2*owner] family),
//            selector = BYTE[design+0xaa] = THE HULL CLASS (0x4eabd/0x4eac5
//            `mov eax,[design+0xa7]; sar eax,0x18` — 0xa7+3 == 0xaa, the very
//            byte hullCycleNext writes), blit FUN_0005caac with the SAME rect
//            struct as the clip, then [win+0xc1]=0 (one-shot).
// The art: DATA\DKSHIP%02d.SHP (string 0x83740, preloaded per race row by
// FUN_00023388 from byte[row+7] = the species lib id). 21 libs x EXACTLY 4
// records x 315x223 (bbox-diff quad 0,0,314,222), one HULL CLASS per record
// at a different camera angle (measured: all 21 libs decode clean under the
// port's own ShapeLibrary law, scripts/t631SHIPBUILD2R1_dkship.py 84/84
// records).
// The rect is 315x223 INCLUSIVE (7..0x141, 0x72..0x150) against the record's
// bbox-diff dims 315x223 — the record exactly fills the viewport, nothing
// clipped (5caac.c clips against the rect inclusively; 321-7+1 == 315).
inline constexpr int kDrydockX0 = 7;     // 0x7
inline constexpr int kDrydockY0 = 0x72;  // 114
inline constexpr int kDrydockX1 = 0x141; // 321
inline constexpr int kDrydockY1 = 0x150; // 336
// The record index IS the hull class (0..3); a lib holds exactly 4.
inline constexpr int kDrydockRecords = 4;
inline constexpr int kDrydockLibCount = 21;  // one lib per species (00..20)
// The dkship libs live in the ascend02 data dir (extracted/ascend02/data/,
// git-tracked since the seed commit — the same dir lgrace/intro art uses).
inline constexpr const char* kDrydockLibDir = "extracted/ascend02/data";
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

// ---- THE HULL GRID (tSHIPYARD-3, D44 ship-builder "no way to place modules
// on the ship"). Law docs/re/_wip_tSHIPYARD3.md F3..F7, all read from the
// SHIPDESSCREEN handler 0x4dd50 with the recursive-descent disassembler:
//
// THE LATTICE (pick 0x4d748 msg 8 + repaint 0x4e6f8, cross-checked 55/55 by
// scripts/tSHIPYARD3_picklaw.py): 14 rows (0x4d7e2 `cmp edx,0xe` / 0x4e7c4
// `cmp esi,0xe`), per-row LEFT/WIDTH tables (obj1 intra 0x684c/0x685c,
// file 0x893fc/0x8940c, identical in RAM in 4141/4141 saves):
//   LEFT  = {0,0,1,2,3,4,5,5,4,3,2,1,2,3}
//   WIDTH = {2,3,3,3,3,3,3,4,5,5,5,5,3,1}
// and a per-hull-class per-row MASK byte at obj1 BSS intra 0x764cc
// (MASK[class + 4*row]); valid cell (row, bit c) iff bit c of that byte is
// set, c < WIDTH[row]. THE MASK IS THE HULL SILHOUETTE: the popcount of each
// class's masked bits over the 14 rows is EXACTLY the cap law {5,10,15,25}
// (tSHIPYARD3_grid.py, 4141 saves, one distinct mask across the corpus) —
// independent confirmation of ships.md S18's cap table.
// Cell centre (the pick's hit-diamond centre == the paint's sprite origin,
// 0x4e7e4/0x4e7ed + the +0x12/+0x24 per-column advance, F7). AXIS
// ASSIGNMENT (F6 correction, settled by the msg-4 rect test 0x4e3c6 bounds
// ebx against [win+8]/[win+0x10] = x0/x1 and the handler prologue 0x4dd56
// stores ebx at [esp+4], ecx at [esp], and msg 8 calls the pick with
// edx=[esp]=Y, eax=[esp+4]=X): the pick's 18-pitch axis (origin 0x94) is
// SCREEN Y, its 36-pitch axis (origin 0x16f) is SCREEN X:
//   SCREEN X = 0x193 + 36*(LEFT[row] + c - row)     (36-pitch)
//   SCREEN Y = 0xa6  + 18*(LEFT[row] + c + row)     (18-pitch)
// All 55 valid cells land inside the SHIPDESSCREEN manifest rect
// 7,114..476,472 (X 43..439, Y 166..454): the grid runs from the panel's
// bottom-left corner (row 13 at 43,454) up to its top-right (row 0 near
// 403,166), matching the t253 witness work/screens/t253/design2_defenses.png.
// THE CELL INDEX the vendor writes is the ROW-MAJOR ORDINAL AMONG VALID CELLS
// (pick 0x4d83a..0x4d8bf popcount sum, seed ebx=-1 and the clicked bit
// INCLUSIVE; paint 0x4e934 increments its slot counter only on DRAWN cells —
// the two agree by construction, 55/55 in the script).
// THE SLOT WRITE (msg 4 arm 0x4e3bb -> 0x49698, F2): slot byte =
// design + 0xab + 7*ordinal (0x496a3 `lea edx,[ebx*8]; sub edx,ebx` = 7x —
// 25 slots x 7 = the 175 bytes up to the cap field +0x15a). Refuse iff
// ordinal > cap (0x4969b, idx==cap ADMITTED — the ships.md phantom slot) or
// the SAME gizmo id is already in that slot (0x496b4); filled[+0x15e]++ only
// when the slot was empty 0xff (0x496b8). Slot byte 0 == gizmo record index,
// 0xff == empty; the paint refuses ids >= 0x4c = 76 = gizmos.txt's row count
// (0x4e8cb `cmp bh,0x4c` else error 0x2a428) — the slot byte IS the gizmo id.
// RIGHT-CLICK REMOVE (msg 5 arm 0x4e485 -> 0x496e4): same pick result in
// ds:0x6974, clears the slot (0xff) and decrements filled iff it was non-empty.
inline constexpr int kHullGridRows = 14;  // 0x4d7e2 / 0x4e7c4
inline constexpr int kHullGridLeft[kHullGridRows] = {0, 0, 1, 2, 3, 4, 5,
                                                     5, 4, 3, 2, 1, 2, 3};
inline constexpr int kHullGridWidth[kHullGridRows] = {2, 3, 3, 3, 3, 3, 3, 4,
                                                      5, 5, 5, 5, 3, 1};
// MASK[class][row] (bit c = column LEFT[row]+c). MEASURED from obj1 BSS
// B+0x82bb0+0x764cc in 4141 banked saves — ONE distinct value across the
// corpus (scripts/tSHIPYARD3_grid.py), popcounts {5,10,15,25} == the cap law.
// The Enormous hull's mask still leaves envelope cells unusable (e.g. row 1
// bit 0 and bit 2 clear at class 3): the silhouette is the MASK, not the
// LEFT/WIDTH envelope.
inline constexpr int kHullGridMask[kHullClassCount][kHullGridRows] = {
    {0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x08,
     0x00, 0x00, 0x02, 0x00, 0x00, 0x01},
    {0x01, 0x00, 0x01, 0x04, 0x00, 0x04, 0x00, 0x02,
     0x04, 0x08, 0x08, 0x08, 0x00, 0x01},
    {0x01, 0x02, 0x02, 0x04, 0x04, 0x00, 0x01, 0x01,
     0x09, 0x02, 0x09, 0x04, 0x01, 0x01},
    {0x03, 0x02, 0x05, 0x02, 0x05, 0x02, 0x05, 0x0a,
     0x0a, 0x15, 0x0a, 0x15, 0x02, 0x01},
};
inline constexpr int kHullSlotBytes = 7;   // 0x496a3 lea*8/sub = 7 (F2)
inline constexpr int kHullSlotEmpty = 0xff;
inline constexpr int kGizmoCountMax = 0x4c;  // 0x4e8cb paint bound == gizmos.txt rows

// THE HULL-CLASS NAMES, MEASURED (tSHIPYARD-5 F3, scripts/tSHIPYARD5_hullname.py
// RC=0 over 4141 banked saves — ONE distinct value across the whole corpus):
// DAT 0x78484 + hull*0x14, stride-2 characters, 4 entries =
//   hull 0 "Small", 1 "Medium", 2 "Large", 3 "Enormous".
// The static image at 0x78484 is CODE (t43 stale-DAT law) — 0x49370..0x493a8
// BUILDS this table at scenario load from string-pool indices 0x83..0x86
// through the runtime pool table 0x21a20 (`mov eax,[ecx*4+0x10ba8]`), which is
// why only a save witness counts. Both writers of the DESIGN NAME read it:
// build/init 0x49534 (skipped for player-designed ships) and redesign
// 0x49838..0x49867 (UNCONDITIONAL — tSHIPYARD-3 F10), so changing the hull
// renames the design even over a player-chosen name. The canonical table is
// ascend::game::kHullClassNames (campaign.h, next to the field it fills);
// nothing in this header duplicates it.
//
// THE DESIGN-SCREEN READOUT THIS LABELS (repaint 0x4ebe5..0x4ec30, reached
// from the 0x4e6f8 paint dispatch): sprintf(pool[0x281e] == `%s "%s"%s`,
//   arg1 = DAT 0x74590 + 20*byte[0x12e17 + 494*byte[0x7458e]]  (a NAME TABLE),
//   arg2 = [win+0xab design record] + 0x34                      (the name),
//   arg3 = a suffix built at 0x4ebbb..0x4ebdd from pool[0x1c|0x1d]/pool[0x87]).
// MEASURED (same 4141-save census + scripts/tSHIPYARD5_readout.py): DAT
// 0x74590 stride 20 holds the 20 RACE names (Minions..Chamachies, k=0..19)
// followed by research names (k=20 'Nimbuloids', k=22 'bital Structures',
// k=26 'anetary Exploration', k=37 'perconductivity'), so the table is a
// SHARED name pool, not a race-indexed array; and the index byte
// byte[0x12e17+494*r] is NOT a race permutation (400 saves sampled, 11
// distinct rows; values 255/254/205/173 appear and repeat) — it indexes that
// shared pool. ARG 1'S INDEX LAW IS UNRESOLVED, and the suffix's pool indices
// resolve to tail-shared fragments ('y%s)' / 's you the title of %s') that do
// not compose into a sentence, so NEITHER is ported. NAMED SEAM (tSHIPYARD-5
// residue): the readout's DRAW COORDINATES — the string is handed to
// 0x2fb38(0x7d3a2, 0x7d3aa, buf, ...) with a 20-byte stack struct built at
// 0x4ec51..0x4ec75, and the 15 stat rows below it draw at x=[ebp+0xe]+0x27,
// y=20+14*i (0x4ed06..0x4ed78) from locals this walk did not resolve.

// Cell centre for (class,row,bit) — the paint origin AND the pick's
// hit-diamond centre (F7, 55/55 cross-checked; axes per the F6 AXIS
// ASSIGNMENT above: SCREEN X = 0x193 + 36*(L+c-row), SCREEN Y = 0xa6 +
// 18*(L+c+row)).
inline Pt hullGridCellCentre(int hullClass, int row, int bit) {
    const int l = kHullGridLeft[row];
    return Pt{0x193 + 36 * (l + bit - row), 0xa6 + 18 * (l + bit + row)};
}

// THE HULL-GRID CELL SPRITE LAW (tSHIPYARD-4c, docs/re/_wip_tSHIPYARD4c.md
// F1..F8, measured from the SHIPDESSCREEN paint 0x4e6f8's cell loop
// 0x4e7cd..0x4e93b by recursive descent). Every VALID cell of the hull
// silhouette blits a sprite at the cell centre (hullGridCellCentre) plus the
// record's signed bbox (the 0x5caac anchor law — same idiom the rail icon
// uses, tSHIPYARD-4b); the cell's sprite comes from ONE of four legs:
//   GHOST    hover cell (designHoverCell == ordinal, the [0x89524] analogue)
//            AND a gizmo selected -> the SELECTED gizmo's own gizmos.shp
//            sprite at full opacity (0x4e841: record = [win+0xbb], lib =
//            gizmos slot [0x6fd7c]; NO translucency arg exists in the
//            0x5caac call shape — the ghost is the plain sprite, and it
//            REPLACES the occupant icon on that cell, the legs being the
//            two branches of the same cmp at 0x4e83c).
//   HOVERFRAME hover cell, NO selection -> 8shipdes.shp record 1 (0x4e886:
//            record 1, lib = [win+0x18] = the window's own SHAPEFILE =
//            DATA\8SHIPDES.SHP per the 0x57cdc ctor writer + windows.txt);
//            rec1 is the only tall record, bbox (-36,-18)..(37,18) = 74x37
//            CENTRED.
//   OCCUPIED slot gizmo != 0xff -> gizmos.shp record == gizmo id (0x4e8b2:
//            gate byte [slot+3] == the design record's rec+0xab+7*e byte,
//            the tSHIPYARD-5 slot byte; ids >= 0x4c trip assert 0x27fd).
//   EMPTY    slot == 0xff -> the vendor blits 8shipdes.shp rec0 (0x4e903).
//            tSHIPYARD-4c F8-D read the t253 witness's 17x17 centre patch as
//            "PURE BLACK, draw nothing" — REFUTED by t631-SHIPBUILD2-A F2:
//            the patch could not reach an outline 36 px off-centre, and the
//            user's t631 screenshot shows the decoded rec0 diamond (74x37,
//            bbox (-36,-18), fill RGB(12,32,48), edge RGB(68,108,160)) at ALL
//            five class-0 cell centres (+-2 px, negative controls clean).
//            THE PORT BLITS rec0 AT THE CELL CENTRE (docs/re/
//            _wip_t631SHIPBUILD2.md F2).
enum class HullCellSprite { Ghost, HoverFrame, Occupied, Empty };
inline HullCellSprite hullCellSprite(int slotGizmo, bool isHoverCell,
                                     bool gizmoSelected) {
    if (isHoverCell)
        return gizmoSelected ? HullCellSprite::Ghost
                             : HullCellSprite::HoverFrame;
    return slotGizmo == kHullSlotEmpty ? HullCellSprite::Empty
                                       : HullCellSprite::Occupied;
}
// The hover-frame record inside the window's own shapefile (8shipdes.shp
// rec1; 0x4e886 pushes record 1 with lib [win+0x18]).
inline constexpr int kHullHoverFrameRec = 1;

// THE PICK 0x4d748 verbatim: screen point -> cell ordinal, or -1. Signed
// truncating division exactly as the two idiv pairs do it. `outRow/outBit`
// optional (the paint needs them to draw; the place path needs only the
// ordinal). Clip to the window rect is the CALLER's job (0x4e3c6..0x4e3e8
// does it before calling; the pick itself has no rect test).
int hullGridPick(int hullClass, int x, int y, int* outRow = nullptr,
                 int* outBit = nullptr);

// ---- THE DESIGN SCREEN'S COST / BUILD-TIME READOUT (tSHIPYARD-6, D44 ship
// builder item 9 "the cost/stat readout"). Law: docs/re/_wip_tSHIPYARD6.md
// F1..F3, all read from the SHIPDESSCREEN repaint 0x4eb62..0x4ebe2.
//
// THE COST (0x4a41c, whole function read): the per-HULL table at obj1 intra
// 0x687c is copied to the stack (0x4a424 `mov esi,0x687c; 4x movsd`), indexed
// by the design's hull class `[rec+0xa7]>>24` (0x4a436), then FUN_0004a3d4
// adds one term per OCCUPIED SLOT (0x4a3f0 stride 7, 0x4a3f5 skips 0xff,
// 0x4a3ec bound `i < [rec+0x15a]` — EXCLUSIVE, so the phantom slot at
// index == cap contributes NOTHING) of the gizmo row's +0x46 dword.
// MEASURED (scripts/tSHIPYARD6_cost.py, 4141 saves): the hull table is
// {70, 170, 240, 410} with ONE distinct value across the whole corpus, and
// gizmo row +0x46 IS the Industry column of gizmos.txt — all 76 rows match
// the file exactly, zero variation between saves.
inline constexpr int kHullBuildCost[kHullClassCount] = {70, 170, 240, 410};

// FUN_0004a41c: hull cost + sum of the module industry values. The caller
// supplies ONE value per slot in [0, cap) — the EXCLUSIVE bound above is the
// caller's loop bound, matching kHullCapTable as the inclusive-max cap law.
inline int designBuildCost(int hullClass, const std::vector<int>& moduleCost) {
    const int base = (hullClass >= 0 && hullClass < kHullClassCount)
                         ? kHullBuildCost[hullClass]
                         : 0;
    int sum = 0;
    for (int c : moduleCost) sum += c;
    return base + sum;
}

// FUN_00047010(cost, IND, acc) -> days, and the SUFFIX the readout appends.
// The vendor (0x4eb98..0x4ebe2): IND = u16 [dest+0x44], acc = u16 [dest+0x50]
// of the order-destination object (ds:0x43508); days = 0x47010(cost, IND, acc)
// = IND <= 0 ? 0xffff : max(1, (cost-acc-1)/IND + 1) — the same shape the
// planet status line already uses (ui/statuslist.h statusDays).
// `days < 0` IS the 0xffff sentinel: 0x4ebaf `cmp eax,0xffff / je 0x4ebe5`
// jumps PAST the suffix sprintf INTO the name sprintf, so the sentinel
// suppresses ONLY the suffix — the name line always paints (tSHIPYARD-6 F3,
// correcting tSHIPYARD-5 F3/F5, which read the compare as -1 and read the
// jump target as "skip the whole readout").
// The suffix text is MEASURED, not guessed: FUN_000218b4 (0x218b4..0x21a1f)
// BUILDS the string pool DAT 0x10ba8 by parsing "static.txt" (resource 0xa1f
// = obj1 0x835cf), one entry per QUOTED RECORD, cap 200, terminated by a record
// starting "end". A RECORD IS NOT A LINE: 0x340e8 hands back one line and the
// loader keeps scanning to the closing quote, so a record may span lines (four
// of them do). Emulating that loader over extracted/ascend00/static.txt yields
// EXACTLY the 191 entries the runtime count [0x12e0c] reports, reproduces
// 190/190 of a banked save's pointer deltas (ptr[i+1]-ptr[i] == len(entry_i)+1)
// and agrees with 116/116 of the file's own "// N" index comments
// (scripts/tSHIPYARD6_pool.py). That resolves the three indices the readout
// uses:
//   pool[0x87] = " (%d Day%s)"   the format
//   pool[0x1c] = ""              days == 1   (0x4ebbb branch)
//   pool[0x1d] = "s"             days  != 1  (0x4ebc2 branch)
inline std::string designBuildSuffix(int days) {
    if (days < 0) return std::string();  // 0xffff: no estimate, no suffix
    return " (" + std::to_string(days) + (days == 1 ? " Day)" : " Days)");
}

// THE FULL READOUT LINE (tROSTERREADOUT): the pool-0x281e format verbatim.
// 0x4ebe5..0x4ec30 sprintf's `%s "%s"%s` (obj1 0x853ce, pushed raw at
// 0x4ec25 — NOT through the 0x21a20 pool table, tSHIPYARD-5 F5) with
//   arg1 = DAT 0x74590 + 20 * byte[0x12e16 + 0x1ee*r + 1]  (0x4ebf7..0x4ec1f)
//          = the PLAYER's race name: byte +1 of the player's diplomacy row
//          IS its specnum (writer 0x3e6bc row+1 = specnum, income-law
//          S-TSYSSCR20/21), and DAT 0x74590 is the 21-race SPECNUM name table
//          (Minions..Nimbuloids) — byte-constant across 81/81 distinct save
//          combos and identical to static.txt's race block lines 302-323
//          (scripts/tROSTERREADOUT_names.py, RC=0). The port's equivalent of
//          the dip-row byte is Campaign::speciesRoster()[0] (tSYSSCR-21:
//          "Index 0 = playerSpecies"), so arg1 == kRaceNames[roster[0]].
//   arg2 = design record +0x34 (designName; port field ShipInTransit::
//          designName, tSHIPYARD-5)
//   arg3 = the build-time suffix above (tSHIPYARD-6 F1/F3; the 0xffff
//          no-estimate gate 0x4ebaf jumps INTO this sprintf, so the name
//          line always paints and only the suffix is suppressed).
inline std::string designReadout(const std::string& raceName,
                                 const std::string& designName, int days) {
    return raceName + " \"" + designName + "\"" + designBuildSuffix(days);
}

// THE FIVE STAT BARS (tSHIPYARD-6b, design-screen paint 0x4ecf7..0x4ed78).
// Five bars, one row each, of up to 15 cells of shipicon.shp art. Bar i
// (0=WEAPONS,1=SHIELDS,2=DRIVES,3=SENSORS,4=POWER) draws record 7+i of the
// shipicon lib at y = 27 + 14*i (panel-relative, the +7 clip-origin offset
// folded in), cells at x = 47 + 14*j for j = 0..14. The bar's clip x1 is
// 46 + (stat*14)>>2 (signed), so cell j is VISIBLE iff 47+14j < x1, i.e.
// stat >= 4j+1; the boundary cell may paint PARTIALLY (clip cuts mid-sprite).
// stat <= 0 paints nothing. The five stat values are the design record's
// sums: rec+0x00 = module Level (gizmo col +0x52) over weapon rows (cat 0),
// rec+0x04 = Level over shield rows (cat 1), rec+0x10 = hull drive base
// ([rec+0x14], measured 0 for all 70791 banked ship rows) + Level over drive
// rows (cat 2), rec+0x20 = Level over scanner rows (cat 3), rec+0x18 = the
// Power column (+0x66) over generator rows (cat 4) — save-census exact on
// 5-6 rows per category (scripts/tSHIPYARD6b_statcensus.py).
// Returns the number of visible cells for one bar's stat value (cells j=0..n-1
// are the visible prefix; partial-cell counts as visible).
inline int designStatBarCells(int stat) {
    if (stat <= 0) return 0;
    const int x1 = 46 + (stat * 14) / 4;  // 0x4ed3d imul 14 / sar 2
    int n = 0;
    for (int j = 0; j < 15; ++j)
        if (47 + 14 * j < x1) ++n;
    return n;
}

// Valid-cell test (the mask gate alone; used by the painter).
inline bool hullGridCellValid(int hullClass, int row, int bit) {
    return row >= 0 && row < kHullGridRows && bit >= 0 &&
           bit < kHullGridWidth[row] &&
           ((kHullGridMask[hullClass][row] >> bit) & 1) != 0;
}

// ---- THE SELECTED-DEVICE BOX (tP9-SHIPBUILD-B2) -------------------------
// Law docs/re/_wip_tP9SHIPB2.md W1..W6 (paint FUN_0004e6fc block
// 0x4e940..0x4ea3c, class table 0x88ac4 slot 3). EVIDENCE ROLES:
//   TRIGGER   the rail's select-change msg 0x1c01 -> handler 0x4ddaf writes
//             [win+0xbb] = the picked gizmo id (tSHIPYARD-3 F8/F9); the
//             category buttons 0x4e5e4 reset it to 0xff then auto-select the
//             rail's first row; msg 1 (open) opens category 4 = ENERGY.
//   PREDICATE 0x4e95d `cmp byte [win+0xbb],0xff / je 0x4ea3c` — with NO
//             selection the whole box body (fill, icon, name) is skipped.
//   PRESENTATION 0x4e96a..0x4ea2a (W2): fill the rect with palette 0xf2,
//             blit gizmos.shp record = the selected id at the anchor
//             (x0 + ((x1-x0)>>1), y0 + 0x3a) + the record's signed bbox,
//             then draw the gizmo's NAME centred at the top of the box.
// THE RECT (0x4e96a..0x4e97e writes struct {0x484f8, 0x13b, 7, 0x1dc, 0x69}):
inline constexpr Rect kSelDeviceBox{0x13b, 7, 0x1dc, 0x69};  // 315,7,476,105
// The icon anchor (0x4e9a0 arg4 = (x1-x0)>>1 = 80; 0x4e9ab arg5 = 0x3a = 58;
// 0x5caac adds the struct's x0/y0 then the record bbox). Verified against the
// t688 witness: gizmo 28 (bbox -33,-33..34,15) lands at 362..429 x 32..80
// where the witness measures 362.8..431.4 x 30.8..79.4 (+-2 px calibration).
inline constexpr int kSelDeviceIconDx = 80;   // (0x1dc-0x13b)>>1
inline constexpr int kSelDeviceIconDy = 0x3a; // 58
// The name line: text object 0x7d382 = the SMALL face (h=8, fnt.md), pen
// 0xf3 (0x2fb96 stores stack-arg2's low byte into [surface+0xf3]), flags
// 0x42 — a bit NO leg of 0x2fb38 tests (the flag census over 0x2fb38..0x2fe20
// hits 0x80/0x10/0x1/0x4/0x8/0x2/0x20 only), so the placement legs are the
// same ones the tSTYLEBLOCK-calibrated readout call exercises with flags 0x2:
// x = x0 + (x1-x0-w)/2 centred, y = y0 + 3 (ebx=3 at 0x4ea1c == the readout's
// ebx=3 at 0x4ec66, whose y=y0+3 was witness-measured at +-1 px).
// Witness: the B2 name ink measures y 9.4..16.8 (8-px face at y=10) centred
// at x 397.5 vs the box centre 395.5.
inline int selDeviceNameX(int textWidth) {
    // The SAME centring the shipped readout site uses (tSTYLEBLOCK, witness
    // +-1 px): x = x0 + (x1-x0-w)/2. Flags 0x42 exercises no leg that flags 2
    // does not (bit 0x40 is untested in 0x2fb38), so the placement legs are
    // identical to the calibrated call's.
    return kSelDeviceBox.x0 + ((kSelDeviceBox.x1 - kSelDeviceBox.x0 - textWidth) / 2);
}
inline constexpr int kSelDeviceNameY = kSelDeviceBox.y0 + 3;
// The fill colour: 0x4e983 pushes 0xf2 into the 0x5e940 fill; game.pal[0xf2]
// = (3,8,12) raw = (12,32,48) converted, and the witness's box fill measures
// (12,32,48) EXACTLY (81.4% of the box area).
inline constexpr int kSelDeviceFillPal = 0xf2;

// ---- tP9-SHIPBUILD-B3: THE DESIGN SCREEN'S BLACK FIELDS + RACE FLAG ------
// Law: docs/re/_wip_tP9SHIPB3.md W2/W6/W8/W9 (vendor paint FUN_0004e6fc).
// Two PROLOGUE fills run FIRST every paint pass (0x4e745/0x4e787, both
// `push 0; call 0x5e940` — arg2 = palette INDEX 0 = game.pal[0] = (0,0,0),
// same fill-helper arg shape the B2 box proved with 0xf2):
//   RIGHT COLUMN  rect {0x14a,0x72,0x1dc,0x1d8} = 330,114..476,472
//   HULL-CELL BOX rect {7,0x159,0x149,0x1d8}   = 7,345..329,472
// Both cover the 8shipdes.tmp chrome inside them (t253 native witness:
// 83% palette-0 black in each region of the original; the rewrite showed
// the backdrop navy (17,20,30) through). Painted BEFORE the grid loop, so
// hull-cell diamonds and drydock art (drawn later) layer over them exactly
// as in the vendor pass order (W9).
inline constexpr Rect kDesignRightColBox{0x14a, 0x72, 0x1dc, 0x1d8};
inline constexpr Rect kDesignHullBox{7, 0x159, 0x149, 0x1d8};
// THE NAME-BOX BLACK GROUND (0x4eae3 leg, [win+0xbd]-dirty-gated; the port
// repaints every frame so the dirty flag needs no port state — W4): rect
// {7,7,0x130,0x66} = 7,7..304,102 filled with palette 0 at 0x4eb1f, THEN
// the race flag, THEN the readout name + stat bars (all painted later in
// this same screen block). t253 native witness: the box is 93% pal-0 black.
inline constexpr Rect kDesignNameBox{7, 7, 0x130, 0x66};
// THE RACE FLAG (0x4eb39..0x4eb4b -> 0x53dd8/0x53e58): raceflag.shp
// (cache slot WORD[0x6fd84]==32, t427 measured) record = the PLAYER RACE
// (BYTE ds:0x7458e; the port analogue is playerSpecies(), the t426 plaque
// precedent at ui.cpp:3884 which pixel-matched the refcap), blitted at the
// rect origin + (3,3) = SCREEN (10,10) — call args x=3,y=3 (ebx=3 at
// 0x4eb2f feeds both via the stack pair; 0x5cf96 gets rect,y,payload,
// race,x) and raceflag rec0's bbox is (0,0) 15x25 (decoded with the port's
// own shp.h law), so top-left == anchor. MEASURED on the native t253 shot:
// pal-19 outline columns at EXACTLY x 10 and 24 (25 px tall), rows y 10
// and 34 (15 px wide). NO separate frame draw exists in this leg (the
// record carries its own full outline + 0xf2 navy interior + green glyph
// pal 10..13 — all OUTSIDE the 0x53e58 ramp window 15..19, so the port's
// native-colour blit is exact; the ramp tint for records that DO use
// 15..19 stays named seam T427-D).
inline constexpr int kDesignFlagX = 10;   // 7 + 3
inline constexpr int kDesignFlagY = 10;   // 7 + 3
// NAME SOURCE: the gizmo-table row's +0 pointer (0x4e9e7
// `eax = ([win+0xb8]>>0x18)*0x6a + 0x7650c` -> sprintf "%s") = the gizmo's
// NAME with the loader's '^'->' ' word-join already applied (research.md
// §6a — RAM names never contain '^'), i.e. campaign gizmoAt(id)->name.

// ---------------------------------------------------------------------------
// tP10-SHIPNAME — THE SHIP-NAME POPUP (docs/re/_wip_tP10SHIPNAME.md F1-F7).
//
// THE VENDOR FLOW (D46 chain, all addresses from work/ascend_restored.bin):
//   TRIGGER   PLANETALLOC msg-1 (window SHOW) tail 0x3ab55: the ship-arm cell
//             WORD[w+0xb0] != 0xffff -> stager 0x3c978 (SOLE caller 0x3ab65).
//             w+0xb0 is armed by the planet row-pick/tile-arm (0x3b36f/0x3b4c9
//             read it, msg 0x34 senders 0x3b38b/0x3b4e9) — i.e. only the
//             PLANET-screen route arms it; the fleet-row msg-5 route
//             (0x51f5d) opens the design screen WITHOUT arming, so leaving
//             THAT route shows no dialog. The stager fires when the planet
//             window REOPENS after the design screen is left — the user's
//             "on exit" observation.
//   PREDICATE [SHIPDESSCREEN+0xab] != 0 (a design record is bound, 0x3c9ab).
//             No binding -> NO dialog (0x3c9c0 suppresses via the staging
//             global [0x74520]=0) AND the armed order is cancelled
//             (0x3c9ce..0x3c9fc). The predicate is the BINDING, not
//             "components placed" — a just-ordered ship always has the
//             kind-1 record, so the dialog fires even with an empty grid.
//   RESOLVER  0x55748 modal text-entry dialog (called 0x3ab89 after the
//             planet window hides at 0x3ab6a): title getter(34) "Name Your
//             Ship" (0x3c9a1), buffer = design record +0x34 EDITS IN PLACE
//             (0x3c999 + 0x33c34 binds the caller's buffer, prefilled by the
//             strlen scan), maxlen ecx=0x14=20 (0x3ab89), ONE "OK" button
//             (getter 30, msg id 0 at 0x5596d) — NO cancel button; Escape
//             returns the same OK value (tEVQESCAPE EP-6: runner 0x5526c
//             returns [core+0x48a2]=0). ONE-SHOT: w+0xb0 cleared 0x3ca6d,
//             staging global cleared 0x3aba0.
//             The rename title getter(35) "Rename Your Ship?" needs
//             [SHIPDESSCREEN+0xc9]==-1 (0x3ca03); both UI-reachable binders
//             pass 0 (0x3b8a3, 0x51f75) — the -1 binder 0x4d99c is UNTRACED
//             (named seam N2), so the port ships the NAME leg only.
//
// DIALOG GEOMETRY (0x55748 verbatim; edi=0x9b=155 at 0x55777):
//   band y: h = 4*w("A")+5 (0x55767 measures pool string 0x2d57='A' on font
//   handle 0x7d3a2; 0x55772-0x5577c), y0 = (480-h)/2, y1 = y0+h
//   (0x557d1-0x557e7). field x: (640-155)/2 .. +155 (0x557c2-0x557d9) =
//   242..397. OK button (widget 2): x = field.x1 - okw - 10 .. field.x1 - 3
//   (0x55886-0x55897), y = field.y1 - w("A") - 5 .. field.y1 - 2
//   (0x5589a-0x558ac). EDITWND (class 0xc1, 0x558f1): inset x+15 (0x5592b/
//   0x55934), y = field.y0 + w("A") + 8 .. + h + 8 (0x5593e-0x55956).
//   NAMED SEAM N3: 0x2f824's font handle 0x7d3a2 is unread; the port uses the
//   big face (the title is drawn on it in the port's popups) — the band
//   height is the MEASURED formula either way.
inline constexpr int kShipNameMaxLen = 0x14;  // ecx at 0x3ab89 (and 0x3b08c)
inline constexpr int kShipNameBandW = 0x9b;   // edi 0x55777
inline constexpr const char* kShipNameTitle = "Name Your Ship";  // getter 34
inline constexpr const char* kShipNameOkLabel = "OK";            // getter 30

// Band height from the title-glyph width (0x55767 measure: eax*4+5).
inline int shipNameBandH(int titleGlyphW) { return titleGlyphW * 4 + 5; }
inline Rect shipNameFieldRect(int titleGlyphW, int screenW = 640,
                              int screenH = 480) {
    const int x0 = (screenW - kShipNameBandW) / 2;  // 0x557c2..0x557d9
    const int h = shipNameBandH(titleGlyphW);
    const int y0 = (screenH - h) / 2;               // 0x557d1..0x557e7
    return {x0, y0, x0 + kShipNameBandW, y0 + h};
}
inline Rect shipNameOkRect(Rect field, int okTextW, int titleGlyphW) {
    // 0x55886..0x558ac: x = field.x1-okw-10 .. field.x1-3,
    //                  y = field.y1-w("A")-5 .. field.y1-2.
    return {field.x1 - okTextW - 10, field.y1 - titleGlyphW - 5,
            field.x1 - 3, field.y1 - 2};
}

// THE PREDICATE (0x3c9ab): the dialog opens IFF a design record is bound to
// the window. Port mapping: the design screen's subject — the star's orbiter
// or the queue pair's pending ship design (designOrbiterIdx/designSlotsView).
// `armed` = WORD[w+0xb0] != 0xffff (the planet-screen arm; the fleet-row
// route never arms). The stager ALWAYS consumes the arm (0x3ca6d clears
// w+0xb0 unconditionally), so the caller clears `armed` either way.
inline bool shipNameDialogOpens(bool armed, bool designBound) {
    return armed && designBound;  // 0x3c9b6/0x3c9b8 (suppressed when unbound)
}

// The keystroke filter lives INSIDE the generic class-0xab input widget and
// is UNMEASURED (named seam N1). Port default (labelled): printable ASCII
// 32..126, capped at kShipNameMaxLen. Backspace/Delete are handled by the
// caller (they edit, not append).
inline bool shipNameAcceptChar(unsigned char c, size_t len) {
    return len < size_t(kShipNameMaxLen) && c >= 32 && c < 127;
}

}  // namespace ascend::ui
