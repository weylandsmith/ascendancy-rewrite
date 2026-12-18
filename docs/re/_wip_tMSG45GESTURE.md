# _wip_tMSG45GESTURE — the pump's msg-4 / msg-5 gesture vocabulary (NAMED)

Task: STATE.md NEXT ACTION tMSG45GESTURE (2026-12-18). Builds on
docs/re/_wip_tFLEETROWCLICK.md F5 (which stopped at "which physical gesture
msg 5 IS ... is NOT measured"). Method: capstone over work/ascend_restored.bin
(scripts/t399_disasm.py, file offset == address). No capture run needed — the
vocabulary is statically decidable from the recorder + driver sampler.

## F1 — THE TWO FIELDS ARE THE LEFT AND RIGHT MOUSE BUTTON STATE WORDS

The pump's msg-4 gate reads [ds:0x484d0] ("A") and the msg-5 gate reads
[ds:0x484d4] ("B"). Both have exactly TWO writers each, and both writers take
the value from the SAME driver sampler fn_0x650ec:

  WRITER 1 — the polled mouse read fn_0x2a744 (0x2a744..0x2a7fa):
    0x2a74d..0x2a762  five out-pointers into fn_0x64f6e (eax,edx,ebx,ecx,+stk)
    fn_0x64f6e (0x64f8a..0x64fdd) fills them from driver globals IN ORDER:
        eax->[0xa2100]  edx->[0xa2104]  ebx->[0xa20f8]  ecx->[0xa2120]
        [ebp+0x10]->[0xa20ec]
    0x2a767..0x2a795  out0/out1 vs [0x484ec]/[0x484f0] = MOUSE X/Y, and the
        changed flag [0x484e8] := (moved ? -1 : 0)   -> so out0/out1 = X,Y
    0x2a7a4  edi = [esp+8]  = out2 = [0xa20f8] -> A: 0x2a7b5 [0x484d0]:=edi,
             0x2a7bb [0x484dc] := -1 when changed, 0x2a7c4 := 0 when equal
    0x2a7ca  edx = [esp+0xc] = out3 = [0xa2120] -> B: 0x2a7db [0x484d4]:=edx,
             0x2a7e1 [0x484e0] := -1 when changed, 0x2a7eb := 0 when equal
  WRITER 2 — the event-queue reader fn_0x2a838 type-2 arm (0x2a8a2..0x2a8fd):
    0x2a8a2  cmp dword [eax+0xc],0   ; record field +0xc selects the BUTTON
    0x2a8a6  jne 0x2a8e6             ; !=0 -> B arm
    0x2a8b0  [0x484d0] := [eax+0x10] ; A arm (button id 0)
    0x2a8ba  [0x484dc] := -1         ; changed
    0x2a8ee  [0x484d4] := [eax+0x10] ; B arm (button id != 0)
    0x2a8f3  [0x484e0] := -1
    (the type-3 arm 0x2a8fe is the KEYBOARD: [0x484c8]/[0x484c4]/[0x484c6] =
     scancode pair + ascii; it never touches A or B)

THE DRIVER SAMPLER fn_0x650ec NAMES THE BITS (0x65128..0x65198, verbatim):
    0x65128  mov dword [ebp-4], 0x4f0        ; the byte at guest-linear 0x4f0
    0x65132  test byte ptr [eax], 1  -> [0xa20f8] = bit0 ? 1 : 0     = A
    0x65159  test byte ptr [eax], 2  -> [0xa2120] = bit1 ? 1 : 0     = B
    0x65180  test byte ptr [eax], 4  -> [0xa20ec] = bit2 ? 1 : 0     (middle)
  0x4f0 is the BDA user area the vendor's mouse driver parks its button byte
  in; bits 0/1/2 are LEFT/RIGHT/MIDDLE in both the PS/2 and INT 33h
  conventions, and fn_0x650ec samples all three in bit order.
  fn_0x650ec also snapshots the previous values ([0xa20f4]/[0xa211c]/[0xa20e8])
  and, when any changed and [0xa2094] != 0, calls the callback at [0xa2094]
  with (left, right, middle) pushed in that order (0x651c6..0x651e7).

=> A = LEFT BUTTON STATE (1 held / 0 released), B = RIGHT BUTTON STATE.
   [0x484dc] = "left changed this pass", [0x484e0] = "right changed this pass".
   [0x484ac] is NOT a button: it is the SHIFT-HELD word (fn_0x2a5f0 int16h
   AH=2 AL&1|AL&2 at 0x2a611..0x2a635; t320 S2 already had this right).

## F2 — THE MODIFIER WORDS ARE THE BIOS SHIFT-FLAG BITS, NOT BUTTONS
## (this REFUTES the mechanism half of docs/REFUTED-ROUTES.md t320 S2)

fn_0x2a5f0 (0x2a5f0..0x2a741) is a BIOS KEYBOARD poll, not a mouse poll:
  0x2a5f4  mov ah,2 / mov dh,ah / int 0x16   ; INT 16h AH=2 = SHIFT FLAGS
  0x2a60b  mov [0x484c8],ax                   ; RAW BIOS shift-state word
  0x2a611..0x2a635  AL&1 | AL&2  -> [ds:0x484ac] = -1  (else 0)
  0x2a63d..0x2a652  AL&4         -> [ds:0x484a8] = -1 / 0
  0x2a658..0x2a66f  AL&8         -> [ds:0x484a4] = -1 / 0
  0x2a675..0x2a68c  AL&0x10      -> [ds:0x484b8]
  0x2a692..0x2a6a9  AL&0x20      -> [ds:0x484b4]
  0x2a6af..0x2a6ca  AL&0x40      -> [ds:0x484b0]
  0x2a6d0..0x2a6de  AL&0x80      -> [ds:0x484bc]
  0x2a6e3..0x2a72a  INT 16h AH=1 then AH=0 -> [0x484a0] = key-pending flag,
                     [0x484c4] = scan code, [0x484c6] = (scancode<<8)|ascii
That is the canonical INT 16h AH=2 bit map, bit for bit, in address order:
bit0 RIGHT SHIFT, bit1 LEFT SHIFT, bit2 CTRL, bit3 ALT, bit4 scroll-lock,
bit5 num-lock, bit6 caps-lock, bit7 insert. So:
    [ds:0x484ac] = SHIFT held      [ds:0x484a8] = CTRL held
    [ds:0x484a4] = ALT held        [0x484c8] = raw shift-state word
REFUTED: t320 S2 "ds:0x484ac IS THE BIOS BUTTON-HELD WORD ... the word is set
ONLY while a button is physically held at poll time". The address and the AL&1
| AL&2 mask in it are exactly as t320 recorded them; the SERVICE is INT 16h
AH=2 (shift flags), which has no button bits at all. The mouse button states
come from a different source entirely (F1: the 0x4f0 button byte sampled by
fn_0x650ec). t320's operational conclusion survives (a plain Button1 hold does
not reach the msg-0xc road) but its REASON was wrong, and the wrong reason is
what cost t320/t321 the actual missing half: the missing half is a KEY, not a
longer hold.

