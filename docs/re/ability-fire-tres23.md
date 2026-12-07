# tRES2-3 — Chamachi (SA_FreeResearch) "finish current project in one day": the HUMAN ability-fire path

Task: D43 RESEARCH item 3. The port's Special-Ability rail press opens the
ABILITYWIN panel and stops (ui.cpp:1148-1167); the vendor's panel has a
CONFIRM leg that actually fires the ability. Measure the vendor human fire
path, name the divergence, port + pin.

Baseline: suite 822/0 (tRES2-2). laws: docs/re/abilities.md §2/§3,
docs/re/_wip_tRES2-1.md, docs/re/_wip_tRES22.md.

## Findings (raw evidence in work/tRES23_opener.asm, work/tRES23_handler.asm)

### F1 — THE HUMAN FIRE PATH IS A WINDOW MESSAGE HANDLER AT 0x37b6a
`call 0x43b50` (the ability body) has EXACTLY THREE callers image-wide
(byte-scan for E8 rel32 over work/ascend_restored.bin):
0x37baf, 0x37cb1 (both inside 0x37b6a — the human path), and 0x3eb3c (the
turn loop). No data word anywhere holds 0x37b6a or 0x37b14 (LE32 scan), so
the handler is reached through the winmgr dispatch, not a stored pointer.

### F2 — THE ABILITY BODY'S ENTRY GATE AND THE edx MODE FLAG (0x43b50)
```
43b5d  eax = [row+0x19a] >> 24            ; ability index of this owner
43b68  [esp+0x6c4] = 0                    ; return slot = 0 ("did not fire")
43b6f  ax  = WORD [eax*2 + 0x6780]        ; cadence cad (t100 table)
43b7c  cmp eax, [row+0x19e]               ; cad vs charge counter
43b82  jg  0x44017                        ; cad > counter -> RETURN 0 (not ready)
43b88  [esp+0x6c4] = -1                   ; ready/fired
43b93  cmp edx, 1
43b96  je  0x441c1                        ; edx==1 -> EFFECT + one-shot-flag switch
43b9c  eax = [esp+0x6c4] ; ret            ; edx==0 -> PROBE ONLY, effect never runs
```
THE MODE FLAG: `edx==1` runs the effect bodies (the jump table at 0x2ef60
indexed by ([row+0x19d]-5) at 0x441c1..0x441d8, whose cases include
0x4414e FreeResearch and 0x4418e IndustryBoost); `edx==0` returns the
readiness verdict (-1 ready / 0 not ready) and touches NOTHING.
CORRECTION TO THE READING IN abilities.md §3: the counter update leg is
0x4400a `[row+0x19e] = [esp+0x6c8]` — reachable only on the path that RAN a
case (or fell into the switch), NOT on the early `cad > counter` return.
So the charge counter is CONSUMED BY FIRING, and the probe leg never
advances or resets it.

### F3 — THE TURN LOOP SKIPS THE PLAYER'S CALL UNLESS AUTOPLAY IS ON
```
3eb1b  mov eax,ecx ; call 0x40018                 ; research picker (tRES2-1)
3eb22  mov dh,[0x7458e] ; cmp dh,[ecx] ; jne 0x3eb35   ; row == player?
3eb2c  cmp dword [0x10ba4], -1 ; jne 0x3eb41       ; autoplay flag
3eb35  mov edx,1 ; mov eax,ecx ; call 0x43b50      ; FIRE mode
```
AI rows always get the edx=1 call; the PLAYER row gets it only when
ds:0x10ba4 == -1. tRES2-1 measured ds:0x10ba4 == 0 in 317/317 banked saves
(scripts/tRES21_eventflag.py), i.e. in every captured human game the turn
loop NEVER fires the player's ability. That is the second half of the proof
that the human fires it from the UI, and it is the same flag that gates the
research picker (0x40018) — one autoplay switch, two consumers.

