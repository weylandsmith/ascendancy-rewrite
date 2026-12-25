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
// height was uncited. tP10-FONTS MEASURED the face at scale 1.0 (banked
// witness work/r1/t298-run2-swallowed-popup/_raw_11_popup.png, guest =
// img-(80,100): body ink tops guest 250/263/289 = PITCH 13, band heights
// 10-11 rows = bigfont caps+descenders, NOT smfont's 8; button-label ink
// rows 345..354 = 10-row caps). The earlier 12 came from the 512x398 refcap
// ("10 capture rows = 12.06 logical") — a scale-converted reading that
// cannot distinguish 12 from 13 (a true 13 reads 10.4-10.8 rows at 0.83).
// faceH = 11 (the .fnt bigfont, whose GLYPHS the same witness proves
// pixel-exact at the planet popup, docs/re/_wip_tP10FONTS.md F6/F10), so the
// law's own arithmetic now gives 13.
inline constexpr int kPopupLinePitch = 13;

// tRES2-1 NOTICE BUTTON LAW (event21/event22, docs/re/_wip_tRES2-1.md T8):
// the EVENTWIN carries TWO static button wells (windows.txt EVENTBUTTON0
// 70,320-180,345 / EVENTBUTTON1 275,320-385,345, both SENDMESSAGE 50) but the
// TITLES come from the event's help block, and a block may carry only ONE
// button. help.txt measured:
//   event00 (topic 0)  -> "Go^to^Research" msg 1 + "OK" msg 0    (2 buttons)
//   event21 (topic 21) -> "OK" msg 0 ONLY                       (1 button)
//   event22 (topic 22) -> "Go^to^Research" msg 1 + "OK" msg 0    (2 buttons)
//   event01 (topic 1)  -> "Go^to^Planet" + "OK"                  (2 buttons)
// The goto TARGET is not the button's own choice but the EVENTWIN pump's ARM
// (FUN_00055ae8 sets edi = destination msg type; 0 = NO goto, 0x55d9c
// `test ebx,ebx / je 0x55db1` skips it): topic 0 -> 0x14 (0x55bae) and topic
// 22 -> 0x14 (0x55d12 `cmp ecx,0x16`, whose FLAGS SURVIVE the unconditional
// `jmp 0x55d69` into `je 0x55bae`) = the RESEARCH screen; topics 1/2/15/16/
// 17/18 -> 0x11 = the PLANET view; topic 21 falls through to 0x55d69 with
// edi = 0 = NO goto, which is exactly why its help block has no goto button.
inline int noticeGoto(int topic) {
    if (topic == 0 || topic == 22) return 20;  // 0x14 = kScreenResearch
    if (topic == 21) return 0;                 // edi stays 0: NO goto armed
    if (topic == 24) return 0;  // tRES23 event24 (ability READY notice,
                                // 0x3e807 posts it): help.txt 2982..2991 has
                                // ONE button "OK" msg 0 — no goto button, so
                                // the pump arms nothing (0x55d9c test edi,edi
                                // skips the goto; same shape as topic 21).
    return 17;                                 // 0x11 = kScreenPlanet
}
// ---- tEVENTBTN: the RUNTIME dialog rect and the button BAND --------------
// windows.txt gives EVENTWIN 60,100-395,355 and ABILITYWIN the same rect, but
// that row is a PLACEHOLDER: the generic help-dialog opener 0x33f40 OVERWRITES
// the window rect on every open (0x33fda..0x33fef, docs/re/_wip_tEVENTBTN.md
// W6): [win+8]=X0 = 0x50 (80) for screen modes {0,1,7,8,0x10,0x14} else 0x98
// (152); [win+0xc]=Y0 = 0x78 (120); X1 = X0+0x14f (335 wide); Y1 = Y0+0xff
// (255 tall). MEASURED on a scale-1.0 vendor EVENTWIN grab
// (work/r1/t298-run2-swallowed-popup/_raw_11_popup.png, scripts/
// tEVENTBTN_pixlaw.py): frame columns at guest x 80.5 and 408.5, frame rows at
// guest y 120.5 and 369.5 — the RUNTIME rect, not the table row. Both rects
// are 335 px wide, which is why a frame-fitted calibration cannot tell them
// apart; only an absolute-scale grab can.
inline constexpr Rect kHelpDialogWin{80, 120, 80 + 0x14f, 120 + 0xff};

// The paint-time BUTTON BAND (layout pass 0x34a04, 0x34aad..0x34b1d, reached
// on every repaint of BOTH dialog classes: ABILITYWIN's paint slot 0x37cf8
// calls it at 0x37cff, and EVENTWIN's paint slot 0x2b3b4 IS `jmp 0x34a04`):
//   cursor = [win+8] + 8, stop = [win+8] + 0x147, top = [win+0xc] + 0xd9,
//   bottom = [win+0xc] + 0xf7, and each ARMED child takes an EQUAL COLUMN
//   (cursor += (stop-cursor)/columns-left, the signed idiv at 0x34b02).
// Measured on the same witness (scripts/tEVENTBTN_pixbar.py): the button bar
// spans guest x 87..407 (predicted band 88..407) and the two label ink
// centroids land at 167.0 / 327.0 against the predicted column centres
// 167.75 / 327.25 — deltas 0.75 and 0.25 px. The static windows.txt button
// rects (EVENTBUTTON0 70,320-180,345 / EVENTBUTTON1 275,320-385,345) are
// REFUTED: they predict a 95-px gap at x 180..275 that the witness does not
// have, and label centres 125.0 / 330.0 (off by 42 px on the first button).
inline constexpr int bandX0(Rect w) { return w.x0 + 8; }
inline constexpr int bandX1(Rect w) { return w.x0 + 0x147; }
inline constexpr int bandY0(Rect w) { return w.y0 + 0xd9; }
inline constexpr int bandY1(Rect w) { return w.y0 + 0xf7; }