THE MODIFIER LATCH: fn_0x54650 0x54673..0x546d6 maintains [core+0x24da4] from
[ds:0x484ac] — shift held AND [core+0x24da4]==0 AND [core+0x489e]==0 -> store
-1 and fn_0x30a60(0x484f8, 1) (0x54687..0x546af); shift released AND the latch
nonzero -> store 0 and fn_0x30a60(0x484f8, 0) (0x546b6..0x546d6). So
[core+0x24da4] is the SHIFT-MODE-ACTIVE latch (0 / -1), NOT a game mode.

THE CORNER INDEX: 0x54739..0x54792 computes [core+0x24da8] from the mouse
position — 0 at (0,0), 1 at (639,0), 2 at (0,479), 3 at (639,479), else -1
(the default eax = 0xffffffff from 0x54714), and calls fn_0x5a1e4(core,
corner+4) on change. So [core+0x24da8] == -1 means "cursor not in a screen
corner", which is what every capture measured.

## F3 — THE VOCABULARY IS NAMED: msg 4 = LEFT HELD, msg 5 = RIGHT PRESS EDGE,
## msg 0xc = LEFT HELD + SHIFT HELD. Read off the pump's own gates
## (fn_0x54650 block 0x549d1..0x54b36, verbatim):

    0x54aca  mov eax,[ds:0x484e0]   ; RIGHT-CHANGED flag (F1)
    0x54acf  cmp eax,-1 ; jne 0x54b3b               <- ONLY the pass the right
                                                      state CHANGED
    0x54ad4  edx=[core+0x48a6]; cmp edx,eax; jne 0x54af9   (0x54ade block is a
                                                      fn_0x59bf4 event-queue
                                                      push, NOT a broadcast)
    0x54af9  cmp dword [ds:0x484d4],0 ; je 0x54b3b  <- and the new state is DOWN
    0x54b02  cmp dword [core+0x24da4],-1 ; jne 0x54b21
    0x54b0b  (latch WAS -1: clears it, [core+0x24da4]:=0, fn_0x309d4(0x484f8),
             posts NOTHING)
    0x54b21  push 0 / edx=5 / ecx=[0x484f0] / ebx=[0x484ec] / call fn_0x56b5c
                                                          *** MSG 5 ***
  => MSG 5 = RIGHT BUTTON PRESS EDGE while the SHIFT latch is OFF. One post per
     press: [0x484e0] is set -1 only on the pass the sampled right state
     differs from the stored one (fn_0x2a7e1 / 0x2a8f3) and re-zeroed on every
     agreeing pass (0x2a7eb / 0x2a84a), so a HELD right button posts msg 5 once
     and never again; a RELEASE changes the state to 0 and 0x54af9 refuses it.
     Right-click therefore never repeats and never fires on release. It is also
     independent of the left button (no [0x484d0] test on this path).

    0x549d1  cmp dword [ds:0x484d0],0 ; je 0x54aca  <- LEFT STATE != 0 (HELD);
                                                      no changed-flag test, so
                                                      this leg REPEATS per pass
    0x549de  edi = [core+0x24da8] (the CORNER INDEX, F2)
    0x549e4  cmp edi,-1 ; je 0x54a3f
    0x549e9  (cursor IS in a hot corner) [core+0x489e]==0 -> fn_0x4fb30(0x78638)
             + fn_0x5a1e4(core,0) + [core+0x24da4]:=0 + fn_0x57020 POP-STATE and
             jmp 0x54aca — posts NEITHER 4 nor 0xc. (Hot-corner = pop-screen.)
    0x54a3f  cmp edi, [ds:0x484a4] ; jne 0x54a88    <- ALT word (F2). edi is -1
             here (je from 0x549e4), so EQUAL means ALT IS HELD.
    0x54a47  (ALT held) hit-test fn_0x5be9b(0x4850c,Y,X) -> [0xa1ffc] = window
             under the cursor; [0x21d92] = the window list, and if
             [window+0x39] != 0 it posts MSG 0x3f1 (1009) straight to THAT
             window's vtable slot 2 (0x54a74..0x54a83) and jumps to 0x54aca —
             the 0xc/4 test below is SKIPPED ENTIRELY.
    0x54a88  cmp edi, [core+0x24da4] (the SHIFT latch, F2) ; jne 0x54ab0
    0x54a90  cmp dword [core+0x489e],0 ; jne 0x54ab0
    0x54aa9  mov edx,0xc -> 0x54ac5 call fn_0x56b5c    *** MSG 0xc ***
    0x54ab0  push 0 / edx=4 / ecx=Y / ebx=X             *** MSG 4 ***
  => MSG 4 = LEFT BUTTON HELD, plain (shift latch off, cursor out of the
     corners). Because there is no changed-flag test on this leg it REPEATS
     every pump pass the left button stays down — which is exactly the t319
     live reading "27/27 banked poster stops edx=0x4 under click traffic", and
     it is why a single synthetic click banks several msg-4 stops.
  => MSG 0xc = LEFT HELD **WITH SHIFT HELD** ([core+0x24da4] == -1, latched
     from [ds:0x484ac] at 0x54687..0x546af) and [core+0x489e]==0. ALT held is
     NOT part of it — ALT diverts to msg 0x3f1 above and never reaches 0xc.
     THE t319/t320/t321 msg-0xc BLOCKER IS THE SHIFT KEY. t319 recorded "the
     equal road requires ds:0x484a4==-1 (measured 0)"; that word is the BIOS
     ALT latch and the equal road it guards is the 0x3f1 branch, not msg 0xc —
     the 0xc road's own gate is the shift latch, which no capture in t319..t321
     ever held. t320's Button1-HOLD shape was dead for a wrong reason: the
     missing half is a KEY, not a longer hold.
  NOTE the msg-4/5 pair is NOT press/release and NOT click/double-click:
  releases post NOTHING (no post site is reachable on a 1->0 transition of
  either state word), and there is no repeat timer anywhere in 0x549d1..0x54b36
  — msg 4's repetition comes from the state test, not from a timer.

