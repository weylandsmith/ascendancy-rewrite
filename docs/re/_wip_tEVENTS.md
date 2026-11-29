# tEVENTS-1 — CONSTRUCTION-COMPLETE + FREE-POP EVENTS (D36 item 3)

User law verbatim: "the game should fire an event when the factory is
complete, and another event when there is free population".

## S1 — STRING SEARCH: BOTH EVENTS EXIST IN THE VENDOR CORPUS (2026-11-28)

Source: extracted/ascend00/help.txt (md5 e1e433b5df8d1a80f83b6b6174f21e19,
byte-identical to work/r1/game/help.txt — the capture copy).

VERBATIM blocks (CP437, CRLF):

- event01 @2553, text 2556-2557:
    "Construction of %s is complete on %s."
    "@@%s has %d free population for additional projects."
  pos 10 120; shapes "0 0 80 50" + "0 0 240 60";
  buttons: Go^to^Planet msg 1, OK msg 0.
  => THE completion event. Note the @@ second para: the vendor folds the
  free-pop notice INTO the completion popup when both fire together.

- event15 @2814, text 2817:
    "Colony %s has free population."
  pos 10 120; shapes "0 0 100 50" + "0 0 150 45";
  buttons: Go^to^Planet msg 1, OK msg 0.
  => THE free-pop event. (No EP_ comment above event15's header — the
  comment-above-names-following convention gives event14's block as absent;
  event13 @2798 ends the commented run, event15 header @2814 has only the
  bare "//------------" at 2812. Semantics are self-evident from text.)

- Related completion variants (same @@ free-pop second para):
    event17 @2854 text 2857-2858: 'Construction of ship "%s" is complete on %s.'
    event18 @2875 text 2878-2879: 'Refit of ship "%s" is complete on %s.'
  => the @@-para pattern shows free-pop piggybacks on ANY planet completion.

