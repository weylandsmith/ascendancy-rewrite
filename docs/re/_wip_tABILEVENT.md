# tABILEVENT — D44 item 2: "There is no event popup the next day after the
# using the Chamachies special ability, notifying that the research is done."
# (scratchpad/t575-build-notes.txt "General" 2; authority docs/DECISIONS.md D44;
# ledger row OQ-ABILUI item 2, residue F11 of OQ-RESEARCH.)

SITTING CHECK FIRST: live-timeline.jsonl 4 MB tail-seek -> distinct turns
{1086} only, zero `USER:` lines == the ring banked max. NO new sitting; the
STATE.md assignment stood.

## W1 THE VENDOR'S FreeResearch BODY SETS PROGRESS ONLY — IT COMPLETES NOTHING
Raw disasm work/ascend_restored.bin 0x4414e..0x44189 (Ghidra
disassemble_bytes, this iteration):

  0x4414e  mov  bl, [ebp]                  ; BL = race index (EBP = row base)
  0x44151  add  ebx, ebx                   ; EBX = 2*race
  0x44155  mov  ax, [ebx+0x76492]          ; THE TARGET WORD DAT_0x76492[race]
  0x4415f  cmp  edx, 0xffff
  0x44165  jz   0x4400a                    ; no target -> exit (charge STILL resets)
  0x4416b  lea  eax,[edx*4]; add eax,edx   ; 5*t
  0x44176  shl  eax,4; sub eax,edx         ; 75*t  (restree stride 75)
  0x4417b  mov  ax, [eax+0x74782]          ; restree rec+62 == RUNTIME cost u16
  0x44182  mov  [ebx+0x764a0], ax          ; PROGRESS := cost  (DAT_0x764a0[race])
  0x44189  jmp  0x4400a                    ; exit -> charge reset

NOTHING ELSE. The body writes ONE word: progress := cost. It does NOT set the
owned byte, does NOT set the seen byte, does NOT clear the target word, and
posts NO event. So the tech is not "completed" by the ability at all — the
ability only fills the progress accumulator to the threshold, and the ordinary
per-turn research pass does the completion on its next run. That is exactly the
user's "the next day".

## W2 THE COMPLETION LEG IS THE ORDINARY RESEARCH TICK (FUN_00046aec)
FUN_00046aec, sole caller 0x2502f inside the turn-resolution fn FUN_00024f24
(get_function_callers: count 1). Completion tail re-read verbatim 0x46bf1..
0x46ca8 this iteration:

  0x46c06/0d/1b  progress += add            (add = round((bucket+1)^0.85), 0x46bdc)
  0x46c25/2c     cmp progress, word[rec+0x3e]   ; RUNTIME cost, same word 0x4417b read
  0x46c30        jc  next-row               ; below cost -> continue
  0x46c4d        or  [edi+eax*1+0x4a], dl   ; OWNED mask |= 1<<race
  0x46c5d        or  [edi+eax*1+0x4b], dl   ; SEEN  mask |= 1<<race
  0x46c67        mov word [esi+0x1d4e], 0xffff   ; TARGET := IDLE
  0x46c70        mov al, [0x7458e]          ; the PLAYER's race byte
  0x46c75        mov word [esi+0x1d5c], 0   ; PROGRESS := 0
  0x46c7e/80     cmp eax, edx / jnz next-row    ; *** PLAYER-ONLY GATE ***
  0x46c86        mov eax,0x7a35c; ecx=0; edx=0; call 0x55a60   ; EVENT POST topic 0
  0x46c94/96     mov eax,edi; call 0x46cac                      ; first-ship hook

topic 0 == help.txt event00 "%s Science Report: Our researchers have discovered
%s." with buttons Go^to^Research (msg 1) + OK (msg 0) — the family already
pinned by tRESEARCH-EVENT (docs/re/_wip_tRESEVENT.md F3) and wired in the port
at campaign.cpp:2484..2499 + ui/layout.h noticeGoto/noticeButtons topic 0 ->
kScreenResearch. 0x46cac (re-read this iteration, 0x46cac..0x46ced) is the
topic 0x15 FIRST-SHIP-READY one-shot (gate [esi+0x1d6e]==0, FUN_00046cf0
four-flag test, posts edx=0x15 then stores -1) — unchanged from tRES2-1.

=> THE NOTICE IS NOT AN ABILITY-SPECIFIC EVENT. There is exactly ONE poster of
   the research-completion notice and it lives on the research tick. An ability
   that completes a tech without passing through the tick posts nothing.

## W3 THE DEFECT (port side, confirmed by reading, not guessed)
rewrite/src/game/campaign.cpp:3147..3170 (case SpeciesAbility::FreeResearch)
completes INLINE: ownedTech=1, seenTech=1, its own "completed X" event line,
queuedTech=-1, techProgress=0 — i.e. it performs the 0x46c4d/0x46c5d/0x46c67/
0x46c75 writes at the FIRE SITE and therefore never reaches the researchPhase
completion leg that posts the topic-0 notice. Corroboration from the field:
D44 complains ONLY about the ability path, never about ordinary research
completions — ordinary completions already pop (D38 item 5 closed that leg),
so the bypass is exactly where D44 says it is.

