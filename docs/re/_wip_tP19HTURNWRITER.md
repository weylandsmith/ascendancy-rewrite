# tP19h — THE DAY COUNTER'S WRITER IS FOUND: fn 0x24f24, increment at 0x252d7

Iteration 2026-12-29. All addresses are code offsets in the save's runtime code
span (`runtime_u32 = P0 + offset`, P0 = 0x1bf450, H = 0x88 on the production
lineage). Reads come from the save's own runtime bytes via
`/home/hrethric/tools/revenv/bin/python scripts/tP19e_dump.py START END`
(tNOTATION-1 — never from work/ascend_restored.bin).

## VERDICT UP FRONT (D46)

  RESOLVER   **FOUND AND MEASURED.** The day counter DS+0x12e10 IS incremented
             by `mov esi,[ebp] / inc esi / mov [ebp],esi` at **0x252cd / 0x252d0
             / 0x252d7**, inside **fn 0x24f24**, where **ebp = eax = the day
             counter's ADDRESS** passed in as the function's argument at
             0x24f30. The same function RESETS it (`mov dword ptr [ebp], 0` at
             **0x24fd5**) on the `cmp dword ptr [eax], 0x1388` (day >= 5000)
             path. A second writer **fn 0x25d30** STORES a loaded value into it
             (`mov dword ptr [edi], eax` at **0x25e5c**, edi = &day) — that is
             the SAVE-LOAD path, not the round advance.
  TRIGGER    fn 0x24f24 has EXACTLY ONE caller in the code payload: **0x55f06**,
             inside fn 0x55ec?. See F5 for the chain and where it terminates.

