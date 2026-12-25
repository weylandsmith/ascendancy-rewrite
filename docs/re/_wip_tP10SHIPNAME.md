# tP10-SHIPBUILDER WIP — the vendor's ship-NAME popup (TRIGGER found)

Task: STATE.md NEXT tP10-SHIPBUILDER — "ship designer must present the ship-name
popup on exit with components placed". Evidence-role law D46 applies.

## Instrument
scripts/tP10SHIPNAME_gettersites.py (all 147 call sites of the string getter
0x21a20 with the preceding eax index load), scripts/tP10SHIPNAME_xref.py,
scripts/tP10SHIPNAME_xrefs2.py, scripts/tP10SHIPNAME_plumb.py.
Raw disasm banks: work/tP10SHIPNAME_getters.txt, work/tP10SHIPNAME_fn.txt
(0x3c900..0x3cb20), work/tP10SHIPNAME_plhandler_a.txt (0x3ae00..0x3b060),
work/tP10SHIPNAME_plhandler_b.txt (0x3b8c0..0x3b930),
work/tP10SHIPNAME_desshandler.txt (0x4dd50..0x4de60).
Static trust boundary: rel32 call edges + CODE immediates from
work/ascend_restored.bin (tNOTATION-1 governs DATA immediates only).

## F1 — THE STRING IDS ARE REAL AND HAVE EXACTLY ONE CALL SITE EACH
extracted/ascend00/static.txt (planwin.cpp region): #31 "Name Your Colony"
(line 126), #34 "Name Your Ship" (line 135), #35 "Rename Your Ship?" (line 138).
The strings are NOT plaintext in the payload (grep of ascend.exe /
ascend_payload.bin / ascend_restored.bin = 0 hits) — the pool is packed; the
getter 0x21a20 reads the RUNTIME pointer table (docs/re/_wip_tSYS2DETAIL2_F5.md,
docs/re/aicode.md 643). So the string ids, not the bytes, are the handle.
Getter census (147 sites, scripts/tP10SHIPNAME_gettersites.py):
  id 31 "Name Your Colony"  -> call 0x3b07d  (ONE site)
  id 34 "Name Your Ship"    -> call 0x3c9a6  (ONE site)
  id 35 "Rename Your Ship?" -> call 0x3ca11  (ONE site)
Both ship sites sit in ONE function, 0x3c978..0x3ca7c.

