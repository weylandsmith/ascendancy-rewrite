# tP10-PLANET-ESCAPE — what the vendor ESC does on the planet screen (state 17)

Task (docs/STATE.md NEXT ACTION 2026-12-24): in the port, Escape inside a square
(production) popup on the planet screen dumps the WHOLE planet screen back to the
system screen, so the planet screen is unusable mid-turn. Find the vendor
TRIGGER -> PREDICATE -> EFFECT for ESC while a PLANETALLOC popup is up
(D46 evidence-role law). All addresses are payload-relative in
`work/ascend_restored.bin` (base 0, file offset == address), decoded with
capstone 5.0.7 via `scripts/t399_disasm.py` under
`/home/hrethric/tools/revenv/bin/python` (NOT the project .venv).

## F1 — THE HOTKEY ESC ARM GATES STATE 17 OUT OF THE SCREEN POP [MEASURED]
`0x54e96..0x54eca` verbatim:

    54e96  cmp  DWORD [ecx+0x489e],0     ; a modal pump armed?
    54e9d  jne  0x54ecb                  ; -> DISARM ONLY (tEVQ-ESCAPE EP-6)
    54e9f  mov  eax,[ecx+0x4226]
    54ea5  sar  eax,0x10                 ; eax = the CURRENT STATE id
    54ea8  cmp  eax,0x11                 ; 0x11 == 17 == PLANETALLOC
    54eab  jne  0x54eb7
    54ead  mov  eax,0xffffffff           ; -1, and NO pop
    54eb2  jmp  0x55018                  ; 0x55018 = pop-regs + ret
    54eb7  mov  edx,0xffffffff ; mov eax,ecx
    54ebe  call 0x57020                  ; POP ONE SCREEN (tESC1 P3)
    54ec3  xor  eax,eax                  ; 0 = CONSUMED
    54ec5  pop ebp/esi/edx/ecx/ebx ; ret
    54ecb  mov  DWORD [ecx+0x489e],0     ; the modal-disarm leg
    54ed5  mov  DWORD [ecx+0x48a2],0
    54edf  ret

Raw bytes confirm the two epilogues DIFFER: `0x54ead: b8 ff ff ff ff e9 61 01 00
00` (mov eax,-1; jmp) vs `0x55010: 5d 5e 5a 59 5b c3 31 c0 5d 5e 5a 59 5b c3`
(two pop-epilogues, the second prefixed by `xor eax,eax`). The state-17 leg
returns -1; every other leg returns 0. THE STATE-17 LEG NEVER CALLS THE POP. The
state field `[core+0x4226]>>16` is the one flowmap-eventpopup P2 cites (measured
histogram {0:122, 1:236, 16:5, 17:174} over 537 saves); F6 re-confirms 17 == the
PLANETALLOC group in a live save.

## F2 — THE DISPATCHER'S RETURN VALUE IS A CONSUME FLAG [MEASURED]
Pump `FUN_00054650`, 0x5494f..0x54976 (raw bytes at 0x54956: `83 f8 ff 75 20 6a
00 ba 03`):

    5494f  mov  eax, esi
    54951  call 0x54d18            ; the hotkey dispatcher
    54956  cmp  eax, -1
    54959  jne  0x5497b            ; CONSUMED -> skip the key broadcast
    5495b  push 0 / mov edx,3 / mov eax,esi / xor ecx,ecx / xor ebx,ebx
    54968  mov  cx, [0x484c4]      ; SCAN CODE  -> ecx
    5496f  mov  bx, [0x484c6]      ; char code  -> ebx
    54976  call 0x56b5c            ; BROADCAST msg 3 (key) to the state's windows

At state 17 the hotkey arm returns -1, the pump does NOT treat the key as
consumed, and ESC is broadcast to the state's windows as msg 3 with ecx = the
scan code. At every other state the pop happens and the key is consumed (return
0) so it never reaches a window. This is what makes ESC-at-state-17 a WINDOW
message rather than a screen pop.

