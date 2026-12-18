# _wip_tFLEETROWCLICK — FLEET-row click dispatch: ring state 3 NAMED (POP-STATE), and the 0x1c01 `ecx==5` leg is the MSG-5 leg, not a row coincidence

Task: STATE.md NEXT ACTION tFLEETROW-CLICK (2026-12-18). Builds on
docs/re/_wip_tGATEOWNER.md F1..F7 and docs/re/ships.md S77.
Method: capstone over work/ascend_restored.bin (scripts/t399_disasm.py,
file==addr) + the RUNTIME jump table read out of a save
(scripts/tFLEETROWCLICK_ring3.py).

## F1 — RING STATE 3 IS NAMED: POP-STATE, NOT A SCREEN ID

The three kind-resolvers post to the WM ring-A command queue (fn_0x56ad4:
record {u16 code @core+0x422c+10i, u32 param +0x422e, u32 extra +0x4232}, index
WORD [core+0x44ac], slot [core+0x44aa]>>16 — ships.md S35/S35b):

    0x51fb5 (kind 1/2/3) DAT_00043508 := [item+0x59]; post code 1, param 0x11(17)
    0x51ff6 (kind 4)     DAT_00043504 := [item+0x59]; post code 1, param 0x10(16)
    0x52037 (kind 5)     post CODE 3, param 0 (ebx=0), extra 0 (ecx=0) — no datum

Consumer = shadow-copy resolver fn_0x55df4 (prologue 0x55df6; memcpy 0x140 B
+0x422c -> +0x436c at 0x55e15..0x55e22; index read 0x55e25, zeroed 0x55e3b;
record fields re-read 0x55e4d..0x55e70; dispatch `jmp DWORD PTR cs:[eax*4+disp32]`
at 0x55e86 after `cmp dx,8; ja 0x56336`).

THE TABLE IS NOT IN THE FILE IMAGE AND THE NAIVE BASE LAW FAILS ON IT
(measured this iteration, scripts/tFLEETROWCLICK_ring3.py, save 41 of
work/r1/t299-leg-20261104-195933, B=0x1bf4d8, P0=B-0x88=0x1bf450):
  file bytes @0x41220 = 0x1bd19, 0xb08b0000, 0x7478b, 0xfec10f8a ... (garbage);
  reading blob offset B+0x41220 gives the SAME garbage (the image is copied
  verbatim there); reading P0+0x41220 gives different garbage.
  THE RUNTIME OPERAND IS A GUEST-LINEAR disp32 that the loader REWRITES:
  bytes at 0x55e86 are `2e ff 24 85 20 12 04 00` in the image and
  `2e ff 24 85 20 52 21 00` in the save -> operand 0x215220.
  BLOB OFFSET OF A RELOCATED disp32 OPERAND = operand - P0 + B  (= operand+0x88).
  Independent base check in the same run: the FLEETWND kind-jump template at
  static 0x51cb0 reads {P0+0x51fb5 x3, P0+0x51ff6, P0+0x52037} at blob
  0x211188 — PASSED, re-confirming tGATEOWNER F1's relocated template.

RUNTIME RING-A TABLE @guest 0x215220 (MEASURED, save 41):
    code 0 -> 0x56347   code 1 -> 0x55e8e   code 2 -> 0x55ebe   code 3 -> 0x55ead
    code 4 -> 0x55fcb   code 5 -> 0x5630f   code 6 -> 0x56324   code 7 -> 0x55ecb
    code 8 -> 0x55f93

ARMS READ VERBATIM:
  code 1 (0x55e8e) `cmp DWORD [esp+0x514],0; sete al; xor ebx,ebx; mov bl,al;
                    movsx edx,cx; dec ebx; mov eax,ebp; call 0x56e10`
      = SET-STATE(core, edx = sign-extend(record PARAM low16), ebx =
        extra==0 ? 0 : -1). t337 S6 law, now with the table index confirmed.
  code 3 (0x55ead) `mov edx,-1; mov eax,ebp; call 0x57020` = POP-STATE.
  code 2 (0x55ebe) `xor edx,edx; mov [0x660c],edx` — a DAT_000660c clear, not a
        state change (the t309 note about the 0x660c pump gate).
  fn_0x57020 POP-STATE VERBATIM (0x57020..0x57092): depth [core+0x4754]>>16 == 0
    -> return 0 (nothing to pop); else idx = ([core+0x4756]>>16 ? that-1 : 0xf),
    cx = [core+0x4736 + idx*2] (16-deep history ring), and since edx == -1
    (0x57056 `cmp ebx,-1; jne 0x5708e`): history top := idx, the popped slot is
    marked 0xffff, [core+0x4756] decremented, then `call 0x56e10` SET-STATE with
    edx = THE POPPED state id; returns eax = popped state.