- Live witness precedent: docs/re/ships.md:1337 (t245 serialize) vision-
  verified EVENTWIN popup "Construction of Industrial Megacity complete on
  Cornucob I" bbox [83,118,417,362] — EVENTWIN 60,100-395,355 with
  EVENTBUTTON0/1 both SENDMESSAGE 50 per windows.txt. (t293:136 quotes the
  variant "Construction of Industrial Megafacility is complete on Cornucob
  I" — same event01 template, %s = facility name.) NOTE the t245 quote reads
  "complete on" while help.txt template reads "is complete on" — vision
  transcription of a wrapped line; the TEMPLATE is the authority.

So: NOT absent. No user ruling needed on existence. Remaining question is
WHICH transitions fire event01/event15 and with what latch/dedup, per the
tFIRSTCONTACT latch precedent (diplomacy.md §22, _wip_tFIRSTCONTACT.md).

## S2 — FIRE SITES MEASURED (Ghidra + byte scan, 2026-11-28)

### S2.0 The fire primitive: FUN_00055a60 (0x55a60)
Decompiled verbatim: regparm3 (eax, edx, ecx). NOOP returns 0 if
DAT_00010ba4 == -1 (queue disabled gate). Else:
  count = u16 at (0x4758 + eax) >> 0x10  (i.e. u16 at eax+0x475a);
  if (count == 0x20) return 0;                       // ring cap 32, DROP
  u16  [eax+0x475e + count*10] = edx;                // TOPIC ID (edx)
  u32  [eax+0x4760 + count*10] = ebx;                // param1 (ebx, implicit)
  u32  [eax+0x4764 + count*10] = ecx;                // param2
  count++; return -1;
=> VENDOR EVENT QUEUE = per-context ring of <=32 entries
   (u16 topic, u32 p1=ebx, u32 p2=ecx) at context+0x475a/0x475e stride 10.
   Every call site passes EAX = 0x7a35c (the campaign context) — the queue
   is GLOBAL to the game, not per-race. Renderer: FUN_00055ae8 EVENTWIN pump
   (aicode.md:1108, sole caller 0x54b74); topic string built with the
   format "event%02d" (literal at file 0x83c9c, ..\eventwnd.cpp debug
   strings 0x83c8c..0x83f9b — the help-topic fetch is dynamic, which is why
   Ghidra xrefs to the literal are zero: the bin has NO event text, text
   lives ONLY in help.txt — consistent with S1).

### S2.1 ALL 19 call sites of 0x55a60 (E8 rel32 sweep of ascend_restored.bin)
edx=topic id; context per caller identity:
  0x390f7 id 0x19(25) — FUN_00038f68 COMPLETION branch, item kind==0x02
        (Laboratory) && FUN_00046de0()==0 => event25 lab tutorial popup.
  0x39136 id 0x01     — FUN_00038f68 COMPLETION branch => event01. SEE S2.2.
  0x393a4 id 0x0f(15) — FUN_00038f68 GROWTH branch => event15. SEE S2.3.
  0x3a492 id 0xd(13)  — colony invaded (EP_COLONYINVADED shape).
  0x3e763 id 0xb(11)  — scrap newest ship; 0x3e815 id 0x18(24) ability pts;
  0x3e9ee id 0x17(23) lane encounter; 0x41c17 id 0x10(16) orbit arrive;
  0x44823 id 0x02     — "The %s would like to speak with you.";
  0x4612a id 0x14(20)/0x03 — FUN_00045e48 arrival notice family (tFIRSTCONTACT
        banked: codes 3/0x14 by star-vision; the decompile shows iVar4 =
        4/5/6/7/0x14/3 selection at 0x45f0f.. tail — event04 EP_FINDRACE
        included);
  0x46233 id 9 — FUN_00046144 hostile-ship-enters (tFIRSTCONTACT S4);
  0x46c8f id 0; 0x46cda id 0x15(21) science-first-ship; 0x46f8e id 0x16(22)
        ruins discovery; 0x499e0 id 0x10; 0x49cce id 0x12(18) refit complete;
  0x4b8d3 id 0xc(12) ship lost; 0x55ef7/0x55fb6 id 0x13(19) remaining-moves
        confirm (queue machinery itself, context 0x12e10).
COVERAGE VERDICT: event01 AND event15 are BOTH REAL and BOTH fire from
FUN_00038f68 — the per-planet build/growth tick (aicode.md P4 loop 0x2503c
over the 123B planet pool; callers 0x24f24, 0x3aa0a).

### S2.2 event01 FIRE GATE (disasm 0x39110..0x39136 verbatim)
Completion branch = `acc(+0x14) >= cost(FUN_000394d8)` else-side of
0x390a8 FUN_000394d8 compare. Gates IN ORDER:
  (1) DAT_0007458e (player race idx) == byte[rec+0x57] (planet owner)
      — PLAYER-owned planets ONLY (AI completions queue nothing).
  (2) DAT_0007e582 >> 0x16 != 0x11 (mode-not-0x11 guard, same as event15).
  (3) byte[rec+0x15] (completing item KIND) != 0x17 — skip kind 23.
  (4) dword[rec+0x5a] == 0.
  Params: ebx = rec (ESI), ecx = AL = byte[rec+0x15] (the item kind byte);
  edi := -1 after. => renderer fills "%s" item name from kind/id on rec,
  second "%s" planet name from rec.
  NOTE kind 0x02 (Laboratory) routes to event25 instead (0x390f7 leg,
  gated by FUN_00046de0()==0 — "no lab yet" predicate), so lab completion
  shows the TUTORIAL event25, not event01.

### S2.3 event15 FIRE GATE (decompile 0x3936a..0x393b4 region)
GROWTH branch of the same tick: if pop(+0x42 u16) < cap(+0x4a u16):
  growthAcc(+0x4e) += delta(+0x12 short); if (owner != player && delta < 4)
  growthAcc += 1 (AI grows FASTER by 1/tick for small deltas — banked here,
  tGROW-1 relevant);
  if (growthAcc >= DAT_000066e4) {          // MEASURED 0x66e4 u32 = 0x0700
                                           // = 1792 (read_memory 00 07 10 da)
    fire event15 IFF ALL: player-owned && mode guard && +0x42 == +0x13(u16)
      && no race-event fired this tick (iVar13==0 from the 0x39136 leg)
      && dword[rec+0x5a]==0
      && (completing item absent (-1) || kind-flags & 0x20);
    then +0x42++ (the pop step), extra +1 if FUN_0003958c finds a
    special-item flag bit0 in the item list, clamp to cap(+0x4a).
  }
=> LAW: free-pop notice fires ON THE POP STEP (when growthAcc crosses 1792),
   NOT every turn pop>used; the "+0x42 == +0x13" leg keys it to the
   threshold field (which exactly: +0x13 UNRESOLVED at byte level — the
   u16 straddles the delta byte; effective reading: notice when the NEXT pop
   crosses the stored threshold). Dedup = the step itself is once per
   1792-accumulator, and the queue ring caps at 32.
## S2-old placeholder

Event-id numbers to hunt: event01 = id 1, event15 = id 15 (0x0f).
tFIRSTCONTACT banked the fire/latch machinery shape: notice/event fire +
latch-set in tail 0x46098..0x46136 (event codes 8/9 region), bit0 gate
0x46213, latch AFTER fire at 0x4623e. Need: the queue-site callers for
id 1 and id 0xf, esp. whether id 1 fires from the build-completion site
and id 0xf from the pop-growth/queue-drain site, and the dedup rule.

## S3 — CORRECTIONS + FULL GATES (supersedes S2.2/S2.3 detail)

FLAG-COLUMN CORRECTION: planitem.txt FLAG is a BIT-POSITION LIST terminated
by 255, not a mask (packFlags, economy.cpp:101, gizmos.md S1). Mask 0x20
rows are EXACTLY items 31 Alien Hospitality / 32 Interstellar Trucking /
33 Endless Party / 34 Scientist Takeover (all UPOP 0, COST 1).

event01 FIRE (disasm verbatim 0x390a3..0x39136): completion tick of
FUN_00038f68 (cost word vs acc; JA 0x392a2 = NOT complete). Complete-side
gates in order: (1) owner byte[+0x57] == player [0x7458e]; (2) mode
[0x7e582]>>16 != 0x11; (3) pending item byte[+0x54] != 0x17 (SHIP — ship
completion is event17's job, fired elsewhere); (4) dword[+0x5a]==0 (the
selector-suppression word, 0 on every human planet per S-T341). BEFORE the
event01 leg, a LAB TUTORIAL leg: item==2 && u16[0x76492+2*player]==0xffff
&& FUN_00046de0(player)==0 (sum of word[+0x46] over the race's planets is
zero — [inferred] "no lab anywhere yet") fires event25 (0x390f7, EBX=0) and
FALLS THROUGH — lab completion queues event25 AND event01.

event15 FIRE (disasm verbatim 0x392f4..0x393a4): growth branch, after
counter(+0x4e) += storedPros(+0x48) (+1 AI bonus when pros<4) crosses
DAT_000066e4 (=50, pointer-law-verified S6c line 128 — the Ghidra raw word
0x0700 read this session is STALE IMAGE DATA, do not trust .data reads for
runtime scalars). Gates in order: (1) owner==player; (2) mode != 0x11;
(3) pop(+0x42) == used(+0x4c) BEFORE the increment — the step is about to
create the FIRST free pop (edge detection, not a level test); (4) queue
empty (+0x54==0xff) OR pending item's FLAGS word (0x73e46 row word, +6) has
bit 0x20 — the four UPOP-0 party items do not suppress the notice, a real
queued project DOES; (5) the event01 leg's set-at-0x39131/test-at-0x39365
register latch is 0 — AT MOST ONE of {event01, event15} per planet per
tick, completion wins. Fire at 0x393a4 (EDX=0xf, EBX=rec), THEN pop++
(0x393b2/0x393b5) then Cloning-Plant extra step (0x3958c item-15 slot).

Renderer FUN_00055ae8 (0x55ae8, banked aicode.md:1108): pops ONE queue
entry per pump; gates on u16[current-state]==1 (galaxy map, t337 law) and
DAT_00010ba4; topic 1 and topic 15 both route message-type 0x11 with
DAT_00043508 := the planet record (the Go^to^Planet target). Text comes
from help.txt "event%02d" (format literal 0x83c9c) — the bin carries NO
event strings (byte-sweep: zero hits for "is complete on"/"free population").
Queue read index +0x475c wraps to 0 with count +0x475a when drained.

## S4 — REWRITE INTEGRATION PLAN (executing)
Model: incomeAndGrow wrap sets per-planet edge flag (player + pop==used at
wrap time); buildPhase completion pushes event01 verbatim ("Construction of
%s is complete on %s.", item name, star name; second @@ para only when
freePop>0 — t245 witness showed line one only, residue named), pushes
event25 on the player's FIRST Laboratory [inferred mapping], and pushes
event15 verbatim ("Colony %s has free population.") when the edge flag is
set, completion did NOT fire this tick, and (no pending OR pending flags &
0x20). Order note: the rewrite runs incomeAndGrow BEFORE buildPhase (vendor
does both inside one fn, completion first) — the latch reproduces the
vendor's completion-wins precedence regardless.
UI: notices queue in ui.cpp after advanceOnce; draw as an EVENTWIN-style
popup (rect windows.txt EVENTWIN 60,100-395,355; t245 vision bbox
[83,118,417,362]) with Go^to^Planet + OK buttons, Escape closes
(selfplay close_eventwin law), ONE notice per pump per vendor.
Pins: scripted factory -> event01 line EXACTLY once on completion turn;
pop step to first-free -> event15 line once; AI-owned completion fires
NEITHER; pending real project suppresses event15; party-item pending does
NOT suppress; same-tick completion+edge -> event01 only.


- completion site: rewrite/src campaign.cpp buildPhase acc>=cost tail
  (~1147-1212, same block clearing pendingItem).
- pop-step site: growth-counter wrap (~1071-1082, tGROW-1 cadence interacts;
  _wip_tBUILDLOCK.md first).
- event renderer: EVENTWIN equivalent in rewrite (check what exists — the
  D36 report says our stale-indicator was truthful but the user never sees
  a completion notice today: confirm the rewrite currently has NO event
  queue at all before wiring).

## S5 — E3 FAILURE ROOT-CAUSED (2026-11-29 iteration)

E3 (party item does not suppress event15) FAILED because the staging is
impossible-in-law, not because the code is wrong: Endless Party COST==1
(planitem.txt row @156: "0 0 0 0 0 1 41 1 5 255") and storedIndFor is
ALWAYS >= 1 (colonyChannel t19 grant at acc==0, campaign.cpp:79), so a
pending party item ALWAYS completes on the tick it is queued -> the
completion leg fires event01 and the latch (0x39131/0x39365) swallows
event15. The vendor has the same arithmetic: a party item can NEVER be
observed pending-incomplete at the event15 gate unless IND==0 for the
planet. The 0x39375 FLAGS-0x20 leg is therefore a nearly-dead leg that
matters ONLY when the wrap tick and the completion tick differ (party
queued tick N completes tick N; wrap tick N+1 with an EMPTY queue fires
event15 normally; a real project queued by the selector at N+1 suppresses).
E3 RE-STAGED: counter 48, party pending; advance#1 = completion (event01,
event15 suppressed by latch); advance#2 = wrap; assert the event15 outcome
matches the queue state at the wrap (dump stream first, then pin).

