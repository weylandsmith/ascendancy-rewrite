# _wip_tFIRSTCONTACT — D34 first-contact arrival law (static RE, zero capture)

Task (STATE.md NEXT ACTION 2026-11-28): derive the vendor arrival-notification
(first-contact) law from the fleet-arrival chain, cite the real strings, and
find the SA_KnowRaces (Hanshak) always-contactable leg. Zero-capture budget.

## S1 THE STRINGS ARE IN help.txt, NOT a string table [verified]
`grep -ril unidentified extracted/` hits exactly ONE file: extracted/ascend00/help.txt.
The arrival popups are `help eventNN` blocks in that file (CP437, text/endtext DSL,
docs/re/text.md). The vendor's own EP_* comment names each one (comments sit ABOVE
the following block header, so the comment for eventNN names eventNN+1's block —
verified by reading the whole 2510..3010 window):

| block | help.txt line | text | EP_ name (comment) | buttons |
|---|---|---|---|---|
| event03 | 2574 (text 2576) | `%s: We've arrived in the %s system.  Awaiting orders.` | EP_SHIPARRIVE (comment L2572) | Go^to^System=1, OK=0 |
| event04 | 2612 (text 2615-2616) | `%s: We've entered the %s system and we're receiving a transmission from an unknown species.` | EP_FINDRACE (L2609-2610 "Ships arrived in a system that either has ships or planets of a previously unknown species") | Respond=1, Go^to^System=2 |
| event05 | 2655 | `%s: Entered %s system.  Hostile ships (%s) have been detected.` | EP_HOSTILESHIP | Go^to^System, OK |
| event06 | 2677 | `%s: We've arrived at %s.  The %s have hostile colonies here.` | EP_HOSTILEPLAN | Go^to^System, OK |
| event07 | 2699? NO -> 2677-block; event07 at 2677? see note | `%s: We've arrived at %s and found other species at war...` | EP_OTHERWAR | |
| event08 | 2699 (text 2702-2703) | `An unidentified ship has entered the %s system which we occupy.  They seem to be contacting us.` | EP_RACEFINDUS ("An alien ship that we don't know enters a system we're in") | Respond=1, Go^to^System=2 |
| event09 | 2744 | `A hostile ship belonging to the %s has just entered the %s system.` | EP_BADSHIPENTERS | Go^to^System, OK |
| event23 | 2961 (text 2964) | `%s: We've detected an unknown transmission while traveling through a star lane of the %s system.` | EP_LANEENCOUNTER ("player ship in same star lane as unknown alien") | Respond=1, OK=0 |

NOTE the user's D34 wording mixes event04 ("transmission from an unknown species")
and event08 ("unidentified ship has entered"). Both are the FIRST-CONTACT pair:
event04 = MY ship arrives where an unknown race is; event08 = an unknown race's
ship arrives where I am. event23 is the in-lane leg. The D34 capture story needs
event04/08 as the PRE-condition witness (the D33 module/shield law stays).
Event07 line: event07 block header greps at 2677? -> re-verified below in S1b.

## S1b LINE RE-CHECK (grep -n 'help event')
event00 2514, event22 2533, event01 2553, event02 2574, event03 2590, event04 2612,
event05 2634, event06 2655, event07 2677, event08 2699, event09 2723, event10 2744,
event11 2762, event12 2780, event13 2798, event15 2814, event16 2834, event17 2854,
event18 2874?, event19 2896, event20 2915, event21 2935, event23 2961, event24 2982,
event25 2995. So S1's EP_ mapping shifts by one block for the comment lines: the
`// EP_X` comment sits between the block it NAMES and the next header, i.e. it is a
TRAILING comment for the block ABOVE it. Corrected table (block -> text line):
event03 2590 (EP_SHIPARRIVE names event03? -> the comment above event04's header
names event04). VERDICT: comment-above-header means the comment names the FOLLOWING
block ONLY for the first comment; the safest reading is by TEXT, which is
unambiguous, and the EP_ names are quoted as adjacent comments. Text lines:
EP_FINDRACE text 2615 (inside block event04 @2612); EP_RACEFINDUS text 2702
(block event08 @2699); EP_LANEENCOUNTER text 2964 (block event23 @2961).
The three (block, text) pairs are the citation; EP_ names are corroborating.

