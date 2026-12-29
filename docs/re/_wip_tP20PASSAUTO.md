# tP20-PASSAUTO — THE MSG-7 HOLD PREDICATE IS A WAR-ENCOUNTER SWEEP, NOT A JOB QUEUE

Iteration 2026-12-29. Assignment: tP20-PASSAUTO-PORT (STATE.md NEXT ACTION),
which inherited the tP19h paraphrase "PREDICATE fn 0x24dd0 = race-count mask
over the planet job array, busy bit ... Nonzero (jobs pending) -> the day
HOLDS". THIS ITERATION READS fn 0x24dd0 END TO END AND THAT PARAPHRASE IS
WRONG. All addresses are save-runtime code offsets (P0=0x1bf450, H=0x88,
DS=0x242000, read via scripts/tP19e_dump.py per tNOTATION-1). Data reads use
`mem[DS+H+off]` — the blob is header-offset by H (an H-less read of DS+0x12e10
returns 0 and looks like "no data"; it is not).

## F1 (tP20) — fn 0x24dd0 VERBATIM, WHOLE BODY (0x24dd0..0x24f21)

    0x24ddc  ebp = eax = &day (DS+0x12e10)
    0x24dde  cl  = byte DS+0x7458e            ; THE ACTOR RACE
    0x24ded..0x24df6  byte[esp+0x1b0] = 1 << actor          ; SELF MASK
    0x24dff  eax = DS+0x12e16 + 247*actor     ; 247 = 0xf7 stride math
    0x24e08  esi = ebp + 0xdb5 = DS+0x13bc5   ; THE RECORD ARRAY BASE
    0x24e0e  call 0x439f4                      ; eax -> WAR MASK (F2)
    0x24e13  byte[esp+0x1ac] = al
    0x24e1a  if (word[ebp+2] == 0)              ; DS+0x12e12 = SWEEP-ACTIVE FLAG
    0x24e26..0x24e48  for i < word[ebp+0x3335]: and byte[i+DS+0x48304], 0xfe
                     ; SWEEP RESET: clear bit0 of every record mark
    0x24e4a  dx = word DS+0x16145              ; RECORD COUNT (50 in every save
                                               ; of the sitting = the STAR count)
    0x24e58  count <= 0 -> return 0
    LOOP 0x24e5d..0x24f10 over records i (esi += 0x60 each pass):
    0x24e74  al = byte[i + DS+0x48304] ; bit0 set -> SKIP (already swept)
    0x24e84  or  byte[i + DS+0x48304], 1       ; MARK swept (one inspection/day)
    0x24e8b  al = byte[esi+0x15]               ; RECORD PRESENCE MASK (races
             test edx, 1<<actor  -> skip       present in the system, byte +0x15)
    0x24e9f  test edx, war_mask -> skip        ; must hold BOTH me and a hostile
    0x24eac  eax = record, edx = esp -> call 0x22304   ; COLLECT the objects AT
                                               ; this star (F3), count in eax
    0x24ebb..0x24ec1  for each collected object:
    0x24ec8  owner = word_high([[obj+0x54]])   ; owner RACE of the object
    0x24ed4  owner == actor -> ACCEPT
    0x24ed8  else require diplo byte [RT + 247*actor + 0x1c0 + owner] == 2
    0x24eee  and dword [[obj+0x88]] > 0        ; THE PENDING TERM
    0x24ef7  cx = word[ebp+4]; inc cx; mov word[ebp+4],cx   ; DS+0x12e14 += 1
    0x24f02  return eax = the object ptr (NONZERO -> the day HOLDS)
    0x24f11  return 0                          ; nothing found -> day ADVANCES

SO THE PREDICATE IS NOT "planet jobs pending". It is:
  "does some star system, not yet inspected in this sweep, contain BOTH the
  current actor AND a race at war with the actor, and hold an object of ours
  or of a hostile whose [+0x88] counter is non-zero" — a WAR-ENCOUNTER HOLD.
