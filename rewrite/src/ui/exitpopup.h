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
//  (ii) SUPERSEDED by tP19E-SHIFTSHAPE: the latch's OWN shape swap IS ported
//      (k1 on the shift-press edge, k0 on release) — see the SHIFT-LATCH LAW
//      block below. It was left unported under the belief that the ENTER leg
//      was unreachable; the byte-level call-site scan in
//      docs/re/_wip_tP19E_SHIFTSHAPE.md F1/F2 refutes that.
//  (iii) RETIRED by tP19E-SHIFTSHAPE: the REST shape is now mouse.shp k0 — the
//      vendor's own arrow (12x16, hotspot (1,1), 102 written px, F4) — instead
//      of SDL's default arrow, because the latch's EXIT leg 0x546d6 installs
//      shape 0 from this very library and the port now mirrors it. The
//      window-pixel scale delta (i) applies to it exactly as it does to the
//      corner glyph.
//
// THE SHIFT-LATCH LAW (tP19E-SHIFTSHAPE, docs/re/_wip_tP19E_SHIFTSHAPE.md
// F1..F5; addresses PAYLOAD in save 51.sav, decoded from the save's runtime
// code bytes by scripts/tP19e_dump.py):
//   The input pump fn_0x54650 owns a SHIFT-HELD CURSOR LATCH at
//   [core+0x24da4], fed by DS+0x484ac (fn 0x2a5f0 = INT 16h AH=2 shift bits;
//   SDL_GetModState() & KMOD_SHIFT is SDL's OR of exactly those two bits).
//   W1 ENTER 0x54687..0x546af: latch==0 && shift held && no nested modal pump
//      -> latch := -1, then `mov edx,1` / call 0x30a60 = APPLY SHAPE 1.
//      *** The ENTER leg calls the INNER setter 0x30a60 DIRECTLY (byte-scan:
//      0x30a60 has exactly three callers, 0x546af / 0x546d6 / 0x5a1fe), so it
//      does NOT pass the suppressing setter 0x5a1e4 and the shape write LANDS.
//      The suppressor gates the corner edge and the per-window chooser, not
//      the latch's own writes. ***
//   W2 EXIT  0x546b6..0x546d6: latch != 0 && shift released -> latch := 0
//      FIRST, then call 0x5a1e4 (whose gate now PASSES) = APPLY SHAPE 0.
//   W3 CORNER EDGE 0x5470e..0x547ab: the index is forced to -1 while the latch
//      is set, and the edge's setter call passes 0x5a1e4 with ecx==0, which the
//      suppressor blocks ABSOLUTELY — so while the latch is set the corner
//      glyph never touches the shape slot and k1 stays on screen at a corner
//      pixel. On release the same pump pass runs W2 (k0) and THEN the corner
//      edge (glyph): net = glyph. ORDER MATTERS — the latch legs run before the
//      corner edge inside one pass, which is why the port's latch block runs
//      before the corner block.
//   W4 RIGHT-BUTTON LEG 0x54af9..0x54b1a: right-held while latched -> latch:=0
//      and fn_0x309d4 applies record 0 ([obj+0x737] is stored 0 at 0x30a32 and
//      read at 0x30a41; a disp-census of 0x737 finds exactly those two sites).
//      NOT PORTED: that leg also SWALLOWS the pass's msg-5 right-press
//      broadcast (0x54b21..0x54b36 is the else-branch), so porting it would
//      change right-click semantics other tasks witnessed. The port keeps k1
//      up through a shift+right press instead of dropping it.
//   THE SHAPE SLOT has exactly three writers, all in the shape library: 0x30a60
//   (shape from the caller, or [obj+0x733]'s own table when ebx==0) and
//   fn_0x309d4 (record 0), both terminating in the one-slot applier 0x64ea9
//   (globals DS+0xa208c object / DS+0xa2074 index, re-applied only on CHANGE at
//   0x64ec1..0x64ece). Live census: 20/20 saves carry object == the mouse.shp
//   handle and index == 0 (the handle resolves through the pointer law to a
//   10435-byte blob byte-identical to extracted/ascend01/data/mouse.shp).
// THE TWO SHAPES (scripts/tP19ES_k0k1.py, shipped shp.h row grammar):
//   k0 bbox (-1,-1)-(10,14) 12x16 hotspot (1,1)  102 written px  the arrow
//   k1 bbox (-1,-1)-(25,21) 27x23 hotspot (1,1)  208 written px  the SAME arrow
//     plus a 96-px mark in 7 extra rows at columns 7..26 / rows 16..22; k1's
//     palette is a strict superset of k0's (adds 4, 6, 242). Same hotspot, so
//     the swap does not move the pointer.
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
// (its own arrow). tP19E-SHIFTSHAPE RETIRES that delta: with the shift latch
// ported, the REST shape is mouse.shp k0 = kShiftShapeOff, the vendor's own
// arrow, installed by the same slot the latch's EXIT leg uses. [MEASURED]
inline int exitCursorRec(ExitCorner c) {
    return c == ExitCorner::None ? -1 : 3 + static_cast<int>(c);
}

// THE SHIFT-LATCH SHAPE INDICES (tP19E-SHIFTSHAPE). The vendor's latch ENTER
// leg 0x546af calls the INNER shape setter 0x30a60 DIRECTLY with edx=1 (the
// byte-scan census: 0x30a60's only three callers are 0x546af, 0x546d6 and
// 0x5a1fe), so shape 1 = mouse.shp k1 — the arrow plus a 96-px mark at the SAME
// hotspot (1,1) — is applied while SHIFT is held. The EXIT leg 0x546d6 clears
// the latch first and then applies shape 0 = mouse.shp k0, the vendor's plain
// arrow (12x16, hotspot (1,1), 102 written px; scripts/tP19ES_k0k1.py).
// [MEASURED tP19E-SHIFTSHAPE F1/F4]
inline constexpr int kShiftShapeOn = 1;   // mouse.shp k1, latch ENTER
inline constexpr int kShiftShapeOff = 0;  // mouse.shp k0, latch EXIT + REST

}  // namespace ascend::ui
