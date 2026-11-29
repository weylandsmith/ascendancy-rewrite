// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
// Pure UI layout math (no SDL) so it is unit-testable in ascend_core.
// Geometry anchors: docs/re/ui-runtime.md §1 (windows.txt line numbers cited
// there). Scaling default: docs/re/ui-runtime.md §2.
#include "game/mapgen.h"

#include <functional>
#include <string>
#include <vector>

namespace ascend::ui {

struct Rect { int x0, y0, x1, y1; };
struct Pt { int x, y; };

// COSMOSWnd interior on a 640x480 display: rect 7,7..465,472 [verified].
inline constexpr Rect kCosmosWnd{7, 7, 465, 472};
// NEXTTURN button: 474,52..548,82 [verified].
inline constexpr Rect kNextTurnBtn{474, 52, 548, 82};
inline constexpr int kDisplayW = 640, kDisplayH = 480;  // media.md FLIC mode

// Maps generator grid (mapgen mapSize, default 1024) into the cosmos rect.
struct CosmosView {
    int mapSize = 1024;  // MapConfig.mapSize (mapgen.md §4 default)
    Rect bounds = kCosmosWnd;
};

Pt starScreenPos(const CosmosView& v, const ascend::game::Star& s);
// Returns star id within radius px of p, or -1.
int hitStar(const CosmosView& v, const ascend::game::Galaxy& g, Pt p, int radius = 6);
// True iff p is inside r (inclusive, as windows.txt rects are inclusive).
bool inRect(Rect r, Pt p);

// ---- owner palette (docs/re/ui-runtime.md §4) ------------------------------
// User constraint: never encode meaning in colour alone. The 7 owner colours
// are a SEARCHED set (min hue spread 45 deg) validated under BOTH the
// simulated deuteranopia and protanopia transforms by
// tests/test_ui_layout.cpp; ALL gaps are measured on the simulated
// (perceived) colours, never raw RGB. Rule:
//   owner pair OK iff perceived-luminance gap >= 32
//                OR sim-chroma distance >= 90 with perceived gap >= 12.
struct RGB { unsigned char r, g, b; };
extern const RGB kOwnerRgb[7];   // owner id order (0 = player white)
extern const RGB kNeutralRgb;    // unclaimed star
// Same transform used by the test, exposed so the two can never drift.
void simulateDeuteranopia(const RGB& c, RGB* out);
void simulateProtanopia(const RGB& c, RGB* out);
unsigned luminance601(const RGB& c);  // 0..255

// ---- planet-panel visual laws (t199; docs/re/planets-ui.md S3/S4) ---------
// Rendering vendor shapes stays blocked on OQ-005 (ui-runtime.md §2: no
// vendor .shp sprites are drawn, lookalikes banned), but the level->record
// SELECTION law is cited code-side and lands here as pure math.
//
// GAUGE COMPRESSION LAW [verified planets-ui.md S3, planwin paint body
// 0x3b96c cases 0/1 at 0x3cca7/0x3cd3b]: selector = clamp0..20(round(L^0.75))
// for the IND (+0x44) and RES (+0x46) words; the exponent double is built
// from push pair 0x0 / 0x3fe80000 (== 0.75), pow = FUN_00078a90, round =
// FUN_00076e08 (x87 frndint nearest). No exact .5 tie is possible for any
// integer L (16*L^3 == odd^4 has no solution), so lround matches the x87
// result on every input. Negative inputs clamp to 0.
int gaugeSelector(int level);
// PROSPERITY selector [verified planets-ui.md S3, case 2 at 0x3cdcf]: the
// +0x48 word is used IDENTITY (no pow), clamped 0..20. Corpus PROS max 16
// (2900 records) — the ladder's top records are never reached in play.
int prosSelector(int pros);
// Record-index table for the first-level-per-selector anchors cited in
// planets-ui.md S3 (used by the pin test; 0..20).
int gaugeFirstLevelFor(int selector);

// ---- tPOPUPLAYOUT-1 POPUP TEXT LAYOUT LAW (D37 item 4) --------------------
// docs/re/ui-runtime.md "POPUP TEXT LAYOUT LAW"; bytes FUN_0002fb38
// (wrap + justify engine) + the DSL transform legs 0x2bbcc..0x2bc0d.
//
// DSL TRANSFORM [verified 0x2bbec..0x2bc01]: '@' -> '\n', '_' -> ' ' over
// the raw help.txt block text BEFORE layout.
std::string popupDslTransform(const std::string& text);
//
// WRAP LAW [verified 0x2fbd4..0x2fc35]: lines break at an explicit '\n'
// (0x2fbf8 leg) or, on overflow, at the LAST SPACE SEEN before the overflow
// point (0x2fc2b tracks it; 0x2fc0e tests the running INK WIDTH against the
// box width). A word wider than the box goes on its own line (the overflow
// test never breaks inside a word). widthOf is the real glyph-advance metric
// (VendorText::width; advance == width, fnt.md).
std::vector<std::string> popupWrap(
    const std::string& text, int boxW,
    const std::function<int(const std::string&)>& widthOf);
//
// JUSTIFICATION LAW [verified 0x2fd63..0x2fd83, flag bit1 = the popup
// family's value at all 27 popup call sites]: x = boxX0 + (boxW -
// width(line)) / 2 — EVERY line centred in the box.
inline int popupCentreX(int boxX0, int boxW, int lineWidth) {
    return boxX0 + (boxW - lineWidth) / 2;
}
//
// LINE PITCH LAW [verified 0x2fc42 `add eax,2`: pitch = face height + 2].
// The popup family draws through a .shp font record (0x1fc34(0x9f10c, lib 7,
// rec WORD[0x6fd52+race*2]) — that face is NOT the decoded .fnt faces; its
// height is uncited). THE MEASURED POPUP PITCH is 12 px: refcap
// scratchpad/original-planet-screen-popup-*.png body line1->line2 = 10 rows
// on the 398-tall capture == 12.06 logical px. The port draws sm glyphs at
// that measured pitch (vendor popup-face height 10 by the faceH+2 law —
// named seam, the .shp font record is undecoded).
inline constexpr int kPopupLinePitch = 12;

}  // namespace ascend::ui