## F4 — HANDLER CENSUS (task item 2): handlers take 4 and 5 as ONE JOINT ARM;
## the only split in the payload is SHIPDESSCREEN, and it splits 4 vs 5 —
## which is exactly what a left/right-button pair predicts.

Byte-pattern census over code [0x14bb0,0x82bb0) (linear capstone desyncs in
data islands, so the scan is a byte-pattern sweep of the cmp encodings
66 83 fa 04 / 66 83 fa 05 / 83 fa 04 / 83 fa 05 etc., then attributed to
functions via work/functions_full.tsv):

  JOINT 4/5 ARM (one handler, both ids -> same road):
    0x328da/0x328e0 STATSHIPLST handler fn_0x32664 -> both to the 0x32730
        in-rect road -> 0x32771 forwards THE ID UNMODIFIED to fn_0x33320
        (Fleet-list; this is the FLEET-surface leg)
    0x30f61/0x30f67 (fn 0x30c9c win-handler) -> both -> 0x30e0e
    0x3636f/0x36379 (fn 0x3634a, the system-view-ish list handler) -> both ->
        0x3660b (rect 174..327 x 325..472 -> fn_0x369a4; else 0x3664d
        fn_0x32f34+fn_0x36a90)
    0x52f65/0x52f6f, 0x5ac82.., 0x3b8f0/0x3b8fc (fn 0x3aa0a) -> joint
  SPLIT 4 vs 5 (the ONLY splitter in the payload):
    fn_0x4dd50 = THE SHIPDESSCREEN HANDLER (the very window 0x51f5d opens):
      0x4e575 cmp dx,5 / jb 0x4e59d / jbe 0x4e485   -> MSG 5 ARM 0x4e485
      0x4e5a9 cmp dx,4 / je 0x4e3bb                 -> MSG 4 ARM 0x4e3bb
      Both arms gate on [win+0x35]!=0 + the window rect; the msg-5 arm is the
      gizmo-REMOVE road the port already ships as tSHIPYARD-3 RIGHT-CLICK
      REMOVE (ui.cpp:3206, cited 0x4e485 -> 0x496e4). THE PORT ALREADY TREATS
      MSG 5 AS A RIGHT-CLICK PRESS, and the tSHIPYARD-3 law was built on the
      same handler and behaves correctly in playtests.
  NON-BROADCAST cmp ,5 sites (different value spaces, excluded): 0x51f54 (the
  forwarded-id test, FLEETWND), 0x57740/0x5a83a (string/resource ids),
  0x80e51 (data-record kind), 0x1b895/0x2c83a/0x41e9e (other value spaces).