=> KIND 5 (IN TRANSIT) DOES NOT SWITCH TO A SCREEN AT ALL: it pops the screen
   stack one level and shows whatever the pop restores. The port's analogue is
   `ScreenStack::escape()`, NOT a kScreen* target. STATE 3 IS NOT A SCREEN ID —
   the assignment's premise ("find what the ring-state consumer maps 3 to"
   among kScreen* values) resolves to: it maps to no screen.

## F2 — THE 0x1c01 HANDLER'S `ecx` IS THE FORWARDED MESSAGE ID (F7 CORRECTION)

tGATEOWNER F7 asked "which sender sets the subcode 5". There is no subcode.
Register law, measured through the forwarding chain:

  STATSHIPLST slot-2 handler fn_0x32664 (0x32664..0x326b7 prologue: esi=rec,
  edi=MSG ID, ebp=ebx_in, ebx=ecx_in). Reaches fn_0x33320 at 0x32771 via
    0x32754 `movsx edx,di; cmp edx,0xc; jne 0x32771`   (msg 0xc only when
    [w+0x4f] != 0x30 — 0x3275c; else 0x32768 fn_0x336b4)
    and 0x328be/0x328e0 (msg 0xc; msg 4/5 `cmp dx,5; jbe 0x32730`) through the
    IN-RECT test at 0x32730 (ebx/ebp inside [rec+0x8..0x10]/[+0xc..0x14]).
  0x32771 `movsx ecx,di`  -> ecx = THE MSG ID  | 0x32774 `mov edx,ebp`
  0x32776 `call 0x33320`.
  fn_0x33320: 0x33326 esi=rec; 0x3332f edi=ecx=msg id; in-rect/row gates at
    0x33331..0x3334d ([rec+0x10]-[rec+0xbf] height test, [rec+0x8cd]>>16 != -1
    = a row IS selected, [0x9f100] global picks 0x1c01 at 0x33374 vs 0x1c02 at
    0x3338b); then 0x33374 `mov ebx,0x1c01`; 0x33379 `movsx eax,di` (= msg id);
    0x3337c `mov ecx,[esi+0x8cd]; sar ecx,0x10` (= SELECTED ROW);
    0x33382 `mov edx,[esi+0x63]` (= window slot id); 0x33385 `push eax`.
  fn_0x56ca4 (0x56ca4..0x56cdf): esi=core, edi=ebx=0x1c01, ebx=ecx=SELECTED ROW,
    ecx=[esp+0xc]=the PUSHED msg id; state gate [core+0x4226]>>16 >= 0;
    0x56cc4 window record from the per-state slot table by edx;
    0x56cd7 `movsx edx,di` -> handler edx = 0x1c01; 0x56cda `call [esi+8]`.
  Handler fn_0x51cc4 prologue: 0x51cd7 `[esp+0x1b0] := ebx` = SELECTED ROW (so
  tGATEOWNER F1's accessor-index claim STANDS); 0x51cde `[esp+0x1ac] := ecx` =
  THE ORIGINAL MSG ID.

=> `0x51f54 cmp ecx,5` tests THE MESSAGE ID AGAINST 5, not a row index. The
   three senders of 0x1c01 and what each can put in ecx:
     0x33374 fn_0x33320  ecx = the STATSHIPLST msg id that forwarded: 0xc, 4 or 5
     0x16168 direct vtable `call [ebx+0xc]` on [ebp+0xa7] — NOT through
             fn_0x56ca4 (no state gate); ecx is whatever the caller left (0x16158
             `xor ecx,ecx` on the sibling path) — UNCONSTRAINED, no named sender
     0x35696 `xor ecx,ecx` -> NEVER 5 (and it is a digit-key handler: guarded by
             0x35670..0x35694 `cmp ebx,'1'..'9'`, cap 9 or 10 by [ebp+0xaf])
   So the ONLY named sender that can reach the SHIPDESSCREEN leg is fn_0x33320
   with the STATSHIPLST message id == 5.

## F3 — THE DISPATCH IS msg-5-FIRST, KIND-SECOND (this is the actual law)

    0x51f3b  edx=0; eax=[[edi+0xab]] (STATSHIPLST rec); dx=[esp+0x1b0] (row)
    0x51f4b  call 0x32fa4   -> item = [rec + idx*8 + 0xc7] (bound 0..0xff at
             0x32fb4, else fn_0x2a428(0x68d,"..\gwindow.cpp"))
    0x51f50  esi = edx = item
    0x51f54  cmp ecx,5 ; jne 0x52059          <<< MESSAGE-ID TEST FIRST
    0x51f5d  (msg==5) find-by-name "SHIPDESSCREEN" (imm 0x2b6b -> payload
             0x8571b), fn_0x4da1c(item) binds the design window to the CLICKED
             SHIP RECORD, ring code 1 param 8 = STATE 8, [rec+0xaf] := selected
             row, return -1
    0x52059  (msg!=5) al=[item+0x58]; dec al; cmp al,4; ja ret0  -> kind 1..5
    0x52067  jmp [eax*4 + table] -> 0x51fb5 (1/2/3 planet view 17)
                               /  0x51ff6 (4 system view 16)
                               /  0x52037 (5 POP-STATE)

So a msg-5 press on ANY row kind opens SHIPDESSCREEN bound to that ship, and
the KIND dispatch (planet / system / pop) is what the non-5 messages do.
TRIGGER STATUS PER D46:
  msg 0xc into STATSHIPLST: LIVE-REFUTED by t317 (no user click posts 0xc to
    STATSHIPLST; the road is the fn_0x56b5c broadcast s2_56c74, ships.md
    S47/_wip_t318 S8) — the in-rect 0xc leg needs [w+0x4f]==0x30 which has
    exactly ONE direct store in the whole payload (0x30bdb, to 0) per t317 S8.
  msg 4/5 into STATSHIPLST: reach 0x32730 UNCONDITIONALLY in-rect (0x328e0),
    producer = the pump fn_0x54650 broadcast sites 0x54aa9 (msg 0xc) /
    0x54ab2 (msg 4) / 0x54b23 (msg 5) via fn_0x56b5c, all carrying
    ebx=ds:0x484ec, ecx=ds:0x484f0 (the click coords, written by the input
    recorder fn_0x2a838 type-2 branch at 0x2a87b/0x2a881). msg 5's gate
    (0x54af9..0x54b21): [ds:0x484e0]==-1 AND [ds:0x484d4]!=0 AND
    [core+0x24da4]!=-1 — 0x484d4/0x484e0 are the button-value/changed-pair the
    input recorder maintains (0x2a7ce..0x2a7eb: changed -> value + flag -1,
    unchanged -> flag 0). THE msg-4-vs-5-vs-0xc INPUT SEMANTICS (press / hold /
    release / drag) ARE NOT MEASURED — that is the honest seam.
  => The kind dispatch (F1 resolvers + F3 predicate) is portable: the port's
     click event IS the click-message family, and the resolvers are the same
     SET-STATE pair the port already ships for the STATUS screen (tSTARCLICK,
     ui.cpp:1907-1930). The msg-5 SHIPDESSCREEN leg is NOT ported: TRIGGER
     UNKNOWN (which physical input yields msg 5 is unmeasured).

## F4 — CORRECTION TO _wip_t317 S2: THE fn_0x33320 STRIP LAW IS INVERTED —
## THE EMIT ROAD IS THE ROW BODY, THE GUTTER IS THE PAGER (measured this
## iteration; the t317 live observation CORROBORATES it)

t317 S2 read "emit iff X > [w+0x10]-[w+0xbf] = 604, THE RIGHT-HAND 28-PIXEL
GUTTER". The comparison direction says the opposite (verbatim, 0x33331..0x33342):
    0x33331 mov edx,[eax+0x10]      ; x1 = 632 (STATSHIPLST rec, t317 measured)
    0x33334 mov ebx,[eax+0xbf]      ; 28
    0x3333e sub edx,ebx             ; edx = 604
    0x33340 cmp edx,ecx             ; ecx = [esp+4] = the click X (caller
                                    ; 0x32774 `mov edx,ebp` hands X in edx;
                                    ; fn_0x33320 stores edx -> [esp+4])
    0x33342 jbe 0x333b4             ; 604 <= X  -> PAGING BRANCH
So the FALL-THROUGH (the emit road that posts msg 0x1c01 to FLEETWND slot
[w+0x63]=95) runs for X < 604 = THE ROW BODY, gated by a row being selected
([rec+0x8cd]>>16 != -1 at 0x3334d) and [0x9f100]==0 (0x33356; the else arm
0x3338b posts 0x1c02 instead). The paging branch 0x333b4 requires [rec+0xb3]
== -1 and self-sends 0x191/0x192 by the click's HALF (0x333c1: mid =
([+0x14]-[+0xc])/2 + [+0xc] = vertical midpoint; cmp mid,Y; jbe -> 0x192) —
which is exactly the t253-measured upper/lower gutter arrow pair
(kFleetArrowUp/Down x 606..635, centres y 63/453). t317's LIVE observation
("gutter clicks arrive as msg 8, not 0xc") is consistent: the gutter never
takes the emit road. The port's fleet hit-map (fleetlist.h arrows x606..635,
rows x7..605) therefore ALREADY matches the vendor's geometry split; only the
row-body ACTION was missing.

