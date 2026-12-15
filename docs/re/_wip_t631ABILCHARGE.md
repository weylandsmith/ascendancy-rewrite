# t631-ABILCHARGE — what TRIGGERS the charging-dialog collapse

Question (user-reported, t631 notes General-3): the original's ability dialog
OPENED WHILE CHARGING shows ONE centred "OK"; the rewrite shows both bars.
Prior conclusion (`_wip_tABILUSE2.md` W4/W6b) was "the opener never probes
readiness, so open shows BOTH faces and only the Use press collapses". This
iteration re-derives the TRIGGER from bytes (D46: a TRIGGER -> PREDICATE chain
must terminate in any ported mutation; every address below carries its ROLE).

All addresses are base-0 `work/ascend_restored.bin`. Probe scripts:
`scripts/tABILCHARGE_{open1,open2,open3,msg1,disp1,disp3,send1,send2,sendq,
child1,pump1,pump2,named1,vtable1,vt8,fmt1,fmt2,fmt3,fn1,fn2,census1}.py`.

## W1 THE OPENER HAS EXACTLY ONE CALLER AND IT NEVER PROBES READINESS [verified]
`0x37b14` (TRIGGER-side opener: sprintf "abil%02d" @pool 0x8483f + panel loader
`0x33f40` with block name pool 0x84848 "help.txt") has exactly ONE call site:
`0x56010`, inside the WM message pump, immediately after
`0x55ffb mov edx,0x85975('ABILITYWIN'); call 0x56d1c` (lookup window by name).
The readiness predicate `0x43b50` has exactly THREE call sites in obj0 code:
`0x37baf` (msg-1 QUERY leg, probe edx=0), `0x37cb1` (msg-50 param1==1 FIRE leg),
`0x3eb3c` (a game-state path, not a dialog path). None is in the opener, its
caller, or the paint slot. So the tABIL-USE-2 W4 conclusion "the opener never
probes readiness" CONFIRMS.

## W2 THE PAINT PATH NEVER PROBES READINESS EITHER [verified]
ABILITYWIN paint slot `0x37cf8` = `call 0x34a04` (generic dialog layout pass)
then two race-art blits (`0x37d04..0x37d65`, shape 0x9f10c keys 0x41/0xfa and
0x21). No probe, no child-hiding. The generic pass `0x34a04` itself = fill
rect palette 0xf2 (`0x34a13`), frame blit gated `word[win+0x18] != -1`
(`0x34a2a..0x34a56`, the t631-POPUPFRAME law), then
**the armed-child band pass `0x34a77..0x34b1d`**: counts children with
`[child+0x35] == -1` (armed) into edi, then `0x34b02 idiv ecx` divides the band
width (win+8+8 .. win+0xc+0x147) by the ARMED COUNT. So a dialog that opens with
child[0] already hidden draws ONE full-width bar with no extra code — the armed
count is the only lever, exactly as tABILS1 measured on the screenshot.

## W3 *** MSG ID 1 IS THE GENERIC WINDOW REFRESH MESSAGE *** [verified]
Generic dialog handler `0x33ff8` dispatches on dx: the `dx == 1` leg is
`0x34033`: `mov [eax+0x35],-1; mov [eax+0x39],-1; call [vtable+0xc]` =
invalidate + repaint. So msg id **1 = REFRESH/INVALIDATE**, not a button id.
ABILITYWIN's handler `0x37b6c` intercepts it: `0x37b90 cmp dx,1 / 0x37b9a jbe
0x37bab` -> the readiness probe, and it NEVER chains to `0x33ff8` for dx==1.
i.e. the vendor REPURPOSES the refresh message to re-evaluate readiness and
collapse/restore the bar. That is why the collapse is not tied to a press:
it is tied to a REFRESH.
Corollary that kills the W6b story: the button press cannot be the trigger,
because a press delivers a QUEUED GLOBAL message, not msg 1 (W4).

## W4 A BUTTON PRESS POSTS GLOBAL MSG 50 WITH THE BLOCK'S `msg` AS PARAM1 [verified]
Parent child-click loop `0x26fb0..0x27008`: hit-test child, then
`0x26ff1 mov edx,[child+0x41]` (child window index), `0x27003 call 0x56ca4`
with ebx = the MOUSE message (`[esp+0x3a]>>16`) — i.e. the click goes to the
CHILD's own handler first. The child handler's forward is `0x2f326..0x2f32c`:
```
  mov ecx,[esi+0x4b]   ; param2
  mov edx,[esi+0x43]   ; -> sar edx,0x10 = MESSAGE ID
  mov ebx,[esi+0x47]   ; PARAM1  <-- help.txt's `msg N` lands HERE (W6a: 0x3450f)
  call 0x56ad4         ; POST to the global queue (id at +0x422c, p1 +0x422e, p2 +0x4232)