CENSUS VERDICT: nowhere in the payload does any handler treat 4 and 5 as
press/release of ONE button (a release arm would pair with a down-edge test
and a 0/1 value — there is none), and none pairs them with a repeat timer or
a modifier read. The pair is LEFT-HELD (4, repeating) vs RIGHT-PRESS-EDGE (5,
once), from the pump gates of F3; the SHIPDESSCREEN split (left = place/edit,
right = remove gizmo) is behaviourally consistent with exactly that.

## F5 — THE TRIGGER QUESTION THE PREDECESSOR LEFT OPEN, ANSWERED

_wip_tFLEETROWCLICK F5: "WHICH PHYSICAL GESTURE msg 5 IS (release vs the
button-up-with-hold state) is NOT measured — the recorder fields
0x484d0/0x484d4 are written by fn_0x2a8a2/0x2a8e6 from event-type-2 words
whose press/release polarity is unmeasured."
ANSWER (offline, this iteration): the polarity is named by the SECOND writer
pair — the driver sampler fn_0x650ec 0x65128..0x65198 samples the button byte
at guest-linear 0x4f0: bit0 -> [0xa20f8] -> [ds:0x484d0], bit1 -> [0xa2120] ->
[ds:0x484d4]. A HELD state (1 held / 0 released), not an edge event. The
event-record arm 0x2a8a6 selects the button by record field +0xc (0 -> A,
!=0 -> B) and stores record[+0x10] as the new state — an event carrying the
STATE, mirrored onto the same two words. So:
  msg 4 = LEFT button HELD (repeats every pump pass while held)
  msg 5 = RIGHT button PRESS EDGE (changed-flag AND new state == down)
  msg 0xc = LEFT HELD + SHIFT latch on (0x24da4, latched from INT16h shift
            flags [ds:0x484ac] at 0x54687..0x546af) — NOT ALT; ALT held
            diverts to msg 0x3f1 at 0x54a74 and never reaches 0xc.
