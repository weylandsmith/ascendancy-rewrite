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
// tP19E-CORNERCURSOR — THE AFFORDANCE IS AN OS CURSOR SHAPE, NOT A PAINT
// [MEASURED; docs/re/_wip_tP19E_CORNERTRIG.md F1-F3 +
// docs/re/_wip_tP19E_SUPPRESSOR.md F1..F8. All addresses PAYLOAD, save
// 51.sav, runtime = payload + 0x1aa928.]
//   TRIGGER  fn_0x54650 0x54788 `cmp eax,[core+0x24da8] / je 0x547ab` — the
//            shape is set on the corner-index CHANGE EDGE inside the input
//            pump; there is NO paint site at all (which is why the old "PAINT
//            TRIGGER UNKNOWN" framing never found one).
//   PREDICATE 0x5470e..0x54788, four gates that must all pass before eax
//            leaves -1: [core+0x24da4]==0 (the SHIFT-HELD CURSOR LATCH — see
//            below), [core+0x489e]==0 (no nested modal pump; NOT ported, see
//            the named deltas), [core+0x4226]>>16 != 0 (a nesting counter,
//            high word == 1 in 20/20 saves read, so it never suppressed in any
//            captured state; NOT ported), then the exact-pixel corner test.
//   SHAPE    0x5479d `lea edx,[eax+4]` -> shape index = corner index + 4, i.e.
//            mouse.shp k4..k7 (the cursor object's shape table at [obj+0x733]
//            is the library whose name literal is DS+0x1764 = "DATA\MOUSE.SHP").
//   EFFECT   0x547a6 -> fn_0x5a1e4 -> fn_0x30a60 -> fn_0x64ea9, which keeps ONE
//            (cursor-object, shape-index) pair in globals 0x2e408c/0x2e4074 and
//            re-applies ONLY when one of them CHANGES (0x64ec1..0x64ece). So
//            the vendor has one shape slot, last writer wins, every writer
//            change-guarded — NOT a per-frame paint.
// THE SUPPRESSOR IS NAMED (tP19E-CORNERCURSOR F4): [core+0x24da4] is the
// SHIFT-HELD CURSOR LATCH, not a modal mode. Its input is the global word
// DS+0x484ac, written by fn_0x2a5f0 — INT 16h AH=2 (KEYBOARD SHIFT FLAGS):
// 0x2a611 `and bl,1` (right shift) / 0x2a61e `and dl,2` (left shift) ->
// 0x2a629 `mov dword [0x28a4ac],-1` if either is set, else 0x2a635 stores 0.
// The pump latches it: ENTER 0x54687..0x546af (DS+0x484ac!=0 && latch==0 &&
// [core+0x489e]==0 -> latch:=-1 AND cursor shape:=1), EXIT 0x546b6..0x546d6
// (latch!=0 && DS+0x484ac==0 -> latch:=0 AND cursor shape:=0), INIT 0x54532
// (latch:=0 in the same block that inits the corner index to -1), plus a
// right-button clear at 0x54b10. All four writers and all five readers are
// inside the input pump — no window, dialog, or day-advance code touches it.
// The port's analogue of DS+0x484ac is `SDL_GetModState() & KMOD_SHIFT`:
// KMOD_SHIFT is SDL's OR of exactly the two BIOS bits 0x2a611/0x2a61e read.
// CONSEQUENCE FOR THE CLICK LEG: the vendor's corner click 0x549de reads the
// STORED index [core+0x24da8], and the latch forces that stored index to -1,
// so SHIFT-HELD suppresses the corner CLICK too, not just the glyph.
//
// THE FOUR CORNER RECORDS ARE ONE PICTURE AT FOUR ANCHORS (re-measured from
// extracted/ascend01/data/mouse.shp with the shp.h row grammar): k4 bbox
// (0,0)-(77,46), k5 (-77,0)-(0,46), k6 (0,-46)-(77,0), k7 (-77,-46)-(0,0), all
// 78x47, decoded planes BYTE-IDENTICAL (md5 232964623470c651 x4). Only the
// anchor differs, and hotspot = (-left,-top) — the same expression the port's
// cursor builder already uses — hangs the glyph INSIDE the screen from the
// corner pixel, which is the rect exitPopupRect computes.
//
// NAMED DELTAS OF THIS PORT (each measured, none silently absorbed):
//  (i) SDL cursors are WINDOW-pixel sized; RenderSetLogicalSize scales
//      rendering and mouse EVENTS but not the OS cursor, so on a WM-scaled
//      window the glyph is larger than the vendor's by the window scale. The
//      shipped tGIZMO-TARGETMODE k10/k11 cursors already carry this delta; the
//      corner glyph inherits it rather than introducing it.
//  (ii) The latch's OWN shape swap (shape 1 on shift-press, shape 0 on
//      release, 0x546af/0x546d6) is a SEPARATE affordance with its own trigger
//      chain and is NOT ported here.
//  (iii) Restoring the SDL default arrow instead of mouse.shp shape 0 (the
//      vendor's shape-0 restore at 0x546d6 indexes the same library). The
//      port's arrow-everywhere default is pre-existing and unchanged.
//  (iv) The vendor's modal-abort leg at 0x549e9 (a corner click while a nested
//      pump runs clears [core+0x489e] instead of popping) and its corner-index
//      reset at 0x54a12 are not ported; the port's index self-heals on the next
//      frame, so the worst case is a one-frame flicker.
//  (v) The vendor's per-window cursor chooser fn_0x1be10 re-asserts a window's
//      own shape on hover messages; at the corner pixels the pointer is outside
//      BatModeWnd (7,7,465,472) so the chooser gets nothing and the glyph
//      persists while parked. The port reproduces that with corner-priority on
//      the ONE shared shape slot (ui.cpp installedCursorRec).
// The painted overlay this replaces (t419) is RETIRED: the vendor paints
// nothing at the corner, and the overlay drew 78x47 of pixels that the original
// never drew.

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
// vendor anchor posture: flush to the two corner edges). RETIRED as a paint
// (tP19E-CORNERCURSOR: the vendor paints nothing at the corner — it sets a
// cursor shape); kept because it is the measured anchor geometry the cursor
// hotspot reproduces, and because the click leg still hit-tests it.
Rect exitPopupRect(ExitCorner c, int w, int h);

// THE CURSOR SHAPE RECORD for corner c: 0x5479d `lea edx,[eax+4]` — shape
// index = corner index + 4, i.e. mouse.shp k4..k7 (TL=0,TR=1,BL=2,BR=3, the
// enum order above, verified against the four measured bbox anchors: k4
// (0,0) TL, k5 (-77,0) TR, k6 (0,-46) BL, k7 (-77,-46) BR — each hangs the
// identical 78x47 picture INSIDE the screen from its corner pixel).
// None -> -1: the vendor's else-branch 0x54790 `xor edx,edx` selects shape 0
// (its own arrow); the port restores SDL's default arrow instead (named delta
// (iii) above). [MEASURED tP19E-CORNERCURSOR]
inline int exitCursorRec(ExitCorner c) {
    return c == ExitCorner::None ? -1 : 3 + static_cast<int>(c);
}

}  // namespace ascend::ui