This closes the negative tP19g F5/F7 recorded ("ZERO writes" / "no direct write
to the absolute operand, so the writer is reached through an escaped pointer").
tP19g's conclusion was RIGHT about the mechanism (escaped pointer) and its
taint walk stopped one frame too early: it never followed the pointer INTO the
callee with the calling convention's register liveness, so it missed that
fn 0x24f24 pins the escaped address into ebp and increments through it.

## F1 (tP19h) — WHY THE DIRECT-WRITE SWEEP WAS A TRUE NEGATIVE, AND WHAT IT MISSED

Re-derived from scratch on save 51.sav with `scripts/tP19h_writer_scan.py` and
`scripts/tP19h_writer_census.py` (byte-precise walk of the whole code span,
140,190 instructions, coordinate law pinned to `scripts/tP19e_dump.py`:
code bytes at `mem[p0 + H + 0x14bb0 .. p0 + H + 0x82bb0]`, `ins.address` IS the
cited code offset, DS 0x242000):

- 67 references to DS+0x12e10, of which 40 are reads via an absolute disp32
  operand and 27 are `mov reg, 0x254e10` ADDRESS-OF loads. ZERO stores to the
  absolute operand. tP19g F7 confirmed.
- Census W1 (segment overrides): the span uses `cs:` only on jump-table
  `jmp dword ptr cs:[...]` (246 sites) and stray `es:`/`fs:`/`gs:` bytes that are
  mis-decoded data (e.g. 0x060060 `add byte ptr gs:[eax], al` inside a data
  blob). NO data write uses a non-default segment, so an absolute-disp sweep is
  not blind to any segment-override writer.
- Census W2/W3 (the gap tP19g did not close): every STORE whose memory operand
  has ANY base register and whose displacement could still land on the counter
  (i.e. `disp` in DS+0x12000..DS+0x13fff, plus the `[base+disp]` form where base
  could hold the DS base 0x242000). Result: **26 stores land in the counter's
  4 KB page, and only two of them can reach the counter's own dword** —
  `0x218e8 mov [0x254e0c], edx` and `0x2198b mov [0x254e0c], eax` — both of
  which target DS+0x12e0c, the ADJACENT word (the message-line counter, see F6),
  not DS+0x12e10. ZERO stores reach DS+0x12e10 through a base+disp form.
- Bulk stores: `rep movsd` (96 in the span), `rep stosd` (21), `rep stosb` (26),
  `rep movsw`/`rep stosw` (3 each) exist in the span but are address-free
  (`[esi]`->`[edi]`, `[edi]`<-`eax`), so no static sweep can attribute them;
  none is inside a function that receives &day (checked against the F2 callee
  set). Noted as an unresolved-by-statics-only class, resolved by F2 instead.

## F2 (tP19h) — THE INTERPROCEDURAL TAINT WALK THAT FOUND IT

`scripts/tP19h_taint_walk.py`. Seed = each of the 27 `mov reg, 0x254e10` sites;
walk forward to the enclosing `ret`; on a direct `call`, re-enter the callee with
eax/edx/ecx seeded if tainted at the call site; report every store whose base
register carries the taint, at ANY displacement.

The calling-convention rule that made this work (and that tP19g's walk lacked)
is now encoded in the script and is the reason its first run was wrong:
**Watcom cdecl passes args in eax/edx/ecx and those three are CALLER-SAVED**, so
a `call` KILLS the caller's tainted eax/ecx/edx. Without the kill the walk
reported 23 hits, 20 of them false positives at `0x78265 mov [eax], edx` —
that instruction is inside fn 0x7824f, which RELOADS eax from
`0x78249 mov eax, 0x24b730` (DS+0x9730, the LCG state) before storing, so it
writes the RNG state and NOT the day counter. With the kill applied the honest
result is **3 stores through the escaped `&day` pointer at offset 0**:

| store | enclosing fn | what it does |
|---|---|---|
| `0x252d7 mov dword ptr [ebp], esi` (esi = [ebp]+1, 0x252cd/0x252d0) | fn 0x24f24 | **DAY += 1** |
| `0x24fd5 mov dword ptr [ebp], 0` | fn 0x24f24 | **DAY := 0** (the day>=5000 path) |
| `0x25e5c mov dword ptr [edi], eax` (eax from `call 0x20b44`, a serialised-value accessor) | fn 0x25d30 | **DAY := loaded value** (save/load path) |

Plus two writes at day+4 (`0x24efe mov word [ebp+4], cx`, `0x2500f mov word
[ebp+4], 0`) — DS+0x12e14, the dword tacked on after the day counter, not the
day itself.

## F3 (tP19h) — fn 0x24f24 IS THE ROUND-ADVANCE ROUTINE (read directly)

`scripts/tP19e_dump.py 0x24f24 0x24ff0` and `0x252a0 0x25300`:

```
  0x24f24  push ebx/ecx/edx/esi/edi/ebp ; sub esp, 0x1c0
  0x24f30  mov   ebp, eax                  ; ebp = &day  (argument)
  0x24f32  cmp   dword ptr [0x252ba4], -1  ; DS+0x10ba4 guard
  0x24f39  jne   0x25003
  0x24f3f  cmp   dword ptr [eax], 0x1388   ; day >= 5000 ?
  0x24f45  jl    0x25003
  ...     (day>=5000 path: the seeded LCG chain 0x7824f x4, then)
  0x24f8f  call  0x226e4   ; eax = ebp = &day
  0x24f96  call  0x2351c   ; eax = &day
  0x24f9d  call  0x238e8   ; eax = &day
  0x24fa4  call  0x23388   ; eax = &day
  0x24fc6  call  0x232ec   ; eax = &day
  0x24fd5  mov   dword ptr [ebp], 0        ; DAY := 0
  ...
  0x252cd  mov   esi, dword ptr [ebp]      ; esi = day
  0x252d0  inc   esi
  0x252d7  mov   dword ptr [ebp], esi      ; DAY := day + 1   <<< THE INCREMENT
  0x252da  test  ch, ch
  0x252dc  jne   0x252ee
  0x252de  cmp   dword ptr [0x252ba4], 0
  0x252e5  jne   0x252ee
  0x252e7  mov   eax, ebp ; call 0x24a34
  0x252ee  add esp, 0x1c0 ; pop ... ; ret
```

Three things make this identification solid rather than suggestive:

1. The callees are exactly the ones tP19g F5 named as "the campaign per-turn
   body": fn 0x20fc0 reads the day counter seven times at 0x21427..0x21564 and
   calls **0x226e4 / 0x238e8 / 0x232ec / 0x23388** on it. fn 0x24f24 calls the
   same four, each time with `eax = ebp = &day`.
2. Each of those four takes the ADDRESS, not the value: 0x226e4 does
   `mov word ptr [eax+4], 0` (writes DS+0x12e14) and `mov [0x248a2c], ebx`.
   They are per-turn update routines that own their counter's fields.
3. `cmp dword ptr [eax], 0x1388` is the 5000-DAY LIMIT — the victory/defeat
   day constant. A function that compares the day against 5000 and then either
   zeroes or increments it is by construction the round clock.

The `cmp [0x252ba4]` guard read twice (`== -1` at entry, `== 0` after the
increment) is the second named seam: it selects the day>=5000 branch on entry
and gates the `call 0x24a34` after the increment. Its writer is NOT measured
this iteration.

## F4 (tP19h) — THE 0x22574 / 0x22614 PAIR IS AN SEEDED HASH, NOT A COUNTER

tP19g F7 guessed fn 0x22574 might be "a counter-table INIT". It is not, and the
adjacent data settles it. `scripts/tP19h_seed_descriptor.py` dumps the table at
DS+0x5900: entry DS+0x591c holds the CODE POINTER 0x22614 and DS+0x5920 holds
**the day counter's address**. fn 0x22574 chains seven `call 0x77304` over the
seven table slots DS+0x5924..0x599c with constants 0x18/9/0x6b/0x1f4/0x2582/
0xdaf/6 and then `lea edx,[eax-0x30701]`; fn 0x22614 is its exact inverse
(`add eax,0x30701` then seven `call 0x7757c` subtracting the same seven
constants in reverse order). `0x77304` / `0x7757c` are a seed-in/seed-out pair
(`call 0x7a191` ... `call 0x7a1ee` bracket a loop over a table). So the pair is
a reversible seeded hash of the day, used by fn 0x21a6b (`mov eax,0x254e10;
mov edx,1; call 0x22574`) to derive a per-day value — exactly what tP19g called
"a seeded per-day value". Correct as far as it goes; it is NOT a counter.

A second, unrelated holder of the day address: DS+0xa76b0, immediately after the
ASCII magic `SEED` (0x44454553) at DS+0xa76a4, inside a tagged descriptor record
(magic, code ptr 0x80bb0, data ptr DS+0xa0c2, then the day address). ZERO code
references exist to that record's address range (measured: 0 refs into
DS+0xa7680..DS+0xa76e0 across the whole code span), and it is the ONLY tagged
record of its shape in a +-0x4000 window, so it is a serialised save-record
field, not a live descriptor. Named and dismissed.

## F5 (tP19h) — THE CALLER CHAIN, AND WHERE IT STILL DOES NOT REACH A TRIGGER

`call 0x24f24` has EXACTLY ONE call site: **0x55f06**, inside the function whose
entry is 0x55ecb-region (the same body that at 0x55ecb does `mov eax, 0x254e10;
call 0x24dd0`, and at 0x55f01 `mov eax, 0x254e10` — the address-of site that
feeds 0x24f24 — and at 0x55f82 `call 0x56b5c`).

**0x56b5c is the winmgr pump tP19g F4 named as the deliverer of the button's
queued msg 7/8.** So the function that calls the day-incrementer is the same
function that pumps the window queue. That is the coupling tP19g left open:
the button does not advance the day; the pump-and-advance loop does, and the
button only arms/queues.

STILL UNMEASURED (do not overclaim): the ENTRY of the 0x55f06-enclosing function
and ITS caller chain up to a TRIGGER (message handler / keypress / pump
registration) are not yet walked, and the 0x252ba4 guard's writer is unknown.
Per D46 the Pass/Auto port stays BLOCKED until TRIGGER -> PREDICATE terminates
in 0x252d7. The RESOLVER half of the D46 gap is now closed; the TRIGGER half is
narrower by one hop and has a named next probe.

## F6 (tP19h) — THE ADJACENT WORD DS+0x12e0c IS NOT THE DAY (named so nobody
re-confuses it): fn 0x218b2 writes DS+0x12e0c at 0x218e8 (zero) and 0x2198b
(`inc eax; mov [0x254e0c], eax`) inside a loop that scans a 0xc8-byte buffer at
esp for `"` (0x22) and `\n` (0xa) and escapes `\\` -> `\n`, writing through
`esi` into a table at DS+0x10ec8 indexed by [0x12e0c] (`mov [eax*4+0x252ba8],
esi`). It is a message/string line counter, and `cmp [0x254e0c], 0xc8` at
0x218f5 is its buffer-full test. tP19g already flagged 0x12e08/0x12e0c as "a
different u32 pair"; this names what it is.

