# tEVQ-ESCAPE WIP — THE INPUT EDGE OF THE EVENT-POPUP ESCAPE LEG (flow-map EP-6)

Task (docs/STATE.md NEXT ACTION 2026-12-18): trace the TRIGGER -> PREDICATE chain
that reaches the disarm store 0x54ecb so OQ-EVQ can close or state its honest
residue in one line. Evidence-role law D46 applies: the disarm store is a
RESOLVER; this file's job is the TRIGGER and the PREDICATE chain above it.

All addresses payload-relative in `work/ascend_restored.bin` (base-0: file
offset == address), disassembled with capstone 5.0.7 via
`scripts/t399_disasm.py START END` under `/home/hrethric/tools/revenv/bin/python`.

## TOOLING NOTE (reusable, do not re-learn the hard way)

A single linear capstone sweep of [0x14bb0,0x82bb0) DESYNCS on embedded data and
SILENTLY UNDER-REPORTS xrefs: measured this iteration, a naive whole-range pass
found **0** refs to `[ecx+0x489e]` and missed `call 0x5526c` at 0x54e09, both of
which are plainly visible in a windowed disasm. A raw byte-pattern scan finds
everything but reports misaligned garbage (`0x54691 mov esi,0x489e` is the disp
bytes of the real hit at 0x54690 being decoded as an instruction).

`scripts/tEVQESCAPE_xref3.py` is the fix: byte-scan for the disp32, then walk
forward from the nearest ALIGNED ANCHOR (Ghidra fn start from
`work/functions_full.tsv` ∪ every rel32 call/jmp target = 1949 anchors) and keep
the hit only if the anchored decode puts those bytes inside an instruction whose
operand uses the disp. Uncovered hits print as UNANCHORED instead of vanishing.
Runtime 0.26 s for two disps. (v2, which swept forward from every anchor, took
>300 s and timed out — anchor-then-walk-to-hit is the shape that works.)

## P1 — THE TRIGGER IS A SCAN CODE, AND THE DISPATCHER HAS A KEYWORD PRIORITY GATE [verified]

`ds:0x484c4` (WORD) = the pending key scan-code word; `ds:0x484c6` (WORD) = the
companion word (char/shift state — the dispatcher only reads 0x484c4).
Writers found (aligned census, `tEVQESCAPE_xref3.py 0x484C4`):
  - `0x2a72a mov word [0x484c4],ax` — the INT 16h AH=0 scanner path (t346 S1)
  - `0x2a91d mov word [0x484c4],dx` — the DOSBox record+0xc path (t346 S1)
  - `0x54928 mov word [0x484c4],cx` — the ENGINE ITSELF injecting a key (see P4)
Readers: `0x54845`, `0x54872`, `0x548a1`, `0x54943`, `0x54968` (all inside the
pump `FUN_00054650`) and `0x54d1f` (the dispatcher head).

`FUN_00054d18` (0x54d18) = the hotkey dispatcher, head `mov ax,[0x484c4]` at
0x54d1f. It has exactly ONE caller in the image: **0x54951**, inside the pump
`FUN_00054650`. Binary search tree at 0x54d25..0x55015; the ESC arm is reached
via `0x54faf cmp ax,0x12 / jb 0x54ff1` -> `0x54ff1 cmp ax,1 / jb 0x54ead /
jbe 0x54e96`. **ESC == SCAN CODE 1** (confirmed again: the only `cmp reg,0x1b`
in the image is 0x576d8, a windows.txt parser record bound — tESC1 P3).