Probe /tmp/tEVENTS_probe (scripts/tEVENTS_probe.cpp, seed 7, staged pop=used,
counter 49, pending 33) — REAL OUTPUT 2026-11-29:
  t1 EVENT star=21: Construction of Endless Party is complete on Zoroaster I.
  t1 pop 2 used 1 counter 0 cap 7 pending -1 items 2
  t2 pop 2 used 1 counter 1 cap 7 pending 0 items 2   (selector requeued Factory)
=> the wrap DID step pop 1->2 and the edge WAS set, but the party's same-tick
completion (COST 1, IND>=1 always) fired event01 and the latch swallowed
event15 — the VENDOR ARITHMETIC IS IDENTICAL (same cost/IND, same
completion-first order, same latch), so the pending-FLAGS-0x20 leg at
0x39375 is UNREACHABLE for party items in BOTH engines (a COST-1 item can
never be observed pending-incomplete). Leg kept verbatim for fidelity; E3
RE-PINNED to the observable law: counter 48 staging -> t1 completion (event01,
NO free-pop line), t2 wrap with an EMPTY queue -> event15 fires once.

## S6 — SUITE STATE + PIN SET (2026-11-29 iteration)

Suite 666/0 with the tEVENTS pins (rewrite/tests/test_events_tEVENTS.cpp,
CMake target line 128): E1 edge-wrap fires event15 once verbatim + star
operand; E2 real-queue suppresses; E3 (RE-PINNED per S5 probe) party
completion wins the latch, event01 verbatim, pop step intact, item stands;
E4 completion fires event01 once + latch swallows same-tick edge + pending
reset; E5 AI planet fires neither; E6 (NEW) EDGE-not-LEVEL law: planet with
free pop ALREADY at the wrap fires NOTHING (catches a pop>=used mutant);
E7 (NEW) every notice carries its star (Go^to^Planet operand, ring +0x4760).
UI: noticeQueue modal in runCampaignUi (EVENTWIN rect 60,100-395,355
windows.txt verbatim; buttons EVENTBUTTON0 70,320-180,345 Go^to^Planet /
EVENTBUTTON1 275,320-385,345 OK; Escape closes per close_eventwin law;
MODAL while up). event25 lab line: template "%s Scientist Report..." — the
%s fill has NO witness; port uses literal "player" (named residue, NOT
invented). MUTATION SWEEP next.