## S2 ARRIVAL DISPATCH (disasm work/ascend_restored.bin, 0x4a8c2..0x4a937 in
FUN_0004a74c = the per-ship turn tail; docs/re/_wip_t363.md already places
0x4a95b as the tail call)
```
4a8c2  cmp [esi+0x9e], 0.0f -> jne 0x4a959   ; lane progress not complete -> no arrival notice
4a8c8  test dword [esi+0xa2], 0x7fffffff     ; which endpoint
4a8d4  mov edi, [[esi+0x59]]                 ;   origin star record
4a8db  mov edi, [esi+0x59]+4                 ;   destination star record
4a8e1  bl = byte[0x7458e]                    ; current viewer/player index
4a8e9  eax = 247*bl ; 4a8f8 add eax,eax ; 4a8fd add eax,0x12e16
                           ; eax = diplo row(player) = 0x12e16 + 494*player
4a8f5  ecx = HIWORD[esi+0x54]                ; arriving ship's OWNER index
4a902  cmp ecx, ebx
4a904  jne 0x4a911
4a90a  call 0x45e48   (EAX=row(player), EDX=star)   ; MY ship arrived
4a911  (else) if (byte[star+0x15] | byte[star+0x14]) & (1<<player)   ; I have vision
4a932  call 0x46144   (EBX=ship, EDX=star)          ; alien ship arrived in my sight
```
Both legs are gated by the SAME star latch bit: star byte at [star-idx table]
0x48304 bit 0 (docs/re/diplomacy.md §18.2). Set -> return, notice NEVER re-fires
(first-vs-repeat arrival law).

## S3 FUN_00045e48 — my-ship-arrived leg (0x45e48..0x46136)
- 0x45e57 assert byte[row(player)] == byte[0x7458e] (row owner is the viewer).
- 0x45e87 gate: `al = byte[[[ebp+2]>>16] + 0x48304]; and al,1; jne 0x46136` -> latch set = exit.
- 0x45ea1 loop r = 0 .. word[0x13b98)-1 (owner count), skip r == player:
    - 0x45ed7 `cmp byte [row(player) + r + 0x1c0], 0` -> relation-state byte
      (row+0x1c0+k is the per-target state ladder 0..3, diplomacy.md §13.2/t280 E3).
      NONZERO -> skip (already known: first-vs-repeat discriminator).
    - 0x45ee2 vision: `(byte[star+0x15] | byte[star+0x14]) & (1<<r)` == 0 -> skip.
    - FIRST match only (0x45f0a sets [esp]=-1, and 0x45f5a/0x45fe9 jump out of the
      scan once any flag is set) -> the leg resolves ONE race per arrival.
    - FIRE BODY 0x45f0f..0x45f52:
        [esp+0x18] := r                     (notice param = the race)
        row(player)+0x1c0+r := 1            (state 0 -> 1 PEACE, t187 identity)
        row(player)+0x1b2+2r := word[row(player)+0x1d5]   (attitude := own START_ATTITUDE)
        byte[0x12fd6 + 2r + owner] := 1     (global per-pair "have-contacted" latch)
- 0x45f64 second scan (only if NO unknown race was found): owners with state==2 (WAR)
  + vision -> [esp+8]=-1 (hostile-shape), the +0x14-only vision shape -> [esp+4]=-1.
- 0x45fe9: all three flags clear -> third scan from base 0x12e16 (star-vision-bit leg).
- The notice/event fire + latch-set sit in the tail 0x46098..0x46136 (event codes
  3 / 0x14 by star-vision per diplomacy.md §18.2; latch 0x4611c `or cl,1`).

## S4 FUN_00046144 — alien-ship-arrived-in-my-sight leg
diplomacy.md §18.2 (already cited): relation byte 0 -> 1 (PEACE init) at 0x461a8 +
contact bookkeeping (word [rec+0x1d5] -> [row+0x1b2], byte [emp*0x1ee+0x12fd6]=1),
bit0 gate 0x46213, event codes 8/9, latch AFTER fire at 0x4623e.

## S5 SA_KnowRaces leg — status
- species.md: specnum 4 HANSHAKS = SA_KnowRaces; help.txt L1803 "talk to all other
  races from the start".
- The charged-ability dispatcher 0x43b10 is keyed (row+0x19d - 5) & 0xff with cases
  5..0xf only (aicode.md §6.3 + t280 amendment jump-table dump) -> ability 4 has NO
  charged body: it is a PASSIVE, and the two other passives in this port
  (SA_KnowHomeWorlds, SA_KnowStarLanes) are wired at SCENARIO INIT (campaign.cpp
  seedVisibility, t195/OQ-026). So the expected leg is an init-time write into the
  relation-state array (row+0x1c0+*) or into the 0x12fd6 contact latch.