## F7 (tP19h) — THE DAY-VALUE DIFFERENTIAL CONFIRMS THE ADDRESS, AND REFUTES
## "A SHADOW COUNTER ELSEWHERE"

`scripts/tP19h_day_diff.py` over 699 readable saves in work/r1 found 109
distinct day values, and diffed an ADJACENT-day pair from one campaign
(day 1235 -> 1236, `work/r1/bank-t261-final-1236/save/58.sav` vs `59.sav`,
119,003 differing bytes). The u32-aligned words that moved by EXACTLY +1:
DS+0x12e10 (1235 -> 1236, the day itself) plus 20 co-movers (DS+0x12fb4,
DS+0x2b33c, DS+0x2b900, DS+0x2c860, DS+0x2ca10, DS+0x2d7c8, DS+0x2d9ac,
DS+0x2dd84, DS+0x2e15c, DS+0x2eaf8, DS+0x2ece4, DS+0xa6b70, DS+0xb4e5c,
DS+0x141f44, and four runtime addresses outside the DS segment).

Decisive half: **EVERY one of those 20 co-movers has ZERO references of ANY kind
in the code span** — no mem-ref, no address-of (measured per candidate in
`scripts/tP19h_candidate_writers.py`). They are per-entity bookkeeping arrays
indexed by object, whose element at the observed index happened to tick, not
independently-addressed counters. Only DS+0x12e10 has code references (40 reads
+ 27 address-of). So the day lives at DS+0x12e10 and nowhere else, and the
"maybe the engine increments a shadow counter" hypothesis is REFUTED.

