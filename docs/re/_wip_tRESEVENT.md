# tRESEARCH-EVENT — D38 item 5: research completion must NOT auto-pick; find the vendor NOTICE

User law (D38 verbatim): "there was no event popup when a research item was
complete, it instead auto-selected another technology to research".
Port defect: researchPhase campaign.cpp:1702-1709 auto-assigns cheapest avail
tech to kPlayer whenever queue empty.

## F1 — THE COMPLETION SITE IS FULLY STATIC-IN-HAND (no new capture needed)
FUN_00046aec (per-turn research apply; turn call site 0x25028 mov eax,0x74744;
full raw stepper banked work/tRSV2w_46aec.asm). Completion tail re-read
0x46c36..0x46c9b this iteration (t442_disasm on ascend_restored.bin):
  0x46c36/0x46c53  owned mask +0x4a/+0x4b |= 1<<race (race byte [rec+0x57]-style
                   index cl, imul 0x4b stride)
  0x46c67          mov word [esi+0x1d4e], 0xffff   -> target word IDLE
  0x46c75          mov word [esi+0x1d5c], 0        -> progress := 0
  0x46c70/7e       cmp byte[0x7458e], race  jne next-row   (PLAYER row only)
  0x46c86          mov eax,0x7a35c; ecx=0; edx=0; call 0x55a60
                   -> EVENT QUEUE POST topic 0 (EVENTWIN ring, _wip_tEVENTS S2.0)
  0x46c94/96       mov eax,edi; call 0x46cac       (post-completion hook)
=> THE VENDOR DOES NOT PICK A NEXT TECH AT COMPLETION. 0x46aec contains no pick;
   the only writer of a real value into the player's target word
   DAT_0x76492[race] image-wide (t91 census + re-verified 0x3eb1d sole caller):
   - 0x40164 inside FUN_00040018 (the AI picker)
   - 0x47e34   research-window UI tail (THE HUMAN PICKER)
   - clears to 0xffff: 0x22db7 init, 0x46c67 completion, 0x43f5b, 0x47880/0x47985

## F2 — THE PLAYER-ROW PICK GATE (0x3eae5..0x3eb1d, fn 0x3ea54 turn loop)
  0x3eae5 mov dl,[0x7458e]; cmp dl,[race]; jne 0x3eb01      (player row?)
  0x3eaef cmp dword[0x10ba4],0 ; jne 0x3eb01                (human controls ON)
  0x3eaf8 cmp dword[0x764ae],-1 ; jne 0x3eb22               (SKIP PICK)
  0x3eb01 target=word[0x76492+2*race]; cmp 0xffff; jne skip
  0x3eb1d call 0x40018                                      (picker runs)
=> HUMAN + 0x764ae==-1 => AI picker NEVER runs for the player row: the queue
   stays 0xffff (IDLE) until the player clicks in the research window
   (0x47e34). The port's kPlayer auto-pick has NO vendor counterpart —
   CONFIRMED, not just inferred from 0x1542 aiPick.
   0x764ae is a TOGGLE: 0x479a5 `ebp=[0x764ae]; not ebp; [0x764ae]=ebp` +
   SOUNDCHANNEL 0x7deda via 0x5a294 (a UI button; string 0x81 via getter
   0x21a20 at 0x48e41 when [0x764ae]==0 at 0x48e32). Identity of the toggle
   IN PROGRESS (F5).

## F3 — THE NOTICE IS event00 (help.txt verbatim, extracted/ascend00/help.txt
lines 2513-2528, md5 e1e433b5df8d1a80f83b6b6174f21e19 per _wip_tEVENTS S1):
  "%s Science Report: Our researchers have discovered %s."
  pos 10 120; shape 0 0 100 50;
  buttons: "Go^to^Research" msg 1, "OK" msg 0.
Params at the post: ebx = race record (edi), ecx = 0. Renderer = FUN_00055ae8
(EVENTWIN pump, sole caller 0x54b74 inside map-view pump 0x54650 — gate
[core+0x4226]>>16==1 == galaxy-map view, ships.md S35): code 0 -> edi=0x14
msg-type (0x55d67/0x55d69 arm), and 0x55b80 `cmp dword[0x10ba4],0 / je` ->
call 0x5526c(eax=core, ebx=0, edx=rec) resolves something -> if result 0,
jmp 0x55d6f = SKIP display (advance read cursor only). [F4 resolves 0x5526c.]
Sibling events for shape reference: event22 (ruins) same "Science Report"
family 0x46f8e; event01 construction-complete _wip_tEVENTS S2.2.

