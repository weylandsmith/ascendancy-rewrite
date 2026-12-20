# tSHIPLIST-CAP3 — WIP (item-23 Ship row via the predicate route)

Task: STATE.md NEXT ACTION tSHIPLIST-CAP3. Parent docs:
docs/re/_wip_t631SHIPLISTCAP1.md (C1..C10), _wip_t631SHIPLISTCAP2.md (C0..C8),
_wip_t631SHIPLISTALIGN.md (F1..F19). Ledger row: OQ-SHIPLISTALIGN.

## C0 SITTING CHECK (2026-12-20 morning)
live-timeline.jsonl tail = turn 1086 only (idle production rig, same turn for
24h) — NO new sitting, r1_t85g_sitting.py not owed. Assignment stands.

## C1 STATIC: WHY item 23 NEVER ENTERED THE CAP2 LADDER (this iteration,
## capstone over work/ascend_payload.bin; the CAP2 named negative was
## "research-gated" — that attribution is WRONG, corrected here)
Fill loop 0x3b75e..0x3b7c0 calls FUN_0003830c(planetRec=[0x43508], dl=item,
bx=cell=-1) at 0x3b786. Checker legs for item 23 at cell -1:
- LEG-A RESEARCH (0x3835d): req byte = [0x73e45 + item*8]; item 23 req = 1
  (planitem.txt row 23 "Ship": `0 0 0 0 1 20 1 255`). Passes iff
  word[0x74744] (count of researched techs) > 1 AND race bit at
  [0x7478b + 75*1] bit(owner). Turn-1086 campaign has researched >>1 techs.
  NOT the blocker (items 24 req=16, 28 req=9, 29 req=37, 34 req=41 all
  passed the CAP2 ladder, so word[0x74744] > 41 already).
- LEG-B FREE-POP (0x383b3): acc = word[planet+0x42] - word[planet+0x4c]
  (+SBYTE UPOP(pending@+0x54)); pass acc >= UPOP(item). Item 23 UPOP=1 —
  the same planet passed items with UPOP=1 in the ladder. NOT the blocker.
- THE 0x38422 ITEM-23 SUB-PREDICATE (the actual blocker; docs/re/planets-ui.md
  S15/S16 seam TPF6-SHIP): on a pop-PASS, `cmp dl,0x17; jne` -> call 0x39a9c
  REPLACES the verdict. 0x39a9c (fully disassembled this iteration):
    cell = 0x3958c(planet, dl=22) = FIRST SLOT IN THE PLANET'S ACTIVE
    STRUCTURE LIST (word[planet+0x1a] slots, u32 stride 4 at [planet+0x10],
    byte+1 == 22) — THE PLANET MUST HAVE A BUILT SHIPYARD (item 22);
    no shipyard -> eax=0xffff -> return 0 (row filtered).
    if cell != 0xffff: bit0 test on word[cell*4 + [planet+0x10] + 2]
    (0x39ae5 `mov ax,[edx+eax*4+2]; and al,1`) — the slot record's +2 bit0;
    then eax = 0x12e16 + owner*494 (0x39b00..0x39b0c: *494 = the race-record
    stride) -> call 0x402d8; return -1 IFF 0x402d8 > 0.
  0x402d8 (disassembled): eax = number of race-ability table entries
  (word[0x16145] count, stride 0x60 from 0x13bc5) whose byte+0x14 ==
  (1 << item byte[+0]) == 2 for item 23, MINUS count for the OWNER race
  (0x40ec0 with EDX=0 -> ebp), PLUS bit test: byte[[race]+0x14] & (1<<item[0])
  (0x38325..0x38340). Semantics of the count legs UNRECOVERED (TPF6-SHIP seam
  stays open) — but the bit leg is plain: the OWNER RACE must have ability
  bit0 set in its race-record byte +0x14, else the ship row is filtered.
- CONSEQUENCE: item 23 in the fill list requires (a) a BUILT Shipyard on the
  viewed planet, (b) slot+2 bit0 on that shipyard slot, (c) race byte+0x14
  bit0. The CAP2 scratch planet had NO built Shipyard (its ladder had 22
  buildable but that says nothing about built structures) and/or the race
  bit fails. The t631 VENDOR screenshot (Ship row visible) came from the
  USER's campaign where a Shipyard was built.