## F5 — WHAT REACHES fn_0x33320 (message-id taxonomy, static; TRIGGER partial)

STATSHIPLST slot-2 handler fn_0x32664 road table (verbatim 0x3266f..0x32946):
  msg<4 -> 0x3292b: msg 1 -> 0x326b8, else btn_hdlr fn_0x336b4
  msg 4/5 (0x328e0 jbe) -> 0x32730 in-rect test (X in [rec+8..+0x10], Y in
      [rec+0xc..+0x14]) -> 0x32771 EMIT ROAD (no +0x4f test)
  msg 6 -> 0x326d6; msg 0xc (0x328be) -> 0x32730, and at 0x3275c a msg-0xc
      click takes the EMIT road only if [w+0x4f]==0x30 (measured 0x66 in
      t317's save -> btn_hdlr; the 0x30 writer census is t317 S8: one direct
      store, to 0, at 0x30bdb)
  msg 8 -> fn_0x33058 (row hit-test fn_0x5e940 + row callback [w+0x8fa] = the
      ROW SELECTION mechanism); msg 0x191/0x192/0x193 -> scroller roads.
PRODUCERS of msg 4/5 (fn_0x56b5c broadcast from the pump fn_0x54650, all
carrying ebx=ds:0x484ec=X, ecx=ds:0x484f0=Y, the mouse coords the input
recorder fn_0x2a838 type-3 branch writes at 0x2a87b/0x2a881):
  msg 0xc  0x54aa9  (needs [core+0x24da4]==[0x484a4] AND [core+0x489e]==0)
  msg 4    0x54ab2  (the 0x54a88 unequal road)
  msg 5    0x54b23  (needs [ds:0x484e0]==-1 AND [ds:0x484d4]!=0 AND
                     [core+0x24da4]!=-1; 0x484d0/0x484dc and 0x484d4/0x484e0
                     are the button-value/changed pairs maintained by the
                     input recorder 0x2a7a4..0x2a7eb / 0x2a8a2..0x2a8f9)
