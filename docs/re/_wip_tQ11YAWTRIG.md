# tQ11-YAWTRIG-STATIC — who turns a mouse press into SENDMESSAGE 50/51
# (BATROTLEFT/BATROTRIGHT yaw arm). Static pass over work/r331_disasm.txt.
# Status: CLOSED STATICALLY (F1-F8). The one open residue (F8) is a
# measurement question, not a static one, and the rig recipe is stated.

## F1 (STATIC, this iteration) — THE FULL CHAIN AS READ, WITH ROLES.
All addresses are payload file offsets in work/r331_disasm.txt (code span,
notation-safe per tNOTATION-1; no data immediates read from the image).

TRIGGER (input edge, VERIFIED earlier by tMSG45GESTURE, re-confirmed here):
- fn_0x2a744 (INT33 recorder, caller 0x2a81f..0x2a82a gated [ds:0x484cc]!=0):
  mouse X/Y -> [ds:0x484ec]/[ds:0x484f0] (changed at 0x2a786/0x2a78f, also set
  directly by the event packet path 0x2a87b/0x2a881); LEFT button state ->
  [ds:0x484d0] with CHANGED flag [ds:0x484dc] = -1 on edge (0x2a7a8..0x2a7c4:
  state equal -> CHANGED=0, changed -> -1). RIGHT -> [ds:0x484d4]/[ds:0x484e0].
- Pump fn_0x54650 (main loop): 0x54981 `mov ebx,[ds:0x484dc]; cmp ebx,-1;
  jne 0x54aca` — the msg-4 road requires the LEFT-CHANGED flag == -1.
  0x54aa9 posts msg 0xc (left+shift latch), 0x54ab2 posts msg 4, both via
  fn_0x56b5c with ebx/ecx = [ds:0x484ec]/[ds:0x484f0] (VERIFIED tMSG45GESTURE).

DISPATCH (PREDICATE chain, NEW this iteration — the 0x56b5c walk law,
RE-READ from bytes; this CORRECTS the t339 reading, see F3):
- fn_0x56b5c (broadcast pump, group walk over core+0x3068 group table,
  32 slots, group index [core+0x4226]>>16): per-candidate gate 0x56c1a:
    edx = [w+0x35]
    if edx != 0 -> 0x56c34:
        [w+0x63] == 0 (parentless) -> DELIVER (edx=-1 path 0x56c42)
        child ([w+0x63] != 0): msg <= 2 -> SKIP (0x56c40 jle 0x56c49);
                               msg > 2  -> DELIVER (falls to 0x56c42 edx=-1)
    if edx == 0: msg == 1 or msg == 0xe -> 0x56c34 (same child rule; msg 14
        > 2 so a child still delivers); ALL OTHER MSG -> 0x56c49 edx=0 -> SKIP.
  => MSG 4 REACHES ANY WINDOW (PARENT OR CHILD) ONLY IF [w+0x35] != 0.
  Delivery = `call [w+0xa7]+8` (0x56c74) with edx=msg, ebx=msg, ecx=param.
- [w+0x35] WRITERS (generic widget vtable arms, fn_0x30d37/0x30dbb set
  [w+0x35]=-1 AND [w+0x39]=-1 = ACTIVATE; fn_0x30d63 msg-2 arm clears both =
  DEACTIVATE; fn_0x30dd2 clears [w+0x35]). The set-arm is reached via the
  vtable SLOT-3 entry (callers of [w+0xc]: 0x30d4d super-call, 0x30dff,
  0x30f90, and 0x33708 = the generic msg-13 arm `cmp dx,0xd` -> `call
  [eax+0xa7]+0xc` with edx=0). MSG 13 = ACTIVATE, MSG 2 = DEACTIVATE for the
  [w+0x35] gate. POSTER OF 13: (search in progress, F2).

RESOLVER chain (already cited by NEBULA-4, unchanged):
- msg 50/51 arm of the BatModeWnd handler 0x1aef8 (dispatch 0x1b843/0x1b84d:
  dx==0x32/0x33 -> 0x1b3ab): 0x1b3cc toggles win+0x4f2f bit0 (50) / bit1
  (51 at 0x1b417); pump msg 0x3a arm 0x1b513 rotates 0x1ca00 per pass while
  bit0^bit1 set. UNCHANGED from _wip_tQ11NEBULA4.md.
- The generic widget msg-4 arm fn_0x30e0e (widget rect test [w+8..0x14] vs
  pump coords 0x30e0e..0x30e2c; pass -> 0x30e7a: [w+0x63]==0 -> RING-A post
  fn_0x56ad4(code=[w+0x45]) : 0x30ecb fn_0x56ca4 TARGETED post of
  [w+0x45] (SENDMESSAGE word = 50 for BATROTLEFT per windows.txt) +
  [w+0x47] param to the PARENT SLOT [w+0x63]). fn_0x56ca4 (0x56cc4..0x56cd7)
  resolves the slot -> window and calls its handler directly.

