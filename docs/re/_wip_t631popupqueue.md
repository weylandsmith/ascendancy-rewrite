# t631-POPUPQUEUE — EVENT POPUP SEQUENCING (working notes)

Task: when several events land the same day, show ONE popup, and the NEXT popup
must not appear until the player has RETURNED TO THE GALAXY SCREEN. Reported:
planet-project popup -> "Go to Planet" -> research popup paints ON TOP of the
planet screen; the vendor holds it until the player exits to the galaxy view.

Method: derive the pump's RE-ARM/DISARM predicate (D46: TRIGGER -> PREDICATE,
never the resolver's own semantics). Static disasm of work/ascend_restored.bin
(base-0; file offset == address) via scripts/t399_disasm.py under
/home/hrethric/tools/revenv/bin/python (capstone 5.0.7; system python3 lacks
capstone).

## W0 — D46 EVIDENCE ROLES (the standing evidence-role law; this row is a
## queue-hold behaviour, so the role assignment IS the finding — d665f08f
## ported a resolver as if it were a trigger and colonised with no player
## input. Roles here, each from the disassembly above):
  TRIGGER   the main-loop POLL, not an input event: FUN_00054650 is called
            once per main-loop pass (sole rel32 callers 0x217b3 inside
            0x20fd4, whose own caller 0x7b817 sits in the program-entry
            trampoline 0x7b7d7) and once per nested-pump pass (0x555f9 inside
            0x5558c). Nothing "fires" a popup; the queue is POLLED.
  PREDICATE 0x54b51 (ring-B write cursor != 0), 0x54b64 (current state id
            == 1, the galaxy map), 0x54b69 (nested-modal flag [core+0x489e]
            == 0). ALL THREE must hold on the same pass, and they are
            re-evaluated every pass — the hold is a poll gate, not a timer.
  RESOLVER  0x55ae8 itself (pops one record, dispatches, advances the cursor)
            and 0x56ad4 (the ring-A state-switch post it emits).
  PRESENTATION 0x5526c (the modal runner that paints and runs the dialog) and
            the 0x34a04 layout pass (tEVENTBTN).
  THE CHAIN, stated the way D46 demands: POLL (0x217b3/0x555f9) -> PREDICATE
  (0x54b51 & 0x54b64 & 0x54b69) -> RESOLVER (0x54b74 -> 0x55ae8 pops ONE
  record) -> PRESENTATION (0x55b88 -> 0x5526c runs the dialog). The port's
  defect was porting the PRESENTATION and the RESOLVER while omitting the
  PREDICATE: it drew whatever the queue held, on whatever screen was up.
  NOT CLAIMED: that any particular event's arrival is itself triggered by
  anything measured here — the 19 post sites of 0x55a60 are censused in
  docs/re/planets-ui.md (fire sites, S2-S3), not by this iteration.

