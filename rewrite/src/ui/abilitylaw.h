// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// t409 SPECIAL ABILITY dialog law (docs/re/_wip_t409.md F1/F2).
//
// THE VENDOR BUTTON IS NOT DEAD [verified disassembly, restored image]:
// the msg-5 rail press lands in the winmgr path at 0x55ffb..0x56010 —
//   MOV EDX,0x85975 ("ABILITYWIN") ; CALL 0x56d1c (window-by-name lookup)
//   CALL 0x37b14                   ; the opener below
// and the opener 0x37b14..0x37b69 builds the dialog TEXT:
//   DL = [0x7458e] (player specnum) -> race record base 0x12e16 + specnum*494
//   -> [rec+0x19a] >> 24 = ability index -> sprintf("abil%02d") (pool
//   0x84848 file "help.txt") -> CALL 0x33f40 (topic panel opener).
// So the dialog shows the PLAYER SPECIES' help.txt `help abilNN` block in
// the ABILITYWIN modal (windows.txt ln2136: TYPE 22, STATE "0",
// 60,100-395,355, SHAPEFRAME -1 = CODE-DRAWN, children ABILBUTTON0/1 cover
// the SAME full rect and send msg 50 = the dialog-button dismiss family of
// the HELPWINDOW/EVENTWIN modal lib).
//
// THE BLOCK FORMAT [verified help.txt ln1713..2511, 21 blocks]:
//   help abilNN / text "<Race> Special Ability" endtext / pos 10 50
//   text <body> endtext / pos 10 125
//   [charged only] text "It will take %d day%s to amass the energy needed
//    to use your ability." endtext / pos 10 160
//   button title Use^Ability msg 1  +  button title Cancel msg 0   (charged)
//   button title OK msg 0                                          (passive)
// The `pos` lines are WINDOW-RELATIVE (10,50 / 10,125 / 10,160) — the first
// cited text geometry for this dialog; buttons carry NO pos (NAMED SEAM S1:
// ABILBUTTON0/1 full-rect hit law is the only button geometry in the table,
// so the port hits the WHOLE window rect as dismiss and draws the button
// faces at the cited body column; the vendor's per-button split of the full
// rect is unmapped).
//
// USE-ABILITY (button msg 1) IS THE PLAYER FIRE PATH [tRES23 CLOSED — the
// seam note below is SUPERSEDED; law docs/re/ability-fire-tres23.md F2/F5/F7]:
// ABILITYWIN's message handler is 0x37b6c (the class record at file 0x8893c
// holds 0x37b6c for this window family). It dispatches on dx (msg) / ebx
// (param1):
//   dx in [1,0x32]  -> 0x37bab QUERY: `edx=0, call 0x43b50` = the body's
//     PROBE leg (0x43b93 `cmp edx,1` fails -> returns the readiness verdict
//     -1/0 and runs NO effect, touches NO counter). NOT ready -> rebuild the
//     panel's second text slot with the "%d day%s" line (ebx=[row+0x19e],
//     edx=WORD[0x6780+2*ab]-ebx, `cmp edx,1` picks static.txt id 0x1c ""
//     else 0x1d "s"). READY -> 0x37bb9 sets window state byte +0xccb=2
//     (its ONLY reference in the image) and repaints WITHOUT rebuilding.
//   dx == 50 && ebx == 1 -> 0x37cad FIRE: `edx=1, call 0x43b50` (the effect
//     leg; cadence gate 0x43b7c, counter reset 0x441c9->0x4400a), then
//     sprintf("abres%02d", ability index) + 0x33f40 = SWAP THE PANEL to the
//     result block, then repaint. THE RETURN VALUE IS IGNORED: an unready
//     fire shows the same "Done." panel and consumes nothing (0x43b82
//     returns before any write).
//   anything else (incl. msg 50 param1 0 = the full-rect ABILBUTTON0/1)
//     -> 0x33ff8, the generic dialog dismiss.
// So: a click on the Use^Ability face FIRES, any other inside click
// DISMISSES, outside is inert. The fire is Campaign::fireAbilityFor().
// [seam S4 CLOSED] the dialog is no longer read-only.
// [seam S1 STILL OPEN] the per-button split of the full-rect hit law is
// unmapped (ABILBUTTON0/1 both cover 60,100-395,355 in windows.txt); the
// port hits the DRAWN faces (bottom row, the only cited geometry) first and
// treats any other inside click as the msg-50-param1-0 dismiss.
// [seam S5 CLOSED tABIL-USE 2026-12-07] the ready-state paint at 0x37bb9 sets
// the record TYPE byte of records[2] (obj+0xccb == 0xc95 + 2*27, the charge
// line's record) to 2, and the dialog painter FUN_00034a04 at 0x34cce draws
// NOTHING for type 2 (0 = text, 1 = button, 2 = suppressed, else the parse
// trap at 0x34cd3). The port omitting the "%d day%s" line once ready was
// therefore the vendor law all along; see docs/re/_wip_tABILUSE.md W1..W5.
#include <string>
#include <vector>

