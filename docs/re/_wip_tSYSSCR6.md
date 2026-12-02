# tSYSSCR-6 — POINTER-DISPATCH WITNESS AT BLOB ENTRY 0x26b34 (working log)
Task: docs/STATE.md NEXT ACTION (2026-12-01). Acceptance = EMPIRICAL msg->arm
map for the COSMOS blob 0x26b34..0x28e6e + which arm runs the painter; if the
paint arm fires and NO in-blob blit fires, the header disc is NOT painted by
this blob's blit sites (S2b) and the painter is elsewhere.

## F0 — STATIC DISPATCH MAP AT THE BLOB ENTRY (disasm 0x26b34..0x26bab,
scripts/t442_disasm.py; banked BEFORE the session)
Entry prologue: `mov esi,eax` (esi=window), `mov word [esp+0x38],dx` (MSG SAVED
ON STACK at esp+0x38 — readable at EVERY arm while the frame is live),
`mov [esp+0x10],ebx`, `mov [esp+0x2c],ecx`. Dispatch chain 0x26b4b:
  dx < 0x1a          -> 0x27dca
  dx == 0x1a         -> 0x271da   (calls 0x284bc PAINTER, 0x28e70 state-writer,
                                   0x56ad4; in-blob call 0x28bd8)
  0x1b..0x3a         -> 0x27d2a   (1 call, no blits)
  dx == 0x3b         -> 0x27a18   (calls 0x284bc PAINTER; in-blob 0x283e4/0x28428
                                   = the dial-orientation writers tSYSSCR-4 F0)
  0x3c..0x3d         -> 0x27cce   (ZERO calls)
  dx == 0x3e         -> 0x27824   (1 call, no blits)
  dx == 0x3f         -> 0x27ad2   (calls 0x284bc PAINTER)
  dx == 0x42         -> 0x27b87   (calls 0x56ad4; in-blob 0x28bd8)
  else               -> 0x26b8f fallthrough -> call 0x336b4 (default handler)
CALL CENSUS PER ARM (scripts /tmp/t6_branchscan.py, per-function E8 scan):
  0x284bc = THE PAINTER (tSYSSCR-2 F4 "state-16 painter"): interior calls
  0x20414, 0x29740, 0x2974c x4, 0x2976c, 0x2a428, 0x2a438, 0x2fb38 x2 (TEXT),
  0x53324 x4 + 0x53374 x4 (pinhole projector family), 0x5a1e4 x2, 0x76da0.
  *** NO SPRITE BLIT (0x5caac/0x5cf96/0x5d5a1) ANYWHERE INSIDE 0x284bc. ***
  Callers of 0x284bc: 0x26f79 (inside the 0x26bac.. sub that also holds the
  0x26f10 backdrop blit) and 0x28fa7 (inside 0x284bc's own tail region).
INFERRED (to be witnessed): arms 0x1a / 0x3b / 0x3f are the PAINT arms
(0x3b is the known ~1/s COSMOS pump per REFUTED-ROUTES:521). tSYSSCR-5 armed
the DEFAULT arm 0x26b8f + the backdrop blit 0x26f10 and the emblem blits — NONE
of which the pump takes. That is why all five legs stayed zero: the session
armed the WRONG ARMS, not a dead blob.
HYPOTHESIS H1 (test this session): paint msg arrives at arm 0x1a/0x3b/0x3f ->
0x284bc fires; the header disc is drawn by 0x284bc's PRIMITIVES (0x2974c x4 /
0x2a428/0x2a438 / 0x5a1e4 family), NOT a .shp sprite blit — consistent with
tSYSSCR-3/4's failure to fit ANY corpus record to the dithered disc.
SESSION LEGS: nine arm entries 0x27dca/0x271da/0x27d2a/0x27a18/0x27cce/
0x27824/0x27ad2/0x27b87/0x26b8f (each = one msg RANGE, so a fire names the msg
band), painter 0x284bc, 0x56ad4, ctrl 0x28ec2 (known-fires control leg).
BANK AT EACH STOP: regs + [esp+0x38] msg WORD + [esp]/[esp+4] ret stack +
esi window-record head (magic+name) + rect fields; painter leg additionally
[esp+4..0x20] args. Cheap bank (no mgr/table dumps) so the hot pump arm can be
sampled repeatedly.
## F1 — CLASS TABLE FOUND IN LIVE SAVE RAM + THE EMBLEM LOOP'S SOLE CALLER
Pointer scan of bank-t1086-preplay saves (scripts run /tmp/t6_ptrscan4.py,
P0=0x1BF450 law, whole member, LO..HI = P0+0x26b34..P0+0x28e6e): EXACTLY 3
blob targets in 3 refs, IDENTICAL across saves 41/42/43:
  0x26b34 at live 0x489a54  (member 0x247adc — the known COSMOS slot-2 msg
                             handler entry, REFUTED-ROUTES:521 corroborates)
  0x27e80 at live 0x489a58  (slot+4 — NEVER WITNESSED by any prior session)
  0x28b32 at member 0x216ba0 (mid-painter loop body = a stored CALLBACK, not
                             a window entry)
