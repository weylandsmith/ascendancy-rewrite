# tFLEETLIST-R8 — the fleet-list scrollbar gutter: what the vendor ACTUALLY does

Assignment: port the fleet-list scrollbar TRACK page-jump + the drag latch +
the button-dependent repeat rate (STATE.md NEXT ACTION, citing
docs/re/flowmap-fleetlist.md rows R7/R8).

METHOD: every address below was re-disassembled THIS iteration from
work/ascend_restored.bin (scripts/t442_disasm.py, capstone via
/home/hrethric/tools/revenv/bin/python). Roles tagged per EVIDENCE-ROLE LAW.

## F1 — THE FLOW MAP'S R7 "REPEAT RATE DIFFERS BY BUTTON" IS WRONG (refuted)

flowmap-fleetlist.md R7 and F6 claim 0x3342f makes the repeat rate
button-dependent ("ebx=2 when the forwarded msg id was 5, 1 otherwise").
The bytes say otherwise. fn_0x33320's gutter arm (0x333b4..0x3344a):

    333de  mov edx,0x191 / 333fb mov edx,0x192      ; step msg by half
    333e5  mov ebp,[esi+0xa7] ; call dword [ebp+8]  ; IMMEDIATE self-send,
                                                    ; edx=msg, ebx=ecx=0
    333f2  push 0x1e                                ; period
    3341b  push 0 ; 33420 xor ecx,ecx
    33422  call 0x56374      ; INSTALL REPEATING TIMER (button-INDEPENDENT)
    33427  movsx eax,di      ; di = the forwarded msg id (4=left, 5=right)
    3342a  mov ebx,1 ; 3342f cmp eax,5 ; 33432 jne 33439 ; 33434 mov ebx,2
    33439  push 0 ; 3343b mov ecx,0x193 ; 33440 push 0
    3344a  call 0x5669c      ; NOT a timer — see below

`ebx` is the ARGUMENT TO A DIFFERENT FUNCTION than the period. The period
0x1e is pushed at 0x333f2 on BOTH button paths, identically.

fn_0x5669c is NOT a timer. Its entry stores (verified 0x5669c..0x5670d):
  [e+0x4610] = window id (edx)   [e+0x4614] = ebx  <-- the value in question
  [e+0x4618] = cx = 0x193 (msg)  [e+0x461a]/[e+0x461e] = the two stack args
  inc word [core+0x4730]         (the table count)
Its pump is fn_0x56798 (called from the frame pump 0x5480d, gated on
[core+0x4730] != 0 at 0x54801), and the pump's dispatch test is
(0x56822/0x56826) `test [entry+0x4614], <change mask>` where the mask is
built at 0x567a3..0x567e2 from the INPUT-CHANGE flags:
  bit1 <- [ds:0x484dc] == -1  (LEFT button changed)
  bit2 <- [ds:0x484e0] == -1  (RIGHT button changed)
  bit4 <- [ds:0x484e8] == -1  (mouse MOVED changed; the second post at
                               0x56864 carries [0x484ec]/[0x484f0] coords)
These are the same changed-flags tMSG45GESTURE F1 named (fn_0x2a744
0x2a7db/0x2a7e1). So entry+0x4614 is an INPUT-EVENT MASK, and ebx selects
WHICH BUTTON'S CHANGE delivers msg 0x193 — left press arms mask 1, right
press arms mask 2. It is not a rate and never was.

THE REAL REPEAT is fn_0x56374, a repeating timer table at core+0x44ae
(16 slots, stride 0x16, count [core+0x460e]; verified entry layout
0x563d4..0x56407: +0x44ae window id, +0x44b2 msg id word, +0x44b4 arg1,
+0x44b8 arg2, +0x44bc PERIOD, +0x44c0 next-fire tick = [0xa2044]+period).
Its pump fn_0x56608 (called 0x5481e, gated on [core+0x460e]!=0):
  0x56666 mov ebx,[0xa2044]; 0x5666c cmp ebx,[e+0x12]; jb skip   ; due?
  0x56671..77 msg id = [e+0x44b2]; id 0x29a is a call-the-pointer special
  0x56689 call 0x56ca4 (POST the msg to the window)
  0x56638/0x5663b PERIOD IS RE-ADDED EACH FIRE: [e+0x44c0] += [e+0x44bc]