So msg 4 and msg 5 are the pump's two mouse-button broadcast ids, posted from
the SAME pump pass (0x54ab0 falls into the 0x54aca block that can post 5),
and msg 5 additionally requires the button-UP changed pair. WHICH PHYSICAL
GESTURE msg 5 IS (release vs the button-up-with-hold state) is NOT measured —
the recorder fields 0x484d0/0x484d4 are written by fn_0x2a8a2/0x2a8e6 from
event-type-2 words whose press/release polarity is unmeasured. D46: the
SHIPDESSCREEN leg (0x51f5d, ecx==5) stays TRIGGER: UNKNOWN and UNPORTED.
What IS licensed: the kind dispatch at 0x52059 runs for every non-5 message
that reaches the emit road — i.e. for the ordinary row-body click message —
and its three resolvers are the same SET-STATE pair the port already ships
for the STATUS row (tSTARCLICK) plus the POP-STATE arm of F1.

## F6 — THE PORT (this iteration's delta)

fleetlist.h/.cpp gain `fleetRowClickAction(const ShipInTransit&)` ->
{PlanetView, SystemView, PopScreen}: orbitStar>=0 = kind-3 analog -> planet
view (0x51fb5: DAT_43508:=parent planet + ring code 1 param 17); in fleet_
with orderTarget<0 = kind-4 analog (in-system, the HOLD-law state) -> system
view (0x51ff6: DAT_43504:=star + ring code 1 param 16); in fleet_ with
orderTarget>=0 = kind-5 analog (in transit, fn_0x22243) -> POP the screen
stack ONE level (F1: ring code 3 = fn_0x57020 POP-STATE, NOT a screen id;
depth-0 pop is a no-op, 0x5702f). ui.cpp kScreenFleet row arm now selects the
row (the vendor's msg-8 row-callback selection and the msg-4/5 emit are one
port click event) and performs the action; the msg-5 SHIPDESSCREEN leg is
NOT ported (F5). The old ui.cpp "camera jump" seam comment is replaced: the
vendor's row click does not jump a camera, it SWITCHES SCREENS (help fleetwin's
"jump" reading was the screen switch seen from outside).
Pins: tests/test_fleetrowclick_tfleetrowclick.cpp (kind table + the two entry
side-effect invariants + pop-at-bottom no-op).
