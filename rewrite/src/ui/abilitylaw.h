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

// tABIL-USE (D44 item 1) + tABIL-USE-2 CORRECTION — THE CHARGING COLLAPSE LAW.
// The vendor does NOT grey anything out and does NOT hide the fire face at
// OPEN time: pressing Use^Ability while the ability still charges COLLAPSES
// the dialog into a single bar labelled "OK" (the witness
// work/r1/evidence/chamachies-special-ability-charging.png). MEASURED,
// docs/re/_wip_tABILUSE.md W1..W6 + docs/re/_wip_tABILUSE2.md W1..W6:
//   * The help-block child loader (0x3442d keyword 'BUTTON' 0x845a1) creates
//     ONE CHILD WINDOW per `button` record — the child index advances per
//     button (0x3443a `ADD [EBP+0x72],4 / INC [EBP+0x66]`), `title` sprintf's
//     into child+0x20 ('TITLE' keyword 0x845b7 -> write 0x344a4) and `msg`
//     writes child+0x47 ('MSG' 0x845c3 -> 0x3450f). So help abil19's
//     `Use^Ability msg 1` / `Cancel msg 0` ARE children [0] and [1] of the
//     window's child array at [window+0x67] (alloc 0x30c5a, append 0x30c8a,
//     stride-4 walk to 20 slots at 0x26fb0).
//   * The ABILITYWIN msg-1 leg (0x37bab) probes readiness (0x43b50, edx=0).
//     NOT ready (0x37bc5..0x37c77): (a) WM call 0x56ca4(child[0].index,
//     mode 2) = HIDE child[0] — the Use^Ability bar; (b) strcpy static id 0x1e
//     "OK" into child[1]+0x20 = the surviving bar's TITLE slot; (c) rebuilds
//     the "%d day%s" countdown into records[2]'s text buffer; (d) repaints
//     (0x37c78 vtable+0xc). READY (0x37bb9): sets records[2].TYPE=2 =
//     draw-nothing on the CHARGE LINE (tABIL-USE W4: painter 0x34cce, the
//     only record-type write in the image) and touches NO button.
//   * The OPEN path (0x55ffb -> 0x56d1c "ABILITYWIN" -> 0x37b14, opener
//     0x37b14..0x37b69) NEVER probes readiness and never hides anything, so a
//     dialog opened while charging shows BOTH bars with their block titles;
//     the collapse is a STATE reached by pressing the msg-1 bar.
// Port law (this header): the dialog carries a collapsed flag, SET when the
// msg==1 (fire) face is pressed while NOT ready, CLEARED on every open.
// While collapsed the fire face is not drawn (the vendor hides that child;
// the SLOT IS STILL RESERVED so the survivor does not slide), the surviving
// face draws the label "OK" (static id 0x1e), and any press dismisses — no
// fire, no "Done." result panel. While NOT ready and not collapsed the faces
// draw their block titles exactly as the vendor's open state does.
// RESIDUAL SEAM (recorded, not guessed): the vendor's FIRE leg is msg 50 with
// param1==1 (0x37b9c/0x37c9c) and no drawn child is attributed as its sender
// (windows.txt ln2152-2185 gives BOTH ABILBUTTONs SENDMESSAGE 50 SENDPARAM1 0,
// and the helpwin `msg` keyword writes child+0x47 with no param keyword); the
// port therefore keeps the Use^Ability face AS the fire control when READY —
// the user-facing behaviour the D43 fix shipped and the playtest confirmed —
// and applies only the measured collapse (no fire, no result panel, OK label)
// to the not-ready press. Draw and hit MUST both ask these predicates.
inline bool abilityIsReady(int charge, int cadenceTurns) {
    return !(cadenceTurns > charge);  // 0x43b7c `cmp cadence,charge / jg`
}
// `collapsed` = the vendor's hidden-child[0] state (0x37bc5 leg), NOT the
// readiness flag: an open charging dialog is NOT collapsed and shows both
// bars. Only the msg==1 face is ever hidden.
inline bool abilityFaceVisible(const AbilityButton& b, bool collapsed) {
    return !collapsed || b.msg != 1;
}
// The collapsed survivor's label is the runtime overwrite with static id 0x1e
// ("OK", work/r1/game/static.txt id 30) into child[1]+0x20 — a LABEL change,
// never a msg change: the survivor keeps msg 0.
inline std::string abilityFaceLabel(const AbilityButton& b, bool collapsed) {
    return (collapsed && b.msg != 1) ? std::string("OK") : b.title;
}

// The hit law WITH the collapse gate: walks every face (advancing the slot for
// the hidden one exactly as the vendor's child walk advances), returning the
// face's msg ONLY if visible, else the -1 full-rect dismiss. -2 = outside.
template <class WidthFn>
int abilityButtonHitGated(const std::vector<AbilityButton>& buttons,
                          bool collapsed, WidthFn widthOf, int x, int y) {
    if (!abilityDialogHit(x, y)) return -2;
    int bx = kAbilityWin.x0 + 10;
    const int by0 = kAbilityWin.y1 - 40, by1 = by0 + 21;
    for (const auto& b : buttons) {
        const int w = widthOf(b.title) + 12;
        if (x >= bx && x < bx + w && y >= by0 && y <= by1)
            return abilityFaceVisible(b, collapsed) ? b.msg : -1;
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