## F2 (STATIC) — THE MSG-4 BROADCAST AND THE ACTIVATION GATE.
- fn_0x56b5c is called from 9 sites; the MOUSE ones are 0x54ac5 (msg 4
  left-held; 0xc left+shift) and 0x54b36 (msg 5 right-press-edge), plus
  0x54976 msg 3 (key fall-through). Group index = [core+0x4226]>>16
  (fn_0x56b5c 0x56b70); the group table is core+0x3068 (word per slot).
- fn_0x56ca4 (TARGETED post, used by the widget msg-4 arm 0x30ecb and by all
  game-side posts) does NOT go through the 0x56c1a gate: it resolves slot ->
  window (0x56cc4..0x56cd1) and calls the handler vtable slot 8 DIRECTLY
  (0x56cd7). So a child's SENDMESSAGE reaching its PARENT never re-passes the
  child gate.
- MSG 13 posters (whole-image immediate census, 7 sites): 0x2164c, 0x25659,
  0x38d7a, 0x3a484, 0x3c33a, 0x53f99 (fn_0x53f50 boot path: after
  0x20728/0x207ac/0x20b44 init, `fn_0x56b5c(core, edx=13, ebx=0, ecx=0,
  push 0)`), 0x55f77. msg 14 posters: 0x21660, 0x2a1cd, 0x2c5e6, 0x31d33,
  0x36b91, 0x38db5, 0x3ffe4, 0x55481 (fn near 0x552d6: after fn_0x57284
  group-member copies, `fn_0x56b5c(core, edx=0xf, ebx=0, ecx=0, push -1)`).
- The generic widget vtable slot-3 entry fn_0x33708 (msg 13 -> `call
  [w+0xa7]+0xc` edx=0 -> fn_0x30d37) sets [w+0x35]=-1 AND [w+0x39]=-1 =
  ACTIVATE; msg 2 arm fn_0x30dbb clears [w+0x35]=0. fn_0x56b5c 0x56c21 treats
  [w+0x35]==0 as DEAD (msg 1/0xe exempt; msg>2 children exempt via 0x56c40).
- OPEN RESIDUE: which of the msg-13/14 broadcasts reaches a CHILD widget
  (BatModeWnd's own handler 0x1aef8 does not forward 13/14 to children, and
  fn_0x56b5c skips msg<=2 children at 0x56c40). Candidates: fn_0x55f77 and
  the fn_0x57194/0x57284 group-copy path at 0x5534a.

## F4 (STATIC) — THE MSG-50 POSTER, GENERAL FORM (the task's headline).
The poster of SENDMESSAGE 50 for BATROTLEFT is the GENERIC WIDGET msg-4 arm
fn_0x30e0e (inside fn_0x336b4, the generic widget handler every generic-child
class installs at vtable slot 8 — ctor 0x3371c sets [w+0xa7]=0x5c40):
  fn_0x336b4 dx==4 -> 0x30e0e: rect-test [w+8..0x14] against the pump's
  ebx/ecx (= [ds:0x484ec]/[ds:0x484f0] the INT33 cursor words) -> pass ->
  0x30e7a: if [w+0x63]==0 (parentless) RING-A post fn_0x56ad4([w+0x45]);
  else 0x30ecb fn_0x56ca4(core, msg=[w+0x45]=50, param=[w+0x47]=999, push
  edi=y) TARGETED to the parent slot.
The whole-image literal census for msg 50/51 posters is FOUR sites total
(0x21422, 0x3afbc, 0x3b5af = game-window-internal posts, 0x3afc3/0x3b5be
direct vslot-8 calls) — NONE of them is the mouse; the mouse road is the
generic arm above. So the TRIGGER CHAIN is:
  INT33 fn_0x2a744 (TRIGGER) -> pump fn_0x54650 0x54981 gate [ds:0x484dc]==-1
  (PREDICATE: left-CHANGED edge) -> fn_0x56b5c msg 4 broadcast (PREDICATE:
  [w+0+0x35]!=0 at 0x56c1a) -> fn_0x336b4 msg-4 arm rect test (PREDICATE:
  cursor inside the button rect) -> 0x30ecb fn_0x56ca4 posts msg 50 to slot
  61 -> BatModeWnd handler 0x1b3cc (RESOLVER: toggles win+0x4f2f bit0).
The msg-4 EDGE (changed-flag) is the reason a HELD button keeps re-posting:
fn_0x2a7c4 sets CHANGED=0 whenever the state word is unchanged, so msg 4
fires ONLY on the press edge — one msg 50 per press. The arm at 0x1b3cc
TOGGLES bit0, so press arms and the NEXT press disarms: the vendor rotate is
a TOGGLE per click, not a hold-to-spin. THE HOLD BYTE NAME IS A MISNOMER.

