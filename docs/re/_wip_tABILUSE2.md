# tABIL-USE-2 — the vendor DOES hide the fire button while charging

USER EVIDENCE (authoritative): `scratchpad/chamachies-special-ability-charging.png`
— the original game's Chamachi ability dialog while charging. It shows the
title, the two body lines, the countdown line "It will take 23 days to amass
the energy needed to use your ability.", and ONE bottom button labelled
**OK**. There is no "Use Ability" face. Copied to
`work/r1/evidence/chamachies-special-ability-charging.png`.

VERDICT: the previous closure (docs/DECISIONS.md "D44 ITEM 1 RESOLVED", which
claimed the vendor draws `Use^Ability` while charging and lets an unready press
fire) is **REFUTED**. The user's screenshot is right; the earlier analysis was
wrong, and the reason it was wrong is instructive.

## Why the earlier analysis was wrong
It derived the button set from the STATIC table only — help.txt `help abil19`
declares `button / title Use^Ability / msg 1` + `button / title Cancel /
msg 0` — and from the dialog painter's record-type branches (0 text, 1 button,
2 draw-nothing). From those two sources alone, "the buttons are static per
block, therefore Use is always drawn" follows. But it missed that the message
handler **rewrites the button label at runtime** on the not-ready leg, which
neither the block table nor the painter shows.

## The measured law (work/ascend_payload.bin, file offsets)
ABILITYWIN message handler `0x37b6c` (prologue verified: `push esi/edi/ebp;
sub esp,0x78`), dispatch on `dx` (msg):

    0037b90  cmp    dx, 1
    0037b94  jb     0x37ca1            ; msg 0        -> generic dismiss
    0037b9a  jbe    0x37bab            ; msg 1        -> QUERY leg
    0037b9c  cmp    dx, 0x32
    0037ba0  je     0x37c9c            ; msg 50       -> 0x37c9c (cmp ebx,1 -> FIRE)

QUERY leg (the `Use^Ability` button's own msg 1):

    0037bab  mov    eax, esi           ; species record base
    0037bad  xor    edx, edx           ; edx = 0  = PROBE (no effect)
    0037baf  call   0x43b50            ; readiness verdict
    0037bb4  cmp    eax, -1
    0037bb7  jne    0x37bc5            ; != -1 -> NOT ready
    0037bb9  mov    byte [ebp+0xccb], 2 ; READY: record[2].TYPE = 2 = draw-nothing
    0037bc0  jmp    0x37c78            ;        repaint, nothing else

NOT-READY leg `0x37bc5..0x37c77` does TWO writes, not one:

    0x37bc5..0x37c48  rebuild the "%d day%s" countdown into record[2]'s text
                      buffer [ebp+0xcd0] (sprintf from the block template,
                      plural from static id 0x1c "" / 0x1d "s").
    0x37c49  mov    eax, 0x1e          ; <-- static string id 0x1e
    0x37c4e  call   0x21a20            ; the static-string getter
    0x37c53  mov    edx, [ebp+0x67]    ; the dialog's button-bar object
    0x37c56  mov    edi, [edx+4]
    0x37c5b  add    edi, 0x20          ; the button LABEL slot
    0x37c5f..0x37c75  strcpy edi <- the string

`work/r1/game/static.txt` id 0x1e is the literal **`"OK"`** (id 0x1c `""`,
0x1d `"s"`, 0x1f `"Name Your Colony"` — the id map was read out of the file's
own `// N` comment markers). So while the ability is charging the handler
RELABELS the dialog's button to "OK", exactly as the screenshot shows. The
READY leg does not touch that slot, so the label comes from the freshly parsed
`help abilNN` block (`Use^Ability`) when the dialog is opened in the ready
state.

EVIDENCE GRADE, stated precisely:
  [verified] the not-ready leg writes static id 0x1e; static.txt id 0x1e is the
             literal "OK"; the write happens on the NOT-READY leg only and the
             ready leg never touches that slot.
  [inferred] that `[[ebp+0x67]+4]+0x20` is the DRAWN button's label buffer.
             Corroboration: the screenshot shows exactly one button reading
             "OK" in precisely this state, and the write is readiness-gated.
             But a scan for stores to +0x67 inside the panel opener 0x33f40 and
             the block loader 0x34148 found none, so the object behind +0x67 is
             NOT yet attributed. Do not cite the slot offset as measured law;
             cite the write and the screenshot.

## LAW (supersedes the D44 item-1 closure)
* Charging: the dialog shows the countdown line and a single button labelled
  **OK**. No fire face. (Mechanism: runtime label overwrite with static id
  0x1e, not record-type suppression.)
* Ready: countdown suppressed (record[2].TYPE=2, painter draws nothing) and the
  button label is the block's `Use^Ability`.
* Pressing the button while charging routes msg 1 -> the QUERY leg -> not-ready
  -> rebuilds the countdown and relabels; it does NOT fire and does NOT show the
  "Done. Your research will be complete in one day." result panel. (The FIRE leg
  is msg 50 with param1==1; how a charging dialog ever raises that is an OPEN
  SEAM, and it does not matter for the visible law.)
* The user's stated expectation ("shouldn't expose a 'use' button while
  charging") is therefore VENDOR LAW, not a design deviation.

## WHAT TO FIX
`rewrite/src/ui/abilitylaw.h::abilityFaceVisible` suppresses the fire face
while charging — the right visible outcome for the fire face, but wrong on two
points: (a) we still draw `Cancel`, where the vendor shows a single `OK`;
(b) the shipped code is marked as a DEVIATION from the vendor, which is now
false and must be relabelled as the law. Fix: while charging, draw one button
labelled `OK` (static id 0x1e equivalent) instead of suppressing + `Cancel`;
a press while charging dismisses/rebuilds rather than firing. Update the
OQ-ABILUI ledger row and the DECISIONS correction.

OPEN SEAM (do not invent an answer): which button-bar slot offset (+0x20 vs a
per-button stride) and whether `Cancel` is also suppressed or merely
off-screen. The screenshot shows one wide centred `OK` bar spanning the dialog
width, which suggests the dialog has one generic bottom bar rather than two
side-by-side faces; the `help` block's two `button` records may both map onto
that bar with the label chosen at runtime. Resolve against the capture rig
(one screenshot of a READY Chamachi dialog settles the ready-state label).