The fn_0x59bf4 queue-push sites reachable from the pump are ONLY msg 3 (key,
0x54976) and msg 1 (0x56f0f)/msg 2 (0x57003)/0xd/0xe/0xf system ids — 4 and 5
exist ONLY as fn_0x56b5c broadcasts (all 9 call sites of fn_0x56b5c enumerated:
0x53fa3 d=0xd, 0x54976 d=3, 0x54ac5 d=4|0xc, 0x54b36 d=5, 0x5531e d=0xf,
0x5548c d=0xe, 0x55f82 d=0xd, 0x56f0f d=2, 0x57003 d=1).

## F6 — THE TRIGGER CHAIN TERMINATES: THE msg-5 LEG IS NOW PORTABLE

D46 chain for the SHIPDESSCREEN leg (0x51f5d), complete at last:
  TRIGGER    right-button PRESS EDGE (F3: [ds:0x484e0] changed-flag AND
             [ds:0x484d4] down; fn_0x650ec samples the 0x4f0 button byte,
             bit1 = right) -> pump 0x54b21 broadcast msg 5 -> STATSHIPLST
             handler fn_0x32664 0x328e0 (4/5 joint arm) -> in-rect 0x32730 ->
             0x32754 (msg != 0xc, so msg 5 takes it unconditionally) ->
             fn_0x33320 row-body gate X < 604 (F4 of tFLEETROWCLICK) ->
             SELECTION GATE 0x3334d ([rec+0x8cd]>>16 != -1: a row must be
             SELECTED or the send is SKIPPED) -> posts 0x1c01 to FLEETWND
             carrying the SELECTED row and the msg id.
  PREDICATE  FLEETWND fn_0x51cc4 0x51f54 `cmp ecx,5; jne 0x52059` — msg 5
             before the kind dispatch.
  RESOLVER   0x51f5d: fn_0x56d1c("SHIPDESSCREEN") + fn_0x4da1c(core, item)
             binds [win+0xab] = the SELECTED ROW'S SHIP RECORD (item =
             [rec+idx*8+0xc7], idx = the SELECTED row 0x51f43, NOT the click
             row) + ring code 1 param 8 = SET-STATE 8 + [win+0xaf] := the
             selected row (0x51f9f).
THE PORT CONDITION IS MET: the port's input layer already produces
SDL_MOUSEBUTTONDOWN+SDL_BUTTON_RIGHT (two shipped consumers: ui.cpp:3206
ship-design remove, ui.cpp:3231 fleet deselect), and msg 5 == right-press
edge per F3. The leg ports behind that gesture.

CENSUS FOOTNOTE ON THE 4/5 PAIR IN HANDLERS (F4 above): every handler except
SHIPDESSCREEN (fn_0x4dd50 0x4e485 vs 0x4e3bb) treats 4 and 5 as ONE arm —
consistent with LEFT-HELD (repeat) vs RIGHT-PRESS being the same CLICK family
differing only in button, which is exactly what the pump gates produce. The
one splitter splits them into place-vs-remove, the classic left/right pair.