CLASS RECORD (member dump 0x247a9c..0x247aec): stride-4 class entries; the
COSMOS record = {0x26818, 0x30d08(generic router = LEGS 'router'), 0x26b34,
0x27e80}. Sibling rows show the same shape (0x336b4 button handler sits in a
sibling slot-2). WINDOW VTABLE LAW: windows carry [win+0xa7] -> class table;
child dispatch calls [ebp+8] (0x26c43), 0x27ee2 calls [ebx+0xc].
*** 0x27e80 (class slot 3) IS THE SOLE E8 CALLER OF 0x28264 — THE EMBLEM
LOOP (E8-caller census over all restored.bin: 0x28264 <- only 0x27ef0;
0x284bc <- 0x26f79,0x273e6,0x2745b,0x27595,0x27723,0x27ab7,0x27b0b,0x28fa7;
0x27e80 <- ZERO E8 = pointer-dispatched). *** 0x27e80 disasm (0x27e80..0x27f26):
prologue saves edx (msg) at [esp+0xe0]; calls 0x29788(win+0x172); gates
[0x7e582]>>16 == 3 (a mode word) -> popup path (0x56d8c msg 0xf4d, child
[ebx+0xc] call); THEN `cmp dword [ebp+0xd4],-1 / jne 0x27ef5 / call 0x28264`
— THE EMBLEM LOOP RUNS ONLY WHEN [win+0xd4] == -1; then if mode!=3 calls
0x53dd8 (the raceflag ramp, edx=3, ecx=[0x7458e]); gate [win+0xbb]==0.
CONSEQUENCE: tSYSSCR-5 armed 0x2837d (inside 0x28264) and it never fired —
either 0x27e80 never ran on view entry/repaint, or the [win+0xd4]==-1 gate
blocked it. The session must arm 0x27e80 + 0x28264 + 0x284bc and dump
[win+0xd4]/[win+0xbb].
PAINTER 0x284bc INTERIOR (disasm 0x284bc..0x28e6e): NO sprite blit
(0x5caac/0x5cf96/0x5d5a1 ABSENT); its calls are 0x20414, 0x29740/0x2974c x4
(draw-LIST PUSH — 0x2974c stores edx into [eax+[eax+0x400]*4], a 256-entry
display-list array at win+0x400 count), 0x2976c (bulk copy from 0x266c0),
0x2a428/0x2a438 (push with immediate ids 0x106a/0x1088), 0x2fb38 x2 (TEXT),
0x53324 x4 + 0x53374 x4 (the PINHOLE PROJECTOR family — same family the FIELD
camera law uses, tSYSSCR-2 F4), 0x5a1e4 x2, 0x76da0. => THE HEADER DISC IS
PRIMELY A PROJECTED/PRIMITIVE DRAW, NOT A .shp SPRITE — consistent with
tSYSSCR-3/4 finding NO corpus record fits the dithered disc (single-value AND
pair models). The emblem loop 0x28264 (sprite path) is a SEPARATE, gated
overlay (window field +0xd4 == -1).
## F2 — STATE-WRITER 0x28e70 FULL READ (disasm 0x28e70..0x28ee1): the ctrl
leg t5 fired IS the mode-dispatch to the emblem path. Prologue: esi=eax=win,
edi=[win+0xbb] (child?), gate byte[[edi]+4]==0 else 0x28fb9. Mode word
[0x7e582]>>16: ==1 -> KNOWN-mask test [star+0x17]&[0x6774], then DAT_43504 :=
star at 0x28ec2 (THE t5 CTRL LEG), [win+0xbb]:=0, call 0x56ad4 (t5 ctrl ret0
0x28ed8 CONFIRMS this path was the one that fired on view entry — mode==1);
==0xd (13) -> DAT_43504 store at 0x28ef6 + call 0x56d8c(msg 0xfd8) + **VTABLE
SLOT-3 CALL [win+0xa7]+0xc at 0x28f2b** = THE CLASS SLOT 3 = 0x27e80 (F1) ->
emblem loop 0x28264 gated [win+0xd4]==-1. So the emblem path is REACHABLE from
the same fn whose ctrl line t5 witnessed — but only in mode 13, and t5's ctrl
hit registers (ebx=0x10 state-16, ecx=edx=1) match the mode==1 leg. Mode word
[0x7e582]>>16 values seen live = the session's datum (banked per stop? NO —
banked at slot3/emblloop stops via fields; mode read at ctrl stop is NOT in
the bank — the leg set arms slot3+emblloop directly, so mode-13 arrival is
witnessed by THEIR firing).
PAINTER CALL-SITE SET (E8 census, F1): 0x26f79 (inside the 0x26bac sub that
also holds backdrop blit 0x26f10), 0x273e6/0x2745b/0x27595/0x27723 (arm 0x1a
range), 0x27ab7 (arm 0x3b pump arm), 0x27b0b (arm 0x3f), 0x28fa7 (0x28e70's
own 0x28fb9 tail). ret0 at a painter stop names the EXACT caller — the
session's painter leg settles which arm paints.
DRAW-LIST LAW (0x29740/0x2974c disasm): 0x29740 resets [ctx+0x400]=0;
0x2974c stores edx at [ctx + [ctx+0x400]*4], cap 0x100 — the painter builds a
256-entry DRAW LIST on the paint ctx (win+0x400 count), entries are records
built by the 0x2a428/0x2a438 family (push id 0x106a/0x1088 + ebx/edx ->
0x2a4cc -> 0x76c79 with base 0x6500). THE HEADER DISC IS LIKELY A DRAW-LIST
RECORD (id-tagged primitive), not a sprite blit — the disc's dithered ramp is
consistent with a primitive+table draw. Session banks drawlist_count + tail.
SESSION LAUNCHED: scripts/tSYSSCR6_session.py (legs: entry cosmsg 0x26b34,
arms 0x27dca/0x271da/0x27a18/0x27cce/0x27824/0x27ad2/0x27b87/0x26b8f, painter
0x284bc, slot3 0x27e80, emblloop 0x28264, ctrl 0x28ec2; bank = msg dx + ret0
+ window fields +0xb0..0x10c incl +0xd4 gate + camera words + drawlist
count/tail). Phases pumpmsg (cosmsg+arm3b only, 40 s, NO click) / viewentry
(full legs + star click) / repaint (dial keys). arm3b EXCLUDED from the click
phases so the ~1/s pump cannot eat the 6-stop cap before the click's stops.
Run dir work/r1/dbg-tSYSSCR6-a1-*.