So it is a REPEATING timer, period 0x1e ticks for the fleet pager, identical
for left and right. TICK RATE is banked: 94.7 +-0.3 ticks/s
(docs/re/research.md TICK LAW + tNGS/tPF12 censuses) -> 30 ticks ~= 317 ms.

## F2 — THE REPEAT ACCELERATES: the step arm rewrites its own period
(present in the bytes, never previously banked)

The msg-0x191 arm 0x327b3 (and identically the 0x192 arm 0x32827) does,
BEFORE stepping the scroll:

    327b6  edx = [w+0x41] (window id) ; call 0x5649c   ; LOOK UP THIS
                                       ; window+msg timer slot -> eax = period
    327c3  cmp eax,0xffff ; je 0x327fa                  ; no timer -> just step
    327ca  lea edx,[eax*2] ; mov ebx,3 ; idiv ebx       ; eax = period*2/3
    327dd  lea edx,[eax-1] ; test/jge ; 327e4 xor edx,edx ; edx = max(p*2/3-1,0)
    327f5  call 0x564d8                                  ; STORE it back
                                                        ; ([slot+0x44bc])

So every repeat step SHORTENS the next interval to f(p) = max(floor(2p/3)-1, 0).
From the installed 30 ticks: 30, 19, 11, 6, 3, 1, 0, 0, ... (0x327dd
`lea edx,[eax-1]` then the sign clamp at 0x327e0/0x327e4; a period of 0 fires
on EVERY pump pass since 0x5666c `jb skip` is never taken). At the banked
94.7 ticks/s that is ~317, 201, 116, 63, 32, 11 ms then every pass. THE HOLD-REPEAT
IS AN ACCELERATING RAMP, not a fixed cadence. [verified: 0x327b3..0x327f5,
0x32827..0x32869, 0x5649c (lookup, returns 0xffff when absent), 0x564d8
(store), 0x56638/0x5663b (period re-added per fire)]

## F3 — WHAT CANCELS THE REPEAT (the real "drag latch" release)

msg 0x193 arm 0x32786 (reached from the dispatch 0x3269b/0x326a0):
    0x32793 call 0x56730(core,[w+0x41], ebx=0x193) -> removes the INPUT-CHANGE
                                        subscription entry for msg 0x193
                                        (0x5674b/0x56768 clears [e+0x4610],
                                         dec [core+0x4730])
    0x327a5 call 0x56434(core,[w+0x41], ebx=-1, cx=-1) -> removes the window's
                                        REPEATING-TIMER entries (cx=-1 matches
                                        any msg id; 0x5646c clears, dec
                                        [core+0x460e])
and msg 0x193 arrives because the press armed the change-mask subscription
(F1). So: press arms repeat + button-change watch; the button's CHANGE
(release) delivers 0x193; 0x193 tears down both. MOUSE LEAVE does the same
teardown (msg 6 arm 0x326fa..0x32712: [w+0x8cf]:=0xffff, [w+0x8e5]:=0,
0x56730/0x56434 with ebx=-1) — the flow map had the teardown right and the
trigger mechanism wrong.

## F4 — THE TRACK ARM IS PRESENTATION, NOT A PAGE JUMP (refutes R8's effect)

fn_0x33058 is the msg-8 (MOUSE MOVE) road. Its non-row branch 0x3313b:
    0x3313b edi = [w+0xb3] ; 0x33141 eax = [w+0x10] (right edge)
    0x33144 cmp edi,-1 ; jne 0x3314f ; 0x33149 sub eax,[w+0xbf]
    0x3314f cmp eax, cursor_x ; jbe 0x332ad      ; cursor IN THE GUTTER
    0x33158 al = [w+0x8e5] (the latch)
    0x33160 cmp eax,1 ; jle 0x3319c              ; 0/1 -> normal hover walk
    0x33165 latch>1 AND cursor left the gutter: latch:=1, fn_0x32af8(w,
            edx=-1) full redraw, 0x56730(...,ebx=0x193) + 0x56434(...,-1)
            = the same teardown as F3, then falls into the hover walk
Gutter arm 0x332ad:
    0x332ad cmp [w+0xb3],-1 ; jne 0x33317 (RET — does NOTHING if a scrollbar
            object is attached; see F5)
    0x332b8..0x332c9 midpoint = [w+0xc] + ([w+0x14]-[w+0xc])/2  (round-toward-
            zero halving via sar, verified)
    0x332d4 cmp latch,1 ; jg 0x332ec
    0x332d9..0x332e2 (latch 0/1): al = (y > mid) + 2 -> latch := 2 (upper half)
            or 3 (lower half); fn_0x32af8(w, edx=[w+0xb3]) = scrollbar redraw
    0x332ec..0x3330b (latch 2/3): crossing the midpoint re-latches (3->2 at
            0x332f9, 2->3 at 0x3330b); SAME half -> ret WITHOUT redrawing
            (0x332f3/0x33305) — that is the edge-trigger that keeps the paint
            from re-firing on every mouse-move pass.