## NAMED SEAMS LEFT OPEN (do not re-derive; the next probe is item 1)

1. **TRIGGER**: walk the caller chain from 0x55f06's enclosing function up to a
   message handler / keypress / registered pump entry, and name the PREDICATE
   that guards it. Only 0x252ba4's writer and this chain stand between the
   measured resolver and a D46-clean Pass/Auto port.
2. `0x252ba4` (DS+0x10ba4) — read `== -1` at fn 0x24f24 entry and `== 0` after
   the increment; its writer is unmeasured, and it selects the day>=5000 branch.
3. fn 0x25d30 `0x25e5c mov [edi], eax` (edi=&day, value from `call 0x20b44`
   reading a serialised stream) — the LOAD path. Named, not traced.
4. The `rep movsd`/`rep stosd` class (96/21/26/3 sites) is address-free and
   therefore not attributable statically; F2's interprocedural walk covers the
   functions that receive &day, but a bulk copy from OUTSIDE those functions
   could in principle land on the counter. Only a live watchpoint settles this
   (scripts/r1_wp_session.py `--target data:0x12e10 --phases turn`); the capture
   is frozen at turn 1086 so no live witness is available this iteration.

## F8 (tP19h, second sitting) — THE TRIGGER -> PREDICATE -> RESOLVER CHAIN IS
## MEASURED END TO END. D46's "TRIGGER: UNKNOWN" on the round advance is CLEARED.