## F3 — THE PLANET WINDOW'S msg-3 (KEY) HANDLER AND ITS ESC ARM [MEASURED]
PLANETALLOC's window handler is `0x3aa0a` (class descriptor 0x889cc..0x889e0 ->
msg slot 0x889d4 = 0x3aa08; the sibling PLSQUARE descriptor 0x88a00 -> msg slot
0x3d2fc). Head 0x3aa0a..0x3aa4c:

    0x3aa13 mov [ebp-8], eax        ; the window record (arg eax)
    0x3aa16 mov [ebp-4], dx         ; the MSG ID
    0x3aa1a mov [ebp-0x14], ebx     ; char code
    0x3aa1d mov [ebp-0x1c], ecx     ; <-- the SCAN CODE saved here
    0x3aa20 mov edx,0x1e90 ; call 0x56d1c            ; lookup 'PLANLIST'
    0x3aa36 mov ecx, eax                            ; ecx := the PLANLIST record
    0x3aa38 mov edx,0x1e99 ; call 0x56d1c            ; lookup 'PLSQUARE'
    0x3aa4a mov edi, eax                            ; edi := the PLSQUARE record
    0x3aa4c cmp dx,7 ; ... ; 0x3b95d cmp dx,3 / je 0x3aea0   ; msg 3 -> key tree

`call 0x56d1c` PRESERVES ecx (push ecx 0x56d1c / pop ecx 0x56d88; it uses ecx as
its own loop counter), so after the head: ecx = the PLANLIST record, edi = the
PLSQUARE record, and the incoming scan code survives ONLY at [ebp-0x1c].

The key tree dispatches on the SAVED copy — `0x3aea0 mov eax, dword ptr
[ebp-0x1c]` then `cmp eax, 0x17 / 0x18 / 0x13 / 0x14 / 0x1f / 0x31 / 0x32 / 1` —
so it is a real AT-set-1 scancode tree (same convention as the research window's
0x47aa1, tRESWINKEY-1) and the ESC arm at 0x3ad05 IS reachable. The other arms
are debug-gated behind `[ds:0x10ba0] != 0` (the debug flag, 0 in ordinary saves).

ESC ARM 0x3ad05 (raw: `89 c8 8b 50 35 85 d2 74 1d 6a 00 bb 02 00 00 00 89 c2 31
c9 b8 5c a3 07 00 8b 52 41 e8 7e bf 01 00`):

    3ad05  mov  eax, ecx            ; eax = THE PLANLIST RECORD (not the scan code)
    3ad07  mov  edx, [eax+0x35]     ; PLANLIST's ACTIVE flag
    3ad0a  test edx, edx
    3ad0c  je   0x3ad2b             ; list closed -> the popup leg
    3ad0e  push 0 / mov ebx,2       ; MSG 2 = WINDOW HIDE
    3ad15  mov  edx, eax
    3ad17  xor  ecx, ecx
    3ad19  mov  eax, 0x7a35c        ; core
    3ad1e  mov  edx, [edx+0x41]     ; PLANLIST's window index
    3ad21  call 0x56ca4             ; targeted post -> HIDE THE PROJECT LIST
    3ad26  jmp  0x3aef1             ; repaint tail; NO state change
    3ad2b  mov  ebx, [edi+0x35]     ; edi = the PLSQUARE record (the popup)
    3ad2e  test ebx, ebx
    3ad30  je   0x3ad4c             ; popup closed -> leg 3
    3ad32  mov  ebx, 2              ; MSG 2 to PLSQUARE = the popup teardown
    3ad37  mov  eax, 0x7a35c
    3ad3c  push edx / xor ecx, ecx
    3ad3f  mov  edx, [edi+0x41]
    3ad42  call 0x56ca4
    3ad47  jmp  0x3aef1             ; repaint tail; NO state change
    3ad4c  mov edx,3 / mov eax,0x7a35c / xor ecx,ecx / call 0x56ad4  ; queue msg 3
    3ad5d  jmp  0x3aef1             ; default repaint via [[win+0xa7]+0xc], ret 0