## F2 — 0x3c978 IS THE NAME-DIALOG STAGER, NOT A PAINTER  [TRIGGER+RESOLVER]
Verbatim (work/tP10SHIPNAME_fn.txt lines 38-105):
  3c978  push ebx..ebp; edi = eax            ; arg1 = the PLANETALLOC window
  3c980  edx = 0x1f4b ; eax = 0x7a35c ; ebx = 0 ; call 0x56d1c
         ; find-window-by-name. 0x1f4b + pool base 0x82bb0 = 0x84afb =
         ; "SHIPDESSCREEN" (one of the 4 payload hits) -> esi = SHIPDESSCREEN
  3c991  esi = eax                            ; the designer window
  3c993  eax = [esi+0xab]                     ; the BOUND DESIGN RECORD (tPLN2-5
         ;     0x4da1c binds it; the SHIPDESSCREEN handler reads [ebp+0xab]
         ;     throughout, 0x4dec5..0x4ece0)
  3c999  eax += 0x34                          ; design record +0x34 = THE NAME
         ;     BUFFER (ships.md S72/tSYSSCR-9L: name = rec+0x34)
  3c99c  [0x74520] = eax                      ; GLOBAL: dialog buffer
  3c9a1  eax = 0x22 ; call 0x21a20            ; "Name Your Ship"
  3c9b1  [0x74524] = eax                      ; GLOBAL: dialog title
  3c9b6  test edx,edx / jne 0x3ca03
  BRANCH A (no bound design, [desswin+0xab]==0):
    3c9ba  ebp = [esi+0xc9]
    3c9c0  [0x74520] = 0                      ; SUPPRESSES the dialog
    3c9c6  test ebp,ebp / jne 0x3ca6d         ; (rename-candidate gate, F4)
    3c9ce  ecx=1, eax=[0x43508](planet), dx=[edi+0xb0](ship-arm cell), ebx=0xff
           call 0x396cc                       ; get ship record for the cell
    3c9e9  call 0x49d2c                       ; SHIP STATUS window (tPLN2-5 T7)
    3c9ee  eax=planet, edx=0, dx=[edi+0xb0], ebx=0xff, ecx=1 -> call 0x38840
           ; the ORDER fn with item 0xff = NO ITEM = cancel the armed order
  BRANCH B ([desswin+0xab]!=0 AND [desswin+0xc9]==-1):
    3ca0c  eax=0x23 -> title becomes "Rename Your Ship?" (buffer unchanged =
           design+0x34, so the dialog EDITS THE EXISTING NAME)
    3ca29  ebx=[[0x43508]+0x10]; and byte[ebx+cell*4+2], 0xfe   ; clear bit0 of
           ; the system ship-slot byte
    3ca31  ecx=3, ebx=0x17 (Ship), edx=cell -> call 0x38840
    3ca49  eax=esi; call 0x4eda0 -> [planet+0x77]=eax ; design[+0x58]=2 ;
           design[+0x59]=eax
  BRANCH C ([desswin+0xab]!=0 AND [desswin+0xc9]!=-1): 3ca0a jne 0x3ca6d —
    falls straight out, leaving buffer=design+0x34 and title="Name Your Ship".
  3ca6d  [edi+0xb0] = 0xffff                  ; the ship-arm cell is consumed
Exit 0x3ca7c. SOLE CALLER: 0x3ab65 (scripts/tP10SHIPNAME_xref.py — one rel32
edge, zero raw immediates), inside the PLANETALLOC msg-1 handler.

## F3 — THE TRIGGER: PLANETALLOC msg-1 TAIL, GATED ON THE SHIP-ARM CELL
work/tP10SHIPNAME_plhandler_a.txt (0x3aaea = msg 1 per tPLN2-5 T6):
  3ab21  [w+0x35]=-1 ; [w+0x39]=-1 ; byte[w+0xab]=0xff ; [w+0xac]=[w+0xae]
  3ab55  ax = WORD [w+0xb0]                   ; THE SHIP-ARM CELL (tPLN2-5 T9)
  3ab5c  cmp eax,0xffff / jge 0x3ab6a         ; not armed -> skip the stager
  3ab63  eax = w ; call 0x3c978               ; F2 STAGER
  3ab6a  [w+0xa7] vtable +0xc call (w, 0)     ; window-manager close/hide
  3ab7b  edx = [0x74520] ; test edx,edx ; je 0x3aba8      ; suppressed?
  3ab89  ecx = 0x14 (20 = max name length) ; eax = 0x7a35c (WM root)
         ebx = [0x74520] (buffer = design+0x34) ; edx = [0x74524] (title)
         call 0x55748                          ; THE NAME DIALOG OPENER
  3aba0  [0x74520] = 0
0x55748 has EXACTLY TWO callers in the whole code range
(scripts/tP10SHIPNAME_plumb.py): 0x3ab9b (this ship leg) and 0x3b08c (the
COLONY naming leg — buffer = planet+0x24, title getter 31 "Name Your Colony",
same ecx=0x14). So 0x55748 is the one generic text-entry dialog and the ship
name dialog is its second and only other user. Colony-side context
work/tP10SHIPNAME_plhandler_a.txt 0x3b021..0x3b08c confirms the idiom.
CHAIN (D46): TRIGGER = PLANETALLOC window msg 1 (window-manager SHOW) reaching
the tail with WORD[w+0xb0] != 0xffff, i.e. the ship-arm cell the row-pick tail
0x3b4b8 wrote (tPLN2-5 T9) and which 0x3c978 consumes at 0x3ca6d;
PREDICATE = [SHIPDESSCREEN+0xab] != 0 (a design IS bound — branch A cancels the
order and shows ship status instead, NO dialog);
RESOLVER = 0x55748(0x7a35c, title, buffer=design+0x34, maxlen 20).