- CAP2'S "RESEARCH-GATED" ATTRIBUTION IS REFUTED BY THE CAP2 LADDER ITSELF
  (static + observed cross-check, this iteration): planitem.txt REQ bytes are
  22 Shipyard=0, 23 Ship=1, 24 Docks=16, 25 OrbCloaker=15, 26 OrbShield=0,
  28 OrbMissile=9, 29 SROWhopper=37, 34 EndlessParty=41. The ladder PASSED
  24/25/26/28/29/34 (req up to 41) and passed 22 (req 0) but failed 23
  (req 1). Every research-gated sibling with a HIGHER req passed the LEG-A
  race-bit test, and item 23's UPOP=1 equals items that passed leg B. The
  ONLY leg item 23 has that the others lack is the 0x38422 sub-predicate.
  Root cause of the CAP2 negative: 0x38422 (built-Shipyard predicate), not
  research. (Items 0,9,10,13,14,17,19,30 stay filtered by LEG-A race bits —
  consistent with a race that never researched them.)
- PAINTER item-23 EXCEPTION (unchanged from CAP2 C1): 0x3a954..0x3a95e scale
  ebp=0x8000; 0x3c88e..0x3c8a6 resolver override: lib WORD[0x6fd60+2*owner]
  (the RACE hull lib, t631RSART slot table), record index WORD[esi] := 0.

## C2 DEBUGGER WRITE VERB (the CAP3 task's VERIFY-first item) — VERIFIED IN
## SOURCE, pending live read-back proof: debug.cpp (master build source,
## work/r1/dbx-build/dosbox-x-master/src/debug/debug.cpp)
- `SM <seg>:<off> [d:|w:|b:]val..` line 2653 -> mem_writeb/w/d_checked
- `SMV <linear> [d:|w:|b:]val..` line 2702 -> mem_write*_checked on linear
  (PROVEN LIVE: r290_poke_session.py:518 `EXEC SMV {V_LIN} d:{av}` closed
  OQ-021's threshold experiment — the write verb is NOT unproven, contrary
  to the NEXT ACTION's "only BP/BPDEL/BPLIST/EV/MEMDUMPBIN/RUN proven")
- `SMP <physical> ...` line 2751 (same family)
- `SR <REG>=<val>` line 2648/1981 ChangeRegister (EAX..EIP, 8/16/32-bit forms)
  — unused by CAP3 but now sourced.
CAP3 still proves SMV live with a write+read-back pair before relying on it.

## C4 CAP3 HARNESS (scripts/tSHIPLISTCAP3_session.py, this iteration)
- THE PATCH BYTES VERIFIED from work/ascend_payload.bin:
  0x38418: bdffffffff 83fdff 750e [80fa17 7509 89f0 e86e160000 89c5] 80fa05
  — the patched span is 0x38422..0x3842f (14 bytes: cmp dl,0x17 / jne+9 /
  mov eax,esi / call 0x39a9c / mov ebp,eax) -> 90 x14. THE 14-BYTE SPAN IS
  MANDATORY: NOPing only through the call leaves `mov ebp,eax` (0x3842e)
  which would clobber the pop verdict (ebp) with the accumulator eax — the
  final AND 0x386fe `test ebp,ebp / test edi,edi` then admits item 23 on the
  POP VERDICT alone, exactly like every other pop-passing item. Non-23 items
  took the jne at 0x38425 before the patched span — byte-identical path.
- WRITE VERB PROVEN: debug.cpp:2702 `SMV <linear> b:..` ->
  mem_writeb_checked; r290_poke_session.py:518 used it live to close
  OQ-021. The NEXT ACTION's "only BP/BPLIST/EV/MEMDUMPBIN/RUN proven" was
  STALE — SMV is proven; the session still does write+read-back (14x 0x90)
  before trusting it. core=normal in the session conf (dyn-cache would
  cache the pre-patch block; normal core interprets every fetch).
- PATCH TIMING: the install leg 0x3b743 sits BEFORE the item loop
  (loop head 0x3b75e, checker call 0x3b786, disasm this iteration) — the
  guest is frozen pre-loop at the install stop, so the SMV patch lands
  BEFORE the fill loop evaluates item 23. Patch applied ONCE at the first
  install stop; predicate INPUTS (planet rec owner/nslots/slots-list
  shipyard scan per 0x3958c law, race table 0x12e16+494*owner, byte+0x14
  via the [race+7] indirection of 0x40325, word 0x16145, table 0x13bc5
  stride 0x60 byte+0x14, tech count word 0x74744, req-1 owned mask
  0x7478b) are dumped at the SAME stop — which leg the scratch campaign
  fails gets banked whether or not the patch is what admits the row.
- NEW LEG label_call_3a9fb (0x3a9fb `call 0x2fb38`, last-4 9E4B, no
  collision with AB93/9E08): at the call regparm3 holds eax=0x7d3a2-ptr,
  edx=0x50 (label width const), ecx = 0x73e40+id*0x28+0xa name ptr (id
  recoverable as (ecx-(P0+0x73e4a))/40); the movsd chain advanced
  esi/edi 5 dwords so the row-rect copy = [edi-0x14..], source [esi-0x14..].
  Every painted row's label args get banked (the label-column half of
  OQ-SHIPLISTALIGN), not just item 23.
