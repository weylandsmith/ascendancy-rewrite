# tRES2-1 — D43 RESEARCH ITEM 1: completions sometimes notify NOT AT ALL,
# and research then sits idle. (WIP, iteration 2026-12-06)

SITTING CHECK: live-timeline tail 200 recs, max turn 1086 == banked ring max,
zero USER: lines -> no new sitting, assignment stood.

## T1 IDLE LEG IS *NOT* THE DEFECT (first hypothesis REFUTED by re-read)
The port's idle leg (campaign.cpp:2209..2214) only runs when `queuedTech[o] <
0 || owned` — its `queuedTech[o] = -1` is a NO-OP in the first branch and the
correct completion clear in the second, so an armed row DOES accrue every turn
exactly like the vendor's 0x46bb9/0x46bcb leg. The idle-after-completion
behaviour (`target := 0xffff` at 0x46c67, no re-pick for the human) IS vendor
law and the port matches it. REJECTED as the reported defect.

## T1b THE REAL DEFECT: TWO COMPLETION NOTICES THE PORT NEVER POSTS
The vendor posts THREE distinct research notices; the port posts ONE.
  (i) TOPIC 0 event00 on completion, player row only — PORTED (0x46c8f).
 (ii) TOPIC 0x16 = help.txt **event22** "%s Science Report: Excavation and
      analysis of ruins on %s has led to the discovery of %s!" posted by the
      FREE-TECH GRANT fn 0x46e84 at **0x46f8e** (`edx=0x16`, `ebx`=edi=picked
      row, gated 0x46f77 `cmp eax,ds:0x7458e` player-only). The port's
      `freeTechGrantFor` posts `{"granted free tech <name>"}` with **topic -1
      and star -1**, and the ui.cpp drain admits only `star>=0 || topic>=0`
      (ui.cpp:911) => a ruins discovery that instantly completes a research
      row shows NO MODAL AT ALL. The port comment "vendor event text
      unrecovered" (campaign.cpp:1055) is REFUTED — the text is
      extracted/ascend00/help.txt 2533..2551 (buttons Go^to^Research msg 1 +
      OK msg 0).
 (iii) TOPIC 0x15 = help.txt **event21** "%s Scientist Report: We now have all
      technology needed to build our first ship to explore other stars..."
      (help.txt 2935..2950, ONE button OK msg 0). Posted ONLY from the
      completion tail: 0x46c96 `call 0x46cac` runs after EVERY player
      completion; 0x46cac is a ONCE-PER-GAME latch on state word [+0x1d6e]
      (0x46cb2 test / 0x46cdf := 0xffffffff) whose gate 0x46cf0 requires ALL
      FOUR ownership dwords [rec+0x47], +0x92, +0xdd, +0x128 (stride 0x4b =>
      restree ROWS 0,1,2,3 = Orbital^Structures, Interplanetary^Exploration,
      Tonklin^Diary, Spacetime^Surfing, restree.txt rows 0..3 — the drive set
      the event text names). THE PORT HAS NO EQUIVALENT ANYWHERE (grep: no
      topic-0x15 poster).
=> "completions sometimes notify NOT AT ALL" = cases (ii) and (iii): a
   player-visible research completion via the ruins grant, and the
   first-ship-ready milestone, are silent in the port.

## T2 THE VENDOR APPLY LOOP (fn 0x46aec, sole caller 0x2502f = turn loop)
work/r331_disasm.txt 60440..60600. Per-race loop head 0x46b99/0x46ba1:
 - 0x46b90 `mov WORD [esi+0x1d5c],0` — progress reset, executed on the
   SKIP/CONTINUE path (jle 0x46ca0 exits the loop).
 - 0x46bb9 `mov ax,WORD [esi+0x1d4e]` (target word); `cmp eax,0xffff` /
   **0x46bcb `jge 0x46b90`** — target==0xffff => reset progress and CONTINUE.
   *** THE TARGET WORD IS NEVER WRITTEN ON THE IDLE PATH. *** The port's
   `queuedTech[o] = -1` inside the idle leg is a PORT INVENTION; the vendor
   leaves the armed target armed and keeps accruing.
 - 0x46bcd..0x46c02 bucket->add: add = TRUNC((bucket+1)^0.85) (the tRS-V2w law,
   already ported in researchProgressAdd).
 - 0x46c06 `bx = progress += add`; 0x46c18 cost = WORD[tech*0x4b+0x3e];
   0x46c30 `jb 0x46b99` not yet.
 - COMPLETION 0x46c36..0x46c9b: owned mask +0x4a |= 1<<race (0x46c4d), SEEN
   +0x4b |= 1<<race (0x46c5d), **target := 0xffff (0x46c67)**, progress := 0
   (0x46c75), `cmp al,ds:0x7458e` / `jne 0x46b99` (0x46c80) => ring post
   `0x55a60(eax=0x7a35c, ecx=0, edx=0)` at 0x46c8f = TOPIC 0 = help.txt
   event00 "%s Science Report: Our researchers have discovered %s." (help.txt
   2514..2528, buttons Go^to^Research msg1 / OK msg0). THEN **0x46c96 call
   0x46cac** (T3) before continuing the loop.
 - BUCKET REBUILD 0x46af5..0x46b22 zeroes the per-race bucket words every
   call (port's `res[o]=0` rebuild is faithful).
 - BUCKET ACCRUAL 0x46b24..0x46b88 loops the PLANET records (base 0x2b057,
   stride 0x7b, count ds:0x3a091): race = BYTE[planet+0x57]; at 0x46b5b
   `cmp al,BYTE ds:0x7458e` (the PLAYER race) `je 0x46b7b` — i.e. when the
   planet's race IS the player race, the planet's RES is added (0x46b84) only
   when `BYTE ds:0x13bc4 == 2` (0x46b63/0x46b6a gate). 0x13bc4 WRITER/READERS
   = T6 (open).

## T3 THE COMPLETION TAIL ALSO POSTS TOPIC 0x15 (event21) — NOT PORTED
0x46cac (called ONLY from the completion tail 0x46c96):
 - 0x46cb2 `test DWORD [eax+0x1d6e],edx` / `jne 0x46ce9` — a once-latch word
   in the state block; if nonzero, nothing happens.
 - else `edx = BYTE ds:0x7458e` (player race) -> `call 0x46cf0` ->
   `cmp eax,-1` / `jne 0x46ce9`: 0x46cf0 tests FOUR ownership dwords
   ([rec+0x47], +0x92, +0xdd, +0x128 each `sar 0x18` & bit 1<<race) and
   returns -1 only if ALL FOUR are set (0x46d2c), else 0 (0x46d34).
 - on all-four-set: **ring post 0x55a60(eax=0x7a35c, ecx=0, edx=0x15, ebx=0)
   at 0x46cda** = TOPIC 21 = help.txt event21 "%s Scientist Report: We now
   have all technology needed to build our first ship to explore other stars.
   ..." (help.txt 2935..2950, ONE button OK msg 0), then latch := 0xffffffff
   (0x46cdf).
 - The four dwords = restree rows 0, 1, 2, 3 (0x47/0x4b, 0x92/0x96,
   0xdd/0xe1, 0x128/0x12c at stride 0x4b). CONFIRM the row identities from
   extracted/ascend00/restree.txt rows 0..3 (T4).

## T4..T6 (open)
T4 restree rows 0..3 identity (drive components?) — pending.
T5 topic 0x16 (event22 "Excavation and analysis of ruins on %s has led to the
   discovery of %s!", help.txt 2533) posted at 0x46f8e = the free-tech GRANT
   path (0x46ec0..). The port's grant notice is the placeholder text "granted
   free tech <name>" with topic -1 => NEVER SHOWS A MODAL (ui.cpp drain admits
   star>=0 || topic>=0). Same defect class as the user reported.
T6 ds:0x13bc4 identity (the player-RES accrual gate) — pending.

## Ring post census (all 19 `call 0x55a60` sites, edx = topic)
390f7 0x19, 39136 0x1, 393a4 0xf, 3a492 0xd, 3e763 0xb, 3e815 0x18, 3e9ee 0x17,
41c17 0x10, 44823 0x2, 4612a 0x14, 46233 0x9, 46c8f 0x0 (research complete),
46cda 0x15 (first-ship-ready), 46f8e 0x16 (ruins discovery grant), 499e0 0x10,
49cce 0x12, 4b8d3 0xc, 55ef7 0x13, 55fb6 0x13.

## T5 THE EVENT RING ABI + TOPIC->GOTO ARM (fn 0x55a60 post, 0x55ae8 pump)
0x55a60(eax=state 0x7a35c, edx=TOPIC, ebx=payload, ecx=aux): guard
`ds:0x10ba4 == -1 -> DROP the event entirely` (0x55a66..0x55a75 — a DEBUG/no-
events switch; the writer 0x2132b sets it only when config string 0x94f is
present, and the shipped game/ascend.cfg is 12 zero bytes, plus the tSYSSCR-11e
save census reads ds:0x10ba0 == 0 across the corpus -> events are ON in play).
Ring entry stride 10: WORD topic @+0x475e+10k, DWORD payload @+0x4760+10k,
DWORD aux @+0x4764+10k, count WORD +0x475a, cursor WORD +0x475c (0x55a92/
0x55aac/0x55ac5, cap 0x20 at 0x55a7f).
PUMP 0x55ae8 Go-to arm (edi = destination msg, 0 = NO goto; 0x55d9c
`test ebx,ebx; je done`): topic 0 -> 0x14 = STATE 20 = RESEARCH (0x55bae);
topics 1,2 -> 0x11 = STATE 17 = PLANET + ds:0x43508 := payload (0x55bb8/
0x55bc7); topics 3..8 and 10..20 -> 0x55c17 (ship/planet-record arms);
topic 9 and 20 -> 0x55c17; topic 23 -> 0xd; **topics 21 and 22 -> edi STAYS 0
= NO GOTO ARMED** (0x55d12 `cmp ecx,0x16 / jmp 0x55d69` -> 0x55d69
`test ecx,ecx` nonzero -> 0x55d6f with edi=0). So the vendor's event21 shows
its single OK button and event22 shows its Go^to^Research button but arms NO
destination — the port currently routes EVERY topic != 0 to "Go to Planet",
which is wrong for both new topics.

## T6 TOPIC INVENTORY (all 19 ring posts; help.txt block = the popup text)
0x0 event00 research complete (0x46c8f)      PORTED (topic 0)
0x1 event01 construction complete (0x39136)  PORTED (star-bearing notices)
0x15 event21 FIRST-SHIP-READY (0x46cda)      NOT PORTED  <- this iteration
0x16 event22 RUINS DISCOVERY GRANT (0x46f8e) NOT PORTED  <- this iteration
(rest out of scope: 0x2,0x9,0xb,0xc,0xd,0xf,0x10,0x12,0x13,0x14,0x17,0x18,0x19)

## T7 THE TWO MISSING POSTS, MEASURED
(a) RUINS DISCOVERY: the free-tech grant fn 0x46e84 (sole caller 0x39173 = the
    Xeno Dig completion tail) posts edx=0x16 at 0x46f8e, gated 0x46f77
    `cmp eax,ds:0x7458e` PLAYER-ONLY, ebx = the picked row, ecx = 0. Text =
    help.txt 2533..2551 VERBATIM "%s Science Report: Excavation and analysis
    of ruins on %s has led to the discovery of %s!" buttons Go^to^Research
    (msg 1) + OK (msg 0). The grant sets BOTH owned bytes 0x46f5f/0x46f64 and
    NEVER touches the target word (0x46ee6 reads it only to EXCLUDE the
    current project) — so a grant that completes research is SILENT in the
    port: campaign.cpp:1056 posts topic -1/star -1 and the ui drain (ui.cpp:
    911 `star >= 0 || topic >= 0`) drops it. THE PORT COMMENT "vendor event
    text unrecovered" IS REFUTED — the text is in help.txt.
    SEAM (named, not faked): the vendor ring payload is the picked ROW
    (ebx=edi at 0x46f8c); the middle %s (planet name) source is NOT in the
    post site, so the port formats the text with the dig planet it already
    knows and stores star = that planet, topic = 22.
(b) FIRST-SHIP-READY: after EVERY player completion the tail calls 0x46cac
    (0x46c96). 0x46cac: once-latch on state dword [+0x1d6e] (test 0x46cb2,
    set 0xffffffff 0x46cdf); gate fn 0x46cf0 returns -1 ONLY when ALL FOUR
    ownership dwords [rec+0x47],+0x92,+0xdd,+0x128 (restree stride 0x4b,
    high byte) are set for the player race = ROWS 0,1,2,3 = Orbital^
    Structures / Interplanetary^Exploration / Tonklin^Diary / Spacetime^
    Surfing (restree.txt rows 0..3 — exactly the generator/engines/star-lane-
    drive set event21's text names). On all-four-set: post 0x15 (ebx=0,
    ecx=0) ONCE EVER, then latch. Text help.txt 2935..2950, ONE button OK.
    THE PORT HAS NO EQUIVALENT (grep: no topic-21 poster anywhere).

## T5 CORRECTION (flag fall-through through the jmp) — TOPIC 22 DOES ARM RESEARCH
The earlier claim "topics 21 AND 22 arm no goto" is WRONG. At 0x55d02 the
topic>=21 branch splits: `0x55d07 jbe 0x55c04` (topic 23 -> msg 0xd), else
`jb 0x55d12` for topics 21/22 where **0x55d12 `cmp ecx,0x16` is followed by an
UNCONDITIONAL `jmp 0x55d69`** — the FLAGS SURVIVE THE JMP into 0x55d69
`je 0x55bae`. So the je tests topic==0x16, not ecx!=0:
  topic 22 (event22) -> 0x55bae -> edi=0x14 = STATE 20 = RESEARCH SCREEN.
  topic 21 (event21) -> falls to 0x55d6f with edi=0 = NO GOTO ARMED.
Same shape at 0x55d10 (`cmp ecx,0x19; jmp 0x55d69`) => topic 25 also arms
research, topic 24 arms nothing. The law is SELF-CONSISTENT with help.txt:
event22's block has a "Go^to^Research" button, event21's block has ONLY "OK".
FULL PUMP ARM TABLE (0x55ae8, edi = goto msg type, 0 = none):
  0 -> 0x14 research | 1 -> 0x11 + ds:0x43508:=payload | 2 -> 0x11 + ds:0x43508:=aux
  3..8, 9, 20 -> 0x55c17 ship/planet arms (0x10 or 0xd) | 10..14 -> none
  15 -> 0x11 (+0x43508:=payload) | 16,17,18 -> 0x11 (+0x43508:=aux)
  19 -> 0x10 + ds:0x43504 if aux==1 else 0x55bd7 | 21 -> NONE | 22 -> 0x14
  23 -> 0xd | 24 -> none | 25 -> 0x14
=> PORT DEFECT (third one): ui.cpp:5411 titles the left button "Go to Research"
   ONLY for topic 0 and routes every other topic to the PLANET view. For
   topic 22 the vendor shows "Go^to^Research" and goes to the RESEARCH screen;
   for topic 21 the vendor shows NO LEFT BUTTON AT ALL (help.txt event21 has a
   single OK button). The port would show "Go to Planet" with star=-1 (a dead
   button) on both.

## T8 THE PORT DEFECT, FIXED (three parts, all measured)
1. GRANT NOTICE WAS INVISIBLE. freeTechGrantFor posted
   {"granted free tech <name>"} with topic=-1/star=-1, and the ui drain admits
   only `star>=0 || topic>=0` — so a Xeno Dig ruins discovery NEVER showed a
   modal. FIXED: posts topic 22 with help.txt event22 text verbatim
   ("%s Science Report: Excavation and analysis of ruins on %s has led to the
   discovery of %s!") and star = the dig's star (the vendor's ecx payload is
   the dig planet record: caller 0x39162 `mov ebx,esi` -> callee save 0x46e98
   -> post ecx at 0x46f8e). freeTechGrantFor took a new `digStar` arg
   (default -1 keeps every other caller's behaviour identical).
2. EVENT21 DID NOT EXIST IN THE PORT. Added Campaign::maybePostFirstShipNotice
   = FUN_0x46cac verbatim: once-ever latch (firstShipNoticeDone_ == state
   dword +0x1d6e), gate = owns ALL FOUR restree rows 0..3 (FUN_0x46cf0's
   [rec+0x47]/+0x92/+0xdd/+0x128 at stride 0x4b), posts topic 21 with help.txt
   event21 text, star=-1 (0x46cda ebx=ecx=0). Called from the player-only
   completion leg exactly where the vendor calls it (0x46c96, right after the
   event00 post, inside the 0x46c80 player gate). LATCH ORDER MATTERS: the
   vendor sets +0x1d6e only AFTER the post, and the call site is already
   player-gated, so the port checks owner==kPlayer BEFORE latching.
3. EVENTWIN BUTTON/GOTO LAW (ui.cpp + new ui/layout.h noticeButtons/noticeGoto):
   topic 0 and 22 -> "Go to Research" -> screen 20; topic 21 -> OK ONLY, no
   goto at all; planet-record topics -> "Go to Planet" -> screen 17. Before,
   every non-zero topic drew "Go to Planet" and clicked into the planet view
   (a dead button for topic 22/21 whose star is -1).
PINS tests/test_researchnotice_tres21.cpp (4): grant posts a VISIBLE topic-22
notice with event22 text + dig star; AI grant posts nothing (0x46f77 gate);
event21 fires exactly once on the 4th drive row and never again (latch), and
NOT on three of four (0x46cf0 all-four gate); button/goto table.
MUTATION PROOF: scripts/tRES21_mutate.py.

## T9 WHY "research then sits idle" is NOT a second defect
The idle leg is vendor law (target := 0xffff at 0x46c67, no re-pick for the
human; ds:0x10ba4 == 0 in 317/317 banked saves means the human row is
self-managed and the picker 0x40018 only runs when DAT_0x764ae == -1 —
scripts/tRES21_eventflag.py). What the player experiences as "sits idle" is
the SILENT completion: the grant notice never appeared and the first-ship
milestone never appeared, so nothing told the player anything happened. Both
silences are fixed by T8. The queue genuinely stays empty until the player
clicks a disk, in the original too.

## T10 THE EVENT-RING FLAG MEASURED (scripts/tRES21_eventflag.py, 317 saves)
`ds:0x10ba4 == 0` in 317/317 banked saves (work/r1/saves/*/save/*.sav +
work/r1/slot_*). That dword is the SINGLE guard on the ring post
(0x55a66 `cmp dword ds:0x10ba4,-1 / jne post / ret`): value -1 would DROP
EVERY EVENT. Value 0 everywhere => events are LIVE in real play, so the
missing notices are a PORT gap, not a vendor-quiet state. The same dword is
the second term of the research picker gate 0x3eaef (`cmp ds:0x10ba4,0 /
jne pick`), so the human research row is SELF-MANAGED in every save too —
consistent with the tRESEVENT DAT_0x764ae measurement.
Corpus also read: human target word 0x76492[0] = 0xffff (idle) in 81/317 and
a real row in 236/317; progress word 0x764a0[0] nonzero in 236/317.

## T11 WHAT THE PORT STILL DOES NOT DO (named seams, NOT defects of this row)
1. event22's middle `%s` (the planet name) is formatted by the vendor's
   message formatter from the ring's ecx PLANET RECORD; the port formats it
   from the dig's star via colonisedOrbit() (the tSYSSCR-16 home-orbit law).
   The RACE word of "%s Science Report" is the port's standing "player"
   placeholder (same seam as event00/event25 — the core has no species roster).
2. event21's help block is TWO blocks (`text` + `newpage` + `text`); the port
   joins them with the '@' paragraph DSL into one modal rather than paging.
3. Only topics 0/1/21/22 are ported. The other 15 ring posts (census in T6:
   0x2,0x9,0xb,0xc,0xd,0xf,0x10,0x12,0x13,0x14,0x17,0x18,0x19) are still
   unported notices — a separate row of work, not this one.
4. The vendor's ring is a 10-byte ring buffer (count +0x475a, cursor +0x475c,
   cap 0x20) drained one entry per EVENTWIN pass; the port's noticeQueue is a
   vector drained one per frame — behaviourally equivalent for the player.
