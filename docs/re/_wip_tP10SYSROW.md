# _wip_tP10SYSROW.md — SYSTEM-VIEW PLANET ROW -> PLANET SCREEN (TRIGGER hunt)

Task: STATE.md NEXT tP10-SYSVIEW-remnant (d) — "I'm unable to double-click
other planets in the system and view them (pull up the planet screen for
them)" (D-ADJ playtest-10 note 4, docs/DECISIONS.md:1703). D46 discipline:
establish the vendor TRIGGER -> PREDICATE chain before porting anything.

## F0 — SITTING CHECK
work/r1/playcap/live-timeline.jsonl mtime 2026-12-24 01:25:34, 521,342 lines,
12,609,433,278 bytes; last commit f4f14c8d 2026-12-25 01:23:32. The timeline
predates the last iteration's commit, so no new sitting happened: r1_t85g_sitting.py
is NOT owed and the assignment stands.

## F1 — TOOLING: the restored image CANNOT disassemble this region; the save's
## runtime bytes can, and jump-table displacements need the +H bias.
`work/ascend_restored.bin` at 0x16741 disassembles to garbage (`ficomp dword
[ebx+0x1d]`) while the SAVE's runtime bytes at the same file offset decode
cleanly (`push ebx / push ecx / ... sub esp,0x384`) — BLOCKED.md tNOTATION-1
defect (a) confirmed at a NEW site (140 differing bytes in 0x16000..0x17000;
21,258 across the whole code span 0x14bb0..0x82bb0, save 49.sav).
NEW PITFALL FOUND THIS ITERATION (extends tNOTATION-1, which only covered
DATA immediates): an indirect-jump TABLE DISPLACEMENT is a GUEST ADDRESS, and
the save blob index of guest address g is g + H (H = the BDA header shift),
NOT g. Reading the 0x16782 table blob-indexed-as-guest gives
{0xa5002bf3, 0xa5a5a5a5, ...} garbage; reading it at blob index 0x1d5b94+H
gives the four real arm addresses. Conversely a code address v found IN the
blob maps back to file offset v - P0 - H.
Instrument: scripts/tP10SYSROW_decode.py (modes disasm/words/bytes/callers;
resolves `jmp dword cs:[eax*4+disp]` tables automatically and prints each arm
as a file offset). H=0x88 P0=0x1bf450 for save 49.sav (derived, not hard-coded).