## W4 THE FIX (vendor-exact, not an invented notice)
FreeResearch body becomes what 0x4414e is: `techProgress[owner] = cost` and
NOTHING ELSE (no owned, no seen, no target clear, no completion event). The
existing researchPhase completion leg then does 0x46c4d/4b/67/75 + the topic-0
event00 post + the first-ship hook on the NEXT tick, player-gated at 0x46c70.
The abres19 "Done. Your research will be complete in one day." panel the
confirm leg already swaps in (tABIL-USE W3) is the vendor's fire-time feedback,
so nothing needs to be said at the fire site.

## W5 THE ORDERING IS MEASURED, NOT ASSUMED (turn-loop FUN_00024f24)
get_function_callers(FUN_00046aec) == {0x2502f} — ONE caller, inside the turn
resolver FUN_00024f24, at 0x2502f (`mov eax,0x74744; call 0x46aec`). The
per-race leg that reaches the ability count-up/fire (0x3e6e0 -> 0x3ea54,
0x3eb3c `edx=1 call 0x43b50`) is called LATER IN THE SAME RESOLVER at
0x25083 (AI races loop) and 0x250a5 (the player's own race). So the vendor
order within one turn is: RESEARCH TICK, then ABILITY FIRE.

CONSEQUENCE FOR THE HUMAN PATH (the one D44 reports): the human clicks USE
during the turn pause, so the fire lands BEFORE the next resolver run. The
tick then sees progress == cost and completes + posts event00 -> the notice
arrives exactly one turn after the click, which is the user's "the next day".
The port matches this for free: ui.cpp calls fireAbilityFor between advance()
calls, so the deferred completion runs in the NEXT advance()'s researchPhase
and posts the topic-0 notice there. NO phase reorder was needed.

RESIDUE (named, not fixed — out of this row's blast radius): for AI rows the
port runs abilityPhase() BEFORE researchPhase() inside the same advance(), so
an AI FreeResearch completes one tick EARLIER than the vendor's tick-then-
ability order. Player-invisible: the notice is player-gated (0x46c7e cmp
byte[0x7458e]) so AI completions post nothing either way. Reordering
abilityPhase/researchPhase would move ForcePeace/BlockStarLanes relative to
combat, whose current order is separately documented (docs/re/abilities.md
"Turn order") — do not reorder without measuring that first.

## W5b THE SEEN-BYTE CONSEQUENCE (corrects two earlier docs)
Because the ability no longer writes the owned/seen pair, rec+0x4b SEEN is now
written at exactly TWO sites in the port (research completion 0x46c5d analog +
free-tech grant 0x46f64 analog) — matching the vendor's writer census. The
tSYSSCR-12 S6 note ("FreeResearch tail sets BOTH bytes / 0x4414e-tail pair
law") was WRONG: 0x4414e writes one word (W1). research.md S19 and ships.md
S75 corrected in place. VISIBLE EFFECT: the research-tree NEW badge (frame 3,
sole reader 0x4843d) now arrives for an ability-completed tech on the same
tick as a normal completion instead of at the fire instant.

## W6 MUTATION PROOF 4/4 CAUGHT (scripts/tABILEVENT_mutate.py)
Filters tres23 + species_free_research; md5-verified restore
(25f281543dd1a47c7e5349b258d0f5b6) after each mutant, suite rebuilt to the
real source at the end (844/0 re-run green).
  M1 inline completion restored (owned+seen back at the fire site) -> 4 fails
  M2 progress write dropped (body no-ops)                            -> 7 fails
  M3 target cleared at the fire site (0x46c67 hoisted into the body) -> 4 fails
  M4 the topic-0 notice leg dropped from researchPhase               -> 1 fail
M4 is the D44 regression pin: delete the notice and exactly one check fails,
the new tres23 "the notice arrives the next turn" assertion.

## W7 HARNESS NOTES FOR THE NEXT SESSION
(a) Ghidra MCP live on 127.0.0.1:8089 (ascend_restored.bin): decompile_function
    / disassemble_bytes / get_function_by_address / get_function_callers all
    worked. tool_call requires ONE local tool per call — batching two ghidra
    calls in one tool_call is rejected ("Local tools require one entry per
    tool_call"), so issue them as separate parallel tool_call blocks.
(b) get_function_by_address(0x46c4d) returns the ENCLOSING FUN_00046aec — the
    completion tail is not its own function; disassemble_bytes on the raw range
    is the way to read it.
(c) The turn resolver is FUN_00024f24 (research tick 0x2502f, per-race ability
    leg 0x25083/0x250a5). Any future "does X happen before Y in the turn"
    question starts there.
(d) run_tests takes a substring filter arg (tests/main.cpp t295) — mutation
    loops should filter rather than run all 844 per mutant.