### F4 — THE HANDLER 0x37b6a: MSG DISPATCH AND THE TWO LEGS
entry: eax = window struct (ebp), dx = message, ebx = param1. esi =
0x12e16 + 494*[0x7458e] = the PLAYER owner record (same stride/ base as the
opener 0x37b14).
```
37b90  cmp dx,1 ; jb 0x37ca1        ; msg < 1  -> default 0x33ff8
37b9a  jbe 0x37bab                  ; 1 <= msg <= 0x32 -> QUERY LEG
37b9c  cmp dx,0x32 ; je 0x37c9c     ; msg == 50 -> CONFIRM LEG
37ba6  jmp 0x37ca1                  ; else default
```
QUERY LEG 0x37bab: `eax=player_row; edx=0; call 0x43b50` (probe).
  - `cmp eax,-1 / jne 0x37bc5`: NOT ready (eax==0) -> build the panel text:
    0x56ca4 with eax=0x7a35c, ebx=2, ecx=0, edx=[[ebp+0x67]+0x41]; then
    ebx = [row+0x19e] (charge counter), edx = WORD[0x6780+2*ab] - ebx =
    TURNS REMAINING, `cmp edx,1 / jne 0x37c07` picks text id 0x1c when
    edx==1 else 0x1d, fetched via 0x21a20, sprintf'd with id 0x1cab, then id
    0x1e fetched and copied to [[ebp+0x67]+4] (the second text slot), then
    0x37c78 clears [ebp+0x35]/[ebp+0x39] to -1 and repaints via [ebx+0xc].
  - READY (eax==-1) -> `mov byte [ebp+0xccb], 2` and repaint: a dialog STATE
    byte, not a fire. [unverified which glyph that state selects]
CONFIRM LEG 0x37c9c: `cmp ebx,1 / je 0x37cad`; anything else falls to the
default handler 0x33ff8 (dismiss). At 0x37cad:
  `edx=1; eax=player_row; call 0x43b50` — THE FIRE, then sprintf id 0x1ca1
  with the ability index into [esp+0x6c] and 0x33f40(id 0x1cab) — the same
  text-display tail the opener 0x37b14 uses (0x37b40/0x37b41/0x37b57).
  NO readiness gate on this leg: the readiness gate IS the body's own
  `cad > counter` test at 0x43b7c, and the confirm leg ignores the return
  value entirely.

### F5 — THE CHARGE COUNTER IS CONSUMED BY FIRING, NOT BY ELAPSION (correction to F2 wording)
`0x441c1` (the edx==1 EFFECT leg) PRE-STORES `[esp+0x6c8] = 0` at 0x441c9
(xor ebx,ebx at 0x43b63), and EVERY case body exits through `0x4400a
mov [ebp+0x19e],[esp+0x6c8]`. So a manual fire writes counter := 0 EVEN WHEN
THE BODY DID NOTHING: the FreeResearch case 0x4414e takes
`cmp edx,0xffff / je 0x4400a` (empty queue) and still lands on the reset.
=> PRESSING USE ABILITY WITH AN EMPTY RESEARCH QUEUE WASTES THE CHARGE.
The only non-zero exit path is the `cad > counter` early return 0x43b82,
which touches NOTHING (no fire, no counter write) — that is the gate the
button's "not ready" state reads. The ab-13 case tail 0x43fe5 is the one
exception that stores `counter - cad` (the phase-preserving variant already
noted in campaign.cpp).
FREE RESEARCH BODY VERIFIED VERBATIM at 0x4414e: `mov bl,[ebp]` (race byte)
`add ebx,ebx` -> WORD [race*2 + 0x76492] = target; != 0xffff -> progress :=
WORD[target*75 + 0x74782] (cost table) into [race*2 + 0x764a0]; the TARGET
WORD IS NOT CLEARED and no completion tail runs inside the body — the
completion (and its event posts, tRES2-1) arrives on the next research tick.