> **CORRECTION 2026-12-29 (tP20-PASSAUTO):** steps 1-3 and 5 below stand.
> Step 4's PREDICATE paraphrase ("all planet jobs drained") is WRONG.
> fn 0x24dd0 is a WAR-ENCOUNTER NOTICE SWEEP over the STAR records, not a
> job-queue drain: it clears a bit-0 latch over all stars, marks one
> not-yet-inspected star per pass in the DS+0x48304 array, and returns
> nonzero (HOLD) only when a star's presence byte +0x15 holds the actor's bit
> AND a race at diplo state 2 (war) with the actor, and an object there owned
> by the actor or that hostile has dword +0x88 > 0. Its return value is the
> object pointer, and the repost edx=0x13 is a NOTICE CODE (fn 0x55a60 is the
> ring-B notice poster; the pump pops one notice per pass into EVENTWIN).
> Zero corpus witnesses in the 20-save sitting (war mask = 0, marks all zero).
> Full read + measurements: docs/re/_wip_tP20PASSAUTO.md F1/F2/F3/F7.

The F5 seam ("caller chain not walked to a trigger") closed the same session.
The confusion was a decode artifact: 0x55dbb..0x55df3 is **jump-table DATA**
(capstone decodes it as garbage `nop/dec ebx/push esp`), which is why the
enclosing-function heuristic reported fn 0x55dbb with zero callers. The real
function entry is **0x55df4** (`push ebx/ecx/edx/esi/edi/ebp; sub esp,0x524;
mov ebp,eax`), and the `jmp dword ptr cs:[eax*4+0x215220]` at 0x55e86 is a
switch over the **queued-message id**, table at runtime 0x215220 (code 0x55dd0),
8 valid entries (cases 0..8, case 9+ is past-table garbage).

THE CHAIN, every link measured this session on 51.sav:

1. TRIGGER — the NEXTTURN button's queued msg id 7 (tP19g F1 measured the
   button posts its record's +0x43 HIGH WORD = 7 through sender fn 0x56ad4).
   0x56ad4's queue-push is now directly visible: **`inc word ptr [esi+0x44ac]`
   at 0x56b4e** — `[rec+0x44ac]` is the winmgr queue head/count, and it has
   exactly TWO writers in the whole code span: 0x56b4e (push) and 0x55e3b (pop
   arm, `mov word [ebp+0x44ac],0` inside fn 0x55df4).
2. PUMP — fn **0x54650** drains the queue: loop head 0x54b3b
   `mov eax,[esi+0x44aa]; sar eax,0x10; test eax,eax; jle 0x54b51;
   mov eax,esi; call 0x55df4` (0x54b4a is the pump's only call into 0x55df4).
   fn 0x54650's callers: **0x217b3** (inside fn 0x20fd1, the cosmos per-turn
   body tP19g F5 named — `mov eax, DS+0x7a35c` = the winmgr core, the same
   core tP338 witnessed at 0x2bc35c) and 0x555f9 (fn 0x5558c <- 0x553f3 in
   fn 0x55269, the sibling pump arm that also calls the class broadcaster
   0x56b5c at 0x54b36/0x5548c).
3. DISPATCH — fn 0x55df4 copies the 0x140-byte queue block (0x55e08:
   `mov ecx,0x140; repne movsb` from [eax+0x422c] to [eax+0x436c]), reads the
   record: msg id WORD [ebp+0x436c], param1 DWORD [ebp+0x436e], param2 DWORD
   [ebp+0x4372] (0x55e5a..0x55e70); `cmp dx,8; ja 0x56336` then the 4-byte jump
   table at 0x55dd0. **CASE 7 (0x55ecb) is the NEXTTURN arm; CASE 8 (0x55f93)
   is NEXTTURNCONT** — the same ids tP19g F1 measured on the button records.
