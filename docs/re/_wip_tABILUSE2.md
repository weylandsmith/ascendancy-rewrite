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

## SEAM CLOSED OFFLINE, 2026-12-08 tABIL-USE-2 (scripts/tABILUSE2_bar{,2,3,4,5}.py)

The seam did NOT need the capture rig. `[obj+0x67]` is not a mystery object —
it is the window's CHILD-WINDOW POINTER ARRAY, and the dialog has exactly two
children. Measured, base-0 `work/ascend_restored.bin`:

W1 THE +0x67 OBJECT IS THE CHILD ARRAY [verified disasm].
    Allocate 0x30c5a `MOV [ECX+0x67],EAX` immediately after `MOV EBX,0x50` /
    `CALL 0x2a51c` (20 slots); append 0x30c8a `MOV EAX,[ECX+0x67]` /
    `MOV [EAX+EDX*4],ESI`; iterate 0x26fb0..0x26fc7 walks it stride 4 with the
    bound `CMP EDI,0x50` (20 children). 39 disp8 `+0x67` sites, all child-array
    shaped. The WIP's "the object behind +0x67 is NOT yet attributed" is
    RESOLVED.

W2 +0x20 IS THE DRAWN CHILD TITLE SLOT [verified disasm — closes the WIP's
    one [inferred] step]. The child-config loader at 0x34493 compares the
    parsed keyword against `0x845b7` = the literal `'TITLE'` (string dump in
    bar5 output), and on match 0x344a4..0x344ca does
    `EAX=[[EBP+0x76]+0x67]; EAX+=[EBP+0x72]; EAX=[EAX]; ADD EAX,0x20` then
    `CALL 0x7739d` (sprintf) into it. So `child[idx]+0x20` is where a child
    window's TITLE text lands, and the not-ready leg 0x37c53 writes
    `child[1]+0x20` = static id 0x1e `"OK"`. Sibling keyword branches prove the
    field map: `'PANE'` (0x845cd) -> sscanf 4 ints into child+0x8/+0xc/+0x10/
    +0x14 (the child rect) at 0x34517..0x34575.

W3 THE NOT-READY LEG DOES TWO THINGS: HIDES CHILD 0, RELABELS CHILD 1.
    0x37bc5..0x37be0 `EAX=[EBP+0x67]; EDX=[[EAX]+0x41]` = child[0]'s WINDOW
    INDEX (field +0x41), `EBX=2`, `EAX=0x7a35c` (window-manager table base),
    `PUSH 0`, `CALL 0x56ca4`. Callee 0x56ca4: `EAX=[EAX+0x4226]>>16` guard,
    `EAX=[ESI+EAX*4+4]` (index*3 dword table stride 12) -> `ESI=[EAX+0xa7]`
    VTABLE -> `CALL [ESI+8]` with the mode sign-extended from DI. So it is a
    per-window STATE call, mode 2. Then 0x37c49..0x37c75 relabels child[1].
    The READY leg 0x37bb9 does NEITHER (only records[2].TYPE=2, the countdown
    suppression already closed as tABIL-USE W4).
    MODE-2 SEMANTICS [inferred, corroborated by the witness]: hide. The
    witness screenshot shows exactly ONE bar while charging, and ABILITYWIN
    has EXACTLY TWO children — windows.txt ln2152-2185 ABILBUTTON0 and
    ABILBUTTON1, both PARENT ABILITYWIN, both the full rect 60,100-395,355,
    both SHAPEFRAME -1, both SENDMESSAGE 50 SENDPARAM1 0. Hide one + relabel
    the other == one bar reading OK. There is no third child to be the
    "generic bar" the earlier WIP hypothesised.

W4 THE OPENER DOES NOT QUERY READINESS [verified disasm 0x37b14..0x37b69:
    sprintf "abil%02d" + panel loader 0x33f40, NO 0x43b50 call, NO child
    hiding; the rail path 0x55ffb..0x56010 likewise never sends msg 1]. So the
    FIRST paint of a charging dialog carries the block's own titles on both
    children (`Use^Ability` + `Cancel`), and the OK state is reached by the
    msg-1 leg [inferred from that absence + the witness being a post-press
    state; a live open-while-charging screenshot would upgrade this to
    observed]. Consequence for D44: the user's complaint ("shouldn't expose a
    'use' button while charging") describes the OPEN state correctly — the
    vendor DOES expose it on open — and the screenshot shows the POST-PRESS
    state. Both the tABIL-USE close and the user were right about different
    instants; the WIP's refutation was right that a relabel exists and wrong
    that the vendor hides it from the start.
    Corollary that CONSTRAINS the msg-1 trigger: a passive-ability block has
    ONE button (`OK msg 0`) and no charge line, so its child[1] does not
    exist. If the msg-1 leg ever ran for a passive, 0x37c56 `MOV EDI,[EDX+4]`
    would dereference an empty child slot. So msg 1 must originate from the
    `msg 1` BUTTON (which passives lack), not from window-open. [inferred,
    load-bearing: it is why the port must show both faces on open]