### F6 — THE FIRE GATE IS `counter >= cad`, AND THE COUNTER INCREMENTS FOR THE PLAYER TOO
0x43b7c `mov eax,WORD[0x6780+2*ab] ; cmp eax,[row+0x19e] ; jg 0x44017` —
returns 0 (not ready) only when cad > counter, i.e. READY iff counter >= cad.
The increment is in the per-row turn tail, NOT in the body:
0x3e7cf `mov ebx,[ebp+0x19e]` / 0x3e7db `inc ebx` / 0x3e7df
`mov [ebp+0x19e],ebx`, gated only by `[row+7]->[+0x14] & 0x80` (row has an
ability) at 0x3e7c0..0x3e7cd — THE PLAYER ROW IS INCREMENTED TOO. Then:
```
3e7e5 cmp al(row race), dl([0x7458e] player race) ; jne 0x3e81a   ; AI rows: done
3e7e9 test ebx,ebx ; je 0x3e81a                                   ; counter != 0
3e7ed eax = [row+0x19a]>>24 ; ax = WORD[0x6780+2*ab]
3e803 cmp eax,ebx ; jne 0x3e81a                                   ; EXACT equality
3e807 edx=0x18 ; eax=0x7a35c ; ecx=0 ; call 0x55a60               ; POST EVENT TOPIC 24
```
EVENT TOPIC 24 = help.txt 2982..2991 "Your species has amassed enough energy
to use its special ability." with ONE button `title OK / msg 0` (no goto).
So THE VENDOR TELLS THE PLAYER ONCE, on the exact turn the charge matures,
and never repeats it (exact-equality test), and never fires it for them.