- LADDER: 30 bottom-arrow clicks at (498,401) (CAP2 scroll law: one row per
  click), ship_row_seen breaks early, 2 idle clicks = exhausted.
- EXIT 0 = item-23 paint stop OR (patch read-back OK + full ladder walked —
  the named-negative branch "predicate NOPed, row still absent").

## C5 CAP3 RUN 2 (dbg-tSHIPLISTCAP3a1-20261220-092258) — the SMV WRITE VERB
## IS PROVEN LIVE, and two harness bugs banked (both fixed for run 3).
## Run 2's "NAMED NEGATIVE" line is VOID — the ladder never ran (bug C5-b).
- C5-a WRITE VERB PROVEN (the CAP3 task's VERIFY-first item): at the
  install-0x3b743 stop, `EXEC SMV 001f7872 b:90 x14` returned
  "DEBUG: Memory changed (14 bytes)" and the MEMDUMPBIN read-back =
  9090909090909090909090909090 with pre-bytes 80fa17750989f0e86e16000089c5
  EXACTLY matching work/ascend_payload.bin 0x38422..0x3842f. SMV
  (debug.cpp:2702, mem_writeb_checked) is a proven debugger write verb;
  the NEXT ACTION's "only BP/BPLIST/EV/MEMDUMPBIN/RUN proven" was stale
  (r290 already used SMV to close OQ-021).
- C5-b t305 UNDERCOUNT STRIKES (THE run-2 failure): after the label-leg stop
  resumed at 09:24:42, the paint leg 0x1f9e08 RE-FIRED (pty.log shows the
  DrawCode render with token "08" — 2 hex chars, cell-diff rendering), but
  FirePat's len>=4 floor missed it: resume_and_rearm's liveness peek reported
  liveness=False after 40 s and bank_loop saw nothing — the guest sat FROZEN
  at the fire until disarm, so the 2 scroll clicks hit a frozen guest and
  the "ladder" was dead. FIX (run 3): leg_pats replaced with a permissive
  FIRE_ANY detector (any HL_STOP token -> bank; attribution stays EV-eip,
  and with the 3-leg set every suffix down to 1 char is unambiguous:
  AB93/9E08/9E4B end 3/8/B). GENERAL LAW FOR ANY FUTURE SESSION: the
  t305 len>=4 floor is a LOSSY detector; any session that can freeze the
  guest at a fire MUST bank on ANY HL token and attribute by EV.
- C5-c DATA_BASE LAW (live witness, corrects a wrong P0 assumption in the
  run-2 readout): disassembly DATA immediates load at linear 0x242000+X,
  NOT P0+X. Witnesses at the 0x3a9fb label stop: ecx=0x2b5e4a =
  0x242000+0x73e4a (name-table imm 0x73e40+0xa), eax=0x2bf3a2 =
  0x242000+0x7d3a2 (rect-copy imm), and the rect copy contents
  [121,121,491,195] = the row-0 rect CAP2 measured (121/121/491/195).
  This is the OQ-011 law's obj1 half (data segment [0x82bb0,0x8cc83) loads
  at 0x242000): DATA linear = 0x242000 + X where X >= 0x82bb0... but the
  NAME TABLE at file-X 0x73e40 (< 0x82bb0!) also loaded at 0x242000+0x73e4a
  — the data segment's load base is 0x242000 for the WHOLE data image,
  matching the pointer law's "Save-ZIP member index = B + 0x82BB0 + X"
  (member base B=0x1BF4D8; 0x1BF4D8+0x82BB0+0x88 = 0x242140 — the +0x88
  header offset maps member 0x242140 -> linear 0x2420B8; the exact
  data-base identity DATA_BASE = P0+0x82BB0 = 0x242000 holds at the
  deterministic base). Run-2 readouts at P0+data were CODE BYTES (garbage:
  "[P0+0x43508] = 0x8bfffe6f"); run 3 reads at DATA_BASE = P0+0x82BB0.
