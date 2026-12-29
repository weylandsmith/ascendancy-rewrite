// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
// GALAXY-MAP SIDEBAR LAW (t394) — the vendor's state-1 map screen is a
// chrome-clad screen, not a string dump. Every rect below is verbatim from
// extracted/ascend00/windows.txt (line cited per row); every SHAPEFRAME is
// verbatim from the same record. Instrument log: docs/re/_wip_t394.md.
//
// MEASURED ON THE USER-SUPPLIED VENDOR ORIGINAL (scratchpad/galaxymap-
// original.png, 642x481) [verified t394]:
//   - capture->screen mapping here is IDENTITY (png x,y == screen x,y);
//     button bevel lines land at y=130/169/208/248/286 vs table 130/169/
//     208/247/286. The t393 "minus 1" law was capture-tool chrome on that
//     one capture and does NOT generalise.
//   - FIVE green digit ovals at screen x 482/513/544/575/606 (pitch 31,
//     ~19 px wide), green rows y10..40 — INSIDE the TURNCOUNT rect
//     474,7-632,43 (TYPE 15, SHAPEFRAME 65, DIGITFRAMES 55, ln521-537).
//     The ovals + digits ARE the resource readout; the vendor map screen
//     shows NO stats string (D10 "status line" removal is cited).
//   - RACECONTROLS (ln415-435): frame 474,442-632,472 SHAPEFRAME 19,
//     NUMCONTROLS 7, slots RACE<N>CONTROL <bit> x0 449 x1 465 at x0 =
//     479+22i (16x16), bits 1/2/4/8/16/32/64. Slot 1 green square
//     measured at screen 479,448-495,465 = rect EXACT. The frame strip is
//     1starmap k19 (158x30 = 632-474+1 x 472-442+1 EXACT size match).
//   - SPIN/ZOOM/TOGGLE cluster (COSMOSWnd children ln223-414) sits at x
//     479..626, y 364..433: SHAPEFRAMEs 8..18 into 1starmap.shp (dims
//     census t394: k8 14x30, k9 15x30, k10 30x15, k11/k12 30x14, k13
//     30x15, k14..k18 30x30 — every SHAPEFRAME record's dims match its
//     rect's WxH transposed-or-exact, see table).
//   - NEXTTURN SHAPEFRAME 65 (74x30) + NEXTTURNCONT SHAPEFRAME 66 (75x30)
//     button faces; 1starmap k65/k66 are EXACTLY 74x30 / 75x30.
//
// BEHAVIOUR SEAMS (honest, named): the oval CONTENTS (which resource each
// oval holds, digit blit law) is NOT cited — TYPE 15's DIGITFRAMES 55
// implies frames k55..k64 are the digit faces (census: ten 24x33-ish
// records — plausible, uncited); draw ovals + values via the port's text
// face instead and label the seam. Spin/zoom buttons are DRAWN (cited
// art) but their SENDMESSAGE 50..56 map/pan/zoom behaviour is a seam (the
// port's CosmosView has no pan/zoom model).

#include <optional>

#include "ui/layout.h"

