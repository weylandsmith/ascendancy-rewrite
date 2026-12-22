# tP9-RSHOVERETA — "no research time on hover" (Playtest-9 Q9)

Assigned by docs/STATE.md NEXT ACTION 2026-12-21. Row: OQ-P9-RSHOVERETA
(docs/re/_wip_tP9RULING1.md "RESEARCH HOVER ETA" section). User report: the
port gives no research time when hovering the research-tree circles.

## Method (per the assignment)
1. PORT-RUN REPRO first (run the built binary under Xvfb, hover a node, read
   the pane) BEFORE assigning a fix.
2. Then settle the vendor law from LIVE save bytes (tNOTATION-1 notation law —
   never read data immediates out of work/ascend_restored.bin) for the pane's
   days-line leg 0x488f4..0x489b5 and its gate.

## Prior law this rides (do NOT re-derive)
- docs/re/_wip_t631RSART.md F2: PANE ROW = hover word[win+0x9db] if != 0xffff
  else the studied row word[0x2b8492+race*2]; the 'Current Project:' header and
  the days line are drawn ONLY when pane row == studied row (0x486ab
  cmp/jne 0x4871e skips them); the ART draws in both cases.
- docs/re/_wip_t631RSHOVER.md F1/F1b: the hover trigger is the WM mouse router
  0x56890 posting msg 7/8/6; handler 0x47614 arms; 0x47478 re-hits the
  projected table from the mouse words.
- Port sites: researchview.cpp:89 researchDaysLine ("(%d day%s)", port-default
  ETA = ceil(remaining / last-turn rate), rate<=0 -> 0, labelled unmeasured);
  ui.cpp:6293 paneRow, ui.cpp:6346-6352 the days draw gated on
  `paneRow == queued`.

## FINDINGS

### F1 HARNESS FACTS FROM THE REPRO ATTEMPTS (scripts/tP9RSHOVERETA_shot.sh)
- The hover-true input instrument is `tools/xsend <title> warp x y` (xsend.c
  `is_warp`: XSetInputFocus + XWarpPointer, NO button events; SDL re-reads the
  pointer — synthetic MotionNotify is rejected, xsend.c header). The LEGACY
  positional form `xsend title x y` is a CLICK.
- v1 trap (measured, not assumed): v1's first park was 40,460 — the t419
  corner "Exit <ESC>" popup. The click quit the app
  (`ui quit cause=sdl-window-close turn=0`) before the research screen was
  ever reached. v2 parks avoid corners and warps only.
- Boot flow that reaches research headless (t412 precedent, re-verified):
  FRESHGAME 318,295 -> BEGIN NEW GAME 566,422 -> dismiss intro 320,450 ->
  rail RESEARCH 553,223; log line `ui screen map -> Research (RESEARCH)`.

### F2 THE PORT'S HOVER WORD WORKS (repro run 1, seed 5, app.log)
After entering the research screen the port logged
`ui research center 0 64 240 available`, `ui research fill 2/6/0`, then
`hover 6, -1, 6, -1, 2, -1, 2, -1` from the first warp probes. So the
assignment's "if it never draws, trace the hover predicate chain" branch is
REFUTED for the hover word itself — the motion leg (ui.cpp:1631-1646) fires
and resSel tracks the cursor.

### F3 THE DEFECT IS THE DAYS-LINE GATE + THE ZERO-RATE READING
Port ui.cpp:6293 `paneRow = resSel >= 0 ? resSel : queued`, and the days line
at ui.cpp:6346-6353 draws ONLY under `paneRow == queued`;
researchview.cpp:89 researchDaysLine returns "(0 days)" whenever
rateLastTurn <= 0 (labelled PORT DEFAULT, vendor rate law unmeasured).
Consequences: (a) with no project queued (fresh campaign — the state a player
first hovers in), hovering any disk shows art+name+Allows and NO time line at
all; (b) with a project queued but a zero last-turn rate (turn 0, before any
income accrues), the pane reads "(0 days)" — an invented reading.
The vendor law (_wip_t631RSART.md F4 step 6, live bytes 0x488f4..0x489b5):
progress = 0x46de0(0x2b6744, race); days = 0x47010(studied, word[row+0x3e]);
when 0x47010 returns 0xffff the text is static #123 '(No Progress)', ELSE
sprintf #124 '(%d day%s)'. The vendor NEVER prints "(0 days)" for a stalled
project — it prints '(No Progress)'. NOTE the vendor gate F2 (0x486ab
cmp/jne 0x4871e) skips header+days when pane row != studied row: the vendor
ALSO shows no days line on a pure hover of an unstudied row. So the user's
complaint maps to (b) + whatever 0x47010's real rate law is, and to the
'(No Progress)' case the port never renders.
Settling 0x47010 from LIVE save bytes (notation law tNOTATION-1) closes both
halves: the 0xffff sentinel law and the ETA formula researchview.cpp:89
labels unmeasured.