## F3 — SESSION RUN LOG
Attempts a1/a2 (20:41/20:42) LOST THE BREAK LOTTERY (BREAK hdr=None + no PONG
= channel dead at the first BREAK, game alive, autosaves flowing). This is the
KNOWN stochastic failure mode (dbg-t344-*, dbg-tngr-*, dbg-tngs3w1-* all show
'lottery LOST' then wins on relaunch; ~50% per-attempt win rate historically).
Relaunched with --attempts 6; a1/a3/a5/a6 lost, a2/a4 ran FULL phases
(bit-identical results — deterministic msg map).

## F4 — MEASURED MSG MAP AT THE BLOB ENTRY (run a1/a2/a4, 3 full attempts,
17 banked stops each, pty whole-log census):
  IDLE PUMP: msg 0x3b arrives at entry 0x26b34 ~1/s, ret0=0x56cdd (dispatch
    site 0x56cda — t304's pump law CONFIRMED at the entry itself, window name
    COSMOSWnd, 15/15 banked stops identical). THE PUMP MSG IS 0x3b.
  CLICK on a map star pip: msg 0x8 at arm_lo 0x27dca (dx<0x1a sub-dispatch),
    win=COSMOSWnd, [win+0xd4]=0, cam +0x102=0x92E5 +0x106=0 +0x10a=0x5000.
  DIAL KEYS (Down/Up/Left/Right, inside view): msg 0x3 at arm_lo 0x27dca,
    [win+0xbb]=0xfd3af8 (a child ptr set by then), same cam words.
  ZERO FIRES (pty census, 3 attempts): arm1a 0x271da, arm3cd, arm3e, arm3f,
    arm42, armdef, PAINTER 0x284bc, SLOT3 0x27e80, EMBLLOOP 0x28264,
    CTRL 0x28ec2. THE CTRL LEG DID NOT FIRE THIS TIME — the click produced
    msg 0x8 (repaint, t304 law) but NOT the 0x1a select msg that t5 witnessed
    firing 0x28ec2 (t5 entered the view: DAT_43504 delta; this run's click was
    eaten by the frozen debugger at the arm_lo stop — HARNESS FLAW below).
  HARNESS FLAWS FOUND (fix for next attempt):
  (1) ENTRY-LEG STEALING: with cosmsg armed at the ENTRY, every pump msg
      stops BEFORE the dispatch, so downstream arms (arm3b for 0x3b) can only
      fire inside the resume window and get consumed as liveness evidence
      ("resume liveness via RE-FIRE" ate the arm3b stops — pty shows 2 raw
      1E6E68 code-view renders, hits.json banks 0). FIX: msg map is read at
      the ARM legs directly (dx live at every arm entry; msg WORD also saved
      at [esp+0x38] by the prologue — read from the stack dump, not edx at
      0x27a18 where `mov dh,[esi+0xc0]` clobbers the high byte); cosmsg entry
      leg is used ONLY in its own pump-census phase.
  (2) CLICK EATEN WHILE FROZEN: the star click must be re-fired after the
      first stop's resume cycle (click, census, click again) so the select
      msg 0x1a actually reaches the live game.
  CONFIRMED STATIC LAW (raw bytes 0x26b4b..0x26b8f hexdump, disasm matches):
  dispatch cmp dx,0x1a jb 0x27dca / jbe 0x271da / cmp dx,0x3b jb 0x27d2a /
  jbe 0x27a18 / cmp dx,0x3e jb 0x27cce / jbe 0x27824 / cmp dx,0x3f jbe 0x27ad2
  / cmp dx,0x42 je 0x27b87 / else 0x26b8f. msg 0x3b -> arm3b 0x27a18 (whose
  only in-blob call is painter 0x27ab7 + dial writers 0x283e4/0x28428).
  [win+0xd4] == 0 (NOT -1) in the live map state => the slot3 emblem-loop gate
  ([win+0xd4]==-1, F1) is CLOSED on the map — the emblem path is gated OFF
  outside whatever state sets +0xd4 = -1.


