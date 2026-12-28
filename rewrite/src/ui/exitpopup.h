// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
// t419: THE CORNER "Exit <ESC>" POPUP LAW (D15 addendum verbatim: "There
// should also be a UI feature where putting the mouse in a corner pops up a
// box that says 'Exit <ESC>', I think you found an image file for that in a
// previous round"). Pure module (no SDL); pins tests/test_exitpopup_t419.cpp;
// working log docs/re/_wip_t419.md F4/F6.
//
// ART [verified, docs/re/shp.md S27 (t344) + S28 (t367) + _wip_d1page.md]:
// mouse.shp records k4..k7 are ONE 78x47 glyph anchored at the FOUR screen
// corners — the painted planes are byte-identical (md5 b2d049bbf5b5, all
// four), and the signed bbox halves are the corner anchors (k4 (0,0), k5
// (-77,-46) bottom-right, k6 (77,0) top-right-ish, k7 (-8,-8); the vendor
// painted the same prompt tucked into each corner). The glyph reads "Exit
// <ESC>" (white + lime text, beveled frame — t344 vision of the render).
// The library's canonical dims gate refuses k5..k7 (zero half of the signed
// pair); the t367 CORNER-ANCHOR FALLBACK (shp.cpp, D1 ruling KEEP) decodes
// EXACTLY those three. k9/k10/k11 in the directory carry the same 78x47
// signed bboxes (measured this session: k9 (0,0)-(77,46), k10 (-77,0)-(0,46),
// k11 ...); the port blits the FALLBACK-DECODING record (record 5 decodes
// 78x47 via the signed path) and declines with no-op when the lib refused.
//
// TRIGGER LAW [MEASURED tP19-CORNERPROBE 2026-12-28 — no longer a port
// default]: the vendor's corner predicate is EXACT-PIXEL EQUALITY, extent
// 1 px, NOT a probe band. Static: fn_0x54650 0x5473b..0x54783 computes the
// corner index [core+0x24da8] from `test X,0` / `cmp X,0x27f` / `test Y,0` /
// `cmp Y,0x1df` — no subtraction, no threshold immediate — so it is nonzero at
// exactly four pixels of 640x480: (0,0)=0, (639,0)=1, (0,479)=2, (639,479)=3.
// Live witness: scripts/tP19_corner_index_live.py, 13/13 probes with all three
// guards ([core+0x24da4], [core+0x489e], [core+0x4226]>>16) clean — the four
// exact corners read 0/1/2/3, (639,460) and (620,479) (one axis exact) read
// -1, and every interior probe reads -1. docs/re/_wip_tP19CORNERPROBE.md F1/F3.
// The prior value 24 was a LABELLED PORT DEFAULT ("no vendor capture covers
// the corner probe") and it was WRONG in the player-visible direction: 24 made
// the 78x47 glyph box (562,433)-(639,479) swallow three of the seven
// RACECONTROLS filter slots (strip 474,442-632,472; slot 7 centre (619,457)
// read index -1 on the vendor — tP18 F11).
// The vendor's EFFECT is a corner-anchored CURSOR SHAPE (mouse.shp k4..k7,
// shape id = index+4 via 0x5479d `lea edx,[eax+4]` -> fn_0x5a1e4 -> fn_0x30a60),
// not a painted overlay; at the exact corner pixel the flush overlay used here
// coincides with the measured flush glyph bbox (docs/re/_wip_tP19CORNERPROBE.md
// F4). The vendor's separate EXIT trigger — left button HELD (0x549d1) while
// the index != -1 -> fn_0x57020 POP-STATE (0x549e9..0x54a1c) — is a different
// input edge; the click leg below shares this predicate, which is consistent
// with it, but the held-button repeat semantics are NOT ported.
// Cursor-shape-mechanism residue (named, NOT ported): the vendor's glyph paint
// was witnessed flush at TL/BL/BR and ABSENT at TR, yet two later sweeps saw
// no glyph at any corner while the index read 0/1/2/3 — the per-window cursor
// chooser fn_0x1be10 likely overwrites k4..k7 back to the window's own shape.
// The PAINT trigger is therefore not fully closed per D46; do not re-shape
// this module to a cursor-shape model until it is.

#include "ui/layout.h"

namespace ascend::ui {

// Measured, not defaulted: 1 px = the vendor's exact-pixel corner predicate
// (see the TRIGGER LAW above; tP19CORNERPROBE F1 static + F3 live 13/13).
inline constexpr int kCornerProbePx = 1;   // [measured tP19-CORNERPROBE]
inline constexpr int kExitGlyphW = 78;      // [verified signed bbox W]
inline constexpr int kExitGlyphH = 47;      // [verified signed bbox H]
inline constexpr int kExitGlyphRec = 5;     // the t367-decoding record

enum class ExitCorner { None, TopLeft, TopRight, BottomLeft, BottomRight };

// Corner whose probe box contains (px,py) inside a w x h field; None else.
// Edges are inclusive of the screen edge itself.
ExitCorner exitCornerFor(int px, int py, int w, int h,
                         int probe = kCornerProbePx);

// Where the glyph is PAINTED for corner c (tucked inside the screen, the
// vendor anchor posture: flush to the two corner edges).
Rect exitPopupRect(ExitCorner c, int w, int h);

}  // namespace ascend::ui