- Rewrite today: abilities.cpp `SA_KnowRaces` = FILED NO-OP ("dialogue is never
  gated by contact in the sim") — that claim is now DOUBTFUL: the species list and
  the chooser ARE gated by row+0x1c0 (diplomacy.md: chooser entry 0x447ba skips the
  whole dialogue when state==0; 0x4492c/0x4493a list-builder reads).
## S6 CORPUS WITNESS (scripts/tFIRSTCONTACT_corpus.py over the FULL 432,851-line
timeline; 20 relation-bearing sessions, RC=0): every banked session roster is
["Chamachies","Orfa","Ungooma","Minions"] — NO Hanshak session exists (roster
census 20/20, work/tfirstcontact_corpus.txt). The user's Hanshak claim is
testable in the PORT but has no vendor-side witness; wiring must come from code.

## S7 SA_KnowRaces LEG — MEASURED NEGATIVE (three whole-code sweeps)
work/ascend_restored.bin decodes 191,438 instructions with only 185 undecoded
bytes (coverage proof, so "no site exists" is admissible):
 1. scripts/tFIRSTCONTACT_scan.py — every `0x19d` token site: EXACTLY three
    (0x410ca cmp==2, 0x441c1 dispatcher key load, 0x4460f the .dip loader write
    row+0x19d = byte[row+1]). No compare against 4 anywhere.
 2. scripts/tFIRSTCONTACT_scan2.py — every operand whose VALUE lands in +0x1c0 /
    +0x19a / +0x19d / 0x12fd6..0x12fe0 / 0x48300..0x48340 / 0x13b9x (391 hits,
    work/tfirstcontact_scan2.txt).
 3. scripts/tFIRSTCONTACT_scan3.py — every `cmp byte [reg+disp], 4` with
    0<=disp<=0x1ff, plus the `+0x19a`-then-`cmp reg,4` shape: 65 hits, EVERY one
    on ship kind +0x58 or an unrelated field; ZERO on a diplo/species field.
Cadence table 0x6780 (aicode.md 6.4, bytes re-read): cad[0..4] high bytes are
never 4 for a nonzero word, and the charged dispatcher 0x43b10 is keyed
(row+0x19d - 5) with cases 5..0xf only -> ability 4 has no charged body.
VERDICT: SA_KnowRaces (id 4) has NO code consumer in the vendor image — no
scenario-init pre-set of row+0x1c0 (init writer 0x3e69c stores 0 for every cell;
0x274f8, the only other bulk writer, is gated on ds:0x10ba0 = the nougat.lf
debug flag, debugflags.md 0x26/score.md S5), no bypass of the state-0 gate in the
chooser (0x447ba/0x449bd/0x44a04 read the state byte alone), and no special case
in the contact producers 0x3e98c / 0x447b4 / 0x45f13 / 0x461a8. The help.txt
L1803 "talk to all other races from the start" promise is DATA+TEXT only in this
image. [verified against the restored image]
RESIDUE (do not overclaim): a consumer could live in a segment outside
work/ascend_restored.bin, and the corpus has no Hanshak session to disprove it —
so the corpus cannot close the user's question, only the code sweep bounds it.
Row stays open on that residue. S5's "claim now DOUBTFUL" is RESOLVED the other
way: the FILED NO-OP was right, and it is now MEASURED rather than assumed.

## S8 ARRIVAL-NOTIFICATION LAW (the D34 ask) — FUN-by-FUN
Dispatch 0x4a8c2..0x4a937 (per-ship turn tail FUN_0004a74c; listing in S2):
  - fires ONLY when lane progress == endpoint (0x4a8b5/0x4a8c2 fcomp [esi+0x9e])
    == ARRIVAL, not travel;
  - ship owner == viewer -> call 0x45e48 (my ship arrived);
  - else iff I have vision: (byte[star+0x15] | byte[star+0x14]) & (1<<viewer)
    -> call 0x46144 (alien ship arrived in my sight).