## S7 — MUTATION TABLE + VACUITY ANALYSIS (2026-11-29)

Vacuity (skill rule 10/6): the pending-FLAGS-0x20 suppression leg is
UNREACHABLE code (S5: COST-1 items always complete same tick; a COST>1 item
that is pending at the wrap takes the generic suppress). Mutating it is an
equivalent mutant BY PROOF — skipped, named here, NOT counted as coverage.
Sweep (campaign.cpp, all anchors count==1 pre-checked):
 M1 edge == -> >=          (level test; E6 must catch)
 M2 edge == -> !=          (inverts; E1 must catch)
 M3 growth-gate owner: "if (ps.freePopEdge) {\n            ps.freePopEdge = 0;\n            if (o == kPlayer) {" -> drop owner test (E5)
 M4 completion-gate: line 1231 "if (o == kPlayer) {" (context-anchored) -> always (E5 completion leg)
 M5 latch removal: "ps.freePopEdge = 0;  // 0x39131 latch" -> noop (E4 second-notice check)
 M6 star operand: completion push "static_cast<int>(s)});" (latch-anchored window) -> -1 (E7)
 M7 text: " is complete on " -> " complete on " (E3/E4 verbatim)
Pre-flight: green 666/0 at 2b3839c (rule 8a2 satisfied — committed). Verdict:
suite summary line "N tests, X skipped, Y failed", Y>0 = CAUGHT (rule 1b).