### F4 THE VENDOR PANE'S DAYS LINE IS NOT GATED ON THE STUDIED ROW (LIVE BYTES)
Decoded from save 49.sav (H=0x88, P0=0x1bf450) with
scripts/tP9RSHOVERETA_decode.py; every address below is a runtime code offset
in that save's own bytes.

PANE ROW SELECTOR 0x4862b..0x4866e (confirms _wip_t631RSART F2):
  0x4862b eax = word[esp+0x134] (studied row); 0xffff -> keep 0; else
  pane row := studied (0x48641). 0x4864a eax = word[ebp+0x9db] (HOVER row);
  != 0xffff OVERRIDES pane row (0x48658). 0x4866e pane row 0xffff -> 0x48dc4
  (no pane at all).

THE TWO GATES ARE DIFFERENT (this is the defect):
  0x486ab `cmp ax, bx` (pane row vs studied row) `jne 0x4871e` — skips ONLY
    the 'Current Project:' header (+ its y computation 0x486c0..0x486e6).
  0x4871e ART, 0x48876 NAME — run for BOTH cases.
  0x488ec `test edx, eax / jne 0x489ba` — the OWNED-bit test
    (dword[row*75 + 0x2b678b] >> 0x18, bit (1<<race); the SAME dword/bit the
    study-commit arm 0x47dd3..0x47de5 uses to refuse studying an owned row).
    OWNED -> jump past the days line to the Allows section 0x489ba.
    NOT owned -> fall through to the days line 0x488f4.
  So the vendor draws the days line for ANY UNOWNED pane row — including a row
  that is merely HOVERED and never queued. The port gates the line on
  `paneRow == queued` (ui.cpp:6346), so hovering an unqueued circle shows no
  time at all. THAT IS THE USER'S Q9 DEFECT, root-caused.
  (D46 roles: TRIGGER = the hover msgs 7/8 -> 0x47478 hover word, measured in
  _wip_t631RSHOVER F1/F1b and already ported; PREDICATE = 0x488ec owned-bit
  test; effect = PRESENTATION only, no state mutation on this path.)

### F5 THE DAYS-LINE LEG 0x488f4..0x489b5, LIVE-BYTE DECODE
  0x488f4..0x488fd  eax = 0x46de0(race)                 -> RATE (F6)
  0x48902..0x48914  edx = word[0x2b84a0 + race*2]       -> PROGRESS
  0x4891a           ecx = word[esi + 0x2b6782], esi = row*75 (0x488ae..0x488b7
                    = row*80-row*5) -> record+0x3e = the OQ-013 RUNTIME COST
  0x48921           ebx = eax (rate); 0x48923 eax = ecx (cost)
  0x48925           call 0x47010  (eax=cost, ebx=rate, edx=progress) -> eax=days
  0x4892c           cmp eax, 0xffff; je -> static #123 "(No Progress)"
                    (0x48933 mov eax,0x7b; copy loop 0x48944)
  0x4895f           cmp eax,1 -> %s selector: 1 -> #28 "" else #29 "s"
  0x48977           sprintf #124 "(%d day%s)" (0x76c79)
  0x4898f..0x489b5  drawn through the same text fn 0x2fb38 as the rest.
  static.txt ids verified against extracted/ascend00/static.txt by "// N"
  comment index: 28 "" / 29 "s" / 122 "Current Project:" / 123 "(No Progress)"
  / 124 "(%d day%s)" / 125 "Allows" (file lines 328..338).

### F6 FUN_00047010 (THE SHARED DAYS LAW) — LIVE DECODE 0x47010..0x47034
  push ecx; ecx=eax(cost); eax=0xffff
  test ebx,ebx (rate); jle -> eax stays 0xffff          RATE<=0 => NO PROGRESS
  ecx -= edx (cost - progress); edx = ecx-1; eax = edx; sar edx,0x1f;
  idiv ebx; inc eax                                     = ceil((cost-prog)/rate)
  0x47029 cmp eax,1; jge keep; else eax=1               CLAMP >= 1
  ret
Identical shape to the planet-project-box reading already banked at
docs/re/planets-ui.md:917-924 (same function, IND<=0 -> 0xffff, ceil, clamp 1)
— cross-confirmed, so the law is now cited for BOTH call sites.