`[w+0x35]` IS the window ACTIVE flag and msg 2 IS the hide: the generic msg-2 arm
0x30d63 clears [w+0x39] and [w+0x35], clears the focus slot 0x7d35e when it holds
this window, and calls 0x56730 / 0x56434 — the same teardown PLSQUARE's own msg-2
arm 0x3d747 runs (clears +0x39/+0x35 at 0x3d75e/0x3d765), and PLSQUARE's msg-1
arm sets +0x35 at 0x3d3a7. So leg 2 IS the popup teardown, reached only when the
popup is up.

CORRECTION TRAIL (an earlier draft of this file read `mov eax,ecx` as the scan
code and declared the whole tree dead code; both wrong, and the DS read settles
it): taking ecx as the scan code makes the leg dereference DS:0x36, which is
assert-string pool bytes — measured `ds:0x36 = 0x70632e6e` (".cn p" of
"\\batcon.cpp") in 662/662 banked saves (scripts/tP10PLANETESC_leg1.py) — and the
next instruction would read 0x2e6e6f63 ("con.") as a window index. A wild index
like that is not what the game does on Escape; the ecx = PLANLIST-record reading
is the only one consistent with the handler head, and it lands on a real window.

## F6 — MEASURED STATE-17 WINDOW TABLE (decides which leg is live) [MEASURED]
scripts/tP10PLANETESC_win.py. Window-table law read off FUN_00056b5c verbatim
(0x56b70 group id = [core+0x3068+state*0x4e]; 0x56bd2..0x56be6 slot index =
[core+0x306a+state*0x8e+i*4] for i = 31..0; 0x56bf5/0x56bfc record = [core +
idx*12 + 4] — a STORED POINTER, dereference per the POINTER-VALUE LAW; name at
rec+0x20 per FUN_00056d1c 0x56d49 `add edx,0x20`; active flag rec+0x35; window
index rec+0x41; parent rec+0x63). bank-play-20261111/60.sav, whose
[core+0x4226]>>16 == 17, 14 live windows:

    slot idx name          +0x35 active   +0x41 win idx   +0x63 parent
     0    81 PLANETALLOC   0xffffffff      0x51            0x0
     1    82 PLANLIST      0x0             0x52            0x51
     2    83 PLSQUARE      0x0             0x53            0x51
     3-7  84-88 PLRES/PLIND/PLPRO/PLPOP/PLBUILD  0xffffffff  0x54-0x58  0x51
     8-13 89-94 Invade / Leave Orbit / Abandon / Cancel / PLSQBUT4 / PLSQBUT5
                               0x0            0x59-0x5e       0x53

State histogram over 68 banked save dirs: {0:8, 1:38, 10:6, 13:6, 15:4, 16:4,
17:2} — state 17 IS the PLANETALLOC screen, independently confirming the
`cmp eax,0x11` gate at 0x54ea8 as the PLANET-SCREEN gate.

READINGS: PLANETALLOC is ACTIVE, so it DOES receive the msg-3 broadcast. With the
project list and the square popup both CLOSED, both +0x35 flags are 0, so ESC
takes LEG 3 = a repaint: ESC on an idle planet screen DOES NOTHING VISIBLE. With
the square popup open (PLSQUARE +0x35 = -1 per its msg-1 arm 0x3d3a7) ESC takes
LEG 2 = teardown of the POPUP ONLY. With the project list open, LEG 1 fires first
= close the LIST, popup untouched. PRECEDENCE: LIST > POPUP > NOTHING. The port's
two flags are those two windows: projectOpen == PLANLIST, planetPopupOpen ==
PLSQARE.