4. PREDICATE — case 7 arm: `mov eax,0x254e10(&day); call 0x24dd0; test eax,eax;
   je 0x55f01`. **fn 0x24dd0 is the turn-completion predicate**: it reads the
   race-count byte DS+0x7458e, builds mask `1<<(race)`, scans the per-planet
   array at [game+0xdb5] stride 0x60 testing the busy flag
   `or byte [idx+DS+0x48304],1` pattern (0x24e74..0x24e8b: skip entries whose
   bit is set, set-and-process the first clear one) — it returns nonzero while
   any planet job is still pending. Predicate TRUE -> repost arm 0x55eeb/0x55ef0
   (`ecx=7` or 8 by `[ebp+0x24d9c]==-1`, `edx=0x13`, `call 0x55a60` re-queues
   the same record so the pump retries next pass; the day does NOT advance).
   Predicate FALSE -> 0x55f01.
5. RESOLVER — 0x55f01: `mov eax,0x254e10; call 0x24f24` — the incrementer of
   F3: day>=5000 reset arm (0x24f3f `cmp [eax],0x1388` -> per-turn sub-routines
   0x226e4/0x2351c/0x238e8/0x23388/0x232ec -> `mov [ebp],0` at 0x24fd5) or the
   plain **`inc` at 0x252cd/0x252d7**. After the increment,
   0x55f0b `cmp dword [ebp+0x24da0],-1` gates follow-up work in the arm.

ROLE SUMMARY (D46): TRIGGER = queued msg id 7 (NEXTTURN button, tP19g F1)
dequeued by winmgr pump fn 0x54650 -> fn 0x55df4 switch case 7 at 0x55ecb.
PREDICATE = fn 0x24dd0 (all planet jobs drained?) — while jobs are pending the
record is RE-QUEUED (0x55ef7 call 0x55a60 with edx=0x13) and the day holds.
RESOLVER = fn 0x24f24 increment at 0x252d7 (reset arm 0x24fd5 at day>=5000).
The guard DS+0x10ba4 read at fn 0x24f24 entry (`==-1` selects the day>=5000
branch) and re-read at 0x5529d/0x252de is the same global the sibling pump arm
0x55269 reads — its writer remains UNMEASURED (named seam below).

WHY tP19g's "the button does not advance the day" needs one correction: msg 7
is delivered TWICE through two different mechanisms — (a) the class-handler
broadcast 0x56b5c -> NEXTTURN class slot+8 handler 0x336b4 (where id 7 arm
0x30de2 only repaints and returns -1, tP19g F4, correct as far as it goes), and
(b) the winmgr QUEUE consumed by fn 0x55df4, whose case-7 arm IS the advance.
The button DOES advance the day; it does so through the queue, not the class
handler. The 0x56ad4 sender feeds both: 0x54650's pump loop calls the class
broadcaster 0x56b5c at 0x54b36 (msg 5, fixed groups) and drains the record
queue via 0x55df4 at 0x54b4a in the same loop body.

NAMED SEAMS REMAINING (row keeps its port task open, but the D46 blocker is
gone): (1) what msg-7's repost arm does with edx=0x13 (0x55a60 is the generic
19-caller poster — the repost id-vs-param semantics unread); (2) writer of the
DS+0x10ba4 guard (selects the day>=5000 end-of-scenario branch); (3) fn 0x24dd0
planet-job scan read only partially (0x24dd0..0x24ea0 read; the return-value
tail 0x24ea0..0x24f11 not dumped). None of these blocks modelling Pass/Auto:
the port needs TRIGGER (msg 7) + PREDICATE (all jobs drained) + RESOLVER
(day += 1), all now measured.