NO message is posted anywhere in 0x332ad..0x33312. The latch's only consumer
is the painter fn_0x32af8 at 0x32b94..0x32bb5: latch>1 and ==2 -> the thumb
rect's BOTTOM edge is pulled to the trough midpoint (0x32baa), latch==3 -> its
TOP edge is (0x32bb2), then the thumb is drawn (0x32bb5 push 0x96). So the
latch shades the half of the trough the cursor sits in. THERE IS NO PAGE JUMP
IN THE VENDOR FLEET LIST. Scrolling is one-row steps only, from the press
road (F2) and the key road (R10).

## F5 — THE `[w+0xb3] == -1` GATE: the gutter road needs NO scrollbar object
(new; decides whether the gutter road is even live for STATSHIPLST)

Three sites gate on it and one site writes it:
  0x32566 (STATSHIPLST init) `[ecx+0xb3] = 0`
  0x32cf0 `cmp edx,-1; jne 0x32d10; [eax+0xb3]=0; [eax+0xaf]=0; [eax+0xb7]=edx`
          else `[eax+0xb7] = -1`
  0x32d8c `cmp [ebp+0xb3],0; jne 0x32db1; ... [ebp+0xb3] = -1;
          [ebp+0x8dd] -= [ebp+0xbf]`   (and this is the only site that also
          shrinks the row band [w+0x8dd] by [w+0xbf])
  readers: 0x3313d (track arm x-boundary), 0x332b3 (track arm gate),
  0x333b6 (PRESS gutter gate), 0x329f6 / 0x32a29 (the painter: when ==-1 the
  paint width is reduced by [w+0xbf] at 0x32a3c).
READ AS WRITTEN: -1 means "no scrollbar object bound", and when it is -1 the
window reserves [w+0xbf] px of its right edge as its OWN gutter (painter
narrows the rows by [w+0xbf] at 0x32a3c, the track boundary is
right-[w+0xbf] at 0x33149, and the press/track roads become live).
STILL OPEN: which state STATSHIPLST runs in. Needs (a) the windows.txt record
for STATSHIPLST (does it declare a scrollbar control?) and (b) the writer of
0x32cf0/0x32d8c (who calls attach/detach). [w+0xbf] is the same field the
row-body/press boundary uses (0x33334/0x33340: row body is
x < [w+0x10]-[w+0xbf] == 604 per the flow map, i.e. [w+0xbf] is the gutter
width), so the geometry the port already measured (arrows x606..635, rows
right edge 605) is consistent with the -1 state.

## F6 — CONSEQUENCES FOR THE PORT (decided this iteration)

The port's fleet scroll column is inert (t405) and its arrows step by 1 with
no repeat. Porting the vendor law therefore means:
  (1) the press target is the WHOLE gutter x >= right - gutter_width, split at
      the trough MIDPOINT (not two arrow boxes) — 0x333d5/0x332c9;
  (2) the press steps ONE ROW immediately (0x333ef self-send -> 0x327b3/
      0x32827), clamped 0 .. rowcount-visibleRows (0x327fa/0x3286e);
  (3) holding repeats with the ACCELERATING ramp p := max(floor(2p/3)-1, 0)
      starting at 30 ticks (F2), the same for both buttons (F1);
  (4) releasing the button that armed it stops the repeat (F3), as does the
      cursor LEAVING the list window (0x326fa..0x32712).
NOT ported (named, with the missing cell): the latch 2/3 trough shading —
it is pure presentation and the port draws no scrollbar thumb at all, so
there is nothing to shade; porting it requires the thumb painter fn_0x32af8
(shape ids 0x96/0x98 through fn_0x1fc34 on lib 0x9f10c) which is a separate
surface job. R8's "page-jump" is not a thing to port (F4).

## F5 RESOLVED — the `[w+0xb3] == -1` gate IS satisfied live, so the gutter
## road is the live road for STATSHIPLST