```
`0x56ad4` posts to the WM's GLOBAL queue (`[WM+0x44aa]>>16` index, count++ at
`+0x44ac`, assert at 32 entries), and the pump `0x55df0` copies the queue to the
stack (`0x55e02..0x55e24`), then `0x55e77 cmp dx,8 / ja 0x56336` and a jump table
at `0x41220` dispatches ids 0..8 to WM-internal cases (the ABILITYWIN opener at
`0x55ffb` is one of those cases). So a declared `msg N` on a button is a
PARAMETER, and the message the ABILITYWIN handler sees for a button press is the
windows.txt `SENDMESSAGE 50` = `0x32` — which is exactly the handler's FIRE leg
`0x37b9c cmp dx,0x32 / 0x37c9c cmp ebx,1`.
Consequence: `msg 1` in `help abil19`'s `button / title Use^Ability / msg 1`
is param1 of SENDMESSAGE 50, NOT window message 1. The QUERY leg at `0x37bab`
is therefore NOT the Use-press leg at all. **The W6b state machine in
`_wip_tABILUSE2.md` is refuted** (see W6).

## W5 THE COUNTDOWN TEXT IS FORMATTED BY EXACTLY TWO SITES [verified, census]
Census over obj0 with the correct modrm mask (mod=10, non-SIB; the first pass
used a mask requiring rm==0 and produced a FALSE ZERO — noted so nobody repeats
it): window+0xcd0 (the countdown text buffer) has FOUR sites = two sprintf
sites, and window+0xccb (the countdown record's TYPE slot) has ONE:
  * `0x37c13/0x37c29` — the ABILITYWIN msg-1 leg: sprintf the record's OWN text
    buffer as the FORMAT string with args (days remaining, plural id 0x1c ""/
    0x1d "s") into a stack buffer and strcpy it BACK in place.
  * `0x3b28f/0x3b2b5` — a SECOND in-place formatter with the same sprintf+strcpy
    shape, `edx=5` args, inside the same function as the only msg-1 senders (W6).
  * `0x37bb9 mov byte [ebp+0xccb],2` — the READY leg's draw-nothing write; sole
    writer of the TYPE slot.
The generic block loader `0x34148` contains NO day-arg sprintf of the text
record (its `0x7739d` calls are the keyword/pos parsers). So before either
formatter runs, window+0xcd0 holds help.txt's RAW TEMPLATE
`It will take %d day%s to amass the energy needed to use your ability.`

## W6 THE ONLY SENDERS OF WINDOW MSG 1, AND WHAT THEY DO FIRST [verified]
Enumerating every dispatch into a window's msg-handler vtable slot
(`call dword [reg+8]`, 58 sites) and every `0x56ca4` call site (56 sites), msg
id 1 is passed at exactly TWO places: `0x3b6d3` and `0x3b7ed`, both inside ONE
function (prologue candidates `0x3b093/0x3b09e`, body reaches `0x3b80c`). Both
send msg 1 to window index `[edi+0x41]` and both are preceded by state work on
the race record `DAT_00043508`. The `0x3b6d3` site's block, in order:
```
 0x3b68f  edx = [ebp-8]            ; the dialog's window record
 0x3b697  ax  = word [edx+0xae]    ; a dialog-local index
 0x3b6a3  push eax ; edx = [edi+0x41] ; ebx = 0x32 ; call 0x56ca4   ; msg 50 p1=idx
 0x3b6b1  call 0x314e8(edx=6)                                        ; (window util)
 0x3b6c2  push 0 ; ebx = 1 ; edx = [edi+0x41] ; call 0x56ca4         ; MSG 1 = REFRESH
 0x3b6d8  call [ [ebp-8]+0xa7 + 0xc ]                                ; repaint
 0x3b6e9  ret