W5 CONSEQUENCE FOR THE PORT (the actual fix):
    * charging: face 0 (the msg==1 fire face) HIDDEN; the OTHER face's label
      becomes "OK"; a press = dismiss; NO fire, NO "Done." result panel.
    * ready: both faces with their block titles; countdown line suppressed
      (existing tABIL-USE W4 law, unchanged).
    * open-while-charging: both faces still shown (W4) — the port's current
      always-suppress-while-charging is therefore ALSO wrong, in the opposite
      direction from the original bug.
    * the fire face must never fire while charging (the existing
      `abilityFaceVisible` gate stays), and the relabel is a LABEL change, not
      a msg change: the OK face keeps msg 0.

## W6 THE MSG CHAIN AND THE COLLAPSE STATE MACHINE (2026-12-08, cont.)

W6a THE HELP BLOCK BUILDS CHILD WINDOWS [verified disasm of the child-config
    loader, keyword pool decoded via the OQ-011 pool-relative law (imm +
    0x82bb0 = file offset into the data pool): 'BUTTON' 0x845a1, 'TITLE'
    0x845b7, 'MSG' 0x845c3, 'PANE' 0x845cd, 'BPOS' 0x845e1, 'BL' 0x845ec,
    'BR' 0x845ef, plus the text keywords TEXT/ENDTEXT (helpwin.cpp strings
    0x845a8/0x845f7/0x84606 pin the source file). Each `button` keyword
    ADVANCES the child index (0x3443a `ADD [EBP+0x72],4 / INC [EBP+0x66]`,
    bound-checked against [parent+0x69]>>16 at 0x3444a with the '..\helpwin.cpp'
    line-0x145 assert); `title` sprintf's into child+0x20 (0x34493 keyword ->
    0x344a4 write); `msg` writes child+0x47 (0x3450f); `PANE` sscanf's the
    rect into child+8/+0xc/+0x10/+0x14 (0x34553..0x34575); 'BL'/'BR' position
    the button bar from the PARENT's width/height (0x345d8/0x34622).
    So help abil19's two `button` records ARE child[0] (`Use^Ability`, msg 1)
    and child[1] (`Cancel`, msg 0) of the child array at [window+0x67] —
    which is exactly what the not-ready leg manipulates (hide child[0],
    relabel child[1]). The alternative reading (windows.txt ABILBUTTON0/1 own
    slots 0/1) would make the hide invisible — REFUTED by the witness.
W6b THE COLLAPSE IS A STATE, REACHED BY THE USE PRESS, NOT AN OPEN STATE
    [verified + corroborated]. The opener 0x37b14..0x37b69 builds the panel
    and NEVER calls the readiness probe 0x43b50, and the rail path 0x55ffb
    (lookup 'ABILITYWIN' -> 0x37b14 -> 0x5526c repaint) sends no msg 1. So a
    dialog OPENED while charging shows BOTH faces with their block titles;
    msg 1 arrives only from child[0]'s press (its child+0x47 msg field), and
    the not-ready leg then hides child[0], relabels child[1] "OK", rebuilds
    the countdown line and repaints (0x37c78 repaint via vtable+0xc). The
    collapsed state persists until the window closes (every open re-parses
    the block). The witness screenshot IS this collapsed state: countdown
    line + ONE wide bar reading OK.
W6c CONSEQUENCE (supersedes the W5 sketch): the port's pre-press suppression
    (tABIL-USE: hide the fire face whenever not ready) is wrong in the OPEN
    state and right in the COLLAPSED state. The vendor law is a state
    machine: open -> both faces (Use + Cancel); press Use while NOT ready ->
    COLLAPSED (fire face hidden, survivor labelled "OK", countdown rebuilt,
    NO fire, NO abresNN panel); press anything while collapsed -> dismiss
    (msg 0 / the ABILBUTTON msg-50-param1-0 full-rect dismiss); press Use
    while READY -> msg-50-param1-1 fire path (tRES23, unchanged); the
    collapse RESETS on every open (0x37b14 rebuilds children).

## W7 USER WITNESS OF THE READY STATE CORROBORATES W6b (2026-12-12)

The user supplied `scratchpad/Chamachies-special-ability-ready.png` (ability
READY) alongside the earlier charging capture. Measured from the bar crop
(`work/r1/bar_Chamachies-special-ability-ready.png`, cropped to the ABILITYWIN
guest box 60,100-395,355):

  READY bar    = TWO labels: `Use Ability` (left of centre) + `Cancel` (right).
  CHARGING bar = ONE label: `OK`, centred, bar spanning the dialog width.

W6b predicted exactly this ready-state pair from the disassembly alone (block
titles on both children when no collapse has run), so the ready-state capture
UPGRADES W6b's button-count claim from inferred to observed.

STILL OPEN, and the USER can settle it directly: was the charging capture taken
immediately on OPENING the ability screen, or AFTER pressing `Use Ability`?
(The user took it to show the original does NOT expose a Use button while
charging, which suggests open-state, but the capture sequence must be
confirmed, not assumed.)
  * if taken after the press -> W6b stands as written (open shows both faces,
    the press collapses to OK);
  * if taken on OPEN -> the opener DOES collapse: W4/W6b's "opener never
    queries readiness" inference is refuted by the witness (some open path must
    send msg 1 or run the same hide+relabel), and the port law is simply
    "charging => one centred OK face, always".
The port must not guess this; ask before implementing the open-state behaviour.
