# _wip_tAI-launch — the AI never launches (root-cause hunt)

Status: IN PROGRESS (iteration opened 2026-11-28).

## Premise audit (done before spending)
- SITTING CHECK NEGATIVE: work/r1/playcap/live-timeline.jsonl mtime
  2026-11-26 00:30:25 predates the previous iteration -> assignment stands.
- RULING BLOCK CHECK: latest "USER:" in docs/DECISIONS.md = the 2026-11-09
  D11 batch (lines 297-301). No ADJ OQ-/ADJ D3 ruling for OQ-016/019/D34/D35.
- REFUTED-ROUTES grep ("ai-launch", "build selector", "shipyard.*queue",
  "ai build") = ZERO hits. Route is NOT refuted. Zero-capture task.
- Ledger unchanged this iteration unless a row is cited-closed: open=[016,019].

## Facts inherited (census-proven, previous iteration)
- seeds 2/13/23/777 at --campaign 1600: AI launches 0/0/0/0; player
  launches 5/4/30/37.
- Every AI sits at ONE star, ZERO Shipyards, for hundreds of turns
  (seed 23 owner 6: 9 stars + exactly 1 yard by t1600, still 0 launches).
- Launch gate: campaign.cpp expansionPhase (ships.md S5) requires a Shipyard
  AT the source star.
- Build selector: campaign.cpp ~1227-1500, vendor scorer region 0x3f4ec
  (t202b S9). g.shipyard = !absent(22) feeds the scorer.

## Findings

### S1 ROOT-CAUSE CANDIDATE (disasm, 2026-11-28): scorer item bound 22 vs vendor 0x27=39
Vendor need-class scorer FUN_0003f130 scan loop, disassembled this
iteration (scripts/t442_disasm.py, ~/tools/revenv):
- Loop iterates ebx = item id 0..38: `inc ebx; add edi,0x28; cmp ebx,0x27;
  jge 0x3f672` (0x3f58b-0x3f592 and 0x3f664-0x3f66d) — stride 0x28 item
  records, bound 39.
- Per-item gates inside the loop: `cmp bl,5; je 0x3f58b` (Colony Base skip,
  0x3f528); `cmp ebx, word[0x73e3c]; jge 0x3f58b` (id >= table-head count
  skip, 0x3f52f — value of that word still to be confirmed); research-req
  gate 0x3f53b..0x3f56e (req*0x4b row at 0x7478b, top byte tested against
  owner mask [esi+0x57]) — matches S4 research law; free-pop gate 0x3f570..
  0x3f589 (cap[+0x4a] - used[+0x4c] >= upop byte) — matches 0x3f587.
- Shipyard is item 22. 22 < 0x27, so the VENDOR SCANS AND SCORES Shipyard
  like any other item (subject to req research + free pop).
Rewrite campaign.cpp:1437: `for (int id = 0; id < 22 && id < items_->size();
++id)` — hard-codes the bound at 22, EXCLUDING item 22 (Shipyard) and 23..38
from AI scoring FOREVER. No doc cites the 22; the comment only cites the
id==5 skip (0x3f52d shape). Player branch uses kBuildOrder which DOES
contain "Shipyard" (campaign.cpp:30), so players get yards and AIs never
do — exactly the measured asymmetry (player launches 5-37, AI 0).
This is the ROOT CAUSE candidate. Still owed: (i) confirm [0x73e3c] word =
39 (or the scenario item count); (ii) corpus admissibility — t202 AI item
lists must show item 22 actually built by AI colonies; (iii) downstream:
even with a yard, does expansionPhase launch colony ships for AI (read
1580-1700); (iv) fix + pins + mutation + 600t witness.

### S2 S1 REFUTED BY BANKED LAW — the bound 22 is FAITHFUL; the gap is the UNMODELLED pre-scorer FUN_0003f758
- income-law.md T271 item 3 [banked, verified disasm]: the scorer loop
  excludes every row >= [0x73e3c]==22 (live-measured 22 4/4 full captures,
  OQ-014 CLOSED — do NOT re-litigate). So the VENDOR scorer also never buys
  item 22. Rewrite id<22 matches the vendor. S1 as stated is WRONG.
