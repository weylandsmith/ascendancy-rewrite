# tP19g — NEXTTURN / NEXTTURNCONT: the round-advance buttons, TRIGGER measured, RESOLVER still open

Landed 2026-12-28 (one iteration). All addresses are code offsets in the save's
runtime code span (runtime_u32 = P0 + offset, P0 = 0x1bf450, H = 0x88 on the
production lineage). Reads come from the save's own runtime bytes via
`/home/hrethric/tools/revenv/bin/python scripts/tP19e_dump.py START END`, never
from work/ascend_restored.bin (tNOTATION-1).

## VERDICT UP FRONT (D46)

  TRIGGER    MEASURED.  A click (framework msg 1) on the NEXTTURN or
             NEXTTURNCONT record posts that record's `SENDMESSAGE` id — the HIGH
             WORD of record+0x43, 7 and 8 — to the winmgr queue
             (0x2f31b..0x2f32c -> queued sender 0x56ad4), which the pump 0x56b5c
             delivers to the record's OWN class slot-+8 handler
             (NEXTTURN 0x336b4, NEXTTURNCONT 0x31760). Live-confirmed earlier by
             t302 (`edx=0x7` on the NEXTTURN record).
  PREDICATE  MEASURED.  NEXTTURN's id-7 arm 0x30de2 requires record words
             +0x39, +0x35, +0x3d all non-zero, then repaints (`edx=3`,
             `[class+0xc]`) and returns -1. NEXTTURNCONT's id 8 has NO arm:
             0x30f46 tests `cmp dx,0xc` and returns 0 (unclaimed).
  RESOLVER   NOT REACHED FROM EITHER MESSAGE.  The day counter DS+0x12e10 has
             ZERO write sites in the whole code payload (67 refs, none a store);
             the per-turn body is fn 0x20fc0, reached only through the registered
             callback pump (table DS+0x2e4724, count DS+0x2e47a4, registrar
             0x78060 with a single caller 0x21041, iterator 0x78029).
  => Round advance stays D46-BLOCKED. The port's click-advances-the-turn
     behaviour is NOT to be changed: t302 witnessed the turn advancing on the
     click live, so the behaviour is right and only the vendor's coupling
     mechanism is unnamed. Do not "fix" it toward the arms measured here.

STATUS: in progress, 2026-12-28 iteration.

## Input facts (cited, from work/r1/game/windows.txt)
- NEXTTURN  ln 536-550: TYPE 0, PARENT NONE, STATE "1 1", MOUSEFOCUS 1,
  rect 474,52-548,82, SHAPEFRAME 65, SOUNDCHANNEL 0, `SENDMESSAGE 7`,
  SENDPARAM1/2 0, HELPINDEX 1next1, WINITEMS 0.
- NEXTTURNCONT ln 553-568: TYPE 25, PARENT NONE, STATE "1 1", MOUSEFOCUS 1,
  BUTTONSTATE 0, rect 557,52-632,82, SHAPEFRAME 66, `SENDMESSAGE 8`,
  SENDPARAM1/2 0, HELPINDEX 1next2, WINITEMS 0.
- Neighbour for context: TURNCONT window (ln ~520-535) SHAPEFRAME 65
  DIGITFRAMES 55, SENDMESSAGE 0, HELPINDEX turncnt.
- Precedent (tP19f): the message id is DATA in the window record
  (windows.txt `SENDMESSAGE 62` == record +0x43 high word), so no
  `mov dx,0x3e` exists in the payload — hunt the RECEIVER's case chain, not
  a sender immediate.

## F1 (tP19g) — THE COSMOSWND HANDLER'S FULL ID CHAIN, AND WHERE 7 AND 8 LAND