## F4 — THE AUTO-RESEARCH TOGGLE DAT_0x764ae: DEFAULT = SELF-MANAGED (MEASURED)
THE PICK GATE HAS A THIRD LEG the t91 note only half-recorded
(0x3eaef..0x3eb22, fn 0x3ea54 turn loop, re-read verbatim this iteration):
  human-controlled ([0x10ba4]==0; set to -1 only at 0x2132b from a config
  probe 0x77ece(0x951,0x94f)) AND [0x764ae] != -1  ->  jne 0x3eb22 = SKIP
  the picker EVEN WHEN the target word is 0xffff. The picker 0x40018 runs
  for the player row ONLY with [0x764ae] == -1 (auto mode ON).
MEASURED LIVE (bank-t1086-preplay/50.sav, pointer law B+0x82BB0+X anchored
on the \x1e\x00Factory item-table anchor; cadence-word control read
reproduces the t100 table EXACTLY in the same read): DAT_0x764ae == 0
(= SELF-MANAGED, auto OFF) and DAT_0x76492[race0=player] == 0x3b (row 59,
a real player-chosen target). => VENDOR DEFAULT: no auto-pick for the human.
TOGGLE: reswin handler 0x479a5 `ebp=[0x764ae]; not ebp; [0x764ae]=ebp` +
SOUNDCHANNEL 0x7deda (call 0x5a294, eax 0x14) + reswin refresh 0x47478;
label site 0x48e32 reads it: == 0 -> static slot 0x81 "(Self Managed)",
else slot 0x252e (non-static-table id, identity not needed for the law).
So the port's auto-pick is NOT invented — it is the vendor's AUTO mode —
but it is OPT-IN behind the research-screen button, never the default.
STATIC-INIT CHECK: the image word at 0x764ae is code (0x9700a3), NOT a
static initialiser — the zero in the save is either the init or the
button's default; the save measurement is the authority.
Init loop 0x22db1..0x22dd7: SEVEN races (cmp eax,7): target word := 0xffff
(0x76492+2r) + progress := 0 (0x764a0+2r) — target array is 7 entries,
0x764a0 progress starts at +14 (a race-7 read would alias progress[0];
scenario uses 7 races, race0 = player).

## F5 — CONSUMER/RENDER DETAIL (secondary, does not gate the port change)
Event topic 0 pops at FUN_00055ae8 -> msg-type 0x14 arm (0x55bae sets edi=0x14
for code 0), and 0x55b80 `cmp dword[0x10ba4],0 / je` -> call 0x5526c(core,
ebx 0, edx=rec) before display (0x5526c = the EVENTWIN prep: clears
[core+0x24d9c], sound 0x2d0c path when 0x10ba4==0). tEVENTS-1 already shipped
the port's NOTICE MODAL on this shape (ui.cpp ~249/760/4062).

## F6 — PORT PLAN (all cited above)
1. researchPhase: DELETE the kPlayer cheapest-pick branch (campaign.cpp
   ~1702-1716). Player row idles at queuedTech = -1 exactly like the vendor
   target word 0xffff; the AI branch is UNTOUCHED (t93 law, 0x40018).
2. Accrual gate: vendor 0x46bcb `cmp ax,0xffff / jge 0x46b90` — NO progress
   accrues while the target is idle (the RES bucket is consumed regardless,
   0x46b0d rebuild; the port already zeroes res[o]).
3. Completion notice: event00 VERBATIM "%s Science Report: Our researchers
   have discovered %s." (race name, tech name) pushed for the PLAYER row
   only (0x46c70 gate). Buttons Go^to^Research/OK per help.txt; the port
   modal's two buttons map OK + (Go-to-Research if the modal supports a
   second action, else OK-only is the tEVENTS-1 modal shape).
4. AUTO MODE (optional, cited): autoResearch_ flag default FALSE = 0x764ae==0;
   when true the player row takes the SAME 0x40018 picker (gate 0x3eaf8
   fall-through). UI button = named seam unless cheap.
5. Free-tech grant path (0x46e84, event22 ruins + rock-bit build completion)
   already ported at campaign.cpp:859 — UNTOUCHED; it never writes the target
   word (t91/t203), so it does not conflict with the idle law.

