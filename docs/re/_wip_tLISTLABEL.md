# tLISTLABEL-1 — build-list failure attribution + stale pending indicator
Steering D36 (2026-11-28). User evidence (docs/DECISIONS.md D36, verbatim):
free population at day 50, yet EVERY list row read "(no free population)", and
the top-right project indicator still said "Factory" after completion.

## L0 — THE VENDOR ROW-RENDERING LAW (measured this iteration)

### L0.1 Pixel witness (pre-existing capture, first time read for this question)
`scratchpad/original-planet-screen-build-list.png` (vendor planet screen, list
open, 4 rows visible). Transcribed this iteration:

    row 0  "Factory"     (carries the selection band — cursor is on it)
    row 1  "Agridlot"
    row 2  "Laboratory"
    row 3  "Outpost"

* NO row carries ANY parenthetical suffix. No "(no free population)". No
  cost column, no days, no annotation of any kind: name only.
* All four rows render in the SAME text colour. The hovered/selected row
  differs ONLY by the full-width teal band behind it — the TEXT does not
  dim, and no row is greyed out.
* The Current Project panel (top right) reads "No Project" in this frame,
  i.e. an EMPTY queue coexists with a list of 4 orderable rows.

### L0.2 Static corroboration (cited, pre-existing banked law)
The vendor PLANLIST fill is msg-0x33 handler `0x3b6f3` inside `fn 0x3aa0a`
(docs/re/_wip_tPF6b.md P4/P5/P7, bytes banked there):
  loop ecx 0..0x26, unconditional skip of item 5 (`0x3b76a je`), append row iff
  checker `0x3830c(item, cell=word[widget+0xae])` returns nonzero.
The checker is the FULL orderability predicate, and `0x3b6f3` writes ONLY
  `byte[edi+0xb2] := item; dword[edi+0xb3] := 0;`  (stride 5)
— an ITEM INDEX plus a zero u32. The fill loop has no string-building, no
format call, no per-row text path at all: there is nowhere in the fill to put a
reason suffix. [verified from the banked disassembly of 0x3b75e..0x3b7c0]
PLBUILD's SENDPARAM1 == 1 (windows.txt ln1615) forces cell := 0xffff before the
loop, so cell legs are inert (`0x3843a` jae bypass) and the row set is
  item in [0,0x27) AND item != 5 AND REQUIRES AND FREEPOP   (tPF-6b P7)

### L0.3 THE DERIVED LAW (the answer to "does the vendor show a suffix, and
### per-which-gate?") — it shows NO suffix for ANY gate:
  * REQUIRES-fail  -> row ABSENT (checker LEG-A `0x3835d` fails -> not appended)
  * FREE-POP-fail  -> row ABSENT (checker LEG-B `0x383b3` fails -> not appended)
  * placement-fail -> inert at list time (cell forced to -1 by SENDPARAM1);
                      refused at the TILE-CLICK leg (tPL-B1b, already in port)
  * QUEUE-BUSY     -> rows still shown UNCHANGED. Pending is NOT a checker leg:
                      the queue-empty gate `0x388e2` lives in the ORDER command
                      `fn 0x38840` cmd0, not in `0x3830c`. A queued planet's
                      list therefore still lists everything REQUIRES+FREEPOP
                      permits, and the refusal happens at the click, SILENTLY:
                      "reject stores NOTHING (silent, SOUNDCHANNEL 0)"
                      (docs/re/planets-ui.md:355-357, r331_disasm verbatim).
=> A per-row reason suffix has NO vendor counterpart in any gate class. The
   port's `ok ? "" : "  (no free population)"` (ui.cpp:3095-3097) is invented
   chrome, and the `ok ? kText : kDim` colour split (ui.cpp:3100) contradicts
   L0.1 (uniform text colour, only the band marks the row).