Handler fn 0x26b34 (class 0x247a4c slot +8; tP19f proved this vtable slot for the
race-filter msg 62). Entry 0x26b34: `mov esi,eax` (window in eax), `mov [esp+0x38],dx`
(msg id), `mov [esp+0x10],ebx`, `mov [esp+0x2c],ecx`. Every arm returns
`eax = 0xffffffff` (handled) or falls to the default tail 0x26b8f which forwards to
fn 0x336b4 with `edx = param>>16`.

Binary-search chain, measured from the save's runtime bytes
(`tP19e_dump.py 0x26b30 0x26c40`, 0x27d2a..0x27f00, 0x27ca0..0x27d2a):

```
0x26b4b cmp dx,0x1a ; jb 0x27dca | je->0x271da
0x26b5b cmp dx,0x3b ; jb 0x27d2a | je->0x27a18
0x26b6b cmp dx,0x3e ; jb 0x27cce | je->0x27824   (62 = race-filter mask, tP19f RC-2)
0x26b7b cmp dx,0x3f ;     jbe 0x27ad2            (63)
0x26b85 cmp dx,0x42 ;     je  0x27b87            (66)
                            default 0x26b8f -> fn 0x336b4
low branch 0x27dca:
0x27dca cmp dx,6   ; jb 0x27e05 | jbe 0x27ca0    (6)
0x27dd6 cmp dx,8   ; jb 0x27c2c | jbe 0x2773e    (7 -> 0x27c2c, 8 -> 0x2773e)  ** tP19g **
0x27de6 cmp dx,0xc ; jb 0x26b8f | jbe 0x271ed    (9,10,11 -> default; 12 -> 0x271ed)
0x27df6 cmp dx,0xd ; je  0x27684                 (13)
low-low  0x27e05:
0x27e05 cmp dx,2   ; jb 0x27e71 | jbe 0x2700a    (0,1 -> 0x27e71; 2 -> 0x2700a)
0x27e11 cmp dx,3   ;     jbe 0x27614             (3)
0x27e1b.. bounds test ebx/ecx vs window rect [esi+8/+c/+10/+14] -> 0x271d1 or 0x27e3f
0x27e71 cmp dx,1   ;     je  0x26bac             (1 -> the race-mask build at 0x26bac)
mid branch 0x27d2a: cmp dx,0x38 jb 0x27d6f | je 0x27b02 ; cmp dx,0x39 jbe 0x27b58
                   else [esi+0xc8] toggle -> repaint
0x27d6f: cmp dx,0x32 ; jb 0x26b8f ; (50) asserts [esi+0x39]==-1 then requires
         param>>16 == 0x32, reads [esi+0xc0] bits 1|2
```

**So: msg 7 -> arm 0x27c2c, msg 8 -> arm 0x2773e.** (windows.txt: NEXTTURN
SENDMESSAGE 7 ln 545, NEXTTURNCONT SENDMESSAGE 8 ln 566.)

## F2 (tP19g) — WHAT THE TWO ARMS DO (shared tail = fn 0x28bd8)

arm 7 (0x27c2c):
  fn 0x5a1e4(COSMOSWnd 0x2bc35c, edx=[esi+0x57e], ecx=0, ebx=0)
  fn 0x5669c(COSMOSWnd, edx=[esi+0x41], ebx=4, ecx=8, push 0, push 0)
  GUARD: `test byte [esi+0xc0],0x15 / jne skip` AND `cmp dword [0x2e10f8],0 /
         jne skip` — both arms share this guard, arm 8 bails to 0x271d1 on it.
  then edx = [0x28a4ec]-[esi+8], ebx = [0x28a4f0]-[esi+0xc],
       `mov dword [esi+0xbb],0`, `call 0x28bd8(eax=esi, edx, ebx)`, return -1.