THE GATE THAT MAKES ESC SPECIAL (0x54934..0x54951, verbatim):
```
54934  mov  eax, 0xffffffff
54939  cmp  [0x484a4], eax      ; "keys allowed" word == -1 ?
5493f  je   0x5494f             ; yes -> dispatch
54941  xor  edx, edx
54943  mov  dx, [0x484c4]
5494a  cmp  edx, 1              ; ESC?
5494d  jne  0x54956             ; no  -> SKIP the dispatcher entirely
5494f  mov  eax, esi
54951  call 0x54d18             ; dispatch hotkeys
```
So ESC is dispatched **even when `[0x484a4] != -1`** (i.e. even while ordinary
hotkeys are suppressed). That is the mechanism behind "Escape always works".
The whole dispatcher block sits behind an outer gate at 0x54823
`edi=[0x484a0]; cmp edi,-1; jne 0x5497b` — so both `[0x484a0] == -1` AND
(`[0x484a4] == -1` OR key == ESC) must hold for the ESC arm to run.
`[0x484a0]` is cleared to 0 by the nested-pump loop's exit path at **0x55632**
(inside 0x5558c), which is exactly the loop the modal runner runs — see P3.

## P2 — THE ESC ARM: MODAL DISARM BEATS SCREEN POP [verified]

`0x54e96..0x54ee6` (verbatim; supersedes the tESC1 P3 transcription only in
adding that this is reached ONLY through the 0x54951 call site):
```
54e96  cmp  DWORD [ecx+0x489e], 0
54e9d  jne  0x54ecb             ; a modal pump is armed -> DISARM, do not pop
54e9f  mov  eax,[ecx+0x4226] ; sar eax,0x10
54ea8  cmp  eax,0x11            ; state 0x11 -> ESC inert
54eab  jne  0x54eb7
54ead  mov  eax,0xffffffff ; ret
54eb7  mov  edx,0xffffffff ; mov eax,ecx
54ebe  call 0x57020             ; POP ONE SCREEN (tESC1 P3/P4)
54ec3  mov  eax,0 ; ret
54ecb  mov  DWORD [ecx+0x489e],0   ; DISARM
54ed5  mov  DWORD [ecx+0x48a2],0   ; + the companion word
54edf  ret
```
EP-6's TRIGGER is therefore: scan code 1 -> `ds:0x484c4` (0x2a72a/0x2a91d) ->
pump `FUN_00054650` gate 0x54823 + priority gate 0x54939/0x5494a -> dispatcher
`FUN_00054d18` @0x54d18 -> arm 0x54e96. PREDICATE: `[core+0x489e] != 0` (a modal
pump is armed) selects the DISARM leg; `== 0` selects the screen-pop leg.
EFFECT: `[core+0x489e]=0`, `[core+0x48a2]=0`. No screen-stack touch, no
state change — which is why the popup's Escape leaves you on the same screen.

## P3 — WHOSE DISARM IS IT: THE NESTED PUMP LOOP IS THE WAITER [verified]

`FUN_0005558c` (0x5558c) is the nested pump the modal runner `FUN_0005526c`
calls (sole caller 0x553f3). Its loop, verbatim:
```
55592  cmp  [eax+0x489e],0 ; je 0x555ac        ; first pass: not armed yet
5559b  mov  ebx,0x573 ; mov edx,0x2d35 ; call 0x2a428   ; (assert/trace)
555ac  mov  DWORD [ecx+0x489e],0xffffffff     ; THE ARM (unique writer of -1)
555b6  mov  ebx,[0x891bc]
555bc  mov  DWORD [ecx+0x48a2],0
555c6  cmp  ebx,-1 ; jne 0x55624              ; loop guard A
555cb  mov  edi,[ecx+0x489e]
555d1  cmp  edi,-1 ; jne 0x55624              ; loop guard B  <-- ESC lands here
555d6  cmp  edi,[0x7ec06] ; jne 0x555ea
555de  mov  eax,0x7a35c ; call 0x59af4
555ea  mov  eax,0x4849c ; call 0x2a7fc         ; pump the input queue
555f4  mov  eax,0x7a35c ; call 0x54650         ; THE SAME POLL as the main loop
55603  mov  eax,0x7a35c ; call 0x55020
55608  cmp  [0x7ec06],0 ; je 0x5561b
55611  mov  eax,0x7a35c ; call 0x599c8
5561b  cmp  DWORD [0x660c],-1 ; je 0x555cb     ; loop guard C
55624  xor  edx,edx
55626  mov  [0x484dc],edx                     ; input bookkeeping cleared
5562c  mov  [0x484e0],edx
55632  mov  [0x484a0],edx                     ; <- the dispatcher gate (P1) closes
55638  ret
```
THE LOOP, CLOSED: while the modal is up, the game runs the *same* poll
`FUN_00054650` the main loop runs (0x555f9), so the ESC arm 0x54e96 is reachable
while a popup is on screen; the disarm at 0x54ecb makes guard B
(`cmp [ecx+0x489e],-1`) false, the loop exits at 0x55624, `FUN_0005558c` returns
to the modal runner `FUN_0005526c` (call 0x553f3), and the runner returns its
button/result value up to the popup pump at 0x55b88. Because `[core+0x489e]` is
now 0, predicate **P3** of the popup poll passes again on the next pass and the
queue resumes — exactly EP-6's stated effect, now with its trigger named.