- C5-d LABEL-STOP ARGS WITNESSED (run 2, item 0 = Factory, the pre-scroll
  first row): at 0x3a9fb eax=0x2bf3a2 (=DATA_BASE+0x7d3a2, the rect-copy
  dst+0x14), edx=0x50 (80-px label width — the static 0x3a9e7 `mov edx,0x50`
  confirmed live), ecx=0x2b5e4a (name ptr = DATA_BASE+0x73e4a = item 0),
  edi=0x2bf3be (copy dst after 5 movsd), esi=0x2e8f6c stack rect source,
  rect copy contents [surface?,121,121,491,195] — the row-0 rect CAP2
  measured live at the paint stop. THE LABEL-CALL-ARGS LEG WORKS.
- C5-e run-2 install stop: widget eax=0xfe6814 (the CAP1 PLANLIST widget
  address again — deterministic heap), edx=0x1f9d4c painter imm =
  P0+0x3a8fc (F10 law re-confirmed live).

## C6 RUN 3 CHANGES (scripts/tSHIPLISTCAP3_session.py): DATA_BASE for all
## data reads + FIRE_ANY permissive fire detector; label-stop rect/name
## decode at DATA_BASE. Patch span 0x38422..0x3842f 14 bytes
## (cmp dl,0x17 / jne / mov eax,esi / call 0x39a9c / mov ebp,eax) -> NOP x14
## so the pop verdict in ebp SURVIVES (a 7-byte NOP would leave mov ebp,eax
## clobbering it with the accumulator).

## C7 RUN 3 (dbg-tSHIPLISTCAP3a1-20261220-101653) — PREDICATE READOUT LANDED
## (the root cause of the missing Ship row, LIVE), but the FREEZE BUG RECURRED
## (my run-2 fix was defeated by arm_all) and the ladder died again — that
## run's "NAMED NEGATIVE" line is VOID too. Its rc=0 stands only for the
## patch proof + predicate readout + label-stop decode, all banked below.
- C7-a PREDICATE READOUT AT THE INSTALL STOP (DATA_BASE = P0+0x82BB0 =
  0x242000 reads CORRECT — the C5-c law confirmed working):
  planet_rec = 0x26f00d, owner(+0x57) = 0, nslots(+0x1a) = 21,
  shipyard_slots (0x3958c law: u32 slots at +0x10, byte+1==22) = EMPTY —
  THE SCRATCH PLANET HAS NO BUILT SHIPYARD. race byte+0x14 (via [race+7]
  = 0x256525) = 0x81 bit0 SET (the 0x402d8 race leg PASSES);
  tech_count word[0x74744] = 66 (all researched); req-1 owned mask
  [0x7478b] = 0x0f000000 >>24 = 0x0f, owner-0 bit SET (LEG-A PASSES).
  => THE SOLE FAILED LEG OF 0x38422 FOR ITEM 23 IS THE BUILT-SHIPYARD TEST
  (0x3958c(planet,22) == 0xffff). CAP2's "research-gated" attribution is
  now DEAD: research passes, pop passes (planet populated, UPOP=1), the
  race bit passes; only "planet has a Shipyard slot" fails. LIVE
  CONFIRMATION of the C1 static law.