## F5 — SUB-DISPATCH MAP INSIDE arm_lo + THE SLOT-3 VTABLE PATH (static,
scripts/t442_disasm.py per-block call census):
  arm_lo 0x27dca sub-dispatch: dx<6 -> 0x27e05 (ZERO calls — pure state);
  dx==6 -> 0x27ca0 (2 calls, TWO vtable [reg+0xc] calls); dx==7 -> 0x27c2c
  (3 calls); dx==8 -> 0x2773e (3 calls, ONE vtable [reg+0xc] call);
  dx 0x32..0x37 sub-block falls back to 0x26b8f default.
  THE vtable+0xc CALL TARGET = class slot 3 = 0x27e80 (F1 class record
  {0x26818, 0x30d08 router, 0x26b34 msg, 0x27e80}). Slot 3 is ALSO called
  from the state-writer mode-13 tail 0x28f2b and from the painter tail
  0x28fb6 — slot3 is the "rebuild window contents" slot, and IT is the sole
  caller of the emblem loop 0x28264 (gated [win+0xd4]==-1; MEASURED +0xd4==0
  on the map window, F4).
  arm 0x1a block (0x271da..0x27824): calls painter 0x284bc at FOUR sites
  (0x273e6/0x2745b/0x27595/0x27723), the state writer 0x28e70 (t5 ctrl
  0x28ec2 inside it) and 0x56ad4 + 9 vtable+0xc calls. So THE VIEW-ENTRY
  PAINT ATTRIBUTION rides on arm1a: if msg 0x1a fires arm1a and painter
  0x284bc fires with ret0 in {0x273eb,0x27460,0x2759a,0x27728}, the header
  paint is the blob painter; if arm1a fires and painter does NOT, the header
  comes from slot3/vtable or another window proc.