#include "ui/layout.h"

namespace ascend::ui {

struct AbilityButton {
    std::string title;  // '^' word-join already joined ("Use Ability")
    int msg = 0;        // verbatim msg field
};

struct AbilityPanel {
    int index = -1;         // the NN in "abilNN"
    std::string title;      // "<Race> Special Ability" (verbatim)
    std::string body;       // main text block (vendor line breaks kept)
    std::string chargeLine; // "" unless the block carries the %d day%s line
    std::vector<AbilityButton> buttons;
};

// Parse every `help abilNN` block out of help.txt. Expects exactly 21
// blocks, indices 0..20 contiguous (the gate-3m census); refuses otherwise.
bool loadAbilityPanels(const std::string& helpTxtPath,
                       std::vector<AbilityPanel>* out, std::string* err);

// The panel for ability index `idx` (== SpeciesAbility ordinal == the
// vendor's race-record +0x19a byte), or null out of domain.
const AbilityPanel* panelForIndex(const std::vector<AbilityPanel>& panels,
                                  int idx);

// The ABILITYWIN modal rect VERBATIM (windows.txt ln2136-2143): x0 60 y0
// 100 x1 395 y1 355.
extern const Rect kAbilityWin;

// tRES23: the `help abresNN` RESULT BLOCKS (help.txt — 14 of them, exactly
// the CHARGED ability indices {5..14,16,17,19,20}; passives have none). The
// vendor swaps one in AFTER A FIRE: the confirm leg 0x37cad sprintf's
// "abres%02d" (pool 0x1ca1 -> file 0x84851) + "help.txt" and calls the same
// panel loader 0x33f40 the opener used for "abil%02d" — so the dialog
// REPLACES itself with the result panel (abres19: "Done.  Your research
// will be complete in one day." + ONE button OK msg 0, help.txt 2449..2463).
// The text is STATIC per ability: 0x37cad..0x37cef branches on nothing —
// firing an unready ability shows the same "Done." panel (the body's 0x43b82
// not-ready return is not consulted by the confirm leg).
// Census law enforced: exactly 14 blocks, indices == the charged set.
bool loadAbilityResultPanels(const std::string& helpTxtPath,
                             std::vector<AbilityPanel>* out, std::string* err);

// Dialog hit law [verified]: ABILBUTTON0/1 BOTH cover the full ABILITYWIN
// rect (windows.txt ln2152-2185) — every click inside the modal is a
// dialog-button press (msg 50 dismiss family). Outside the rect: no-op.
bool abilityDialogHit(int x, int y);

// tRES23 BUTTON-FACE LAYOUT + HIT LAW. windows.txt gives ABILBUTTON0/1 the
// SAME full rect (60,100-395,355) with SENDMESSAGE 50 / SENDPARAM1 0, so the
// table cannot say where the help-block buttons (Use^Ability msg 1, Cancel
// msg 0) sit — seam S1 stays open. What IS cited is the DISPATCH: msg 50 +
// param1 1 -> FIRE, anything else -> dismiss (0x37b6c 0x37b9c/0x37c9c). The
// port therefore keeps the full-rect dismiss as the DEFAULT and carves the
// DRAWN faces out of it, first face wins, so a click is unambiguous:
//   face i occupies x = kAbilityWin.x0+10 + sum(w_j + 10 for j<i), width
//   textWidth(title_i)+12, y = kAbilityWin.y1-40 .. y1-19 (the geometry the
//   draw loop uses — the ONLY geometry available; seam S1).
// Returns the button's declared msg (1 = fire, 0 = dismiss) or -1 for a
// click inside the modal that hit no face (the ABILBUTTON msg-50-param1-0
// dismiss). `titles` in draw order; `widthOf` is the port's text metric.
template <class WidthFn>
int abilityButtonHit(const std::vector<AbilityButton>& buttons,
                     WidthFn widthOf, int x, int y) {
    if (!abilityDialogHit(x, y)) return -2;  // outside: inert (vendor waits)
    int bx = kAbilityWin.x0 + 10;
    const int by0 = kAbilityWin.y1 - 40, by1 = by0 + 21;  // draw loop geometry
    for (const auto& b : buttons) {
        const int w = widthOf(b.title) + 12;
        if (x >= bx && x < bx + w && y >= by0 && y <= by1) return b.msg;
        bx += w + 10;
    }
    return -1;  // inside, no face: the ABILBUTTON msg-50-param1-0 dismiss
}

// tABIL-USE (D44 item 1) THE FIRE-FACE VISIBILITY LAW. The VENDOR exposes the
// Use^Ability face while the ability is still charging — MEASURED, not
// assumed (docs/re/_wip_tABILUSE.md W1..W6):
//   * The dialog painter FUN_00034a04 walks the parsed help-block records at
//     obj+0xc95 stride 0x1b (0x34bcd `ADD EBP,0xc95`, advance 0x34cec
//     `ADD EBP,0x1b`, bound obj+0xda3) and dispatches on the record TYPE byte
//     0x34bfb `MOV AH,[EBP]`: 0 -> draw text (0x34c02..0x34c43), 1 -> draw
//     button (0x34c48..0x34ccc, CALL 0x2fb38 — NO state/disabled operand),
//     2 -> 0x34cce `CMP AH,2 / JZ 0x34ce4` = DRAW NOTHING, then advance to the
//     NEXT record all the same (0x34ce4 is the loop tail, so a suppressed
//     record still consumes its slot).
//   * The only write to any record type byte in the whole image is 0x37bb9
//     `MOV byte ptr [EBP+0xccb],2` (byte-scan of the restored image for the
//     disp32 `cb 0c 00 00`: exactly one hit), and +0xccb == records[2]+0 —
//     the CHARGE-LINE record of a charged ability block (0xc95+2*27=0xccb;
//     the same handler sprintf's the countdown into obj+0xcd0 == records[2]+5,
//     that record's text pointer). It fires on the READY leg of the 0x43b50
//     probe, so the vendor HIDES THE COUNTDOWN WHEN READY and draws it while
//     charging — the opposite of hiding the button.
//   * No readiness gate exists anywhere on the open path (0x55ffb ->
//     0x56d1c "ABILITYWIN" -> 0x37b14) nor on the fire path (msg 50 param1 1
//     -> 0x37cad, whose 0x43b50 return value is IGNORED, so an unready fire
//     still swaps in the "Done." result panel while consuming nothing).
// So hiding the face is a DELIBERATE DEVIATION the user asked for (D44 item
// 1), implemented with the vendor's OWN suppression mechanism (type 2 = not
// drawn) rather than an invented grey-out: while the ability is NOT ready the
// msg==1 (fire) face is absent. Suppression follows the vendor's walk — the
// SLOT IS STILL RESERVED (a hidden face does not slide its neighbours), and a
// click landing on a hidden face falls through to -1 = the vendor's
// ABILBUTTON msg-50-param1-0 full-rect dismiss, so no new click semantics are
// invented either. Draw and hit MUST both ask this predicate or they drift.
inline bool abilityIsReady(int charge, int cadenceTurns) {
    return !(cadenceTurns > charge);  // 0x43b7c `cmp cadence,charge / jg`
}
inline bool abilityFaceVisible(const AbilityButton& b, bool ready) {
    return ready || b.msg != 1;  // fire face suppressed while charging
}

// The hit law above WITH the readiness gate: walks every face (advancing the
// slot for hidden ones exactly as the vendor's record walk advances past a
// type-2 record), returning the face's msg ONLY if it is visible, else the
// -1 full-rect dismiss. -2 still means outside the modal.
template <class WidthFn>
int abilityButtonHitReady(const std::vector<AbilityButton>& buttons, bool ready,
                          WidthFn widthOf, int x, int y) {
    if (!abilityDialogHit(x, y)) return -2;
    int bx = kAbilityWin.x0 + 10;
    const int by0 = kAbilityWin.y1 - 40, by1 = by0 + 21;
    for (const auto& b : buttons) {
        const int w = widthOf(b.title) + 12;
        if (x >= bx && x < bx + w && y >= by0 && y <= by1)
            return abilityFaceVisible(b, ready) ? b.msg : -1;
        bx += w + 10;
    }
    return -1;
}

// Format the charged block's "%d day%s" line (vendor template verbatim in
// the parsed chargeLine): remaining days + the plural law used across the
// port (n==1 -> "", else "s"; fleet-screen F10 sibling). [seam note] the
// vendor's remaining-days operand is unmapped; the port passes
// abilityChargeTurns - currentCharge (never below 0).
std::string formatChargeLine(const std::string& tmpl, int remaining);

// Greedy word-wrap for the body blocks: the vendor lines are already
// sentence-broken at ~70 chars but the 336-px modal fits ~50 small-font
// chars; wrapping is a PORT rendering choice (labelled seam S2), never a
// text change (the parser keeps the vendor bytes verbatim).
std::vector<std::string> wrapBody(const std::string& text, int maxChars);

}  // namespace ascend::ui