- C7-b LABEL STOP DECODED (item 0 Factory, pre-scroll first row):
  eax = 0x2bf3a2 (= DATA_BASE+0x7d3a2 rect-copy dst), edx = 0x50 (80px
  label width, static 0x3a9e7 confirmed live), ecx = 0x2b5e4a =
  name ptr (DATA_BASE+0x73e4a, item 0), rect copy = [0x28ac44, 121, 121,
  491, 195] — surface 0x28ac44 is the F15 GIF87a surface, rect = row-0
  (CAP2's 121/121/491/195). The label-call leg WORKS end to end.
- C7-c FREEZE BUG ROUND 2 (the fix that was MISSING from run 3): setting
  s.leg_pats = [AnyFire()] ONCE after arm_census is DEFEATED —
  resume_and_rearm calls s.arm_all(legs) internally on every re-arm, which
  REBUILDS leg_pats from the lossy FirePat set (arm_all's own
  self.leg_pats.extend(fire_pats(lin))). The post-label resume then missed
  the paint re-fire (pty render token "08 E8E42B0200" — 2-char token,
  pty.log byte-level proof between REQ 63/64: exactly 1 HL_STOP token,
  E8E42B0200 present, FirePat-missed) and the guest sat frozen at
  0x1f9e08 through both scroll clicks. FIX (in the script NOW, run 4):
  WRAP s.arm_all so every re-arm re-applies leg_pats = [AnyFire()].
  GENERAL LAW: any session mixing resume_and_rearm with custom fire
  detection MUST wrap arm_all, not just seed leg_pats once.
- C7-d pty render anatomy of a fire (for future detectors): the fire line
  renders "(Running)<tok> <opcode-hex><mnemonic>..." where <tok> is the
  DrawCode EIP cell-diff suffix — "9E08" (4ch) for the first paint fire,
  "08" (2ch) for the re-fire at the same EIP, "4B" (2ch) for the label
  leg. HL_STOP (\x1b[30m\x1b[42m) precedes EVERY fire token (5/5 in run 3's
  log); FIRE_ANY keys on HL_STOP + token + opcode-hex, attribution by EV.

## C8 RUN 4 (dbg-...-104033) DEATH MODE + RUN 5 PARTIAL (this iteration)
- RUN 4 (3 legs armed incl. label_call_3a9fb): ladders FINE for rows 0-2
  (Factory/Agriplot/Laboratory label stops banked with rect copies
  [0x28ac44,121,121,491,195]/[...196,491,270]/[...271,491,345] — pitch 75
  re-witnessed, label rect == row rect), then DIED: every row fires BOTH
  the paint and label legs -> nested resume_and_rearm -> _rr_depth cap 3
  hit at row 3 -> next fire arrived with NO poller live -> guest frozen at
  0x1f9e08 while the ladder kept clicking. FIX (run 5+): arm ONLY
  install_3b743+paint_blit (label args are readable at the paint stop:
  the label pushes are on the stack there and ecx-name =
  DATA_BASE+0x73e4a+id*40), plus drain_frozen() watchdog (BREAK + EV eip;
  if stopped AT a leg, bank it — catches ANY missed fire).
- RUN 5 (dbg-...-110729, 2-leg + watchdog + arm_all-wrapped AnyFire): the
  MECHANISM WORKS. Patch OK (pre-bytes match, read-back 90x14), predicate
  readout identical to run 3 (no built shipyard, race bit set, tech 66),
  ladder walked items 1,2,3,4,6,7 with paint stops + frozen frames ink
  ~29.9k each (open list), one recursion-cap hit survived at scr4. Killed
  at item 7 by MY 420 s foreground tool timeout (harness fine; run 6
  relaunched as a tracked background process, ~45 s/row ladder => item 22
  at ~click 14, item 23 (if admitted) at ~click 15-16).
- RUN-5 LADDER LIPS: rows painted 1,2,3,4,6,7 = the same
  availability-filtered sequence as CAP2 (item 0 Factory painted at the
  open fill, then scroll 1..7) — the patch did NOT change the ladder head
  (correct: the patch only affects item 23's verdict path).

## C9 RUN 6 (dbg-tSHIPLISTCAP3a1-20261220-112517) — ITEM 23 PAINTED. THE
## SWAPPED-LIB / 0x8000-SCALE WITNESS IS IN. (harness
## scripts/tSHIPLISTCAP3_session.py, run6 out work/r1/tSHIPLISTCAP3_run6.out)
- PATCH: pre-bytes 80fa17750989f0e86e16000089c5 at P0+0x38422 verified,
  read-back 90x14 OK. Predicate readout (DATA_BASE law, live):
  planet_rec 0x26f00d owner 0 nslots 21, shipyard_slots(0x3958c law) EMPTY
  (no built Shipyard — the patch is what admitted item 23), race_ptr7 byte14
  = 0x81 (bit0 SET — the race gate was already satisfied), tech_count 66.
- LADDER WITH THE PATCH: 1,2,3,4,6,7,8,11,12,15,16,18,20,21,22,23 — item 23
  enters immediately AFTER 22 (Shipyard), exactly the vendor-screenshot order
  Shipyard/Ship/Orbital Docks/Orbital Cloaker (rows 22-25). 17 paint stops,
  all with non-black frozen frames (ink ~29.7k).
- ITEM-23 PAINT STOP (scr15#0, eip 0x1f9e08 = P0+0x3a9b8, reads.json):
  eax/lib = 0x3be78c (SWAPPED LIB — NOT the structure lib 0x48a998; head
  magic "1.10", record count 4 = the race HULL lib; slot 0x3be794 -> geo
  0x3be7b4), arg3 rec index = 0 (the 0x3c8a6 recIdx-0 law), ebp = 0x8000 AND
  esp+0x20 u16 = 32768 (the 0x3a954..0x3a95e half-scale exception FIRED
  LIVE), row rect {121,121..491,195}, row record 0xfe6786 window
  17 18 19 1a 1c 1d 1f (item 23 first).
  GEO (read live from the swapped lib, raw
  6f009d0038004f00|e5ffffff|efffffff|20000000|09000000):
  L=-27 T=-17 R=32 B=9 (w60 h27 at 16.16 scale 0x8000 -> 30x13.5 px).
- ANCHOR LAW HOLDS FOR THE SWAPPED ROW (pixel check on the frozen frame
  29_stop_scr15#0.png, guest px): dest_x = rect.x0 + xoff + round(scale*L)
  = 121 + 40 + (-13.5) = 147.5 -> art ink measured x 147..177 (w31).
  dest_y top = 196 + 41 + round(-8.5) = 228.5 -> measured y 228..241 (h14).
  The vendor formula needs NO item-23 special case beyond lib/rec/scale.
- PANEL-REL ART POSITIONS THIS FRAME (ink spans, bg (12,32,48) thresh 30):
  Shipyard 6..64, SHIP 27..57, OrgDocks 6..64, OrgCloaker 4..64; label ink
  left edges (thresh 140): Shipyard 202, Ship 202, OrgDocks 190, OrgCloaker
  186. NOTE vs the t631 USER screenshot (vendor ship art panel-rel
  -0.8..25.8, label 56.2): the scratch race's hull-lib record 0 (L=-27,
  w60) is NOT the user's campaign hull — the swapped lib is
  WORD[2*owner+0x6fd60]-indexed, RACE-SPECIFIC GEOMETRY. The rewrite must
  read hull-lib rec geometry at scale 0.5, not hardcode; the t631 left-shift
  is a property of the user's race hull record, and our witness proves the
  MECHANISM (lib swap + 0x8000 + anchor law), not one fixed offset.
- LABEL COLUMN (pixel-level, indicative only — the 0x2fb38 label-call ARGS
  were NOT stopped: the label leg stayed unarmed to dodge the recursion cap;
  label pushes ARE visible on the stack at the paint stop, esp+0x28.., for a
  future read): Ship label left == Shipyard label left (202), while the
  Orbital rows label at 186..190 — the vendor label column is NOT a single
  constant even in one frame (consistent with F1's 96.9/94.5/95.3 vs 56.2).
- HARNESS LAW (run 4/5 death modes, fixed in run 6): arm ONLY
  install_3b743+paint_blit (3 legs -> 2 fires/row -> nested resume_and_rearm
  hits the recursion cap -> fire with no poller -> silent freeze); wrap
  arm_all so resume_and_rearm cannot rebuild the lossy token patterns mid-run
  (t305 FirePat undercount: same-EIP repaint renders as 2-char cell-diff
  tokens, below the len>=4 floor); drain_frozen() watchdog (BREAK + EV eip,
  bank if stopped AT a leg) converts any missed fire into a banked stop.
  Runs must be launched via the tracked background tool — my 420 s foreground
  tool timeout killed run 5 mid-ladder at item 7 (harness fine).
- RUN 6 PHASES: {"nav":"ok","arm":"ok","stops":17,"patched":true,
  "final_ink":29728,"ship_seen":true,"open_frame":true}. Teardown clean.
STILL OPEN (what CAP3 did NOT witness): (a) the 0x2fb38 label-call args at
0x3a9fb (label leg unarmed this run — the recursion-cap lesson says catch
them at the paint-stop stack, not a second bp); (b) the USER race's hull-lib
record (L/w) — needs the user's campaign save or a race-matched scratch
campaign; (c) whether the vendor label column is art-right-edge-driven
(pixels: Ship and Shipyard share 202; Orbital rows 186/190 — needs the
label-call args or a wider pixel pass to settle).

## C10 tP9-SHOPART PORT ITERATION (2026-12-20): THE PROJECT-BOX DRAW SITE
## 0x3cbb1..0x3d120 READ IN FULL FROM work/ascend_restored.bin (capstone,
## base-0). EVIDENCE-ROLE: TRIGGER = the PLBUILD box paint pass
## (PRESENTATION only, no state mutation). Verified this session:
##  - 0x3d045 `cmp byte [esp+0x68],0xff / je 0x3d143` (no-project leg);
##    else bx := WORD[PL+0x52] (pending CELL) at 0x3d041 — EXCEPT item 0x23
##    (35 = AUTOMATION, NOT Ship) skips the load via 0x3d03b/0x3d03f je.
##  - 0x3d055 cmp edx,0xffff: cell==0xffff -> call 0x3c84c (ITEM branch:
##    default lib WORD[ds:0x6fd80]=planitem, rec := item byte 0x3c877..0x3c885;
##    item==0x17 SWAP 0x3c888..0x3c8a6: lib := WORD[2*[PL+0x57] + 0x6fd60]
##    (planet-owner hull lib), rec := 0). cell!=0xffff -> call 0x3c8b0 (CELL
##    branch: reads cell item byte [PL+0x10]+cell*4+1 at 0x3c8f6; item 0x17
##    -> 0x3c91a..0x3c970 ship swap via 0x396cc, lib WORD[[ship+0x54]>>16 *2
##    + 0x6fd60], rec := BYTE[ship+0xaa] hull class, assert <4 at 0x3c94e).
##  - 0x3d083..0x3d091: bl := [esp+0x68] (the PENDING ITEM byte, set at
##    0x3cfcb from PL+0x54); edi := 0x10000, and item==0x17 -> edi := 0x8000.
##    edi is PUSHED TWICE at 0x3d0e7/0x3d0e8 into the 0x5d5a1 blit = the
##    SX/SY 16.16 scale pair (shp.md S29 signature). So the BOX blit scales
##    the hull lib at 0.5 exactly like the row painter CAP3 witnessed live
##    (scr15#0: ebp = esp+0x20 u16 = 0x8000, lib 0x3be78c rec 0).
##  - The blit itself: 0x3d0e5..0x3d11b (push 0, edi, edi, 0, 0x48c44
##    surface, widget, rect words, font rec via 0x1fc34(0x9f10c), rect
##    widget+4, call 0x5d5a1). The NAME text goes out separately at
##    0x3d0e0 via 0x2fed0 (tPROJNONE F7 mislabelled this pair; the SCALED
##    blit is the ART, the 0x2fed0 call is the text).
##  - The box's x/y push words ([esp+0x80] pair at 0x3d0fc/0x3d107) were NOT
##    resolved to absolute anchors this session (tPROJNONE F8 resolved the
##    TEXT anchors, not the art blit's) — the port keeps its centred box
##    placement as a labelled residual; the SWAP law (lib/rec/scale) is the
##    measured part and CAP3 verified the anchor law end-to-end at the row
##    site (dest = rect + xoff + round(scale*L), predicted 147.5/228.5 vs
##    measured ink 147..177/228..241).