RUN 2 FIXES (scripts/tSYSSCR6_session.py): (1) PUMP_LEGS=[arm3b] only (entry
leg steals downstream stops); (2) FULL_LEGS drops arm_lo (msg-0x8 hover stop
ATE the view-entry click in run a1 — freeze consumed the click) — arm_lo gets
its own phase later if needed; (3) msg read from [esp+0x38] (prologue store)
because arm3b clobbers dh at 0x27a18 (`mov dh,[esi+0xc0]`); (4) viewentry
phase pulse-clicks 4x (t320 mechanism) so the select msg reaches the live
game after the first stop's resume cycle, + screen-diff entered check.
## F6 — RUN 3 (dbg-tSYSSCR6b-a1-20261201-220910) — THE EMPIRICAL MSG MAP,
VIEW ENTRY WITNESSED (16 banked stops, view ENTERED diff=94712):
  (1) PUMP LAW CONFIRMED LIVE: arm3b 0x27a18 fired 15x, msg_stack WORD == 0x3b
      EVERY TIME (banked from [esp+0x38] — arm3b clobbers dh at its first
      instruction `mov dh,[esi+0xc0]`, the stack slot is the only reliable msg
      read; win=COSMOSWnd constant). Together with run-a1 (entry 0x26b34 fired
      15x msg=0x3b ret0=0x56cdd = pump site 0x56cda, t304 law re-confirmed at
      the entry): msg 0x3b -> entry -> arm3b CONFIRMED both ends.
  (2) VIEW ENTRY WITNESSED: star click (182,284) + 4 pulse clicks entered the
      system view (diff 94712 > 15000, same delta as t5's entered run). The
      STATE-WRITER ctrl leg 0x28ec2 FIRED once (ve#0 22:13:47, ebx=0x10 =
      state 16, win COSMOSWnd) — mode==1 leg of fn 0x28e70 (F2). The ONLY
      E8 caller of 0x28e70 is 0x27332 (ret 0x27337) — INSIDE the 0x271da..
      0x27824 region. NOTE: that region is NOT an entry block — 0x271da is the
      dx==0x1a arm entry but the region also hosts the msg-8 sub-block 0x2773e
      (arm_lo dx==8 -> 0x2773e) and the 0x27df0 dx==0xc target 0x271ed; the
      arm1a leg at 0x271da itself did NOT fire (pty full-form grep 0 real
      fires; 2 raw hits were MEMDUMPBIN arm echoes — FirePat census caveat:
      the ARM echo line '0160:00ADDR 10 mem_ctl_census' matches the bare-form
      pattern; count fires as 'full-form MINUS arm-echo count' or grep the
      opcode+mnemonic form).
  (3) THE PAINTER DID NOT RUN ON VIEW ENTRY OR REPAINT: painter 0x284bc,
      slot3 0x27e80, emblloop 0x28264, armdef, arm3cd/e/f/42: ZERO fires
      (pty full-form) across viewentry+pulses+6 dial keys, all legs armed.
      arm3b's painter call 0x27ab7 is gated ([esi+0xc0]&1 test at 0x27a1e —
      je skips) and the gate was NOT taken. THE HEADER DISC IS NOT PAINTED BY
      0x284bc ON THESE EVENTS — same verdict as t5 for the blits, now extended
      to the painter fn itself.
  (4) RUN A1 (dbg-tSYSSCR6-a1-20261201-205312, 3 identical attempts a1/a2/a4):
      click -> msg 0x8 at arm_lo 0x27dca (win COSMOSWnd, [win+0xd4]=0);
      dial keys -> msg 0x3 at arm_lo. THE PAINT MSG IS 0x8 (t302's 0x7/0x8
      paint pair) and it routes arm_lo -> dx==8 -> 0x2773e, which calls
      0x5bf71 (LINE PRIMITIVE — same fn the planet-tile hover leg uses,
      tGREY-1), 0x55208, and IN-BLOB 0x28bd8 (tail fn of the painter region).
  NEXT (tSYSSCR-7, one focused session): arm the msg-8 SUB-BLOCKS 0x2773e +
  0x28bd8 + painter + slot3 + ctrl, click star + pulses, and read WHICH of
  0x2773e's three calls runs on the view-entry repaint — if 0x28bd8, the
  header paint IS the painter region via its tail; if only 0x5bf71, the
  header is line-primitive drawn and the disc is a PRIMITIVE (matches F1's
  no-sprite-blit finding + tSYSSCR-3/4's failed sprite fits). arm_lo sub-map
  (F5): dx<6->0x27e05, 6->0x27ca0, 7->0x27c2c, 8->0x2773e, 0xc->0x271ed,
  0xd->0x27684, else 0x26b8f.

shift" is WRONG as stated — the debugger dumps GUEST-LINEAR (DSB+off is
correct; the +H shift is a SAVE-FILE law only). Re-check of the t5 ctrl bank
(hits.json dbg-tSYSSCR5b-a2): lib_handles read at 0x28A46A gave
[e50000,3b003e,e400e7,18e0191,e8...] whose HI WORDS e5/3b/e4/18e MATCH the
save-RAM handle law ([0x4846a+4r]>>16 = e5/3b/e4/18e, _wip_tSYSSCR5 F5c) — the
dumps were RIGHT. The actual t5 misread was dumping MGR+0x0..0x20 (struct head,
zeros) instead of MGR+0x7d0 (the record/name table).

