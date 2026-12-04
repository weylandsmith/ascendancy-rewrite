# tSYSSCR-12 WIP — S6 research-tree NEW-badge seam: port the SEEN-flag law

Assignment: STATE.md NEXT ACTION tSYSSCR-12 — land seam S6 (research.md S18
F3): vendor ring frame 3 keys on the SEEN byte rec+0x4b (sole reader
0x4843d -> esi=3 at 0x48452), NOT the owned byte rec+0x4a; SEEN is set at
acquisition and CLEARED for the local race by the research-window msg arm.
Port today maps owned->3 in resNodeFrame (researchview.cpp:327, ui.cpp:3771).

## F1 — THE CLEAR ARM IS msg==2 ONLY (CORRECTION to research.md S18 wording)
Re-disassembled the dispatch chain verbatim (work/ascend_restored.bin):
  fn entry 0x47614 (push esi/edi/ebp; sub esp,0x18; esi=eax win, edi=edx msg)
  0x47624 cmp dx,6 / 0x47628 jb 0x47d7f / 0x4762e jbe 0x477e4   (msg<=6 -> 0x477e4)
  0x47d7f cmp dx,2 / 0x47d83 jb 0x47e44 / 0x47d89 jbe 0x47721   (msg==2 ONLY)
  (msg==3 -> 0x47aa1 sub-dispatch; msg 4,5 -> 0x47e44)
Jump-target scan over fn 0x41e34..0x47eb0 (E9/70-7F/0F8x): 0x47d7f has EXACTLY
ONE inbound jump (0x47628 jb), 0x47721 has EXACTLY ONE inbound (0x47d89).
=> THE CLEAR-ALL-B LOOP 0x47749..0x4776a RUNS ON msg==2 AND NOTHING ELSE.
   research.md S18 / STATE NEXT said "msg 2/3" — WRONG for the clear loop
   (msg 3 goes to the 0x47aa1 sub-dispatch). S18 wording to be corrected.
Clear loop verbatim (0x47721..0x4776a): al=1<<(byte ds:0x7458e local race),
bl=~al; loop edx=0..count(word[0x74744])-1: bh=byte[eax+0x7478f] (row edx
rec+0x4b), eax+=0x4b, bh&=bl, store byte[eax+0x74744] == same byte
(post-increment spelling, F1 of tSYSSCR-11). Then invalidate call 0x336b4 +
0x56434(0x41) and RET (0x47662..0x47678 epilogue path) — does NOT fall
through to the select arm 0x47797.

## F1b — MSG 2 IS WINDOW-HIDE, NOT OPEN (CORRECTION to the STATE wording
"cleared when the research screen is opened"). Evidence (this session,
restored.bin disasm):
  (a) fn 0x30f40 dispatcher, msg>5 arm 0x30f71: checks the window's three
      visibility flags [eax+0x39]/[+0x35]/[+0x3d] all != 0, THEN sends
      msg 2 to the CHILD window (esi+0xa7 vtable slot [ecx+0xc]) =
      "hide my children". fn 0x3cb00 (sole data-ref 0x889bc, framework
      dispatcher): incoming msg 6 -> forward msg 2 to child (0x3cb61..
      0x3cb6e), incoming msg 7 -> forward msg 1 (0x3cb4f..0x3cb5c) = a
      show/hide propagation pair: msg 6 hides, msg 7 shows, msg 2 = the
      hide message proper, msg 1 = the init/show message.
  (b) RESWIN's OWN arms agree: msg 1 -> 0x47679 loads the four window libs
      (0x1fc34 x4: 0x6fd7c/0x6fd80/0x6fd60[race]/0x6fd82) + zeroes the
      latch word [0x764c4] = INIT; msg 7 -> 0x47797 CREATES the child
      controls (call 0x5669c RESWIN class 0x7a35c, msg id 8) + hover re-hit
      0x47478 + conditional paint = SHOW; msg 2 -> 0x47721 clears the B
      bytes + invalidate + ret = HIDE; msg 8 -> 0x47b33 = paint (tSYSSCR-6
      empirical: msg 8 IS the view-entry paint).
  (c) OBSERVATIONAL: work/screens/t252/research_open_game.png shows ONE k3
      cluster WHILE THE WINDOW IS OPEN. Clear-on-open would make the badge
      invisible in every frame; clear-on-HIDE makes it visible from
      acquisition until the player leaves = the only semantics consistent
      with the capture AND with the 0x47679-init/0x47797-show arm split.
=> VENDOR LAW: the NEW badge is cleared for the local race when the research
   window is HIDDEN (player leaves the screen), NOT on entry. Port event =
   the research->away TRANSITION (edge, not level: a level-triggered
   "clear while not on screen" would wipe badges set by turn completion
   before the player ever sees them).

## F2 — FRAME CHAIN RE-VERIFIED (0x483fa..0x48470)
esi=1 default; esi=0 iff row==studied([esp+0x134]) AND NOT owned
(test dword[eax*4b+0x7478b] top byte, bit 1<<race); esi=3 iff SEEN byte
dword[0x7478c] top byte bit set (0x4843d/0x48452) — NOT gated on owned
(B subset A is a MEASURED data invariant, not a code gate); esi=2 hover
override LAST (word[ebp+0x9db]==row).