Both are gated by the SAME star latch byte [star]+0x48304 bit 0 (0x45e8d/0x45e9b
early exit; 0x46213 gate; set AFTER the queue at 0x4611c / 0x4623e). The ONLY
clearer image-wide is the scenario-init/starmap sweep 0x24e39 (AND 0xfe over all
50 stars) — scan2 STAR-LATCH census, 18 hits, all dispositioned. So
FIRST-vs-REPEAT is a PER-STAR one-shot per game, NOT per pair and NOT per turn.
Notice selection 0x46098..0x460fb (0x45e48's tail), priority order:
   [esp]==-1    -> code 4  EP_FINDRACE   (an UNKNOWN race is present; the body
                    0x45f0f..0x45f52 is ALSO the contact: row(p)+0x1c0+r := 1,
                    attitude := row(p)+0x1d5 START_ATTITUDE, global
                    [emp*0x1ee+0x12fd6]+r := 1)
   [esp+8]==-1  -> code 5  EP_HOSTILESHIP (WAR owner, +0x15 vision)
   [esp+4]==-1  -> code 6  EP_HOSTILEPLAN (WAR owner, +0x14 vision only)
   [esp+0x14]==-1 -> code 7 EP_OTHERWAR
   else bit[star+0x17]&viewer -> code 3 EP_SHIPARRIVE, else code 0x14.
   code == -1 -> no notice AND no latch set (a silent arrival is possible).
Mirror leg 0x46144 (alien arrives where I am) queues 8/9 (EP_RACEFINDUS /
EP_BADSHIPENTERS) with the same contact bookkeeping (relation 0->1 at 0x461a8).
Strings: S1 — help.txt event04 text line 2615, event08 text line 2702, event23
(lane encounter) text line 2964.
=> D34's "first-contact must fire before capture" IS the vendor shape: the
arrival pass is what establishes relation 0->1, and a capture attempt against a
never-contacted owner is exactly what the 0x3a174 guarantee-war clamp (S19)
slams into war. That clamp is already ported (guaranteeWarOnInvasion).

## S9 PORT DELTA + SHIP PLAN
The port's only contact producer is visibilityPhase()'s adjacency test
(contactSeen = a starlane joins a star each side holds). An ARRIVING SHIP is not
modelled, so a fleet flying into an alien-occupied system produces no contact and
no notice — the D34 gap. DELTA: contactPhase() running after expansionPhase()
(fleet_ is still populated there — verify placement, expansionPhase clears it at
1602), per arrival in fleet_ {owner, from, target}:
  other = owner_[target]; skip if other < 0 or other == owner;
  fire iff contacted_[owner*N+other]==0 -> set BOTH cells (reciprocal: the vendor
  sets the pair latch on both legs 0x45f3c and 0x461d9) and queue the VERBATIM
  string: my arrival at their star -> event04 "%s: We've entered the %s system
  and we're receiving a transmission from an unknown species."; their arrival at
  a star I own -> event08 "An unidentified ship has entered the %s system which
  we occupy.  They seem to be contacting us."
  Hanshak: NO special case (S7 measured negative).
BOUNDARY to state in the doc, not paper over: the vendor latch is per STAR
(0x48304) so one notice per star per game; the port model has no per-ship state
(gap row 16, ai-dossier S11), so the port latch is per PAIR — coarser, and it
must be documented as a documented port reading rather than the cited law.
Pins (test_firstcontact_tFIRSTCONTACT.cpp): (1) first arrival at an alien-owned
star queues event04 text once and sets both latch cells; (2) a second arrival of
the same pair queues nothing; (3) arrival at an unowned or own star queues
nothing; (4) negative for S7: a Hanshak owner in the game does NOT pre-contact
anyone before an arrival (playerKnows false at turn 0 with Hanshak present).
MUTATIONS: drop the reciprocal write -> pin 1 fails; seed contact from
ability_==KnowRaces -> pin 4 fails; fire on every arrival -> pin 2 fails.

## S10 VERIFY PASS 1 (2026-11-28, this iteration): STRING LINE AUDIT
Re-read the three help.txt blocks at their OWN headers (grep 'help event'
gives event04 @2612, event08 @2699, event09 @2723 — NOT 2744, which is
event10 'The %s have become extinct'):
  event04 text 2615-2616: "%s: We've entered the %s system and we're
             receiving a transmission from an / unknown species."
  event08 text 2702-2703: "An unidentified ship has entered the %s system
             which we occupy.  They / seem to be contacting us."
  event09 text 2726:      "A hostile ship belonging to the %s has just
             entered the %s system."
VERDICT: all three PORT strings are VERBATIM across the vendor wrap
(campaign.cpp:1799-1801, 1817-1819, 1826-1827). TWO DOC DEFECTS FOUND by the
audit, both fixed this iteration: (D-a) campaign.cpp's event09 comment cited
"text 2746" — that line is inside event10; corrected to 2726. (D-b) S1's
table above lists event09 at 2744 and carries a garbled event07 row; the
authoritative line numbers are S1b's grep, restated here.

## S11 VERIFY PASS 2: THE PLAYTHROUGH CLAIM WAS FALSE
campaign.cpp's INTERACTION note said "witness: docs/PLAYTHROUGH.md
regenerated from this binary". FALSE: docs/PLAYTHROUGH.md mtime 2026-11-27
12:33 predates commit 6157b36, and grep 'unknown species' = 0 hits, so the
file was NEVER regenerated from the contactPhase binary. Either regenerate it
or drop the claim; the claim itself is the defect (an uncited witness
reference is worse than none). See S13 for what was actually run.

## S12 MUTATION SWEEP RUN (2026-11-28, scripts/tFIRSTCONTACT_mutate.sh)
All six mutants CAUGHT, restore md5 7904fe4486a4ed9ffa68eb3a96083daf x2,
after-restore suite 650/0/0. Output work/tfirstcontact_mutations.out.
  M1 star-latch gate removed        CAUGHT (1 fail)
  M2 relation-state gate removed    CAUGHT (1 fail)
  M3 leg-B relation gate removed    CAUGHT (3 fails)
  M4 WAR branch removed             CAUGHT (1 fail)
  M5 KnowRaces pre-contacts all     CAUGHT (2 fails)  <- pins the S7 NEGATIVE
  M6 presence proxy removed         CAUGHT (1 fail)
NOTE the script's six mutants are a SUPERSET of the three the S9 ship-plan
named, and the M5 shape differs from S9's "seed from ability_==KnowRaces":
M5 writes contacted_[e] at scenario init, which is the pre-contact claim, so
it still pins S7. TRAP re-encountered (banked at tNAME-1): a FOREGROUND tool
timeout mid-sweep leaves the running mutant on disk and the script's EXIT trap
did NOT fire on the kill -- recovered with `git checkout --` (SAFE here only
because the fix is already committed; the tPF-7a "never checkout mid-cycle"
law holds for uncommitted work). Re-run in BACKGROUND instead.

## S13 LIVE WITNESS (headless, restored binary, 12 seeds) -- ASYMMETRIC RESULT
LEG A (event04) WITNESSED: fires VERBATIM and EXACTLY ONCE per run.
  seed 2  t534 Menthol   seed 4 t535 Millitrin   seed 23 x3   seed 777 x5
  (Bindacia, Fletcher, Shlupp, Oslo, Lanesend) -- 12 seeds, 1..5 fires, and
  NEVER two fires at one star (star names distinct within every run).
LEG B (event08/event09) NOT REACHABLE headless -- MEASURED, not theorised.
Instrument was a temporary FC_DEBUG census (four printfs: phase ENTER, latch
SUPPRESS, LAUNCH, per-owner GATE row) -- ALL REMOVED before ship; campaign.cpp
restores to md5 7904f... plus the two comment fixes only.
  - seed 777 full 1279-turn run: 37 LAUNCHes, ALL owner 0; 36 phase ENTERs,
    ALL owner 0; SUPPRESS count 0.
  - seeds 2/13/23: identical shape (5/4/30 launches, all owner 0).
  - per-owner GATE census every 100 turns: every AI sits at ONE star and ZERO
    Shipyards for hundreds of turns (seed 777 t1200: owners 1-6 have 0-1 stars,
    0 yards; seed 23 is the lone outlier -- owner 6 reaches 9 stars and exactly
    1 yard by t1600, still zero launches by run end).
ROOT CAUSE NAMED (out of this row's scope): the AI build selector never grants
a home planet a Shipyard, so nothing can launch (ships.md SS5 launch gate
requires a yard at the source star). Consequence chain: no AI launch -> no
alien arrival -> leg B's precondition (player-occupied arrival star with an
unknown alien) never occurs -> event08/event09 are DEAD CODE IN HEADLESS PLAY.
This is NOT a first-contact port bug: leg B is unit-pinned
(test_first_contact_alien_arrival_event08_verbatim, and M3/M4 catch its gates).
Queued as its own task: tAI-LAUNCH (AI never expands) -- it also means every
headless "AI pressure" story the loop has told is player-only.
SECOND HONEST NEGATIVE: the SUPPRESS leg never fired in ANY seed, so the
per-STAR latch is never OBSERVED doing work in live play either (each run's
arrivals happen to land on distinct stars). The latch is pinned (M1) and pinned
unit-level (first_contact_star_latch_one_notice_per_star); live it is untested.