The gate reads (-1 = "no scrollbar object bound, the window owns its own
gutter") were re-read this iteration: init 0x32566 writes 0; the only writer
of -1 is 0x32d9f inside the block reached from 0x32d8c (`cmp [ebp+0xb3],0;
jne 0x32db1` -> sets -1 AND shrinks the row band `[w+0x8dd] -= [w+0xbf]`);
neither 0x32cf0 nor 0x32d8c has an E8/E9 caller or a u32 reference anywhere
in [0x14bb0,0x82bb0) (byte scan this iteration) — they are reached through an
indirect slot, so the static question "which state does the window run in"
is NOT statically decidable.
LIVE WITNESS settles it (ships.md S43, t317 run work/r1/t299-leg-20261106-012002,
4 gutter clicks at x=620 with FLEET open): the STATSHIPLST record reads
**[w+0xb3] = -1 and [w+0xbf] = 28**, and the clicks arrived as msg 8 on
STATSHIPLST's own handler (0x88828 = its msg-handler slot in the class table
at 0x88808, verified this iteration). So: gutter boundary = x1 - 28 = 632-28
= **604** (row body is x < 604 per 0x33340, gutter is x >= 604), and
fn_0x33320's 0x333b4 gate and fn_0x33058's 0x332b3 gate both PASS in the
shipped game. The port's hit map had the boundary at 605/606 from pixel
measurement of the arrow glyphs; the cited law boundary is 604.

## F7 — THE HOLD-REPEAT LAW, MEASURED (the real content of R7/R8)

TRIGGER  press in the gutter (fn_0x33320 0x333b4 arm, msg 4 or 5, same arm)
PREDICATE [w+0xb3] == -1 (F5) and x >= [w+0x10]-[w+0xbf]
EFFECT   (a) IMMEDIATE one-row step: 0x333ef/0x3340c `call [w+0xa7+8]`
         self-sends 0x191 (cursor above the trough midpoint) or 0x192 (at or
         below) — midpoint = [w+0xc] + ([w+0x14]-[w+0xc])/2, truncating
         (0x333c1..0x333d8), = 46 + 426/2 = 259 for STATSHIPLST (windows.txt
         rect 7,46..632,472).
         (b) REPEAT ARM: 0x333f2/0x3340f `push 0x1e` then fn_0x56374 installs
         a slot in the core's repeating-timer table (core+0x44ae, 16 slots,
         stride 0x16, count [core+0x460e]): +0x44ae window id, +0x44b2 msg id,
         +0x44bc PERIOD, +0x44c0 = [0xa2044] + period (0x563d4..0x56407).
         The pump fn_0x56608 (called from the frame pump at 0x5481e when
         [core+0x460e] != 0) fires when [0xa2044] >= [slot+0x12] (0x56666) and
         RE-ARMS BY ADDING THE CURRENT PERIOD (0x56638/0x5663b
         `add [esi+0x12], [esi+0xe]`) — so rewriting the period changes the
         NEXT gap, which is what the step arm does:
         (c) THE RAMP: each step arm, before stepping, looks the slot up
         (fn_0x5649c returns [slot+0x44bc], 0xffff if absent) and stores back
         `max(floor(2*p/3) - 1, 0)` — 0x327ca `lea edx,[eax*2]`, `mov ebx,3`,
         `idiv ebx`, `lea edx,[eax-1]`, `test/jge`, `xor edx,edx` on clamp,
         then fn_0x564d8 stores it. Identical code in the up arm
         (0x327ca..0x327f5) and the down arm (0x3283e..0x32869).
         Ramp from 30: 30, 19, 11, 6, 3, 1, 0, 0, ... (a period of 0 fires on
         EVERY pump pass, per 0x5666c `jb skip`).
         TICK RATE 94.7 +-0.3 ticks/s is banked (docs/re/research.md TICK LAW,
         tPF12 census) -> gaps of ~317, 201, 116, 63, 32, 11 ms then every
         main-loop pass.
         GATE on the period (fn_0x56374 0x563a5..0x563b9): `cmp [core+0x48a6],-1;
         je zero` / `cmp [core+0x48aa],-1; jne keep` — the period is zeroed iff
         [core+0x48a6] == -1 OR [core+0x48aa] == -1 (0x563b7 is the shared
         `xor ebp,ebp`). MEASURED 20/20
         banked saves (work/r1/playcap/save/41..60.sav, core obj at guest
         linear 0x2bc35c = 0x242000+0x7a35c per the pointer law, mapping
         validated by the init canary [core+0x4736] = -1 ring fill written at
         0x544d8): [core+0x48a6] = 0 and [core+0x48aa] = 0 in every slot, so
         normal play KEEPS the 30-tick period. (Mapping note: the naive
         BDA-signature base used by scripts/r1_sav_scan.py locates the CODE
         copy, not the core record; the core record needs 0x242000+D+H.)
         STEP CLAMPS: up refuses at offset 0 (0x32803 `test eax,eax; je`);
         down refuses at count - visible where visible = ([w+0x14]-[w+0xc]) /
         [w+0x8c9] pitch = 426/106 = 4 (0x3286e..0x3289c) — the port's
         kFleetVisibleRows == 4 matches.