```
and the countdown formatter `0x3b28f` sits in the SAME function upstream, with
`0x3b260 mov word [eax+0xcb1],0x1d` and `0x3b27c mov word [eax+0xcb3],dx`
writing the two day-count fields the msg-1 leg reads back at `0x37be0..0x37bf9`.
So the vendor's collapse sequence is: some game-state pass formats the day
fields, formats the countdown sentence, posts msg 50 then msg 1 (REFRESH) to the
dialog's window, and repaints — and the REFRESH is what runs the readiness probe
that hides child[0] and relabels child[1] "OK".

## W7 WHAT IS SETTLED AND WHAT IS NOT
SETTLED (all [verified] above):
  * Neither the opener nor the paint path probes readiness, so the vendor's
    FIRST paint of a charging dialog shows BOTH bars AND the raw `%d day%s`
    template (W2+W5). The collapse therefore cannot be an open-state property;
    it is a refresh-driven state, reached after msg 1 arrives.
  * msg 1 = generic REFRESH, repurposed by ABILITYWIN as the readiness
    re-evaluation (W3). The press path is msg 50 + param1, not msg 1 (W4).
  * The collapse geometry needs no extra code: the band pass divides by the
    armed-child count (W2), so hiding child[0] yields one full-width OK.
## W8 TRIGGER FOUND: THE WINDOW-REALIZE PATH SENDS MSG 1 SYNCHRONOUSLY [verified]
`0x5526c` (eax = WM base 0x7a35c, edx = window record) is the show/realize
routine (it validates the window's child array via `[win+0x67]`/`[win+0x6b]`
with the `helpwin.cpp` asserts 0x4e3/0x4e9 at `0x5536d..0x553b2`). Its message
sequence to the window is UNCONDITIONAL — no branch separates these four calls
(each is `call dword [window+0xa7 + 8]` = the class MSG-HANDLER slot):
```
 0x553cb  call [vtable+8]   dx=0xc8 (200)   ecx=0 ebx=0
 0x553e5  call [vtable+8]   dx=1            ecx=0 ebx=0   <-- THE REFRESH
 0x553f3  call 0x5558c      edx=2           (a WM-side 2-arg call)
 0x55406  call [vtable+8]   ecx=0 ebx=0
 0x55410..0x55438  per-child loop -> 0x57284 for each child in [win+0x67]
