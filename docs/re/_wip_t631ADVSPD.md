# t631-ADVSPD — continuous advance too slow (user notes General-5)

TASK (STATE.md NEXT 2026-12-17): the port's continuous-advance cadence feels
slower than the original's turn pump. DERIVE the vendor pace; do NOT fit a
number. EVIDENCE-ROLE LAW D46 applies: TRIGGER = the NEXTTURNCONT control
(windows.txt ln556, msg 8, ring-A code 8 case 0x55f93 toggles latch
[core+0x24d9c]); PREDICATE = the pump-pass gate at 0x54b79..0x54b96;
RESOLVER = ring-A post code 7 (0x54ba3 call 0x56ad4). The PACE is not in the
predicate at all — it is the RATE of main-loop passes, so this task is about
the loop's own pacing, not about the latch.

## W1 — PORT SIDE, MEASURED (code reading, rewrite/src/ui/ui.cpp)
- ui.cpp:488  `Uint32 nextAuto = autoplay ? SDL_GetTicks() + 250 : 0xFFFFFFFFu;`
- ui.cpp:3155-3158 autoplay pump: `advanceOnce(); nextAuto = SDL_GetTicks()+250`
- ui.cpp:3173-3180 contMode pump (the user-facing continuous advance):
  `contMode && !autoplay && noticeQueue.empty() && SDL_GetTicks() >= nextAuto`
  -> `advanceOnce(); nextAuto = SDL_GetTicks() + 250;`
  => THE PORT ADVANCES EXACTLY ONE GAME TURN PER 250 ms (4 turns/s), and the
  250 is NOT cited anywhere: it is the autoplay-harness cadence that the
  continuous-advance latch inherited (comment ui.cpp:492-494 admits it).
  That is exactly the invented seam D46 forbids. STATUS: the 250 is a PORT
  INVENTION, not a vendor constant.

## W2 — VENDOR PREDICATE IS RATE-FREE (already measured, do not re-derive)
docs/re/_wip_tHALT1.md H4 (raw 0x54b41..0x54ba8) + docs/re/flowmap-eventpopup.md
EP-7: every pass of the frame pump FUN_00054650 that finds latch==-1 AND
ring-B count 0 AND [core+0x489e]==0 posts ring-A code 7 (advance). There is NO
timer term, NO tick counter, NO delay constant anywhere in 0x54b79..0x54ba3
(re-verified raw this session: 0x54b79 cmp [esi+0x24d9c],-1 / 0x54b82 ring-B /
0x54b8f modal / 0x54b98 mov edx,7 / 0x54ba3 call 0x56ad4). So the vendor's
pace == the main-loop pass rate, nothing else.

## W3 — THE VENDOR PREDICATE HAS NO PACE TERM (re-verified raw this session)
`scripts/t399_disasm.py 0x54b79 0x54ba8`: the three predicates (latch
[esi+0x24d9c]==-1, ring-B count 0, [esi+0x489e]==0) then `mov edx,7;
call 0x56ad4`. No timer read, no counter, no delay constant. The whole main
loop 0x20fd4..0x230d8 was disassembled for wait instructions: ZERO hlt, ZERO
int 0x21/0x1a/0x3da waits in the loop body (whole-image byte scan: int 0x1a
occurs 4x, none in the loop; the 0x75fd region hits are the DPMI int stub
table, not waits). The pump call at 0x217b3 runs once per loop pass gated
only by ds:0x660c == -1 (t309 S1.9). => VENDOR LAW: continuous advance rate =
MAIN-LOOP PASS RATE, one command 7 per pass, no cap constant exists in the
payload. The pace is CPU/BLIT bound by design (the draw call 0x55020 ->
0x2f670/0x2fb38 at the loop tail carries the vblank wait).

## W4 — THE PASS RATE IS ALREADY MEASURED, TWICE, INDEPENDENTLY
(a) docs/re/_wip_tPF7.md P6 (tNG-S S30-X5, debugger, run
    dbg-tngh-20261123-103130): cosmos basis azimuth 690 deg / 11.8 s =
    58.5 deg/s with the pump delta 2.0 deg VERBATIM (cam3d.h kRotStepDeg,
    t416 F2) => 29.25 +-0.5 FIRE-LOOP PASSES/s. The fire loop 0x56608 has
    EXACTLY ONE caller, 0x5481e, which lies inside the same pump fn 0x54650
    body that hosts the CONT post at 0x54b79 (sole-caller scan of 0x56608
    this session) — ONE fire-loop pass and ONE CONT post per loop pass, so
    the CONT rate == 29.25 passes/s on this host.