## L1 — ROOT CAUSE OF THE USER'S SYMPTOM (one defect, not two)
The port ALREADY applies the vendor's list-membership law in
`projectOptionsFor` (rewrite/src/ui/planetview.cpp:75-128: skip 5, REQUIRES,
freePop >= UPOP, ship leg, optional armed-cell leg). It THEN paints each row
with `ok = projectOrderable(camp, planetStar, opts[oi].item)` (ui.cpp:3033) and
appends "(no free population)" whenever that is false (ui.cpp:3095-3097).
`projectOrderable` (planetview.cpp:130-140) is the ORDER gate, three legs:
  1. `inOrderDomain(item)`            0x388ec  — cannot fire: every listed row
                                                comes from the same domain.
  2. `pendingItemFor(star) >= 0`      0x388e2  — QUEUE BUSY.
  3. `freePop < pi->upop`             0x388f7  — cannot fire: the list already
                                                filtered on the IDENTICAL
                                                expression (planetview.cpp:
                                                99-100 vs 137).
=> For a row that is IN the list, the ONLY reachable failure of `projectOrderable`
   is leg 2, the QUEUE-BUSY leg. So the port prints "(no free population)" on
   every row if and only if the planet has a pending project — which is exactly
   what the second symptom (indicator still reading "Factory") says is true.
   ONE cause, both symptoms: a busy queue, labelled as a pop shortage.
   The label is a 100% misattribution in the only case the user could hit.

## L2 — STATUS OF THE "STALE PENDING" HALF (measured, see L3)
Claimed defect (D36): "indicator still said Factory AFTER completion".
Two candidate mechanisms to separate: (i) a star-key mismatch or a
non-clearing completion path, vs (ii) the build genuinely had not completed at
day 50 and the indicator was CORRECT while the label was wrong.
MEASURED (scripts/tLISTLABEL_witness.py, this iteration): see L3 for numbers.

## L3 — MEASURED WITNESS (rewrite/tests/test_listlabel_tll1.cpp, 5 pins,
## suite 658/0 fail). Printed numbers are from real execution:
  P1 queue_busy_fails_every_listed_row_via_the_queue_leg_only:
     pop=30 freePop=30 rows=5 orderable=0 pending=Factory
     => with free population PRESENT and a queue PENDING, the pre-fix paint
     input (projectOrderable) is false for ALL 5 listed rows while the pop leg
     is TRUE for all 5. The queue leg 0x388e2 is the ONLY reachable failure, so
     the string "(no free population)" was 100% misattributed. D36 reproduced
     from state, not narrated.
  P2 list_membership_is_invariant_to_a_pending_project: arming a queue changes
     the row set in NEITHER size NOR order (vendor: 0x388e2 is not a checker leg).
  P3 row_label_is_the_bare_name_for_every_gate: projectRowLabel(name)==name for
     every row, idle and queued, and no label ever contains '(' ; plus the
     absence half — with pop 0 the pop-gated rows LEAVE the list, so a row on
     screen is by construction pop-legal and a reason string could only lie.
  P4 indicator_key_matches_the_queue_key_and_completion_clears: the status row
     key for the planet carries the SAME star id the queue lives on (statusPlanets
     row.star == the ordered star, pending read back through the key) => the
     "star-key mismatch" hypothesis for the stale indicator is REFUTED; and
     completion clears pendingItem (cost=30, turns_to_complete=30, indicator ->
     "No Project"). statusLine2NoProject never contains a built item's name.
  P5 rate witness on the fresh seed-2024 home world: star=42 pop=2 freePop=1
     item0(Factory) cost=30 IND/turn=1 -> turns_to_complete=30.