HANDLER-LEVEL CONSEQUENCES FOR THE PORT (fleet surface):
  1. fn_0x33320 is reached by msg 4 AND msg 5 (0x328e0 joint arm, 0x32754 only
     special-cases 0xc). So the GUTTER branch (0x333b4, X >= 604, pager
     self-send 0x191/0x192 by vertical midpoint) is MSG-FAMILY-INDEPENDENT:
     a right-press on the pager gutter PAGES too. The port's arrow hit-map
     already pages on left; the right press must page as well.
  2. Row body with NO selection: fn_0x3334d returns without posting — a
     right-press on a row when nothing is selected does NOTHING (the design
     screen binds the SELECTED row, so there is nothing to bind).
  3. Outside the STATSHIPLST rect (7,46-632,472 windows.txt ln 1744-1747)
     msg 5 falls to the generic button handler fn_0x336b4 (t321 F1: fn_0x51cc4
     has no msg-4/5 branch of its own) — i.e. right-click presses window
     BUTTONS too. THAT SURFACE IS NAMED RESIDUE, not ported this iteration
     (it re-opens the whole button-press surface for the right button; the
     port's button presses are already left-click and msg-4/5 are the same
     handler for buttons, so the port's existing left-click button behaviour
     already covers the visible effect).
  4. THE t407 PORT LAW "right-click clears the ship selection anywhere in the
     FLEET window" is CONTRADICTED INSIDE THE LIST RECT by this measurement
     (row body + selection -> design screen, not deselect; the t407 witness
     was taken in the SYSTEM VIEW, a different window). The port keeps the
     deselect OUTSIDE the list rect as the testimony-backed fallback and
     replaces it INSIDE the rect with the measured law.

## F7 — THE PORT (this iteration's delta)

fleetlist.h gains `fleetRightPressAction(FleetHitResult, hasSelection)` ->
{PageUp, PageDown, OpenDesign, None, Deselect} and `fleetRowDesignStar(ship)`
(the port's [win+0xab]-bind analogue: orbitStar for kind 3, target for kind
4/5). ui.cpp's kScreenFleet right-press branch REPLACES the t407
"right-click deselects anywhere" law INSIDE the list rect with the measured
msg-5 law: gutter arrows page (0x333b4 is msg-family independent), a row press
WITH a selection opens SHIPDESSCREEN bound to the selected row's star
(openShipDesign + designShipStar := fleetRowDesignStar — the port's record
bind, the tPLN2-5 star-binding seam), a row press WITHOUT a selection is
inert (0x3334d returns before posting), and OUTSIDE the list rect the t407
deselect stays as the testimony-backed fallback (the t407 witness was the
system view, a different window, so no contradiction). The tPLN2-5 wiring pin
shipbuilder_wiring_sites_t5 open-count 2 -> 3 records the new caller.
Pins: tests/test_fleetrightpress_tmsg45gesture.cpp (P1 dispatch table incl.
the inert no-selection arm, P2 design-star binding per kind, P3 gutter arms
fire regardless of selection). Mutation-caught 2/2: (1) row arm -> Deselect
fails P1 twice; (2) selection-gating the gutter arms fails P3 (the
0x3334d-after-0x333b4 ordering law). Suite 1032/1032.

NOT PORTED (named residues): (a) the msg-4 REPEAT semantics — the port's SDL
press event is an edge, the vendor's msg 4 repeats per pump pass while held;
the row-body kind dispatch is idempotent per press so the port shows no
observable difference (a second left-press on the same row re-opens the same
screen); (b) right-press on FLEET-window BUTTONS (fn_0x336b4 generic arm) —
the port's buttons are left-click and the vendor's msg 4/5 share that
handler, so the visible behaviour is already covered; (c) the msg-0xc SHIFT
road (the ALT-divert 0x3f1 branch and the shift-latched 0xc broadcast) —
named here, unported: the port has no shift-modified click surface and the
0x3f1 window-target semantics ([0x21d92] window list + [+0x39] flag) are
unmapped. LIVE DELIVERY STILL UNWITNESSED: the msg-5 edge is now NAMED
statically end-to-end (F1/F3/F6), which satisfies D46's TRIGGER->PREDICATE->
RESOLVER chain; a live capture of the msg-5 broadcast (leg at 0x54b36 with a
real right-click) remains a cheap confirmation the t631-SHIPLISTALIGN capture
can bank in passing.