(b) INDEPENDENT WITNESS (this session, scripts not needed — the banked
    vendor corpus): work/r1/playcap/live-timeline.jsonl (the vendor's own
    save ring, watcher cadence constant 10 s per the BLOCKED.md cadence law,
    so every per-window rate below is a LOWER bound inside its window).
    Consecutive-sample turn gains over the whole 485,804-row corpus:
      1254 turns in 9.9 s  (t0->1254, 2026-10-28 23:30 — fresh game, CONT from turn 0)
       346 turns in 9.9 s  (t692->1038, 2026-10-21 23:35)
       324 turns in 9.9 s  (t692->1016, 2026-10-21 14:35)
       322 turns in 10.0 s (t692->1014, 2026-10-20 19:34)
       266 turns in 10.0 s (t692->958,  2026-10-20 10:37)
       209 turns in 10.0 s (t692->901,  2026-10-19 23:18)
       195 turns in 9.9 s  (t692->887,  2026-10-19 15:17)
       169 turns in 7.2 s  (t1086->1255, 2026-11-01 18:42)
       167 turns in 9.9 s  (t1086->1253, 2026-11-11 00:01)
       ... 19 such burst windows total, all from vendor dosbox-x sittings
       (self-play driver left the CONT latch armed); the manual-NEXTTURN
       population is the 959-sample dturn==1/10s cluster (0.1 turns/s) and
       NEVER exceeds dturn 5 in any 10 s window outside the bursts.
    SUSTAINED BURST RATE: 23.5-34.8 turns/s in the mid-game windows
    (t692..t1255), 126 turns/s at turn 0 on an empty map. The decay with
    game size is exactly what a CPU-bound per-pass advance predicts.
    THE BAND 23.5-34.8 CONTAINS 29.25 — (a) and (b) are consistent to ~20%.
=> THE VENDOR'S CONTINUOUS-ADVANCE PACE ON THIS HOST IS ~30 TURNS/s,
MEASURED TWICE BY DISJOINT METHODS (azimuth integration vs save-ring turn
deltas). The rate is NOT a game constant (W3) — it is this host's pass rate —
so the honest port target is the MEASURED PASS PERIOD, not a fitted feel.

## W5 — PORT DEFECT AND FIX
ui.cpp:488/3180 pumped contMode at 250 ms (4 turns/s) — the AUTOPLAY HARNESS
cadence inherited with no citation (ui.cpp:492-494 comment admits it). That is
~7x slow against W4 and is exactly the user's General-5 report. FIX: contMode
leg advances on kContAdvanceTickMs = 34 ms = 1000/29.25 (the W4(a) measured
pass period; the SAME constant tPF7-P6 shipped for the research camera pump
for the same 30x family reason). Autoplay KEEPS 250 ms — it is a harness
instrument, not game law. The predicate side was already correct (tHALT-1)
and is untouched. EVIDENCE-ROLE: TRIGGER = CONT button msg 8 -> ring-A code 8
case 0x55f93 toggle 0x55fc0 (tHALT-1 H3b/L3b); PREDICATE = 0x54b79..0x54b96
three-term gate, NO pace term (W3); RESOLVER = 0x54b98 post code 7 -> case
0x55ecb -> FUN_00024f24 end-of-turn master (aicode.md S1). The rate claim
rests on the two live measurements in W4, not on the resolver's semantics.
RESIDUAL (named, not a seam the port can close): the vendor's pace on 1995
hardware is unrecoverable and machine-dependent by construction; the port
pins the measured-on-this-host pass period. If the user rules it still off,
the constant is one line (kContAdvanceTickMs) — ruling-page candidate only if
the measured value feels wrong in play, NOT needed to close the defect.

## W6 — SHIPPED VALUE AND LIVE WITNESS (final)
Port constant FINAL: kContAdvanceTickMs = 32 (ui.h:122), NOT 34. Rationale:
the port's pump only runs on the 16 ms paint grid (ui.cpp nextPaint), so the
achieved period is the first grid slot at/after the target; 32 = 31.25/s sits
between W4(a) 29.25 and the W4(b) peak 34.8, and 48 (20.8/s) undershoots.
LIVE WITNESS scripts/t631advspd_witness.py PASS: real port under Xvfb, CONT
clicked at (594,67), the app's own "ui cont advance t" lines sampled at 10 Hz
-> 16 advances in 0.50 s = 31.96 turns/s (pre-fix 250 ms = 4.0/s, ~8x).
MUTATION PROOF: setting the constant back to 250 makes
test_timecontrols_tPF1.cpp fail (rate-window CHECK 1000/k in [28.75,34.8]);
restored md5 29f13b206834178fa5f92441d5d221ff, suite 1023/0.
Ledger row: OQ-ADVSPD CLOSED AT MEASUREMENT (docs/OPEN-QUESTIONS.md).
CHANGELOG 2026-12-17 line added (player terms).

## W7 — RATE RE-CONFIRMED FROM FILE MTIMES; A TRAP FOR FUTURE READERS
A later re-check of the same ring via consecutive-ROW deltas returned ZERO
usable windows (tl4.py: 485,804 rows, 0 rises) — NOT a contradiction of W4.
Cause (measured): the watcher POLLS every ~1 s (re-emits the same file/mtime;
row-to-row wall dt mode 1.0 s over 105k pairs) and TWO capture sessions
interleave into the one jsonl, so "same file AND same day on consecutive
rows" almost never holds. The correct join is successive DISTINCT
file_mtime_ns values. Re-measured that way (485,803 rows, 242,638 distinct
writes): write-interval p50 = p90 = 10.0 s — the BLOCKED.md 10 s cadence law
CONFIRMED over the whole corpus. W4's burst numbers reproduce EXACTLY:
346 turns/9.9 s = 34.78/s (t692->t1038), 324/9.9 = 32.70, 322/10.0 = 32.15,
169/7.2 = 23.34. TRAP: the raw top windows show three ~126 turns/s entries
(dturn 1254-1258 ending t1254/t1258) — those are SESSION-SWITCH jumps (the
previous write was a turn-0 save; dturn = absolute turn number, not elapsed).
NEVER cite a window whose window-before turn is 0 or whose game session
changed. The 34.78/s peak stands: prev turn 692, same session.