## F7 THE LAW (TRIGGER -> PREDICATE -> EFFECT, D46-complete)
 TRIGGER   scancode 1 -> ds:0x484c4 (0x2a72a INT16h AH=0 / 0x2a91d the record
           path) -> pump FUN_00054650 gate 0x54823 ([0x484a0] == -1) + the
           ESC-exempt gate 0x54939/0x5494a (tEVQ-ESCAPE P1/P4) -> hotkey
           dispatcher 0x54d18 -> ESC arm 0x54e96.
 PREDICATE `[core+0x4226]>>16 == 0x11` at 0x54ea8 (state 17 = PLANETALLOC, F6).
 EFFECT    state 17: return -1 at 0x54eb2 WITHOUT calling the pop 0x57020, so the
           pump's consume test 0x54956 falls through to the key broadcast
           0x5495b..0x54976 (msg 3, ecx = scancode) -> PLANETALLOC msg-3 key tree
           0x3aea0 -> ESC arm 0x3ad05 -> msg 2 (HIDE) to the PLANLIST, else to the
           PLSQUARE, else nothing. NEVER a screen pop.
           every OTHER state: 0x54ebe pops ONE level and returns 0 = consumed, so
           the key never reaches a window (that is the tESC1 chain, unchanged).
 NO-EXIT-NEGATIVE: no set-state call exists anywhere in the PLANETALLOC handler
  0x3aa0a..0x3c200 (call census: only 0x56ca4 targeted posts and 0x56ad4 queue
  posts), and the image's only callers of the pop/set-state 0x56e10 are 0x21733,
  0x54d92/0x54dba (the Alt hotkey arms), 0x55ea3 and the pop's own tail 0x57089.
  The KEYBOARD cannot leave state 17 at all; the planet screen's exits are its own
  mouse affordances.
 THE POPUP TEARDOWN the ESC leg reuses is the one the OK button drives (button
  send-id 51 -> PLSQUARE 0x3daae reposts msg 50 param 10 -> PLANETALLOC arm
  0x3b554 -> msg 2 -> PLSQUARE 0x3d747 clears +0x39/+0x35, clears focus slot
  0x7d35e, returns -1) — already ported as t631-PRODBOXPOPUP, so the port's
  popup-close ACTION was right and only its ESC ROUTING was wrong.