## W1 — FUN_00055ae8 pump, hand-decoded 0x55ae8..0x55dba [verified raw]
Roles tagged per D46.

  0x55ae8 push regs; sub esp,0x10; esi := eax (core ctx 0x7a35c)
  GATE1 0x55af3 `cmp dword[0x7a358],-1; je 0x55db1`   PREDICATE (re-entrancy
        lock; 0x7a358 == -1 means no popup ctx; pump bails)
  GATE2 0x55b00 `eax=[esi+0x4758]; sar eax,16; test; je 0x55db1`  PREDICATE
        (ring-B write cursor hi word == 0 -> nothing queued -> bail)
  GATE3 0x55b11 `eax=[esi+0x4226]; sar eax,16; cmp eax,1; jne 0x55db1`
        PREDICATE — THE VIEW-STATE GATE. [core+0x4226]>>16 must == 1.
        t309 S35b measured mode4226 = VIEW ID (map 1, system 0x10). So the
        pump hands out NOTHING unless the current view is the MAP (galaxy)
        view. [verified disasm + t309 witness]
  0x55b23 edx=0x85943, edx=0x2d9c, call 0x2a428 on !ebp — assert/trace string
        pair (0x85943/0x2d9c), not a gate.
  0x55b46 read cursor rc = [esi+0x475a]>>16; rec = esi+0x475e+rc*10
  0x55b69 call 0x2ab04(rec, ebp=count) -> eax (record read helper)
  0x55b6e edi := ds:0x10ba4 ; [0x7a358] := -1 (ebx=-1)
  0x55b80 if edi==0: call 0x5526c(rec) -> [esp+8] (third record field /
        adjudicator; [esp+8] is read by the type-0x10/0x11 arms at 0x55c46,
        0x55d25)
  0x55b9b [0x7a358] := 0 (lock released before dispatch)
  0x55ba1 eax==0 -> 0x55d6f (null arm, edi stays 0 from 0x55b99)
          eax!=0 -> 0x55cbc decode arm:
            ecx = [ebp+0x475c]>>16 = record TYPE
            eax = [ebp+0x4760] (p1), edx = [ebp+0x4764] (p2)
            type tree (matches aicode.md S7.1):
              0        -> 0x55bae edi=0x14
              1,2,15   -> 0x55bb8 edi=0x11, ds:0x43508 := eax
              3..9,20..22 -> 0x55c17 ship-availability family (edi=0xd or 0x10)
              16,17    -> 0x55bc7 edi=0x11, ds:0x43508 := edx
              18,19    -> 0x55bd7 [esi+0x24d9c]:=-1 (sub-arm 7 -> ring-A post
                          0x56ad4 code 1; t[esp+8] is 0 from 0x55b74 and never
                          rewritten for these types -> DEAD, per aicode S7.1)
              23       -> 0x55c04 ds:0x6775 := byte
              10..14,24,25,>=26 -> 0x55d69 with edi=0 (NO EFFECT ARM)
  TAIL 0x55d6f read-cursor advance:
        dx = [esi+0x475c]+1 ; bx = [esi+0x475a] ; [esi+0x475c] := dx
        if dx == bx: [esi+0x475c] := 0 ; [esi+0x475a] := 0   (wrap-zero both)
  RE-ARM 0x55d9c ebx = (int16)edi ; test ; je 0x55db1 (NO post when edi==0)
          else call 0x56ad4(esi, edx=1, ecx=1)  -- posts RING-A CODE 1.

  *** THE THREE PUMP LAWS (static, this iteration): ***
  L-A ONE-RECORD-PER-CALL: exactly one record is decoded and its cursor
      advanced per pump call (single read at 0x55b46, single advance at
      0x55d6f). There is NO inner drain loop inside 0x55ae8 — the queue hands
      out ONE record per invocation, ever.
  L-B VIEW GATE: GATE3 [core+0x4226]>>16 == 1 (MAP view). While the player is
      in the system/planet view (0x10 per t309 S35b), the pump bails at
      0x55b1d having consumed NOTHING — the queue holds. This is the vendor
      mechanism behind the reported symptom.
  L-C DISMISS SIGNAL = ring-A code 1: the re-arm is not a re-loop; it posts
      RING-A code 1 (msg 1) via 0x56ad4 ONLY when the dispatched arm set
      edi != 0. Records whose arm leaves edi==0 (types 10..14, 24, 25, >=26,
      and the 0x55ba1 null path) drain SILENTLY (cursor advances, no msg).
      Types that set edi (0,1,2,3..9,15..23 family) post msg-1 -> the
      EVENTWIN/message pump is signalled to present.