The `or byte [...+DS+0x48304],1` that tP19h read as a "busy bit" is a
SWEEP MARK (set once per system per pass, cleared wholesale at the head when
the sweep flag DS+0x12e12 is 0), and the DS+0x12e14 word tP19h F2 found the
predicate writing (0x24efe) is the ENCOUNTER COUNT of the current sweep.

## F2 (tP20) — THE WAR MASK: fn 0x439f4 (0x439f4..0x43a4a, read whole)

    esi = eax = RT + 247*actor;  bl = mask;  count = word DS+0x13b98 (races)
    for i < races:
        if i == byte[esi]                          -> skip   (self index)
        if dword[RT + 0x1ee*i + 3] == -1           -> skip   (excluded race)
        if byte[esi + 0x1c0 + i] != 2              -> skip   (NOT at war)
        mask |= 1 << i
    return bl
So the mask is ALIVE races whose diplo status byte toward the actor is 2
(war). NOTE the two strides are both real: 0xf7 (247) in the diplo-offset math
and 0x1ee (494) for the record field at +3 — fn 0x439f4 uses both, so neither
is a decode artifact.

SAVE MEASUREMENT (scripts run on 41/51/60.sav, identical in all 20 of the
sitting): actor byte 0, races word 4, diplo row for actor 0 = [self=0, 1, 1,
2] — race 3's status IS 2 (war) but its +3 dword is -1, so it is excluded —
WAR MASK = 0 in every save, so fn 0x24dd0 returns 0 and the day advances on
every msg 7. That is exactly what the sitting shows (day 1086 advanced per
click, sweep word DS+0x12e14 = 0, mark array DS+0x48304 all zero). The hold
is REACHABLE only with a live race at war co-present with the actor; the
sitting's saves cannot witness it (the playcap's relation matrix
states=[[0,1,1,2],...] is the DIPLO state, and the one state-2 pair is dead).

## F3 (tP20) — THE OBJECT COLLECTOR fn 0x22304 (0x22304..0x223a1, read whole)

    eax = the STAR RECORD (DS+0x13bc5 + 0x60*i), edx = output pointer array
    OBJ = DS+0x3a095 stride 0x162, count = word DS+0x4348b (30 in the sitting)
    for each object j (skips [obj+0x54] high == -1 and a live-count cap
    [DS+0x43489]>>16):
      kind = byte[obj+0x58]
      kind 1,2,3: match when ([[obj+0x59]+0xa]>>16)*0x60 + DS+0x13bc5 == record
                  (the object's OWN record points at a star index — a thing
                  BELONGING to a colonised world)
      kind 4:     match when [obj+0x59] == record   (the parent-star pointer
                  law ships.md S297-A — a ship/fleet sitting in the system)
      else: skip
    returns the count and fills the out array.
So the swept objects are the per-star objects (kinds 1/2/3 = world-owned
things, kind 4 = in-system ships) — the "co-presence" test is over objects,
not over a per-star job queue.

## F4 (tP20) — CASE 7 AND CASE 8 SIDE BY SIDE (0x55ecb / 0x55f93, read whole)

CASE 7 (NEXTTURN, msg id 7):
  predicate 0x24dd0 nonzero -> REPOST (ecx = 8 if latch [core+0x24d9c]==-1
  else 7, edx=0x13) and return: THE DAY HOLDS, retried next pump pass.
  predicate zero -> 0x55f01 call 0x24f24 (day += 1 / day>=5000 reset).
  THEN 0x55f0b: if [core+0x24da0] == -1, for EVERY race != actor
  (word DS+0x13b98 count, race record RT+0x1ee*r, ebx=-1):
      0x55f50 call 0x46524(race_rec, -1)   and   0x55f6e call 0x46354(race_rec, -1)
  — THE OTHER SPECIES ACT HERE, inside the day-advance arm. This is the
  vendor's "other species get a chance to act" leg that OQ-PANECTRL recorded
  as TRIGGER UNKNOWN for Pass: it is not triggered by Pass at all, it is the
  day-advance arm's per-race loop.
  0x55f75 then broadcasts msg 13 to every window class (0x56b5c, edx=0xd) and
  0x55f89 calls 0x55020.

