# t631-RSSCROLL — research up/down scroll too slow (user notes Research-3)

STATUS: IN PROGRESS (this iteration). Assignment: STATE.md NEXT 2026-12-17.

## W0 PORT SIDE (read 2026-12-17, before any probe)
- The port's research scroll is NOT click-gated one-step-per-press (the NEXT
  ACTION's suspected defect class is REFUTED by code reading): press latches
  (ui.cpp:2053-2058 pressMove), release clears (ui.cpp:1527-1528), and the
  pump at ui.cpp:7473-7475 fires ResCam::tick() every ResCam::kPumpMs=34 ms
  while latched (researchview.h kPumpMs=34, derived tPF-7 P6 from the cosmos
  29.25 passes/s chain). Step = kScrollStep = 1.0 world units/pump
  (0x47cd0..0x47d12 fadd 1.0*[0x9f108] into win+0xe3, f32[0x9f108]=1.0
  measured 4233/4233 saves, _wip_tPF7 P3).
- Port scroll rate = 1.0 x 1000/34 = 29.4 world units/s. Column spacing is
  30 world Y units (Y=30k+15(i&1), researchview.h chain-of-circles law) =>
  ~1.02 s per depth column. Screen rate = focal/depth = 1194.19/150 = ~7.96
  px/unit => ~234 px/s.
- The pump block sits AFTER the paintNow gate (ui.cpp:3156-3158, 16 ms paint
  grid), so the effective pump ceiling is min(62.5/s grid, 29.4/s timer) =
  the 34 ms timer.

## W1 VENDOR PUMP LAW (re-verification) — pending disasm read
- Claimed chain (research.md S10/S17): msg 0x3a interval-0 self-scheduled
  (0x47713 -> 0x56374), fired EVERY pass by fire loop 0x56608 (sole caller
  0x5481e, inside pump fn 0x54650 — t631-ADVSPD W4); move delta +-1.0 x
  f32[0x9f108] per pass; NO per-list timer anywhere.
- => VENDOR SCROLL RATE == MAIN-LOOP PASS RATE. No pace constant, exactly
  the t631-ADVSPD shape.

## W2 MEASURED DEFECT (scripts/t631rsscroll_witness.py, 2026-12-17, seed 5
## species 19, Xvfb 640x480, xsend clickdn/clickup hold 3.0 s each way)
    MOVEDOWN: 15 centre re-logs in 3.15 s held = 4.77 logs/s
              projected dy n=14 mean -8.57 px, total |dy| 120 px = 38.1 px/s
              = 4.79 world units/s
    MOVEUP:   identical mirrored (+8.57 px, 4.79 units/s)
  Raw log /tmp/t631rsscroll/app.log lines 11-47: consecutive centres step
  240->232->224->215... i.e. EXACTLY ONE 1.0-unit pump per logged line, so
  the log rate IS the pump rate (no multi-pump-per-log aliasing).
  THE PINNED CADENCE IS NOT DELIVERED: kPumpMs=34 => 29.4 pumps/s expected,
  4.77/s MEASURED = 6.16x slow. The user's "too slow" is real and quantified.

## W3 THE LIMITER IS THE LOOP PASS RATE, NOT THE PUMP TIMER
  The pump block (ui.cpp:7473) sits INSIDE the paint block, which the
  `paintNow` gate at ui.cpp:3156-3158 lets run at most once per 16 ms slot.
  A pump fires at most once per pass, so rate <= pass rate; with a 34 ms
  threshold, a 60/s pass rate would still deliver ~20/s (fires on every 3rd
  slot). Observed 4.77/s with exactly one pump per pass therefore pins the
  port's LOOP PASS RATE at 4.77 passes/s (period ~210 ms) on the research
  screen. The pump timer is inert there: it never binds.
  CONTRAST (same machine, today): t631-ADVSPD's live witness measured the
  port's CONT-advance leg -- ALSO inside the paint block, threshold
  kContAdvanceTickMs=32 -- at 31.96 turns/s on the GALAXY MAP screen, i.e.
  >=32 passes/s there. So the pass rate is SCREEN-DEPENDENT: the research
  screen's paint costs ~210 ms, the map's ~30 ms.
  VENDOR COMPARISON: the vendor's pump fires once per main-loop pass (fire
  loop 0x56608, sole caller 0x5481e inside pump fn 0x54650 -- t631-ADVSPD W4)
  and its pass rate is MEASURED 29.25 +-0.5/s (cosmos azimuth) with a 34.8/s
  save-ring peak. So the vendor scrolls at 29-35 world units/s and the port
  at 4.79: the defect is a RENDER-COST defect wearing a cadence costume.