- Corpus admissibility is ALREADY banked the other way: income-law.md item
  8 — "corpus AI orbital items ARE live (22:1621, 26:2743, 28:2281 active)";
  the AI DOES get item 22 (Shipyard) in the original — via another channel.
- THE CHANNEL [verified disasm this session, work/ai_3f758_disasm.txt]:
  FUN_0003f758, sole caller 0x3f159 (scripts/tPF6b_callscan.py: exactly one
  E8 site), invoked at the TOP of selector FUN_0003f130 right after the
  IND<=0 early-exit, BEFORE the demolish channels. Return 1 or 2 -> caller
  0x3f15f cmp eax,1... (return 2 falls through; queue already set).
  BRANCH 1 (0x3f766..0x3f806) — THE SHIPYARD CHANNEL:
    0x3f766 call 0x3958c(planet, 0x16)  # item 22 Shipyard queue-absent
          test (eax & 0xffff)==0xffff; != -> skip branch
    0x3f784 IND=[p+0x44]; IND>=4 -> skip vacancy check;
          else vac = [p+0x1c]-[p+0x20]; vac>=5 -> skip branch (to 0x3f80b)
    0x3f7a0 turn=[ds:0x12e10]; turn>0xaa -> continue;
          else require BYTE3(ds:0x13bc1)==2 else skip branch
    0x3f7b9 tech idx = BYTE ds:0x741b5; research row idx*75 @0x7478b,
          BYTE3(row) tested against 1<<BYTE[ctx] -> must be RESEARCHED
    0x3f7eb call 0x38818(planet, ebx=0, edx=0x16) -> QUEUE SHIPYARD; ret 2
  Branches 2-5 (0x3f80b..0x3fc42): item 0x17 Ship rescue leg (0x39a9c
  predicate + non-local/netplay gate); item 0x19 Orbital Cloaker (IND>20,
  owner%2==0, rng%100<3, [p+0x1e]>2); item 0x18 Orbital Docks (IND>25,
  owner%3!=0, rng%100<2); orbital template tail {pool 0x89360} at 0x3f9aa
  (banked NOT-modelled doctrine gap, income-law T271 item 8).
- Rewrite campaign.cpp greps ZERO for 3f758: the whole pre-scorer is
  unmodelled. CONSEQUENCE: no AI planet ever queues a Shipyard (scorer
  bound 22 excludes it; kBuildOrder is the PLAYER branch only), so
  expansionPhase hasYard gate (ships.md S5/S1) never passes for AI, so 0
  launches, so every AI sits at 1 star, so event08/09 leg B is dead.
  ROOT CAUSE = missing FUN_0003f758 branch 1.
- Open operands to measure from the EXISTING save corpus (ds segment maps at
  Memory-blob offset 0x82bb0 + ds, per STATE t30x census law /
  r1_slot.read_slot): BYTE ds:0x741b5 (which tech gates the yard?), BYTE3
  ds:0x13bc1 (early-game gate byte), and the 0x39a9c predicate shape.

### S3 CENSUS MEASUREMENT (scripts/r3f758_globals_census.py, 2108/2108 in-game saves, work/r3f758_census.out)
- BYTE ds:0x741b5 == 0 in 2108/2108 -> the gate tech is restree ROW 0 =
  "Orbital Structures" (the branch tests the owner's research mask BYTE3 of
  dword 0x7478b+75*idx, t105 law). Thematically exact for an orbital yard.
- BYTE ds:0x13bc4 (gov) == 1 in 2108/2108 -> the turn<=170 path requires
  gov==2, DEAD in the shipped scenario: the channel fires only from
  turn 171 on (0x3f7a0 cmp 0xaa).