## F4 (CLOSED) — [SHIPDESSCREEN+0xc9] IS THE RENAME FLAG
Readers/writers, full census (scripts/tP10SHIPNAME_c9scan.py — 8 sites total in
the whole code range): writers 0x4d926 (store 0), 0x4da38 (store = the ebx arg
of the binder 0x4da1c); readers 0x3c9ba + 0x3ca03 (the stager, below), 0x4e64a /
0x4eb89 / 0x4eda6 (design-screen internals; 0x4eda0 returns
`[+0xc9]==-1 ? 30 + (cost(design) - cost(win+0xcd)) : 10000`).
The two UI-reachable binder call sites both pass ebx = 0 — the msg-52 opener
0x3b8a3 (`mov ebx,esi` after `xor esi,esi` at 0x3b85e) and the fleet-row msg-5
leg 0x51f75 (`xor ebx,ebx`) — so on the planet->design route [+0xc9] == 0.
The third binder caller 0x4d99c (design-screen-internal) is NOT traced: the
-1 "Rename Your Ship?" leg is a NAMED SEAM, not ported.

## F5 (CLOSED) — THE DIALOG: fn 0x55748 = a modal text field + OK, bound IN PLACE
Exactly two callers (scripts/tP10SHIPNAME_plumb.py): 0x3ab9b (SHIP leg) and
0x3b08c (COLONY leg, title getter(31) "Name Your Colony", buffer = planet+0x24).
One generic dialog serves both namings. work/tP10SHIPNAME_dialog.txt:
  args eax = root 0x7a35c, edx = title string, ebx = BUFFER, ecx = MAXLEN
  (0x14 = 20 in BOTH callers).
  widget 1: 0x78b4c(class 0xab, 2 elems) + 0x30c08; the title goes through
    0x2f824/0x776f0 (measured text extent -> the field sits below the title);
    word[+0x5d] = 5 (INPUT field); word[+0x45] = 0xc9 (its send-message id);
    rect x = (640-155)/2 .. +155, y derived from the title height.
  widget 2: 0x78b4c(class 0xab, 2); label = getter(30) = "OK" copied into
    widget+0x20 by the byte loop 0x55845..0x55863; word[+0x5d] = 2 (BUTTON);
    word[+0x45] = 0. THERE IS NO CANCEL BUTTON.
  0x33c34(widget, buffer, maxlen): [w+0xab] = the CALLER'S buffer (so the field
    EDITS design+0x34 IN PLACE — there is no commit step), [w+0xaf] = maxlen,
    then `repne scasb` = strlen -> the field PREFILLS with the current name.
  MODAL: 0x541a8 (loop enter) -> 0x5526c (the runner the event popup also uses;
    its Escape return is CLOSED in _wip_tEVQESCAPE.md EP-6 as returning
    [core+0x48a2] = 0 = the OK value) -> 0x54250 (loop exit), then 0x574a4(root,
    widget) x3 tears the three widgets down.
  NAMED SEAM: the per-keystroke clamp lives in the generic class-0xab input
    widget and is NOT read here; the maxlen ARGUMENT (20) is cited, the
    keystroke filter is not.