namespace ascend::ui {

// ---- TURNCOUNT + oval panel (windows.txt ln521-537) ------------------------
inline constexpr Rect kTurnCount{474, 7, 632, 43};
// The five oval slots as MEASURED on the vendor original (see header).
// x = left edge, width, and the digit baseline band; y band shared.
struct OvalSlot { int x0, y0, x1, y1; };
inline constexpr OvalSlot kOvalSlots[5] = {
    {482, 10, 500, 39}, {513, 10, 531, 39}, {544, 10, 562, 39},
    {575, 10, 593, 39}, {606, 10, 624, 39},
};

// ---- NEXTTURN pair (ln539-572) ----------------------------------------------
inline constexpr int kNextTurnShape = 65;    // SHAPEFRAME verbatim
inline constexpr int kNextTurnContShape = 66;
inline constexpr Rect kNextTurnCont{557, 52, 632, 82};

// ---- spin/zoom/toggle cluster (COSMOSWnd children, ln223-414) --------------
enum class MapCtl {
    RotRight, RotLeft, RotUp, RotDown, ZoomOut, ZoomIn, CenterHolo,
    TogLanes, TogEmpire, TogShips, TogColonies
};
inline constexpr int kMapCtlCount = 11;
struct MapControl {
    Rect rect;        // verbatim X0,Y0,X1,Y1
    int shapeFrame;   // verbatim SHAPEFRAME (1starmap.shp)
    int sendMessage;  // verbatim SENDMESSAGE
};
extern const MapControl kMapCtl[kMapCtlCount];  // order == enum

// Which cluster control (if any) owns p. Only meaningful on the map screen
// (children of COSMOSWnd; their STATE lists are "3 1 7 13" so they are
// alive on the map). Rects do not overlap except ROTUP/ROTDOWN and
// ZOOMIN/ZOOMOUT share an edge at y 379/380 — inclusive edges mean the
// shared line resolves to the LATER record; no live click lands there.
std::optional<MapCtl> mapCtlFor(Pt p);

// t425 TOGGLE-LAYER DEFAULTS [verified windows.txt BUTTONSTATE lines:
// TOGLANES ln347 BS 1, TOGSHIPS ln382 BS 1, TOGCOLONIES ln400 BS 1,
// TOGEMPIRE ln365 BS 0 (the vendor's empire overlay starts OFF); the
// handler init 0x2718c..0x271b4 sets dword win+0xc4/c8/cc/d0 = -1 and
// byte win+0xd8 = 0xff — visible]. RACE filter starts all-visible (0xff).
inline constexpr bool kCtlDefaultLanes = true;
inline constexpr bool kCtlDefaultShips = true;
inline constexpr bool kCtlDefaultColonies = true;
inline constexpr bool kCtlDefaultEmpire = false;
inline constexpr unsigned kRaceFilterInit = 0xff;

// t425c TOGGLE-STATE WELL LAW [measured, scripts/t425c_toggle_state_law.py]:
// each layer toggle blits its SHAPEFRAME (1starmap k15..k18) with ONE palette
// substitution: the face's well index 242 (game.pal raw (3,8,12), converted
// (12,32,48) navy) renders as index 80 (raw (22,6,14), converted (89,24,56)
// maroon) when the layer is ON, and stays 242 when OFF. Measurement over the
// full 30x30 face of every toggle in docs/assets/refcap/original-
// strategic-map.png (mapping png = screen + 40): TOGLANES/TOGSHIPS/
// TOGCOLONIES (BUTTONSTATE 1) match 900/900 under the swap, TOGEMPIRE
// (BUTTONSTATE 0) matches 900/900 raw — zero residual pixels on all four, so
// the well colour IS the vendor's layer-state signal. The spin/zoom cluster is
// NOT state-painted (negative control: the swap degrades it 74.6% -> 21.5%).
inline constexpr int kToggleWellIdx = 242;
inline constexpr int kToggleWellOnIdx = 80;

// tP15-HOTFACE-MAP MAP-ROW HOT FACE (docs/re/_wip_tP15HOTMAP.md F13..F16,
// 2026-12-28): the same generic widget paint pair the system console uses
// (FUN_000317bc cold plain blit / FUN_00031a30 hot remap blit
// FUN_0005cf77/0x5cf96, TRIGGER = the mouse-over dispatch 0x317d4 test
// DAT_0007d35e == [win+0x41]) governs the COSMOSWnd control row too, because
// every one of these controls is its own windows.txt record — so the face
// UNDER THE POINTER repaints its SHAPEFRAME through the palette translation
// blitter and well idx 242 renders as kMapCtlWellHotIdx, while a TYPE-25
// toggle whose state is ON renders it as kMapCtlWellOnHotIdx
// (0x31a30's `[win+0xab] == -1` arm, slot [pal_base+0xf2] = 0xca).
// DIRECT WITNESS (F14): work/r1/dbg-t434b-a1-20261120-034442
// 10_ships_screen.png — session.log `xsend click 572 418` lands inside
// TOGSHIPS' rect, the frame's field diff shows the ship-layer greens going to
// zero (the click was consumed as a toggle), the white mouse arrow is inside
// the rect at (573,421)-(577,425), and the face reads idx150 teal 637 px where
// the previous frame read idx80 maroon 708 px. TOGSHIPS is OFF in that frame,
// so this is the OFF+hover arm: 242 -> 150 measured, which is the arm
// _wip_tP14PANEPIC F9.2/F11 had to leave [inferred]. ON+hover = 202 is the
// t338 frames 27/28 TOGGRID witness (F9.2) transferred by widget class (TYPE
// 25 + BUTTONSTATE 1, the same arm of the same function).
// Values are IDENTICAL to sysview.h kSysCtlWellHotIdx/kSysCtlWellOnHotIdx on
// purpose — one widget law, two surfaces; pin P1 asserts they stay equal.
inline constexpr int kMapCtlWellHotIdx = 150;    // navy 242 -> teal (16,69,77)
inline constexpr int kMapCtlWellOnHotIdx = 202;  // toggle ON -> (77,60,85)

// THE WELL PICKER (tP15-HOTFACE-MAP): which palette index the SHAPEFRAME's well
// idx 242 renders as, for a map-row control. `on` is the control's STATE bit —
// a TYPE-0 control (the seven spin/zoom records, windows.txt ln223-325, no
// BUTTONSTATE line) has none, so it passes false and takes the OFF column.
// Pure so the law is pinnable (test_maphotface_tp15hotmap) rather than asserted
// against source text: mutation-killing means the FUNCTION carries the law.
//   not hot, state OFF -> 242 (navy)     t425c (900/900 px) + F11 + F14
//   not hot, state ON  ->  80 (maroon)   t425c (900/900 px) + F11 + F14
//   hot,    state OFF  -> 150 (teal)     F14 DIRECT (t434b f10, TOGSHIPS)
//   hot,    state ON   -> 202 (purple)   t338 f27/28 TOGGRID (class transfer)
// The TYPE-0 hot arm (150) is witnessed on the system console's TYPE-0
// BATROTLEFT/BATZOOMIN (_wip_tP14PANEPIC F9 frames 29/31) and on the
// ship-design tabs (t631-SHIPBUILD2-R2 F5) — same vtable, same arm.
inline constexpr int mapCtlWellIdx(bool on, bool hot) {
    if (!hot) return on ? kToggleWellOnIdx : kToggleWellIdx;
    return on ? kMapCtlWellOnHotIdx : kMapCtlWellHotIdx;
}

// ---- t426 PLAQUE + HOME-CREST LAW (docs/re/_wip_t426.md F2/F3) ------------
// Measured 100.0% exact (336/336 opaque px, tol<=3, vendor round(v*255/63))
// against docs/assets/refcap/original-strategic-map.png (png = screen + 40),
// raceflag k0 decoded at rec+8 (k0 header law; k>=1 dims at rec+0x10,
// stream rec+0x18): the record IS a 14x24 half-frame (row 0 = 14x idx19,
// every row's col 0 = idx19, navy interior + glyph). The vendor draws a
// 15x25 idx19 outline + navy interior at anchor A and blits raceflag
// k<specnum> at the SAME A — the visible 15x25 block's residual 39 px are
// exactly the frame's right column + bottom row (both idx19). Two anchors:
//   PLAQUE  A = screen (10,10) — player emblem upper-LEFT of the field
//           (user verbatim 2026-11-17 "upper left, not upper right").
//   CREST   A = (starx-7, stary+3) under the home star dot; plus ONE
//           white ring (idx15) ellipse rx 6 centred (starx, stary-2) (the
//           apparent "second ring" in the user's read is the lane-trace
//           diamond idx111/idx115, measured — NOT a marker ring).
inline constexpr int kPlaqueFrameIdx = 19;      // game.pal (0,170,81)
inline constexpr int kPlaqueW = 15, kPlaqueH = 25;
inline constexpr int kPlaqueX = 10, kPlaqueY = 10;   // upper-left plaque
inline constexpr int kCrestDx = -7, kCrestDy = 3;    // rel. home star dot
inline constexpr int kCrestRingRx = 6, kCrestRingDy = -2;

// t425 MSG MAP of the COSMOSWnd handler 0x26b34 [verified, capstone
// base-0 work/ascend_restored.bin, full table docs/re/_wip_t425.md F1b]:
// 26 store win+0xd9; 27..55 dial latch chain 0x27d6f; 56 CENTERHOLO
// recenter 0x27b02 (call 0x26a9c); 57 TOGLANES toggle win+0xc4 0x27b58;
// 58 TOGSHIPS toggle win+0xc8 0x27d40; 59 pump 0x27a18; 60 TOGEMPIRE
// toggle win+0x58a 0x27b29; 61 TOGCOLONIES toggle win+0xd0 AND win+0xcc
// 0x27cce; 62 RACECONTROLS toggle byte win+0xd8 bit(param) 0x27824;
// 63 latch mask-clear 0x27ad2; 66 0x27b87; default -> parent 0x336b4.

// ---- RACECONTROLS (ln415-435) ----------------------------------------------
inline constexpr Rect kRaceControlsFrame{474, 442, 632, 472};
inline constexpr int kRaceControlsShape = 19;  // SHAPEFRAME verbatim (k19)
struct RaceSlot { int bit; Rect rect; };       // verbatim RACE<N>CONTROL
extern const RaceSlot kRaceSlots[7];

// t425b FACE FAMILY LAW (docs/re/_wip_t425.md F5, census
// scripts/t425b_face_census.py over extracted/ascend01/data/1starmap.shp):
// slot i owns FIVE records at base = 20 + 5i —
//   +0 16x16 dark tone, +1 16x16 brighter tone,
//   +2 17x17 dark tone + idx103 OUTLINE, +3 17x17 brighter + outline,
//   +4 16x16 GREY variant (idx0/idx6, neutral).
// The windows.txt SHAPEFRAME column (20,25,...,50) is the +0 member, and the
// control RECT is 17x17 inclusive (479..495 / 449..465) — exactly the size of
// the outlined members. Which member the vendor paints is decided by the
// vendor's own help text (extracted/ascend00/help.txt ln370-373, HELPINDEX
// rcontrol == the RACECONTROLS HELPINDEX, verbatim): "Only information
// pertaining to the species whose colors are OUTLINED will be displayed" =>
// VISIBLE = +2 (outlined), FILTERED = +4 (grey). Measured over the 17x17 rect
// with the stride backdrop (k19 idx200): visible mean lum 82.8..149.8 and
// CHROMATIC per slot; hidden 23.2 and NEUTRAL (max-min channel < 1) — so the
// on/off encoding is hue+outline AND luminance (the CVD law is satisfied by
// the vendor art itself, no port ramp needed).
// tP19d-RACESLOT-RACEORDER (docs/re/_wip_tP18RACECTRL.md F12/F13/F14): the
// family index is the slot's race COLOUR BYTE, not the slot index. Producer
// 0x32000 (save-runtime code bytes): `imul ebx, race_row(i)[+2], 5; add ebx,0x14;
// mov word [i*0xe + [esi+0xab] + 0xc], bx` for i < word[state+0xd88] — i.e.
// control[i].shapeframe = 20 + 5*colour(i), and slots AT/BEYOND the race count
// never get their frame word written. MEASURED (20 saves of the t=1086 sitting,
// scripts/tP19d_raceslot_race.py): race-row byte +2 = [0,1,6,2,2,0,0] with the
// count word 4, and the live strip paints family bases [20,25,50,30] in slot
// order (tP18 F6) — 20+5*{0,1,6,2} exactly; a byte-offset scan of the whole
// 494-byte race record finds byte +2 as the ONLY offset whose rows 0..3 read
// [0,1,6,2] (scripts/tP19d_discriminate.py), so it is neither the slot index
// (would give 20,25,30,35) nor the species index (roster [19,2,11,0,9] would
// give out-of-range bases). Byte +2 is the same byte the star-paint ramp reads
// at 0x29980 (`0x13 + 4*byte`, t425b S-f) and the byte FUN_000232ec assigns as
// a distinct rand()%7 draw per race row (0x232f5/0x23320 write row+8 of the
// 0x1ee-stride row base 0x12e16 == row+2) — the port's own copy of that law is
// assignRaceColours() (menulaw.cpp, cited FUN_000232ec).
// SLOTS >= THE RACE COUNT render the family's +4 GREY member: the seven +4
// members (frames 24,29,...,54) are SEVEN BYTE-IDENTICAL 16x16 faces, index
// multiset {0:191, 6:65} and no other 1starmap record has that signature, so
// grey is family-independent; the live frames at count=4 show exactly 4
// chromatic slots + 3 achromatic ones (mean |max-min| 0.7, slots 5-7,
// work/r1/tP18RACECTRL2/BASE_park0.png), and [win+0xd8] inits 0xff with NO
// count-masking writer anywhere (tP19d_mask_writer.py: the only byte[+0xd8]
// writers are the two 0xff inits, the msg-62 toggle 0x2783a/0x27846 and the
// scene-frame restore 0x29349), so the grey CANNOT be the filter mask.
// SEAM (named, not closed): whether the grey comes from the unwritten frame
// word or from a mask bit the saves cannot show — the control array and
// win+0xd8 are NOT in the save image (stride-14 scan for the frame vectors
// [20,25,50,30]/[22,27,52,32]/[24,29,54,34]/[20,25,30,35]: zero hits,
// scripts/tP19d_ctrlarray_find.py). Both mechanisms render identically because
// the +4 member is family-invariant, so the port implements the observable.
// colourByte < 0 (no colour data for the slot) falls back to the slot index —
// the windows.txt template column, which is what the table itself carries.
inline constexpr int kRaceSlotFrameBase(int i, int colourByte = -1) {
    return colourByte >= 0 && colourByte < 7 ? 20 + 5 * colourByte : 20 + 5 * i;
}
inline constexpr int kRaceSlotFrameVisible(int i, int colourByte = -1) {
    return kRaceSlotFrameBase(i, colourByte) + 2;
}
inline constexpr int kRaceSlotFrameHidden(int i, int colourByte = -1) {
    return kRaceSlotFrameBase(i, colourByte) + 4;
}
// tP19f THE OTHER TWO FAMILY MEMBERS (docs/re/_wip_tP19FCLICK.md F6, measured
// with the port's own decoder over extracted/ascend01/data/1starmap.shp, all
// seven families identical in shape — family 0 shown, family f is 16+4f/18+4f):
//   +0 17x17 L=T=0   idx16:191 idx19:98                (dark tone, NO ring)
//   +1 17x17 L=T=0   idx18:191 idx19:98                (bright tone, NO ring)
//   +2 19x19 L=T=-1  idx16:191 idx19:98 idx103:72      (dark + WHITE ring)
//   +3 19x19 L=T=-1  idx18:191 idx19:98 idx103:72      (bright + WHITE ring)
//   +4 17x17 L=T=0   idx0:191  idx6:98   family-INVARIANT grey
// The vendor's strip painter 0x322f4 selects `shapeframe + J[control+0xa]`
// through the jumptable at code 0x1f1744 (all eight arms decoded, tP19e F19):
//   flags 0 -> +4 grey   flags 1 -> +0   flags 3 -> +1   flags 5 -> +2   flags 7 -> +3
// where bit0 = the slot is within the race count (loader-set, cleared by
// NOTHING), bit1 = the pointer is on it, bit2 = the race is SHOWN on the map.
// So the WHITE RING is the shown/race-hidden signal, NOT the colour: a filtered
// slot keeps its race's dark tone and merely loses the ring, and it still takes
// the bright member under the pointer (bit1 is gated on bit0 only, fn 0x31f30).
// tP18 F4's "filtered slots have no hover face" is unaffected: that measured
// slots 5..7 of a FOUR-race game, i.e. flags 0 -> the family-invariant grey,
// which genuinely has no brighter member.
inline constexpr int kRaceSlotFramePlain(int i, int colourByte = -1) {
    return kRaceSlotFrameBase(i, colourByte) + 0;
}
inline constexpr int kRaceSlotFramePlainHot(int i, int colourByte = -1) {
    return kRaceSlotFrameBase(i, colourByte) + 1;
}


// tP18-HOTFACE-RACECONTROLS HOVER LAW (docs/re/_wip_tP18RACECTRL.md F2/F4/F5).
// The third family member +3 ("brighter + outline", 17x17) is the HOVER face,
// and it is entered by a VISIBLE slot only. Measured LIVE on the production
// vendor session (motion only, zero clicks; scripts/tP18RACECTRL_live2.py,
// frames work/r1/tP18RACECTRL2/, ref BASE_park0): hovering slot N's 17x17 rect
// changes 208 of its 289 px, of which 191 are the face and 17 the mouse arrow:
//   slot1 (0,85,41)->(0,142,66)   slot2 (74,40,74)->(132,69,140)
//   slot3 (115,48,0)->(198,97,0)  slot4 (165,101,0)->(231,190,66)
// and leave-clears on the next frame. Each measured cold colour is that family's
// +2 member dominant index and each hot colour the SAME family's +3 member
// dominant index, within the live x11 drift (L1<=5): +2 idx16 (0,85,40) -> +3
// idx18 (0,142,69); idx20->idx22; idx40->idx42; idx24->idx26
// (scripts/tP18_face_family.py). It is NOT a runtime ramp and NOT the
// 242->150 rail/well fill of tP14/tP15/tP16 — n242/n150/n202 are ZERO in every
// slot in every frame, exactly as tP15 F18(a) predicted from the TYPE-3 vtable.
// FILTERED SLOTS HAVE NO HOVER FACE: slots 5-7 (the +4 grey member) changed by
// the 48 px of mouse-arrow overlay and NOTHING else in all three frames
// (tP18 F4), so the predicate is `visible && pointer-in-rect`, not pointer-only.
// TRIGGER/PREDICATE (D46): TRIGGER = mouse-move into the slot rect (XTEST
// motion, no click — SENDMESSAGE 62 fires on click only); PREDICATE = the slot's
// visible bit (win+0xd8, ui.cpp:3797) AND the pointer inside kRaceSlots[i].rect;
// PRESENTATION = blit base+3 instead of base+2. Per-slot, not strip-level: the
// 5 px gap between slots and the strip backdrop both light NOTHING (tP18 F2).
inline constexpr int kRaceSlotFrameHover(int i, int colourByte = -1) {
    return kRaceSlotFrameBase(i, colourByte) + 3;
}
// tP19d RACE-COUNT BOUND (F13/F14): 0x32000 writes the per-slot shapeframe word
// only for i < word[state+0xd88] (the race-count word), so a slot at or beyond
// the count has no family at all and renders the +4 GREY member — and since the
// grey member has no brighter sibling (tP18 F5: the +4 member is 16x16
// idx0/idx6 with no brighter variant in the family), it takes NO hover face
// either. `raceCount` is the port's owner count (Campaign::ownerCount), the
// port's analogue of the count word; pass 7 to mean "all slots initialised".
// tP19e MEASUREMENT THAT THIS QUANTITY IS THE RIGHT ONE (docs/re/
// _wip_tP18RACECTRL.md F17..F20): word[state+0xd88] is NOT a major/minor race
// partition — 0x26122 reads it straight off the save stream and the loader then
// restores EXACTLY that many 0x1ee race records (0x2612e..0x26150), so it is the
// SETUP race count, and the port's ownerCount() (main.cpp aiWant =
// min(7, apply->owners)-1) is its analogue. The tP19d "FIVE live owner rows vs
// count 4" premise was a misread: row 4's owner byte is unreached image residue
// (0 planets of 153, 0 ships of 30, self relation cell 0 — F18), and the loader
// never restores it. NO major/minor concept is needed and none is invented here.
// WHAT THE VENDOR ACTUALLY GREYS ON (F19/F21, and tP19f F5/F6 which RESOLVES
// the divergence the earlier draft left open): the vendor's strip painter
// 0x322f4 picks the face as shapeframe + J[control+0xa] with J = {0:+4 grey,
// 1:+0, 3:+1, 5:+2, 7:+3} (jumptable at code 0x1f1744, all eight arms decoded;
// 2/4/6 branch to the error reporter 0x2a438 #0x48a), and it NEVER reads the
// race-visible mask [win+0xd8] — that mask gates the STAR/SYSTEM/SHIP paint legs
// (0x29976) and measures 0xff (all seven visible) in 140/140 saves of the
// production lineage. The grey +4 is reachable ONLY with control bit0 CLEAR,
// which the windows.txt loader loop 0x58ae6..0x58b3e sets for k < the race count
// and NOTHING ever clears. So a filter click NEVER greys a button.
// THE TRIGGER IS MEASURED (tP19f F1..F5, docs/re/_wip_tP19FCLICK.md): clicking an
// ENABLED slot runs RACECONTROLS msg-switch arm [3]/[4] (0x321ca), which toggles
// control bit2 (fn 0x32048, -1 on BOTH edges — both branches fall through to
// 0x320c9) and sends message [win+0x43]>>16 = 0x3e (windows.txt ln424
// `SENDMESSAGE 62`) to the PARENT COSMOSWnd with ebx = 1<<slot; the map window's
// class-vtable slot +8 handler 0x26b34 case `cmp dx,0x3e` toggles the bits of
// [COSMOSWnd+0xd8] named by that byte and repaints. One boolean therefore drives
// BOTH the mask and the ring, and the port's single raceVisibleMask is the right
// model — it was only its EFFECT on the face that was wrong.
// THE LAW, IN PLAYER TERMS: the white ring means THIS RACE IS DRAWN ON THE MAP.
// Filtering removes the ring and keeps the race's colour; grey means the race was
// not dealt into this game.
// The picker, pure so the law is pinned rather than asserted against source
// text: an uninitialised slot is grey and takes NO hover face; an enabled slot
// takes its family's bright member under the pointer WHETHER OR NOT the race is
// shown (vendor bit1 is gated on bit0 only — fn 0x31f30 checks bit0 and says
// nothing about bit2).
inline constexpr int raceSlotFace(int i, bool visible, bool hot,
                                  int colourByte = -1, int raceCount = 7) {
    if (i >= raceCount) return kRaceSlotFrameHidden(i, colourByte);
    return visible ? (hot ? kRaceSlotFrameHover(i, colourByte)
                          : kRaceSlotFrameVisible(i, colourByte))
                   : (hot ? kRaceSlotFramePlainHot(i, colourByte)
                          : kRaceSlotFramePlain(i, colourByte));
}


// tP18 F5 SECOND FINDING (cold-render seam, NOT part of the hover law): the
// vendor draws a 19x19 WHITE (game.pal idx103 = (190,255,255)) 1-px ring at the
// slot rect +/- 1 for every VISIBLE slot and none for a filtered one — measured
// 72 white px in the 19x19 band for each of the 4 visible slots and 0 for each
// of the 3 filtered ones, on the cold frame, and the ring survives hover
// (slot1 hot: 60 px, the 12-loss being the arrow's own footprint). Inside the
// rect the face's OWN 33 idx103 outline px render in the race's BRIGHT tone
// (slot1 (0,170,82) == pal idx19), not white: live bright px = 98 = 65 (the
// member's idx19 px) + 33 (its idx103 positions), all one colour, and no
// 1starmap record has the {191,98} two-colour shape, so the vendor remaps
// idx103 for this blit. The port blits +2 through plain blitShape, so it draws
// those 33 px white and draws no outer ring. NAMED SEAM, unfixed here: the
// remap's mechanism (per-blit palette remap vs a different record) is UNMEASURED
// and the ring's producer is UNMEASURED — D46 forbids porting a PRESENTATION
// whose TRIGGER is unknown, and no pin of the hover law depends on it.
inline constexpr int kRaceSlotOutlineIdx = 103;  // game.pal (190,255,255)


// The race-control slot (if any) owning p. Slots are disjoint (pitch 22,
// width 16: gaps 517..522 etc. hit nothing).
std::optional<int> raceSlotFor(Pt p);  // returns index 0..6

// ---- t400 FRAME TEXTURE LAW (D11 "background art ... rendered in
// greyscale" / cluster bg) — GEOMETRY still valid, GENERATOR superseded
// by the t422 MARKOV FIELD LAW (docs/re/chrome.md) ------------------------
// The vendor map screen carries a mottled grey-teal texture in VERTICAL
// BANDS outside the cosmos field [measured on BOTH independent vendor
// shots — pinned docs/assets/refcap/original-strategic-map.png and the
// user-supplied scratchpad/galaxymap-original.png; docs/re/_wip_t400.md
// S12]: left margin x0..6 for the full height, and the whole right column
// x466..639 (the sidebar gaps included — the texture shows BETWEEN the
// buttons and behind the cluster zone). The field interior is black: the
// texture is chrome, not backdrop art of the map.
// t422 UPDATE [measured]: the field is SCREEN-FIXED noise (83-99% pixel-
// identical across three different vendor screens at zero shift), NOT a
// shape record — 1starmap k0 stays REFUTED (t400), and no SHAPEFRAME
// governs it. The hash-noise generator (t400) and the 6x6-cell grid
// (t411) are BOTH superseded by the Markov chain in textureColourAt;
// census per column in docs/re/_wip_t422.md F7 + chrome.md.
// t426 BORDER LAW [measured, docs/re/_wip_t426.md F1]: the chrome frames the
// cosmos field on ALL FOUR sides — top screen rows 0..6 full-width texture
// (row 7+ pure black), bottom rows 473..479 texture (scratchpad rows 473+;
// the pure refcap clips at 479), left cols 0..6, right col 466+. The two
// horizontal bands were missing (the field edges showed flat black — the
// "map border missing" defect, user verbatim 2026-11-17).
inline constexpr int kTextureBandCount = 4;
inline constexpr Rect kTextureBands[kTextureBandCount] = {
    {0, 0, 6, 479},       // left margin  [user original full height; the
                          // pinned +40-shift capture confirms rows 0..439]
    {466, 0, 639, 479},   // right column incl. sidebar + cluster bg
    {7, 0, 465, 6},       // t426 top band (between the vertical bands)
    {7, 473, 465, 479},   // t426 bottom band (COSMOSWnd y1=472 + 1)
};
// ---- t411 COSMOS BEVEL LAW (docs/re/_wip_t411.md F5) -----------------------
// The vendor starfield sits in a RECESS: texture luminance ramps DOWN to
// near-black at the field edge on all four sides [measured scans of
// scratchpad/galaxymap-original.png: left x6 (65,65,65) x7 (49,54,53)
// x8 (5,6,6) x9 black; top y7 (31,46,49) y8 black; right x466 (27,32,33)
// then texture; bottom y472 black y473 (54,76,76)]. The port reproduces the
// ramp with two lines: kBevelMid at the rect outset (x0-1), kBevelIn at the
// windows.txt rect itself; both strictly darker than the old flat
// (120,120,120) frame line the vendor never shows at the edge. The recess
// ART record stays the t400 named seam.
inline constexpr RGB kBevelMid{49, 54, 53};
inline constexpr RGB kBevelIn{5, 6, 6};
// The census colour set (game.pal entries; index 0 = black).
extern const RGB kTextureColours[10];
extern const int kTextureWeights[10];  // percent weights, sum 74 (tail = 26)
// Deterministic texture colour for a pixel: splitmix64 over (x,y) mapped
// through the weighted colour set. Same input -> same colour every frame
// (no rng_ touched; law mirrors cam3d's Star.z discipline).
RGB textureColourAt(int x, int y);

// t424b: the race-intro frame-interior dark speckle field (same stateless
// Markov law as textureColourAt, measured dark census; docs/re/_wip_t424b.md
// F1/F2). Screen coordinates, deterministic, no state.
RGB introSpeckleAt(int x, int y);

// tA2 NEW GAME WELL RECESS + RIDGE LAW [MEASURED 2026-11-21,
// docs/re/_wip_tA2.md F3/F5; browser shot scratchpad/newgame-original.png
// game-rect +1,+1 law]. The cosmos well (kNewgameCosmosRect 8,8..492,372)
// is framed by ONE dark RECESS pixel wide on top/left/right — row 7
// x7..493 (vendor mean lum 24.3, census {24,24,24}x93 {10,10,10}x62
// {21,42,35}x54 {12,12,12}x26 {32,49,53}x26 + tail), col x7 rows 8..372
// (mean 6.5, {5,7,8}x90 {6,6,6}x71 {5,8,9}x43 + tail), col x493 rows
// 8..372 (mean 22.9, {0,0,0}x102 {30,30,30}x65 {33,33,33}x40 + tail) —
// and a 2-row RAISED RIDGE below (row 373 dark rungs {61,61,61}x169
// {53,78,78}x108 {48,71,73}x71, row 374 the SAME x-quantisation one rung
// LIGHTER {97,97,97}x169 {85,125,125}x107 {77,113,117}x70: dark above,
// light below = the well sits raised through the page; the symmetric
// grey kBevel outline the port used to draw is a fabricated class).
// Tables are the vendor censuses verbatim (display-space, browser-shot
// quantisation — same evidence class as statusSpeckleAt's t3 census).
// Chain = the t422 5/25 Markov law. Deterministic, no state.
bool newgameWellEdgeAt(int x, int y);
RGB newgameWellEdgeColourAt(int x, int y);

// tA2 PANEL INSET LAW (the ONE frame law for the New Game panels;
// docs/re/_wip_tA2.md F3). Dark noise inset on TOP + LEFT only, no line
// right/bottom (measured at GALAXY_MORE {7,381,122,472}: topline mean
// 27.1 census {12,24,34}..; leftline col x7 mean 33.0 census {15,35,49}..;
// right col + bottom row flat fill). Deterministic splitmix64, no state.
RGB newgamePanelTopAt(int x);
RGB newgamePanelLeftAt(int y);

// t436b: the SPECIES-SCREEN empty-well dark speckle (header slot + the row
// slots of unknown species). Same chain shape, DIFFERENT census and salt:
// [measured t252 species_menu_game.png, docs/re/_wip_t436.md G1] the wells
// carry display-space {(8,12,16) ~54-63%, (0,0,0) ~26-47%, (8,28,49) ~3-9%}
// with mean run length h 4.03 / v 3.74 (N=3434/3694; iid gives 1.92/0.48
// same-adjacency). Chain fit on the run-length statistic: COPY-LEFT 45% +
// REPEAT-UP 35% (run 3.92; the +0.4 lag-1 residual over the measured 2.78/
// 2.82 is DOSBox display interpolation the port cannot reproduce at 1:1).
RGB speciesWellAt(int x, int y);

// tNG-F2 PLAYER-SPECIES PLATE LAW (docs/re/_wip_tNGF.md V0-F2 follow-up):
// the header plate x503..633 rows 8..37 is the dark speckle family
// (measured census 46.3/35.0/7.1/11.6 over (0,0,0)/(12,12,16)/(12,12,12)/
// (12,28,48)), chain 45/50 fitted on the measured text-free-row grain lags.
// Generator origin = named seam (as introSpeckleAt).
RGB speciesPlateAt(int x, int y);

}  // namespace ascend::ui