CASE 8 (NEXTTURNCONT, msg id 8) DOES NOT ADVANCE THE DAY AT ALL:
  predicate nonzero AND [DS+0x10ba4] == 0 -> repost itself (edx=0x13, ecx=dx=8)
  predicate zero (or guard != 0)          -> 0x55fc0 `not dword [ebp+0x24d9c]`
  i.e. the CONT button's message TOGGLES THE CONTINUANCE LATCH, and the toggle
  is DEFERRED (re-posted) while the day is held by an unresolved encounter.
  The frame pump 0x54b79..0x54ba3 then posts msg 7 every pass while the latch
  is -1 (tHALT-1 H4). So: msg 8 = arm/disarm, msg 7 = the advance itself.

## F5 (tP20) — 0x55020 IS THE CONTINUOUS-ADVANCE RATE READOUT, not game state

0x55020 (eax = the winmgr core): gated on [core+0x24d98]==-1; increments
DS+0x7a34c; at 10 it computes 1000 / (DS+0x7a354 - DS+0x7a350) (ticks per
elapsed), resets the counter, formats string DS+0x2cdb via 0x76c79 into
DS+0x6a3c, and draws via 0x2f670 / 0x2fb38 (the 0x1e/0x96/0xa geometry). It
is the turns-rate display that runs while the CONT latch is armed. PRESENTATION
ONLY — no state mutation. (t631-ADVSPD measured the rate from the outside;
this is the vendor's own readout of it.)

## F6 (tP20) — [core+0x14] IS THE VIEWED STAR RECORD'S PRESENCE WORD (F6 of
## _wip_tP10PANECTRLS CLOSED, MEASURED)

[DS+0x43504] (ships.md S297-A: the current-system star pointer) reads
0x256825 in EVERY save of the sitting (41..60.sav, header-offset-correct read
`mem[DS+H+off]` — an H-less read returns 0 and looks like "no data").
0x256825 - (DS+0x13bc5) = 0xC60 = 33 * 0x60 -> STAR RECORD 33 exactly. So the
Pass/Auto predicate 2 `edx = u16 [core+0x14]; test edx, 1<<actor` tests the
STAR RECORD's bytes +0x14 (low byte) / +0x15 (high byte) — the same presence/
sensed pair the sweep 0x24dd0 tests at 0x24e8b (`[esi+0x15]`) and the pump
refill 0x222a4 ORs (`al=[rec+0x15]; ah=[rec+0x14]; or al,ah` then bit-per-race).
MEASURED on the sitting: star 33 +0x14 = 0x01, +0x15 = 0x00, actor byte 0 ->
bit 0 SET, predicate 2 PASSES. Star-record scan over all 50 records: +0x14 in
{1,2}, +0x15 in {0,3} — per-race bitmaps, exactly the fn 0x222a4 fill law
(word[i] = race i for every race whose (presence|sensed) bit i is set — the
refill builds a RACE-INDEX list, not a ship list; see F8).
The mask is NOT "races that have not yet passed": it is the viewed star's
presence/sensed bitmap, read identically at three sites (Pass gate 0x159b2,
pump refill 0x222a4, sweep 0x24e8b).

## F7 (tP20) — THE MSG-7 HOLD IS THE WAR-ENCOUNTER NOTICE SWEEP (the
## assignment's "all planet jobs drained" premise is REFUTED)

fn 0x24dd0 in full (F1 above) sweeps STAR RECORDS (count word DS+0x16145 ==
the star count, 50/50 in the sitting — matches diplomacy.md 18.2's
"CLEARs bit0 on ALL 50 stars ... r206_mark_context_census"), marking a
one-inspection-per-day latch byte per star in the DS+0x48304 array, and
returns nonzero when it finds a star where:
  (a) the star's presence byte +0x15 holds BOTH the actor's bit AND a bit of
      the WAR mask (fn 0x439f4: alive races (dword [RT+0x1ee*i+3] != -1) whose
      diplo byte toward the actor == 2, self excluded); and
  (b) an object at that star (fn 0x22304: kinds 1/2/3 via their own record's
      star index, kind 4 via the parent-star pointer law) is owned by the
      actor OR by a race at war with the actor (diplo byte == 2), and its
      dword +0x88 (POWER per combat.md's field table) is > 0.
On a hit it bumps the sweep counter word [day+4] (0x24ef7/0x24efe — the word
tP19h F2 logged as "day+4 written at 0x24efe" IS this counter) and RETURNS the
object pointer nonzero. The msg-7 arm then RE-POSTS command 0x13 (0x55ef0
edx=0x13 -> fn 0x55a60 = the ring-B NOTICE poster, ring at [core+0x4758]
write-idx/[+0x475a] read+count, 10-byte entries at +0x475e) and the day HOLDS;
the pump's notice leg 0x54b51..0x54b74 pops one notice per pass into EVENTWIN
(0x55b23 = the "EVENTWIN" window name string), and the notice consumer 0x55ae8
re-posts command 7 for type-7 entries (0x55bd7..0x55beb) or ARMS the
continuance latch [core+0x24d9c]:=-1 for the others (0x55bf5).
The sweep MARKS are cleared wholesale by the day-advance routine itself:
fn 0x24f24's normal path 0x25003 `mov ebx,0x64; mov eax,DS+0x48304; xor
edx,edx; call 0x76e30` (memset 100 bytes = the 50-star mark array) +
`mov word [ebp+4],0` — so the sweep restarts each day and holds the clock
ONE STAR PER PUMP PASS until every star has been inspected.
CORPUS STATE (all 20 saves of the sitting, header-offset-correct reads;
instrument scripts/tP20_pred.py, verified on 41/51/60 + the full 20):
actor byte 0, sweep marks DS+0x48304[0..11] all 0, sweep counter [day+4] = 0,
sweep-active word [day+2] = 0, star count 50, objects 30. THE PREDICATE
CANNOT FIRE IN THIS SITTING, and the reason is the ALIVE test, not the diplo
row: the actor's diplo row read at the fn 0x439f4 row stride (248 bytes, from
the shl5/sub/shl3 address math — NOT the 494 race-record stride) is
[self=0, 1, 1, 2], i.e. race 3 IS at war (status 2), matching the playcap
timeline's relation row; but race 3's exclusion dword [RT+0x1ee*3+3] is
0xFFFFFFFF in all 20 saves, so fn 0x439f4 skips it and the WAR MASK IS 0 —
the sole belligerent is a dead/excluded race. Predicate returns 0, the day
advances every press, which is exactly what the sitting shows (day 1086).
CONSEQUENCE FOR THE PORT: the port's click->advanceOnce()->Campaign::advance()
is ALREADY faithful for every corpus-witnessed state (predicate returns 0 ->
day += 1). Adding an "all jobs drained" gate to advanceOnce() — the STATE.md
assignment's instruction — WOULD BE WRONG: no such predicate exists. The
encounter-notice HOLD is real vendor behaviour but has ZERO witnesses in the
corpus (diplomacy.md 18.2's honest negative stands: zero witnesses in the
20-save corpus) and the port has no per-star notice-sweep state, so it stays a
NAMED SEAM, not a ported gate.

## F8 (tP20) — THE PASS/AUTO PUMP IS A PER-RACE ROUND-ROBIN OVER THE STAR'S
## PRESENT RACES (fn 0x16e4c + refill fn 0x222a4, read whole)

Refill fn 0x222a4 (eax = star record, edx = array): `al=[rec+0x15];
ah=[rec+0x14]; or al,ah`, then for race i < [DS+0x13b98]: if bit i set ->
word array[i] = i, count++. So the pump's "[win+0xd8] ship list" (tP10-
PANECTRLS F7's paraphrase) is actually a RACE-INDEX LIST of the races present
or sensed at the viewed star, and the count [win+0xd6] is that popcount.
The pump 0x16e4c then per call: `eax = hi([win+0xd8 + cursor*2]) * 0x1ee +
RT` = THE RACE RECORD (stride 0x1ee from DS+0x12e16 — the same table the sweep
and fn 0x439f4 use), and calls fn 0x41260 (core, race_rec, &out) — the order
issuer. fn 0x41260's head re-checks presence (1<<[race_rec] vs
[star+0x14]|[star+0x15], 0x4129d..0x412c0 -> return if absent), collects the
star's objects via the SAME fn 0x22304, keeps only objects whose owner word
([obj+0x54]>>16) == this race (0x4134a), skips power-zero ([obj+0x88]<=0) and
kind-1 objects, accumulates power/moves, and flags -1 when any kept object
has an outstanding order byte [obj+0x5d] != 0.
SO: Pass = "advance the race cursor one step and run ONE race's order round at
this star" (help.txt batpass verbatim: "Other species in the system will have
a chance to act when you press Pass"); Auto sets [win+0x104]:=-1 so the pump
keeps re-running from the refill (0x16f18 clears the flag when NO slot in
[win+0xe8+4i] holds -1, i.e. when no present race still has an outstanding
order — "continuous Repeat Move" per help.txt batauto). The cursor word is
[win+0xd4] hi-half (inc at 0x16e5e, reset 0 at refill 0x16f65); Auto also
pre-sets [win+0xd4]:=-1 so its first pass refills.

## F9 (tP20) — WHAT THIS LICENSES FOR THE PORT, AND WHAT IT DOES NOT

PORTABLE NOW (TRIGGER+PREDICATE+RESOLVER all measured, port-representable):
  * the Pass/Auto PREDICATE GATES (0x1599e mode!=4; 0x159b2 actor bit in the
    VIEWED STAR's presence word — F6; 0x159d4 auto-flag-clear = Auto is NOT a
    toggle, a second press while armed REJECTS; 0x159e1 cursor-unspent);
  * Auto's flag lifecycle: arm at click (0x15a69/0x15a74), self-clear at the
    refill when no race has outstanding work (0x16f5a).
NOT PORTABLE (named seam, do not fill): the pump's EFFECT. fn 0x41260 runs
the AI's per-race order door for each present race (the same door 0x249b4
uses); the port's player orders commit at CLICK time (tP10-SHIPL6) and the
port's AI acts inside Campaign::advance(), not per-system-on-demand, so the
pump has no port state to commit. The gates therefore gate a NAMED SEAM log,
and the OQ-PANECTRL Pass/Auto row stays OPEN for the resolver until the port
grows a deferred order queue or a per-system round.
ALSO NAMED, NOT PORTED: the msg-7 encounter-notice HOLD (F7 — zero corpus
witnesses, no port notice-sweep state); the case-7 post-advance per-race loop
0x55f0b..0x55f73 (calls 0x46524/0x46354 per non-actor race, gated on
[core+0x24da0]==-1 — ships.md 1129: the 0x46354 share path has ZERO
witnesses); the guard DS+0x10ba4 — CLOSED by F10.

## F11 (tP20) — THE HOLD'S NOTICE CARRIES A RESUME CODE: DISMISSAL EITHER
## RE-POSTS COMMAND 7 OR ARMS THE CONTINUANCE LATCH (refines tHALT-1 L3)

The notice consumer fn 0x55ae8 dispatches on the ring entry's TYPE word
(`sar dword [core+0x475c],0x10` at 0x55cc5) through the tree 0x55ce5..0x55d6f.
The arm that matters for the day-hold (reached for type 19 = 0x13, the code
the msg-7 HOLD posts at 0x55ef0/0x55fb6):

    0x55d25  cmp dword [esp+0xc], 1     ; entry param word 1
    0x55d2a  jne 0x55bd7
    0x55d30  edi = 0x10 ; [DS+0x285504] = eax      (the other branch)
    0x55bd7  cmp dword [esp+0xc], 7     ; RESUME CODE 7
    0x55bdc  jne 0x55bf5
    0x55bde  edx = word [esp+0xa] ; ecx=0 ; ebx=0 ; call 0x56ad4  ; RE-POST
                                    COMMAND 7 — THE DAY ADVANCE RESUMES
    0x55bf5  mov dword [core+0x24d9c], -1 ; else: ARM THE CONTINUANCE LATCH

So the vendor does NOT lose the held advance when the player dismisses the
notice: a type-19 notice whose param is 7 re-posts the day-advance command,
and any other param ARMS the continuous-advance latch instead. This REFINES
tHALT-1's L3 ("THE POPUP DISARMS THE LATCH", witnessed live on the
construction-complete notice, _wip_tHALT1.md H4/L3): the disarm at 0x552a7
(modal runner entry) is real, and dismissal then either re-posts the advance
or RE-ARMS the latch depending on the notice's type/param — the witness's
"nothing resumes" is the behaviour of THAT notice type, not a universal law.
The full type taxonomy (0x55bae type 0 -> 0x14; type 1 -> 0x11; 2 -> 0xd +
byte [DS+0x248775]; 3..8 and 9 and 20 -> 0x55c17 the object-window arm;
15 -> 0x11; 16..18 -> 0x11; 19 -> the resume arm above; 22/25 -> 0x14) is
READ but UNWITNESSED — naming it, not porting it. The port's ui.cpp:4989
`contMode = false` on any notice is the tHALT-1 port of the 0x552a7 disarm
only; the 0x55bd7/0x55bf5 resume leg is a NAMED PORT DELTA, unported (the
port's notice queue carries no type/param field to carry a resume code).

## F10 (tP20) — THE DAY>=5000 / NOTICE-POST GUARD DS+0x10ba4 IS A DEBUG-FILE
## FLAG: ITS WRITER IS MEASURED, AND IN SHIPPING CONDITIONS IT IS NEVER SET

Full-image census of absolute accesses to DS+0x10ba4 (abs 0x252ba4) over the
whole 140,190-instruction code span: exactly ONE writer, 0x2132b
`mov dword [0x252ba4], -1`, and NO address-of load (no `lea`/`mov reg,imm` of
0x252ba4 anywhere), so no indirect writer exists. The writer's context
(0x212ec..0x21335) is a start-up file probe:

    0x212ec mov edx, DS+0x943 ('r') / mov eax, DS+0x945 ('nougat.lf')
    0x21300 call 0x77ece            ; file-exists probe
    0x21309 mov dword [DS+0x10ba0], -1   (the SIBLING flag: 'nougat.lf')
    0x21318 mov edx, DS+0x94f ('r') / mov eax, DS+0x951 ('flash.pop')
    0x21322 call 0x77ece
    0x2132b mov dword [DS+0x10ba4], -1   (THE GUARD: set iff flash.pop exists)

Both strings come from the same startup block in `corn.cpp` (DS+0x937), and
the sibling DS+0x10ba0 IS -1 in all 20 saves while DS+0x10ba4 is 0 in all 20 —
so this install carries `nougat.lf` but not `flash.pop`. CONSEQUENCES, all
measured-from-code plus the save corpus:
  * fn 0x24f24's day>=5000 RESET BRANCH (0x24f32 guard == -1 AND day >= 5000)
    is DEAD in shipping conditions — the day counter only ever takes the
    `inc` path 0x252cd/0x252d7. The STATE.md instruction "port the >=5000
    reset WITHOUT a guard or measure it first" resolves to: do not port the
    reset at all; the guard is a debug-file flag, not scenario state.
  * fn 0x55a60 (the ring-B notice poster) returns 0 WITHOUT POSTING whenever
    the guard == -1 (0x55a66..0x55a75), i.e. flash.pop also suppresses
    notices. Irrelevant under shipping conditions; it does mean the guard is
    a global DEBUG/DEBUG-CHEAT switch, not a scenario knob.
  * fn 0x55fa1 (the msg-8 CONT arm) reads the guard == 0 as a PRECONDITION of
    the repost — so under shipping conditions (guard 0) the CONT repost is
    live, matching tHALT-1's observed continuous-advance behaviour.