- Item-22 ownership census over the corpus: AI-owned planets holding a
  Shipyard 45,052 rows vs player 11,357; FIRST AI yard at t=473 (playcap
  production run, owner 3 Mukwonago I) — > 170 ✓. The vendor AI acquires
  yards; the rewrite AI never does. ROOT CAUSE + FIX LAW CONFIRMED.
- Branch-1 verbatim law for the port (AI-only — the whole selector is
  excluded for the human player per t341): selector turn, queue empty,
  (a) no Shipyard in the slot array (0x3958c(22)==0xffff, 0x3f766..0x3f77c);
  (b) IND>=4 OR (IND<4 and empty-non-rock-non-barren vacancy <5)
  (0x3f784..0x3f79e); (c) turn>170 OR gov==2; (d) owner researched tech row
  ds:0x741b5 (measured 0); (e) writer gates (free pop >= UPOP 1). Effect:
  queue Shipyard, CONSUME the selector turn (0x38818 -> return 1 -> caller
  0x3f162 ret). Even a placement failure consumes the turn (0x3875c 0xffff
  still returns 1) — rewrite models queue at completion time, same shape.
- Branches 2-5 (Ship rescue 0x17, Orbital Cloaker 0x19, Orbital Docks 0x18,
  orbital tail {28,29,30,0,26} @0x89360 verbatim) stay OUT of scope this
  task (tail already banked NOT-modelled, income-law T271 item 8; the docks/
  cloaker legs are rnd-gated 2-3% and not launch-relevant). Recorded here
  as the complete shape of FUN_0003f758 for a future row.

### S4 LIVE WITNESS (restored binary, headless, --campaign)
- 600t x seeds 2/13/23/777: AI colonisation events 15/16/16/13 (player 2/3/4/6);
  first AI colony at t290 (seed 2, owner 5 Philadelphia) — after the t171
  gate as the law predicts. BEFORE this fix: 0 AI launches / 0 AI colonies.
- 1600t x seeds 2/23/42/13: LEG B IS NOW REACHABLE LIVE — event08 "An
  unidentified ship has entered ... They seem to be contacting us." fires
  on seeds 2 and 13; event09 "A hostile ship belonging to the ..." fires on
  seeds 2 and 23 (the tFIRSTCONTACT unit-pinned strings, now witnessed in
  play — the D34 receive-half story the loop could never produce before).
- Consequence chain CONFIRMED end-to-end: yard channel -> AI launches ->
  alien arrivals -> event08/09 live.

### S5 MUTATIONS + POST-FIX VICTORY CENSUS (the honest negative)
- scripts/tAIl_mutate.sh M1-M7 ALL CAUGHT (gate A / IND bound / vacancy
  bound / turn gate / research gate / channel effect / row-0 row-move);
  restore md5 ad1fc7c4, after-restore suite 653/0/0.
- TRAP: editing campaign.cpp (comment fix) WHILE the sweep ran -> the
  sweep's EXIT restore reverted it (its backup predated the edit). Fix
  re-applied after the sweep, suite re-run green. LAW: never edit the
  mutated file mid-sweep.
- Post-fix headless victory census (21 seeds, budgets up to 4000t):
  ZERO 'VICTORY Control'; Extinct on most seeds t366..t1601; seeds 3/5/31
  UNRESOLVED past 4000t with star counts frozen from ~t1000 (seed 3: 7
  player stars, ai 6 2 14 12 2 7 at t1000..t4000). Early wars: seed 23
  declares-of-war at t143/185/250/299 with no port-namable grievance.
  Neither half adjudicated this iteration -> queued tAI-AGGRESSION (war
  law vs chooser corpus rows; freeze-tail gate hunt). gate.sh 3l amended
  honestly (victory-existence grep, rationale inline); record_playthrough
  notes + Run-B title corrected; PLAYTHROUGH regenerated from the final
  binary (run A seed 2024 Extinct t604, run B seed 23 Extinct t497).