## F3 (STATIC, MEASURED FROM BYTES) — t339'S "CHILD SKIP" READING IS INVERTED.
docs/re/ships.md S58(3a) states the 0x56c34 law as "[w+0x63]!=0 && msg>2 ->
child SKIPPED (msg bubbles to parentless windows)". The bytes say the
OPPOSITE for msg>2: 0x56c3a `movsx edx,bx; cmp edx,2; jle 0x56c49` — msg<=2
jumps to the SKIP path (edx=0 -> 0x56c7b), msg>2 FALLS THROUGH to 0x56c42
`mov edx,-1` -> DELIVER. The real universal gate is [w+0x35] != 0 at 0x56c1a.
t339's BatControlWnd conclusion also leaned on "(b) the parent BatControlWnd
rect is 0,0-0,0 so fn 0x336b4's rect-test fails every real click" — but the
0x30e0e rect test runs on the CHILD's OWN rect ([esi+8..0x14], esi=widget),
not the parent's. t339's live-rig zero-witness observations stand as
measurements; the STATIC justification needs the corrected law. (t339 also
cited "(c) children have class slot 2 = fn 0x336b4" — consistent with this
note: children DO run fn_0x336b4; the open question is only whether msg 4
ARRIVES at them, which is exactly the [w+0x35] gate.)

## F5 (RUNTIME MEASUREMENT, save 49.sav, H=0x88, P0=0x1bf450) — THE LIVE
BATROTLEFT RECORD. Scripts: scripts/tQ11YAWTRIG_vtbl.py (vtable reader).
- Record found by scanning save Memory for the windows.txt rect
  (479,403)-(493,433): EXACTLY ONE hit at linear 0xfe5b80 (heap).
  [rec+0x45]=50 (SENDMESSAGE — matches windows.txt BATROTLEFT),
  [rec+0x63]=0x3f (parent SLOT 63), [rec+0xa7]=0x247cb8 (vtable),
  [rec+0x35]=0x0 — INACTIVE.
- The save 49.sav is a SYSTEMS-screen sitting (watch.log `46/47.sav t=1086
  SYSTEMS`), so the bat-mode screen group is NOT the active group and its
  buttons are NOT activated. This is the direct runtime explanation of the
  tQ11-NEBULA-4 rig failure F7: fn_0x56b5c gate 0x56c1a [w+0x35]==0 -> msg 4
  SKIPPED (0x56c49) — the synthetic clicks hit a DEAD widget, not a
  mis-located one. A click can only arm the yaw when the record's [w+0x35]
  is nonzero, i.e. only while the bat-mode group is the ACTIVE group.
- vtable at 0x247cb8 (runtime linear; read from save bytes, notation-safe):
  slot0=P0+0x30ad8 slot1=P0+0x30d08 slot2=P0+0x336b4 slot3=P0+0x30fb4
  slot4=P0+0x311b8 slot5=P0+0x316f0. Slot2 == fn_0x336b4 CONFIRMS the
  generic-widget msg-4 arm is this button's live handler. (The ctor-immediate
  0x5c40 at 0x33724/0x3375c is a CLASS INDEX, not a raw vptr: live objects of
  this class carry [w+0xa7]=0x247cb8 (class table at DS+0x5c14), and the
  words at DS+0x5c40 are data pointers, NOT code — a static read of
  "[w+0xa7]=0x5c40 means vtable-at-file-offset-0x5c40" is WRONG; the
  loader relocates class records into the DS pool. Measured, 49.sav.)

## F6 (STATIC) — THE GENERIC MSG-DISPATCH TABLE (fn_0x336b4, slot 2 = msg
handler of every generic widget). Dispatch tree from bytes:
  dx<7 -> 0x30f55: dx==2 -> 0x30d63 (DEACTIVATE: clears [w+0x39],[w+0x35],
    calls fn_0x314e8); dx==3 -> 0x30fa9 RET (no-op); dx in {4,5} -> 0x30e0e
    (THE MOUSE ARM, F4); dx==1 -> 0x30d37 (ACTIVATE-2: sets [w+0x39]=-1,
    [w+0x35]=-1, super-calls slot3 edx=0, fn_0x314e8); else RET.
  7<=dx<=8 -> 0x30de2; 9<=dx<=0xd -> 0x30f46: dx==0xc -> 0x30edc, else RET;
  dx==0xe -> 0x30dbb (sets [w+0x35]=-1,[w+0x39]=-1, RET — the msg-14
  ACTIVATE arm, NO super-call); dx==0xf -> 0x30dd2 (clears [w+0x35]);
  0x10..0xc8 -> 0x30fa9; dx==0xc9/0xca -> 0x30f26/0x30f9f arms.