arm 8 (0x2773e):
  same guard FIRST (bail to 0x271d1), same two globals minus the window origin
  (ebp = [0x28a4ec]-[esi+8], edi = [0x28a4f0]-[esi+0xc]);
  if [esi+0x582] == -1: repaint virtual `[esi+0xa7]+0xc` with edx=0, then
  format/measure via fn 0x5bf71 (pushes static string id 0xf1) over the pointer
  at [esi+0x586] ([+3] and [+5] = two u16 halves), clamp to (ebp,edi),
  fn 0x55208(COSMOSWnd, ...), then the SAME tail `call 0x28bd8(eax=esi, edx=ebp,
  ebx=edi)`. Arm 8 returns eax = 0 (NOT -1) — it consumes differently.

Both arms therefore end in the SAME effect fn 0x28bd8(window, dy?, dx?) with the
two globals 0x28a4ec/0x28a4f0 as the operand pair, and both are gated on
`[esi+0xc0] & 0x15 == 0` and `[0x2e10f8] == 0`. Neither arm, as read so far,
touches the turn counter (guest-phys 0x254e10 = DS+0x12e10) — that is the open
question F3 must settle before anything is ported.

## F3 (tP19g) — CORRECTIONS TO MY OWN FIRST READS (measurement, save 51.sav)