### F7 THE RATE LAW FUN_00046de0 — LIVE DECODE 0x46de0..0x46e83
eax ARG IS IGNORED (0x46de8 overwrites eax before any read; edx=cl=race is the
only argument). Bounds-check race vs word[0x255b96]>>16 (race-count guard,
0x2a428 abort if out of range). Then over the planet table (base 0x26d057 =
the Vega I grid base banked at _wip_tSYSSCR8:985, stride 0x7b=123, count
dword[0x27c091]>>16):
  0x46e2f bl = byte[rec+0x57]  (the OWNER byte, planets-ui.md:644)
  0x46e32 match vs race index; 0x46e3c bx = word[rec+0x46] (RES/day,
        planets-ui.md:71) accumulated into the sum.
  0x46e4c sum==0 -> return 0.
  0x46e50..0x46e75 else eax = TRUNC((sum + 1) ^ 0.85):
        lea eax,[ebx+1]; pushes 0x3feb3333:0x33333333 = double 0.85
        (struct-unpack verified); fild (sum+1); call 0x78a90 -> 0x78954 (the
        Borland x87 pow, SAME call shape as the tRS-V2w apply law 0x46bdb —
        base (sum+1), exponent 0.85); 0x76e08 sets the FPU control word RC
        bits 11:10 = 0b11 = TOWARD ZERO (frndint) then fistp — TRUNC, not
        round (0x76e08 is the SAME helper the apply law uses, whose
        truncate semantics are already pinned by researchProgressAdd).
So the vendor's DISPLAY RATE = TRUNC((RESsum+1)^0.85), 0 when the sum is 0 —
IDENTICAL in shape to the per-turn APPLY law researchProgressAdd(bucket)
(campaign.cpp:65, tRS-V2w cited): the rate shown IS the per-turn progress add.
NO freeloader leg in 0x46de0 (the +1 gov==2 leg 0x46b5b..0x46b77 exists only
in the bucket builder 0x46aec; freeloader is DEAD in the shipped scenario,
gov byte measured 1 in 20/20 saves — combat.md S278).
THE PORT BUG, PRECISELY: techRate_[o] stores the RAW BUCKET res[o] BEFORE the
^0.85 transform (campaign.cpp:2851 "display-only ETA denominator"), and
researchDaysLine divides remaining by THAT. The vendor divides by
TRUNC((sum+1)^0.85) computed LIVE at paint time (0x46de0 called from the paint
leg 0x488f6) — e.g. bucket 10: port divides by 10, vendor by trunc(11^0.85)=7.
And at turn 0 (no researchPhase run yet) techRate_ is 0 -> the port prints
"(0 days)"; the vendor computes the rate from the planet table regardless and
shows a real day count (or "(No Progress)" only when the RES sum is 0).
PROGRESS is word[0x2b84a0 + race*2] (0x4890a), per-race, independent of the
pane row — the port's techProgressFor(owner) is its pinned analog (tRS-V2w).
Both call sites share 0x46de0: the pane (0x488f6) AND the planet-indicator
popup (_wip_tPLB2.md:83 cites "0x47010(0x46de0(0x74744, race) leg ...)" for
the PlRes popup) — so indpopups.cpp countdownDays' rate operand
(techRateFor, "the t408 read pair") gets the SAME fix.

### F9 FUN_00047010 EXACT INTEGER SHAPE (for the port rewrite)
eax=cost, ebx=rate, edx=progress (0x48902..0x48925 call setup):
  rate <= 0            -> eax = 0xffff -> caller prints static #123
  else rem = cost - progress; eax = (rem-1) idiv rate (SIGN-EXTENDED via
  sar edx,0x1f — C++11 integer division truncates toward zero, SAME);
  eax += 1; then 0x47029 clamps eax >= 1. So days = max(1, (rem-1)/rate + 1)
  with C++ truncation; rem<=0 still yields >= 1 — the vendor NEVER shows
  "(0 days)". Plural: 0x4895f cmp eax,1 -> id 0x1c "" else 0x1d "s"
  (static.txt: 28 "" / 29 "s" — verified by "// N" comment index).