STOP     the arming button CHANGING state. fn_0x5669c's ebx is a CHANGE-MASK
         selector, not a rate: the subscription entry stores it at
         [entry+0x4614] and the pump fn_0x56798 dispatches msg 0x193 only when
         the mask intersects the input-change flags (0x56822/0x56826 `test
         [e+0x4614], edx` where edx is built at 0x567a3..0x567d4 from
         [ds:0x484dc] left-changed -> bit 1 and [ds:0x484e0] right-changed ->
         bit 2; the same flags tMSG45GESTURE F1 named). msg 0x193's arm
         0x32786 then tears BOTH down: fn_0x56730(core, [w+0x41], ebx=0x193)
         clears the subscription (0x56768) and fn_0x56434(core, [w+0x41],
         ebx=-1, cx=-1) clears the window's timer slots (0x5646c). MOUSE LEAVE
         (msg 6 arm 0x326d6..0x32712) does the same teardown plus
         [w+0x8cf] := 0xffff and [w+0x8e5] := 0.

## F8 — THE FLOW MAP'S R7 "REPEAT RATE DIFFERS BY BUTTON" IS REFUTED

flowmap-fleetlist.md R7/F6 read the `cmp eax,5 / mov ebx,2` at 0x3342f..0x33434
as a per-button REPEAT RATE. It is the ARGUMENT to the *different* call that
follows (fn_0x5669c at 0x3344a = the change-subscription installer, ebx ->
[entry+0x4614] = which button's CHANGE delivers msg 0x193). The repeat period
is `push 0x1e` at 0x333f2 on BOTH button paths, before the branch. The repeat
rate is button-INDEPENDENT; only WHICH RELEASE CANCELS IT differs. Corrected
in the flow map this iteration.

## F9 — R8's "TRACK PAGE-JUMP" IS ALSO REFUTED (no msg in the track arm)

fn_0x33058's gutter branch 0x332ad..0x33312 posts NOTHING (no 0x56ca4, no
0x56374, no 0x5669c — the only call is fn_0x32af8, the scrollbar painter).
The latch [w+0x8e5] values 2/3 are read ONLY by that painter (0x32b94..0x32bb5:
latch 2 pulls the thumb's BOTTOM edge to the trough midpoint 0x32baa, latch 3
its TOP edge 0x32bb2) and by the latch's own edge logic (re-latch on crossing,
`ret` without repaint when the half is unchanged: 0x32f3/0x3305). So the latch
is trough-half SHADING while the cursor sits in the trough — presentation
only. Scrolling comes exclusively from the one-row steps of F7 and the key
road (msg 0x191/0x192, R10). THERE IS NO PAGE JUMP TO PORT; the latch shading
is the named residue (the port draws no thumb, so there is nothing to shade).

## F10 — GUTTER GEOMETRY, RESOLVED FROM THE BYTES + THE BANKED LIVE RECORD