## F7 — RUN 4 (dbg-tSYSSCR6c a2/a3/a4, 22:41-23:01, sub-block legs armed) —
THE DECISIVE REFUTATION: THE VIEW-ENTRY PAINT NEVER TOUCHES THE PAINTER.
Runs a2/a3/a4 all ENTERED THE VIEW (screen diff 94712 identical across runs —
deterministic repaint) with legs arm1a 0x271da, painter 0x284bc, slot3 0x27e80,
emblloop 0x28264, sub6 0x27ca0, subc 0x271ed, tail8bd8 0x28bd8, ctrl 0x28ec2,
sub8 0x2773e ALL ARMED simultaneously. Banked STOP6 hits (a4, matching a2/a3):
  ve#0 sub8 0x2773e msg=0x8 win=COSMOSWnd   <- the ONE paint msg that fires
  ve#1 ctrl 0x28ec2 msg=0x1 ret0=0x885fc    <- the t5 ctrl witness reproduced
  rp window (dial keys): 0 stops banked.
AUTHORITATIVE ATTRIBUTION = banked STOP6 lines + the rig's fire_pats PTY
WHOLE-LOG CENSUS (r299_leg_session.py:149/1662, t305-proven draw-cell pattern
matcher — NOT a naive address grep, which only matches arm/BP lines). Run a4
census: {ctrl43504:1, sub8:1, sub6:1, tail8bd8:1, arm1a:0, arm3cd/e/f:0,
arm42:0, armdef:0, painter:0, slot3:0, emblloop:0, subc:0}. a2 census matches
(sub8/sub6/tail8bd8 =1, rest 0). sub6/tail8bd8 fires were consumed by the
re-arm peek path (banked as leg=None post-rearm rows, e.g. a2 row3
eip=0x22851e) — fire count 1 each, STOP6 bank missed their regs. painter
0x284bc / slot3 0x27e80 / emblloop 0x28264 / arm1a 0x271da / subc 0x271ed:
ZERO fires through 3 full view-entries.
THEREFORE, EMPIRICALLY (3 independent view-entries a2/a3/a4, diff 94712 each):
  1. msg 0x8 is THE view-entry paint msg (entry 0x26b34 -> arm_lo 0x27dca
     dx==8 -> sub-block 0x2773e). arm1a (0x1a) NEVER fires on view entry.
  2. The msg-8 sub-block 0x2773e calls ONLY 0x5bf71 (line prim), 0x55208,
     and tail 0x28bd8 — NOT painter 0x284bc, NOT slot3 0x27e80.
  3. tail 0x28bd8 (gate [win+0xd4]==-1; else [win+0xbb] rect clip; callees
     0x5a1e4 x2 + 0x2fb38 x2 ONLY) is the ONLY in-blob callee of the paint
     msg — THE new S2b lead: 0x5a1e4/0x2fb38 are OUT-of-blob draw primitives.
  4. painter 0x284bc + slot3 0x27e80 + emblloop 0x28264 are NOT on the
     view-entry paint path at all. t5's emblem-blit-in-painter route
     (0x2837d) is now runtime-DEAD for view entry (t5 F5-F10 showed the blit
     sites never fire; F7 kills even the painter ENTRY).
  5. ctrl 0x28ec2 msg=0x1: reproducible 1x/attempt on view entry (t5's 2x
     included a forced-repaint fire; the rp dial-keys window here banked 0
     stops — repaint-by-keys does NOT re-fire ctrl within the armed window).
NEXT-ITERATION LEAD (S2b): disassemble 0x5a1e4 and 0x2fb38 (out-of-blob draw
primitives called by tail 0x28bd8 behind the [win+0xbb] rect-clip). If the
header sun-disc draws via these, the t3 'glow-routine re-invoke' lead is
CONFIRMED at primitive level and the disc rect comes from the [win+0xbb] clip
struct, NOT a shp record.
RUN LOGISTICS: BREAK lottery loss ~50%/attempt this session (a1,a2-run2,
a3-run2 lost; breakthroughs run3-attempt1, run4 attempts 2-4). Verdict-crash
bug fixed (int viewentry_diff in dictcomp). msg_stack = STACK CONTENT, only
meaningful at the entry arm 0x26b34; mid-blob it reads garbage (ctrl
msg_stack=0x3b coincidence; msg_dx=0x1 is the real edx).