Address arithmetic (I got this wrong twice in ad-hoc probes; recording it so the
next session doesn't): a **class pointer stored in a record is guest-physical**,
so its vtable is read at member = value + 0x88 (`tP19f_vtbl.py` does this and is
the tool to use — my hand-rolled `cls - H` probe returned garbage). A **code**
address X lives at member `X - P0 + H`. The disassembler's `(DS+0x...)`
annotation is `X - 0x242000` and is NOT a member index.

Re-verified with `scripts/tP19f_vtbl.py slots NEXTTURN NEXTTURNCONT COSMOSWnd`
(save 51.sav, P0=0x1bf450, H=0x88):

| window | record member | +0xa7 class | vtable slot +8 | +0x41 | +0x43 hi (SENDMESSAGE) | +0x4b |
|---|---|---|---|---|---|---|
| COSMOSWnd | 0xfd2398 | 0x247a4c | **0x1e5f84 = code 0x26b34** | 9 | 0 | 0 |
| NEXTTURN | 0xfd6218 | 0x247cb8 | **0x1f2b04 = code 0x336b4** | 0x1b | **7** | 0 |
| NEXTTURNCONT | 0xfd62c8 | 0x247ca0 | **0x1f0bb0 = code 0x31760** | 0x1c | **8** | 0 |
| RACECONTROLS | 0xfd5d84 | 0x247c88 | 0x1f1548 = code 0x3210a | 0x15 | 0x3e | 0 |

So the SENDMESSAGE id really is +0x43's high word for NEXTTURN/NEXTTURNCONT too
(tP19f's law generalises), `+0x4b` (SENDPARAM1) is 0 as windows.txt says, and
each button has its OWN class vtable handler.

## F4 (tP19g) — WHERE MSG 7 / MSG 8 ACTUALLY LAND, AND WHAT THEY DO NOT DO

### The premise in the assignment is refuted (measurement, not inference)

The assignment assumed msg 7/8 reach COSMOSWnd's handler 0x26b34. They do not.
`scripts/tP19f_vtbl.py slots NEXTTURN NEXTTURNCONT COSMOSWnd` (save 51.sav)
shows each button has its OWN class vtable and therefore its OWN slot-+8 message
handler: NEXTTURN 0x336b4, NEXTTURNCONT 0x31760, COSMOSWnd 0x26b34. The
0x26b34 arms for 7 (0x27c2c) and 8 (0x2773e) exist but serve a DIFFERENT sender
(both are map-geometry arms: shared guard `[esi+0xc0] & 0x15 == 0` and
`[0x2e10f8] == 0`, both ending in `call 0x28bd8` which does a squared-distance
test against 0x28/0x14 and repaints). Neither touches the day counter.

### The delivery route (TRIGGER side, fully measured)

`fn 0x2f27d` is the framework control-message dispatcher
(`mov esi,eax; mov [esp+0x308],dx; dec eax; cmp ax,9; ja 0x2f51a;
jmp cs:[eax*4+0x1ee6a8]` — arms read with
`scripts/tP19f_probe.py jumptable 0x1ee6a8 10`: id1→0x2f2ce, id2→0x2f38b,
id3/4/5→0x2f4d6, id6..9→0x2f51a, id10→0x2f499). Inside the id-1 arm:

```
0x2f301 mov eax,esi ; call 0x2f1cc ; test eax,eax ; jne 0x2f336
0x2f31b mov eax,0x2bc35c          ; the WINMGR object (NOT COSMOSWnd — see below)
0x2f320 mov ecx,[esi+0x4b]        ; SENDPARAM1 (= 0 for both buttons, measured)
0x2f323 mov edx,[esi+0x43]        ; SENDMESSAGE pair
0x2f326 mov ebx,[esi+0x47]        ; SENDPARAM2 (= 0, measured)
0x2f329 sar edx,0x10              ; -> 7 for NEXTTURN, 8 for NEXTTURNCONT
0x2f32c call 0x56ad4              ; QUEUED sender -> winmgr queue
```
So a CLICK (framework msg 1) on either button posts its record's SENDMESSAGE id
to the winmgr queue; the pump 0x56b5c then dispatches it to the record's own
class slot +8. tP19f's flowmap wording "sends to the PARENT" should read
"sends to the winmgr object 0x2bc35c" — t337 already established 0x2bc35c is the
winmgr (`winmgr+0x3068` id count / `+0x306a` handles, stride 0x8e;
`winmgr+0x4226` = 18 distinct ids), and my own read of 0x2bc35c+0xa7 gives 0x400,
not a class pointer, which confirms it is not a window record.

### The receiver side (PREDICATE/RESOLVER, measured)

NEXTTURNCONT handler 0x31760: ids 4 and 5 take rect-checked arm 0x31781
(`not dword [esi+0xab]` — a face/state word — then repaint virtual
`[class+0x10]` = 0x1f0e7c, then FALLS THROUGH to 0x336b4). Every other id,
including 8, forwards straight to 0x336b4.

NEXTTURN handler 0x336b4 chain (measured, `tP19e_dump.py 0x336b4 0x33830`):
```
cmp dx,7  jb 0x30f55 / jbe 0x30de2      ; 7 -> 0x30de2
cmp dx,0xe jb 0x30f46 / jbe 0x30dbb     ; 8 -> 0x30f46
cmp dx,0xf     jbe 0x30dd2
cmp dx,0xc9    jb 0x30fa9
cmp dx,0xca    jbe 0x30f26             ; else return 0
```
- **id 7 arm 0x30de2**: `cmp [eax+0x39],0 / je ret-1`; `cmp [eax+0x35],0 / je
  ret-1`; `cmp [eax+0x3d],0 / je ret-1`; then `mov edx,3; call [class+0xc]`
  (repaint) and return -1. **A gated repaint. No send, no day advance.**
- **id 8 in 0x336b4 → 0x30f46**: `cmp dx,0xc / je 0x30edc`, otherwise
  `xor eax,eax; ret` — i.e. **id 8 is explicitly UNHANDLED by NEXTTURN's own
  handler** (returns 0 = not claimed).
- id 1 (press) 0x30d37 sets `[+0x39]=-1, [+0x35]=-1`, repaint edx=0, `call
  0x314e8`; ids 2/3 0x30d63 clear those flags and send `[win+0x41]` (=0x1b for
  NEXTTURN, 0x1c for NEXTTURNCONT, measured) to the winmgr via 0x56730 and
  0x56434.

## F5 (tP19g) — THE DAY COUNTER HAS NO WRITE SITE IN THE PAYLOAD (the real finding)

Full linear sweep of the entire code span (140,190 instructions, byte-precise
capstone walk 0x14bb0..0x82bae — NOT the 36,724-instruction slide-window walk
that earlier probes in this session used, which silently stops at the first
undecodable byte; that difference matters and is why my first sweep saw 13 refs
instead of 67):

- **67 references to the day counter DS+0x12e10 (guest-phys 0x254e10, t249b
  "day == turn"), ZERO of them a write.** Every one is a `mov reg,[0x254e10]`,
  an `add reg,0x254e10` (address arithmetic), or a `cmp`.
- The only writes in the whole span to the counter's neighbourhood are to the
  ADJACENT words: `mov [0x254e0c],edx` at 0x218e8 / `mov [0x254e0c],eax` at
  0x2198b (inside fn 0x218b2) and `mov [0x254e08],-1` at 0x21a08 — that is
  DS+0x12e08/0x12e0c, a different u32 pair.
- 0x21a6b (`mov eax,0x254e10; mov edx,1; call 0x22574`) is an ACCESSOR
  (`call 0x22574` = a 7-stage chained LCG/hash over 0x247924..0x24799c, i.e. a
  seeded per-day value, not an increment); fn 0x21a20 has 24 callers.

So the day does not advance by an `inc [0x254e10]` anywhere in the payload. The
day advance is a REGISTERED-CALLBACK PUMP, measured:
- table base DS+0x2e4724, count DS+0x2e47a4, capacity 0x20;
- registrar fn 0x78060 (`mov [ecx*4+0x2e4724], ebx` at 0x78080, count++ at
  0x78087, overflow guard `cmp ecx,0x20`); exactly ONE caller in the payload:
  **0x21041**, inside fn 0x20fd1, registering `mov eax,0x1e0410` = P0+**0x20fc0**
  (the fn that reads the day counter seven times at 0x21427..0x21564 and calls
  0x226e4 / 0x238e8 / 0x232ec / 0x23388 on it — the campaign per-turn body);
- iterator fn 0x78029: `mov ebx,[0x2e47a4]; mov [0x2e47a4],0x20;` then loops
  `call dword [esp]` over the registered procs in reverse order.

That is the round-advance RESOLVER family: fn 0x20fc0 (the registered per-turn
proc) reached through the 0x2e4724/0x78029 pump. **Neither msg 7 nor msg 8 is on
the path to it**, and no TRIGGER -> PREDICATE chain from either button message
terminates in it.

## F6 (tP19g) — THE PRIOR LIVE WITNESS, RE-READ

docs/OPEN-QUESTIONS.md (the t302 block, run
work/r1/t299-leg-20261105-004605) already witnessed the click live: "End-Turn
fires btn_hdlr on NEXTTURN record with edx=0x7 == windows.txt SENDMESSAGE 7
VERBATIM = positive control; the turn-advancing click fires COSMOS slot 3
edx=0x0". Combined with F8 that reads consistently: the click delivers msg 7 to
NEXTTURN's handler (arm 0x30de2 = repaint), and separately COSMOSWnd's slot +3
(the repaint virtual 0x1e72d0) fires with edx=0. The day tick itself was
witnessed crossing 1086->1087 in t318 but its writer was never armed, and F9
now explains why: there is no instruction to arm a breakpoint on.

## VERDICT (D46) — restated with the addresses

TRIGGER: MEASURED — framework msg 1 on the NEXTTURN/NEXTTURNCONT record posts
record+0x43>>16 (7 / 8) to the winmgr queue (0x2f31b..0x2f32c -> 0x56ad4),
dispatched to the record's own class handler (0x336b4 / 0x31760). Live-confirmed
by t302.
PREDICATE: MEASURED — NEXTTURN id-7 arm 0x30de2 requires `[win+0x39]`,
`[win+0x35]`, `[win+0x3d]` all non-zero (the press/held flags msg 1 sets);
NEXTTURNCONT id-8 arm does not exist (0x30f46 returns 0 for it).
RESOLVER: **UNKNOWN — NOT REACHED FROM EITHER MESSAGE.** The day counter has no
write site; the per-turn body 0x20fc0 runs from the 0x2e4724 callback pump
(registrar 0x78060, single caller 0x21041, iterator 0x78029).
=> **The round-advance behaviour stays D46-BLOCKED.** The correct port stance is
NOT "click advances the turn"; it is "click arms the button (press flags
+0x35/+0x39/+0x3d) and repaints; the day advances in the callback pump". What
couples the armed button to the pump is the open seam.

ANSWER TO tP15 F18(b) (the hover question), now closed by measurement rather
than assumption: NEXTTURNCONT HAS a hover/press state word — ids 4/5 toggle
`[win+0xab]` and repaint through its own paint virtual `[class+0x10]` =
0x1f0e7c. NEXTTURN does NOT: its ids 4/5 arm 0x30e0e is rect-checked and only
forwards `[win+0x45]/[+0x47]/[+0x4b]` to the winmgr, with no face word written.
So "NEXTTURN has no hover face, NEXTTURNCONT does" is publishable.

## NAMED SEAMS LEFT OPEN (do not re-derive)

1. The coupling between the armed NEXTTURN button and the 0x2e4724 day pump.
   Candidates measured but not connected: the button press flags +0x35/+0x39/
   +0x3d, the winmgr pump 0x56b5c, and fn 0x20fc0's own guard at 0x2141d
   (`mov ebx,7; mov edx,0x32` before `call 0x226e4`).
2. `fn 0x2f1cc` (the predicate guarding the framework's msg-1 send) reads
   `[win+0x9ff]>>16` against `[0x2e3ff4]` and `[win+0xa01]`, then calls 0x20080
   on 0x2e110c — unread.
3. NEXTTURNCONT's ids 4/5 `not [win+0xab]` face word vs NEXTTURN's absence of
   one: the port has one shared hover model for both buttons.
4. Sweep-method law learned: a capstone slide-window walk stops at the first
   undecodable byte and silently under-counts (36,724 vs 140,190 instructions
   on this span). Any "no writer exists" claim must use the byte-precise walk
   (`while i<len(code): try disasm at i, advance by ins.size else i+=1`).


## F7 (tP19g) CORRECTION — "ZERO WRITES" was too strong (read this before citing F5)

F5's headline claim is only true of DIRECT writes. scripts/tP19g_turnctr_access.py
(classifies every ref with capstone operand-access bits, coordinate law pinned to
tP19e_dump.py: code bytes at mem[p0+H+0x14bb0 .. +0x82bb0], ins.address IS the
cited code offset, DS 0x242000) measures on save 51.sav:

    total refs 67   writes 0   reads 40 absolute + 27 address-loads

The 27 are `mov eax, 0x254e10` = opcode B8, i.e. LEA-equivalent: they load the
counter's ADDRESS. Destinations measured: callees (0x21a6b->0x22574 with edx=1,
0x52a6c->0x2351c, 0x53f89->0x25d30, 0x55f01->0x24f24, 0x49e1d->0x249b4) and
globals (0x45759->[0x2b6734], 0x45805->[0x2b6738], 0x458a4->[0x2b673c]).
CONSEQUENCE: the day counter's writer exists and is REACHED THROUGH A POINTER;
"no writer in the payload" is FALSE as written and must be quoted as "no direct
write to the absolute operand". The next probe is the callee list above, not
another sweep of the counter.

Also measured while correcting: the callback-pump claim in F5 does NOT hold up.
`call` xrefs to fn 0x78029 / 0x780b9 / 0x20fc0 are ZERO across the whole code
span (E8 scan, correct coordinates), and the only E8 caller of the registrar
0x78060 is 0x21041. The table at runtime-linear 0x40ab74 whose entry is the
iterator's address is a data structure the payload never references by
immediate either. So the per-turn body 0x20fc0's invoker is UNKNOWN, not
"the callback pump" — F5's pump sentence is a hypothesis, superseded by this.
