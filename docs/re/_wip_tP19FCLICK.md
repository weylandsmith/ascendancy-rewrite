
## F1 tP19f-CLICKTRIGGER — THE FILTER MASK HAS A MESSAGE TRIGGER, AND IT IS
##     MESSAGE ID 0x3e ON THE MAP WINDOW'S HANDLER: `cmp dx,0x3e / jb / jbe
##     0x27824`. THE RACECONTROLS SWITCH IS *NOT* ON THE PATH.
METHOD (new, reusable): a message-case body has exactly one incoming control
transfer, so the TRIGGER is found by walking the single jcc into the resolver,
not by looking for a call. scripts/tP19f_xfer.py linear-decodes the save's
runtime code span (pointer law: code at mem[p0+H+off]) and lists every
jmp/jcc/call whose immediate target equals the address asked for.
MEASURED (44/47/48/60.sav agree; P0=0x1bf450, H=0x88, DS=0x242000):
  - tP19f_xfer.py 0x27824 -> EXACTLY ONE incoming transfer: `0x26b75 jbe 0x27824`.
  - The handler prologue is 0x26b34 (`push esi/edi/ebp; sub esp,0x3c; mov esi,eax`
    — esi = THE WINDOW, `mov [esp+0x38],dx` — dx = THE MESSAGE ID), and its root
    is a binary search on dx: 0x26b4b cmp dx,0x1a / jb 0x27dca / jbe 0x271da /
    cmp dx,0x3b / jb 0x27d2a / jbe 0x27a18 / cmp dx,0x3e / jb 0x27cce /
    **jbe 0x27824** / cmp dx,0x3f / jbe 0x27ad2 / cmp dx,0x42 / je 0x27b87.
    jb+jbe around a single cmp = EQUALITY, so the case is dx == 0x3e EXACTLY
    (0x3b..0x3d land at 0x27d2a, 0x3f..0x41 at 0x27ad2).
  - tP19f_xfer.py 0x26b34 -> ZERO code transfers: the handler is reached through
    a vtable, and the vtable slot is the single DATA u32 equal to P0+0x26b34 =
    0x1e5f84: member 0x247adc (DS+0x5a54, 4-aligned). Neighbour entries are all
    code addresses (0x1e5c68, 0x1f0158, 0x1e72d0, 0x1f0608, 0x1e86ac), i.e. a
    window-class message vtable adjacent to the DS class table at DS+0x5af0.
    (Probe: scripts/tP19f_probe.py xrefdata 0x26b34 — it searches the u32
    P0+target, which is the form a vtable stores; tP19f_xref.py's raw-u32 search
    is the wrong form and finds only 6 unaligned coincidences.)
SO THE D46 CHAIN FOR THE FILTER MASK IS NOW:
  TRIGGER    message 0x3e delivered to the window whose class vtable slot
             DS+0x5a54 = P0+0x26b34. WHO sends 0x3e is the remaining link (F2).
  PREDICATE  0x27828 `mov dl,[esp+0x10]` — the message's PARAMETER WORD is the
             BITMASK, not an index: 0x27832 `test edx,eax` on the current
             [esi+0xd8], then either `and byte[esi+0xd8], ~dl` (bit already set
             -> CLEAR those bits) or `or ah,dl` (-> SET them). A TOGGLE of the
             bits named in the parameter, not a toggle of "the clicked slot".
  RESOLVER   the same 0x27824..0x27846 store.
  REPAINT    0x2784c `mov ebx,[esi+0xa7]; call dword[ebx+0xc]` with edx=0 — the
             class vtable's repaint virtual, on the SAME window.
  RETURN     0xffffffff (0x27859) — the handler claims the message.
NOT THE RACECONTROLS SWITCH: 0x1f1524's eight case targets, read out of the save
(scripts/tP19f_probe.py jumptable 0x1f1524 8; NOTE a linear address v lives at
member v+H, which is what my first probe got wrong):
  [0] 0x32122  [1] 0x3213f  [2] 0x322d8  [3] 0x321ca  [4] 0x321ca (duplicate arm)
  [5] 0x32179  [6] 0x32153  [7] 0x32196