## S8 — STRUCTURE REWRITE FOR MUTATION MEANING (2026-11-29)

Trace found the completion-wins law DOUBLE-ENFORCED (latch clear 1257 AND
pending-leg pendingItem>=0 AND the pending-path continue) and the owner gate
DOUBLE-ENFORCED (edge setter 1080 AND both legs) — each single deletion an
EQUIVALENT mutant, so a sweep would score MISSED against correct code.
REWRITTEN to the vendor's one-call shape: didComplete latch bool set ONLY in
the player completion block (0x39131 analog); edge setter owner-free; ONE
event15 site for both paths (before the selector continue):
  if (freePopEdge) { freePopEdge=0;
    if (o==kPlayer && !didComplete &&
        (pendingItem<0 || flags&0x20)) fire; }
Reachable-behaviour IDENTICAL (S5: party never pending-incomplete; Factory
pending-incomplete IS reachable and suppresses — E2). Catchers: M1 edge
==/>= E6; M2 ==/!= E1; M3 site-owner E8 (NEW: AI edge empty-queue); M4 latch
E4; M5 consume-delete E9 (NEW: fire once, flag one-shot); M6 star E7; M7
text E4/E3. The flags&0x20 EXEMPTION half stays unreachable-by-proof
(COST-1 completes same tick) — kept verbatim for fidelity, not swept.