- The msg-13 arm is the PRE-DISPATCH test at 0x33708 (before the tree):
  `cmp dx,0xd; jne tree; call [w+0xa7]+0xc edx=0` — slot 3 for THIS class is
  0x30fb4 (measured vtable F5), which does focus/hover bookkeeping
  (0x30f71/0x30f77 gate on [w+0x39]!=[0] && [w+0x35]!=0 && [w+0x3d]!=0).
- fn_0x30f46's dx==0xc arm 0x30edc sits 0x32 bytes before the 0x30ecb post
  site — the SHIFT-LATCH arm (msg 0xc posted at pump 0x54aa9); reads
  [w+0x39]/ds:0x7d35e (the focus widget), consistent with
  click-through-to-focused-widget semantics. NOT further chased (out of scope).

## F7 (STATIC) — THE ACTIVATION BROADCAST THAT REACHES CHILDREN.
fn_0x56b5c skips msg<=2 children (F3), so the ONLY broadcast that activates
a [w+0x35]==0 CHILD is msg 0xe (gate exemption 0x56c2f; child rule msg>2 ->
deliver) and the handler arm 0x30dbb sets [w+0x35]=-1 + [w+0x39]=-1. The
screen-open/close path at 0x55452-0x5548c is the poster: after fn_0x57284
copies the new group's slot table (0x5545e), it posts
`fn_0x56b5c(core, msg=0xe, ebx=0, ecx=0, push -1)` at 0x5548c to the WHOLE
new group (children included), then fn_0x55240(core, edx=0) at 0x55495.
So: OPENING A SCREEN GROUP ACTIVATES EVERY WINDOW IN THE GROUP ([w+0x35]=-1);
closing it posts msg 2 (deactivate) via the same walk (fn_0x55240 leg —
measured arm: msg 2 -> 0x30d63 clears the gate). THE BAT-MODE BUTTONS ARE
ALIVE IFF THE BAT GROUP IS THE ACTIVE GROUP ([core+0x4226]>>16 == their
group index). This closes the F2 residue statically: no per-child poster is
needed; msg 0xe is the child-reaching activator BY DESIGN of the 0x56c2f/
0x56c40 gate pair.

## F8 (CONCLUSION + RIG RECIPE) — THE YAW TRIGGER, FULL CHAIN, ROLES TAGGED.
TRIGGER: INT33 left-press EDGE (fn_0x2a744 sets [ds:0x484dc]=-1; pump
  fn_0x54650 0x54981 requires it; press AND release both set CHANGED, so one
  msg 4 per edge).
PREDICATE 1: group walk fn_0x56b5c gate [w+0x35]!=0 (0x56c1a) — true only
  while the button's GROUP IS ACTIVE (activated at group-open by the msg-0xe
  broadcast 0x5548c, F7; deactivated by msg 2 at close).
PREDICATE 2: generic widget msg-4 arm rect test 0x30e0e (cursor inside
  [w+8..0x14] = the recorded 479,403-493,433).
EFFECT: 0x30ecb targeted post fn_0x56ca4(core, msg=[w+0x45]=50, param=
  [w+0x47]) -> parent slot 0x3f handler (BatModeWnd 0x1aef8) -> arm 0x1b3ab
  -> 0x1b3cc TOGGLES win+0x4f2f bit0 (per PRESS; a second press disarms —
  toggle, not hold).
RESOLVER (already cited): pump msg 0x3a arm 0x1b513 rotates 0x1ca00 per pass
  while bit0 XOR bit1.
WHY THE NEBULA-4 RIG FAILED (F7 of that doc): xsend clicks were delivered
while the SYSTEMS screen group was active, so the BATROTLEFT child sat at
[w+0x35]=0 (MEASURED in 49.sav, F5) and msg 4 was skipped at 0x56c1a before
ever reaching the rect test. CORRECTED RECIPE: the bat-mode (galaxy) screen
must be the ACTIVE GROUP at click time (enter it in-game so 0x5548c posts
msg 0xe to its group), then ONE press (not a hold) inside (479,403)-(493,433)
arms bit0; the rotation then runs unattended at 0x1ca00 and win+0x4e46 banks
the yaw angle per pass. Rate measurement (tQ11-YAWRATE) is now unblocked
behind a ROUTE, not a mystery: enter galaxy view, single click at the rect,
bank win+0x4e46 per pump pass.
NOT CLOSED (honest negative): the yaw RATE is still unmeasured — no rig run
this iteration (rig lottery reserved for the corrected recipe above), so the
tQ11-YAWRATE ledger row STAYS OPEN. The TRIGGER/PREDICATE chain is closed
statically + the gate state measured in a save; per D46 the rate may now be
PORTED only after the rig witness, but the port seam is fully specified.
