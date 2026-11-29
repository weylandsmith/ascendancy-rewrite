# tHALT-1 — CONTINUOUS ADVANCE HALTS ON EVENT POPUP (D37 item 2) — working log

## H1 — VENDOR FRAME PUMP MAPPED (2026-11-29, Ghidra 0x54650 decompile)
The sole caller of the EVENTWIN renderer FUN_00055ae8 is the MAIN FRAME PUMP
FUN_00054650 (also banked in shp.md S27 as the mouse-anchor selector — same
frame fn). Call site 0x54b74, gate VERBATIM (decompile):
    if ((*(short *)(&DAT_0000475a + param_1) != 0)          // EVENT RING COUNT != 0
        && (*(int *)(&DAT_00004226 + param_1) >> 0x10 == 1) // current-state == 1 (galaxy map)
        && (*(int *)(&DAT_0000489e + param_1) == 0))        // modal-blocked flag == 0
      FUN_00055ae8();   // pop ONE notice entry, show EVENTWIN
=> VENDOR LAW SHAPE [verified for the pump gate]: the notice modal is shown by
the FRAME PUMP whenever the event ring (ring-B, post fn 0x55a60 @+0x475e, count
u16 +0x475a) is non-empty and state==1. The pump pops ONE entry per pass
(S3 banked). Context param_1 = 0x7a35c (campaign core), so DAT-relative
0x475a == abs 0x7eab4 (pointer law; rel-form scan used, see H2).

## H2 — CONSUMER CENSUS OF THE EVENT RING (byte scan ascend_restored.bin)
disp32 rel 0x475a (count): 0x54b54 (frame pump gate above), 0x55acf, 0x55adc,
0x55b48, 0x55cbe, 0x55d7a, 0x55d96 — all inside 0x55a60..0x55dfx (the ring
manager family: post 0x55a60, render 0x55ae8, plus 0x55b48/0x55cbe/0x55d7a/
0x55d96 = ring admin). NO consumer outside the UI/ring family found in the
payload -> the halt decision is NOT a direct ring-count test in a turn loop;
it must be inside the ring manager family or via the command ring (ring-A
0x422c, consumer FUN_00055df4, jmp table 0x55e86 on code<=8, ships.md:1792).

## H3 — BUTTON MSG LAW (decompile FUN_000336b4 = type-0 button handler)
msg 6/7 (click): hit-test win rect; command code = win+0x47 (fallbacks 999 ->
param); if win+0x63==0 -> FUN_00056ad4(code) posts to RING-A; else FUN_00056ca4.
msg 8: class relay only, posts NOTHING. NEXTTURNCONT is TYPE 25 (windows.txt
ln556) so its press path is the TYPE-25 class handler, not FUN_000336b4.
TODO H4: name the TYPE-25 handler via the class-grid law (stride-6, cp =
grid_base-0x88, dispatcher 0x30d37 call [cp+0xc]) or find the continuous-
advance command code in ring-A jmp table 0x55e86.

## H4 — THE HALT LAW, MEASURED VERBATIM (2026-11-29; disasm 0x54b41..0x54ba8)
The CONTINUANCE LATCH is core dword [ESI+0x24d9c] (runtime abs 0x7e69c+P0;
Ghidra rel 0x24d9c — instruction census 7 refs, the whole consumer set).
Frame pump FUN_00054650 tail, disassembly VERBATIM:
    0x54b41 SAR EAX,0x10 / TEST / JLE 0x54b51        ; drain ring-A commands
    0x54b4a CALL 0x55df4 (resolver) / JMP 0x54b3b
    0x54b51 CMP word [ESI+0x475a],0   ; RING-B (NOTICE) COUNT
    0x54b59 JZ 0x54b79
    0x54b5b MOV EAX,[ESI+0x4226] / SAR 0x10 / CMP 1 / JNZ 0x54b79  ; state==1
    0x54b69 CMP dword [ESI+0x489e],0 / JNZ 0x54b79   ; modal-blocked flag
    0x54b74 CALL 0x55ae8              ; pop ONE notice -> EVENTWIN
    0x54b79 CMP dword [ESI+0x24d9c],-1 ; LATCH ARMED?
    0x54b82 MOV EAX,[ESI+0x4758] / SAR 0x10 / TEST / JNZ 0x54ba8 ; ring-B EMPTY?
    0x54b8f CMP [ESI+0x489e],0 / JNZ 0x54ba8
    0x54b98 MOV EDX,7 / ECX=0 / EBX=0 / CALL 0x56ad4 ; POST COMMAND 7 = ADVANCE