None of them reaches 0x27824 (0x32048, the bit2 EXPANDED toggle, is reached from
case [2]'s 0x322d8 block per tP19e F19). So the strip's own message switch does
NOT toggle the map filter mask; the filter is a message to a DIFFERENT window.

## F2 tP19f — THE MASK-TOGGLE HANDLER IS COSMOSWnd's MESSAGE HANDLER (CLASS
##     VTABLE SLOT +8), AND MESSAGE 0x3e IS DATA (the window record's +0x43 HIGH
##     WORD), NOT A CODE IMMEDIATE. scripts/tP19f_class.py, tP19f_vtbl.py,
##     tP19f_chain.py, tP19f_winmask.py; saves 43/46/52/53/54/60 agree.
CLASS-VTABLE LAYOUT (measured, scripts/tP19f_vtbl.py slots COSMOSWnd): window
records store the class pointer at +0xa7 in GUEST-PHYSICAL form (member = value
+ 0x88 — F21's POINTER-VALUE LAW applies); the class table is a POOL of 6-u32
descriptors (0x18 stride) starting below 0x247a00, so neighbouring classes share
pool addresses — slot INDEX is what dispatch uses. COSMOSWnd (record member
0xfd2398, class 0x247a4c) vtable = [+0x26818, +0x30d08, **+0x26b34**, +0x27e80,
+0x311b8, +0x2925c]: slot +8 = THE MASK HANDLER, the same slot index the generic
sender fn 0x56ca4 dispatches (`call dword ptr [esi+0xa7]; ...; call dword
[esi+8]` at 0x56cd1/0x56cd7 — the sender resolves eax to a child via
[w+0x4226] first). RACECONTROLS (class 0x247c88) slot +8 = 0x320f8 (its own
switch), slot +0xc = 0x32314.
THE HANDLER (0x26b34, esi = window, dx = msg id, [esp+0x10] = sender's ebx):
binary search on dx; the case that reaches the mask toggle is 0x26b6b
`cmp dx,0x3e / jb 0x27cce / jbe 0x27824` -> dx == 0x3e EXACTLY (0x3b-0x3d go to
0x27d2a, 0x3f-0x41 to 0x27ad2). The case body 0x27824 toggles [esi+0xd8] bits
named by the param byte, then repaints via [class+0xc] and returns -1.
WHOSE +0xd8: COSMOSWnd's (member 0xfd2398): +0xd8 byte = 0xff, +0xd9 = 0x0f,
u16 = 0xfff — consistent with F21's 140/140 and with the star-paint leg 0x29976
reading [eax+0xd8] inside fn 0x29788..0x29e97 (the COSMOSWnd paint). The
RACE_1..7 rail windows (class 0x247a1c, slot +8 = 0x2a290 — a DIFFERENT
handler) carry ASCII text at +0xd8 ('RA'/'In'), so they are not mask windows.
0x3e IS TEMPLATE DATA, NOT A CODE IMMEDIATE: zero code sites load 0x3e into
dx/edx anywhere in the 0x14bb0..0x82bb0 code span (scripts/tP19f_imm.py — its
28 hits are all `[esp+0x3e]`-style displacements). The id lives in the windows.txt
window-record field at record+0x43 HIGH WORD: RACECONTROLS +0x43 = 0x003e0000
(high word 0x3e), +0x41 = 0x15 (low word; the msg id the RACECONTROLS cases at
0x3215f/0x32183 send through 0x5669c/0x56730), +0x63 = 9 (the child message the
case at 0x321ca sends via 0x56ca4 at 0x32263). So the sender pattern is
`mov edx,[w+0x43]; sar edx,0x10; ...; call 0x56ca4`.
CLICK CASE READ (0x321ca = RACECONTROLS switch arm [3] and [4], i.e. msg ids 4
and 5 after `dec eax` at 0x3210a): rect-contains test on the pointer, hit-test
fn 0x31e74 -> slot index; fn 0x31f30 sets the CURRENT flag (bit1); fn 0x32048
toggles bit2 (EXPANDED) gated on bit0 (presence) and returns -1 when the bit
became SET; repaint [class+0xc]; THEN 0x32238 `cmp ebx,-1 / jne skip` -> the
child message at 0x32263 (`eax=0x2bc35c(DS+0x7a35c), edx=[esi+0x63]=9,
ecx=slot*7, push 0, push 0, call 0x56ca4`) fires ONLY on the SET edge. NOTE the
sender's edx here is the CHILD message id (9), not 0x3e — 0x3e must be sent by
whoever owns the RACECONTROLS window when the child's +0x43-echo fires, or
directly by the parent; the exact sender of 0x3e is the remaining link (F3).

## F3 tP19f — THE TRIGGER CHAIN IS CLOSED END TO END, AND IT IS A *PARENT*
##     WINDOW THAT SENDS 0x3e TO THE MAP WINDOW, NOT THE STRIP ITSELF. THE
##     STRIP'S CLICK SENDS CHILD MESSAGE 9 INSTEAD. (scripts/tP19f_chain.py,
##     tP19f_xfer.py, tP19f_class.py; saves 43/45/46/52/53/54/57/58/59/60 agree)
1. THE 0x3e SENDER, FOUND BY ITS SHAPE (not by an immediate — there is none):
   scan for `mov edx, [reg+0x43]` + `sar edx,0x10` + a call within 8 insns ->
   EXACTLY TWO SITES, 0x2f32c and 0x2f4f9, both `call 0x56ad4` with
   `eax = 0x2bc35c` (the DS global holding the map window pointer; it reads 0 in
   a saved game because the window list is rebuilt at load) and
   `ecx = [esi+0x4b]`, `ebx = [esi+0x47]`. The message id is the HIGH WORD of
   the sender window's record +0x43 — windows.txt template data.
   CENSUS: exactly ONE window record in every save has +0x43 high word == 0x3e:
   RACECONTROLS (+0x41 low word = 0x15, +0x43 high word = 0x3e, +0x63 = 9).
   So the 0x3e message is RACECONTROLS' and it goes to the map window.
   The sender fn 0x56ad4 resolves the target child through `[eax+0x4226]` then
   dispatches `call [class+8]` with edx = the id (0x56c71 `sar edx,0x10` /
   0x56c74 `call dword [ebp+8]`); fn 0x56ca4 is the sibling form that moves the
   CALLER's ebx into edi then edx (0x56ca8/0x56cda) — same slot +8 dispatch.
2. THE HANDLER IS THE MAP WINDOW'S: COSMOSWnd (record member 0xfd2398, class
   0x247a4c) class-vtable slot +8 == 0x26b34, the handler whose `cmp dx,0x3e /
   jbe 0x27824` case toggles [esi+0xd8]. Slot +0xc == 0x27e80 is its repaint
   (the same virtual the toggle itself calls at 0x27856). Verified by
   tP19f_vtbl.py slots COSMOSWnd: vtable = [+0x26818, +0x30d08, +0x26b34,
   +0x27e80, +0x311b8, +0x2925c]. RACECONTROLS (class 0x247c88) slot +8 =
   0x320f8 (its own message switch), slot +0xc = 0x32314.
3. THE PARAMETER: 0x56ad4 pushes nothing but a ret-4 pad, so the handler's
   `[esp+0x10]` (at `sub esp,0x3c` + 3 pushes + ret addr) is the SENDER's 4th
   push. At 0x2f32c the pushes are 0,0 and the value is edx>>16 = [esi+0x43]>>16
   = 0x3e. MEASURED PARAM = 0x3e = BITS 1..5, and the mask on COSMOSWnd reads
   0xff — so this leg is NOT the per-race filter: it toggles a 5-bit group and
   leaves bits 0,6 untouched. The per-race leg is the OTHER one.
4. THE STRIP'S CLICK LEG (RACECONTROLS msg switch 0x3210a, arm [3]/[4] = msg
   ids 4 and 5 at 0x321ca): hit-test fn 0x31e74 -> slot index in ebx; fn 0x31f30
   sets bit1 CURRENT on the hit slot; fn 0x32048 toggles bit2 EXPANDED (gated on
   bit0 presence, returns -1 on the SET edge, 0 on CLEAR — 0x320a9/0x320c9);
   repaint [class+0xc]; and ONLY on the SET edge (0x32238 `cmp ebx,-1`) it sends
   CHILD MESSAGE 9: 0x32245 `lea eax,[edi*8]; sub eax,edi` (= slot*7, *2 for
   stride 14 -> the slot's record), `movsx ecx,[table + slot*14]` = the slot's
   BIT ID (1<<slot: measured 1,2,4,8,10,20,40 for slots 0..6), then
   `eax=0x2bc35c(map window), edx=[esi+0x63]=9, ecx=1<<slot, push 0, push 0,
   call 0x56ca4`. THAT is the per-race parameter. The child index is the map
   window's OWN child slot 9 (its +0x63), not the strip's.
UNRESOLVED AT THIS POINT (F4): which handler on the map window consumes msg 9
with ecx = 1<<race and writes COSMOSWnd+0xd8. The 0x27824 leg (msg 0x3e, param
0x3e) is a group toggle. The mask WRITER census is the next probe.

## F4 tP19f — THE CHAIN IS CLOSED END TO END: A STRIP CLICK SENDS MESSAGE 0x3e
##     (windows.txt `SENDMESSAGE 62`) TO THE MAP WINDOW WITH PARAM = 1<<SLOT,
##     AND THAT MESSAGE IS THE FILTER TOGGLE. NO GUESS IS LEFT IN THE TRIGGER.
THE PARAMETER REGISTER, DERIVED FROM THE SENDER'S PROLOGUE (fn 0x56ca4):
  0x56ca6 mov esi,eax (target) / 0x56ca8 mov edi,ebx / 0x56caa mov ebx,ecx /
  0x56cac mov ecx,[esp+0xc] (the pushed arg) / 0x56cd7 movsx edx,di /
  0x56cda call dword ptr [esi+8].
  Handler 0x26b34's prologue SPILLS ITS ARGS: 0x26b3a `mov esi,eax`,
  0x26b3c `mov [esp+0x38],dx` (the MESSAGE ID), 0x26b41 `mov [esp+0x10],ebx`,
  0x26b45 `mov [esp+0x2c],ecx`. So the mask toggle's `mov dl,[esp+0x10]` at
  0x27828 reads the CALLER's **ECX**, not the pushed arg. (Stack math: sender
  pushes esi/edi then calls; handler pushes esi/edi/ebp -> the spilled ebx lands
  at esp+0x10. Verified by the spills, not by assumption.)
THE CLICK SEND SITE (RACECONTROLS msg switch 0x3210a arm [3]/[4], body 0x32238):
  0x32238 cmp ebx,-1 / jne 0x3226b         ; only on the bit2 SET edge
  0x3223d cmp dword [esi+0x63],0 / je skip ; the child index this window sends to
  0x32243 push 0
  0x32245 lea eax,[edi*8]; 0x32255 sub eax,edi      ; edi=slot -> eax = slot*7
  0x3224c mov edx,[esi+0xab]                        ; control table base
  0x3225a movsx ecx, word [edx + eax*2]             ; = control[slot].id = 1<<slot
  0x3225e mov eax, 0x2bc35c                         ; the map-window global
  0x56ca4's child-index edx = [esi+0x63] = 9 for RACECONTROLS (measured)
  0x32252/0x32257 ebx = [esi+0x43] >> 16            ; THE MESSAGE ID = 0x3e
THE TEMPLATE NAMED IT ALL ALONG (work/r1/game/windows.txt ln 415-426, read
directly): `TYPE 3 / NAME RACECONTROLS / PARENT COSMOSWnd / ... / SENDMESSAGE 62
/ SENDPARAM1 0 / SENDPARAM2 0`, and 62 = 0x3e == the handler case F1 found. Its
sibling TOGCOLONIES (ln 397, PARENT COSMOSWnd) has SENDMESSAGE 61 = 0x3d, which
is the case just BELOW in the same binary search (0x26b6b `cmp dx,0x3b / jb
0x27d2a / jbe 0x27a18` covers 0x3b..0x3d). So the record fields are: +0x41 low =
a different id (0x15 for RACECONTROLS, used by the 0x3215f/0x32183 cases through
0x5669c/0x56730), +0x43 HIGH = SENDMESSAGE, +0x47 = SENDPARAM1, +0x4b =
SENDPARAM2, +0x63 = the parent-child index it sends through. CENSUS: exactly ONE
record in every save has +0x43 high == 0x3e (RACECONTROLS), across 57/58/59/60.
THE GENERIC SIBLING PATH (for contrast): fn 0x2f30c..0x2f32c is the generic
"child fired -> notify parent" sender — `mov eax,[map]; mov ecx,[w+0x4b];
mov edx,[w+0x43]; mov ebx,[w+0x47]; sar edx,0x10; call 0x56ad4` — and 0x56ad4 is
a QUEUE PUSH (writes msg/id/param into [win+0x422c/0x422e/0x4232] and increments
[win+0x44ac], asserts at DS+0x2eea when the queue is full), drained by the pump
fn 0x56b5c (9 callers, 0x53fa3/0x54976/0x54ac5/0x54b36/0x5531e/0x5548c/0x55f82/
0x56f0f/0x57003 — the main loop) which restores edx/ecx/ebx from the queue slots
(0x56c60/0x56c64/0x56c68) and dispatches `call [class+8]` at 0x56c74. Only two
sites use it with a +0x43-derived id (0x2f32c, 0x2f4f9). For RACECONTROLS
SENDPARAM1 = 0, so the queued generic path would toggle ZERO bits; the per-slot
bit comes from the DIRECT 0x56ca4 send at 0x32266, whose param register is ecx.
D46 CHAIN, COMPLETE (TRIGGER -> PREDICATE -> RESOLVER -> PRESENTATION):
  TRIGGER    click inside a RACEnCONTROL rect (hit-test 0x31e74 over the
             control table, gated by bit0 presence at 0x320a2) -> fn 0x32048
             toggles control bit2 -> on the SET edge sends msg [w+0x43]>>16 =
             0x3e with ecx = 1<<slot to the map window.
  PREDICATE  COSMOSWnd handler 0x26b34 case `dx == 0x3e` (0x26b6b/0x27824).
  RESOLVER   0x27828..0x27846: toggle the bits of [COSMOSWnd+0xd8] named by the
             param byte (set if clear, clear if set — one shot per click).
  PRESENTATION 0x2784c `call [class+0xc]` (0x27e80 = COSMOSWnd repaint), whose
             star leg 0x29976 tests `[eax+0xd8]` against the per-race bit.
  THE STRIP'S FACE IS NOT ON THIS PATH: the strip painter 0x322f4 reads only the
             control record's +0xa flags word (F19), and nothing in the codebase
             clears bit0 after the loader sets it (F19's writer census).

## F5 tP19f — THE PARAMETER IS 1<<SLOT AND THE TOGGLE FIRES ON EVERY CLICK OF AN
##     ENABLED SLOT: F19's "returns -1 only on the SET edge" IS WRONG, AND THE
##     CLICK ALSO SWAPS THE BUTTON'S FACE PAIR (+2/+3 <-> +0/+1) THROUGH CONTROL
##     BIT 2. THE FULL VENDOR LAW, END TO END.
THE PARAMETER REGISTER, FROM THE PROLOGUE STACK MATH (not an assumption):
  sender fn 0x56ca4: 0x56ca6 `mov esi,eax`(target) / 0x56ca8 `mov edi,ebx` /
  0x56caa `mov ebx,ecx` / then 0x56cda `call dword [esi+8]` after two pushes, so
  at the call the stack is [ret][edi_orig][esi_orig].
  handler 0x26b34 prologue: push esi/edi/ebp then `sub esp,0x3c`, so incoming
  ebx lands at esp+0x10 AFTER 0x26b41 `mov dword [esp+0x10], ebx` STORES IT (the
  prologue overwrites the slot; incoming edi lands at esp+0x4c). The message ID
  travels separately: `movsx edx,di` at 0x56cda.
  => the toggle's `mov dl,[esp+0x10]` (0x27828) reads the sender's **EBX**, which
  0x56ca4 loaded from ITS ecx. The click site 0x3225a sets `movsx ecx, word
  [edx + eax*2]` = control[slot].id = **1<<slot** (measured ids 1,2,4,8,10,20,40
  for slots 0..6 in the control table at RACECONTROLS+0xab). So the mask toggle
  parameter is the clicked slot's bit. (My F3 note "param = 0x3e" was wrong: it
  read the stack slot the prologue overwrites. The id 0x3e goes in edx.)
THE SEND GUARD IS NOT AN EDGE — fn 0x32048 returns -1 whenever bit0 is set:
  0x320a2 tests bit0 (PRESENT); clear -> `xor eax,eax; ret` (0, NO send).
  0x320af tests bit2; SET -> 0x320bf `and byte[eax+0xa],0xfb` then `jmp 0x320c9`;
  CLEAR -> 0x320c5 `or byte[eax+0xa],4` and FALLS THROUGH to 0x320c9
  `mov eax,0xffffffff; ret`. BOTH branches reach the same -1. F19's "returns -1
  when the bit became SET and 0 when it became CLEAR" is REFUTED by the fall-
  through at 0x320c5 -> 0x320c9. So the parent message fires on EVERY click of
  an ENABLED slot and NEVER on a greyed slot (bit0 clear = out of the race count).
THE FACE PAIR SWAP, WHICH IS THE PART THE PORT IS MISSING: the same click toggles
  control bit2, and the painter 0x322f4 selects the face as shapeframe + J[flags]
  with J = {0:+4, 1:+0, 3:+1, 5:+2, 7:+3} (F19). Saved games carry flags = 5
  (bit0|bit2) for every enabled slot, so the RESTING face is +2 and hover is +3
  (what tP18 F4 measured live, clicks avoided). After one click flags = 1, so the
  face becomes +0 and hover +1. The grey +4 is reachable ONLY with bit0 clear,
  which nothing but the loader ever does. So the vendor's filter click does two
  things — swaps the button to its +0/+1 pair and toggles the map mask — and
  NEVER greys it.
CORRECTION TO F4's "child index 9": 0x56ca4's edx is the TARGET window's own
  child-slot field [w+0x4226]>>16 (0x56cb0), and the caller's [esi+0x63]=9 is the
  SENDER's child index; the resolution `mov eax,[eax+0x4226]; sar eax,0x10; test
  eax,eax; jl return` at 0x56cb0..0x56cbb reads the field of the window passed in
  eax = 0x2bc35c. That global reads 0 in a saved game (the window list is rebuilt
  at load), so the target identity is established by the TEMPLATE, not the save:
  windows.txt ln417 `PARENT COSMOSWnd` for RACECONTROLS, and COSMOSWnd is the
  window whose class vtable slot +8 is the 0x26b34 handler whose `cmp dx,0x3e`
  case toggles the mask. Both ends name COSMOSWnd, independently.
D46 STATUS: TRIGGER MEASURED. The behaviour is no longer blocked. Full row for
  the flow map (docs/re/flowmap-racecontrols.md):
    input    click inside RACEnCONTROL rect (rects = windows.txt ln429-435,
             hit-test fn 0x31e74 over the control table at win+0xab)
    handler  RACECONTROLS msg switch 0x3210a, arms [3] and [4] (msg ids 4 and 5)
             both at 0x321ca
    predicate fn 0x32048: control[slot].bit0 (enabled = slot < race count, set by
             the windows.txt loader loop 0x58ae6..0x58b3e for k < word[state+0xd88])
    effect A fn 0x32048 toggles control[slot].bit2  -> painter face pair swap
    effect B msg [win+0x43]>>16 (= windows.txt SENDMESSAGE 62 = 0x3e) to the
             parent COSMOSWnd with ebx = 1<<slot -> handler 0x26b34 case
             dx==0x3e -> toggle [COSMOSWnd+0xd8] bit -> repaint via [class+0xc]
             (0x27e80) -> the star leg 0x29976 tests [eax+0xd8] against 1<<race
    NOT on this path: the strip painter 0x322f4 never reads +0xd8 (F21: zero
             reads in its decoded body), so the mask can never grey a button.

## F6 tP19f — THE TWO "UNWITNESSED" JUMPTABLE ARMS ARE NOW MEASURED, AND THEY
##     SAY THE FILTERED BUTTON LOSES ITS WHITE RING INSTEAD OF GOING GREY. THE
##     PORT'S GREY-ON-CLICK IS A DEFECT, NOT A DIVERGENCE TO PRESERVE.
MEASURED with the PORT'S OWN decoder (rewrite/tests/probe_tp19f_faces.cpp, run
against extracted/ascend01/data/1starmap.shp; all seven families, identical
shape per family — family 0 shown, family f's indices are 16+4f / 18+4f /
19+4f):
    +0  17x17 L=0 T=0  289 px  idx16:191 idx19:98   (dark tone, NO ring)
    +1  17x17 L=0 T=0  289 px  idx18:191 idx19:98   (bright tone, NO ring)
    +2  19x19 L=-1 T=-1 361 px idx16:191 idx19:98 idx103:72  (dark + WHITE RING)
    +3  19x19 L=-1 T=-1 361 px idx18:191 idx19:98 idx103:72  (bright + WHITE RING)
    +4  17x17 L=0 T=0  289 px  idx0:191 idx6:98     (grey, family-invariant)
So the family's OUTLINE (the 72 px idx103 ring, which tP18 F5 called a "separate
ring draw whose producer is unmapped" and tP19d F15 closed as the record's own
bbox) is present on exactly the two members the jumptable picks when bit2 is
SET (flags 5, 7) and absent when bit2 is CLEAR (flags 1, 3). Combined with F5:
  flags 0 (bit0 CLEAR = no such race in this game) -> +4 GREY
  flags 1 (enabled, bit2 clear, cold)               -> +0 dark, no ring
  flags 3 (enabled, bit2 clear, hovered)            -> +1 bright, no ring
  flags 5 (enabled, bit2 set,   cold)               -> +2 dark + ring
  flags 7 (enabled, bit2 set,   hovered)            -> +3 bright + ring
THE LAW, IN PLAYER TERMS: the white ring means THIS RACE IS DRAWN ON THE MAP.
A filter click removes the ring (and brightens on hover); it never greys the
button. Grey means the race was not dealt into the game (bit0, loader-set from
the race count, cleared by nothing).
WHY tP18 F4 SAW "FILTERED SLOTS HAVE NO HOVER FACE" AND THAT IS STILL RIGHT:
tP18 measured slots 5-7 of a FOUR-race game (count word 4), i.e. flags 0 -> +4,
and the +4 grey member has no brighter sibling (idx0/idx6 are family-invariant,
so +1 of the nominal family is not what it paints). An ENABLED-then-filtered slot
(flags 1/3) was never live-measured because no capture ever clicked a race button
and the mask reads 0xff in 140/140 saves (F21) — so the +0/+1 hover pair is
MEASURED ART but an INFERRED STATE from the jumptable. Stated as such.
BIT2 AND THE MASK ARE IN LOCKSTEP, SO THE PORT NEEDS ONE BOOLEAN, NOT TWO:
bit2 is toggled ONLY at 0x320bf/0x320c5 inside fn 0x32048 (F19), whose sole
caller is the click arm 0x32224; the mask bit is toggled ONLY at
0x27824..0x27846 (msg 0x3e), sent ONLY from that same arm at 0x32266, and F5
shows fn 0x32048 returns -1 on BOTH edges (both branches fall through to
0x320c9 `mov eax,0xffffffff`), so the send is not edge-gated. Both start set
(saved games: flags 5, mask 0xff). A single `visible` boolean therefore carries
both, PROVIDED grey is keyed on the race count and not on `visible`.
PORT DEFECT AND FIX: ui.cpp:5725 computed `visible = raceVisibleMask & (1<<i)`
and raceSlotFace returned the GREY member for `!visible || i >= raceSlotCount`,
so clicking a race button greyed it — the vendor removes the ring instead. Fix:
grey ONLY for i >= raceCount; for an enabled slot pick +2/+3 when shown and
+0/+1 when filtered; hover is gated on ENABLED (bit0), not on bit2 — fn 0x31f30
sets bit1 "only if bit0 is set" (F19) and says nothing about bit2, so a filtered
slot DOES take its bright face under the pointer.

## F7 tP19f — PORTED AND WITNESSED ON THE PORT: A FILTER CLICK NOW KEEPS THE
##     RACE'S COLOUR AND DROPS ITS WHITE RING; A SECOND CLICK RESTORES IT.
PORT CHANGE (rewrite/src/ui/mapchrome.h + rewrite/src/ui/ui.cpp strip leg):
  raceSlotFace(i, visible, hot, colourByte, raceCount):
    i >= raceCount            -> +4 grey   (the ONLY grey path)
    visible && hot            -> +3   visible && !hot -> +2
    !visible && hot           -> +1   !visible && !hot -> +0
  Paint leg: `hot` is now gated on `i < raceSlotCount` (the vendor's bit0), not
  on `visible`; the data-less degraded fill keeps the FULL owner colour when
  filtered (the vendor's shown/hidden difference is the ring, not a darkening)
  and draws the ring colour game.pal idx103 = (190,255,255) on the rect edge
  when shown, idx0/idx6 grey only beyond the race count.
WITNESS scripts/tP19f_CLICKpwitness.py (Xvfb + rewrite/build/ascendancy on a
SCRATCH copy of work/r1/evidence/tp10shipcmd_repro_03.sav; click slot, shoot,
click again, shoot; dominant inner colour measured rather than assumed, since
the family is 20+5*colour-byte and the byte is a per-game permutation):
  slot 1  before   (0,85,40) x191  ring 72  grey 0
          click 1  (0,85,40) x191  ring  0  grey 0     <- colour KEPT, ring gone
          hover    (0,142,69) x191 ring  0  grey 0     <- bright sibling, +1 arm
          click 2  (0,85,40) x191  ring 72  grey 0     <- ring restored
  slot 2  before   (166,101,4) x191 ring 72 grey 0
          click 1  (166,101,4) x191 ring  0 grey 0
          hover    (227,190,65) x191 ring 0 grey 0
          click 2  (166,101,4) x191 ring 72 grey 0
  app log: "ui race filter slot 1 mask 0xfe" then "0xff"; slot 2 "0xfd" then
  "0xff" — the mask toggle and the ring toggle are the SAME event, as F5 predicts
  (one boolean drives both, because fn 0x32048's bit2 toggle and the 0x3e send
  are in the same click arm).
  (0,85,40)/(0,142,69) are game.pal idx16/idx18 — the SAME dark/hot pair tP18 F5
  measured live on the VENDOR for family 0, and (166,101,4)/(227,190,65) are
  idx32/idx34, family 4's pair. So the port now paints the vendor's own members
  for all four states, and grey never appears on a click.
TESTS: suite 1203/0 (rewrite/build run_tests). Mutation A (revert raceSlotFace to
`!visible -> +4`) = 29 failures; mutation B (gate `hot` on `visible` instead of
the count) = 2 failures. Both killed. Pins: test_racehothover_tp18racectrl P0
(rewritten for the four-state picker), NEW P0b
race_slot_grey_is_the_count_arm_not_the_filter_tp19f, P3 structural pin now
requires `i < raceSlotCount && inRect` and FORBIDS `visible && inRect`, and
test_raceslotface_tp19d P1's filtered arm now expects the plain pair inside the
count.
