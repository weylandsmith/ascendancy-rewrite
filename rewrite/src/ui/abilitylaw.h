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

// tABILS1 BUTTON-FACE LAYOUT + HIT LAW (seam S1 CLOSED — the geometry is the
// VENDOR'S, not a port rendering choice). docs/re/_wip_tABILS1.md W2/W5/W6:
// the ABILITYWIN paint proc 0x37cf8 (class vtable slot +0xc, restored
// 0x88940) begins by calling the generic dialog layout pass 0x34a04 (0x37cff,
// its only caller image-wide). That pass walks the window's child array
// [win+0x67] and gives EVERY child whose layout slot [child+0x35] == -1 an
// EQUAL-WIDTH COLUMN of a fixed band (0x34aad..0x34b1d):
//     cursor = [win+8] + 8            (window X0 + 8)
//     stop   = [win+8] + 0x147        (window X0 + 327 == X1 - 8)
//     column i: X0 = cursor_i, Y0 = [win+0xc] + 0xd9, Y1 = [win+0xc] + 0xf7
//               cursor_{i+1} = cursor_i + (stop - cursor_i)/(columns left)
//               X1 = cursor_{i+1}   (0x34b02 signed idiv, clamped to stop)
// The fields written are X0/Y0/X1/Y1 = +8/+0xc/+0x10/+0x14, i.e. exactly the
// four the click router tests (0x30e0e/0x30e17/0x30e20/0x30e29), so the hit
// test sees the laid-out columns — NOT the windows.txt full rect.
// The slot field is armed to -1 by msg 14, which the help-block child loader
// sends to every child it creates (0x34489 `mov ebx,0xe` -> 0x56ca4 -> the
// generic msg proc 0x33ff8 -> 0x336b4 `cmp dx,0xe / jbe 0x30dbb`), and is
// DISARMED to 0 by a hide (msg 2 -> 0x30d63 `mov [w+0x35],0`). So a HIDDEN
// child takes no column and the SURVIVOR EXPANDS to the whole band — the
// port's earlier "slot reserved, survivor does not slide" was wrong.
// tEVENTBTN CORRECTION TO THE BAND'S ANCHOR (docs/re/_wip_tEVENTBTN.md W9/W10):
// the band is anchored on the window's RUNTIME rect, which is NOT the
// windows.txt row. The help-dialog opener 0x33f40 — which ABILITYWIN's own
// opener 0x37b14 calls at 0x37b5e (`e8ddc3ffff`), in the same call position as
// the EVENTWIN notifier 0x2ab04's call at 0x2ab4f — OVERWRITES
// [win+8/+0xc/+0x10/+0x14] UNCONDITIONALLY at 0x33fa6..0x33fef with
// X0 = 0x50 (80) for screen modes {0,1,7,8,0x10,0x14} else 0x98 (152),
// Y0 = 0x78 (120), X1 = X0+0x14f, Y1 = Y0+0xff. So the band is
// 88..407 / 337..367, NOT the 68..387 / 317..347 tABILS1 computed from the
// table row. PIXEL PROOF on a scale-1.0 vendor EVENTWIN grab
// (work/r1/t298-run2-swallowed-popup/_raw_11_popup.png, content box measured
// img 80..719 x 100..579 = guest 640x480 1:1; scripts/tEVENTBTN_pixbar.py):
// frame lines at guest x 80.5/408.5, y 120.5/369.5 (runtime rect, 0.5 px);
// button bar one continuous dark run guest x 87..407 on rows 337..367; label
// ink centroids 167.0 / 327.0 vs predicted equal-half centres 167.5 / 327.0.
// The static rects predict a 95-px gap at 180..275 that the witness does not
// have, and centres 125 / 330. tABILS1's OWN witnesses cannot settle the
// ANCHOR (algebra, W9): fitting the frame lines to X0=H gives ox = fL - H*sx,
// so a label at guest c lands at img ox + (H+c)*sx = fL + c*sx — H cancels.
// What that witness DOES confirm is the equal-half SPLIT: predicted img
// 245.7 / 474.0 vs measured 245.0 / 477.0 (0.7 / 3.0 px).
// FOR ABILITYWIN (RUNTIME rect 80,120-415,375): band x 88..407, y 337..367;
// two visible buttons -> child[0] `Use^Ability` 88..247 and child[1] `Cancel`
// 247..407; collapsed -> the survivor 88..407.
// Hit bounds are INCLUSIVE on both edges and first-child-wins, matching the
// router's `cmp ebx,[+8] jl / cmp ebx,[+0x10] jg` walk. Returns the button's
// declared msg (1 = fire, 0 = dismiss) or -1 for a click inside the modal that
// hit no face (the ABILBUTTON msg-50-param1-0 dismiss). -2 = outside.
inline int abilityButtonBandX0() { return bandX0(kHelpDialogWin); }
inline int abilityButtonBandX1() { return bandX1(kHelpDialogWin); }
inline int abilityButtonBandY0() { return bandY0(kHelpDialogWin); }
inline int abilityButtonBandY1() { return bandY1(kHelpDialogWin); }