## F6 (CLOSED) — THE TRIGGER IS THE PLANET WINDOW'S OPEN MESSAGE, REACHED ON
## EXITING THE DESIGN SCREEN. The assignment's phrasing ("the exit/done button
## msg id") is REFUTED: R-SHIPBUILD-R3 already proved the design screen has NO
## button row, and the popup's only call site is a window-OPEN handler.
0x3c978 has EXACTLY ONE caller: 0x3ab65, inside the PLANETALLOC msg-1 (window
OPEN) handler 0x3aaea (tPLN2-5 T6 maps msg 1 -> 0x3aaea). The tail
(work/tP10SHIPNAME_plhandler_a.txt):
  3ab21 [w+0x35]=-1; [w+0x39]=-1; byte[w+0xab]=0xff; [w+0xac]=[w+0xae]
  3ab55 ax = WORD[w+0xb0]              ; THE SHIP-ARM CELL (tPLN2-5 T9)
  3ab5c cmp eax,0xffff / jge 0x3ab6a   ; not armed -> no dialog, ever
  3ab63 call 0x3c978                   ; stage the name dialog (F2)
  3ab6a [vtable+0xc](w,0)              ; HIDE the planet window
  3ab7b edx=[0x74520]; test; je 0x3aba8 ; suppressed?
  3ab89 ecx=0x14, eax=root, ebx=buffer, edx=title -> call 0x55748  (MODAL)
  3aba0 [0x74520] = 0                  ; ONE-SHOT: staging global cleared
WHY THAT IS "ON EXIT": the row pick arms w+0xb0 and sends msg 0x34 to
PLANETALLOC ITSELF (the only two senders of msg 0x34 in the payload are 0x3b38b
and 0x3b4e9, both with p2 = 0), whose handler 0x3b80d opens SHIPDESSCREEN bound
to the cell's ship (tPLN2-5 T8). The design screen's msg-2 (HIDE) arm 0x4e019
copies the design record into the staging global 0x784d4 on close
(0x4e031..0x4e11x: design+0x00..+0x30, then 7 dwords from design+0x34 = the NAME
region, then +0x52..+0x5d). Returning to the planet screen RE-OPENS PLANETALLOC
-> msg 1 -> the tail above fires with w+0xb0 still armed. The user's memory is
exact: the name popup comes when the design screen is left, and it is ONE-SHOT
(0x3ca6d clears w+0xb0, 0x3aba0 clears the staging global).

## F7 (CLOSED) — THE THREE BRANCHES OF THE STAGER 0x3c978
  A [+0xab] == 0 (no design bound): [0x74520] = 0 -> NO DIALOG, and when
    [+0xc9] == 0 it ALSO CANCELS the armed order: 0x396cc(planet, cell, 0xff) ->
    0x49d2c SHIP STATUS window, then 0x38840(cmd 2, item 0xff = NO ITEM, cell)
    (0x3c9ce..0x3c9fc).
  B [+0xab] != 0 and [+0xc9] == -1: title = getter(35) "Rename Your Ship?",
    buffer stays design+0x34 (EDITS THE EXISTING NAME), plus re-commit
    bookkeeping: clears bit0 of the system ship-slot byte (0x3ca2c), re-issues
    0x38840(cmd 2, item 0x17 Ship, cell) at 0x3ca44, stores 0x4eda0(design) ->
    planet+0x77 and design[+0x58]=2, design[+0x59]=cost.
  C [+0xab] != 0 and [+0xc9] != -1: title = getter(34) "Name Your Ship", buffer
    = design+0x34, NO re-commit.  <- THE ROUTE THIS TASK PORTS (F4: both
    UI-reachable binders pass ebx = 0).

## PORT LAW (D46 chain complete — this licenses the port)
TRIGGER   PLANETALLOC window msg 1 (the planet screen re-opening after the
          design screen is left) with the ship-arm cell WORD[w+0xb0] != 0xffff.
PREDICATE SHIPDESSCREEN[+0xab] != 0 (a design is bound). No design -> NO dialog
          AND the armed ship order is CANCELLED (0x3c9c0..0x3c9fc).
RESOLVER  0x55748 modal: title getter(34) "Name Your Ship" (getter(35) on the
          rename leg), text field bound IN PLACE to design+0x34, PREFILLED,
          MAXLEN 20 (ecx = 0x14 at both callers), ONE "OK" button (getter 30),
          no cancel button, one-shot (w+0xb0 and the staging global cleared).