## F2 — THE SYSTEM-VIEW LIST WINDOW'S MESSAGE HANDLER IS THE SHARED TYPE-10
## CLASS HANDLER, SO THE ROW PRESS EMITS 0x1c01 TO ITS PARENT (inferred from
## class law + the fleet-list flow map; the BatControlWnd arm is F3).
docs/re/_wip_tSHIPYARD4b.md F1/F2: TYPE-10 windows install class table 0x88820
whose MSG slot is fn_0x32664. BatListWnd is TYPE 10 PARENT BatControlWnd
(docs/re/_wip_t296.md:58, rect 474,142-632,394) — the same class as
STATSHIPLST. docs/re/flowmap-fleetlist.md row R4: for STATSHIPLST, msg 4
(left press) inside the row rect -> fn_0x32664 0x328e0 arm -> in-rect test
0x32730..0x3274e -> 0x32754 (msg != 0xc) -> fn_0x33320, whose gates are
0x33340 (X < [w+0x10]-[w+0xbf]), 0x3334d (hover row != -1), 0x33356
([0x9f100]==0), and whose EFFECT is fn_0x56ca4 POSTING 0x1c01 to the window in
[w+0x63] (the PARENT's registry slot) carrying ecx = the hover row and the
pushed msg id. FLEETWND then kind-dispatches at 0x52059 (byte [rec+0x58]).
So the system view's planet row should already be emitting 0x1c01 at
BatControlWnd on a single press; what BatControlWnd DOES with it is F3.

## F3 — NEXT: BatControlWnd's message handler and its 0x1c01 arm.
Known shape (docs/re/_wip_tSYS2DETAIL.md F5/F3b): fn 0x16754 (the "0x16741"
fn — real prologue 0x16754, the docs' 0x16741 is the image's corrupted
disasm start) is a PANEL-MODE repaint dispatched on BYTE[esi+0xb9]-1 through
the 4-entry table at guest 0x1d5b94 = file arms {1:0x16702, 2:0x1683e,
3:0x16a32, 4:0x16b8f} (measured this iteration from save runtime bytes; the
image's table at file 0x1b94 reads 0x70001/0x980208c3 garbage). The MESSAGE
dispatcher is the 0x15xxx family (writers of [win+0xb9]: 0x15b1e=2,
0x15b48=3, 0x15b51=1, 0x15842=1, 0x1584b=4; "message-arg dispatcher at
0x15b72 maps arg2->mode3, arg3->mode2").

## F4 — THE BatControlWnd MESSAGE HANDLER IS fn 0x156d4 AND THE 0x1c01 ARM DOES
## NOT OPEN THE PLANET SCREEN: IT POSTS MSG 0x51 TO BatModeWnd. (A1 ANSWERED,
## all addresses measured this iteration from save 49.sav runtime bytes with
## scripts/tP10SYSROW2_lin.py; ROLE tags per D46.)
Instrument note: scripts/tP10SYSROW2_lin.py = bounded LINEAR disasm over the
save's runtime code bytes (the recursive descsent in tP10SYSROW_decode.py
explodes on these switch bodies). BIAS CORRECTION to F1: a jump-table ENTRY
value converts to a code address as `v - P0`, NOT `v - P0 - H`. Proof: the
0x15ebf table at guest 0x1d4b04 reads {0x1d5349,0x1d543d,0x1d55d1,0x1d5349,
0x1d569d,0x1d5635}; minus P0 gives {0x15ef9,0x15fed,0x16181,0x15ef9,0x1624d,
0x161e5} which lands exactly on t331's independently-cited arm 0x15fed; minus
P0-H lands 0x88 early on mid-instruction bytes. (F1's bias claim holds for the
TABLE BLOB index — read the blob at guest+H — but the entry VALUES need only
-P0. scripts/tP10SYSROW_decode.py:jump_table() applies the wrong second bias
and its fileoff column is 0x88 low; do not trust it, use tP10SYSROW2_lin.py.)

### Handler shape (TRIGGER edge)
fn 0x156d4 = BatControlWnd msg handler (PREDICATE+RESOLVER dispatcher).
Entry ABI 0x156dd-0x156e8: eax=window->ebp, edx(msg)->edi then movsx edx,di,
ecx->esi, ebx spilled to [esp+0x84]. Dispatch tree 0x156ec..0x15735:
  cmp dx,0x327 / 0x32b / 0x32d / **0x1c01** / 0x1c02, else tail-call fn 0x336b4
  (0x15749). **dx == 0x1c01 -> 0x15ebf. dx == 0x1c02 -> 0x1625c.**
So 0x1c01 is a FIRST-CLASS arm of this handler, not a fallthrough.

### The 0x1c01 arm (0x15ebf), gate then panel-mode dispatch
  0x15ebf mov eax,[ebp+0xbb]           ; the BatModeWnd window record
  0x15ec5 cmp byte [eax+0xb7],4 / je 0x1589b     ; PREDICATE: mode must not be 4
  0x15ed2 al = [ebp+0xb9] (panel mode); 0xbf=0; dec al; cmp al,3; ja 0x15b39(ret -1)
  0x15ef1 jmp dword cs:[eax*4+0x1d4b04]  ; RAM jump table (t331 cited member)
            arms: mode1->0x15ef9  mode2->0x15fed  mode3->0x16181  mode0->0x15ef9
(the panel-mode REPAINT table 0x1d5b94 in F3 is a different table; the
0x1c01 DISPATCH table is 0x1d4b04.)

### MODE-2 ARM 0x15fed = THE PLANET-ROW PATH (PREDICATE chain, measured)
  0x15fef bx = [esp+0x84]              ; = the ROW INDEX the list posted in ebx
  0x15fff call 0x32f34(list=[ebp+0xb5], edx=row) ; jne 0x15b39 -> row INVALID, ret -1
  0x1600c call 0x32fa4(list, edx=row) -> esi = row record; 0x1601d cmp byte[esi],0xff
        je 0x16022 (assert 0x39c)
  0x16033 eax = cl*0x6a + 0x2b850c     ; PLANET RECORD, stride 0x6a, base DS 0x7650c
  0x1603e dx  = [planet+0x33]          ; the t248 owner word
  0x16044 and dl,0x80 / test / jne 0x15b39   ; PREDICATE: owner bit 0x80 -> NO-OP
  0x16058 and dl,0x20 / test / je 0x16076    ; bit 0x20 set -> call 0x49e78([ebp+0xac],
                                             rowrec) then jmp 0x16162 (SELF-RELAY 0x1c01)
  0x16083 al  = [planet+0x33] & 0x40 / test / je 0x16147  ; PREDICATE: bit 0x40
  0x16147 POST: ebx=0x51 ; edx=[ebp+0xbb]->[edx+0x41] (slot id) ; ecx=0 ; push edx
        eax=0x2bc35c (window manager) ; 0x1615d call 0x56ca4   ; RESOLVER-POST
  0x16162 shared tail: mov edx,0x1c01; eax=ebp; call [ebx+0xc]  ; SELF-RELAY (t332 S4)
Arm 0x16181 (mode 3) is the same shape with 0x161b1 [ebp+0xb0]=2 and posts
ebx=0x51 at 0x161c5; arm 0x15f96 (mode 1/0, esi!=4) is a DIFFERENT path
(0x32fa4 -> 0x17694 -> 0x1ca38 -> 0x1d7dc, no post).

### THE ABI FACT THAT INVALIDATES THE t321 SENDER CENSUS (A2 lead)
fn 0x56ca4 (the poster, 0x56ca4..0x56cdf): `mov edi,ebx` (msg id), `mov ebx,ecx`
(param), indexes the window registry at [mgr+0x4226]>>16, then
`movsx edx,di; call [esi+8]` — i.e. **the caller passes the MESSAGE ID IN EBX
and the param in ECX/stack**; EDX is the target SLOT ID only.
Consequence: REFUTED-ROUTES t321 clause (2) "MSG-0x50 HAS NO SENDER OUTSIDE
fn 0x1aef8 — whole-image `mov edx,0x50` census = 3 sites" censused the WRONG
REGISTER. Every 0x56ca4-style post of msg 0x50 would read `mov ebx,0x50`.
That clause's negative is therefore NOT a negative about posts; it is only a
negative about direct edx-form dispatches. The 0x50 sender question is RE-OPENED
on correct-register evidence (this is a correction of a refuted route by a
measurement of the calling convention, not a re-run of a dead battery).
Note t332 S4 already states the self-relay at 0x16162 uses edx — that one IS an
edx-form direct class-table call, so both forms exist; the census must cover both.

## F5 — F2'S PARENT IDENTIFICATION IS WRONG, AND THE CORRECTION IS MEASURED:
## THE SYSTEM-VIEW PLANET LIST IS STATPLANLST, AND ITS PARENT'S HANDLER IS
## fn 0x51834 (STATUSWND), NOT fn 0x156d4 (BatControlWnd).
windows.txt (work/r1/game/windows.txt:1018..1052): STATUSWND TYPE 16 PARENT
NONE STATE `1 10` rect 7,7-632,472; child STATPLANLST TYPE 10 PARENT STATUSWND
STATE `1 10` rect 7,46-632,472 SHAPEFRAME 7 HELPINDEX statwnd. That IS the
system-view planet list. BatControlWnd/BatListWnd/BatModeWnd are the STATE `1 16`
BATTLE-MAP family (t332 clause (2) already proved STATE 1 16 never appears in
captured campaign sessions) — so F3/F4's BatControlWnd chain is the battle-map
item list, NOT the playtest complaint's surface. F4's work stands as battle-map
documentation but is NOT the DCLICK answer.

### WINDOW-RECORD CLASS LAW (measured this iteration, save 49.sav, member addr
### = guest + H, H=0x88; magic 0x12345678 at rec+0 verified on all six):
[rec+0xa7] IS THE CLASS TABLE POINTER (runtime, already rebased — read it
directly, no bias). Measured:
  STATUSWND     rec 0xfd9fbc slot[+0x41]=54  [rec+0xa7]=0x247fc0 -> msg fn 0x51834
  STATPLANLST   rec 0xfda074 slot[+0x41]=55  [rec+0xa7]=0x247c70 -> msg fn 0x32664
  STATSHIPLST   rec 0xfe7b48 slot[+0x41]=96  [rec+0xa7]=0x247c70 -> msg fn 0x32664
  PLANLIST      rec 0xfe689c slot[+0x41]=82  [rec+0xa7]=0x247c70 -> msg fn 0x32664
  BatListWnd    rec 0xfdbfc8 slot[+0x41]=62  [rec+0xa7]=0x247c70 -> msg fn 0x32664
  BatControlWnd rec 0xfdbebc slot[+0x41]=61  [rec+0xa7]=0x247850 -> msg fn 0x156d4
So the planet list and the fleet list and the planet-alloc list are ALL the same
TYPE-10 class (table 0x247c70, msg slot fn 0x32664) — they differ only by parent.
The class table is installed at ctor time by `mov dword [reg+0xa7], imm32`
(59 such sites in the code span; 0x324e0/0x32513 store 0x247c70, 0x1561c/0x15654
store 0x247850).
NOTE vs t339 clause (3): "window records are NOT in the save image AT ALL" is
TRUE ONLY of the t299-leg corpus. In playcap/save/49.sav the records ARE
resident at 0xfdxxxx/0xfexxxx guest (member +0x88) with magic 0x12345678 at
rec+0 and the name at rec+0x20... measured above. Do not re-derive and do not
re-claim "records absent" for playcap saves.

### CONSEQUENCE FOR THE TRIGGER HUNT (A1, corrected)
The chain to answer is: STATPLANLST row press -> class handler fn 0x32664
(msg 4 / msg 0xc in-rect test) -> fn 0x33320 -> fn 0x56ca4 POSTS msg 0x1c01 to
[w+0x63] = 54 = STATUSWND -> STATUSWND's msg handler fn 0x51834, 0x1c01 branch.
(REFUTED-ROUTES:669 already records "the fn-0x51834 msg-0x1c01 branch selects on
screen-X>150" — that branch is the target, and it is a SIBLING of the FLEETWND
handler fn 0x51cc4 (tables 0x247fc0 vs 0x247fa8), which is why the t310-t322
fleet captures kept landing on the wrong window.)

## F6 — THE TRIGGER CHAIN IS CLOSED AT MEASUREMENT. STATUSWND's msg-0x1c01 arm
## AT 0x51a67 IS THE PLANET-SYSTEM SCREEN OPENER. (A1 + A2 answered; A3 below.)
### TRIGGER (input edge)
STATPLANLST (TYPE 10, class table 0x247c70, msg slot fn 0x32664, parent slot 54
= STATUSWND) receives the mouse msg; its in-rect row test calls fn 0x33320,
which posts **msg 0x1c01 with param = the hover row index** to [w+0x63] = 54
via fn 0x56ca4 (the post ABI: EBX=msg id, ECX/stack=param, EDX=target slot id;
fn 0x56ca4 0x56ca8 `mov edi,ebx` / 0x56caa `mov ebx,ecx` / 0x56cda `call [esi+8]`).
### PREDICATE (fn 0x51834 = STATUSWND msg handler, class table 0x247fc0)
ABI 0x5183a-0x51844: eax->ebp, msg dx->[esp+8], ebx->[esp], ecx->[esp+4].
Dispatch 0x51848: cmp dx,2 / 0x1c01 -> **0x51a67**; everything else tail-calls
fn 0x336b4 (0x51873).
The child ref is lazily bound BY NAME at 0x5188d..0x5189c:
  fn 0x56d1c(mgr=DS 0x7a35c, "STATPLANLST" @DS 0x2abe) -> [ebp+0xab].
  (String verified in the save: member 0x244abe == "STATPLANLST\0..\\status.cp",
  and the assert string 0x244aca == "..\\status.cpp" — the assert at 0x518a6
  0x1cb fires if the lookup fails.)
### THE 0x1c01 ARM 0x51a67 (PREDICATE + RESOLVER, measured verbatim)
  0x51a67 edx=0; eax=[ebp+0xab] (the STATPLANLST child)
  0x51a6f dx = [esp]  (= the posted param = hover row index)
  0x51a73 call 0x32fa4            -> eax = the list ROW RECORD for that row
  0x51a78 cmp dword [DS 0x484ec], 0x96   ; **THE PREDICATE: 150**
  0x51a82 jle 0x51aa1
  ---- TAKEN ([DS 0x484ec] > 150):
  0x51a84 ecx=1 ; 0x51a89 **ebx=0x11** ; 0x51a8e **[DS 0x43508] = row record**
  0x51a9a call fn 0x56ad4(mgr, edx=1, msg=0x11)
  ---- NOT TAKEN (<= 150):
  0x51aa1 edx = [rowrec+0xa] >> 16        ; the row's STAR INDEX
  0x51aa7 lea eax,[edx*4]; 0x51ab3 sub eax,edx; 0x51aba shl eax,5   => idx*96
  0x51ab5 edx = 0x255bc5 (= DS 0x13bc5, the STAR TABLE base, stride 96 — the
          t248 star-table law) + idx*96   -> the STAR RECORD
  0x51abd ebx=0x10 ; 0x51ac9 **[DS 0x43504] = star record pointer**
  0x51ad1 call fn 0x56ad4(mgr, edx=1, msg=0x10)
  ---- COMMON TAIL 0x51ad6:
  0x51ad6 [ebp+0xaf] = word [[ebp+0xab]+0x8cd]   (STATUSWND mirrors the list's
          hover row into its own +0xaf)
So DAT_43504 (star record) / DAT_43508 (row record) — the two DATs the whole
t306..t322 OQ-019 hunt chased as "the destination store" — HAVE A SECOND,
CAMPAIGN-REACHABLE WRITER, and it is the STATUSWND list-row handler.

## F7 — THE TWO BRANCHES ARE STAR-SCREEN vs PLANET-SCREEN, GATED ON MOUSE X,
## AND THE EFFECT IS AN ENQUEUED SCREEN-EVENT (0x10 / 0x11), NOT A DIRECT OPEN.
### The predicate datum is the MOUSE X (measured, not assumed)
DS+0x484ec (guest 0x28a4ec) is written at 0x2a786 together with DS+0x484f0
(0x2a78f) and DS+0x484e8 (reset to -1 on change, 0; set to 0 when x AND y are
both unchanged) — the classic (x, y, same-position-counter) mouse tracker. The
same datum is compared against the SAME constant 150 at 0x505cd
(`cmp dword [0x28a4ec],0x96`) inside a layout routine that swaps two rect
fields (0xa8/0xb4 of a stack struct) between 0xf3 and a computed value — i.e.
150 is the layout split between the two halves of the status screen.
So 0x51a78's `cmp [DS 0x484ec], 0x96 / jle` is "is the mouse in the RIGHT half
(x > 150)". REFUTED-ROUTES:669 ("the fn-0x51834 msg-0x1c01 branch selects on
screen-X>150") is now MEASURED, not inferred, and its two arms are named below.
### The effect datum pair
  DAT 0x43504 (guest 0x285504) = the selected STAR record pointer
      (0x51ac9 store = DS 0x13bc5 + (rowrec[+0xa]>>16)*96 — the t248 star table,
      stride 96; rowrec+0xa>>16 = the row's star index)
  DAT 0x43508 (guest 0x285508) = the selected PLANET ROW record pointer
      (0x51a8e store = the fn 0x32fa4 row record for the hover row)
Writer census (scripts/tP10SYSROW2_xref.py, whole code span, disp-form refs):
  DAT_43504 STORES: 0x28ec2, 0x28ef6, 0x36b01, **0x51ac9 (STATUSWND 0x1c01 arm,
  NEW — never before credited)**, 0x52003 (FLEETWND), 0x55c52, 0x55d35.
  DAT_43508 STORES: 0x1b5e6, 0x1baa7 (the two BatModeWnd legs the whole
  t306..t322 hunt chased and could never wake), plus 0x3a8xx/0x3bxxx readers.
  The t306..t322 conclusion "publication is reachable ONLY via batcon
  msg-0x1c01 legs" was wrong because BatControlWnd/BatModeWnd are the BATTLE-MAP
  family (STATE 1 16, never active in campaign play) — the campaign-reachable
  writer is STATUSWND's arm at 0x51a67.
### fn 0x56ad4 IS AN ENQUEUE, NOT A DIRECT WINDOW POST (measured 0x56ad4..0x56b55)
  eax = mgr (DS 0x7a35c); idx = [mgr+0x44aa]>>16, ASSERTED == 0x20 (assert 0x9aa
  @DS 0x2eea); entry = 10 bytes at [mgr + idx*10 + 0x422c]:
  WORD arg1 @+0x422c, DWORD msg-id @+0x422e, DWORD arg2 @+0x4232;
  then `inc word [mgr+0x44ac]` (queue count).
  Contrast fn 0x56ca4 (the window-slot post used by fn 0x33320 and by the
  BatControlWnd arms): indexes [mgr+0x4226]>>16 entries of 6 and calls the
  TARGET WINDOW's class-table msg slot [w+0xa7]+8 directly.
  So STATUSWND's row press does NOT post a msg to a window — it enqueues a
  SCREEN EVENT (id 0x10 = star/system screen for DAT_43504, id 0x11 = planet
  screen for DAT_43508) with arg1=1, arg2=1.
### CHAIN AS MEASURED (the DCLICK answer, TRIGGER -> PREDICATE -> RESOLVER)
  TRIGGER    STATPLANLST (TYPE 10, class table 0x247c70, msg fn 0x32664) row
             press -> in-rect test 0x32730..0x3274e -> fn 0x33320 ->
             fn 0x56ca4 posts msg 0x1c01, param = hover row, to slot 54.
  PREDICATE  STATUSWND msg handler fn 0x51834 arm 0x51a67 (msg 0x1c01 ONLY —
             msg 4/0xc fall through to fn 0x336b4 at 0x51873):
             rowrec = fn 0x32fa4(STATPLANLST, param);
             if MOUSE X (DS 0x484ec) > 150 -> PLANET branch (DAT_43508 = rowrec,
             event 0x11); else -> STAR branch (DAT_43504 = star table +
             (rowrec[+0xa]>>16)*96, event 0x10).
  RESOLVER   fn 0x56ad4 enqueue of event 0x10 / 0x11 (arg1=1, arg2=1), then
             0x51ad6 mirrors [STATPLANLST+0x8cd] into [STATUSWND+0xaf].
  PRESENTATION the event consumer (screen switch) — see F8.
NOTE ON "DOUBLE"-CLICK: the vendor trigger is a SINGLE row press (msg 4 ->
fn 0x33320), and the star-vs-planet choice is the MOUSE-X HALF-SCREEN test, not
a click count. There is no tick/timer compare anywhere in the 0x32664/0x32664->
0x33320 path, and none in fn 0x51834 (A3 answered NEGATIVE for this chain: the
"double-click" in the user's complaint maps to the two-half semantics, not to a
double-click interval).

## F8 — CORRECTION TO F7'S LAST STEP: fn 0x56ad4 IS A WINDOW-MSG POST THROUGH
## THE RUNTIME MSG-ROUTE TABLE, NOT A "SCREEN EVENT QUEUE". (measured)
fn 0x56ad4 (the STATUSWND arm's effect) writes a 10-byte entry {WORD code,
DWORD msg-id, DWORD param} into a 32-deep FIFO at [mgr+0x422c] (idx =
[mgr+0x44aa]>>16, asserted < 0x20 via assert 0x9aa @DS 0x2eea), and `inc word
[mgr+0x44ac]` = count. The SINGLE consumer is fn 0x55df1 (0x55e02 copies the
320-byte FIFO to [mgr+0x436c], zeroes the count, loops entries):
  0x55e77 `cmp dx,8 / ja 0x56336` — dx is the entry's WORD code, NOT the msg id;
  ids > 8 fall through 0x56336 (a non-fatal trace call 0x2a428 that FALLS
  THROUGH to the loop-continue at 0x56347) — so the code field is a small kind.
  Code 1 arm 0x55e8e: ebx = (param==0 ? 0 : -1); edx = entry msg-id ( ecx);
  call fn 0x56e10.
fn 0x56e10 IS THE ROUTED WINDOW-MSG DELIVERY: bounds-checks id 0..0x1f, indexes
the MSG-ROUTE TABLE at [mgr + id*142 + 0x3064] (stride 142 measured from
0x56e81 `lea eax,[ebx*8]; add; shl 3; sub` = 71i, then `*2` = 142i), and
delivers to the window registered for that msg id.
STATUSWND's arm posts CODE 1 with msg id **0x10** (star branch) / **0x11**
(planet branch), param 1. So the port target is: "which window is registered
for msg 0x10 / 0x11". The route table is RUNTIME-REBUILT — read at member
mgr+0x3064 in save 49.sav it is ALL ZERO for ids 0..0x21 (consistent with
t316 clause (1): the registry is not persisted). So the registrant must be
found statically, not from a save.

## F9 — THE PREDICATE DATUM IS NOT THE LIVE MOUSE X. (negative, corrects F7)
DS+0x484ec / DS+0x484f0 read (320, 240) in 20/20 playcap saves — the 320x240
SCREEN RESOLUTION, not a cursor position (a cursor would vary save to save).
The 0x2a76a..0x2a79c writer stores a (x,y) pair with a same-position counter at
DS+0x484e8, and 0x59ac4/0x59ad0 rewrite it from a stack value, so the datum IS
a position that is being fed the resolution in these captures. The 150 constant
is the same 150 the layout routine at 0x505cd uses to swap two rect fields
(0xa8/0xb4 <-> 0xf3), i.e. a HALF-WIDTH split of 320.
STATUS: the split is MEASURED (compare [DS 0x484ec] > 150 selects the planet
branch, <= 150 the star branch) but WHICH coordinate it is remains UNVERIFIED
(the captures froze it at the resolution constant). Do NOT port it as "mouse X"
without a live witness; the honest port statement is "the >150 datum at
DS+0x484ec selects planet-vs-star".

## F10 — THE POSTED MSG IDS AND THEIR BOOT-TIME ROUTE ARE MEASURED; THE LAST
## SEAM (what msg 0x10/0x11 opens) IS THE NEXT ROW, NOT ANSWERED HERE.
### The two post sites (both inside the STATUSWND 0x1c01 arm, measured F6/F7)
  0x51a89/0x51a9a  ebx=0x11, DAT_43508 = row record, call fn 0x56ad4  (the >150 branch)
  0x51abd/0x51ad1  ebx=0x10, DAT_43504 = star record, call fn 0x56ad4 (the <=150 branch)
fn 0x56ad4 ABI (measured 0x56ad4..0x56b55): EDX = WORD code, EBX = msg id,
ECX = param; entry = {WORD code @ mgr+idx*10+0x422c, DWORD msgid @ +0x422e,
DWORD param @ +0x4232}, idx = [mgr+0x44aa]>>16 (asserted < 0x20), count
inc @ mgr+0x44ac. So STATUSWND posts {code 1, msgid 0x11, param 1} or
{code 1, msgid 0x10, param 1}.
### The consumer and the route table (measured)
fn 0x55df1 is the SOLE consumer of that FIFO (0x55e02 copies 320 bytes from
mgr+0x422c to mgr+0x436c, zeroes the count, loops): entry code word must be
<= 8 (0x55e77 `cmp dx,8 / ja 0x56336`, and 0x56336 is a non-fatal trace call
that falls through to the loop continue at 0x56347). Code 1 -> 0x55e8e ->
fn 0x56e10(mgr, edx=msgid, ebx = (param==0 ? 0 : -1)).
fn 0x56e10 (0x56e10..0x56ee5): bounds-checks msgid 0..0x1f (assert 0xa90 @DS
0x2f06), then indexes a 32-entry MSG-ROUTE TABLE at [mgr + id*142 + 0x3064]
(stride 142 = 71i via lea/shl/sub then *2), and calls the per-entry handler
installed at +0x30f0 with edx = pointer to the entry's id word (+0x3066).
### BOOT REGISTRATION (measured, the whole census — 16 sites, all in fn 0x2157a..0x216ba)
Setters: fn 0x57464 writes [mgr+id*142+0x30ec]; fn 0x57484 writes [mgr+id*142+
0x30f0]. Whole-code-span call census: fn 0x57464 has EXACTLY 16 callers,
fn 0x57484 exactly 1, ALL inside the boot-init block 0x2157a..0x216ba:
  msgid 1 -> 0x57484 handler 0x5a20c? NO: 0x215a2 registers msgid 1 -> handler
  0x26670 in slot +0x30f0; msgids {1,2,3,4,7,8,9,0xa,0xc,0xd,0xe,0xf,0x10,0x12,
  0x14} -> handler 0x5a20c in slot +0x30ec (the fn 0x56fdb dispatcher's slot).
  0x11 IS NOT REGISTERED ANYWHERE. (Handler 0x5a20c measured 0x5a20c..0x5a242:
  it loops the window array at [mgr+0x3000] step 12 and calls
  [win class-table + 0x14] for each — a broadcast to every window's 5th slot.)
OPEN SEAM (honest, do not paper over): fn 0x56e10 (the code-1 consumer) reads
slot +0x30f0, where only msgid 1 is registered, and asserts "no handler" at
0x56e9e for an unregistered id. So either (a) msg 0x10/0x11 is consumed by the
OTHER dispatcher (fn 0x56fdb/0x56ff0 reads +0x30ec, where 0x10 IS registered ->
0x5a20c broadcast), or (b) the route table is filled at RUNTIME by a path this
static census cannot see. THE SCREEN-OPENER STEP IS NOT YET MEASURED — the row
ends here; the port row must not assume it.

## F11 — THE QUEUE-CONSUMER WIRING, AND THE ONE SEAM THAT REMAINS (A3 ANSWERED)
fn 0x55df1 (the FIFO consumer) has ZERO E8 callers and NO pointer is stored to it
anywhere in the 0x14bb0..0x82bb0 code span NOR anywhere in the save blob
(measured: pointer-value census for fn 0x56fdb / 0x56e10 / 0x56b5c / 0x56ca4 /
0x56ad4 = 0 occurrences in both). It is reached from outside the scanned span
(the main loop lives below 0x14bb0) — do NOT re-run this census expecting a
caller; the negative is measured, not a search failure.
CONSUMER SHAPE (measured 0x55e4d..0x55e8e): entry code word `dx` indexes a
9-arm table at guest 0x215220 (blob index +H): code 0->0x56347 (no-op),
1->0x55e8e, 2->0x55ebe, 3->0x55ead, 4->0x55fcb, 5->0x5630f, 6->0x56324,
7->0x55ecb, 8->0x55f93; code > 8 -> 0x56336 (trace call, falls through).
Code 1 arm 0x55e8e: ebx = (param==0 ? 0 : -1), edx = msg id -> fn 0x56e10, the
route-table dispatcher (slot +0x30f0; the OTHER dispatcher 0x56fdb reads slot
+0x30ec). BOOT REGISTRATION (fn 0x2157a..0x216ba, whole-span census: fn 0x57464
has EXACTLY 16 callers, fn 0x57484 exactly 1): slot +0x30ec gets handler
0x5a20c (a broadcast to every window's class-table slot +0x14) for msg ids
{1,2,3,4,7,8,9,0xa,0xc,0xd,0xe,0xf,0x10,0x12,0x14} and slot +0x30f0 gets
0x26670 for msg id 1 ONLY.
THE SEAM, STATED HONESTLY: msg 0x11 is registered NOWHERE, and msg 0x10 is
registered only in the slot the code-1 dispatcher does not read. So the step
"posted msg 0x10/0x11 -> the screen actually opens" is NOT MEASURED. Two
candidates, both unproven: (a) the route table is filled per-session by a path
outside the static census (the registry is runtime-rebuilt — t316 clause (1));
(b) 0x56e10's +0x30f0 slot read is fed by a registration site the static span
misses. DO NOT PORT THE SCREEN SWITCH ON THIS.
CORROBORATION THAT 0x10/0x11 ARE SCREEN IDS (not proof): windows.txt STATE-line
second field takes {0,1,2,3,6,7,8,9,10,12,13,14,16,17,18,20}; the registered id
set {1,2,3,4,7,8,9,10,12,13,14,15,16,18,20} overlaps it on 13 of 15 with only
4 and 15 extra, and 0/6/17 missing. State 10 = STATUSWND/STATPLANLST, 17 =
PLANETALLOC family, 16 = the battle family, 18 = FLEETWND. The overlap is
consistent with "msg id == target screen id" but 17 being unregistered is
unexplained, so it stays [inferred], not [verified].

## A3 ANSWER — THE "DOUBLE-CLICK" IS NOT A CLICK COUNT
No tick/timer compare exists anywhere on the measured path: fn 0x32664 (list msg
handler), fn 0x33320 (the 0x1c01 poster), fn 0x51834 (STATUSWND handler) and the
0x51a67 arm contain NO timer/tick read. The vendor's two-outcome behaviour comes
from the `cmp dword [DS 0x484ec], 0x96` SPLIT (0x51a78), not from click timing.
The datum's identity is UNVERIFIED (F9): it reads (320,240) = the resolution
constant in 20/20 playcap saves, so it is a position that these captures froze;
the same 150 constant is the half-width split the layout code at 0x505cd uses.
DO NOT PORT "double-click" and do NOT port "mouse X > 150" as if measured.

## WHAT THE PORT MAY AND MAY NOT DO (D46 verdict for tP10-SYSROW-DCLICK-B)
ESTABLISHED TRIGGER->PREDICATE (portable): a row press in the system-view planet
list (TYPE-10 class fn 0x32664, in-rect test 0x32730..0x3274e) posts msg 0x1c01
with the row index to the parent STATUSWND (slot 54), whose handler 0x51834 arm
0x51a67 resolves the row to EITHER a star record (star table DS 0x13bc5 +
(rowrec[+0xa]>>16)*96 -> DAT 0x43504) OR a planet row record (-> DAT 0x43508)
under the [DS 0x484ec] > 150 split, and posts msg 0x10 / 0x11.
BLOCKED (write "TRIGGER: UNKNOWN" per D46): the consumer that turns msg 0x10 /
0x11 into the screen change. Until it is measured, the port may implement
SELECT (set the selected star/planet datum) but must NOT invent the screen
transition.

## F12 — CORRECTIONS + ONE LIVE-DATA OBSERVATION ON F11 (so the next session
## does not re-litigate them).
(1) The F11 "no pointer to fn 0x55df1/0x56e10/0x56fdb/0x56ad4/0x56ca4 anywhere"
negative was FIRST computed with the WRONG pointer bias (P0+H+addr). Re-run with
the CORRECT code-pointer bias from F4 (guest = P0 + code_addr, NO +H): still
ZERO occurrences across the whole save blob for all five functions, AND zero
E8/E9 callers in the region below CODE_LO (0x1000..0x14bb0). The negative
stands, now measured under both biases. These entry points are reached only
through the class-table/vtable indirection or from the sub-0x14bb0 main loop,
never by an address-taken reference in the save image.
(2) QUEUE STATE IN A QUIESCENT SAVE: mgr+0x44aa (write idx) = 0 and mgr+0x44ac
(count) = 0 in saves 49..60, while mgr+0x4226 (the fn 0x56ca4 slot-table index)
= 0x12 (18 registered windows) in 55..60 and 0 in 49.sav. So the FIFO is empty
between events and the window-slot table is runtime-populated — consistent with
t316 clause (1) (registry rebuilt per session, not persisted). A LIVE capture is
the only way to see a 0x10/0x11 entry in flight; that is the recommended shape
for the next row (arm 0x51a67 / 0x56ad4 / 0x56e10 / the 0x215220 code-1 arm).
(3) DO NOT re-derive in a later session: the STATPLANLST identity (F5), the
EBX-carries-the-msg-id ABI (F4), the 0x51834/0x51a67 arm and its DAT writes
(F6/F7), the absence of any click-count/timer predicate (A3/F11), and the
[DS 0x484ec] = (320,240)-in-saves caveat (F9). All measured this iteration.

## F13 — THE CONSUMER IS FOUND STATICALLY: fn 0x5a294 IS THE MSG-ID ->
## SCREEN-TEMPLATE LOADER, AND THE LEAVE-HANDLER LEG OF fn 0x56e10 IS A NO-OP
## IN EVERY CAPTURED SAVE. (measured THIS iteration from save 49.sav
## runtime code+data with scripts/tP10SYSROW2_lin.py + a whole-span capstone
## sweep; P0=0x1bf450 H=0x88. This section REPLACES an earlier F13/F14 draft
## that contained an off-by-H data-bias error — git history holds it; the
## corrected readings are below and are the ones to trust. READ F15 TOO: it
## completes this section, and the "no-op" scope below is ONLY the leave-handler
## leg at 0x56eaa — the screen-change store at 0x56f66 and the enter-handler
## call at 0x56ff0 are NOT gated on it.)

### BIAS LAWS RE-CONFIRMED THE HARD WAY (do not re-derive)
  1. CODE immediates in RAM are `P0 + code_addr` (so boot `mov ebx,0x2196e4`
     = handler 0x5a294, `mov ebx,0x1e5b48` = 0x266f8 — F10's 0x5a20c/0x26670
     readings were 0x88 low and land mid-body; the true entries begin
     `push ebx; push ecx`).
  2. DATA addresses in RAM are `0x242000 + X` (the tSHIPLISTCAP3 live law),
     and the SAVE member index of guest linear G is `G + 0x88`. So a DS
     displacement X reads `MEM[P0 + H + (0x242000 - 0x242000) + X]` — in
     this repo's indexing terms `MEM[P0 + H + DS + X]` where DS=0x242000,
     which is what tP10SYSROW_decode.annotate() prints as `imm->DS X`.
     A read at `MEM[DS + X]` (no P0+H) returns the SAME bytes only because
     P0+H+DS ≡ DS + 0x82BB0 ... IT DOES NOT: the two differ. The strings
     below are from the P0+H+DS indexing; the earlier draft read them at
     DS+X and got empty, which is what exposed the error.

### fn 0x5a294 = THE SCREEN SWITCH (TRIGGER-side PREDICATE+RESOLVER, measured
### 0x5a294..0x5a3ed, save 49.sav runtime bytes)
`dec eax; cmp ax,0x13; ja 0x5a3eb(default ret); jmp dword [eax*4 + 0x219694]`
— a 20-arm switch on the MSG ID in eax. Each arm:
  `ebx=-1; edx=&"DATA\Nxxx.tmp"; eax=0x2e110c (DS 0x9f10c, the screen-template
   object); call 0x1fe20` → ecx = template index; shared tail 0x5a3ab
  `cmp ax,-1` → assert 0x115d @DS 0x38a0 ("..\winmgr.cpp") on miss, else
  `call 0x1fc34(mgr,0,idx)` then `push eax; push 0x28a50c; call 0x5caac`.
fn 0x1fe20 (measured 0x1fe20..0x1fe88) = get-or-load-by-name: scans
[obj+0x2ede] entries of stride 0x32 from obj+0x7d0 with fn 0x775aa(name), and
on a miss with ebx==-1 calls 0x1f95c (the loader).
THE ID -> TEMPLATE MAP (strings read at P0+H+DS, DS 0x37f2..0x388e):
  id 1  -> DATA\1starmap.tmp     id 9  -> DATA\9ENDGAME.tmp
  id 2  -> DATA\10status.tmp     id 12 -> DATA\12start.tmp
  id 3  -> DATA\3cfgnew.tmp      id 13 -> DATA\13negot.tmp
  id 4  -> DATA\10status.tmp     id 14 -> DATA\10status.tmp
  id 7  -> DATA\7racesel.tmp     id 15 -> DATA\10status.tmp
  id 8  -> DATA\8shipdes.tmp     id 16 -> DATA\16battle.tmp
  id 10 -> DATA\10status.tmp     id 18 -> DATA\10status.tmp
  id 20 -> DATA\20res.tmp
  ids 5,6,11,17,19 -> default 0x5a3eb = RETURN, NO SCREEN.
So the msg id IS a SCREEN id (windows.txt STATE ids), and SIX ids share the
status screen. This is the mechanism the loop has been hunting: the thing that
turns a msg id into a screen is fn 0x5a294, and it is reached by the +0x30ec
route slot (boot-registered for exactly ids {1,2,3,4,7,8,9,0xa,0xc,0xd,0xe,
0xf,10,12,14} — the same id set this switch arms, which is the strongest
cross-check that the +0x30ec slot set is keyed by SCREEN ID).
A SECOND, INDEPENDENT CALLER OF THE SCREEN SWITCH EXISTS: 0x479bd
`mov eax,0x14; ...; call 0x5a294` — a direct open of screen 20 (20res).

### THE TWO ROUTE SLOTS ARE DIFFERENT MACHINES (measured; replaces F11's
### "two slots of one table" shorthand)
  +0x30ec (dispatcher A, fn 0x56fdb, boot handler 0x5a294) — indexes
  entry[di] where di is the msg id being switched TO (0x56fc5 movsx ecx,di ->
  ecx*142 -> `call [entry+0x30ec]` with eax=ecx=id, edx=&entry.id). Its
  ENCLOSING function (0x56f66..0x56fdc measured) is the SCREEN-CHANGE path:
  it WRITES mgr+0x4228 = di (the new screen id, 0x56f66), posts msg 6
  (0x56ef0 via fn 0x56ca4) and msg 2 (0x56f0f via fn 0x56b5c), calls 0x5b68c
  and 0x551a8(mgr, ecx=0x27f, push 0x1df). fn 0x56fdb has ZERO direct E8/E9
  callers across 0x1000..0x82bb0 — it is fallthrough-reachable from 0x56f66,
  so the screen-change path reaches it, not a dispatcher.
  +0x30f0 (dispatcher B, fn 0x56e10, boot handler 0x266f8 = a 3-dword clear of
  mgr+0x192..0x19a) — the FIFO code-1 consumer. MEASURED SHAPE
  (0x56e10..0x56ee5): early-out `cmp di,[mgr+0x4228]; je return` (posting the
  id you are already on does nothing); bounds-assert id 0..0x1f (0xa90 @DS
  0x2f06 winmgr.cpp); then the dispatch index is **[mgr+0x4226]>>16**, NOT the
  msg id (0x56e4a/0x56eaa `mov ebx,[esi+0x4226]; sar ebx,0x10`), and it calls
  `entry(index)+0x30f0` with edx = &entry(index).id.
  MEASURED CONSEQUENCE (20 playcap saves 41..60, scripts run this iteration):
  dword [mgr+0x4226] = 0x00000012 in ALL 20 (low half 18 = registered count,
  HIGH HALF ZERO), and slot 0's +0x30f0 handler = 0 in all 20. So in every
  captured state the code-1 FIFO tail takes `cmp [edx+0x30f0],0 / je` and does
  NOTHING. HONEST LIMIT: only the low half of 0x4226 has measured writers
  (`inc/dec word` at 0x57207/0x5711e); no writer of its high half was found in
  the 0x1000..0x82bb0 sweep, so "the FIFO code-1 leg never dispatches" is
  MEASURED FOR EVERY CAPTURED SAVE and INFERRED (absence of a writer) for
  uncaptured states.

### WHAT THIS DOES AND DOES NOT SETTLE FOR THE PORT (D46 verdict)
SETTLED (static, cited): the msg-id -> screen mechanism is fn 0x5a294's
template switch, reached through the +0x30ec route slot, and the id set is the
windows.txt STATE/SCREEN id set. So 0x10 (=16) is 16battle.tmp and 0x11 (=17)
has NO ARM — which means F7's "0x10 = star screen / 0x11 = planet screen"
reading of the 0x51a78 split is WRONG as a screen mapping. The row press's
`mov ebx,0x10/0x11` posts go into the FIFO (fn 0x56ad4), whose code-1 consumer
is the no-op-in-captured-states dispatcher B — so the row press's SCREEN
change is NOT the FIFO leg.
NOT SETTLED: which post/path actually changes the screen when a status-list
row is pressed. Candidates, in cost order: (a) the STATUSWND arm's own tail
(0x51ad6..0x51af2 writes [ebp+0x8cd] -> [ebp+0xaf] and returns — a
SELECTION-then-repaint, no screen call: measured, so (a) is looking like
SELECT-only, which matches what the port is already allowed to do); (b) a
0x56ca4-style post of a SCREEN id elsewhere in the STATUSWND handler that F7
did not enumerate; (c) the live path really is the FIFO and
[mgr+0x4226]>>16 is nonzero at play time.
THE LIVE CAPTURE IS STILL THE RIGHT NEXT STEP and its target is now ONE leg
instead of six: arm fn 0x5a294 (code 0x5a294 -> linear P0+0x5a294) and read
EAX/EDX at the stop while pressing a STATPLANLST row. eax==2/4/10/14/15/18
=> the status screen (screen id 10 family) is what opens and the 0x10/0x11
pair is unrelated to the screen; eax==16/17 => F7's ids are screen ids after
all; ZERO fires => the row press opens no screen at all and the port's SELECT
half is the whole truth.

## F15 — THE CHAIN IS CLOSED STATICALLY: fn 0x56e10 IS THE SCREEN-CHANGE
## FUNCTION, THE FIFO's CODE-1 WORD MEANS "CHANGE SCREEN TO MSG-ID", AND THE
## MSG-ID == windows.txt STATE/SCREEN-ID MAP IS MEASURED. THE ROW PRESS POSTS
## 0x10 = SCREEN 16 (BatControlWnd family = the STAR-SYSTEM VIEW) and
## 0x11 = SCREEN 17 (PLANETALLOC = the PLANET screen). F7's star-vs-planet
## reading is CONFIRMED; F10/F11's "0x11 is registered nowhere so the screen
## step is unmeasured" is RESOLVED (17 having no enter-handler is the ANSWER,
## not a gap). (measured this iteration, save 49.sav runtime bytes,
## scripts/tP10SYSROW2_lin.py + whole-span capstone sweeps; no live capture.)

### fn 0x56e10 IS NOT A DISPATCHER, IT IS THE SCREEN CHANGE (measured
### 0x56e10..0x5701f as ONE function — F11 cut it short at 0x56ee5)
  0x56e20 `cmp di,[mgr+0x4228]; je return`   ; di = the NEW screen id; posting
                                             the id you are already on is a no-op
  0x56e2d assert id in 0..0x1f (0xa90 @DS 0x2f06 winmgr.cpp)
  0x56e4a/0x56e8f/0x56eaa LEAVE leg: index = [mgr+0x4226]>>16 (the CURRENT
           slot), assert entry.id != -1, `call entry+0x30f0` = the LEAVE handler
  0x56ee5 if [mgr+0x3002] != -1 -> fn 0x56ca4 post msg 6 to the outgoing window
  0x56f0f -> fn 0x56b5c msg 2
  0x56f1a..0x56f5f push the outgoing id on the SCREEN STACK (mgr+0x4736 array,
           index mgr+0x4758, count mgr+0x4756, wraps at 0x10 = 10-deep)
  0x56f66 `mov word [mgr+0x4228], di`        ; *** THE SCREEN CHANGE ***
  0x56f9d call 0x5b68c; 0x56fc0 call 0x551a8(mgr, ecx=0x27f, push 0x1df)
  0x56fc5 movsx ecx,di -> ecx*142 -> edx = mgr+id*142+0x3064 ; eax = ecx = id
  0x56fdb `cmp [edx+0x30ec],0 / je 0x56ff6` ; 0x56ff0 `call [ebx+0x30ec]`
           = the ENTER handler of the NEW id, called with eax = the id
  0x56ff6 post msg 6 / fn 0x56b5c msg 2; [mgr+0x3002] = -1; call 0x56890; ret
CORROBORATION THAT THE ID IS THE windows.txt SCREEN ID: the boot block calls
fn 0x56e10 with edx=0 (0x21733 `mov eax,0x2bc35c; xor edx,edx; call 0x56e10`)
= "show screen 0", and windows.txt STATE 0's top-level windows ARE the title
screen (INTRO, FRESHGAME, RESUME, LOAD, SAVE, EXITTODOS). Other callers pass
edx=2 (0x54d92) and edx=4 (0x54dba).

### THE ENTER HANDLER IS A SCREEN-ID -> TEMPLATE SWITCH (fn 0x5a294, measured
### 0x5a294..0x5a3ed; boot-registered at entry+0x30ec for ids {1,2,3,4,7,8,9,
### 0xa,0xc,0xd,0xe,0xf,0x10,0x12,0x14})
`dec eax; cmp ax,0x13; ja 0x5a3eb(ret); jmp [eax*4 + 0x219694]`, each arm:
`ebx=-1; edx=&"DATA\Nxxx.tmp"; eax=0x2e110c (DS 0x9f10c template object);
call 0x1fe20` (get-or-load-by-name: scans [obj+0x2ede] stride-0x32 entries from
obj+0x7d0 via fn 0x775aa, loads via 0x1f95c on a miss), then the shared tail
0x5a3ab asserts on -1 (0x115d @DS 0x38a0 winmgr.cpp) and calls
`0x1fc34(mgr,0,idx)` + `0x5caac(idx, 0x28a50c, loaded)`.
MEASURED ID -> TEMPLATE MAP (strings at P0+H+DS, DS 0x37f2..0x388e) against the
windows.txt STATE-id parse (same iteration):
  1  1starmap.tmp   | windows.txt state 1 = COSMOSWnd, STATUS, FLEET, RESEARCH,
                      SPECIALAB, TURNCOUNT, NEXTTURN  (the main map)
  2  10status.tmp   | state 2 = LOADSCREEN
  3  3cfgnew.tmp    | state 3 = NEWGAMEWND + COSMOSWnd zoom/rotate controls
  4  10status.tmp   | state 4 = LOADSCREEN
  7  7racesel.tmp   | state 7 = RACE_1..7, Intelligence (race select)
  8  8shipdes.tmp   | state 8 = SHIPDESSCREEN
  9  9ENDGAME.tmp   | state 9 = ENDGAME
  10 10status.tmp   | state 10 = STATUSWND  (top-level)
  12 12start.tmp    | state 12 = STARTGAME
  13 13negot.tmp    | state 13 = NEGSCREEN + COSMOSWnd
  14 10status.tmp   | state 14 = INTELSCREEN
  16 16battle.tmp   | state 16 = BatControlWnd, BatModeWnd (+18 more)
  17 NO ARM -> 0x5a3eb returns without loading | state 17 = PLANETALLOC (+13)
  18 10status.tmp   | state 18 = FLEETWND
  20 20res.tmp      | state 20 = RESWIN
  ids 5,6,11,19 -> default 0x5a3eb, no screen.
HONEST LIMIT: the .tmp NAME is not a 1:1 screen name (four states share
10status.tmp), so the template map proves the id space is the windows.txt
STATE id space but does not name the screen by itself — the windows.txt
STATE-id parse is the naming evidence, and it agrees on all ten uniquely-named
ids (1,3,7,8,9,10,12,13,16,20).

### THE ANSWER TO THE ASSIGNED QUESTION (tP10-SYSROW-CONSUMER)
The STATUSWND 0x1c01 arm (0x51a67) posts {code 1, id 0x11, param 1} when
[DS 0x484ec] > 150 and {code 1, id 0x10, param 1} otherwise. code 1 in the
0x215220 nine-arm table IS fn 0x56e10 = the screen change. Therefore:
  PLANET branch (x>150) -> msg 0x11 = SCREEN 17 = the PLANETALLOC family.
  STAR branch  (x<=150) -> msg 0x10 = SCREEN 16 = the BatControlWnd /
                        BatModeWnd family (template 16battle.tmp).
NAMING CAVEAT, STATED AS AN OPEN TENSION (do not resolve it on this evidence):
t332 clause (2) records the BatControlWnd/BatListWnd/BatModeWnd family as the
STATE `1 16` BATTLE-MAP family, "never active in captured campaign play". If
0x10 really is that screen, the star branch of a status-list row press opens
the battle family — which is either what the vendor does (a system view and a
battle view sharing window family 16) or evidence that this post is NOT the
row-press's screen transition. The screen-ID -> family mapping above is
MEASURED; the identity of screen 16 as "the system view" is NOT. The live
witness below is what settles which screen actually appears on screen.
The 0x11 paradox is resolved, not papered over: id 17 has NO enter-handler and
no template arm, so switching to it changes mgr+0x4228 and posts msg 6/msg 2
to the outgoing/incoming windows WITHOUT loading a template — PLANETALLOC's
14 windows are shown by the window-manager's per-state visibility, not by a
template load. That is why the boot registration set omits 17 while windows.txt
has 14 windows in state 17.
CROSS-CHECK FROM A SIBLING POST SITE (independent of STATUSWND): fn 0x56ad4
(the enqueue) has 44 call sites; the ones posting 0x11/0x10 with the SAME
DAT_43508/DAT_43504 pair are 0x1b5f2 and 0x1bab9 (inside the BatControlWnd/
BatModeWnd family, `mov ebx,0x11` after `mov [0x285508],eax` = planet record)
and 0x28ed8 (`mov ebx,0x10` after `mov [0x285504],eax` = star record). A
captured-planet flow posting 0x11 -> PLANETALLOC is coherent, and it confirms
0x10/0x11 are screen ids rather than list-select notifications.

### WHAT STILL NEEDS A LIVE WITNESS (much smaller than before)
The chain is TRIGGER -> PREDICATE -> RESOLVER end to end in static evidence,
but strict-close wants the transition witnessed, and two links are static-only:
 (L1) the FIFO actually runs code 1 on a row press (fn 0x55df1's code table is
      reached from below CODE_LO — F12 measured zero in-span callers, so the
      pump is off-image; unproven that a row press's entry is drained).
 (L2) [mgr+0x4228] actually becomes 0x10/0x17 (the screen-change store at
      0x56f66) — the single datum that turns "posts a screen-id request" into
      "the screen changed".
CHEAPEST WITNESS, ONE LEG: arm fn 0x56e10 (linear P0+0x56e10) and read EDI
(the requested screen id) plus [mgr+0x4228] before/after at the stop, while
pressing a STATPLANLST row on BOTH sides of x=150. Last-4 token 6e10 is unique
against the other legs in that run (t305 FirePat law). Do NOT also arm
0x56fdb (callee of the same function body — tSYSSCR-9D caller+callee freeze law).
PORT RULE UPDATE: the SELECT half stays portable; the TRANSITION is now
statically specified (screen 16 star / 17 planet, keyed by [DS 0x484ec] > 150)
but under D46 a RESOLVER found only statically still needs the trigger witness
before the port may switch screens — keep the port at SELECT until L1/L2 land.

## F16 — LIVE WITNESS RUN 1 (tP10-SYSROW-WITNESS, run
## work/r1/dbg-tP10SYSROWW-20261225-083624, rig scripts/tP10SYSROWW_session.py):
## L1 IS WITNESSED FOR THE CONTROL PRESS; THE ROW-PRESS LEG FAILED ON A RIG
## DEFECT (close_eventwin ejects the status screen), NOT on the chain.
F16.1 [MEASURED] The STATUS rail button (windows.txt SNDMSG 1 10 1) fires the
    ENQUEUE fn 0x56ad4 LIVE: banked stop regs eax=0x2bc35c (mgr), edx=1 (code
    1), ebx=0xa (screen id 10), ecx=1, esi=window record magic-ok NAME
    'STATUS', ret0=0x1f02e2 -> file 0x30e92 (the button class-table dispatch
    site, above CODE_LO — the SNDMSG poster path, not the row path), mouse X
    ds:0x484ec=553 (the click x — t310's mouse-X reading RE-CONFIRMED LIVE),
    and the ring entry area mgr+0x422c reads {code 1, id 1->(written 0xa next
    slot), param 1} at index mgr+0x44aa>>16. THE SAVE AXIS MOVED 1 -> 10
    (state_hist A_status_pre=1, A_status_post=10, r337 oracle, debugger-
    independent) and the pty census counted setstate_56e10 = 1 fire whose
    DrawCode render is '6260 51 / 6261 56 / 6262 57' = the fn 0x56e10 prologue
    51 56 57 (push ecx/esi/edi) AT 0x216260. So: a code-1 FIFO entry IS drained
    into fn 0x56e10 and [mgr+0x4228] becomes the posted id — L1 and L2 are
    WITNESSED MECHANISM-WISE (id 10 case). The banked-register copy of that
    stop mis-attributed eip to 0x20eea4 (r299 hot-leg race: poll_stop re-read a
    PEEKED-not-consumed fire line while the guest had resumed — the debugger
    law "read registers while stopped" applies); the register-grade witness
    (edi/edx = 0x11) still needs the clean cold-leg re-run below.
F16.2 [MEASURED, RIG DEFECT] close_eventwin()'s t293 white-pixel detector
    FALSE-POSITIVES on the STATUS screen (881 near-white px in the EVENTWIN
    rect vs threshold 400 — the bright list panel, run screenshots
    11_A_status_after/12_ewc0), so its Escape EJECTS state 10 -> 1 before the
    row click lands (state_pre=10 -> state_post=1 on ALL of B0/B1/C0/C1; the
    clicks hit the galaxy map, no leg fired). FIX: never Escape while the
    save-axis state is 10/16/17; drive the row clicks from a state-verified
    status screen with a cold-leg window that does not call close_eventwin.
F16.3 [MEASURED] STATUS rail (553,145) -> state 10 confirmed live twice
    (state_hist 1->10, screen diff 153800); Escape from state 10 -> state 1
    (map) confirmed; re-click restores 10. The STATUS button's own screen
    change posts {1,0xa} through 0x56ad4 — an INDEPENDENT live corroboration
    that the FIFO code word 1 means "change screen to the msg id", on top of
    the static F15 chain.

## F17 — LIVE WITNESS RUN W2 (run work/r1/dbg-tP10SYSROWW2-20261225-094157,
## rig scripts/tP10SYSROWW_session.py cold-leg protocol; run 1
## dbg-tP10SYSROWW-20261225-083624 = F16): THE PLANET BRANCH IS FULLY
## WITNESSED — L1 AND L2 ARE CLOSED FOR MSG 0x11. THE STAR BRANCH (0x10) WAS
## NOT YET WITNESSED IN THIS RUN (phase-C break fired on the first 17; CLOSED
## IN RUNS W4/W5 — see F18).
F17.1 [MEASURED, L1 CLOSED for 0x11] With ONLY fn 0x56ad4 armed, a STATPLANLST
    row press at (300,105)/(300,150)/(300,200) on the STATUS screen (state 10
    verified on the save axis before every press) fires the enqueue leg with
    eax=0x2bc35c (mgr), edx=1 (CODE 1), ebx=0x11, ecx=1, [mgr+0x4228]=10
    BEFORE, ret0=0x51a9f — EXACTLY the return address of the planet-branch
    `call 0x56ad4` at 0x51a9a (F13 static). mouse X ds:0x484ec=300 (>150, the
    F13 split). 3/3 presses identical (B0/B1/B2). The DAT pair moved as F13
    predicts: DAT 0x43508 (planet record) changed per row (0x26fe77 ->
    0x26f3e5 -> 0x26d1c8), DAT 0x43504 (star) unchanged.
F17.2 [MEASURED, L2 CLOSED for 0x11] With ONLY fn 0x56e10 armed, the same row
    press fires the SCREEN-CHANGE entry with edx=0x11, [mgr+0x4228]=10 BEFORE
    the store, ret0=0x55ea8 — INSIDE fn 0x55df1's drain body (the F12 "pump is
    off-image" question: ret0 0x55ea8 IS in-span 0x55df1..0x56367; what F12
    could not find is a CALLER of fn 0x55df1 — that remains unproven statically
    but is now IRRELEVANT: the drain demonstrably runs at play time). The save
    axis moves 10 -> 17 in the post-press autosave (r337 oracle, debugger-
    independent) and the screen visibly changes (diff 180460 px). A_status
    control: STATUS rail (553,145) fires fn 0x56e10 with edx=0xa from ret0
    0x55ea8, state 1->10 — same drainer, same store path, the id space is the
    windows.txt STATE id space LIVE.
F17.3 [MEASURED, RIG LAWS] (a) the r299 resume_and_rearm cycle RACES this rig
    (run 1 banked a RUNNING guest eip 0x20eea4 after a fire render); the
    cold-leg protocol (fire detect -> BREAK -> read registers stopped -> BPDEL
    -> RUN -> liveness -> re-arm) reads them correctly. (b) close_eventwin's
    white-pixel detector false-positives on the status screen (881>400) and its
    Escape EJECTS state 10->1 — suppressed behind the save-axis state guard.
    (c) xsend `warp` then `click` at the same point satisfies the fn 0x33320
    hover gate 0x33340 ([list+0x8cd]>>16 != -1) — a bare click also worked in
    run 1's B0 once the Escape bug was gone. (d) A_status edx=0xa proves the
    drainer's arg is EDX at fn 0x56e10 entry (edi=edi-copy garbage 0x2c06c8 at
    the entry bp — edi is set INSIDE the fn at 0x56e1b; read EDX, not EDI).
F17.4 STAR BRANCH STATUS: run 2's phase C broke on state 17 at C0 (300,105)
    before trying x=100 rows (rig break-condition defect, fixed by --star-only
    mode). 0x10/screen-16 remains WITNESSED ONLY STATICALLY (F15 + the
    0x28ed8 sibling site). t338's measured law "the Icarus pip click enters
    state 16" stands independently; whether the STATUS-list STAR row press
    reaches 16 via 0x56e10 edx=0x10 is the one remaining leg.
F17.5 [MEASURED, screen identity] The screen VISIBLE after the 0x11 press is
    the PLANET ALLOCATION screen: run 2 screenshot
    work/r1/dbg-tP10SYSROWW2-20261225-094157/29_C0_after.png shows the planet
    globe with improvement tiles, the square-tile grid, and the build rail
    ("Research Campus / 2 days until completion") with header text "Oslo II
    Prosperity: 6 per day" — i.e. windows.txt state 17 = PLANETALLOC (+13) is
    the planet screen, NOT the battle family. The t332 "16battle = system/battle
    family" naming tension applies only to screen 16 (star branch, un-witnessed
    live). A genuine event popup ("Population has no more room to grow", OK
    button) was ALSO on screen after the press — the F16.2 Escape-suppression
    guard therefore also suppresses closing REAL popups on sub-screens; noted,
    acceptable for this rig (the press lands regardless — legs fired).

## F18 — LIVE WITNESS RUNS 4/5 (tP10-SYSROWW4/5, runs
## work/r1/dbg-tP10SYSROWW4-20261225-101636 + dbg-tP10SYSROWW5-20261225-10261x,
## rig scripts/tP10SYSROWW_session.py --star-only): THE STAR BRANCH IS
## WITNESSED TOO, AND SCREEN 16 IS THE STAR-SYSTEM VIEW — THE F15 NAMING
## CAVEAT IS CLOSED. L1+L2 NOW CLOSED FOR BOTH BRANCHES; THE D46 TRIGGER
## REQUIREMENT FOR THE TRANSITION PORT IS SATISFIED.
F18.1 [MEASURED, L1 CLOSED for 0x10, run 5 PHASE B] With ONLY fn 0x56ad4 armed,
    a STATPLANLST row press at (100,105)/(100,150) on the STATUS screen (state
    10 save-axis-verified) fires the enqueue leg ebx=0x10 edx=1 ecx=1,
    ret0=0x51ad6 = EXACTLY the return address of the STAR-branch
    `call 0x56ad4` at 0x51ad1 (F13), mouse X ds:0x484ec=100 (<=150 side of the
    0x51a78 split), DAT 0x43504 (star record) 0x256525 changed/0x43508 stable,
    [mgr+0x4228]=10 before. 2/2 presses identical. witness_verdict run 5:
    "post_56ad4 row-press ids=['0x10','0x10']; ret0 post-site hits=['True']".
F18.2 [MEASURED, L2 CLOSED for 0x10, run 4 PHASE C] With ONLY fn 0x56e10 armed,
    the same x=100 press fires the screen-change entry edx=0x10,
    [mgr+0x4228]=10 BEFORE the store, ret0=0x55ea8 (inside the fn 0x55df1
    drain body — the drainer RUNS at play time; the F12 "who calls fn 0x55df1"
    static question is moot), save axis 10 -> 16 (r337 oracle), screen diff
    132568 px. 0x10 x1 WITNESSED.
F18.3 [MEASURED, SCREEN-16 IDENTITY, run 4 screenshot
    work/r1/dbg-tP10SYSROWW4-20261225-101636/12_C0_after.png, native vision]:
    after the 0x10 press the screen shows THE STAR-SYSTEM VIEW — 3-D grid
    floor, star orbs with lanes, right panel "Oslo" header + "Pink=Red Giant"
    spectral key, planet list Oslo I/II/III, system-control button grid.
    windows.txt state 16 = the BatControlWnd/BatModeWnd family (16battle.tmp),
    so t332 clause (2)'s "BATTLE-MAP family, never active in captured campaign
    play" was a NAMING error: family 16 doubles as THE STAR-SYSTEM VIEW in
    normal campaign play (the W/S/Z/I + Auto/Pass/Repeat combat controls are
    the same family's inert-until-combat chrome — consistent with t332's
    zero-witness mode-1 chain outside combat). F15's caveat is CLOSED.
F18.4 THE COMPLETE LIVE CHAIN (runs 2+4+5, all legs register-grade cold stops):
    planet branch (x>150): row press -> fn 0x56ad4 {code 1, id 0x11} ret0
    0x51a9f -> drainer fn 0x55df1 (ret0 0x55ea8) -> fn 0x56e10 edx=0x11 ->
    [mgr+0x4228] 10->17 -> PLANETALLOC (vision: "Oslo II Prosperity: 6 per
    day", square grid, build rail; run 2 29_C0_after.png).
    star branch (x<=150): row press -> fn 0x56ad4 {code 1, id 0x10} ret0
    0x51ad6 -> drainer -> fn 0x56e10 edx=0x10 -> 10->16 -> star-system view.
    control: STATUS rail (553,145) -> fn 0x56e10 edx=0xa -> 1->10.
    THE TRANSITION PORT IS UNBLOCKED (D46 trigger witnessed end to end).
F18.5 [RIG LAWS] (a) --star-only must be plumbed to the session OBJECT
    (ds.star_only), not just argparse — run 3 ran the planet rows anyway
    (caught by the PHASE B log; killed, no data wasted); (b) the STATUS rail
    click (553,145) is x>150 so it can NEVER exercise the star branch — it is
    the control, not a test; (c) run-4/5 star rows used (100,105)/(100,150) —
    x<=150 inside the STATPLANLST rect (7,46-632,472) satisfies the hover gate
    with warp+click; (d) cold-leg protocol (fire detect -> BREAK -> read
    stopped -> BPDEL -> RUN -> liveness -> re-arm) is the reliable pattern on
    this rig; the r299 resume_and_rearm cycle banks RUNNING-guest garbage here
    (run 1 measured eip 0x20eea4).

## F19 — PORT ITERATION (tP10-SYSROW-DCLICK-B, 2026-12-25): THE X-SPLIT IS
## THE MEASURED SPLIT; THE PORT'S SUN-ART BBOX SPLIT IS SUPERSEDED; AND THE
## HOVER GATE IS MEASURED VERBATIM.
F19.1 [MEASURED, save 49.sav runtime bytes, scripts/tP10SYSROW2_lin.py] The
    STATUSWND 0x1c01 arm verbatim (0x51a67..0x51ad6):
      0x51a6f dx = [esp] (the posted param = the list's HOVER row, fn 0x33320
            posts [list+0x8cd]>>16 at 0x3337c/0x33386);
      0x51a73 call 0x32fa4 -> row record;
      0x51a78 cmp dword [DS 0x484ec], 0x96 / 0x51a82 jle 0x51aa1 — STRICT:
            x > 150 TAKEN = PLANET branch (DAT 0x43508 = rowrec, ebx=0x11);
            x <= 150 NOT-TAKEN = STAR branch (DAT 0x43504 =
            DS 0x13bc5 + (rowrec[+0xa]>>16)*96, ebx=0x10).
    The live witness already pins both sides (F18: x=300 -> 0x11 planet,
    x=100 -> 0x10 star), so the split is witness-grade, not inferred.
F19.2 [MEASURED, fn 0x33320 0x33326..0x333af] THE HOVER GATE VERBATIM:
    0x33340 `cmp edx,ecx / jbe 0x333b4` (click x must be < win.x1-[win+0xbf]
    = the list interior right edge); 0x33344/0x3334a/0x3334d
    `[[list+0x8cd]>>16 == -1 -> 0x3334f je 0x3344f` = NO-POST when no row is
    hovered; 0x33356 `[DS 0x9f100] != 0 -> 0x3338b` posts msg 0x1c02 instead
    of 0x1c01 (a modal/keyboard-mode flag — NAMED SEAM: the port has no
    analog, treated as always 0); 0x33374..0x3339c posts msg 0x1c01 (ebx) with
    ecx = [list+0x8cd]>>16 (THE HOVER ROW, not the click-resolved row) to the
    parent slot [w+0x63]. 0x333af tail = fn 0x33058.
    HOVER-ROW WRITER: fn 0x32f6c (0x32f6c..0x32fa1) stores dx into
    [list+0x8cd] when bounds pass; 0x33033 clears it to 0 on list reset;
    0x3280a/0x328a9 page-step it (msg 0x191/0x192 pager arms). The hover
    word is therefore PERSISTENT state, not per-click.
F19.3 [MEASURED, save 49.sav class-table census] A SECOND handler with the
    same two-outcome shape exists: fn 0x51cc4 (prologue 0x51cc5/0x51cc7
    sub esp,0x1bc; kind-jmp table = the 5 inline dwords file 0x51cb0..0x51cc4
    = arms {0x51fb5,0x51fb5,0x51fb5,0x51ff6,0x52037}; tSTARCLICK F7 read its
    prologue 2 bytes late). A whole-image dword scan finds EXACTLY ONE pointer
    to it, at DS 0x247fb8 (class-table region, stride-8 entry
    {0x51b20, 0x30d08, MSG 0x51cc4, 0x51b64}); the STATUSWND handler 0x51834
    sits at DS 0x247fc8 (entry {0x51630, 0x30d08, MSG 0x51834, 0x51680}) —
    TWO DIFFERENT CLASSES. The live witness (F17/F18: ret0 0x51a9f/0x51ad6 =
    the 0x51834 arm's call sites, on the STATUS screen) is decisive for the
    STATUS list: the STATUS row press runs fn 0x51834's x-split arm. The
    0x51cc4 kind-kind handler belongs to another window of the same family
    (owner NOT identified this iteration — its records were not matched by
    the class-table pointer scan; do not port it, the x-split is the measured
    STATUS law). NOTE the tSTARCLICK port (sun-art bbox x16..145) was fitted
    to that kind-table READING; the live x-split witness supersedes it for
    STATUS: x<=150 -> STAR, x>150 -> PLANET. The sun art centre is x=80, so
    the sun still opens the SYSTEM view (help planet.txt info12 stays true);
    the difference is the boundary: art bbox right edge 145 vs the measured
    150, and the left-of-150 zone (incl. the sun) is the STAR half while
    the whole right half (text/pip zone) is the PLANET half.