// The vendor's column split (0x34b02 `idiv`): the x-edge list of the columns
// for `visible` visible children, left to right, length visible+1.
inline std::vector<int> abilityButtonEdges(int visible) {
    return buttonBandEdges(kHelpDialogWin, visible);
}

template <class WidthFn>
int abilityButtonHit(const std::vector<AbilityButton>& buttons,
                     WidthFn widthOf, int x, int y) {
    (void)widthOf;  // tABILS1: the vendor's split is TEXT-INDEPENDENT
    if (!abilityDialogHit(x, y)) return -2;  // outside: inert (vendor waits)
    const std::vector<int> edges =
        abilityButtonEdges(static_cast<int>(buttons.size()));
    int i = 0;
    for (const auto& b : buttons) {
        if (x >= edges[i] && x <= edges[i + 1] && y >= abilityButtonBandY0() &&
            y <= abilityButtonBandY1())
            return b.msg;
        ++i;
    }
    return -1;  // inside, no face: the ABILBUTTON msg-50-param1-0 dismiss
}

// tABIL-USE (D44 item 1) + tABIL-USE-2 + t631-ABILCHARGE CORRECTION — THE
// CHARGING COLLAPSE LAW.
// The vendor OPENS A CHARGING ABILITY DIALOG ALREADY COLLAPSED: one bar
// labelled "OK" spanning the band, plus the FORMATTED countdown line (the
// witness work/r1/evidence/chamachies-special-ability-charging.png).
// tABIL-USE-2 read this as a post-PRESS state; t631-ABILCHARGE refutes that
// (docs/re/_wip_t631ABILCHARGE.md W8/W9): the realize path 0x5526c dispatches
// msg 1 to the window handler immediately after the block loader runs, and msg
// 1 is the handler's readiness leg — see abilityCollapsedAtOpen() below for the
// full TRIGGER -> PREDICATE -> RESOLVER chain.
// MEASURED mechanics (docs/re/_wip_tABILUSE.md W1..W6 + _wip_tABILUSE2.md W1..W6):
//   * The help-block child loader (0x3442d keyword 'BUTTON' 0x845a1) creates
//     ONE CHILD WINDOW per `button` record — the child index advances per
//     button (0x3443a `ADD [EBP+0x72],4 / INC [EBP+0x66]`), `title` sprintf's
//     into child+0x20 ('TITLE' keyword 0x845b7 -> write 0x344a4) and `msg`
//     writes child+0x47 ('MSG' 0x845c3 -> 0x3450f). So help abil19's
//     `Use^Ability msg 1` / `Cancel msg 0` ARE children [0] and [1] of the
//     window's child array at [window+0x67] (alloc 0x30c5a, append 0x30c8a,
//     stride-4 walk to 20 slots at 0x26fb0).
//   * The msg-1 leg (0x37bab) probes readiness (0x43b50, edx=0).
//     NOT ready (0x37bc5..0x37c77): (a) WM call 0x56ca4(child[0].index,
//     mode 2) = HIDE child[0] — the Use^Ability bar; (b) strcpy static id 0x1e
//     "OK" into child[1]+0x20 = the surviving bar's TITLE slot; (c) rebuilds
//     the "%d day%s" countdown into records[2]'s text buffer; (d) repaints
//     (0x37c78 vtable+0xc). READY (0x37bb9): sets records[2].TYPE=2 =
//     draw-nothing on the CHARGE LINE (tABIL-USE W4: painter 0x34cce, the
//     only record-type write in the image) and touches NO button.
// Port law (this header): the collapse is COMPUTED AT OPEN from readiness
// (abilityCollapsedAtOpen), because the vendor's msg-1 leg runs during open.
// While collapsed the fire face is not drawn (the vendor hides that child; its
// layout slot is DISARMED so the survivor takes the whole band — tABILS1 W5/W6),
// the surviving face draws the label "OK" (static id 0x1e), and any press
// dismisses — no fire, no "Done." result panel. A dialog opened while READY
// shows both faces with their block titles and no countdown line.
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
// t631-ABILCHARGE (docs/re/_wip_t631ABILCHARGE.md W8/W10) — THE COLLAPSE IS AN
// OPEN-TIME STATE, COMPUTED FROM READINESS, NOT LATCHED BY A PRESS.
// The TRIGGER -> PREDICATE chain (every address role-tagged):
//   TRIGGER   the pump opens ABILITYWIN at 0x56010 (call 0x37b14, the block
//             loader) and its NEXT statement 0x5601e..0x56029 calls the
//             window-realize routine 0x5526c, which UNCONDITIONALLY dispatches
//             msg 1 to the window's handler slot (0x553e5 `mov edx,1` /
//             `call [window+0xa7+8]`) before it lays out the children.
//   PREDICATE handler 0x37b6c routes msg 1 (0x37b90 `cmp dx,1` / 0x37b9a `jbe
//             0x37bab`) to the readiness probe 0x43b50 (edx=0), whose gate is
//             0x43b7c `cmp WORD[0x6780+2*ab], [race+0x19e] / jg not-ready` —
//             i.e. exactly abilityIsReady() below.
//   RESOLVER  the not-ready leg 0x37bc5 hides child[0] (WM 0x56ca4 mode 2),
//             formats the countdown into the record's own text buffer, and
//             strcpy's static id 0x1e "OK" into child[1]+0x20.
// So the readiness probe RUNS ON EVERY OPEN, one step after the block loader,
// and the collapse is in place BEFORE the first paint. Two independent
// confirmations: (a) the generic dialog handler 0x33ff8's own msg-1 leg
// (0x34033: invalidate + repaint) shows msg 1 IS the generic REFRESH message,
// which ABILITYWIN overrides with the probe; (b) a button press does NOT
// deliver msg 1 at all — a help.txt `msg N` becomes PARAM1 of the windows.txt
// SENDMESSAGE 50 (child+0x47 -> 0x2f32c posts it), and 50 is the handler's FIRE
// leg 0x37c9c. The earlier "open shows both faces, the press collapses" reading
// (_wip_tABILUSE2.md W4/W6b) is REFUTED; see that file's W8/W9 note.
// Corollary the vendor's own bytes prove: before msg 1 runs the countdown
// buffer still holds help.txt's RAW template "It will take %d day%s ..." (only
// two sprintf sites exist, 0x37c13 and 0x3b28f, neither in the block loader
// 0x34148 nor the painter 0x34a04), so a both-faces first paint would show a
// literal "%d day%s" on screen. The user's capture shows "23 days".
// `collapsed` therefore = the dialog's msg-1 leg having run against a NOT-READY
// ability: true at open whenever the ability still charges AND the block has a
// fire face. A block with no msg==1 face (the 7 passives) can never collapse.
inline bool abilityCollapsedAtOpen(const std::vector<AbilityButton>& buttons,
                                   int charge, int cadenceTurns) {
    bool hasFireFace = false;
    for (const auto& b : buttons)
        if (b.msg == 1) hasFireFace = true;
    return hasFireFace && !abilityIsReady(charge, cadenceTurns);
}
// `collapsed` = the vendor's hidden-child[0] state (0x37bc5 leg). Only the
// msg==1 face is ever hidden.
inline bool abilityFaceVisible(const AbilityButton& b, bool collapsed) {
    return !collapsed || b.msg != 1;
}
// The collapsed survivor's label is the runtime overwrite with static id 0x1e
// ("OK", work/r1/game/static.txt id 30) into child[1]+0x20 — a LABEL change,
// never a msg change: the survivor keeps msg 0.
inline std::string abilityFaceLabel(const AbilityButton& b, bool collapsed) {
    return (collapsed && b.msg != 1) ? std::string("OK") : b.title;
}