=> LAW (the D37 item 2 target, all legs cited):
 (L1) continuous advance = latch [24d9c]==-1; each frame pass posts ring-A
      command 7 (advance one turn) IFF latch armed AND ring-B count == 0
      AND no modal. The HALT is not a special stop: ANY notice queued makes
      ring-B non-empty, which BLOCKS the advance leg while the notice leg
      shows the popup — the counter freezes ON the turn the notice fired.
 (L2) stop set = EVERY ring-B entry (all notice kinds halt; the per-kind
      player-relevance filter lives in the FIRE gates, tEVENTS S3 — nothing
      invents a stop set at the test site).
 (L3) THE POPUP DISARMS THE LATCH (supersedes an earlier auto-resume guess).
      Renderer FUN_00055ae8 pops one entry (`read+1; if(read==count){read=0;
      count=0}` verbatim) and, when the notice queue is ENABLED (gate
      DAT_00010ba4==0), runs the modal runner FUN_0005526c, which VERBATIM:
      `local_1c = [core+0x24d9c]; [core+0x24d9c] = 0;` (save, DISARM), pumps
      a nested modal loop (FUN_0005558c sets the modal-block flag [489e]=-1,
      loops pump+draw until dismissed), then restores ONLY
      `if (DAT_00010ba4 == -1)` — FALSE in normal play (the renderer entered
      because it was 0; 0x20fd4 init sets -1 only from the FUN_00077ece env
      probe, and with -1 the queue NOOPs so the renderer never runs). Net:
      after the EVENTWIN closes the latch is 0 = MOTION STAYS STOPPED; the
      player must press CONT again. USER TESTIMONY VERBATIM MATCHES: "I
      continuous advance again, then it stops ... with another event".
 (L3b) CASE MAP of the ring-A resolver (jmp table 0x55e86, bodies disassembled
      0x55e90..0x55fc6): the case at 0x55f93 is the CONT BUTTON: calls
      FUN_00024dd0 (newly-visible-star scan: star latch DAT_48304 bit0 +
      owner/attitude test); if a star newly appeared -> queue event19 CONFIRM
      (p2 = the command param DX); ELSE `NOT dword [EBP+0x24d9c]` = TOGGLE
      the latch. The case at 0x55ecb = END-OF-TURN (calls FUN_00024f24, the
      sole caller of the victory comparator FUN_00024a34 — V LAW) + event19
      p2 = 8 if latch armed else 7 (0x55ee1 verbatim) + diplomacy loop.
      NEXTTURNCONT SENDMESSAGE 8 (windows.txt ln556) -> code 8 case; the
      frame pump posts EDX=7 = the NEXT TURN code (windows.txt NEXTTURN
      SENDMESSAGE 7, r1-savestate.md:115) = ADVANCE ONE TURN.
 (L4) latch WRITERS are EXACTLY 4 sites (instruction census 0x24d9c):
      0x55fc0 `NOT dword [EBP+0x24d9c]` (ring-A resolver case) = the CONT
      button TOGGLE (press ON, press again OFF); 0x552a7/0x554a7 modal
      launcher FUN_0005526c saves the latch, sets 0 while its nested pump
      FUN_0005558c runs, restores after (verbatim decompile); 0x55bf5
      renderer topic-19 (remaining-moves confirm) RE-ARMS the latch = -1.
      NO WRITE EXISTS in the NEXTTURN path => tPF-1's inferred "manual NEXT
      TURN cancels the latch" is SUPERSEDED by this measurement.
 (L5) command 7 identity: windows.txt NEXTTURN SENDMESSAGE 7 VERBATIM
      (r1-savestate.md:115) — the one-day button posts the SAME ring-A code
      the frame pump posts per frame. Code 7 = ADVANCE ONE TURN [verified by
      shared code + pump semantics]. (ring-A jmp table 0x41220 is
      RAM-relocated per ships.md:1795 — the case-body map is a named
      residue, NOT needed for the halt law.)
 (L6) event19 p2 encoding (0x55ee1 verbatim): the remaining-moves confirm's
      param2 = 8 if latch armed else 7 — corroborates latch semantics.