THE PORT HAS NO TEXT INPUT AT ALL: grep SDL_TEXTINPUT over rewrite/src = ZERO
hits, so this is the port's first text-entry affordance. The colony name popup
(getter 31, buffer planet+0x24, SAME dialog fn 0x55748, same 20-char limit) is
the second user of the same widget — build the widget once.

## NOT MEASURED (do not fill these with the resolver's own semantics)
N1 the class-0xab input widget's keystroke filter / maxlen enforcement internals.
N2 the rename leg's binder 0x4d99c (when the design screen re-binds with -1) —
   the "Rename Your Ship?" title is therefore NOT ported, only named.
N3 the dialog's exact rect chrome (x = (640-155)/2 is read from 0x557c2..0x557f8
   with the title-height term from 0x2f824, unread).

## PORT LANDED (2026-12-24) — what shipped
- ui/shipdesign.h: the law block (D46 chain cited above) + the measured
  geometry helpers: kShipNameMaxLen=0x14, kShipNameBandW=0x9b (0x55777),
  shipNameBandH = 4*w("A")+5 (0x55772/0x5577c), field x (640-155)/2..+155
  (0x557c2..0x557d9), y centred on 480 (0x557d1..0x557e7), OK button
  field.x1-okw-10..field.x1-3 / field.y1-w-5..field.y1-2 (0x55886..0x558ac),
  predicate shipNameDialogOpens(armed, bound) = 0x3ab5c && 0x3c9b6, and the
  LABELLED port default keystroke filter (seam N1).
- game/campaign.h: PlanetState.pendingDesignNamed/pendingDesignName (the
  queue-pair copy of [rec+0x34]); setPendingDesignName refuses without a ship
  queue (0x3c9b6 predicate); setPendingHullClass CLEARS a typed name
  (redesign 0x49838 re-copy is UNCONDITIONAL, ships.md S18 4141/4141);
  orderProject resets both (0x49534 re-stamp); completion hand-off
  campaign.cpp:~2031 MOVES the typed name onto the born ship (S16 closed).
- game/camsave v3->v4: the two fields join writePlanet/readPlanet/equality.
- ui/ui.cpp: the TRIGGER arm openShipDesign(why, armNameDialog) — planet
  routes arm (the vendor's w+0xb0 writers 0x3b36f/0x3b4c9 feed msg-0x34
  senders 0x3b38b/0x3b4e9), the fleet-row msg-5 route 0x51f5d does NOT; the
  design-screen exit leg captures the binding and consumes the arm (0x3ca6d);
  the stager fires on the next planet-screen frame (PLANETALLOC msg-1 reopen);
  the modal input leg (SDL_TEXTINPUT/Backspace/Return/Escape/OK-click — the
  port's FIRST text input; SDL_StartTextInput/StopTextInput) commits through
  the campaign setters; Escape COMMITS (tEVQESCAPE EP-6: runner 0x5526c
  returns [core+0x48a2]=0 = the OK value — there is NO cancel button, 0x5586a
  builds ONE); the time pump suspends while up (nested pump 0x541a8/0x5526c);
  the paint leg draws title/field/OK at the measured rects; designNameView
  shows the typed name once named.
- tests/test_shipname_tp10shipname.cpp: 7 pins (geometry arithmetic, predicate
  truth table, keystroke cap, hull-clears-name, completion hand-off carries
  the name, save round-trip v4, wiring source-scan incl. fleet-route no-arm).
  Suite 1131/1131.
- NOT ported (named seams stand): N1 widget-internal keystroke filter (port
  default labelled printable ASCII cap 20); N2 the rename-title leg
  ([SHIPDESSCREEN+0xc9]==-1, binder 0x4d99c untraced) — the port always shows
  "Name Your Ship"; N3 the dialog's exact widget chrome (class 0xab paint
  unread; port paints the measured rects with the generic popup navy).