## L4 — THE COHERENT STORY FOR THE USER'S DAY-50 FRAME (one state, not two bugs)
At the user's frame the planet was QUEUE-BUSY (Factory still building). That one
state produces BOTH reported symptoms:
  * indicator "Factory" = CORRECT (the build had not completed; the port clears
    pendingItem on the paying tick, P4).
  * list locked = CORRECT membership-wise? NO — the rows are correctly listed;
    what was wrong is that each row was ANNOTATED with a reason the engine had
    not evaluated. The label was the only defect.
  * "shows a free population" is the port's pop readout (pop vs cap pips), which
    is NOT the build budget. The vendor's own budget word +0x4c INCLUDES the
    pending item's UPOP (docs/re/_wip_tBUILDLOCK.md: used==activeU+UPOP(pending)
    280/280 corpus records, 240/280 with used==pop during a build), so the vendor
    shows its colonies at FREE-POP ZERO while building. The port's usedPopFor
    counts ACTIVE items only, which is why its list math is right (the addback
    nets out) and why its pop display can read "free" during a build.
  OPEN RESIDUE (named, not closed): whether the PLPOP readout should include the
  pending item's UPOP (vendor +0x4c shape) so the panel cannot read "free" while
  the queue is busy. Needs a per-turn pixel/word witness on the vendor pop panel;
  NOT part of the label law. tGROW-1 remains the gate on the growth cadence.

## L5 — WHAT SHIPPED
  * rewrite/src/ui/planetview.h: projectRowLabel() — the row-label law in ONE
    place (bare name), with the 0x3b6f3 fill citation and the pixel witness.
    projectOrderable's header comment no longer invites a grey/report use.
  * rewrite/src/ui/ui.cpp ~3030: the per-row projectOrderable read is GONE;
    ~3096: the suffix snprintf and the kText/kDim split are GONE — rows draw
    projectRowLabel(name) in kText uniformly (band = selection only).
  * Click legs (ui.cpp:1206/1284/1303) were ALREADY correct: they refuse via
    orderProject silently, matching the vendor's silent 0x388e2/0x388f7 reject.
  * scripts/tLL1_mutate.sh: 5 mutants (M1 suffix restored, M2 membership made
    queue-sensitive, M3 free-pop leg removed, M4 REQUIRES leg removed, M5
    item-5 skip removed). RESULT 5/5 CAUGHT against the 659-test suite:
  M1 15 failures, M2 3, M3 40, M4 2, M5 2; restore md5-verified. Two harness
  traps hit and fixed in the script (full text in its header + the LANDED
  block): a snapshot taken after a killed sweep is POISONED (it restored a
  mutant with a valid md5), and deciding caught/survived by grepping
  "^    FAIL " UNDER-reports, because the harness prints the test name without
  a newline before FAIL — M2 was caught and an anchored sweep called it
  SURVIVED. Read the suite summary line instead.

## L6 — WHY THE MISLABEL WAS NEAR-PERMANENT (P6, measured this iteration)
pin player_planet_queue_is_auto_kept_busy_tLISTLABEL1, printed:
   player star=42 busy 41/60 turns (pop=3 items=2)
The rewrite's build selector AUTO-QUEUES the PLAYER's planets
(campaign.cpp:1396 `if (!aiPick)` over kBuildOrder). That is a DOCUMENTED PORT
DEFAULT, not vendor law: FUN_0003ea54 gates the LOCAL race's planets on
[p+0x5a]!=0 (all owned planets read 0), and 144,302 pending owner-0 corpus rows
across 3,324 saves show ZERO complete-then-requeue transitions (income-law.md
S-T341/S-T342, cited in campaign.cpp's own comment). So the port keeps a human
queue busy on 41 of 60 early turns, and the pre-fix label was therefore wrong on
most turns of an ordinary game — the user did not need an unusual state to hit
it, and "shows a free population" (pop panel) coexisted with a locked,
mislabelled list as the NORMAL condition.
RESIDUE, NOT DECIDED HERE: whether the player auto-queue should be removed to
match the vendor (it is the reason a human ever sees a busy queue without
ordering). It is a product/UX ruling with a real gameplay consequence (remove it
and a player who does nothing builds nothing), so it goes to the user rather
than being silently changed. tLISTLABEL-1's own scope — the label law — is
closed regardless: with or without the auto-queue, a busy queue must never be
reported as a pop shortage.