## S8b — FINAL SHAPE (executed) + SWEEP TABLE v2

buildPhase per-planet loop: local `bool completionNotice` (set ONLY inside
the player completion block, 0x39131 analog) + ONE lambda fireEdgeNotice
(anchor: gate `if (!ps.freePopEdge) return; ps.freePopEdge = 0; suppress =
completionNotice || (pendingItem>=0 && !(flags&0x20)); fire iff
o==kPlayer && !suppress`) called from BOTH the pending path (before its
continue — original skip-selector law preserved verbatim) and the no-queue
path (before the selector). incomeAndGrow edge setter is OWNER-FREE (vendor
tests owner only at fire 0x39343). Pins E1-E9 (668/0, PRE-FLIGHT for the
sweep): E9 restaged — completion t1, queue EMPTIED before t2; a leaked flag
fires a spurious t2 notice (catcher for the consume mutant). Sweep:
M1 edge ==/>= (E6) | M2 edge ==/!= (E1) | M3 site-owner delete (E8) |
M4 latch noop (E4) | M5 consume noop (E9) | M6 completion star -1 (E7) |
M7 completion text drop "is " (E4) | M8 suppress-always-true (E1). Verdict =
suite summary Y>0; rc!=0 with no summary = CAUGHT(crash) (skill rule 13).

## S9 — MUTATION SWEEP RESULT: 8/8 CAUGHT (2026-11-29)

scripts/tEVENTS_mutate.sh, foreground with 600s cap, snapshot md5
8ce406ea1f04e6802fe37a65a7cd4899 pre-fought green (aa158e5):
M1 edge->level CAUGHT(1 E6) | M2 edge invert CAUGHT(3) | M3 owner-gate CAUGHT(2 E8/E5)
M4 latch noop CAUGHT(3 E4/E9) | M5 consume noop CAUGHT(1 E9) | M6 star->-1 CAUGHT(1 E7)
M7 text drift CAUGHT(3 E3/E4) | M8 suppress-always CAUGHT(2 E1)
AFTER-RESTORE 668/0, FINAL md5 == snapshot. Verdict from the suite summary
line (rule 1b), not anchored FAIL greps.

## S10 — GATE 4c-b CAUGHT A REAL HANG IN THE PORT (2026-11-29)

Full gate run: stage 4c-b (Xvfb :77, --ui --campaign 1 --seed 5, xsend
title-RESUME 318,335 then NEXT TURN 510,66) hung 16 min at 100% CPU, log
stopped at "ui click next-turn". ROOT CAUSE (gdb bt: runCampaignUi): the
notice DRAIN incremented the watermark ONLY for star>=0 lines — after the
first advance the campaign holds star-less lines (war/declaration events,
CampaignEvent.star default -1), so the while-loop spun forever. FIXED:
watermark advances for EVERY event; the star test only gates queueing
(ui.cpp drain block, comment names the trap). LESSON: a watermark loop must
increment unconditionally; the filter selects what to KEEP, not what to
COUNT. The mutation suite could never catch this (model-only pins); the
gate's live-UI stage did — never skip the gate to save wall time.

## S11 — LEDGER DISPOSITION (honest negative)

No OPEN-QUESTIONS row covers construction/free-pop notices (the D36 report
items are user-reported defects, not OQ rows — same shape as tLISTLABEL-1).
Ledger stays open=[016,019]. What this iteration did NOT measure, stated
plainly: (1) the @@ second-paragraph fill rule of event01 (needs a vendor
witness of a completion popup on a planet WITH free pop — the t245 capture
was a zero-free-pop planet); (2) event25's "%s" fill (race name? "Your"? —
no witness exists; the port uses the literal "player" and the row is NOT
closed on this point); (3) whether the vendor's EVENTWIN renders the two
help.txt shapes as distinct panels (rect/buttons are cited; fills are the
same uncited-lib ruling class as t417b). None of these block the user's two
asks, which are satisfied by the cited line-one strings.