## F8 PORT SHIP
Port before: `doEscape` (ui.cpp ~1064) popped the screen stack unconditionally, so
ESC with a popup up popped the PLANET SCREEN (state 17) to the system view — the
reported defect. Fix: doEscape gets a state-17 arm implementing the measured
precedence (project list -> popup -> nothing) and RETURNS WITHOUT POPPING. The
corner "Exit <ESC>" popup click routes through the same doEscape, so it inherits
the same law. No armed-cell pick is cleared: the vendor msg-2 hide arm 0x30d63
touches only +0x39/+0x35/focus, never the list's pick field, so an armed cell pick
survives hiding the list (consistent with tPL-B1b's two-step order law).
Pin: rewrite/tests/test_planetescape_tp10.cpp.

## F9 OPEN CONTRADICTION, RESOLVED
_wip_t410.md:106 claimed "1 -> 16 -> 17: Esc 17->16 [verified t252 pixel-diff]".
The bytes say the pop is GATED OFF at 17 (F1) and the state-17 window tree has no
keyboard exit at all (F7 NO-EXIT-NEGATIVE). tESC1 P1 already established that
_wip_t410's bottom-level leg was a PORT DEFAULT carried forward, not a vendor
citation ("only the inside-screen->map leg was ever live-verified") — the same
provenance applies to its 17->16 row. Verdict: "Esc 17->16" described the PORT,
not the vendor; superseded by F1/F7 for state 17. The 16 -> 1 leg is untouched
here (state 16 != 0x11, so it still pops, as tESC1 measured).

## F10 — LEG 3 (ESC, NOTHING OPEN) DOES NOT POP THE SCREEN [MEASURED]
0x3ad4c posts msg 3 to the CORE QUEUE via 0x56ad4 with ecx=0 (the scan code is
ZEROED by the poster — `xor ecx,ecx` at 0x3ad56), so the re-dispatched key-msg
carries scan code 0 and can never re-enter the ESC arm. The queue runner
0x55df4 (single caller 0x54b4a, inside pump FUN_00054650) dispatches msg types
via the jump table at file 0x55dd4 (VA 0x41220 — data-segment offset):
case 3 -> 0x55fcb. 0x55fcb checks the two modal-pump flags ([ebp+0x48a6],
[ebp+0x48aa]) and bails to the epilogue 0x56347 when either is armed, else
calls 0x598fc(edx=0x2db8) — a message-string builder (copies the word-string
at edx to 0xa200c, appends the suffix at 0x3561, copies the mouse pair
[0x484d0]/[0x484d4] to 0xa2000/0xa2004, then 0x59c70 builds a dialog buffer).
NOWHERE on this path is there a call to the screen-pop 0x57020.
CONSEQUENCE (THE LAW, D46-complete):
  TRIGGER    ESC keypress at state 17 — hotkey dispatcher 0x54d18 arm 0x54e96
             gates state 17 OUT of the pop (returns -1, no 0x57020 call), so
             the pump 0x54951/0x54956 broadcasts msg 3 to the state's windows.
  PREDICATE  PLANETALLOC msg-3 tree 0x3aea0 arm scan==1 -> ESC arm 0x3ad05:
             [PLANLIST+0x35] active? else [PLSQUARE+0x35] active? else leg 3.
  EFFECT     leg1 hide PLANLIST (msg 2 targeted post 0x56ca4, 0x3ad0e..0x3ad21)
             leg2 hide PLSQUARE (msg 2, 0x3ad32..0x3ad42)
             leg3 queue msg3-scan0 (0x3ad4c) -> NO POP, NO STATE CHANGE.
  Escape at state 17 NEVER leaves the planet screen. Exit from state 17 is by
  CLICK only (status-row sun/row, fleet row kind-4, star pip — all measured in
  t406/t410, all push state 16 explicitly).

## F11 PORT LANDED + LIVE WITNESS [SHIPPED 2026-12-24]
Port: doEscape (rewrite/src/ui/ui.cpp) gains three state-17 arms ahead of the
generic pop chain, in the vendor's measured precedence:
  `screen==kScreenPlanet && projectOpen`      -> close the list   (0x3ad0e)
  `screen==kScreenPlanet && planetPopupOpen`  -> tear the popup   (0x3ad32)
  `screen==kScreenPlanet`                     -> inert, print only (0x3ad4c->0x55fcb)
No stack.escape(), no screen assignment, no quit inside the arms (pinned).
The arms sit AFTER the ability-modal dismiss (t409 modal precedence keeps the
modal on top of everything) and BEFORE the kScreenShipDesign pop.
PINS: rewrite/tests/test_planetescape_tp10.cpp (4 tests, source-scan pattern of
test_toTitle_tESC1.cpp): arm exists and is first screen-level arm after the
modal; list-before-popup ORDER (the vendor tests PLANLIST +0x35 first at
0x3ad0c); popup leg clears planetPopup BEFORE the flag; NO stack/screen/quit
statement inside the arms; the generic chain behind still pops for other
states. Suite: 1124 tests, 0 failed.
LIVE WITNESS scripts/tP10PLANETESC_witness.sh (Xvfb, campaign 1 seed 5, nav
identical to t406): VERDICT PASS, all four legs asserted on their own log lines
(/tmp/tp10_esc_shots/app.log):
  L1 "ui status select Amoroso II -> planet view (state 17)"
  L2 "ui planet project-list open" -> Escape -> "ui planet project-list closed
     (esc)", zero new "ui screen " lines (no pop)
  L3 "ui planet popup plres (1 lines)" -> Escape -> "ui planet popup dismissed
     (esc)", zero new screen lines
  L4 Escape idle -> "ui escape inert on planet screen", zero new screen lines
Screenshots: l2-list-open.png / l3-popup-open.png differ from baseline; every
after-esc shot is byte-identical in size to l1-planet-view.png (39,140 B) —
the screen you return to is the screen you left.
HONEST NOTE: the port has no vendor-identical msg-3 broadcast; the arms encode
the MEASURED EFFECT CHAIN (predicate order + effects + no-pop), which is what
D46 licenses once TRIGGER->PREDICATE->EFFECT is fully cited (F7). The corner
"Exit <ESC>" popup click routes through the same doEscape and therefore also
inherits the state-17 law — consistent with the vendor, where the glyph names
the same key the hotkey dispatcher gates.


## F12 — F10'S JUMP-TABLE BASE WAS OFF BY 4; CASE 3 **IS** THE SCREEN POP [MEASURED 2026-12-25 tP10-ESCPLANET]

USER DEFECT (verbatim): "we've gotten over-zealous with the escape thing from the
last batch, now I can't exit the planet screen at all. When there is a popup open
over the planet window, pressing escape should exit just the popup. When there is
no pop-up open, I should be able to press escape to exit the planet screen."

THE F10 NO-EXIT-NEGATIVE WAS AN ARITHMETIC ERROR, NOT A MEASUREMENT. F10 read the
queue runner's dispatch table at file offset 0x55dd4 and read case 3 = 0x55fcb.
The dispatch is `0x55e77 cmp dx,8 / 0x55e7b ja 0x56336 / 0x55e86 jmp dword cs:
[eax*4 + 0x215220]` — 9 cases (0..8), so the table holds EXACTLY 9 entries.
Resolving the disp32 needs the RUNTIME convention (guest = payload + P0, NOT
payload + P0 + H; scripts/tP10SYSROW_decode.py's guest_to_file subtracts P0+H and
is WRONG for this table — the tNOTATION-1 law in the wrong direction).

ARBITRATION (scripts run on 49.sav runtime bytes, H=0x88, P0=0x1bf450): a linear
capstone walk of the runner 0x55df0..0x5637e yields 365 instruction boundaries;
of the two candidate conversions, ONE puts all 9 table entries on instruction
boundaries and the other puts only 4 of 9 there:

    base = 0x215220 - P0 = 0x55dd0   -> entries 0x56347 0x55e8e 0x55ebe 0x55ead
                                        0x55fcb 0x5630f 0x56324 0x55ecb 0x55f93
                                        9/9 ON BOUNDARY, all inside the runner
    base = 0x215220 - P0 - H         -> 0x562bf 0x55e06 0x55e36 0x55e25 0x55f43
                                        0x56287 0x5629c 0x55e43 0x55f0b
                                        4/9 ON BOUNDARY (5 land mid-instruction)

So F10's table was shifted ONE SLOT LEFT: what it called "case 3" (0x55fcb) is
CASE 4, and the real case-3 arm is 0x55ead. The 9th entry under the wrong base
(0x56365d03) is not even in the code span — the wrong base is refuted twice over.

THE REAL CASE-3 ARM (0x55ead..0x55eb9, runtime bytes 4d ff ff ff ff 89 e8 e8 67
11 00 00 e9 89 04 00 00):

    55ead  mov  edx, 0xffffffff
    55eb2  mov  eax, ebp                  ; ebp = the core
    55eb4  call 0x57020                   ; *** POP ONE SCREEN LEVEL ***
    55eb9  jmp  0x56347                   ; the runner epilogue (same tail as
                                          ; every other arm)

This is the SECOND of the THREE callers of the pop 0x57020 that a runtime-bytes
census finds (`tP10SYSROW_decode.py callers 0x57020` -> 0x54a1c, 0x54ebe, 0x55eb4,
total 3). F1/F7 only ever accounted for 0x54ebe (the hotkey arm) and therefore
concluded the keyboard had no exit at state 17. The pop call at 0x55eb4 passes
THE SAME edx = -1 that the hotkey arm 0x54ebe passes (`54eb7 mov edx,0xffffffff`),
i.e. the deferred pop is the SAME pop every other screen takes on Escape — not a
different, weaker operation.

THE CHAIN, CLOSED (D46 roles):
  TRIGGER   ESC at state 17 -> hotkey arm 0x54e96 returns -1 WITHOUT popping
            (F1, unchanged and still correct — the gate is real).
  PREDICATE PLANETALLOC msg-3 key tree 0x3aea0, ESC arm 0x3ad05 (F3, unchanged):
            [PLANLIST+0x35] ? hide list : [PLSQUARE+0x35] ? hide popup : LEG 3.
  QUEUE     LEG 3 0x3ad4c (aligned decode, runtime bytes ba 03 00 00 00 b8 5c c3
            2b 00 31 c9 e8 77 bd 01 00): `mov edx,3 / mov eax,0x2bc35c(=DS
            0x7a35c, the core) / xor ecx,ecx / call 0x56ad4` — POSTS QUEUE MESSAGE
            TYPE 3 to the core queue. F10 read this correctly.
  RUNNER    0x55df4 copies the pending bank (0x140 bytes at core+0x422c -> the
            frame area the loop reads at ebp+0x436c, offset delta exactly 0x140 —
            which is why the poster's +0x422c/+0x422e/+0x4232 triple and the
            reader's +0x436c/+0x436e/+0x4372 triple are the SAME 10-byte record),
            takes word type at +0, `cmp dx,8 / ja default`, dispatches.
  RESOLVER  case 3 = 0x55ead: POP ONE SCREEN LEVEL, edx = -1. NO GUARD OF ANY
            KIND in the arm (no state test, no modal test, no flag test) — the
            arm is five instructions and an unconditional jump to the epilogue.
  So: IDLE PLANET SCREEN + ESCAPE POPS 17 -> 16. The state-17 hotkey gate DEFERS
  the pop by one pump step so the window tree gets the key FIRST (list/popup
  close wins); when nothing is open the deferral lands on the pop anyway.

WHY THE DEFERRAL EXISTS (inferred from the now-cited chain, and it is the whole
point of the design): the hotkey arm cannot know whether a window will consume
the key, so at state 17 it hands the key to the windows and queues "pop unless a
window claimed it". Legs 1 and 2 answer the window's own msg-2 hide and DO NOT
queue; only the nothing-open leg queues. That is exactly the two-level Escape
behaviour the user reported from the original.

CONSEQUENCE FOR THE PORT: the inert leg in rewrite/src/ui/ui.cpp doEscape (the
`printf("ui escape inert on planet screen")` arm shipped by tP10-PLANET-ESCAPE)
implements a vendor behaviour that DOES NOT EXIST. The correct arm is the same
pop every other screen takes. Legs 1 and 2 (list, popup) are unaffected and stay.

## F13 CORROBORATION: QUEUE TYPE 3 IS THE GENERIC "POP ONE SCREEN" REQUEST [MEASURED]

Three UNRELATED sites post queue type 3 with the same argument shape
(`mov edx,3 / mov eax,0x2bc35c /* the core */ / xor ecx,ecx / xor ebx,ebx /
call 0x56ad4`): 0x35715, 0x36bbf, 0x52045 — plus the PLANETALLOC ESC leg 0x3ad58
(which zeroes only ecx, since ebx already holds 2 from the popup leg it fell
through). A queue message TYPE is a request to the runner, not a key event: the
type-3 arm 0x55ead pops a screen level and takes NO parameters from the record
(it reads nothing at [ebp+0x436e]/[ebp+0x4372], the record's param fields), so
the zeroed scan code F10 flagged as a mystery is simply an unused parameter.
F10's "the zeroed scan can never re-enter the ESC arm" was right but its
conclusion ("-> NO POP") was the arithmetic error in F12.

THE POP ITSELF, 0x57020 (eax = core, edx = -1), read in full:
    57024  mov edx,[core+0x4754] ; sar 16 ; test -> if 0, return 0 (depth guard)
    57036  mov edx,[core+0x4756] ; sar 16 -> depth d
    5703f  test edx,edx / mov edx,0xf (if d==0) / else dec edx
    5704e  mov cx, word [core + ecx*2 + 0x4736]   ; the SCREEN STACK entry
    57056  cmp ebx,-1 / jne 0x5708e               ; ebx = the edx param
    5705b  mov [core+0x4758], dx                  ; the new level
    5706b  mov word [core + d*2 + 0x4736], 0xffff ; clear the popped slot
    5707d  mov [core+0x4756], bx                  ; depth -= 1
    57089  call 0x56e10                           ; SET STATE
    5708e  mov eax, ecx ; ret                     ; returns the popped level
Identical in shape to what the hotkey arm 0x54ebe does for every non-17 state,
and to the port's stack.escape(); screen == stack.top(). So the port's FIX is to
let the state-17 idle arm fall through to the SAME pop, not to invent a new one.

LAW (replaces F10; F1..F9 stand unchanged):
  TRIGGER   ESC keypress (scancode 1) -> hotkey dispatcher 0x54d18 arm 0x54e96.
  PREDICATE state == 17: DEFER (return -1, no pop, F1). Any other state: pop now.
  PREDICATE 2 (deferred path) PLANETALLOC msg-3 key tree ESC arm 0x3ad05:
            [PLANLIST+0x35] -> hide list, DONE (no queue, 0x3ad26 jmp 0x3aef1)
            [PLSQUARE+0x35] -> hide popup, DONE (no queue, 0x3ad47 jmp 0x3aef1)
            else            -> queue msg type 3 (0x3ad4c)
  RESOLVER  runner 0x55df4 case 3 = 0x55ead -> POP ONE LEVEL (0x57020, edx=-1).
  Net user-visible law, exactly as the user described it: popup open -> Escape
  closes ONLY the popup; project list open -> closes ONLY the list; nothing open
  -> Escape leaves the planet screen (17 -> 16) by the same pop every other
  screen uses. The t410 note "Esc 17->16" was RIGHT after all; F9 was wrong.

## F14 PORT LANDED + LIVE WITNESS [SHIPPED 2026-12-25 tP10-ESCPLANET]

REPRODUCTION FIRST (user-defect law): ran the pre-fix build under Xvfb
(scripts/tP10PLANETESC_witness.sh, campaign 1 seed 5) — L4 printed
"ui escape inert on planet screen" with ZERO "ui screen " transitions: the
user\'s game-breaker reproduced exactly ("I can\'t exit the planet screen at all").

PORT (rewrite/src/ui/ui.cpp doEscape, the third planet arm): the inert printf is
REPLACED by the deferred pop — `if (stack.escape()) { screen = stack.top(); }`
plus the standard "ui screen %s -> %s (esc)" log, i.e. the SAME pop every other
screen takes. The guard mirrors the pop\'s own depth-0 no-op 0x5702f (depth 0 ->
return 0, no pop, no quit), so the planet arm can never eject to the title.
Legs 1 and 2 (list, popup) are UNCHANGED — F3\'s precedence stands and the
witness re-passes both.

LIVE WITNESS POST-FIX (scripts/tP10PLANETESC_witness.sh, VERDICT PASS 4/4):
  L2 list open  -> ESC closes the list,   zero "ui screen " transitions
  L3 popup open -> ESC closes the popup,  zero "ui screen " transitions
  L4 idle       -> ESC pops: "ui screen Planet Display -> Planets (esc)"
                   (17 -> 16, ONE level; the status screen underneath)
  L4 also asserts the inert line is GONE from the log.

PINS rewrite/tests/test_planetescape_tp10.cpp (rewritten; the old pins pinned
the refuted inert law): arm order list<popup<pop; inert line ABSENT; guarded
pop on real code; exactly ONE stack.escape() call on real code (no unwind
loop); no quit/toTitle in the arm; behavioural ScreenStack pin 17->16->map->
false (the depth guard); generic chain behind still pops for other states.
MUTATION scripts/tP10ESCPLANET_mutate.py 4/4 KILLED (M1 inert restored, M2 pop
ignores list/popup precedence, M3 depth guard dropped, M4 over-pop whole
stack); md5 restore verified. Suite 1139/0.

TOOL the fix rests on: scripts/tP10ESCPLANET_table.py — arbitrates a jump-table
base by INSTRUCTION-BOUNDARY COUNT (the correct base puts all N case targets on
boundaries of a linear walk of the enclosing function; the wrong base does not)
and prints the case arms. Run: /home/hrethric/tools/revenv/bin/python
scripts/tP10ESCPLANET_table.py. Reusable law banked here: **a jump-table
disp32 is guest-linear and converts as payload = guest - P0 (NOT - P0 - H);
scripts/tP10SYSROW_decode.py\'s guest_to_file subtracts P0+H and is WRONG for
tables whose disp already carries P0 — always arbitrate by boundaries.** The
same off-by-H class as tNOTATION-1, this time hitting table TARGETS rather than
data immediates.

GENERALISATION (the lesson, not the log): F10\'s NO-EXIT-NEGATIVE was a
single-table-read inference dressed as a measurement. A "no X anywhere" claim
over a dispatch table must carry the boundary-arbitration evidence; F7\'s
caller census over the restored image (which tNOTATION-1 says cannot be
disassembled) was the second weak leg of the same conclusion. Both legs now
re-derived from save-runtime bytes with the arbitration script.