## P4 — THE FULL TRIGGER CHAIN, INCLUDING THE GATE THAT EXEMPTS ESC [verified]

TRIGGER (input edge), end to end:
```
INT 16h AH=00 key read   FUN_0002a5f0 (0x2a5f0)
  0x2a721 sar eax,8            ; ax = SCAN CODE (AH), not the ASCII char
  0x2a724 mov [0x484a0],-1     ; "a key event is pending"
  0x2a72a mov [0x484c4],ax     ; <- the scan-code word the dispatcher reads
DOSBox/record path        FUN_0002a838 (0x2a838), record kind [eax+8]==3
  0x2a902 mov [0x484c8],dx ; 0x2a911 mov [0x484c6],ax ; 0x2a91d mov [0x484c4],dx
  0x2a92d mov [0x484a0],-1     ; same pending flag
  (both readers CLEAR [0x484a0] to 0 when no key is pending: 0x2a737, and
   0x2a850 at record-handler entry / 0x2a814 via FUN_0002a7fc)
core pump FUN_00054650 (the same fn the nested pump calls at 0x555f9)
  0x54823 mov edi,[0x484a0] ; cmp edi,-1 ; jne 0x5497b     ; GATE A: key pending
  0x54934 mov eax,-1
  0x54939 cmp [0x484a4],eax ; je 0x5494f                   ; GATE B: pass word
  0x54943 mov dx,[0x484c4] ; cmp dx,1 ; jne 0x54956         ; ESC IS THE EXEMPTION
  0x5494f mov eax,esi ; call 0x54d18                       ; SOLE CALL SITE
hotkey dispatcher FUN_00054d18, head 0x54d1f `mov ax,[0x484c4]`
  tree 0x54d25..0x55015 -> 0x54faf -> 0x54ff1 `cmp ax,1 / jbe 0x54e96`
ESC ARM 0x54e96 (P2 above) -> disarm 0x54ecb or pop 0x57020.
```
GATE B's word `[0x484a4]` is derived at 0x2a658..0x2a66f from the INT 16h AH=02
shift state: `xor dh,ah; and dl,8` -> `sete; dec`, so it is **-1 when shift-flag
bit 3 is SET, 0 when clear**. Bit 3 of the BIOS shift byte is ALT
([inferred] — BIOS INT 16h AH=02 bit semantics, not read from a vendor comment).
The sibling words from the same block are `[0x484a8]` bit 2 (ctrl), `[0x484b8]`
bit 4, `[0x484b4]` bit 5, `[0x484b0]` bit 6, `[0x484bc]` bit 7 (0x2a652 /
0x2a68c / 0x2a6a9 / 0x2a6c8 / 0x2a6de).
CONSEQUENCE [verified at bytes, meaning inferred]: the global hotkey dispatcher
is gated on that modifier word and **ESCAPE is the one key explicitly exempted**
(0x54943..0x5494d). That is the mechanism behind "Escape always works". The
dispatcher's arm set is scan codes 1, 0x11, 0x12, 0x13, 0x19, 0x1f, 0x20, 0x21,
0x22, 0x26..0x2d?, 0x31, 0x32 (tree bounds 0x54d25..0x55015) — i.e. letters,
NOT the research-screen keys: HOME/END/PGUP/PGDN (set-1 0x47/0x4f/0x49/0x51)
are OUTSIDE this tree and are handled by the per-window msg-3 scancode tree at
0x47aa1 (tRESWINKEY-1), which is not under Gate B. Whether the letter hotkeys
are Alt-chords in the original is a PORT QUESTION, logged as a queue candidate
(tALTGATE-1) — EP-6 does not depend on it.