// The vendor's equal-column split (0x34b02 signed idiv, truncating toward 0):
// the x-edges of `armed` columns across w's band, left to right, length
// armed+1. One armed child takes the WHOLE band (its label centres at the band
// mid-point), which is what a one-`button` help block does.
inline std::vector<int> buttonBandEdges(Rect w, int armed) {
    std::vector<int> edges;
    int cursor = bandX0(w);
    const int stop = bandX1(w);
    edges.push_back(cursor);
    for (int left = armed; left > 0; --left) {
        cursor += (stop - cursor) / left;
        edges.push_back(cursor);
    }
    return edges;
}

// t631-POPUPQUEUE EVENT-PUMP GATE (docs/re/_wip_t631POPUPQUEUE.md W2/W2d).
// The vendor EVENTWIN pump FUN_00055ae8 is called ONCE per core-pump pass
// (sole caller 0x54b74 inside 0x54650) behind THREE tests at 0x54b51..0x54b74:
//   word [core+0x475a] != 0        — the event ring is non-empty;
//   [core+0x4226]>>16 == 1         — CURRENT STATE ID is the galaxy map
//       (t337 S56: high u16 of core+0x4226 == core+0x4228, the state id set
//       by SET-STATE 0x56e10; measured histogram {0:122,1:236,16:5,17:174}
//       over 537 saves — planet 17 / system 16 / research 20 all FAIL it);
//   [core+0x489e] == 0             — no nested modal pump owns the screen.
//       The popup runner 0x5526c runs the dialog INSIDE the pump call via
//       the nested pump loop 0x5558c, which arms that flag -1 at 0x555ac
//       (its ONLY arming store in the image; 0x5527d asserts it clear on
//       entry) — so ONE popup at a time falls out of the same test, and the
//       ABILITYWIN runner reaches 0x5526c the same way (0x56010 -> 0x56029).
// Consequence (the user-reported law): a notice queued while the player sits
// on the planet/system/research screen WAITS there; the pump hands it out on
// the first pass after the state returns to the map. The record is CONSUMED
// before its goto posts (cursor advance 0x55d6f precedes the ring-A code-1
// state-switch post 0x55da3..0x55dac; resolver arm 0x55e8e..0x55ea3 calls
// SET-STATE 0x56e10 with the record param, t337/t338), so a popup opened
// from a popup button neither re-queues nor replaces.
// stateId uses the port's Screen ids, which ARE the vendor state ids
// (statuslaw.h:43-46). modalPumpArmed = the port's modal-runner equivalents
// (the ability dialog; the notice modal itself is the one-at-a-time rule).
inline constexpr bool eventPumpOpen(int stateId, bool ringNonEmpty,
                                    bool modalPumpArmed) {
    return ringNonEmpty && stateId == 1 && !modalPumpArmed;
}
// Ring depth cap: the post fn 0x55a60 REFUSES when the write cursor hi word
// is 0x20 (0x55a7f `cmp edx,0x20` -> return 0, the record is NOT stored).
// With the gate above holding records on a non-map screen the cap is
// reachable; the 33rd pending event is dropped exactly as the vendor drops
// it. (ships.md S35 restates the cap.)
inline constexpr int kEventRingCap = 32;

inline std::vector<std::pair<Rect, std::string>> noticeButtons(int topic) {
    // tEVENTBTN: the wells are BAND COLUMNS, not the windows.txt rects (see the
    // band law above). The button ORDER is the help block's `button` record
    // order, because the loader arms the Nth window child for the Nth `button`
    // record (0x3442d keyword arm -> 0x3443a index bump -> 0x34489 msg 14 on
    // child[N], docs/re/_wip_tEVENTBTN.md W5).
    const std::vector<int> edges = buttonBandEdges(kHelpDialogWin, 2);
    const int by0 = bandY0(kHelpDialogWin), by1 = bandY1(kHelpDialogWin);
    const Rect go{edges[0], by0, edges[1], by1};
    const Rect ok2{edges[1], by0, edges[2], by1};
    if (topic == 0 || topic == 22) return {{go, "Go to Research"}, {ok2, "OK"}};
    // ONE `button` record arms ONE child, so the 0x34b02 divisor is 1 and that
    // button takes the WHOLE band (its label centres at the band mid-point) —
    // event21 and event24 are the one-button event notices.
    const Rect whole{bandX0(kHelpDialogWin), by0, edges[2], by1};
    if (topic == 21) return {{whole, "OK"}};  // event21: one button, no goto
    if (topic == 24) return {{whole, "OK"}};  // tRES23 event24 (help.txt 2989)
    return {{go, "Go to Planet"}, {ok2, "OK"}};
}

}  // namespace ascend::ui