## F3 — WRITER PAIR RE-VERIFIED IN BYTES (capstone this session)
Completion 0x46c4d/0x46c5d: `or byte[edi+eax+0x4a],dl` + `or byte[...+0x4b],dl`
BOTH set. Free grant 0x46f55..0x46f64: reads ah=[+0x4a], dl=[+0x4b], ors al
into both, stores BOTH back. Steal 0x43f2b..0x43f3c: `mov bh,[edi+0x7478e]`
(=rec+0x4a only) `or bh,al` store — A-ONLY, B untouched (matches the census:
steal-gate holders are the ONLY B<A exceptions). Port writer mirror:
completion campaign.cpp:1792 + freeTechGrantFor :856 set SEEN too; the
StealResearch loop :2310 sets ownedTech ONLY (already correct shape); the
FreeResearch ability :2404 completes a queued row = vendor completion-tail
semantics (0x4414e sets progress:=cost, the 0x46aec tail then sets BOTH
bytes on the tick) -> sets SEEN.

## F4 — PORT SHAPE (edge-triggered clear, NOT level)
Vendor clear = msg 2 delivered to RESWIN = the window-HIDE message (F1b).
A level-triggered "clear while screen!=Research" is WRONG: completions land
while the MAP screen is up (turn advance), and level-clear would wipe the
badge before the player ever re-opens. Port law: clear techSeen[kPlayer] on
the research->away TRANSITION edge in the ui loop (prev==kScreenResearch &&
now!=). AI races NEVER clear (measured B==A exactly for r2/r3 — the window
is never opened for them). Model: Campaign seenTech_ vector<vector<bool>>
mirror of rec+0x4b; TechNode gains `seen`; resNodeFrame gains `seen` param
(frame 3 iff seen, ungated on owned, hover override last). NOTE: the SEEN test is NOT gated on owned — B is
measured a strict subset of A (tSYSSCR-11 census, 0 B-only bits), so the
gate is implicit in the data.

## F5 — PORT LANDED (S6 seam) + SUITE 741/0
Writers (campaign.cpp): researchPhase completion + freeTechGrantFor +
FreeResearch ability set seenTech WITH ownedTech (0x46c4d+0x46c5d /
0x46f55+0x46f64 / 0x4414e-tail pairs); StealResearch loop (:2310) stays
A-ONLY (0x43f3c). clearSeenTechFor(owner) = msg-2 clear-all arm. Zero-seed
at init (BOOT LAW 872/872). researchNodes propagates nd.seen;
resNodeFrame(row,studied,owned,seen,hover) frame chain verbatim (0x483fa..
0x48470: 1 default; 0 studied-AND-NOT-owned (0x4842c jumps PAST the 0-set
when owned — studied+owned+unseen = 1, three pins corrected mid-session to
this); 3 iff seen; 2 hover LAST). ui.cpp: edge-triggered clear on the
research->away transition (resWasOpen guard — level-triggered would wipe
badges acquired while away; F1b hide-semantics).
PINS: test_seenbadge_tsysscr12.cpp x4 (frame table incl the studied+owned
edge; completion sets BOTH + clear touches SEEN only + AI SEEN survives
local clear; grant sets BOTH + steal-loop A-only grep pin; wiring pins
statement-anchored: nd.seen propagation, ui frame arg, resWasOpen guard
within 200 chars of the clear call, seenTech write-site count == 3).
Existing frame pins UPDATED (test_hoverselect_tpf10 + test_researchgeom_
trsvc): owned steady-state 3->1. SUITE 741/0 (737 + 4 new).

## F6 — WITNESS + MUTATION (LANDED)
Instrument (witness-only, --dbg-fleet-home precedent): --dbg-seen-tech N
marks row N KNOWN+SEEN at boot via the completion-pair law
(Campaign::dbgSetSeenTech), and the research paint loop logs
"ui research badges <rows...>" + "ui research badgepos <row> <x> <y>"
change-only. WITNESS scripts/tSYSSCR12_witness.sh VERDICT PASS
(scripts/tSYSSCR12_badge_census.py): open research with badge row 0 ->
"log badges 0" + badgepos 64,240; box (34,210)-(94,270) warm-family
(k3 171,104,99 law) 487 px; Escape (msg-2 EDGE) + re-open -> "ui research
badges" EMPTY line, warm collapses 487->28 (the 28 residual px are STATIC
disk art, warm in BOTH shots — measured), warm->blue transition 349 px,
blue 468->1020 = the k1 dim ring replaces the k3 badge ring. The NEW badge
is LIVE and the hide-edge clear is LIVE.
MUTATION scripts/tSYSSCR12_mutate.sh 5/5 CAUGHT, restore md5-verified:
M1 frame chain owned->3 (the PRE-fix law) 9 fails; M2 ui frame arg
owned-as-seen 2 fails; M3 edge-guard dropped (level clear) 2 fails; M4
completion SEEN writer dropped 4 fails; M5 clear-all body inverted 1 fail.
TRAP REPEAT (tSYSSCR7c law, re-hit): M5's clearSeenTechFor body lives in
campaign.h (inline), not campaign.cpp — the first mutate run asserted on a
missing target and reported the UNMUTATED build (NOT-CATCHED false
negative); fixed the script to patch the .h + restore md5 covers it, and
the corrected M5 was run manually: CAUGHT (1 fail), restore OK, suite
741/0 after restore.

## F7 — REGRESSIONS + HONEST NEGATIVES
tPF10_witness.sh (the frame-law witness nearest this change) PASS post-
change (hover 827 px / blue 545->789 / off-idle 0 / re-entry 11).
t408_research_witness.sh FAILS ("no study line") — REPRODUCED IDENTICALLY
AT HEAD with the tSYSSCR-12 tree stashed (baseline re-run, the t405
precedent method): PRE-EXISTING rot (likely the tRESEARCH-EVENT fixture
law — clicks must now hit a legal Available disk; the t408 column-scan
clicks no longer land legal), NOT caused by this change; gate.sh is green
and does not include t408. NOT fixed this iteration (out of scope; named
for the next session that touches research witnesses).