## P5 — THE EFFECT, AND WHY ESCAPE == "OK" FOR THE EVENT POPUP [verified]

The modal runner `FUN_0005526c` RETURNS THE DIALOG RESULT WORD
`[core+0x48a2]`: tail 0x554ad `mov edx,-1` / 0x554b2 `mov eax,[ebp+0x48a2]` /
0x554b8 `mov [0x6a5c],edx` / 0x554c5 `ret`. The nested pump clears that word to
0 at the top of every pass (0x555bc), and the dialog's own result switch writes
it: 0x56324 `mov [ebp+0x489e],0` + 0x5632e `mov [ebp+0x48a2],ecx` (inside the
jump table at 0x55dbc whose arms are 0x55e8e/0x55ebe/0x55ffb/0x56062/0x560b0/
0x560d9/0x561c4/0x56347 — the EVENTWIN result arms).
The ESCAPE disarm 0x54ecb/0x54ed5 writes the SAME pair with the result = 0.
The pump then consumes that return as the dispatch argument
(0x55b8a `call 0x5526c` -> 0x55b8f `[esp+8] := eax`) and 0x55ba1
`test eax,eax / je 0x55d6f` takes the NULL-ARM path = cursor advance only, no
state switch (EP-5's documented OK path).
=> **In the vendor, Escape on an EVENTWIN popup is indistinguishable from
clicking OK**: result word 0, record consumed, no goto, `[core+0x489e]` back to
0 so P3 passes and the queue resumes on the next pump pass. EP-6 and EP-5
converge on the same resolver path; they are not two behaviours.

## P6 — PART (b): ONE ESCAPE EDGE SERVES EVERY RUNNER-HOSTED MODAL [verified]

The ESC arm tests only the GENERIC flag `[core+0x489e]`, and that flag has
exactly one arming store in the image (0x555ac, first instruction of the shared
nested pump `FUN_0005558c` behind the assert 0x55592). So there is NO per-surface
Escape handler: any modal that runs through the runner `FUN_0005526c` is closed
by this one edge. The runner's 9 call sites (rel32 scan):
  0x1bf32, 0x27c1e (HELPWINDOW / "help.txt" 0x83abc/0x86128 path via 0x59a8d),
  0x548f7 (info%02d 0x8586a dialog inside the pump itself), 0x54e09 (hotkey arm
  0x55005 -> 0x54df2, gated `[0x10ba0]==-1` local-race, opens obj+0x21d92),
  0x5573b, 0x55a0c, **0x55b8a = the EVENTWIN popup**, 0x56029 (the ABILITYWIN
  opener 0x56015, which first tests `[ebp+0x489e] != 0` at 0x56015 and SKIPS
  the runner when a modal is already armed), 0x59a8d (help path, same guard
  shape at 0x59a64).
NOT covered by this edge: `[core+0x48aa]`, a separate latch (20 refs; armed at
0x54911/0x59990/0x59a96, cleared 0x5455b/0x548c6/0x5455b/0x598ed/0x59a49) that
gates the help/info hotkey arm 0x54ee7 (`cmp [ecx+0x48aa],0`). Escape does NOT
clear 0x48aa — measured: 0x48aa has no writer in the ESC arm.

## P7 — PART (c): THE PORT ALREADY MATCHES THIS EDGE (no code change shipped)

`rewrite/src/ui/ui.cpp`:
 - 1306 `noticeUp() && SDL_KEYDOWN && SDLK_ESCAPE` -> `noticeQueue.erase(begin)`
   "ui notice dismiss (esc)". `noticeUp()` is the `eventPumpOpen` lambda
   (layout.h:206 = P1&P2&P3), so the notice branch only claims Escape when a
   notice is actually UP — matching the vendor's `[core+0x489e] != 0` test.
 - 1375 `else if ESC -> doEscape("escape-key-at-bottom")` — the screen-pop leg,
   reached only when nothing is modal: matches 0x54e96's `je 0x54eb7` -> pop.
 - `doEscape` (1038) checks `abilityOpen` FIRST (1039) then the screen stack:
   the same modal-first precedence as 0x54e96. tESC-1 already ships the
   eject-to-title bottom leg (t285 witness), so the "port quits the campaign on
   Escape at the map" concern in the assignment is ALREADY FIXED — ui.cpp:1073
   sets `quitCause`+`toTitle`, and 8084 prints "ui to title" with the process
   kept alive and handed back via `windowOut` (8103).
 - A HELD notice (screen != 1) is not `noticeUp()`, so Escape pops the screen —
   which is what the vendor does too: a held record arms nothing, so
   `[core+0x489e]==0` and the ESC arm takes the pop leg.
DELTA: none ship-able from this task. The port's model is right; what it does
not model is Gate B (the modifier gate on the hotkey dispatcher) — logged as
tALTGATE-1 below, sized and queued, NOT assumed.

## P8 — PART (d): THE RESIDUE, EXACTLY

EP-6's input edge is CLOSED at measurement: TRIGGER (scan code 1 -> 0x484c4 ->
Gate A 0x54823 + Gate B exemption 0x54943 -> dispatcher 0x54d18 -> arm 0x54e96),
PREDICATE (`[core+0x489e] != 0`, 0x54e96), EFFECT (0x54ecb/0x54ed5 disarm ->
nested-pump guard B 0x555d1 fails -> runner returns `[0x48a2]` = 0 at 0x554b2 ->
pump 0x55ba1 null-arm). Two sub-items stay honest negatives:
 (a) The identity of Gate B's word as ALT is [inferred] from BIOS INT 16h AH=02
     bit-3 semantics; the vendor's own naming is not in the image. Settling it
     needs a live capture pressing ESC with and without Alt held (2-key test).
 (b) No LIVE witness that Escape-on-popup visibly dismisses without a goto. The
     chain is static-only; a capture witness would upgrade P5 the same way the
     held-popup witness would upgrade EP-2. Same blocker as OQ-EVQ's existing
     residue: one playcap sitting with an EVENTWIN up.

## QUEUE CANDIDATE (not started) tALTGATE-1
Gate B (0x54939 `[0x484a4]==-1`, ESC exempt) gates the GLOBAL hotkey dispatcher
0x54d18, whose arms are scan codes 1/0x11/0x12/0x13/0x19/0x1f/0x20/0x21/0x22/
0x31/0x32 (letters W E R T Y S D F G N M + ESC). The port's map hotkeys
RETURN/SPACE next-turn (ui.cpp:1369) are NOT in that tree at all (0x1c/0x39 fall
through 0x54d25..0x55015 to `jmp 0x54ead` = unhandled), and its research-screen
keys come from the per-window tree 0x47aa1. So: enumerate the vendor's 11 global
arms, decide per arm whether the port exposes it and with what modifier, and
answer whether RETURN/SPACE next-turn has ANY vendor basis. Pure offline
disassembly, ~15 probes.