## H6 — WITNESS: THE USER'S SCENARIO RECORDED (2026-11-29)
scripts/tHALT1_witness.sh VERDICT PASS (seed 5 scratch, Xvfb :99, killed BY
PID): queue Factory via the popup-BUILD armed-cell leg (tile-5 popup at
(370,240) MEASURED ids=54,51 -> Build rect (240,352) -> list row 0 ->
"ordered armed cell 5"), press CONT (594,67): pump ticks; ON t30 the line
`ui cont advance halt t30 notice: Construction of Factory is complete on
Amoroso I.` prints and the tick stream FREEZES at 30 (3 s watch: 30->30);
screenshot halt-modal.png SHOWS the counter 00030 with the EVENTWIN modal
(60,100-395,355), text "Construction of Factory is complete on Amoroso
I." + Go-to-Planet + OK (vision-graded, work/r1/bank-tHALT1/halt-modal.png);
OK (330,332) dismisses ("ui notice dismiss (ok)") and NOTHING resumes
(latch stays disarmed, H4/L3); CONT again -> ticks resume (30->43). This is
the D37 item 2 target experience verbatim: "it stops the counter on day 30
... with an event popup ... I continuous advance again".
scripts/tPF1_witness.sh AMENDED + PASS: toggle-off at stage3 ("ui cont
advance cancelled" from the CONT press), stage4: a latched pump SURVIVES a
manual NEXT TURN press (the tPF-1 cancel leg is gone).
RESIDUE BANKED (NOT this task): the tPLB1b tilepx lattice geometry has
DRIFTED from tileHitFor/tileCenter — scripts/tPLB1b_buildloop_witness.sh is
RED at HEAD (measured: both tile legs log nothing; tiles hit at the
tPLB1b-derived pixels (297,376)/(246,393) refuse or miss). The halt witness
routes around it via the popup-BUILD leg. Fix belongs to a tPLB-R2 task.
SUITE: 667/0 (5 TPF1-A predicate pins RETIRED per their own seam status,
replaced by timehalt_ring_membership_tHALT1 + the rewired
timehalt_wiring_tHALT1).

## H5 — PORT DELTA (executed; item 1 amended by the L3 correction — the
popup DISARMS the latch, it does not auto-resume)
1. pump leg (ui.cpp:1729): add `noticeQueue.empty()` to the gate (L1); the
   halt DISARMS contMode (L3: modal runner save-0/restore-unreachable);
2. NEXTTURNCONT press: TOGGLE (L4 0x55fc0), not always-on.
3. NEXT TURN press: drop the contMode cancel (L4/L5: no latch write exists).
4. nextTurnContAttends (TPF1-A seam): replace the text heuristic with the
   cited ring analogue — a NEW event line with star>=0 (the ring-B entry
   analogue) halts; VICTORY stays (game end, not latch law). sfxForEvent
   reverts to sound-only (audio.md §5 scope).

## H7 — MUTATION SWEEP 6/6 CAUGHT (2026-11-29, scripts/tHALT1_mutate.py)
Snapshot-based (cp-back restore + md5-verify + utime per skill 8b/11);
AFTER-RESTORE 667/0 OK; checkpoint commit 3afdb38 pre-sweep (skill 8a2).
  M1 star>=0 -> star>0            CAUGHT timehalt_ring_membership (star-0 leg)
  M2 VICTORY prefix -> substring  CAUGHT timehalt_ring_membership (mid-text)
  M3 toggle -> always-on          CAUGHT timehalt_wiring (toggle form)
  M4 re-add NEXT TURN cancel      CAUGHT timehalt_wiring (no-write leg)
  M5 drop ring gate from pump     CAUGHT timehalt_wiring (pump anchor)
  M6 disarm on events().empty()   CAUGHT timehalt_wiring (halt anchor)
Vacuity note (skill 14): the wiring pins are SOURCE-TEXT by design (the
pump lives inside runCampaignUi — no seam to call); the live behaviour is
carried by the two witnesses (H6), and gate 4c-b exercises the real loop.

## H8 — LEDGER DISPOSITION (honest negative)
NO OQ ROW TOUCHED: D37 items are the defect queue (docs/DECISIONS.md D37
item 5), not an OPEN-QUESTIONS row; the halt law is banked here + cited in
ui.h/ui.cpp. open=[OQ-016, OQ-019] unchanged. GATE 0, LEDGER AUDIT OK,
INDEX OK, SUITE 667/0.

## PORT STATE (before this task; historical)
- contMode latch ui.cpp:359, pump ui.cpp:1729-1755, stop predicate
  nextTurnContAttends ui.cpp:118-124 (TPF1-A seam: VICTORY prefix / "owner 0 "
  prefix / contains "player" / sfxForEvent != null).
- tEVENTS-1 modal: noticeQueue drained from camp.events() WATERMARK every pass
  (ui.cpp:764-777), star-bearing lines only; noticeUp = !noticeQueue.empty();
  modal input ui.cpp:791-825 (Escape/GoToPlanet/OK); paint ui.cpp:3956.
- GAP (the user symptom): the cont pump stops on the ATTENDS TEXT PREDICATE
  over new event lines, then advances AGAIN next tick? No — it sets contMode
  false on stop. The real gap: (a) predicate is a guess-seam, not the vendor
  ring test; (b) vendor halts with the POPUP UP and RESUMES latched motion on
  the next CONT click; ours stops + modal shows via watermark drain — but
  does the pump stop happen the SAME turn the notice is queued? (advanceOnce
  -> events appended -> same iteration scans new lines -> stop: yes). What's
  missing per user report: after dismissing the popup, "I continuous advance
  again" works only if he clicks CONT again — matches vendor? (vendor: NEXTTURN
  press cancels; CONT press re-arms). NEED: vendor truth on whether the stop
  clears the latch or pauses it, and WHICH notice kinds halt (ring-B entries
  are ALL player-relevant by construction per tEVENTS fire gates: every
  0x55a60 call site with a planet/star param gates on owner==player EXCEPT
  the diplomacy/arrival families — check those).