### F7 — THE HANDLER'S TWO LEGS ARE THE QUERY AND THE FIRE (msg law)
windows.txt ln2136-2185: ABILITYWIN (TYPE 22, rect 60,100-395,355, SHAPEFRAME
-1 code-drawn) has children ABILBUTTON0/ABILBUTTON1, BOTH full-rect, BOTH
`SENDMESSAGE 50 SENDPARAM1 0`. The help.txt `help abilNN` block declares its
OWN buttons: `title Use^Ability msg 1` and `title Cancel msg 0` (charged
abilities); passive blocks have `title OK msg 0` only.
Handler 0x37b6c dispatch on dx (message) / ebx (param1):
  - dx in [1,0x32] -> 0x37bab QUERY: `eax=player_row, edx=0, call 0x43b50`
    (the body's PROBE leg — F2: effect never runs, counter untouched).
      * eax == 0 (NOT ready): rebuild the panel's second text slot with the
        remaining-days line — ebx=[row+0x19e], edx=WORD[0x6780+2*ab]-ebx,
        `cmp edx,1` picks static.txt id 0x1c ("") else 0x1d ("s") for the
        "%d day%s" plural (0x21a20 getter, table law aicode.md §2h), sprintf
        via 0x76c79, stored at [[ebp+0x67]+4]; first slot via 0x56ca4.
      * eax == -1 (READY): `mov byte [ebp+0xccb],2` (0x37bb9 — THE ONLY
        reference to window field +0xccb in the whole image) then repaint
        through the window vtable [ebp+0xa7]+0xc. => the ready state is a
        WINDOW STATE BYTE, value 2, not a greyed-button flag.
  - dx == 0x32 (50) AND ebx == 1 -> 0x37cad FIRE: `edx=1, eax=player_row,
    call 0x43b50` (the EFFECT leg: body runs, counter := 0), then
    `sprintf("abres%02d", ability index)` + `edx="help.txt"`,
    `call 0x33f40` = REPLACE THE PANEL WITH THE RESULT PANEL, then repaint.
  - anything else (incl. msg 50 with p1 != 1) -> 0x37ca1 `movsx edx,dx;
    mov eax,ebp; call 0x33ff8` = the generic dialog dismiss (0x33ff8 handles
    6,7,0xd..,0x32..,0xc9/0xca families).
  Reading: the dialog library forwards a pressed help-block button as
  msg 50 with SENDPARAM1 = the button's declared `msg` (Use^Ability=1 fires,
  Cancel/OK=0 dismisses); the full-rect ABILBUTTON0/1 children (p1 0) are the
  dismiss backdrop. [inferred from the p1==1 test + windows.txt + the tRES2-1
  EVENTWIN button law; the library's forwarding site itself is not measured.]
  POOL/FILE OFFSETS: pool offset + 0x82bb0 == restored-file offset (same delta
  as the cadence table 0x6780 -> file 0x89330). So 0x1c8f="abil%02d"
  (file 0x8483f), 0x1c98="help.txt" (0x84848), 0x1ca1="abres%02d" (0x84851),
  0x1cab="help.txt" (0x8485b). The abres19 text is help.txt 2449..2463
  "Done.  Your research will be complete in one day." + ONE button OK msg 0 —
  shown UNCONDITIONALLY after the fire, so the vendor shows "Done." even when
  the queue was empty and the charge was wasted (F5).
  THE RESULT PANEL TEXT IS STATIC PER ABILITY: no branch on the body's
  outcome anywhere in 0x37cad..0x37cef.

### F8 — WHY THE PLAYER NEVER SEES A FIRE WITHOUT THE BUTTON (turn loop)
0x3eb22..0x3eb3c: the turn-loop fire passes edx=1 for every NON-player row;
for the player row it fires only when `dword [0x10ba4] == -1`. tRES2-1
measured [0x10ba4] == 0 in 317/317 banked saves (scripts/tRES21_eventflag.py)
=> in every captured human game the player's ability body is NEVER called by
the turn loop; the only caller is the dialog FIRE leg. (Same flag gates the
research picker 0x40018 — one autoplay switch, two consumers.)

### PORT DIVERGENCE (named, part (b))
1. rewrite/src/game/campaign.cpp abilityPhase() AUTO-FIRES the PLAYER's
   ability on cadence equality (its own comment says so: "the original
   EXCLUDES the player row from firing ... the rewrite auto-fires the
   player's species ability as the documented sim model"). F6/F8 make the
   vendor law: player row counts up, is never auto-fired, gets event topic
   24 on the exact maturity turn.
2. rewrite/src/ui/ui.cpp:1148-1167 opens the ABILITYWIN panel and every
   inside click DISMISSES (ui.cpp:1095-1099); nothing ever reaches
   SpeciesAbility::FreeResearch from the human side. The panel is a picture.
3. abilitylaw.h S1/S4 seam notes say the Use-Ability face is decorative "until
   a dedicated sim row re-records the seeds" — this IS that row.
4. The port has no abresNN result panel and no readiness notice.

### F9 — THE HANDLER IS REGISTERED, AND THE CHAIN IS CLOSED
The window-class record at file 0x8893c holds handler 0x37b6c for the
ABILITYWIN family (neighbors in the same table: 0x37ad0, 0x30d08, 0x37cf8 =
the msg-default tail 0x33ff8 wrapper). The opener chain is unique:
0x37b14 has EXACTLY ONE caller, the winmgr msg-5 path 0x56010 (0x55ffb
looks "ABILITYWIN" up by name 0x85975 via 0x56d1c, then calls the opener).
So the human fire path is EXHAUSTIVE: rail msg 5 -> opener 0x37b14 ->
handler 0x37b6c legs {query dx in [1,0x32], fire dx==50 && ebx==1, dismiss
else}. There is no other way for a human to fire an ability.

### F10 — 0x33f40 = PANEL-SWAP, NOT FIRST-OPEN (the abres result panel)
0x33f40 (eax=window, edx=text-id string): zeroes window+0xdab, copies edx
into window+0xab (the panel text id/label slot) and ebx into window+0xc9,
calls 0x34148 (relayout) then sizes the window rect +8/+0xc/+0x10/+0x14 by
the mode at ds:0x7e582>>16 (modes {0,1,7,8,0x10,0x14} -> 0x50x120, else
0x98x278) — i.e. the SAME call the opener uses with "abil%02d"/"help.txt"
and the FIRE leg uses with "abres%02d"/"help.txt" SWAPS THE PANEL CONTENT
IN PLACE. The abres19 block (help.txt 2449..2463) is the result panel:
title "Chamachies Special Ability", body "Done.  Your research will be
complete in one day.", ONE button OK msg 0 (msg 0 -> the dismiss leg).

### F11 — THE COMPLETION TAIL RUNS IN THE RESEARCH TICK, NOT IN THE BODY
0x4414e (FreeResearch, edx==1 leg) writes ONLY the progress word
[0x764a0+2*race] := cost word [0x74782 + row*75] (raw bytes confirm the
stride: `imul`-free `lea eax,[edx*4]; add eax,edx; shl eax,4; sub eax,edx`
== row*75) and leaves the TARGET word [0x76492+2*race] alone. The owned/seen
bytes and the target clear live in the research tick: 0x46c4d/0x46c5d set
row+0x4a/+0x4b (owned+seen mask bytes), 0x46c67 `mov word [esi+0x1d4e],0xffff`
(target := idle), 0x46c7f player gate -> 0x55a60 event00 post, 0x46c96
first-ship check (tRES2-1). So "complete in one day" = progress jumps to
cost, and the NEXT research tick completes it — the port's same-turn
completion site (t256) is one tick early vs the vendor; NOT re-litigated
here (out of scope: the t256 pin stands), noted for the record.

## PORT PLAN (part c) — measured law -> rewrite
1. campaign.cpp abilityPhase: the PLAYER row counts up (0x3e7cf increments
   every ability row incl. the player) but is NEVER auto-fired (0x3eb2c
   autoplay gate, [0x10ba4]==0 in 317/317 saves F8); on the EXACT maturity
   turn (counter == cad after the increment, 0x3e803) the player gets ring
   event TOPIC 24 = help.txt event24 "Your species has amassed enough energy
   to use its special ability." (one OK button, no goto). AI rows unchanged.
2. NEW Campaign::fireAbilityFor(owner) == the 0x37cad FIRE leg: gate
   `charge >= cad` (0x43b7c; NOT ready -> no effect, NO counter write), run
   the same effect body (0x441c1 switch == the existing switch cases), then
   counter := 0 EVEN IF THE BODY NO-OPPED (F5: the 0x441c9 pre-store + exit
   0x4400a store runs for every edx==1 call that passes the gate, incl.
   FreeResearch with an empty queue 0x44165 je 0x4400a).
3. ui.cpp ABILITYWIN: Use^Ability face press -> fireAbilityFor(kPlayer) +
   swap panel to the abresNN result (F10); Cancel/OK face or any other
   inside click -> dismiss (ABILBUTTON0/1 full-rect msg-50-p1-0 law);
   outside -> inert. Charge line draws while NOT ready (the query leg only
   builds the days line on the not-ready leg 0x37bc5; the ready leg 0x37bb9
   sets window state byte +0xccb=2 and repaints WITHOUT rebuilding it —
   the ready paint itself is a named seam).
4. abilitylaw: parse `help abresNN` blocks too (14 exist, charged abilities
   only; OK msg 0 only). noticeButtons(topic 24) -> OK only (help.txt 2989).
PINS: tests/test_researchability_tres23.cpp (computed, not screenshotted):
maturity notice once at counter==cad for the player + NO auto-fire effect;
fireAbility gate (not-ready = no effect no reset); fire consumes the charge
even with an empty queue (F5); queued row completes on fire; AI auto-fire
regression (existing t256 pin); passive -> no fire path. Mutation script
scripts/tRES23_mutate.py per the tRES22 pattern.

## PORTED (this iteration) — what the rewrite now does
1. campaign.cpp abilityPhase: the player row COUNTS UP every turn (0x3e7cf
   increments every ability row) but NEVER auto-fires (0x3eb2c autoplay gate;
   toggle measured 0 in 317/317 saves). At EXACT maturity (0x3e803 equality
   after the increment) the player gets ring event TOPIC 24 (help.txt 2982..
   2991 verbatim, ONE OK button, no goto — layout.h noticeButtons/noticeGoto
   topic 24 arms 0). AI rows keep the exact-equality auto-fire + reset.
2. NEW Campaign::fireAbilityFor(owner) == the 0x37cad FIRE leg verbatim:
   gate `cad > charge -> false touching NOTHING` (0x43b7c), body switch
   extracted verbatim to abilityBodyFor() (the 0x441c1 jump-table cases),
   then charge := 0 EVEN IF THE BODY NO-OPPED (0x441c9 pre-store -> 0x4400a;
   FreeResearch's empty-queue leg 0x44165 jumps straight to the reset —
   a wasted press costs the whole charge).
3. ui.cpp ABILITYWIN: the drawn button faces are the hit targets (seam S1
   still open on the vendor's own per-button split); Use^Ability (msg 1) ->
   fireAbilityFor + the abresNN result-panel SWAP (0x37cad sprintf
   "abres%02d"+0x33f40; result blocks parsed by loadAbilityResultPanels,
   census 14 == charged indices {5..14,16,17,19,20}); Cancel/OK (msg 0) or
   any other inside click -> dismiss (0x33ff8); outside inert. The charge
   line draws ONLY while not ready (query leg 0x37bc5 rebuilds it on the
   not-ready branch only; the ready paint 0x37bb9 +0xccb=2 content is seam
   S5, nothing else in the image reads that field).
4. abilitylaw.cpp: block walker factored (abilNN + abresNN share the
   grammar); result vector normalised to 21 slots so panelForIndex works
   for both families.

## PINS + MUTATION
tests/test_abilityfire_tres23.cpp (10 tests): player counts-never-fires;
event24 once at exact cad turn 89 verbatim text; not-ready fire touches
nothing; ready fire completes the QUEUED row + consumes the charge;
EMPTY-QUEUE FIRE STILL CONSUMES (F5); AI rows still auto-fire (split pin);
abres census + abres19 verbatim ("Done.  Your research will be complete in
one day." + OK msg 0); button-hit routing (msg 1 / msg 0 / -1 inside / -2
outside); topic-24 one-OK-no-goto; wiring greps (gate-before-body-before-
reset ordering). SUITE 822 -> 832, 0 failed. MUTATION scripts/
tRES23_mutate.py 6/6 CAUGHT (M1 auto-fire re-creep, M2 gate drop, M3 reset
drop, M4 >= instead of ==, M5 swap drop, M6 census relaxation), md5-verified
restore of campaign.cpp/ui.cpp/abilitylaw.cpp.

## RESIDUES (named, not blocking)
* S1 (pre-existing): the vendor's per-button split of the ABILBUTTON0/1
  full-rect is still unmapped; the port hits the DRAWN faces.
* S5 (new): the ready-state window byte +0xccb=2 (0x37bb9) — sole write in
  the image, no reader found; the port omits the countdown line when ready
  and draws nothing in its place.
* F11 [CLOSED tABILEVENT 2026-12-07 — was: the vendor's FreeResearch sets
  progress := cost and the COMPLETION (owned/seen bytes + target clear +
  event00) runs on the NEXT research tick (0x46c4d/0x46c5d/0x46c67/0x46c8f);
  the port completed inline at the fire site]: D44 item 2 reported exactly
  the symptom this residue predicted — no completion notice after a Chamachi
  fire. The port now defers: the body writes ONLY progress := cost (0x44182,
  the vendor body's single write) and the tick does the completion + the
  topic-0 event00 post behind the player gate. docs/re/_wip_tABILEVENT.md
  W1..W6 is the authority; the t256 "completes at the fire site" reading is
  SUPERSEDED (the t256 pin now asserts the deferred shape).
* The msg-50 param1 forwarding site in the window library (how a pressed
  help-block button's `msg` field becomes param1) is NOT measured; the
  p1==1 FIRE / else dismiss dispatch at 0x37b9c/0x37c9c is directly measured
  and windows.txt (ABILBUTTON SENDPARAM1 0) + the help-block msg fields agree
  with the reading. [inferred link, cited endpoints]