Register roles in the msg handler fn_0x32664 (derived, then used consistently):
`esi = window`, `edi = msg id` (0x3266f `cmp dx,8`), `ebp = X`, `ebx = Y`
(proof: fn_0x33058 compares ebx against the ROW-TOP [w+0x8d9] at 0x33078 and
[esp] (= ebp passed as edx at 0x32720) against the ROW-RIGHT [w+0x8dd] at
0x33088).
IN-RECT GATE (0x32730..0x3274e, applies to msg 4/5/0xc): X in [[w+8],[w+0x10]]
= [7, 632] and Y in [[w+0xc],[w+0x14]] = [46, 472] — the windows.txt
STATSHIPLST rect (extracted/ascend00/windows.txt:1740-1747), inclusive both
ends (`jl`/`jg` reject only strictly outside).
ROW-BODY vs GUTTER SPLIT (0x33331..0x33342): `edx = [w+0x10] - [w+0xbf]`,
`cmp edx, ecx(X); jbe 0x333b4` -> GUTTER iff X >= 604, ROW BODY iff X < 604.
[w+0xbf] = 28 is the LIVE witness (ships.md S43, run
work/r1/t299-leg-20261106-012002: STATSHIPLST [w+0xbf] = 28, [w+0xb3] = -1),
and 632 - 28 = 604. The ROW BAND right edge agrees: 0x32cdd
`[w+0x8dd] = [w+0x10] - 1`, 0x32cdf `if ([w+0xb3] == -1) [w+0x8dd] -= [w+0xbf]`
-> 631 - 28 = 603, the same 8..603 band the tFLEETROW-BITE clip law measured.
GUTTER SPLIT (0x333c1..0x333da): midpoint = [w+0xc] + ([w+0x14]-[w+0xc])/2 with
truncating halving (sar) = 46 + 426/2 = 259; `cmp eax, ebx(Y); jbe 0x333fb` ->
Y >= 259 sends msg 0x192 (DOWN), Y <= 258 sends msg 0x191 (UP). THE GUTTER IS
ONE SPLIT COLUMN, NOT TWO ARROW BOXES: the arrow GLYPHS the port measures at
x 606..635 y 48..80 / 438..470 sit inside those two halves and are drawn by
the scrollbar painter fn_0x32af8 (shapes 0x96 thumb / 0x98 x2 arrows at
0x32b86/0x32bb5), they are not hit targets.
ROW BAND (hover) TOP/BOTTOM: 0x3319c..0x331b0 top = [w+0xc]+1 = 47, bottom =
top + pitch - 1 (0x3221a/0x3223c, pitch [w+0x8c9] = 106 written at 0x51d72),
clamped to [w+0x14]-1 = 471 -> bands 47..152, 153..258, 259..364, 365..470,
matching the banked clip law x[8,603] y[47+106i,152+106i]. NAMED DISCREPANCY
(NOT CHANGED THIS ITERATION): the port's row hit top is kFleetRowsTop = 52
(pixel-measured from the t253 dossier in t407) while the vendor's hit band
starts at 47; adopting 47 changes hover/paint alignment and deserves its own
pixel check, so only the x boundary (605 -> 603, both cited) moved here.

## PORT LANDED (2026-12-18) — what shipped
- fleetlist.h: kFleetGutterX0=604 / kFleetGutterMidY=259 / kFleetRowsRight=603;
  kFleetArrowUp/Down/kFleetScrollCol DELETED (glyph rects kept as
  kFleetArrowGlyph* explicitly PRESENTATION-only); FleetRepeat slot +
  fleetNextRepeatTicks (0x327ca..0x327e4 ramp) + fleetRepeatPeriodMs
  (94.7 t/s) + Arm/Cancel/Fire (fire re-arms by ADDING the rewritten period,
  0x5663b; period 0 fires every pass, never self-stops; -1 = disarmed
  sentinel kept distinct from the firing 0).
- fleetlist.cpp fleetHitFor: gutter split replaces the glyph-box hit map.
- ui.cpp: LEFT press arms dir by gutter half (button 1), RIGHT press arms
  (button 2) via the same law; MOUSEBUTTONUP cancels by button; MOUSEMOTION
  outside the STATSHIPLST rect 7,46..632,472 cancels (msg 6 arm 0x326d6);
  screen-leave cancels; pump in the main loop fires on the ~16 ms paint grid
  (port cadence floor — named simplification vs the vendor's ~34 ms tick
  pump).
- tests: test_fleetgutter_tfleetlistr8.cpp P1..P5 (hit map, ramp law incl.
  the -1, button-independent start period, pump ramp + period-0 keeps firing,
  per-button cancel + leave-cancel); test_fleetlist_t407 geometry pins moved
  to the measured boundaries. Suite: 1043 tests, 0 failed.
- scripts/tFLEETLISTR8_mutate.sh: 7 mutants (boundary 606, split off-by-one,
  ramp without -1, R7 double-period, period-0-stops, any-release-cancels,
  re-arm-before-rewrite). LESSON: the script restores from cp copies, NEVER
  `git checkout --` (an earlier version of this script wiped the
  uncommitted feature edits with exactly that).
- Named port seams: single repeat slot (vendor would run one timer per
  simultaneously-held button); paint-grid cadence floor; vendor row-band top
  47 vs port kFleetRowsTop 52 left untouched (pixel question, noted above).