## W4 MEASURED RATE + ROOT CAUSE: THE 34 ms THRESHOLD QUANTIZES TO THE
## 16 ms PAINT GRID (scripts/t631rss_rate.py, 2026-12-17, seed 5)
  Timestamped sampling of the change-only "ui research center" line while a
  control is HELD (10 ms poll):
    ROT RIGHT (RESROTRIGHT 547,457, UNBOUNDED travel — no clamp in the path):
      39 changes, median gap 50.5 ms => 19.8 pumps/s
    MOVE DOWN (RESMOVEDOWN 578,465, clamp-bounded): median gap 50.6 ms
  => 19.8 pumps/s. (The first instrument's "4.77/s" was the CLAMP TRAVEL
  counted over a 3 s hold — travel stops at resClampPosY's Y-extent after 15
  world units; counts-over-hold measures range, not rate. The rate probe is
  the instrument; the hold-witness count is NOT a rate.)
  ARITHMETIC (the root cause, no fudge): the pump block (ui.cpp:7473) sits
  INSIDE the paint block — ui.cpp:3156-3158 `if (!paintNow) continue;` with
  nextPaint = now+16 (tPF6-CPU). A pump tick therefore needs a paint pass,
  and pass period = 16 ms + paint cost P. Threshold 34 fires on the SECOND
  pass whenever 2(16+P) >= 34 (true for P >= 1 ms): effective period
  2(16+P). Measured 50.5 ms => P ~ 9 ms research-screen paint. The pinned
  34 ms cadence (kPumpMs, tPF7 P6, 1000/29.25) is NEVER DELIVERED: the grid
  quantizes it up to ~50 ms = 19.8/s vs the vendor's measured 29.25 +-0.5
  passes/s (t631-ADVSPD W4 witness (a), cosmos azimuth) with a 34.8/s peak
  floor (b). The user's "too slow" = 1.48x, QUANTIFIED.
  VENDOR ASYMMETRY: the vendor has NO paint grid — fire loop 0x56608 has
  exactly one caller, 0x5481e inside pump fn 0x54650 (t631-ADVSPD W4 raw
  re-disasm): ONE fire-loop pass = ONE paint = ONE pump tick, ~29-35/s. The
  34 ms timer formulation is the faithful port of "every pass"; the BUG is
  that the port polls that timer only on a 16+P grid, so it rounds UP to the
  next grid slot instead of delivering the period. Same quantization hits the
  cosmos dial (kFireLoopMs=34, ui.cpp:7409) and the system-view pump
  (ui.cpp:7422): 2 deg x 19.8 = 39.6 deg/s vs the vendor's MEASURED 58.5
  deg/s (tNG-S S30-X5) — the same 1.48x class, which is why D28 item 16's
  witness floor (>=12/s, tPF7) passed while the screen still felt slow.
  FIX CLASS (not a re-fit of 34): fixed-step catch-up — on a paint pass that
  finds due >= period, run floor(due/period) ticks (capped 2 so a stalled
  pass cannot teleport the camera; remainder carried, cadence averages the
  period, not the grid). Law constants UNCHANGED (kPumpMs 34, kRotStepDeg 3,
  kScrollStep 1.0); only the delivery of the pinned period changes.

## W5 TRAP: `gdb -p` KILLS THE PORT (scripts/t631rss_prof.sh 40/40 samples
  ended "ui quit cause=sdl-window-close") — attaching delivers a signal SDL
  treats as window-close. Profile via /proc/<pid>/stat CPU accounting or
  timestamped witness lines, NEVER gdb attach. (scripts/t631rss_prof.sh kept
  only as the trap evidence; do not re-run expecting backtraces.)