## W2 — THE CALLER: FUN_00054650 is a POLL, THE GATE IS VIEW+MODAL [verified
### raw 0x54b51..0x54ba3, scripts/t399_disasm.py 0x54b00 0x54bd0]

    0x54b51  cmp  word [esi+0x475a], 0   ; je 0x54b79   RING-B non-empty test
    0x54b5b  mov  eax,[esi+0x4226]
    0x54b61  sar  eax,16
    0x54b64  cmp  eax,1                  ; jne 0x54b79   VIEW ID == 1 (MAP)
    0x54b69  cmp  dword [esi+0x489e],0   ; jne 0x54b79   NO MODAL WINDOW UP
    0x54b72  mov  eax,esi
    0x54b74  call 0x55ae8                              RESOLVER: hand out ONE
    0x54b79  cmp  dword [esi+0x24d9c],-1 ; jne 0x54ba8  (ship-picker modal)
    0x54b82  mov  eax,[esi+0x4758]
    0x54b88  sar  eax,16
    0x54b8b  test eax,eax                ; jne 0x54ba8  ring-B still non-empty
    0x54b8f  cmp  dword [esi+0+0x489e],0 ; jne 0x54ba8  modal up
    0x54b98  mov edx,7 ; call 0x56ad4                   post msg 7 = NEXTTURN

There is NO inner drain loop: 0x54b74 is a single call, and control then falls
through to the msg-7 site. FUN_00054650 is called once per main-loop iteration
(0x217b3 inside fn 0x20fd4 = MAIN GAME LOOP; 0x555f9 inside fn 0x5558c — ships.md
S35, re-verified by the 0x54650 prologue at 0x54650). So the vendor's
deferral is a POLL RE-EVALUATED EVERY LOOP TICK, not a dismiss trigger:

*** THE QUEUE LAW (t631-POPUPQUEUE) ***
  The event ring hands out its next record on a main-loop tick IFF
      ring-B non-empty  AND  VIEW ID [core+0x4226]>>16 == 1 (galaxy map)
      AND                    modal flag [core+0x489e] == 0
  and it hands out EXACTLY ONE record per tick (W1 L-A).
  Consequences, both matching the user report:
   (1) A popup whose button NAVIGATES (Go^to^Planet / Go^to^Research changes
       the view id 1 -> 0x10/0x11 per t309 S35b view-id law) leaves the view
       gate FALSE, so the NEXT queued record waits — it cannot paint over the
       planet/system screen. It is handed out on the first tick after the
       player returns to the map view.
   (2) A popup dismissed by OK closes the modal, [core+0x489e] -> 0, so the
       next record is handed out on the very next tick (same screen).
   (3) NEXTTURN (msg 7) is gated on the SAME pair of tests, so continuous
       advance cannot outrun a pending popup — the 2026-11 halt-on-event law
       ported earlier is this same 0x54b82/0x54b8f pair.
  VIEW-ID EVIDENCE [verified, ships.md S35b t309 + S36/t318]: mode4226 is the
  VIEW ID — map 1, system 0x11/0x10, shipclick 0x12. MODAL-FLAG EVIDENCE:
 [core+0x489e] is the modal-blocked flag (t409 modal-precedence law,
 _wip_tESC1.md:49-59 — the Escape path checks it FIRST and clears it with
 [core+0x48a2]:=[0]; debugflags.md:27 shows the batcon armed path zeroing
 0x489e/0x48a2).

 ## W2b — THE GATE IS THE CURRENT STATE ID, AND 0x489e IS THE NESTED-PUMP FLAG

  CORRECTION TO W2'S LABELLING (do not carry it forward): [core+0x4226]>>16 is
  NOT a free-form "view id" of unknown provenance — t337 S56 (docs/re/ships.md
  S56, MEASURED 537 saves) GEOMETRY: dword core+0x4226 is TWO u16s; LOW =
  distinct-group count, HIGH = core+0x4228 = CURRENT STATE ID, touched by
  exactly three sites (writers 0x56f66 SET-STATE fn 0x56e10, 0x570c2 clear;
  reads 0x56e20/0x56f39/0x570b9), histogram {0:122, 1:236, 16:5, 17:174}.
  State ids are the windows.txt STATE ids the port already uses
  (rewrite/src/ui/statuslaw.h:46 kScreenMap=1, kScreenSystemView=16,
  kScreenPlanet=17, kScreenResearch=20). SO THE PUMP GATE AT 0x54b64 IS
  "CURRENT STATE == 1 == THE GALAXY MAP", measured in 236 saves.

  [core+0x489e] FULL WRITER CENSUS (exhaustive: 18 disp32 occurrences, all
  decoded): writes at 0x5450a (=0), 0x54a26 (=0), 0x54ecb (=0, the Escape
  path), 0x56324 (=0, inside the ring-A resolver 0x55df4's jump-table region),
  0x555ac (=-1, the ONLY arming store). Reads at 0x5468c 0x5471d 0x547f4
  0x549e5 0x54a8c 0x54b6b 0x54b91 0x54e92 0x55279 0x5558e 0x555c7 0x56015
  0x59a55.
  The single arming store sits in fn 0x5558c (0x5558c..0x5563c), which is a
  NESTED PUMP LOOP, not the main loop: it asserts the flag clear, arms it -1,
  loops `while [core+0x489e] == -1` { 0x555f9 call 0x54650; 0x55603 call
  0x55020; 0x55608 conditional 0x559c8 } while ds:0x660c == -1, and exits when
  any writer stores 0. Sole caller 0x553f3 (rel32 census: 0x5558c has exactly
  one caller; 0x54650 has exactly two — 0x217b3 main game loop and 0x555f9).
  So 0x489e != 0 means "a nested pump owns the screen", and the ring-B pump
  call at 0x54b74 is skipped for the whole duration of such a pump. The popup
  runner 0x5526c ASSERTS the flag is CLEAR (0x5527d cmp/je skips the assert
  call at 0x55286 only when [core+0x489e]==0) — the modal runner is not
  entered from inside a nested pump.

## W2c — THE GOTO IS A CONSUME-THEN-POST-STATE-SWITCH, NOT A RE-QUEUE
  Pump tail, in ORDER [verified raw 0x55d6f..0x55db1]:
    0x55d6f read cursor += 1, wrap-zero both cursors when it meets the write
          cursor  ->  THE RECORD IS CONSUMED FIRST
    0x55d9c movsx ebx,di ; test ebx,ebx ; je 0x55db1  -> edi==0 arms NOTHING
    0x55da3 ecx=1, edx=1, edi=arm, eax=core, call 0x56ad4
  Poster 0x56ad4 layout [verified raw 0x56ad4..0x56b5a]: word CODE at
  [core+0x422c+idx*10], dword PARAM(edi) at +0x422e, dword ECX at +0x4232,
  index inc at +0x44ac (asserts index<0x20 at 0x56ae9).
  Resolver 0x55df4 copies 0x140B bytes +0x422c -> +0x436c, zeroing the index,
  then jumps the code<=8 table (0x55e86; the table DATA is RAM-relocated, do
  not decode the file image — t337). Its code-1 arm at 0x55e8e..0x55ea3 reads
  edx = the record's PARAM and calls 0x56e10 = SET-STATE — the law t337 S56
  verified live (star-select posts code 1 param 0x10; "SET-STATE edx=0x10
  WITNESSED LIVE", t338).
  THEREFORE the popup's goto arm (edi = 0x11 planet / 0x14 research / 0xd) is
  executed as a POSTED STATE SWITCH to that state id, and the event record is
  already consumed when it is posted. A popup opened from a popup button
  neither re-queues nor replaces anything: the queue simply holds the NEXT
  record behind the W2 state gate, which the new state (17/20) now fails.
  This is the whole answer to the task's re-queue question.

## W2d — THE POPUP IS RUN MODALLY *INSIDE* THE PUMP CALL, AND THE BUTTON VALUE
### IS THE DISPATCH ARGUMENT (this is what actually holds the queue)

  Re-reading the pump head with the window-manager helpers named [verified raw
  0x55ae8..0x55db1 + 0x5526c..0x553f3 + 0x5558c..0x5563c]:

    0x55b2c call 0x56d1c(edx=0x85943)  -> ebp = the EVENTWIN window object
          (0x56d1c is the find-window-by-name helper; the same call shape
          appears in the popup runner at 0x552bc and in the ability path at
          0x56004). Assert it exists (0x55b37 assert 0x630 / str 0x2d9c).
    0x55b46..0x55b69  record = core+0x475e + rdcursor*10; 0x2ab04(window,
          record) FILLS the dialog from the record (text/shapes/buttons).
    0x55b6e edi = ds:0x10ba4 ; [0x7a358] := -1 (re-entrancy lock) ; [esp+8] := 0
    0x55b80 if (ds:0x10ba4 == 0)  call 0x5526c(core, ebx=0, edx=record)
                              -> eax = THE BUTTON THE PLAYER PRESSED
    0x55b8f [esp+8] := eax
    0x55b9b [0x7a358] := 0 (unlock)
    0x55ba1 test eax,eax -> 0 = NULL ARM (no dispatch at all, straight to the
          cursor advance) ; != 0 -> the type tree, where eax is reloaded as the
          record's p1 and [esp+8] (the button) is the discriminator at
          0x55c46 `cmp [esp+8],1` / 0x55c44 `cmp [esp+8],2` and 0x55d25
          `cmp [esp+8],1`.
  0x5526c IS THE MODAL RUNNER: it looks the window up, calls its vtable
  (+0xa7 -> +0xc / +0x8), and at 0x553f3 calls 0x5558c — the NESTED PUMP LOOP
  (W3: arms [core+0x489e] = -1 at 0x555ac and loops 0x54650/0x55020 while the
  flag stays -1). So while the popup is on screen the pump's own gate term
  `[core+0x489e]==0` (0x54b69) is FALSE, and the ring cannot hand out another
  record. 0x5526c is the same runner the ability dialog uses (caller 0x56029,
  right after the ABILITYWIN opener 0x537b14 -> 0x37b14 at 0x56010), which is
  why one modal at a time is the vendor's invariant rather than a per-dialog
  rule.

  *** ANSWER TO THE TASK'S QUESTION (what must hold for the NEXT record): ***
  R1 ONE POPUP AT A TIME: the popup runs inside the pump call through the
      nested-pump runner 0x5526c, which arms [core+0x489e]=-1 (0x555ac, the
      ONLY arming store in the image) and the pump's 0x54b69 test refuses while
      it is armed. Nothing else needs to hold: the second record simply waits.
  R2 GALAXY-SCREEN GATE: the pump call site 0x54b74 is guarded by
      CURRENT STATE ID ([core+0x4226]>>16, = core+0x4228 per t337 S56) == 1,
      measured in 236 saves {0:122,1:236,16:5,17:174}. Planet = 17, research =
      20, system = 16 all FAIL the gate, so a record queued while the player is
      on the planet screen waits there until the state returns to 1.
  R3 NO RE-QUEUE: the read cursor advances at 0x55d6f BEFORE the goto is
      posted at 0x55da3..0x55dac (ring-A code 1, param = edi), and the
      resolver's code-1 arm 0x55e8e..0x55ea3 calls SET-STATE 0x56e10 with that
      param (t337 S56 law, t338 live witness). So a popup opened from a popup's
      button CONSUMES its record and SWITCHES STATE; the queue holds the rest.
  R4 THE BUTTON DECIDES THE SWITCH: help.txt event blocks label the buttons
      "Go^to^Planet/Go^to^Research msg 1" and "OK msg 0" (tRES2-1), and the
      pump's dispatch argument is the runner's return value, with
      `test eax,eax / je null-arm` at 0x55ba1. So OK (msg 0) = dismiss with NO
      state switch at all, and only the msg-1 button arms 0x11/0x14. This
      REFINES tRES2-1's goto law (which read the type tree alone): the type
      chooses the DESTINATION, the button chooses whether to go.
  R5 RING DEPTH 32: the post fn 0x55a60 refuses when the write cursor hi word
      == 0x20 (0x55a7f `cmp edx,0x20` -> return 0, record NOT stored) — ships.md
      S35 restates it. With R2 holding records on a non-map screen the cap is
      now reachable; the port must drop the 33rd pending record, not grow.

  PORT DEFECT (ui.cpp): `const bool noticeUp = !noticeQueue.empty();`
  (ui.cpp:1136) has NO state term and NO modal term, so a held notice paints
  over the planet/research/system screen — exactly the user's report. Second,
  latent UB found while reading that block: noticeUp is const, computed before
  the SDL drain, and the paint at ui.cpp:6923 dereferences
  noticeQueue.front() under `if (noticeUp)` — dismissing the LAST notice with a
  click in the same pass empties the vector and the paint reads front() of an
  empty std::vector. The gate recompute fixes both.

## W2e — THE CONT-ADVANCE HALT IS THE *SAME* GATE MINUS THE STATE TERM
### [verified raw 0x54b79..0x54ba3] The post-NEXTTURN test is ring-B-EMPTY
### (0x54b82 `[core+0x4758]>>16` test) AND no modal pump (0x54b8f), but NOT
### state==1. So continuous advance halts for a pending event on ANY screen,
### while the popup itself only paints on the map screen. The port's
### contMode halt (ui.cpp `if (contMode && !noticeQueue.empty())`, tHALT-1)
### already matches the vendor's two terms and needs NO change; only the
### notice's own admission needed the state term. This is why the user saw the
### halt working but the popup misplaced — the port had one of the three legs.

## W4 — PORT CHANGE (t631-POPUPQUEUE, shipped this iteration)
 rewrite/src/ui/layout.h  NEW pure law `eventPumpOpen(stateId, ringNonEmpty,
   modalPumpArmed)` = `ringNonEmpty && stateId == 1 && !modalPumpArmed`
   (0x54b51/0x54b64/0x54b69) + `kEventRingCap = 32` (0x55a60 0x55a7f).
 rewrite/src/ui/ui.cpp    `const bool noticeUp = !noticeQueue.empty()` ->
   a lambda `noticeUp()` = eventPumpOpen(screen, !noticeQueue.empty(),
   abilityOpen), called at all four use sites (3 input legs + the paint).
   Second defect fixed by the same change: the old snapshot was computed
   BEFORE the SDL drain, so dismissing the LAST notice with a click in the
   same pass left noticeUp true and the paint at ui.cpp:6941 dereferenced
   noticeQueue.front() on an EMPTY std::vector (latent UB, no witness needed
   to state it). A lambda re-evaluates per use, so a click that navigates
   mid-drain also hides the notice in that same pass.
   Drain cap: new notices are admitted only while
   noticeQueue.size() < kEventRingCap (oldest kept), mirroring 0x55a60's
   refuse-to-store at depth 32.
 `abilityOpen` is the port's only modal-runner twin (the ABILITYWIN modal,
 whose vendor runner reaches 0x5526c -> 0x5558c exactly as the event popup's
 does, 0x56010 -> 0x56029). [inferred] that the planet-screen popups
 (planetPopup/projectOpen) are NOT 0x489e-class modals: those are INDPOPUP-
 class dialogs, not help-dialog runners through 0x5526c, and no 0x489e writer
 was found on their paths (the 5 writers are 0x5450a/0x54a26/0x54ecb/0x56324/
 0x555ac). Keeping them out of the gate is the conservative reading; if a
 later witness shows a planet popup arming 0x489e, it joins the term.
 Pins: rewrite/tests/test_popupqueue_t631.cpp (4 tests: state gate over all
 8 screen ids + 0 + -1; modal/empty legs; cap 32; wiring anchors incl. the
 negative pin that the old `const bool` snapshot is gone and >= 4 `noticeUp()`
 call sites). Suite 973 tests / 0 failed (969 before + 4).

 NOT CLAIMED (honest limits): no LIVE witness of a held popup — the witness
 for the gate is the static gate at 0x54b51/0x54b64/0x54b69 plus t337's
 537-save state-id histogram, not a capture of the vendor holding a popup
 while sitting on a planet screen. The state-id identity (1 = galaxy map) is
 the measured part; "the vendor visibly waits" is INFERRED from the gate plus
 the user's own report of the original's behaviour. A capture witness would
 upgrade it, and the row stays open on that residue.

## W3 — [core+0x489e] FULL WRITER CENSUS (exhaustive: every disp32 0x489e in
 ## the image = 18 hits, decode-verified) [verified, raw byte census + disasm]

 WRITES (5):
   0x555ac  mov dword [ecx+0x489e], -1   ARM — first thing inside fn
         0x5558c (prologue 0x5558c push ebx/ecx/edx/edi; mov ecx,eax),
         preceded by an ASSERT cmp [eax+0x489e],0 / je (assert line 0x573
         string 0x2d35 — arming while already armed is an assertion
         failure: the modal runner is NOT reentrant).
   0x5450a  mov dword [ecx+0x489e], 0    DISARM (+0x48a2:=0 too)
   0x54a26  mov dword [esi+0x489e], 0    DISARM (+0x48a2:=-1) — the
         0x54a26 road inside the pump fn (t319: "the +0x489e!=0 road
         writes [489e]=0 + [48a2]=-1 and jumps 0x54aca — NO pump call")
   0x54ecb  mov dword [ecx+0x489e], 0    DISARM (+0x48a2:=0) — the Escape
         path (tESC1: 0x54e96 cmp [ecx+0x489e],0 first)
   0x56324  mov dword [ebp+0x489e], 0    DISARM (+0x48a2:=ecx) — inside the
         ring-A resolver 0x55df4's jump-table region (0x55e86 jmp table
         targets 0x56324 leg; code<=8 table)
 READS (13): 0x5468c 0x5471d 0x547f4 0x549e5 0x54a8c(cmp) 0x54b6b(pump gate)
   0x54b91(msg-7 gate) 0x54e92(escape) 0x55279(assert in 0x5526c runner:
   cmp [ebp+0x489e],0 je — ASSERTED ARMED, see below) 0x5558e(assert)
   0x555c7(cmp -1 loop test) 0x56015(post-0x37b14 ability call) 0x59a55(read).

 KEY STRUCTURE — fn 0x5558c IS THE OUTER GAME-STATE PUMP LOOP (the second
 caller ships.md S35 named): [verified raw 0x5558c..0x5563c]
   0x55592 assert [eax+0x489e]==0 ; 0x555ac [ecx+0x489e] := -1   ARM
   0x555bc [ecx+0x48a2] := 0
   loop 0x555cb: edi := [ecx+0x489e]; cmp edi,-1 jne exit   (loop while ARMED)
     0x555d6 cmp edi, ds:0x7ec06 -> call 0x59af4(0x7a35c) or 0x2a7fc(0x4849c)
     0x555f9 call 0x54650(0x7a35c)      <-- the core pump (one ring record
                                           max per pass, gated W2)
     0x55603 call 0x55020(0x7a35c)
     0x55608 if ds:0x7ec06 != 0: call 0x559c8(0x7a35c)
     0x5561b loop while ds:0x660c == -1  (the t309 pump gate)
   exit 0x55624: [0x484dc]:=[0x484e0]:=[0x484a0]:=0; ret
 So the flag is ARMED (-1) once for the whole outer pump lifetime and the
 exit test cmp edi,-1 means a DISARM (a writer storing 0) BREAKS the outer
 loop back out to the caller. The 0x5526c popup runner ASSERTS the flag is
 armed (0x55279 cmp je 0x55297 — on the armed path the assert call is
 SKIPPED); it is called from inside 0x54650 (0x548f7, with the ring record's
 p1 as ebx after 0x33f40 built the window at 0x548ea) and from 0x56029 after
 call 0x37b14 (the ABILITYWIN opener — same modal-runner shape).

 *** THEREFORE: 0x489e==-1 = "the game-state pump owns the screen" and the
 EVENTWIN popup runner 0x5526c runs INSIDE the pump pass. The next ring
 record can only be handed out on a later pass of 0x54650, and each pass
 re-tests VIEW==1 AND 0x489e==0. The deferral the user reports is W2's
 POLL GATE, not a dismiss flag: while the player sits on the planet/system
 screen (view id != 1) the pump's 0x54b64 jne skips the call to 0x55ae8
 entirely — the queue HOLDS; the first pump pass after the view returns to
 the map hands out the next record. [verified]