## F7 — SHIPPED (2026-12-01): port change + pins, 696/0
campaign.cpp researchPhase (was 1702-1716 auto-pick):
 - PICK GATE: `mayPick = (o != kPlayer) || autoResearch_` (0x3eae5..0x3eb1d
   three-leg gate; autoResearch_ = DAT_0x764ae analog, default false = the
   MEASURED 0 = SELF-MANAGED). Human + not-auto => queuedTech[kPlayer] := -1
   AND techProgress := 0 AND res[o] := 0 (0x46b90 progress-clear + the bucket
   rebuild consumed with no accrual target; 0x46bcb `cmp ax,0xffff/jge 0x46b90`).
 - avail.empty() leg now also IDLES queue+progress for AI rows too? NO —
   kept vendor: vendor 0x40093 count==0 returns WITHOUT writing the target
   word (0x46c67 is the completion clear only); the port keeps the prior
   target on empty-avail (unchanged behaviour for AI; player never picks).
 - COMPLETION: after owned-mask set, `if (o == kPlayer)` push
   CampaignEvent{turn, "player Science Report: Our researchers have
   discovered <tech>.", star=-1, topic=0} (0x46c70 player gate + 0x46c86
   post topic 0, ecx=0 = no planet record; text VERBATIM help.txt 2513-2528
   with race word "player" per the event25 port precedent). Then
   queuedTech := -1 (0x46c67) + progress := 0 (0x46c75) — NO re-pick.
 - CampaignEvent gained `int topic = -1` (campaign.h:159): vendor ring topic
   id; -1 = port-internal log line, no modal.
ui.cpp:
 - notice drain (0x785): admits `star >= 0 || topic >= 0` (vendor ring posts
   topic-0 with ecx=0 — no planet record — so the star-only drain dropped it).
 - modal first button label follows the help.txt event block: topic 0 ->
   "Go to Research" (Go^to^Research msg 1), else "Go to Planet"; click on it
   for topic 0 opens the research screen (kScreenResearch push) — msg-type
   0x14 arm 0x55bae analogue.
 - contAdvanceHalts (ui.cpp:126): `ev.star >= 0 || ev.topic >= 0` — a topic-0
   notice HALTS continuous advance (tHALT-1 pump law: ANY ring entry stops
   the pump; research completion is a ring entry).
tests/human_clicks.h: HumanClicks gains the RESEARCH DISK CLICK (vendor law:
 nobody picks for the human — a fixture needing a research ECONOMY must play
 the click). Policy: while queue idle, pick lowest unowned prereq-satisfied
 main row (setStudy law). setResearchClicks(false) opts out for idle-law pins.
tests/test_resevent_tresevent.cpp (4 pins, all green):
 1 idle law: 60 turns no clicks -> queue -1, progress 0, 0 techs, AI rows DO
   queue (untouched 0x40018 branch).
 2 click->completion: setQueuedTechFor arms (0x47e34 analog), completion
   posts EXACTLY ONE topic-0 notice verbatim-text + tech name, queue back to
   -1, AI completions post topic -1 only (0x46c70 gate).
 3 auto toggle: setAutoResearch(true) (0x764ae==-1 analog) -> player row
   self-arms via the same picker (0x3eaf8 fall-through).
 4 wiring statements: no cheapest-pick loop remains in researchPhase; idle
   legs zero progress+bucket; ui drain admits topic>=0; "Go to Research"
   label; contAdvanceHalts topic leg.
SUITE: 696 tests, 0 failed (692 prior + 4). Prior 692 stayed green WITHOUT
fixture edits except human_clicks.h research click (the 3 fixtures that broke
before that fix needed research economy — the click IS the vendor-correct way
to get it; fixture law noted in human_clicks.h).
UNRESOLVED (kept open, honest):
 - race word: help.txt event00 "%s" is the RACE name; the core has no species
   roster in campaign.cpp — "player" used per event25 precedent (named seam).
   UI could substitute the species name later; NOT measured.
 - AUTO-mode UI button (0x479a5 toggle + "(Self Managed)" static slot 0x81):
   engine flag shipped (setAutoResearch), UI button NOT built (deferred seam).
 - witness tRSV2w_witness.sh NOT re-run this iteration (not a gate member);
   it clicks the disk itself so its queue still arms; first completion at
   ~t77 seed 5 will now RAISE the modal mid-run — autoplay pump unaffected
   (modal gates input only), remaining witness clicks are before t77.