## W2 THE RATE QUESTION
- Banked pass-rate witnesses (t631-ADVSPD W4): (a) 29.25 +-0.5 passes/s
  cosmos azimuth 58.5 deg/s / 2 deg (dbg-tngh-20261123-130254); (b) 34.8
  turns/s PEAK from the save ring = LOWER bound on the pass rate under
  CONT turn-advance load (heavy work). The research screen does no turn
  work, so the vendor's pass rate THERE is >= 34.8 and machine-bound
  (main loop 0x20fd4..0x230d8 has ZERO wait instructions — t631-ADVSPD).
- The port pins 34 ms from witness (a) — a cosmos-rotation-context rate on a
  dbg instrumented run. If the vendor's light-screen loop runs faster than
  29.25/s (witness (b) proves the loop clears 34.8/s under LOAD), the port's
  pinned 29.4/s scroll IS slower than the original, which is exactly what
  the user reports.

## W5 THE FIX: CATCH-UP DELIVERY OF THE PINNED PERIOD (shipped)
ui.h `pumpTicks(now, *last, period)`: n = floor(elapsed/period), CAP 2, stamp
advanced by n*period so the REMAINDER CARRIES. Call sites (all three inside
the paint block, all three had the same defect): research pump
(ResCam::kPumpMs), cosmos dial (Camera3d::kFireLoopMs), system-view dial +
zoom (same period; the vendor's clamp 0x1ce68 tail 0x1ced2 runs PER pump pass
so it stays INSIDE the tick loop). The CAP is a vendor-law choice, not a
guard rail: the vendor's pass rate IS its rate, so a stalled vendor LOSES the
motion of the stalled interval rather than fast-forwarding — elapsed beyond 2
periods resets the stamp to now. LAW CONSTANTS UNTOUCHED: kPumpMs 34,
kFireLoopMs 34, kRotStepDeg, kScrollStep, f32[0x9f108]=1.0.
POST-FIX MEASURED (same instrument): median gap 30.4 ms = 32.9 pumps/s; the
2 s hold averages 28/s (56 changes) — inside the vendor band 29.25 +-0.5
(t631-ADVSPD W4 witness (a)), under the 34.8/s peak floor (b).
PINS test_pumpcatchup_t631rsscroll.cpp x3; MUTATION 4/4 CAUGHT (M1 neuter
catch-up 7 fails, M2 cap removed 2, M3 research site reverted 3, M4 sysview
reading the cosmos stamp — the bug this edit introduced mid-flight and caught
by re-reading — 3). Suite 1026/0.

## W6 FIXTURE LAW: THE tPF-7 RELEASE-FREEZE LEG WAS RACE-BOUND, NOT LAW-BOUND
scripts/tPF7_witness.sh leg (a) counted centre re-logs between a shell-side
count and the clickup landing; the xsend exec + SDL delivery race (~100-200
ms) alone logs 2-5 centre changes AT THE CORRECTED RATE, so the old
tolerance-1 flaked (first run after the fix: FAIL 2 changes). Re-anchored to
the LAW-bound measure: count centre lines strictly AFTER the release leg's
own "ui research latch 0 0" printf (the release path's own log line), missing
anchor -> -1 -> FAIL, so it cannot pass vacuously. Re-run VERDICT PASS: 63
changes / 4.76 s held (13.2/s logged-change floor), 1 after release, 0 sticky
after a plain click. Fixture change only — no product change.

## W7 WHAT IS STILL NOT MEASURED (row residues, honest negatives)
- The vendor's absolute pump rate on 1995 hardware is unrecoverable and
  machine-bound BY CONSTRUCTION (no constant exists to port — t631-ADVSPD W4).
  The port delivers the MEASURED band; its achieved rate still rides its own
  paint cost (32.9 median / 28 average vs nominal 29.4).
- WHY the research screen's paint pass costs ~25 ms (vs the map's ~30 ms for
  a full turn) is a rendering-cost question, not a cadence law. Named, not
  closed: tPF6-CPU's domain (the blit cache already exists there).
- The pump grid itself (16 ms paint cap, tPF6-CPU) was NOT changed: the
  vendor has no grid at all, and matching the vendor would mean painting at
  the pump rate. The catch-up makes the MOVEMENT rate right without changing
  the paint rate; a 62.5 Hz paint pass would deliver 2 ticks per period only
  if the pump were polled off-paint, which is a different (unmeasured) design.