### F10 LIVE-RAM CROSS-CHECK OF THE FULL LAW CHAIN (save ring, 2026-12-21)
The whole chain 0x46de0 + 0x47010 applied to LIVE vendor RAM (work/r1/playcap/
save/*.sav, data-index law guest-linear A -> mem[A+H], H from the BDA scan;
index law verified by the race name "Minion" at 0x2b6590+H and nplanets=145):
race 0 owns 80 of 145 planets, SUM word[rec+0x46] = 520 -> rate =
TRUNC((520+1)^0.85) = 203; studied row 59, cost word[59*75+0x3c] = 11760
(= 120 x 98, consistent with the OQ-013 runtime-cost law row65 300->33000
scaling), progress word[0x2b84a0] = 4279 -> days = (11760-4279-1)/203 + 1 =
37. HONEST SCOPE: the 20 ring saves are 20 DISTINCT files (distinct DS md5)
but ONE game turn (identical studied/progress words — the ring snapshotted
inside a single turn), so this is ONE live state sampled 20x, not 20
independent witnesses. No vendor SCREEN witness of "37" exists (the Dec-19
rig is dead); this is the law applied to live state, not an observed render.

### F11 PORT FIX SHIPPED + SCREEN WITNESS (this iteration)
Three code changes, all cited to F4-F9 above:
 1. researchview.cpp researchDaysLine -> FUN_00047010 VERBATIM: rate<=0 ->
    "(No Progress)" (static #123, the 0xffff arm), else max(1,(rem-1)/rate+1);
    the old "(0 days)" port default is GONE (the vendor never renders it).
    researchview.h signature double,double -> int,int.
 2. campaign.{h,cpp} researchRateForDisplay(owner) + pure law fn
    researchRateFromResSum(resSum) = TRUNC((sum+1)^0.85), 0 when sum<=0
    (FUN_00046de0); sums storedResFor (the +0x46 analog) over owner's stars.
    The pane and the PlRes indicator popup (indpopups.cpp) both switch from
    the t408 techRate_ bucket to this live law. techRate_ stays as saved
    state (camsave round-trips it) but no display consumes it.
 3. ui.cpp pane gate: days line now draws for EVERY UNOWNED pane row
    (vendor gate 0x488ec = the row owned-bit), not only paneRow==queued; the
    'Current Project:' header keeps its paneRow==queued gate (0x486ab).
WITNESS (scripts/tP9RSHOVERETA_shot.sh run 3, /tmp/rshovereta3/, port build
post-fix, seed 5 fresh campaign, warp-hover per F1):
  hit_1_row6_at_400_240.png — hovering UNQUEUED row 6 (Xenobiology) now shows
    "(No Progress)" under the name (pre-fix: NO line at all). Fresh turn-0
    empire RESsum=0 -> rate 0 -> the 0xffff arm: exactly what the vendor
    prints when the empire has no RES income (F5/F6).
  02_queued.png — queued row 2 pane now reads "Current Project: / Tonklin
    Diary / (No Progress) / Allows / ..." (pre-fix: "(0 days)").
RESIDUAL (honest): the "(N days)" branch with rate>0 is pinned by unit test
(researchview_days_line_t408 + researchview_rate_law_tP9rshovereta, suite
1092/0) and cross-checked against live RAM (F10), but has no PORT-SCREEN
witness yet (the seed-5 turn-0 state has rate 0; a mid-game witness rides the
next rig run). The fresh-game "(No Progress)" itself follows from the port's
pinned RES-channel law (home RES 0 at turn 0, tRS-V2w note) + the vendor
rate<=0 arm — no fresh-VENDOR-game screen witness exists either (rig dead);
the live ring state (RESsum 520) shows the law producing a real day count.

### F12 MUTATION TESTS (law pins earn their keep)
- Clamp removal (researchview.cpp `if (d < 1) d = 1` deleted): the FIRST pin
  set SURVIVED (honest negative: (rem-1)/rate+1 with rem>=-rate never goes
  below 1, so the clamp arm was unpinned). Pin strengthened with rem=-15/-10
  rate=10 (C++ truncation gives 0 pre-clamp); re-mutation then FAILS 2 checks
  (test line 191 + the -10 case) — clamp pinned.
- Rate-law mutation (researchRateFromResSum -> resSum+1, i.e. the old
  raw-bucket reading): FAILS 5 checks in researchview_rate_law_tP9rshovereta.
- Restored: suite 1092 tests, 0 failed; gate ALL CHECKS PASS (milestone 6).

### F8 THE PORT REPRO WITNESS (scripts/tP9RSHOVERETA_shot.sh run 2)
Fresh campaign seed 5 -> rail RESEARCH. Warp-only probe grid (xsend `warp`);
hover-positive parks logged at (400,240) row 6 and (240,330)/(240,360) row 2;
the click at the last hover park queued row 2 ("ui research study Tonklin
Diary"). Screenshots in /tmp/rshovereta2/:
  hit_1_row6_at_400_240.png  hover-only on an UNOWNED, UNQUEUED row: pane
      shows art+ring+name+Allows, NO time line (the defect).
  02_queued.png               after queueing row 2: pane reads
      "Current Project: / Tonklin Diary / (0 days) / Allows / ..." — the
      invented "(0 days)" reading F3 predicted (turn 0, rate 0; the vendor
      prints "(No Progress)" here).
  03_hover_studied.png / 04_hover_offdisk.png identical pane (13117 non-black
      pane px each) — consistent with the gate being `queued`, not hover.