// The hit law WITH the collapse gate. tABILS1 W5(3): hiding a child DISARMS
// its layout slot (msg 2 -> 0x30d63 `mov [w+0x35],0`), so a hidden child takes
// NO COLUMN and the survivors split the whole band — the collapsed survivor
// occupies x 68..387, it does NOT keep a reserved slot. Returns the face's msg
// if visible, else -1 (the ABILBUTTON msg-50-param1-0 dismiss). -2 = outside.
template <class WidthFn>
int abilityButtonHitGated(const std::vector<AbilityButton>& buttons,
                          bool collapsed, WidthFn widthOf, int x, int y) {
    (void)widthOf;  // tABILS1: the vendor's split is TEXT-INDEPENDENT
    if (!abilityDialogHit(x, y)) return -2;
    int visible = 0;
    for (const auto& b : buttons)
        if (abilityFaceVisible(b, collapsed)) ++visible;
    if (visible <= 0) return -1;
    const std::vector<int> edges = abilityButtonEdges(visible);
    int col = 0;
    for (const auto& b : buttons) {
        if (!abilityFaceVisible(b, collapsed)) continue;  // no column at all
        const bool in = x >= edges[col] && x <= edges[col + 1] &&
                        y >= abilityButtonBandY0() && y <= abilityButtonBandY1();
        if (in) return b.msg;
        ++col;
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