```
And the ONLY caller of the ABILITYWIN opener `0x37b14` (W1) is the pump at
`0x56010`, whose very next statement at `0x5601e..0x56029` is
`mov edx,[esp+0x518] /* the ABILITYWIN record from 0x56d1c */; mov eax,ebp;
xor ebx,ebx; call 0x5526c`. So opening the ability dialog runs
`0x37b14` (build children from `help abilNN`) and THEN msg 1 hits the handler.
Chain, with D46 roles:
  TRIGGER   `0x56010` open ABILITYWIN -> `0x56029 call 0x5526c`
            -> `0x553e5` dispatch msg 1 to the window's handler slot.
  PREDICATE `0x37b6c` msg-1 leg -> `0x37baf call 0x43b50` (edx=0 probe).
            `0x43b50` = readiness: `ability = [race+0x19a]>>24`;
            `if (WORD[0x6780 + 2*ability] > [race+0x19e]) -> NOT ready (0)`
            else `-1` (ready). i.e. READY iff charge progress >= cadence —
            the same cadence word OQ-020 closed.
  RESOLVER  not-ready leg `0x37bc5`: hide child[0] (`0x37bdb` WM state call
            mode 2), format the countdown into the record's own text buffer
            (`0x37c13` sprintf + `0x37c29` strcpy-back, args = cadence-progress
            and plural id 0x1c ""/0x1d "s"), relabel child[1] to static id 0x1e
            "OK" (`0x37c49..0x37c75`), then invalidate + repaint
            (`0x37c78..0x37c90`).
  PRESENTATION `0x34a77..0x34b1d` band pass divides the button band by the
            ARMED-child count, so one armed child = one full-width OK (W2).
THEREFORE: the vendor opens a CHARGING ability dialog ALREADY COLLAPSED — one
centred "OK" and a FORMATTED countdown line — exactly as the user reported.

## W9 _wip_tABILUSE2.md W4/W6b ARE REFUTED [verified]
W4/W6b claimed "the opener never probes readiness, so the FIRST paint of a
charging dialog shows BOTH faces with the block titles, and the collapse is a
post-PRESS state". Two independent refutations:
  (a) The opener indeed never probes, but the realize path sends msg 1 right
      after the opener (W8), and msg 1 IS the readiness leg (W3). The probe
      never ran at open time only because it runs one instruction later.
  (b) The button press does NOT deliver msg 1 at all: a button's help.txt
      `msg N` becomes PARAM1 of the windows.txt SENDMESSAGE (50), posted to the
      global queue at `0x2f32c`, and 50 is the handler's FIRE leg `0x37c9c`
      (W4). So the collapse could not have been press-caused.
  (c) Corroborating byte-level proof: before msg 1 runs, the countdown buffer
      holds help.txt's RAW template `It will take %d day%s ...` (only two
      sprintf sites exist and neither is in the loader/painter, W5), so a
      first-paint-with-both-faces screenshot would show literal "%d day%s".
      The user's capture shows "23 days" — consistent only with the msg-1 leg
      having already run.
The `_wip_tABILUSE2.md` W5/W6b port sketch ("open shows both faces") must NOT
be implemented; W1..W9 supersede it.

## W10 PORT LAW (what the rewrite must do)
Charging at OPEN (predicate `WORD[cadence] > progress`):
  * fire face HIDDEN; survivor label = "OK"; countdown line FORMATTED with the
    remaining days and the plural rule (1 -> "", else "s"); press = dismiss.
Ready at OPEN: both faces with the block titles (`Use^Ability`, `Cancel`),
  countdown record TYPE = 2 (draw-nothing), press Use -> fire path.
The collapse is computed AT OPEN from readiness, not latched by a press, and it
resets on every open (0x37b14 rebuilds the children each time).

## W11 RESIDUES (named, not claimed)
  * The msg id 200 (0xc8) and the fourth dispatch at 0x55406 in the realize
    sequence: ABILITYWIN routes both to the generic handler 0x33ff8; their
    semantics (init/paint) are not needed for this law and are NOT claimed.
  * `0x3aa0a` (size 0x3938, contains a SECOND countdown formatter 0x3b28f and
    the only two direct msg-1 senders 0x3b6d3/0x3b7ed) is a PLANLIST/PLSQUARE
    handler — it looks up window names 'PLANLIST' (pool 0x84a40) and 'PLSQUARE'
    (0x84a49) at its head — so it is the t631-PRODBOXPOPUP surface, NOT the
    ability dialog. Its msg-1 sends are that dialog's refresh, and its
    countdown formatter is a second writer of a +0xcd0-shaped buffer; out of
    scope here.
  * Whether msg 1 also arrives on later refresh ticks for an already-open
    dialog (e.g. turn advance while the dialog is up) is not measured; the port
    law above only needs the open-time evaluation.
